#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/geometry/collide/datastructures/planar/predicates/hkcdplanargeometrypredicates.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkcdPlanarEntity;
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;
struct hkGeometry;
struct hkInternalClassMember;
template <class T, int U, class V> struct hkHandle;
namespace hkcdPlanarGeometryPrimitives { class PlaneIdDiscriminant; }

class hkcdPlanarEntityDebugger : public hkReferencedObject {
public:
    virtual void addTrace(const char *, const hkcdPlanarEntity *);
    virtual int addGeometry(const char *, const hkGeometry *);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkcdPlanarEntityDebugger();
};

class hkcdPlanarEntity : public hkReferencedObject {
public:
    typedef hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;
    typedef hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
    typedef hkcdPlanarGeometryPredicates::OrientationCacheBase<12> OrientationCache;
    typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;
    virtual void extractGeometry(hkGeometry &) const;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkcdPlanarEntity(hkFinishLoadedObjectFlag);
    hkcdPlanarEntity(const hkcdPlanarEntity &);
    hkcdPlanarEntity(hkcdPlanarEntityDebugger *);
    const hkcdPlanarEntityDebugger * getDebugger() const;
    hkcdPlanarEntityDebugger * accessDebugger();
protected:
    void addTrace(const char *) const;
public:
    static const hkInternalClassMember Members[0];
protected:
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;  // 0x10
};
