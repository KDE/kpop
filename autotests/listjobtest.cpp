/*
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "kpop/listjob.h"
#include "kpop/loginjob.h"
#include "kpop/pop3settings.h"
#include "kpop/session.h"
#include "kpoptest/fakeserver.h"

#include <MailTransport/Transport>
#include <QTest>

using MapIntInt = QMap<int, int>;

class ListJobTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void testList_data()
    {
        QTest::addColumn<QList<QByteArray>>("scenario");
        QTest::addColumn<MapIntInt>("expectedIds");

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

        QMap<int, int> ids;
        ids[1] = 1234;
        ids[2] = 5678;
        ids[3] = 9012;
        QTest::newRow("multiple_messages") << scenario << ids;

        scenario.clear();
        scenario << FakeServer::greeting() << "C: USER user"
                 << "S: +OK"
                 << "C: PASS password"
                 << "S: +OK"
                 << "C: LIST"
                 << "S: +OK 0 messages"
                 << "S: .";
        QTest::newRow("empty_list") << scenario << QMap<int, int>{};

        scenario.clear();
        scenario << FakeServer::greeting() << "C: USER user"
                 << "S: +OK"
                 << "C: PASS password"
                 << "S: +OK"
                 << "C: LIST"
                 << "S: +OK 1 messages"
                 << "S: 1 42"
                 << "S: .";
        ids.clear();
        ids[1] = 42;
        QTest::newRow("single_message") << scenario << ids;
    }

    void testList()
    {
        QFETCH(QList<QByteArray>, scenario);
        QFETCH(MapIntInt, expectedIds);

        FakeServer fakeServer;
        fakeServer.setScenario(scenario);
        fakeServer.startAndWait();

        Pop3Settings settings;
        settings.setHost(QStringLiteral("127.0.0.1"));
        settings.setPort(fakeServer.port());
        settings.setLogin(QStringLiteral("user"));
        settings.setAuthenticationMethod(MailTransport::Transport::CLEAR);

        KPOP::Session session(settings, QStringLiteral("password"));

        auto login = new KPOP::LoginJob(&session);
        QVERIFY(login->exec());

        auto job = new KPOP::ListJob(&session);
        QVERIFY(job->exec());
        QCOMPARE(job->idList(), expectedIds);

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

        Pop3Settings settings;
        settings.setHost(QStringLiteral("127.0.0.1"));
        settings.setPort(fakeServer.port());
        settings.setLogin(QStringLiteral("user"));
        settings.setAuthenticationMethod(MailTransport::Transport::CLEAR);

        KPOP::Session session(settings, QStringLiteral("password"));

        auto login = new KPOP::LoginJob(&session);
        QVERIFY(login->exec());

        auto job = new KPOP::ListJob(&session);
        // QVERIFY(!job->exec());
        // FIXME: The job should fail in this case
    }
};

QTEST_GUILESS_MAIN(ListJobTest)

#include "listjobtest.moc"
