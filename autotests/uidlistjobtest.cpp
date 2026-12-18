/*
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: GPL-2.0-or-later
*/

#include <klocalizedstring.h>

#include "kpop/loginjob.h"
#include "kpop/session.h"
#include "kpop/uidlistjob.h"
#include "kpoptest/fakeserver.h"

#include <QTest>

using MapIntString = QMap<int, QString>;
using MapStringInt = QMap<QString, int>;

class UidListJobTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void testInit()
    {
        i18n("UidListJobTest"); // Since i18n is lazy-initialized, make sure it does not get init in another thread (avoids some warnings)
    }

    void testUidList_data()
    {
        QTest::addColumn<QList<QByteArray>>("scenario");
        QTest::addColumn<MapIntString>("expectedUidList");
        QTest::addColumn<MapStringInt>("expectedIdList");

        QList<QByteArray> scenario;
        scenario << FakeServer::greeting() << "C: USER user"
                 << "S: +OK"
                 << "C: PASS password"
                 << "S: +OK"
                 << "C: UIDL"
                 << "S: +OK 3 messages"
                 << "S: 1 uid-111"
                 << "S: 2 uid-222"
                 << "S: 3 uid-333"
                 << "S: ."
                 << "C: QUIT"
                 << "S: +OK";

        QMap<int, QString> uidList;
        uidList[1] = QStringLiteral("uid-111");
        uidList[2] = QStringLiteral("uid-222");
        uidList[3] = QStringLiteral("uid-333");

        QMap<QString, int> idList;
        idList[QStringLiteral("uid-111")] = 1;
        idList[QStringLiteral("uid-222")] = 2;
        idList[QStringLiteral("uid-333")] = 3;

        QTest::newRow("multiple_uids") << scenario << uidList << idList;

        scenario.clear();
        scenario << FakeServer::greeting() << "C: USER user"
                 << "S: +OK"
                 << "C: PASS password"
                 << "S: +OK"
                 << "C: UIDL"
                 << "S: +OK 0 messages"
                 << "S: ."
                 << "C: QUIT"
                 << "S: +OK";
        QTest::newRow("empty_uids") << scenario << QMap<int, QString>{} << QMap<QString, int>{};
    }

    void testUidList()
    {
        QFETCH(QList<QByteArray>, scenario);
        QFETCH(MapIntString, expectedUidList);
        QFETCH(MapStringInt, expectedIdList);

        FakeServer fakeServer;
        fakeServer.setScenario(scenario);
        fakeServer.startAndWait();

        KPOP::UidListJob *job;
        {
            KPOP::Session session;

            auto login = new KPOP::LoginJob(&session);
            login->setHost(QStringLiteral("127.0.0.1"));
            login->setPort(fakeServer.port());
            login->setUserName(QStringLiteral("user"));
            login->setPassword(QStringLiteral("password"));
            login->setAuthenticationMethod(KPOP::LoginJob::Clear);
            QVERIFY(login->exec());

            job = new KPOP::UidListJob(&session);
            QVERIFY(job->exec());
        } // force destruction of the session, sending a QUIT that finishes the scenario
        QCOMPARE(job->uidById(), expectedUidList);
        QCOMPARE(job->idByUid(), expectedIdList);

        QVERIFY(fakeServer.isAllScenarioDone());
    }

    void testUidListError()
    {
        QList<QByteArray> scenario;
        scenario << FakeServer::greeting() << "C: USER user"
                 << "S: +OK"
                 << "C: PASS password"
                 << "S: +OK"
                 << "C: UIDL"
                 << "S: -ERR invalid state"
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

        auto job = new KPOP::UidListJob(&session);
        QVERIFY(!job->exec());
    }
};

QTEST_GUILESS_MAIN(UidListJobTest)

#include "uidlistjobtest.moc"
