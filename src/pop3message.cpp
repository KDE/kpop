/*
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#include "pop3message.h"

namespace KPOP
{
class Pop3MessagePrivate
{
public:
    int mId = 0;
    int mSize = 0;
};

Pop3Message::Pop3Message()
    : d(new Pop3MessagePrivate())
{
}

Pop3Message::Pop3Message(const int id, const int size)
    : Pop3Message()
{
    d->mId = id;
    d->mSize = size;
}

Pop3Message::~Pop3Message() = default;

bool Pop3Message::operator==(const Pop3Message &other) const
{
    return id() == other.id() && size() == other.size();
}

int Pop3Message::id() const
{
    return d->mId;
}

int Pop3Message::size() const
{
    return d->mSize;
}

bool Pop3Message::isValid() const
{
    return d->mId >= 1;
}
}
