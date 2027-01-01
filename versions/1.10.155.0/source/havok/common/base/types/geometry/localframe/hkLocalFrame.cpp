#include "havok/common/base/math/matrix/hktransformf.h"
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
