#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"

class hkProcess;
class hkProcessContext;
class hkProcessFactory;
class hkVector4f;
class hknpShape;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hknpBodyId;
template <class T> class hkRefPtr;

class hknpCollisionSkinViewer : public hknpViewer {
public:
    struct ExpandableGeometry : public hkGeometry {
        hkArray<hkVector4f, hkContainerHeapAllocator> m_vertexNormals;
    };
    static const char *getName() { return "NP Expanded Shapes"; }
    static void registerViewer(hkProcessFactory &);
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    HK_DECLARE_CLASS_ALLOCATOR(hknpCollisionSkinViewer);
    virtual ~hknpCollisionSkinViewer();
    virtual int getProcessTag() { return s_tag; }
    virtual void step(float);
    void addBody(hknpWorld *, hknpBodyId);
    void removeBody(const hknpWorld *, hknpBodyId);
    virtual void worldAddedCallback(hknpWorld *);
    virtual void worldRemovedCallback(hknpWorld *);
    void addWorld(hknpWorld *);
    void removeWorld(hknpWorld *);
    void onBodyAddedSignal(hknpWorld *, hknpBodyId);
    void onBodyShapeSetSignal(hknpWorld *, hknpBodyId, hkRefPtr<const hknpShape> &);
    void onBodyRemovedSignal(hknpWorld *, hknpBodyId);
    void onBodySwitchStaticDynamicSignal(hknpWorld *, hknpBodyId, bool);
protected:
    hknpCollisionSkinViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static int s_tag;
    hkArray<ExpandableGeometry *, hkContainerHeapAllocator> m_collisionSkin;
    bool m_showPreviousFrameTransform;
};
