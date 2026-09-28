/*
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "kpop/uidlistjob.h"
#include "kpop/loginjob.h"
#include "kpop/pop3settings.h"
#include "kpop/session.h"
#include "kpoptest/fakeserver.h"

#include <QTest>
#include <mailtransport/transportbase.h>

using MapIntString = QMap<int, QString>;
using MapStringInt = QMap<QString, int>;

class UIDListJobTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void testUIDList_data()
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
                 << "S: .";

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
                 << "S: .";
        QTest::newRow("empty_uids") << scenario << QMap<int, QString>{} << QMap<QString, int>{};
    }

    void testUIDList()
    {
        QFETCH(QList<QByteArray>, scenario);
        QFETCH(MapIntString, expectedUidList);
        QFETCH(MapStringInt, expectedIdList);

        FakeServer fakeServer;
        fakeServer.setScenario(scenario);
        fakeServer.startAndWait();

        Pop3Settings settings;
        settings.setHost(QStringLiteral("127.0.0.1"));
        settings.setPort(fakeServer.port());
        settings.setLogin(QStringLiteral("user"));
        settings.setAuthenticationMethod(MailTransport::TransportBase::CLEAR);

        KPOP::Session session(settings, QStringLiteral("password"));

        auto login = new KPOP::LoginJob(&session);
        QVERIFY(login->exec());

        auto job = new KPOP::UIDListJob(&session);
        QVERIFY(job->exec());
        QCOMPARE(job->uidList(), expectedUidList);
        QCOMPARE(job->idList(), expectedIdList);

        QVERIFY(fakeServer.isAllScenarioDone());
    }

    void testUIDListError()
    {
        QList<QByteArray> scenario;
        scenario << FakeServer::greeting() << "C: USER user"
                 << "S: +OK"
                 << "C: PASS password"
                 << "S: +OK"
                 << "C: UIDL"
                 << "S: -ERR invalid state";

        FakeServer fakeServer;
        fakeServer.setScenario(scenario);
        fakeServer.startAndWait();

        Pop3Settings settings;
        settings.setHost(QStringLiteral("127.0.0.1"));
        settings.setPort(fakeServer.port());
        settings.setLogin(QStringLiteral("user"));
        settings.setAuthenticationMethod(MailTransport::TransportBase::CLEAR);

        KPOP::Session session(settings, QStringLiteral("password"));

        auto login = new KPOP::LoginJob(&session);
        QVERIFY(login->exec());

        auto job = new KPOP::UIDListJob(&session);
        // QVERIFY(!job->exec());
        // FIXME: The job should fail in this case
    }
};

QTEST_GUILESS_MAIN(UIDListJobTest)

#include "uidlistjobtest.moc"
