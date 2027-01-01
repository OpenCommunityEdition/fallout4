#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/localframe/hklocalframe.h"

void hkLocalFrame::getTransformToRoot(hkTransformf &arTransformf) const {
    if (getParentFrame()) {
        const hkLocalFrame *pParentFrame = getParentFrame();
        hkTransformf kTransformf;
        pParentFrame->getTransformToRoot(kTransformf);
        hkTransformf kTransformf2;
        getLocalTransform(kTransformf2);
        arTransformf.setMul(kTransformf, kTransformf2);
    } else {
        getLocalTransform(arTransformf);
    }
}

void hkLocalFrame::getLocalPosition(hkVector4f &position) const {
    hkTransformf transform;
    getLocalTransform(transform);
    position.m_quad = transform.getColumn<3>().m_quad;
}

void hkLocalFrame::getDescendants(hkArrayBase<const hkLocalFrame *> &descendants, hkMemoryAllocator &a) const {
    if (!getNumChildFrames())
        return;
    for (int i = 0; i < getNumChildFrames(); ++i) {
        hkLocalFrame *child = getChildFrame(i);
        if (child) {
            descendants._pushBack(a, child);
            child->getDescendants(descendants, a);
        }
    }
}

void hkSimpleLocalFrame::setLocalTransform(const hkTransformf &transform) {
    m_transform = transform;
}

void hkSimpleLocalFrame::setGroup(const hkLocalFrameGroup *apLocalFrameGroup) {
    if (apLocalFrameGroup)
        apLocalFrameGroup->addReference();
    if (m_group)
        m_group->removeReference();
    m_group = apLocalFrameGroup;
}

int hkSimpleLocalFrame::getNumChildFrames() const {
    return m_children.getSize();
}

hkLocalFrame *hkSimpleLocalFrame::getChildFrame(int aiValue) const {
    return m_children[aiValue];
}
