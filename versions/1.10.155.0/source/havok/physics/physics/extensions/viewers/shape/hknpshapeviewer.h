#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/task/hktaskqueue.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"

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
            static unsigned int hash(GroupKey, unsigned int);
            static void invalidate(GroupKey &);
            static unsigned int isValid(GroupKey);
            static unsigned int equal(GroupKey, GroupKey);
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GroupKey);
        const hknpShape *m_shape;
        unsigned int m_color;
    };
    struct Group {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Group);
        GroupKey m_key;
        hkInplaceArray<hknpBodyId, 1, hkContainerHeapAllocator> m_bodyIds;
        hkInplaceArray<hknpBodyId, 1, hkContainerHeapAllocator> m_bodiesToAdd;
    };
    struct WorldData {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(WorldData);
        const hknpWorld *m_world;
        hkArray<Group *, hkContainerHeapAllocator> m_groups;
        hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAdd;
        hkMap<GroupKey, int, GroupKey::MapOps, hkContainerHeapAllocator> m_keyToGroupIndexMap;
        hkArray<int, hkContainerHeapAllocator> m_bodyToGroupIndexMap;
        hkRefPtr<hknpShapeViewerImpl::UpdateDisplayGroupsTask> m_updateDisplayGroupsTask;
    };
    static const char *getName() { return "NP Shapes"; }
    static const char *getLowDetailName() { return "NP Shapes (low detail)"; }
    static void registerViewer(hkProcessFactory &);
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static hkProcess *createWithoutRadius(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    HK_DECLARE_CLASS_ALLOCATOR(hknpShapeViewer);
    virtual ~hknpShapeViewer() {}
    void setConvexRadiusDisplayMode(hknpShape::ConvexRadiusDisplayMode);
    void addWorld(hknpWorld *);
    void removeWorld(hknpWorld *);
    void addBody(const hknpWorld *, hknpBodyId);
    void removeBody(const hknpWorld *, hknpBodyId);
    void refreshBody(const hknpWorld *, hknpBodyId);
    void refreshAllBodies(const hknpWorld *, hknpCollisionFlags);
    void setBodyColor(hknpWorld *, hknpBodyId, unsigned int);
    void precreateDisplayGeometryForShape(const hknpShape *);
    const hkArray<hkDisplayGeometry *, hkContainerHeapAllocator> *getPrecreatedDisplayGeometriesForShape(const hknpShape *) const;
    int getWorldIndex(const hknpWorld *) const;
    unsigned __int64 composeDisplayObjectId(int, hknpBodyId) const;
    unsigned __int64 composeDisplayObjectId(const hknpWorld *, hknpBodyId) const;
    void decomposeDisplayObjectId(unsigned __int64, hknpWorld *&, hknpBodyId &) const;
    virtual int getProcessTag() { return m_tag; }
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
    hkBool m_showPreviousFrameTransform;
    hknpShape::ConvexRadiusDisplayMode m_radiusDisplayMode;
    hkPointerMap<const hknpShape *, int, hkContainerHeapAllocator> m_cachedGeometriesMap;
    hkArray<hknpShapeViewerImpl::ShapeDisplayGeometry *, hkContainerHeapAllocator> m_cachedGeometries;
protected:
    int m_tag;
    hkArray<WorldData *, hkContainerHeapAllocator> m_worldDatas;
    hkRefPtr<hkTaskQueue> m_taskQueue;
    hknpWorld *m_pickedWorld;
    hknpBodyId m_pickedBodyId;
    hkVector4f m_mouseSpringWorldPosition;
    hkVector4f m_mouseSpringLocalPosition;
};
