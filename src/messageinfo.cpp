/*
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#include "messageinfo.h"

#include <QSharedData>

namespace KPOP
{
class MessageInfoPrivate : public QSharedData
{
public:
    int mId = 0;
    int mSize = 0;
};

MessageInfo::MessageInfo()
    : d(new MessageInfoPrivate)
{
}

MessageInfo::MessageInfo(const int id, const int size)
    : MessageInfo()
{
    d->mId = id;
    d->mSize = size;
}

MessageInfo::~MessageInfo() = default;

MessageInfo::MessageInfo(const MessageInfo &other) = default;
MessageInfo &MessageInfo::operator=(const MessageInfo &other) = default;
MessageInfo::MessageInfo(MessageInfo &&other) noexcept = default;
MessageInfo &MessageInfo::operator=(MessageInfo &&other) noexcept = default;

bool MessageInfo::operator==(const MessageInfo &other) const
{
    return id() == other.id() && size() == other.size();
}

int MessageInfo::id() const
{
    return d->mId;
}

int MessageInfo::size() const
{
    return d->mSize;
}

bool MessageInfo::isValid() const
{
    return d->mId >= 1 && d->mSize >= 0;
}
}
