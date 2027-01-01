#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"

class hkProcess;
class hkProcessContext;
class hkProcessFactory;
class hknpBody;
class hknpShape;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hknpBodyId;
template <class T> class hkRefPtr;

class hknpInteriorTrianglesViewer : public hknpViewer {
public:
    struct WorldInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(WorldInfo);
        WorldInfo(hknpWorld *);
        hkArray<hknpBodyId, hkContainerHeapAllocator> m_dynamicBodies;
        hkArray<hknpBodyId, hkContainerHeapAllocator> m_staticBodies;
        hknpWorld *m_world;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hknpInteriorTrianglesViewer);
    virtual ~hknpInteriorTrianglesViewer();
    virtual int getProcessTag();
    virtual void worldAddedCallback(hknpWorld *);
    virtual void worldRemovedCallback(hknpWorld *);
    virtual void step(float);
    void onBodyAddedSignal(hknpWorld *, hknpBodyId);
    void onBodyRemovedSignal(hknpWorld *, hknpBodyId);
    void onBodyShapeSetSignal(hknpWorld *, hknpBodyId, hkRefPtr<const hknpShape> &);
    void onStaticBodyMovedSignal(hknpWorld *, hknpBodyId);
    void onBodySwitchStaticDynamicSignal(hknpWorld *, hknpBodyId, bool);
    static const char *getName();
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static void registerViewer(hkProcessFactory &);
protected:
    hknpInteriorTrianglesViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    void addBody(int, const hknpBody &);
    void removeBody(int, const hknpBody &);
    int getWorldIndex(const hknpWorld *) const;
    static unsigned __int64 calcDisplayId(int, hknpBodyId);
    static bool doesShapeContainMesh(const hknpShape *);
    static int s_tag;
    hkArray<WorldInfo *, hkContainerHeapAllocator> m_worlds;
};
