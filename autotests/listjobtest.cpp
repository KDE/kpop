/*
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "kpop/listjob.h"
#include "kpop/loginjob.h"
#include "kpop/session.h"
#include "kpoptest/fakeserver.h"

#include <QTest>

class ListJobTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void testList_data()
    {
        QTest::addColumn<QList<QByteArray>>("scenario");
        QTest::addColumn<QList<KPOP::Pop3Message>>("expectedMessages");

        QList<QByteArray> scenario;
        scenario << FakeServer::greeting() << "C: USER user"
                 << "S: +OK"
                 << "C: PASS password"
                 << "S: +OK"
                 << "C: LIST"
                 << "S: +OK 3 messages"
                 << "S: 1 1234"
                 << "S: 2 5678"
                 << "S: 3 9012"
                 << "S: .";

        QList<KPOP::Pop3Message> messages;
        messages.append(KPOP::Pop3Message(1, 1234));
        messages.append(KPOP::Pop3Message(2, 5678));
        messages.append(KPOP::Pop3Message(3, 9012));
        QTest::newRow("multiple_messages") << scenario << messages;

        scenario.clear();
        scenario << FakeServer::greeting() << "C: USER user"
                 << "S: +OK"
                 << "C: PASS password"
                 << "S: +OK"
                 << "C: LIST"
                 << "S: +OK 0 messages"
                 << "S: .";
        QTest::newRow("empty_list") << scenario << QList<KPOP::Pop3Message>();

        scenario.clear();
        scenario << FakeServer::greeting() << "C: USER user"
                 << "S: +OK"
                 << "C: PASS password"
                 << "S: +OK"
                 << "C: LIST"
                 << "S: +OK 1 messages"
                 << "S: 1 42"
                 << "S: .";
        messages.clear();
        messages.append(KPOP::Pop3Message(1, 42));
        QTest::newRow("single_message") << scenario << messages;
    }

    void testList()
    {
        QFETCH(QList<QByteArray>, scenario);
        QFETCH(QList<KPOP::Pop3Message>, expectedMessages);

        FakeServer fakeServer;
        fakeServer.setScenario(scenario);
        fakeServer.startAndWait();

        KPOP::Session session;

        auto login = new KPOP::LoginJob(&session);
        login->setHost(QStringLiteral("127.0.0.1"));
        login->setPort(fakeServer.port());
        login->setLogin(QStringLiteral("user"));
        login->setPassword(QStringLiteral("password"));
        login->setAuthenticationMethod(KPOP::LoginJob::Clear);
        QVERIFY(login->exec());

        auto job = new KPOP::ListJob(&session);
        QVERIFY(job->exec());
        QCOMPARE(job->messageList(), expectedMessages);

        QVERIFY(fakeServer.isAllScenarioDone());
    }

    void testListError()
    {
        QList<QByteArray> scenario;
        scenario << FakeServer::greeting() << "C: USER user"
                 << "S: +OK"
                 << "C: PASS password"
                 << "S: +OK"
                 << "C: LIST"
                 << "S: -ERR mailbox locked";

        FakeServer fakeServer;
        fakeServer.setScenario(scenario);
        fakeServer.startAndWait();

        KPOP::Session session;

        auto login = new KPOP::LoginJob(&session);
        login->setHost(QStringLiteral("127.0.0.1"));
        login->setPort(fakeServer.port());
        login->setLogin(QStringLiteral("user"));
        login->setPassword(QStringLiteral("password"));
        login->setAuthenticationMethod(KPOP::LoginJob::Clear);
        QVERIFY(login->exec());

        auto job = new KPOP::ListJob(&session);
        QVERIFY(!job->exec());
    }
};

QTEST_GUILESS_MAIN(ListJobTest)

#include "listjobtest.moc"
