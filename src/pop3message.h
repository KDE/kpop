/*
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#pragma once
#include "kpop_export.h"

namespace KPOP
{
class Pop3MessagePrivate;
class KPOP_EXPORT Pop3Message
{
public:
    explicit Pop3Message();
    explicit Pop3Message(int id, int size);
    ~Pop3Message();

    bool operator==(const Pop3Message &) const;

    [[nodiscard]] int id() const;
    [[nodiscard]] int size() const;

private:
    Pop3MessagePrivate *d;
};
}
