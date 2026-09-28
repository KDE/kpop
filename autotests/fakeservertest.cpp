/*
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "kpoptest/fakeserver.h"
#include "kpop/listjob.h"
#include "kpop/loginjob.h"
#include "kpop/pop3settings.h"
#include "kpop/session.h"

#include <MailTransport/Transport>
#include <QTest>

class FakeServerTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void testServerStartup()
    {
        FakeServer fakeServer;
        fakeServer.setScenario(QList<QByteArray>() << FakeServer::greeting());
        fakeServer.startAndWait();

        QTcpSocket socket;
        socket.connectToHost(QStringLiteral("127.0.0.1"), fakeServer.port());
        QVERIFY(socket.waitForConnected());
        QVERIFY(socket.waitForReadyRead());
        QCOMPARE(socket.readLine().trimmed(), QByteArray("+OK POP3 server ready"));
    }

    void testLoadScenario()
    {
        FakeServer fakeServer;
        fakeServer.addScenarioFromFile(QStringLiteral(TEST_DATA) + QStringLiteral("/fakeserverscenario.log"));
        fakeServer.startAndWait();

        Pop3Settings settings;
        settings.setHost(QStringLiteral("127.0.0.1"));
        settings.setPort(fakeServer.port());
        settings.setLogin(QStringLiteral("user"));
        settings.setAuthenticationMethod(MailTransport::Transport::CLEAR);

        KPOP::Session session(settings, QStringLiteral("password"));

        auto login = new KPOP::LoginJob(&session);
        QVERIFY(login->exec());

        auto list = new KPOP::ListJob(&session);
        QVERIFY(list->exec());
        QCOMPARE(list->idList().size(), 2);
        QCOMPARE(list->idList().value(1), 100);
        QCOMPARE(list->idList().value(2), 200);

        QVERIFY(fakeServer.isAllScenarioDone());
    }
};

QTEST_GUILESS_MAIN(FakeServerTest)

#include "fakeservertest.moc"
