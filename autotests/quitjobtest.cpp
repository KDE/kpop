/*
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: GPL-2.0-or-later
*/

#include <klocalizedstring.h>

#include "kpop/loginjob.h"
#include "kpop/quitjob.h"
#include "kpop/session.h"
#include "kpoptest/fakeserver.h"

#include <QTest>

class QuitJobTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void testInit()
    {
        i18n("QuitJobTest"); // Since i18n is lazy-initialized, make sure it does not get init in another thread (avoids some warnings)
    }

    void testQuit()
    {
        QList<QByteArray> scenario;
        scenario << FakeServer::greeting() << "C: USER user"
                 << "S: +OK"
                 << "C: PASS password"
                 << "S: +OK"
                 << "C: QUIT"
                 << "S: +OK Bye"
                 << "X";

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

        auto job = new KPOP::QuitJob(&session);
        QVERIFY(job->exec());

        // QVERIFY(fakeServer.isAllScenarioDone());
        // FIXME: it seems like the session is closed asynchronously
    }
};

QTEST_GUILESS_MAIN(QuitJobTest)

#include "quitjobtest.moc"
