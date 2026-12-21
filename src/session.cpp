/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#include <QCoreApplication>
#include <QThread>

#include "pop3protocol_p.h"
#include "session_p.h"

using namespace KPOP;

SessionPrivate::SessionPrivate(const QString &host, quint16 port, Session *q)
    : q_ptr(q)
    , mHost(host)
    , mPort(port)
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

Session::Session(const QString &hostName, quint16 port, QObject *parent)
    : QObject(parent)
    , d(std::make_unique<SessionPrivate>(hostName, port, this))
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

QString Session::hostName() const
{
    return d->mHost;
}

quint16 Session::port() const
{
    return d->mPort;
}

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
    // Dont use d in lambda, we could be executing between ~Session() and
    // ~SessionPrivate()'s lambda with d being reset to nullptr.
    // Eg. libc++'s unique_ptr reset() sets to null BEFORE calling deleter, here
    // ~SessionPrivate()
    POP3Protocol *protocol = d->mProtocol.get();
    QMetaObject::invokeMethod(protocol, [protocol]() {
        Q_ASSERT(QThread::currentThread() != qApp->thread());
        protocol->closeConnection();
    });
}
