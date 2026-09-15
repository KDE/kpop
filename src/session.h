/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#pragma once

#include "kpop_export.h"
#include "pop3protocol.h"
#include "pop3settings.h"

#include <KJob>
#include <KMime/Message>

namespace KPOP
{
class KPOP_EXPORT Session : public QObject
{
    Q_OBJECT
public:
    explicit Session(const Pop3Settings &settings, const QString &password);
    ~Session() override;

    // Warning: this object lives in a different thread
    // Do not make direct method calls to it
    POP3Protocol *getProtocol() const;

    void abortCurrentJob();
    void closeSession();

    // Sets the current BaseJob that is using the session.
    void setCurrentJob(KJob *job);

private:
    void handleSslError(const KSslErrorUiData &);

    std::unique_ptr<POP3Protocol> mProtocol;
    KJob *mCurrentJob = nullptr;
    std::unique_ptr<QThread> mThread;
};
}
