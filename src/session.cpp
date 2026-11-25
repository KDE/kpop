/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#include <QCoreApplication>
#include <QThread>

#include "kpop_debug.h"
#include "pop3protocol_p.h"
#include "session_p.h"

using namespace KPOP;

SessionPrivate::SessionPrivate(Session *q)
    : q_ptr(q)
    , mProtocol(std::make_unique<POP3Protocol>())
    , mThread(new QThread)
{
    QObject::connect(
        mProtocol.get(),
        &POP3Protocol::sslError,
        q_ptr,
        [this](const QSslSocket *socket) {
            handleSslError(socket);
        },
        Qt::BlockingQueuedConnection);
    mProtocol->moveToThread(mThread.get());
    mThread->start();
}

Session::Session(QObject *parent)
    : QObject(parent)
    , d(std::make_unique<SessionPrivate>(this))
{
    qRegisterMetaType<Result>();
}

SessionPrivate::~SessionPrivate()
{
    QMetaObject::invokeMethod(mProtocol.get(), [this]() {
        Q_ASSERT(QThread::currentThread() != qApp->thread());
        mProtocol.reset();
        mThread->quit();
    });
    mThread->wait();
}

Session::~Session() = default;

bool Session::pipelining() const
{
    return d->mPipelining;
}

void Session::setPipelining(const bool value)
{
    d->mPipelining = value;
}

void SessionPrivate::setCurrentJob(KJob *job)
{
    mCurrentJob = job;
}

void SessionPrivate::handleSslError(const QSslSocket *socket)
{
    const bool cont = uiProxy && uiProxy->ignoreSslError(socket);
    mProtocol->setContinueAfterSslError(cont);
}

POP3Protocol *SessionPrivate::getProtocol() const
{
    return mProtocol.get();
}

void Session::abortCurrentJob()
{
    // This is never the case anymore, since all jobs are sync
    if (d->mCurrentJob) {
        d->mCurrentJob->kill(KJob::Quietly);
        d->mCurrentJob = nullptr;
    }
}

void Session::setUiProxy(const SessionUiProxy::Ptr &proxy)
{
    d->uiProxy = proxy;
}

void Session::closeSession()
{
    QMetaObject::invokeMethod(d->mProtocol.get(), [this]() {
        Q_ASSERT(QThread::currentThread() != qApp->thread());
        d->mProtocol->closeConnection();
    });
}
