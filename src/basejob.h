/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#pragma once

#include "kpop_export.h"

#include <KJob>

#include <memory>

namespace KPOP
{
class BaseJobPrivate;
class Session;

/*!
 * \class KPOP::BaseJob
 * \inmodule KPOP
 * \inheaderfile KPOP/BaseJob
 *
 * \brief Base class for all POP3 jobs in KPOP.
 *
 * BaseJob provides the common functionality and infrastructure for all asynchronous
 * operations performed on a POP3 \l Session. It inherits from \l KJob.
 */
class KPOP_EXPORT BaseJob : public KJob
{
    Q_OBJECT
    Q_DECLARE_PRIVATE(BaseJob)
public:
    ~BaseJob() override;

    /*!
     * Returns the \l Session this job is associated with.
     */
    [[nodiscard]] Session *session() const;

protected:
    explicit BaseJob(std::unique_ptr<BaseJobPrivate> d);

    std::unique_ptr<BaseJobPrivate> d_ptr;
};
}
