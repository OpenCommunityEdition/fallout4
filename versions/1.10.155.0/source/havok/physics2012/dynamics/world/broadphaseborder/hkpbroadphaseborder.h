#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/dynamics/phantom/hkpphantomoverlaplistener.h"
#include "havok/physics2012/dynamics/world/hkpworldcinfo.h"
#include "havok/physics2012/dynamics/world/listener/hkpworlddeletionlistener.h"
#include "havok/physics2012/dynamics/world/listener/hkpworldpostsimulationlistener.h"

class hkpEntity;
class hkpPhantom;
class hkpWorld;
struct hkContainerHeapAllocator;
struct hkpCollidableAddedEvent;
struct hkpCollidableRemovedEvent;

class hkpBroadPhaseBorder : public hkReferencedObject, protected hkpWorldDeletionListener, protected hkpPhantomOverlapListener, protected hkpWorldPostSimulationListener {
public:
    virtual void maxPositionExceededCallback(hkpEntity *);
    virtual void deactivate();
    HK_DECLARE_CLASS_ALLOCATOR(hkpBroadPhaseBorder);
    hkpBroadPhaseBorder(hkpWorld *, hkpWorldCinfo::BroadPhaseBorderBehaviour, hkBool);
    virtual ~hkpBroadPhaseBorder();
    virtual void collidableAddedCallback(const hkpCollidableAddedEvent &);
    virtual void collidableRemovedCallback(const hkpCollidableRemovedEvent &);
    virtual void postSimulationCallback(hkpWorld *);
    virtual void worldDeletedCallback(hkpWorld *);
    hkpWorld *m_world;
    hkpPhantom *m_phantoms[6];
    hkpWorldCinfo::BroadPhaseBorderBehaviour m_type;
    hkBool m_postponeAndSortCallbacks;
    hkArray<hkpEntity *, hkContainerHeapAllocator> m_entitiesExitingBroadPhase;
};
