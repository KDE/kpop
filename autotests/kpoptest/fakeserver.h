/*
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: GPL-2.0-or-later
*/

#pragma once

#include <QMutex>
#include <QThread>

class QTcpServer;
class QTcpSocket;

Q_DECLARE_METATYPE(QList<QByteArray>)

class FakeServer : public QThread
{
    Q_OBJECT

public:
    explicit FakeServer(quint16 port = 5989, QObject *parent = nullptr);
    ~FakeServer() override;

    void startAndWait();
    void run() override;

    static QByteArray greeting();
    static QByteArray apopGreeting(const QByteArray &timestamp = "<1234.5678@localhost>");

    void setScenario(const QList<QByteArray> &scenario);
    void addScenario(const QList<QByteArray> &scenario);
    void addScenarioFromFile(const QString &fileName);
    [[nodiscard]] bool isScenarioDone(int scenarioNumber = 0) const;
    [[nodiscard]] bool isAllScenarioDone() const;

    [[nodiscard]] quint16 port() const;

private Q_SLOTS:
    void newConnection();
    void dataAvailable();
    void started();

private:
    void writeServerPart(int scenarioNumber);
    void readClientPart(int scenarioNumber);
    void compareReceived(const QByteArray &received, const QByteArray &expected) const;

    quint16 m_port;
    QList<QList<QByteArray>> m_scenarios;
    std::unique_ptr<QTcpServer> m_tcpServer;
    mutable QMutex m_mutex;
    QList<QTcpSocket *> m_clientSockets;
};
