/*
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "kpop/loginjob.h"
#include "kpop/pop3errors.h"
#include "kpop/pop3settings.h"
#include "kpop/session.h"
#include "kpoptest/fakeserver.h"

#include <MailTransport/Transport>
#include <QTest>

class LoginJobTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void testUserPassLogin_data()
    {
        QTest::addColumn<QString>("user");
        QTest::addColumn<QString>("password");
        QTest::addColumn<QList<QByteArray>>("scenario");
        QTest::addColumn<bool>("success");
        QTest::addColumn<int>("expectedError");

        QList<QByteArray> scenario;
        scenario << FakeServer::greeting() << "C: USER user"
                 << "S: +OK user ok"
                 << "C: PASS password"
                 << "S: +OK logged in";
        QTest::newRow("success") << QStringLiteral("user") << QStringLiteral("password") << scenario << true << 0;

        scenario.clear();
        scenario << FakeServer::greeting() << "C: USER user"
                 << "S: +OK user ok"
                 << "C: PASS wrong"
                 << "S: -ERR invalid password"
                 << "C: QUIT"
                 << "S: +OK";
        QTest::newRow("wrong_password") << QStringLiteral("user") << QStringLiteral("wrong") << scenario << false << static_cast<int>(KPOP::ERR_CANNOT_LOGIN);

        scenario.clear();
        scenario << FakeServer::greeting() << "C: USER wronguser"
                 << "S: -ERR user unknown"
                 << "C: QUIT"
                 << "S: +OK";
        QTest::newRow("wrong_user") << QStringLiteral("wronguser") << QStringLiteral("password") << scenario << false
                                    << static_cast<int>(KPOP::ERR_CANNOT_LOGIN);

        scenario.clear();
        scenario << "S: -ERR system unavailable" << "X";
        QTest::newRow("bad_greeting") << QStringLiteral("user") << QStringLiteral("password") << scenario << false << static_cast<int>(KPOP::ERR_CANNOT_LOGIN);
    }

    void testUserPassLogin()
    {
        QFETCH(QString, user);
        QFETCH(QString, password);
        QFETCH(QList<QByteArray>, scenario);
        QFETCH(bool, success);
        QFETCH(int, expectedError);

        FakeServer fakeServer;
        fakeServer.setScenario(scenario);
        fakeServer.startAndWait();

        Pop3Settings settings;
        settings.setHost(QStringLiteral("127.0.0.1"));
        settings.setPort(fakeServer.port());
        settings.setLogin(user);
        settings.setAuthenticationMethod(MailTransport::TransportBase::CLEAR);

        KPOP::Session session(settings, password);

        auto login = new KPOP::LoginJob(&session);
        bool result = login->exec();

        QCOMPARE(result, success);
        if (!success) {
            QCOMPARE(login->error(), expectedError);
        } else {
            QVERIFY(fakeServer.isAllScenarioDone());
        }
    }

    void testWrongHostLogin()
    {
        Pop3Settings settings;
        settings.setHost(QStringLiteral("127.0.0.1"));
        settings.setPort(0); // Invalid port
        settings.setLogin(QStringLiteral("user"));
        settings.setAuthenticationMethod(MailTransport::TransportBase::CLEAR);

        KPOP::Session session(settings, QStringLiteral("password"));

        auto login = new KPOP::LoginJob(&session);
        QVERIFY(!login->exec());
    }

    void testApopLogin_data()
    {
        QTest::addColumn<QString>("challenge");
        QTest::addColumn<bool>("serverSupportsApop");
        QTest::addColumn<bool>("serverAccepts");
        QTest::addColumn<bool>("success");

        QTest::newRow("apop_success") << QStringLiteral("<1234.5678@localhost>") << true << true << true;
        QTest::newRow("apop_unsupported") << QString() << false << false << false;
        QTest::newRow("apop_rejected") << QStringLiteral("<1234.5678@localhost>") << true << false << false;
    }

    void testApopLogin()
    {
        QFETCH(QString, challenge);
        QFETCH(bool, serverSupportsApop);
        QFETCH(bool, serverAccepts);
        QFETCH(bool, success);

        QList<QByteArray> scenario;
        if (serverSupportsApop) {
            scenario << FakeServer::apopGreeting(challenge.toLatin1());

            QCryptographicHash hash(QCryptographicHash::Md5);
            hash.addData(challenge.toLatin1());
            hash.addData("password");
            const QByteArray expectedDigest = hash.result().toHex();

            scenario << "C: APOP user " + expectedDigest;
            if (serverAccepts) {
                scenario << "S: +OK maildrop ready";
            } else {
                scenario << "S: -ERR invalid credentials";
                scenario << "C: QUIT";
                scenario << "S: +OK";
            }
        } else {
            scenario << FakeServer::greeting();
            scenario << "C: QUIT";
            scenario << "S: +OK";
        }

        FakeServer fakeServer;
        fakeServer.setScenario(scenario);
        fakeServer.startAndWait();

        Pop3Settings settings;
        settings.setHost(QStringLiteral("127.0.0.1"));
        settings.setPort(fakeServer.port());
        settings.setLogin(QStringLiteral("user"));
        settings.setAuthenticationMethod(MailTransport::Transport::APOP);

        KPOP::Session session(settings, QStringLiteral("password"));

        auto login = new KPOP::LoginJob(&session);
        bool result = login->exec();

        QCOMPARE(result, success);
        if (success) {
            QVERIFY(fakeServer.isAllScenarioDone());
        }
    }

    void testSaslLogin()
    {
        QList<QByteArray> scenario;
        scenario << FakeServer::greeting() << "C: AUTH PLAIN dXNlcgB1c2VyAHBhc3N3b3Jk"
                 << "S: +OK Logged in";

        FakeServer fakeServer;
        fakeServer.setScenario(scenario);
        fakeServer.startAndWait();

        Pop3Settings settings;
        settings.setHost(QStringLiteral("127.0.0.1"));
        settings.setPort(fakeServer.port());
        settings.setLogin(QStringLiteral("user"));
        settings.setAuthenticationMethod(MailTransport::Transport::EnumAuthenticationType::PLAIN);

        KPOP::Session session(settings, QStringLiteral("password"));

        auto login = new KPOP::LoginJob(&session);
        bool result = login->exec();

        QVERIFY(result);
        QVERIFY(fakeServer.isAllScenarioDone());
    }
};

QTEST_GUILESS_MAIN(LoginJobTest)

#include "loginjobtest.moc"
