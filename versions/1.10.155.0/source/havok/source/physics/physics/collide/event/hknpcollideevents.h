#pragma once
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/geometry/internal/types/hkcdmanifold4.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"

class hkOstream;
class hknpWorld;
struct hknpBodyId;
struct hknpManifoldCollisionCache;

struct hknpManifoldStatusEvent : public hknpBinaryBodyEvent {
    enum Status {
        MANIFOLD_CREATED,
        MANIFOLD_DESTROYED,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpManifoldStatusEvent(hknpBodyId, unsigned int, hknpBodyId, unsigned int, hknpManifoldCollisionCache *, hknpManifoldStatusEvent::Status);
    unsigned int involvesTriggerMaterial() const;
    const char * getStatusAsString() const;
    void printCommand(hknpWorld *, hkOstream &) const;
    unsigned int m_shapeKeys[2];  // 0x10
    hkEnum<hknpManifoldStatusEvent::Status, unsigned char> m_status;  // 0x18
    hknpManifoldCollisionCache * m_manifoldCache;  // 0x20
};

struct hknpManifoldProcessedEvent : public hknpBinaryBodyEvent {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpManifoldProcessedEvent(hknpBodyId, unsigned int, hknpBodyId, unsigned int);
    unsigned int involvesTriggerMaterial() const;
    unsigned int wasManifoldReused() const;
    int getNumContactPoints() const;
    void getManifold(const hknpWorld &, hkcdManifold4 &) const;
    void flip();
    void printCommand(hknpWorld *, hkOstream &) const;
    unsigned int m_shapeKeys[2];  // 0x10
    unsigned char m_isNewManifold;  // 0x18
    unsigned char m_flipped;  // 0x19
    hknpManifoldCollisionCache * m_manifoldCache;  // 0x20
protected:
    hkcdManifold4 m_manifold;  // 0x30
};

struct hknpTriggerEvent : public hknpBinaryBodyEvent {
    enum Status {
        STATUS_ENTERED,
        STATUS_EXITED,
        STATUS_UPDATED,
    };
    enum Source {
        SOURCE_BROAD_PHASE,
        SOURCE_NARROW_PHASE,
        SOURCE_CONTACT_SOLVER,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpTriggerEvent(hknpBodyId, unsigned int, hknpBodyId, unsigned int, hknpTriggerEvent::Source, hknpTriggerEvent::Status);
    hknpTriggerEvent(hknpBodyId, hknpBodyId, hknpTriggerEvent::Source, hknpTriggerEvent::Status);
    void printCommand(hknpWorld *, hkOstream &) const;
    hkEnum<hknpTriggerEvent::Source, unsigned char> m_source;  // 0x10
    hkEnum<hknpTriggerEvent::Status, unsigned char> m_status;  // 0x11
    unsigned int m_shapeKeys[2];  // 0x14
};
