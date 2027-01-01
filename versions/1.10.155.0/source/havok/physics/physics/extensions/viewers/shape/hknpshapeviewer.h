#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

class hkDisplayGeometry;
class hkProcess;
class hkProcessContext;
class hkProcessFactory;
class hkTaskQueue;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hknpCollisionFlags;
namespace hknpShapeViewerImpl { struct ShapeDisplayGeometry; struct UpdateDisplayGroupsTask; }

class hknpShapeViewer : public hknpViewer {
public:
    struct GroupKey {
        struct MapOps {
            static unsigned int hash(hknpShapeViewer::GroupKey, unsigned int);
            static void invalidate(hknpShapeViewer::GroupKey &);
            static unsigned int isValid(hknpShapeViewer::GroupKey);
            static unsigned int equal(hknpShapeViewer::GroupKey, hknpShapeViewer::GroupKey);
        };
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const hknpShape * m_shape;  // 0x0
        unsigned int m_color;  // 0x8
    };
    struct Group {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hknpShapeViewer::GroupKey m_key;  // 0x0
        hkInplaceArray<hknpBodyId, 1, hkContainerHeapAllocator> m_bodyIds;  // 0x10
        hkInplaceArray<hknpBodyId, 1, hkContainerHeapAllocator> m_bodiesToAdd;  // 0x28
    };
    struct WorldData {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const hknpWorld * m_world;  // 0x0
        hkArray<hknpShapeViewer::Group *, hkContainerHeapAllocator> m_groups;  // 0x8
        hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAdd;  // 0x18
        hkMap<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps, hkContainerHeapAllocator> m_keyToGroupIndexMap;  // 0x28
        hkArray<int, hkContainerHeapAllocator> m_bodyToGroupIndexMap;  // 0x38
        hkRefPtr<hknpShapeViewerImpl::UpdateDisplayGroupsTask> m_updateDisplayGroupsTask;  // 0x48
    };
    static const char * getName();
    static const char * getLowDetailName();
    static void registerViewer(hkProcessFactory &);
    static hkProcess * create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static hkProcess * createWithoutRadius(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual ~hknpShapeViewer();
    void setConvexRadiusDisplayMode(hknpShape::ConvexRadiusDisplayMode);
    void addWorld(hknpWorld *);
    void removeWorld(hknpWorld *);
    void addBody(const hknpWorld *, hknpBodyId);
    void removeBody(const hknpWorld *, hknpBodyId);
    void refreshBody(const hknpWorld *, hknpBodyId);
    void refreshAllBodies(const hknpWorld *, hknpCollisionFlags);
    void setBodyColor(hknpWorld *, hknpBodyId, unsigned int);
    void precreateDisplayGeometryForShape(const hknpShape *);
    const hkArray<hkDisplayGeometry *, hkContainerHeapAllocator> * getPrecreatedDisplayGeometriesForShape(const hknpShape *) const;
    int getWorldIndex(const hknpWorld *) const;
    unsigned __int64 composeDisplayObjectId(int, hknpBodyId) const;
    unsigned __int64 composeDisplayObjectId(const hknpWorld *, hknpBodyId) const;
    void decomposeDisplayObjectId(unsigned __int64, hknpWorld *&, hknpBodyId &) const;
    virtual int getProcessTag();
    virtual void worldAddedCallback(hknpWorld *);
    virtual void worldRemovedCallback(hknpWorld *);
    virtual void getConsumableCommands(unsigned char *&, int &);
    virtual void consumeCommand(unsigned char);
    virtual void step(float);
protected:
    hknpShapeViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static int s_tag;
    static int s_tagNoRadius;
public:
    hkBool m_showPreviousFrameTransform;  // 0x60
    hknpShape::ConvexRadiusDisplayMode m_radiusDisplayMode;  // 0x64
    hkPointerMap<const hknpShape *, int, hkContainerHeapAllocator> m_cachedGeometriesMap;  // 0x68
    hkArray<hknpShapeViewerImpl::ShapeDisplayGeometry *, hkContainerHeapAllocator> m_cachedGeometries;  // 0x78
protected:
    int m_tag;  // 0x88
    hkArray<hknpShapeViewer::WorldData *, hkContainerHeapAllocator> m_worldDatas;  // 0x90
    hkRefPtr<hkTaskQueue> m_taskQueue;  // 0xa0
    hknpWorld * m_pickedWorld;  // 0xa8
    hknpBodyId m_pickedBodyId;  // 0xb0
    hkVector4f m_mouseSpringWorldPosition;  // 0xc0
    hkVector4f m_mouseSpringLocalPosition;  // 0xd0
};
