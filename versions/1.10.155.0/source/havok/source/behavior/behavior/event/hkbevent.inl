#pragma once
#include "havok/source/behavior/behavior/event/hkbeventpayload.h"

inline int hkbEventBase::getId() const {
    return m_id;
}

inline void hkbEventBase::setId(int id) {
    m_id = id;
}

inline int hkbEventBase::operator==(const hkbEventBase e) const {
    return m_id == e.m_id;
}

inline bool hkbEventBase::isValid() const {
    return m_id != EVENT_ID_NULL;
}

inline hkbEventPayload * hkbEventBase::getPayload() const {
    return m_payload;
}

inline hkbNode * hkbEvent::getSender() const {
    return m_sender;
}

inline void hkbEvent::setPayload(hkbEventPayload * payload) {
    m_payload = payload;
}

__forceinline void hkbEventProperty::setPayload(hkbEventPayload * payload) {
    if (payload)
        payload->addReference();
    if (m_payload)
        m_payload->removeReference();
    m_payload = payload;
}

inline hkbEventProperty::hkbEventProperty(const hkbEventProperty & id) : hkbEventBase(id.m_id) {
    setPayload(id.m_payload);
}

inline hkbEventProperty::hkbEventProperty(const hkbEventBase & id) : hkbEventBase(id.m_id) {
    setPayload(id.m_payload);
}

inline hkbEventProperty::hkbEventProperty(int id, hkbEventPayload * payload) : hkbEventBase(id) {
    setPayload(payload);
}

inline hkbEventProperty::~hkbEventProperty() {
    if (m_payload)
        m_payload->removeReference();
    m_payload = 0;
}

inline void hkbEventProperty::operator=(const hkbEventProperty & e) {
    m_id = e.m_id;
    setPayload(e.m_payload);
}
