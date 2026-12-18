/*
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: GPL-2.0-or-later
*/

#include <klocalizedstring.h>

#include "kpop/deletejob.h"
#include "kpop/loginjob.h"
#include "kpop/session.h"
#include "kpoptest/fakeserver.h"

#include <QTest>

class DeleteJobTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void testInit()
    {
        i18n("DeleteJobTest"); // Since i18n is lazy-initialized, make sure it does not get init in another thread (avoids some warnings)
    }

    void testDelete_data()
    {
        QTest::addColumn<QList<QByteArray>>("scenario");
        QTest::addColumn<QList<int>>("deleteIds");
        QTest::addColumn<QList<int>>("expectedDeletedIds");

        QList<QByteArray> scenario;
        scenario << FakeServer::greeting() << "C: USER user"
                 << "S: +OK"
                 << "C: PASS password"
                 << "S: +OK"
                 << "C: DELE 1"
                 << "S: +OK message deleted"
                 << "C: QUIT"
                 << "S: +OK";

        QTest::newRow("single_message") << scenario << QList<int>{1};

        scenario.clear();
        scenario << FakeServer::greeting() << "C: USER user"
                 << "S: +OK"
                 << "C: PASS password"
                 << "S: +OK"
                 << "C: DELE 1"
                 << "S: +OK 1 deleted"
                 << "C: DELE 2"
                 << "S: +OK 2 deleted"
                 << "C: DELE 3"
                 << "S: +OK 3 deleted"
                 << "C: QUIT"
                 << "S: +OK";

        QTest::newRow("multiple_messages") << scenario << QList<int>{1, 2, 3};
    }

    void testDelete()
    {
        QFETCH(QList<QByteArray>, scenario);
        QFETCH(QList<int>, deleteIds);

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
            login->setAuthenticationMethod(KPOP::LoginJob::Clear);
            QVERIFY(login->exec());

            auto job = new KPOP::DeleteJob(&session);
            job->setDeleteIds(deleteIds);
            QVERIFY(job->exec());
            QCOMPARE(job->deletedIds(), deleteIds);
        } // force destruction of the session, sending a QUIT that finishes the scenario

        fakeServer.quit();
        QVERIFY(fakeServer.isAllScenarioDone());
    }

    void testDeleteError()
    {
        QList<QByteArray> scenario;
        scenario << FakeServer::greeting() << "C: USER user"
                 << "S: +OK"
                 << "C: PASS password"
                 << "S: +OK"
                 << "C: DELE 99"
                 << "S: -ERR message 99 already deleted"
                 << "C: QUIT"
                 << "S: +OK";

        FakeServer fakeServer;
        fakeServer.setScenario(scenario);
        fakeServer.startAndWait();

        KPOP::Session session;

        auto login = new KPOP::LoginJob(&session);
        login->setHost(QStringLiteral("127.0.0.1"));
        login->setPort(fakeServer.port());
        login->setUserName(QStringLiteral("user"));
        login->setPassword(QStringLiteral("password"));
        login->setAuthenticationMethod(KPOP::LoginJob::Clear);
        QVERIFY(login->exec());

        auto job = new KPOP::DeleteJob(&session);
        job->setDeleteIds({99});
        QVERIFY(!job->exec());
    }
};

QTEST_GUILESS_MAIN(DeleteJobTest)

#include "deletejobtest.moc"
