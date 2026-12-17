/*
 * Copyright (C) 2026 AsteroidOS
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#ifndef FINDPHONESERVICE_H
#define FINDPHONESERVICE_H

#include <QObject>
#include <QDBusConnection>
#include "service.h"
#include "characteristic.h"
#include "common.h"

class FindPhoneRingChrc : public Characteristic
{
    Q_OBJECT
    Q_PROPERTY(QByteArray Value READ getValue NOTIFY valueChanged)
public:
    FindPhoneRingChrc(QDBusConnection bus, int index, Service *service);

public slots:
    void StartNotify() {}
    void StopNotify() {}
    void sendRingCommand(bool ring);

signals:
    void valueChanged();

private slots:
    void emitPropertiesChanged();

private:
    QByteArray m_value;
    QByteArray getValue() { return m_value; }
};

class FindPhoneService : public Service
{
    Q_OBJECT
public:
    explicit FindPhoneService(int index, QDBusConnection bus, QObject *parent = nullptr);

    void sendRingCommand(bool ring);

private:
    FindPhoneRingChrc *m_ringChrc;
};

/* Small façade exposed on the session bus for the launcher. */
class FindPhone : public QObject
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.asteroidos.btsyncd.FindPhone")
public:
    explicit FindPhone(FindPhoneService *service, QObject *parent = nullptr);

public slots:
    void ringPhone(bool ring);

private:
    FindPhoneService *m_service;
};

#endif // FINDPHONESERVICE_H
