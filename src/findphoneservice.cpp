/*
 * Copyright (C) 2026 AsteroidOS
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#include "findphoneservice.h"
#include <QDebug>
#include <QDBusMessage>

FindPhoneRingChrc::FindPhoneRingChrc(QDBusConnection bus, int index, Service *service)
    : Characteristic(bus, index, FINDPHONE_RING_UUID,
                     {"encrypt-authenticated-notify"},
                     service)
{
    m_value.resize(1);
    connect(this, SIGNAL(valueChanged()), this, SLOT(emitPropertiesChanged()));
}

void FindPhoneRingChrc::sendRingCommand(bool ring)
{
    /* This is a command, not a state: the phone owns looping, timing out and
     * stopping, so always notify even when the value did not change. */
    m_value[0] = ring ? 1 : 0;
    emit valueChanged();
    qDebug() << "FindPhone: Sent ring command" << (ring ? "ON" : "OFF");
}

void FindPhoneRingChrc::emitPropertiesChanged()
{
    QDBusConnection connection = QDBusConnection::systemBus();
    QDBusMessage message = QDBusMessage::createSignal(getPath().path(),
                                                      "org.freedesktop.DBus.Properties",
                                                      "PropertiesChanged");

    QVariantMap changedProperties;
    changedProperties[QStringLiteral("Value")] = QVariant(m_value);

    QList<QVariant> arguments;
    arguments << QVariant(GATT_CHRC_IFACE) << QVariant(changedProperties) << QVariant(QStringList());
    message.setArguments(arguments);

    if (!connection.send(message)) {
        qDebug() << "FindPhone: Failed to send DBus property notification signal";
    }
}

FindPhoneService::FindPhoneService(int index, QDBusConnection bus, QObject *parent)
    : Service(bus, index, FINDPHONE_UUID, parent)
{
    m_ringChrc = new FindPhoneRingChrc(bus, 0, this);
    addCharacteristic(m_ringChrc);
}

void FindPhoneService::sendRingCommand(bool ring)
{
    if (m_ringChrc) {
        m_ringChrc->sendRingCommand(ring);
    }
}

FindPhone::FindPhone(FindPhoneService *service, QObject *parent)
    : QObject(parent), m_service(service)
{
}

void FindPhone::ringPhone(bool ring)
{
    if (m_service) {
        m_service->sendRingCommand(ring);
    }
}
