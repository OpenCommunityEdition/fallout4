#include "havok/behavior/behavior/attachment/hkbattachmentsetup.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbAttachmentSetupClass;

const hkClass &hkbAttachmentSetup::staticClass() {
    return hkbAttachmentSetupClass;
}
