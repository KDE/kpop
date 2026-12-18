/*
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: GPL-2.0-or-later
*/

#include <klocalizedstring.h>

#include "kpop/listjob.h"
#include "kpop/loginjob.h"
#include "kpop/session.h"
#include "kpoptest/fakeserver.h"

#include <QTest>

class FakeServerTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void testInit()
    {
        i18n("FakeServerTest"); // Since i18n is lazy-initialized, make sure it does not get init in another thread (avoids some warnings)
    }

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

        {
            KPOP::Session session;

            auto login = new KPOP::LoginJob(&session);
            login->setHost(QStringLiteral("127.0.0.1"));
            login->setPort(fakeServer.port());
            login->setUserName(QStringLiteral("user"));
            login->setPassword(QStringLiteral("password"));
            login->setAuthenticationMethod(KPOP::LoginJob::Clear);
            QVERIFY(login->exec());

            auto list = new KPOP::ListJob(&session);
            QVERIFY(list->exec());
            QCOMPARE(list->messageList().size(), 2);
            QCOMPARE(list->messageList()[0], KPOP::MessageInfo(1, 100));
            QCOMPARE(list->messageList()[1], KPOP::MessageInfo(2, 200));
        } // force destruction of the session, sending a QUIT that finishes the scenario

        fakeServer.quit();
        QVERIFY(fakeServer.isAllScenarioDone());
    }
};

QTEST_GUILESS_MAIN(FakeServerTest)

#include "fakeservertest.moc"
