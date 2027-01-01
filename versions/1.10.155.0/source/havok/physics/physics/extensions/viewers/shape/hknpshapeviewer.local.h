#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/thread/task/hktask.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/physics/physics/extensions/viewers/shape/hknpshapeviewer.h"

class hkDisplayGeometry;
class hkMonitorStream;
class hkProcessContext;
class hkStringBuf;
class hkTransformf;
class hkVector4f;
class hknpShape;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hkResult;
struct hknpBodyId;
template <class T, class U> class hkArray;
template <class T> class hkRefPtr;
namespace hknpShapeViewerImpl { struct ShapeDisplayGeometry; }

namespace {

class hknpShapeViewerEx : public hknpShapeViewer {
public:
    int getWorldIndex(const hknpWorld *) const;
    void decomposeDisplayObjectId(unsigned __int64, int &, hknpBodyId &) const;
    hkResult tryRemoveBody(const hknpWorld *, hknpBodyId);
    bool pickObject(unsigned __int64, const hkVector4f &);
    void dragObject(const hkVector4f &);
    void releaseObject();
    void applyMouseSpring();
    void onStaticBodyMovedSignal(hknpWorld *, hknpBodyId);
    void onBodySwitchStaticDynamicSignal(hknpWorld *, hknpBodyId, bool);
    void onBodyShapeChangedSignal(hknpWorld *, hknpBodyId, hkRefPtr<const hknpShape> &);
protected:
    hknpShapeViewerEx(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
};

struct TaskContext {
    TaskContext();
    ~TaskContext();
    const int m_threadId;
    hkMonitorStream &m_monitorStream;
};

struct BodySortData {
    bool operator<(const BodySortData &) const;
    hknpShapeViewer::GroupKey m_key;
    hknpBodyId m_bodyId;
};

}  // namespace `anonymous-namespace'

namespace hknpShapeViewerImpl {

struct ShapeDisplayGeometry : public hkReferencedObject {
    HK_DECLARE_CLASS_ALLOCATOR(ShapeDisplayGeometry);
    virtual ~ShapeDisplayGeometry();
    void clear();
    hkInplaceArray<hkDisplayGeometry *, 1, hkContainerHeapAllocator> m_displayGeometries;
};

struct BuildDisplayGeometriesTask : public hkTask {
    HK_DECLARE_CLASS_ALLOCATOR(BuildDisplayGeometriesTask);
    BuildDisplayGeometriesTask(hknpShapeViewerEx &, const hknpShape *, hknpShape::ConvexRadiusDisplayMode);
    virtual void getName(hkStringBuf &, hkStringBuf *) const;
    virtual void process();
    hknpShapeViewerEx &m_viewer;
    const hknpShape *m_shape;
    const hknpShape::ConvexRadiusDisplayMode m_convexRadiusDisplayMode;
    hkRefPtr<hknpShapeViewerImpl::ShapeDisplayGeometry> m_shapeDisplayGeometry;
};

struct AddDisplayGroupTask : public hkTask {
    HK_DECLARE_CLASS_ALLOCATOR(AddDisplayGroupTask);
    AddDisplayGroupTask(hknpShapeViewerEx &, hknpShapeViewer::WorldData &, const hknpShapeViewer::GroupKey &, hknpShapeViewerImpl::ShapeDisplayGeometry *);
    virtual void getName(hkStringBuf &, hkStringBuf *) const;
    virtual void process();
    hknpShapeViewerEx &m_viewer;
    hknpShapeViewer::WorldData &m_worldData;
    const hknpShapeViewer::GroupKey m_groupKey;
    hkRefPtr<hknpShapeViewerImpl::ShapeDisplayGeometry> m_shapeDisplayGeometry;
};

struct UpdateDisplayGroupsTask : public hkTask {
    struct ThreadOutput {
        hkArray<unsigned __int64, hkContainerHeapAllocator> m_displayIds;
        hkArray<hkTransformf, hkContainerHeapAllocator> m_transforms;
    };
    UpdateDisplayGroupsTask(hknpShapeViewerEx &, hknpShapeViewer::WorldData &);
    void init(int);
    virtual void getName(hkStringBuf &, hkStringBuf *) const;
    virtual void process();
    void flushTransformUpdates();
    hknpShapeViewerEx &m_viewer;
    hknpShapeViewer::WorldData &m_worldData;
    int m_multiplicity;
    unsigned int m_currentGroupIndex;
    ThreadOutput m_threadOutputs[12];
};

}  // namespace hknpShapeViewerImpl
