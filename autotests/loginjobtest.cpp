/*
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: GPL-2.0-or-later
*/

#include <klocalizedstring.h>

#include "kpop/error.h"
#include "kpop/loginjob.h"
#include "kpop/session.h"
#include "kpoptest/fakeserver.h"

#include <QTest>

class LoginJobTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void testInit()
    {
        i18n("LoginJobTest"); // Since i18n is lazy-initialized, make sure it does not get init in another thread (avoids some warnings)
    }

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
                 << "S: +OK logged in"
                 << "C: QUIT"
                 << "S: +OK";
        QTest::newRow("success") << QStringLiteral("user") << QStringLiteral("password") << scenario << true << 0;

        scenario.clear();
        scenario << FakeServer::greeting() << "C: USER user"
                 << "S: +OK user ok"
                 << "C: PASS wrong"
                 << "S: -ERR invalid password"
                 << "C: QUIT"
                 << "S: +OK";
        QTest::newRow("wrong_password") << QStringLiteral("user") << QStringLiteral("wrong") << scenario << false << static_cast<int>(KPOP::LoginError);

        scenario.clear();
        scenario << FakeServer::greeting() << "C: USER wronguser"
                 << "S: -ERR user unknown"
                 << "C: QUIT"
                 << "S: +OK";
        QTest::newRow("wrong_user") << QStringLiteral("wronguser") << QStringLiteral("password") << scenario << false << static_cast<int>(KPOP::LoginError);

        scenario.clear();
        scenario << "S: -ERR system unavailable" << "X";
        QTest::newRow("bad_greeting") << QStringLiteral("user") << QStringLiteral("password") << scenario << false << static_cast<int>(KPOP::ConnectionError);

        scenario.clear();
        scenario << FakeServer::greeting() << "C: USER user"
                 << "S: +OK user ok"
                 << "C: PASS password"
                 << "S: -ERR [IN-USE] mailbox locked"
                 << "C: QUIT"
                 << "S: +OK";
        QTest::newRow("in_use") << QStringLiteral("user") << QStringLiteral("password") << scenario << false << static_cast<int>(KPOP::MailboxInUseError);

        scenario.clear();
        scenario << FakeServer::greeting() << "C: USER user"
                 << "S: +OK user ok"
                 << "C: PASS password"
                 << "S: -ERR [LOGIN-DELAY] wait a bit"
                 << "C: QUIT"
                 << "S: +OK";
        QTest::newRow("login_delay") << QStringLiteral("user") << QStringLiteral("password") << scenario << false << static_cast<int>(KPOP::LoginDelayError);

        scenario.clear();
        scenario << FakeServer::greeting() << "C: USER user"
                 << "S: +OK user ok"
                 << "C: PASS password"
                 << "S: -ERR [SYS/TEMP] try later"
                 << "C: QUIT"
                 << "S: +OK";
        QTest::newRow("sys_temp") << QStringLiteral("user") << QStringLiteral("password") << scenario << false << static_cast<int>(KPOP::TemporaryServerError);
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

        KPOP::LoginJob *login;
        {
            KPOP::Session session;

            login = new KPOP::LoginJob(&session);
            login->setHost(QStringLiteral("127.0.0.1"));
            login->setPort(fakeServer.port());
            login->setUserName(user);
            login->setPassword(password);
            login->setAuthenticationMethod(KPOP::LoginJob::Clear);
            const bool result = login->exec();
            QCOMPARE(result, success);
        } // force destruction of the session, sending a QUIT that finishes the scenario

        if (!success) {
            QCOMPARE(login->error(), expectedError);
        } else {
            QVERIFY(fakeServer.isAllScenarioDone());
        }
    }

    void testWrongHostLogin()
    {
        KPOP::Session session;

        auto login = new KPOP::LoginJob(&session);
        login->setHost(QStringLiteral("127.0.0.1"));
        login->setPort(0); // Invalid port
        login->setUserName(QStringLiteral("user"));
        login->setPassword(QStringLiteral("password"));
        login->setAuthenticationMethod(KPOP::LoginJob::Clear);
        QVERIFY(!login->exec());
        QCOMPARE(login->error(), KPOP::ConnectionError);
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
            }
        } else {
            scenario << FakeServer::greeting();
        }
        scenario << "C: QUIT";
        scenario << "S: +OK";

        FakeServer fakeServer;
        fakeServer.setScenario(scenario);
        fakeServer.startAndWait();

        {
            KPOP::Session session;

            auto login = new KPOP::LoginJob(&session);
            login->setHost(QStringLiteral("127.0.0.1"));
            login->setPort(fakeServer.port());
            login->setUserName(QStringLiteral("user"));
            login->setPassword(QStringLiteral("password"));
            login->setAuthenticationMethod(KPOP::LoginJob::APOP);
            const bool result = login->exec();
            QCOMPARE(result, success);
        } // force destruction of the session, sending a QUIT that finishes the scenario

        if (success) {
            QVERIFY(fakeServer.isAllScenarioDone());
        }
    }

#ifndef Q_OS_WIN // SASL windows packaging being broken, the lib considers "PLAIN" as a non-supported authentication mechanism
    void testSaslLogin()
    {
        QList<QByteArray> scenario;
        scenario << FakeServer::greeting() << "C: AUTH PLAIN dXNlcgB1c2VyAHBhc3N3b3Jk"
                 << "S: +OK Logged in"
                 << "C: QUIT"
                 << "S: +OK";

        FakeServer fakeServer;
        fakeServer.setScenario(scenario);
        fakeServer.startAndWait();

        {
            KPOP::Session session;

            auto login = new KPOP::LoginJob(&session);
            login->setHost(QStringLiteral("127.0.0.1"));
            login->setPort(fakeServer.port());
            login->setUserName(QStringLiteral("user"));
            login->setPassword(QStringLiteral("password"));
            login->setAuthenticationMethod(KPOP::LoginJob::Plain);
            bool result = login->exec();
            QVERIFY(result);
        }
        QVERIFY(fakeServer.isAllScenarioDone());
    }
#endif // !Q_OS_WIN
};

QTEST_GUILESS_MAIN(LoginJobTest)

#include "loginjobtest.moc"
