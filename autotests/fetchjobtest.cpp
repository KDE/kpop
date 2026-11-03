/*
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "kpop/fetchjob.h"
#include "kpop/loginjob.h"
#include "kpop/pop3settings.h"
#include "kpop/session.h"
#include "kpoptest/fakeserver.h"

#include <KMime/Message>
#include <QTest>

class FetchJobTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void testFetchSingleMessage()
    {
        QList<QByteArray> scenario;
        scenario << FakeServer::greeting() << "C: USER user"
                 << "S: +OK"
                 << "C: PASS password"
                 << "S: +OK"
                 << "C: RETR 1"
                 << "S: +OK 120 octets"
                 << "S: From: sender@example.com"
                 << "S: To: receiver@example.com"
                 << "S: Subject: Test Message 1"
                 << "S: "
                 << "S: Hello World!"
                 << "S: .";

        FakeServer fakeServer;
        fakeServer.setScenario(scenario);
        fakeServer.startAndWait();

        Pop3Settings settings;
        settings.setHost(QStringLiteral("127.0.0.1"));
        settings.setPort(fakeServer.port());
        settings.setLogin(QStringLiteral("user"));
        settings.setAuthenticationMethod(Pop3Settings::Clear);

        KPOP::Session session(settings);

        auto login = new KPOP::LoginJob(&session);
        login->setPassword(QStringLiteral("password"));
        QVERIFY(login->exec());

        auto job = new KPOP::FetchJob(&session);
        job->setFetchIds({1}, {120});

        QMap<int, std::shared_ptr<KMime::Message>> receivedMessages;
        connect(job, &KPOP::FetchJob::messageFinished, this, [&receivedMessages](int id, std::shared_ptr<KMime::Message> msg) {
            receivedMessages.insert(id, msg);
        });

        QVERIFY(job->exec());
        QCOMPARE(receivedMessages.size(), 1);
        QVERIFY(receivedMessages.contains(1));

        auto msg = receivedMessages.value(1);
        QVERIFY(msg != nullptr);
        QCOMPARE(msg->subject()->asUnicodeString(), QStringLiteral("Test Message 1"));
        QCOMPARE(msg->from()->asUnicodeString(), QStringLiteral("sender@example.com"));

        QVERIFY(fakeServer.isAllScenarioDone());
    }

    void testFetchMultipleMessages()
    {
        QList<QByteArray> scenario;
        scenario << FakeServer::greeting() << "C: USER user"
                 << "S: +OK"
                 << "C: PASS password"
                 << "S: +OK"
                 << "C: RETR 1"
                 << "S: +OK 120 octets"
                 << "S: From: sender1@example.com"
                 << "S: Subject: Message 1"
                 << "S: "
                 << "S: Body 1"
                 << "S: ."
                 << "C: RETR 2"
                 << "S: +OK 130 octets"
                 << "S: From: sender2@example.com"
                 << "S: Subject: Message 2"
                 << "S: "
                 << "S: Body 2"
                 << "S: .";

        FakeServer fakeServer;
        fakeServer.setScenario(scenario);
        fakeServer.startAndWait();

        Pop3Settings settings;
        settings.setHost(QStringLiteral("127.0.0.1"));
        settings.setPort(fakeServer.port());
        settings.setLogin(QStringLiteral("user"));
        settings.setAuthenticationMethod(Pop3Settings::Clear);

        KPOP::Session session(settings);

        auto login = new KPOP::LoginJob(&session);
        login->setPassword(QStringLiteral("password"));
        QVERIFY(login->exec());

        auto job = new KPOP::FetchJob(&session);
        job->setFetchIds({1, 2}, {120, 130});

        QMap<int, std::shared_ptr<KMime::Message>> receivedMessages;
        connect(job, &KPOP::FetchJob::messageFinished, this, [&receivedMessages](int id, std::shared_ptr<KMime::Message> msg) {
            receivedMessages.insert(id, msg);
        });

        QVERIFY(job->exec());
        QCOMPARE(receivedMessages.size(), 2);
        QVERIFY(receivedMessages.contains(1));
        QVERIFY(receivedMessages.contains(2));

        auto msg1 = receivedMessages.value(1);
        QVERIFY(msg1 != nullptr);
        QCOMPARE(msg1->subject()->asUnicodeString(), QStringLiteral("Message 1"));

        auto msg2 = receivedMessages.value(2);
        QVERIFY(msg2 != nullptr);
        QCOMPARE(msg2->subject()->asUnicodeString(), QStringLiteral("Message 2"));

        QVERIFY(fakeServer.isAllScenarioDone());
    }

    void testFetchError()
    {
        QList<QByteArray> scenario;
        scenario << FakeServer::greeting() << "C: USER user"
                 << "S: +OK"
                 << "C: PASS password"
                 << "S: +OK"
                 << "C: RETR 99"
                 << "S: -ERR no such message"
                 << "C: QUIT"
                 << "S: +OK";

        FakeServer fakeServer;
        fakeServer.setScenario(scenario);
        fakeServer.startAndWait();

        Pop3Settings settings;
        settings.setHost(QStringLiteral("127.0.0.1"));
        settings.setPort(fakeServer.port());
        settings.setLogin(QStringLiteral("user"));
        settings.setAuthenticationMethod(Pop3Settings::Clear);

        KPOP::Session session(settings);

        auto login = new KPOP::LoginJob(&session);
        login->setPassword(QStringLiteral("password"));
        QVERIFY(login->exec());

        auto job = new KPOP::FetchJob(&session);
        job->setFetchIds({99}, {100});

        QVERIFY(!job->exec());
    }
};

QTEST_GUILESS_MAIN(FetchJobTest)

#include "fetchjobtest.moc"
