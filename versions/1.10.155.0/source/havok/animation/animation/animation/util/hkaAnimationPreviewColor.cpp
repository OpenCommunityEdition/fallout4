#include "havok/animation/animation/animation/util/hkaanimationpreviewcolor.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkaAnimationPreviewColorContainer::hkaAnimationPreviewColorContainer() {}

hkaAnimationPreviewColorContainer::~hkaAnimationPreviewColorContainer() {}

void hkaAnimationPreviewColorContainer::newPreviewColor(unsigned int auiValue) {
    m_previewColor.pushBack(auiValue);
}
