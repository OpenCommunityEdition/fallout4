#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/geometry/internal/types/hkcdmanifold4.h"
#include "havok/physics/physics/dynamics/world/events/hknpevents.h"

class hkOstream;
class hknpWorld;
struct hknpBodyId;
struct hknpManifoldCollisionCache;

struct hknpManifoldStatusEvent : public hknpBinaryBodyEvent {
    enum Status {
        MANIFOLD_CREATED,
        MANIFOLD_DESTROYED,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpManifoldStatusEvent);
    hknpManifoldStatusEvent(hknpBodyId bodyIdA, unsigned int shapeKeyA, hknpBodyId bodyIdB, unsigned int shapeKeyB, hknpManifoldCollisionCache *manifoldCache, Status status);
    unsigned int involvesTriggerMaterial() const;
    const char *getStatusAsString() const;
    void printCommand(hknpWorld *, hkOstream &) const;
    unsigned int m_shapeKeys[2];
    hkEnum<Status, unsigned char> m_status;
    hknpManifoldCollisionCache *m_manifoldCache;
};

struct hknpManifoldProcessedEvent : public hknpBinaryBodyEvent {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpManifoldProcessedEvent);
    hknpManifoldProcessedEvent(hknpBodyId bodyIdA, unsigned int shapeKeyA, hknpBodyId bodyIdB, unsigned int shapeKeyB);
    unsigned int involvesTriggerMaterial() const;
    unsigned int wasManifoldReused() const { return m_manifold.m_numPoints == -1; }
    int getNumContactPoints() const;
    void getManifold(const hknpWorld &, hkcdManifold4 &) const;
    void flip();
    void printCommand(hknpWorld *, hkOstream &) const;
    unsigned int m_shapeKeys[2];
    unsigned char m_isNewManifold;
    unsigned char m_flipped;
    hknpManifoldCollisionCache *m_manifoldCache;
protected:
    hkcdManifold4 m_manifold;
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
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpTriggerEvent);
    hknpTriggerEvent(hknpBodyId bodyIdA, unsigned int shapeKeyA, hknpBodyId bodyIdB, unsigned int shapeKeyB, Source source, Status status)
        : hknpBinaryBodyEvent(hknpEventType::TRIGGER, sizeof(hknpTriggerEvent), bodyIdA, bodyIdB), m_source(source), m_status(status) {
        m_shapeKeys[0] = shapeKeyA;
        m_shapeKeys[1] = shapeKeyB;
    }
    hknpTriggerEvent(hknpBodyId, hknpBodyId, Source, Status);
    void printCommand(hknpWorld *, hkOstream &) const;
    hkEnum<Source, unsigned char> m_source;
    hkEnum<Status, unsigned char> m_status;
    unsigned int m_shapeKeys[2];
};

#include "havok/physics/physics/collide/event/hknpcollideevents.inl"
