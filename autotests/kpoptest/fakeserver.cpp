/*
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "fakeserver.h"

#include <QTcpServer>
#include <QTest>

FakeServer::FakeServer(quint16 port, QObject *parent)
    : QThread(parent)
    , m_port(port)
{
    moveToThread(this);
}

FakeServer::~FakeServer()
{
    quit();
    wait();
}

QByteArray FakeServer::greeting()
{
    return "S: +OK POP3 server ready";
}

QByteArray FakeServer::apopGreeting(const QByteArray &timestamp)
{
    return "S: +OK POP3 server ready " + timestamp;
}

quint16 FakeServer::port() const
{
    return m_port;
}

void FakeServer::startAndWait()
{
    start();
    // this will block until the event queue starts
    QMetaObject::invokeMethod(this, &FakeServer::started, Qt::BlockingQueuedConnection);
}

void FakeServer::started()
{
    // do nothing: this is a dummy slot used by startAndWait()
}

void FakeServer::run()
{
    m_tcpServer = new QTcpServer();
    if (!m_tcpServer->listen(QHostAddress(QHostAddress::LocalHost), m_port)) {
        qFatal("Unable to start the server: %s", qPrintable(m_tcpServer->errorString()));
        return;
    }
    m_port = m_tcpServer->serverPort();

    connect(m_tcpServer, &QTcpServer::newConnection, this, &FakeServer::newConnection);

    exec();

    qDeleteAll(m_clientSockets);
    m_clientSockets.clear();
    delete m_tcpServer;
    m_tcpServer = nullptr;
}

void FakeServer::setScenario(const QList<QByteArray> &scenario)
{
    QMutexLocker locker(&m_mutex);

    m_scenarios.clear();
    m_scenarios << scenario;
}

void FakeServer::addScenario(const QList<QByteArray> &scenario)
{
    QMutexLocker locker(&m_mutex);

    m_scenarios << scenario;
}

void FakeServer::addScenarioFromFile(const QString &fileName)
{
    QFile file(fileName);
    if (!file.open(QFile::ReadOnly)) {
        qWarning() << "Impossible to open:" << fileName;
        return;
    }

    QList<QByteArray> scenario;
    scenario << greeting();

    while (!file.atEnd()) {
        const QByteArray line = file.readLine().trimmed();
        if (!line.isEmpty()) {
            scenario << line;
        }
    }

    file.close();
    addScenario(scenario);
}

bool FakeServer::isScenarioDone(int scenarioNumber) const
{
    QMutexLocker locker(&m_mutex);

    if (scenarioNumber < m_scenarios.size()) {
        return m_scenarios[scenarioNumber].isEmpty();
    } else {
        return true;
    }
}

bool FakeServer::isAllScenarioDone() const
{
    QMutexLocker locker(&m_mutex);

    return std::ranges::all_of(m_scenarios, &QList<QByteArray>::isEmpty);
}

void FakeServer::newConnection()
{
    QMutexLocker locker(&m_mutex);

    QTcpSocket *socket = m_tcpServer->nextPendingConnection();
    m_clientSockets << socket;
    connect(socket, &QIODevice::readyRead, this, &FakeServer::dataAvailable);

    QVERIFY(m_clientSockets.size() <= m_scenarios.size());

    writeServerPart(m_clientSockets.size() - 1);
}

void FakeServer::dataAvailable()
{
    QMutexLocker locker(&m_mutex);

    auto socket = qobject_cast<QTcpSocket *>(sender());
    Q_ASSERT(socket != nullptr);

    int scenarioNumber = m_clientSockets.indexOf(socket);
    if (scenarioNumber < 0 || scenarioNumber >= m_scenarios.size()) {
        return;
    }

    readClientPart(scenarioNumber);
    writeServerPart(scenarioNumber);
}

void FakeServer::writeServerPart(int scenarioNumber)
{
    QList<QByteArray> &scenario = m_scenarios[scenarioNumber];
    QTcpSocket *clientSocket = m_clientSockets[scenarioNumber];

    while (!scenario.isEmpty() && (scenario.first().startsWith("S: ") || scenario.first().startsWith("W: "))) {
        QByteArray rule = scenario.takeFirst();

        if (rule.startsWith("S: ")) {
            QByteArray payload = rule.mid(3);
            clientSocket->write(payload + "\r\n");
            clientSocket->flush();
        } else {
            int timeout = rule.mid(3).toInt();
            QTest::qWait(timeout);
        }
    }

    if (!scenario.isEmpty() && scenario.first().startsWith('X')) {
        scenario.takeFirst();
        clientSocket->close();
    }

    if (!scenario.isEmpty()) {
        QVERIFY(scenario.first().startsWith("C: "));
    }
}

void FakeServer::compareReceived(const QByteArray &received, const QByteArray &expected) const
{
    QCOMPARE(QString::fromUtf8(received), QString::fromUtf8(expected));
    QCOMPARE(received, expected);
}

void FakeServer::readClientPart(int scenarioNumber)
{
    QList<QByteArray> &scenario = m_scenarios[scenarioNumber];
    QTcpSocket *clientSocket = m_clientSockets[scenarioNumber];

    while (!scenario.isEmpty() && scenario.first().startsWith("C: ")) {
        if (!clientSocket->canReadLine()) {
            if (!clientSocket->waitForReadyRead(2000)) {
                break;
            }
        }
        QByteArray line = clientSocket->readLine();
        QByteArray received = "C: " + line.trimmed();
        QByteArray expected = scenario.takeFirst();

        if (expected == "C: SKIP" && !scenario.isEmpty()) {
            expected = scenario.takeFirst();
            while (received != expected) {
                if (!clientSocket->canReadLine()) {
                    if (!clientSocket->waitForReadyRead(2000)) {
                        break;
                    }
                }
                received = "C: " + clientSocket->readLine().trimmed();
            }
        }

        compareReceived(received, expected);
    }

    if (!scenario.isEmpty()) {
        QVERIFY(scenario.first().startsWith("S: ") || scenario.first().startsWith('X'));
    }
}

#include "moc_fakeserver.cpp"
