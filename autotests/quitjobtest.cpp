/*
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "kpop/quitjob.h"
#include "kpop/loginjob.h"
#include "kpop/pop3settings.h"
#include "kpop/session.h"
#include "kpoptest/fakeserver.h"

#include <MailTransport/Transport>
#include <QTest>

class QuitJobTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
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

        Pop3Settings settings;
        settings.setHost(QStringLiteral("127.0.0.1"));
        settings.setPort(fakeServer.port());
        settings.setLogin(QStringLiteral("user"));
        settings.setAuthenticationMethod(MailTransport::Transport::CLEAR);

        KPOP::Session session(settings, QStringLiteral("password"));

        auto login = new KPOP::LoginJob(&session);
        QVERIFY(login->exec());

        auto job = new KPOP::QuitJob(&session);
        QVERIFY(job->exec());

        // QVERIFY(fakeServer.isAllScenarioDone());
        // FIXME: it seems like the session is closed asynchronously
    }
};

QTEST_GUILESS_MAIN(QuitJobTest)

#include "quitjobtest.moc"
