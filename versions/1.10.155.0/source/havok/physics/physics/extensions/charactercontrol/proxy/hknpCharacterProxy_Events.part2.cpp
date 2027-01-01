#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141a8bf10
// hknpCharacterProxy::onPostSolveSignal   hknpcharacterproxy_events.cpp:34
namespace f4m_141a8bf20 {
class Child_141a8bf20;

struct Parent_141a8bf20
{
    uint8_t unk00[0x100];
    Child_141a8bf20** children;
    uint32_t childCount;
};

class Child_141a8bf20
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50(Parent_141a8bf20* parent);
};

void hknpCharacterProxy_onPostSolveSignal(Parent_141a8bf20* parent)
{
    uint32_t count = parent->childCount;
    if (count == 0)
        return;

    int index = (int)(count - 1);
    for (; index >= 0; --index)
    {
        Child_141a8bf20* child = parent->children[index];
        child->unk50(parent);
    }
}
}   // namespace f4m_141a8bf20

// @f4 0x141a8bf60
// hknpCharacterProxyInternals::fireContactAdded   hknpcharacterproxy_events.cpp:58
namespace f4m_141a8bf70 {
class Listener_141a8bf70
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(void* owner, void* arg);
};

struct ListenerOwner_141a8bf70
{
    uint8_t unk000[0x100];
    Listener_141a8bf70** listeners;   
    uint32_t count;         
};

void hknpCharacterProxyInternals_fireContactAdded(ListenerOwner_141a8bf70* owner, void* arg)
{
    uint32_t count = owner->count;
    if (count == 0)
        return;

    for (int i = (int)(count - 1); i >= 0; --i)
    {
        Listener_141a8bf70* listener = owner->listeners[i];
        listener->unk28(owner, arg);
    }
}
}   // namespace f4m_141a8bf70

// @f4 0x141a8bfd0
// hknpCharacterProxyInternals::fireContactRemoved   hknpcharacterproxy_events.cpp:69
namespace f4m_141a8bfe0 {
struct hknpCharacterProxyListener {
    void* vtable;
};

struct hknpCharacterProxy {
    struct Contact {
        char pad_0[64];
    };
    char pad_0[0x100];
    hknpCharacterProxyListener** m_listeners;
    int m_listener_count;
};

struct hknpCharacterProxyInternals : hknpCharacterProxy {
    void fireContactRemoved(const hknpCharacterProxy::Contact& contact) const; // src: PC_PDB_2019 0x141a8bfe0
};

void hknpCharacterProxyInternals::fireContactRemoved(const hknpCharacterProxy::Contact& contact) const {
    int size = this->m_listener_count;
    if (size != 0) {
        for (__int64 i = size - 1; i >= 0; --i) {
            hknpCharacterProxyListener* listener = this->m_listeners[i];
            void** vtbl = (void**)listener->vtable;
            ((void(*)(hknpCharacterProxyListener*, const hknpCharacterProxyInternals*, const hknpCharacterProxy::Contact*))vtbl[0x30 / 8])(listener, this, &contact);
        }
    }
}
}   // namespace f4m_141a8bfe0

// @f4 0x141a8c040
// hknpCharacterProxyInternals::fireConstraintsProcessed   hknpcharacterproxy_events.cpp:102
namespace f4m_141a8c050 {
struct Listener_141a8c050
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* owner, void* arg1, void* arg2);
};

struct Owner_141a8c050
{
    char unk000[0x100];
    Listener_141a8c050** listeners;  
    uint32_t listenerCount;          
};

void hknpCharacterProxyInternals_fireConstraintsProcessed(Owner_141a8c050* owner, void* arg1, void* arg2)
{
    uint32_t count = owner->listenerCount;
    if (count == 0)
        return;

    int index = (int)(count - 1);
    for (; index >= 0; --index)
    {
        Listener_141a8c050* listener = owner->listeners[index];
        listener->unk20(owner, arg1, arg2);
    }
}
}   // namespace f4m_141a8c050

// @f4 0x141a8c0b0
// hknpCharacterProxyInternals::fireCharacterInteraction   hknpcharacterproxy_events.cpp:80
namespace f4m_141a8c0c0 {
struct Listener_141a8c0c0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(void* owner, void* arg1, void* arg2);
};

struct Owner_141a8c0c0
{
    char unk000[0x100];
    Listener_141a8c0c0** listeners;
    uint32_t listenerCount;
};

void hknpCharacterProxyInternals_fireCharacterInteraction(Owner_141a8c0c0* owner, void* arg1, void* arg2)
{
    uint32_t count = owner->listenerCount;
    if (count == 0)
        return;

    int index = (int)(count - 1);
    for (; index >= 0; --index)
    {
        Listener_141a8c0c0* listener = owner->listeners[index];
        listener->unk38(owner, arg1, arg2);
    }
}
}   // namespace f4m_141a8c0c0

// @f4 0x141a8c120
// hknpCharacterProxyInternals::fireObjectInteraction   hknpcharacterproxy_events.cpp:91
namespace f4m_141a8c130 {
struct Listener_141a8c130 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40(void* owner, void* arg1, void* arg2);
};

struct Owner_141a8c130 {
    char unk00[0x100];
    Listener_141a8c130** listeners;
    uint32_t listenerCount;
};

void hknpCharacterProxyInternals_fireObjectInteraction(Owner_141a8c130* owner, void* arg1, void* arg2)
{
    uint32_t count = owner->listenerCount;
    if (count == 0)
        return;

    int index = (int)(count - 1);
    for (; index >= 0; --index) {
        Listener_141a8c130* listener = owner->listeners[index];
        listener->unk40(owner, arg1, arg2);
    }
}
}   // namespace f4m_141a8c130

// @f4 0x141a8c190
// hknpCharacterProxyInternals::fireShapeChanged   hknpcharacterproxy_events.cpp:113
namespace f4m_141a8c1a0 {
class Child_141a8c1a0;

struct Parent_141a8c1a0
{
    uint8_t field00[0x100];
    Child_141a8c1a0** children;
    uint32_t childCount;
};

class Child_141a8c1a0
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48(Parent_141a8c1a0* parent);
};

void hknpCharacterProxyInternals_fireShapeChanged(Parent_141a8c1a0* parent)
{
    uint32_t count = parent->childCount;
    if (count == 0)
        return;

    int index = (int)(count - 1);
    if (index < 0)
        return;

    do
    {
        Child_141a8c1a0* child = parent->children[index];
        child->unk48(parent);
        --index;
    } while (index >= 0);
}
}   // namespace f4m_141a8c1a0
