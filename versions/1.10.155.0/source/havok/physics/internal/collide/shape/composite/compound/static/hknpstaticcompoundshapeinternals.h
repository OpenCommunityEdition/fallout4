#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h"
#include "havok/physics/physics/collide/shape/composite/compound/static/hknpstaticcompoundshape.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpStaticCompoundShape;
struct hkInternalClassMember;
struct hknpStaticCompoundShapeTree;

class hknpStaticCompoundShapeInternals : public hknpStaticCompoundShape {
public:
    typedef hknpStaticCompoundShape ShapeType;
    HK_DECLARE_CLASS_ALLOCATOR(hknpStaticCompoundShapeInternals);
    static const hkClass &staticClass();
    hknpStaticCompoundShapeInternals(hkFinishLoadedObjectFlag flag) : hknpStaticCompoundShape(flag) {}
    hknpStaticCompoundShapeInternals();
    static hknpStaticCompoundShapeTree &getTree(hknpStaticCompoundShape &scs) {
        return static_cast<hknpStaticCompoundShapeInternals &>(scs).m_boundingVolumeData->m_aabbTree;
    }
    static const hknpStaticCompoundShapeTree &getTree(const hknpStaticCompoundShape &scs) {
        return static_cast<const hknpStaticCompoundShapeInternals &>(scs).m_boundingVolumeData->m_aabbTree;
    }
    static const hkInternalClassMember Members[];
};

struct hknpStaticCompoundShapeKeyMask : public hknpCompoundShapeInternalsKeyMask {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpStaticCompoundShapeKeyMask);
    static const hkClass &staticClass();
    hknpStaticCompoundShapeKeyMask(const hknpStaticCompoundShape *shape) : hknpCompoundShapeInternalsKeyMask(shape) {
        m_shape = shape;
        m_filter.setSize(hkcdStaticTree::Filtering<1>::computeSizeInClusters(hknpStaticCompoundShapeInternals::getTree(*shape).getNumNodes()), 0xFFFFFFFF);

        hkArray<hknpShapeInstanceId, hkContainerHeapAllocator> instanceIds;
        shape->getAllInstanceIds(instanceIds);
        int maxInstanceId = 0;
        for (int i = 0; i < instanceIds.getSize(); i++) {
            maxInstanceId = hkMath::max2<int>(maxInstanceId, instanceIds[i].value());
        }
        m_instanceMasks.setSize(maxInstanceId + 1, 0);
        for (int i = 0; i < instanceIds.getSize(); i++) {
            const hknpShapeInstanceId id = instanceIds[i];
            const hknpShape *childShape = shape->getInstance(id).getShape();
            if (childShape->m_dispatchType == hknpCollisionDispatchType::COMPOSITE) {
                m_instanceMasks[id.value()] = childShape->createShapeKeyMask();
            }
        }
        commitChanges();
    }
    hknpStaticCompoundShapeKeyMask(hkFinishLoadedObjectFlag flag) : hknpCompoundShapeInternalsKeyMask(flag) {}
    virtual bool commitChanges() {
        for (int i = 0; i < m_instanceMasks.getSize(); i++) {
            if (m_instanceMasks[i]) {
                const int node = m_shape->getInstance(hknpShapeInstanceId(i)).getLeafIndex();
                hkcdStaticTree::Filtering<1>::set(m_filter.begin(), node, m_instanceMasks[i]->commitChanges());
            }
        }
        return hkcdStaticTree::Filtering<1>::computeFilter(hknpStaticCompoundShapeInternals::getTree(*static_cast<const hknpStaticCompoundShape *>(m_shape)), m_filter.begin());
    }
    static const hkInternalClassMember Members[];
};
