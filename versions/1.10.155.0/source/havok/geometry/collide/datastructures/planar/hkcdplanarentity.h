#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/geometry/collide/datastructures/planar/predicates/hkcdplanargeometrypredicates.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkcdPlanarEntity;
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;
struct hkGeometry;
struct hkInternalClassMember;
template <class T, T U, class V> struct hkHandle;
namespace hkcdPlanarGeometryPrimitives { struct PlaneIdDiscriminant; }

class hkcdPlanarEntityDebugger : public hkReferencedObject {
public:
    virtual void addTrace(const char *, const hkcdPlanarEntity *);
    virtual int addGeometry(const char *, const hkGeometry *);
    HK_DECLARE_CLASS_ALLOCATOR(hkcdPlanarEntityDebugger);
    hkcdPlanarEntityDebugger();
};

class hkcdPlanarEntity : public hkReferencedObject {
public:
    typedef hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;
    typedef hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
    typedef hkcdPlanarGeometryPredicates::OrientationCacheBase<12> OrientationCache;
    typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;
    virtual void extractGeometry(hkGeometry &) const {}
    HK_DECLARE_CLASS_ALLOCATOR(hkcdPlanarEntity);
    static const hkClass &staticClass();
    hkcdPlanarEntity(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_debugger(flag) {}
    hkcdPlanarEntity(const hkcdPlanarEntity &);
    hkcdPlanarEntity(hkcdPlanarEntityDebugger *);
    const hkcdPlanarEntityDebugger *getDebugger() const;
    hkcdPlanarEntityDebugger *accessDebugger();
protected:
    void addTrace(const char *) const;
public:
    static const hkInternalClassMember Members[];
protected:
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};
