/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#pragma once

#include "kpop_export.h"
#include "sessionuiproxy.h"

#include <KJob>
#include <KMime/Message>

namespace KPOP
{
class SessionPrivate;
class BaseJob;
class BaseJobPrivate;
class KPOP_EXPORT Session : public QObject
{
    Q_OBJECT
    friend class BaseJob;
    friend class BaseJobPrivate;

public:
    explicit Session();
    ~Session() override;

    [[nodiscard]] bool pipelining() const;
    void setPipelining(bool value);

    void abortCurrentJob();
    void closeSession();
    void setUiProxy(const SessionUiProxy::Ptr &proxy);

private:
    SessionPrivate *const d;
};
}
