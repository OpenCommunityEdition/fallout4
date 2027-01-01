#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/animation/animation/rig/hkaboneattachment.h"

extern hkClass hkaBoneAttachmentClass;

const hkClass &hkaBoneAttachment::staticClass() {
    return hkaBoneAttachmentClass;
}
