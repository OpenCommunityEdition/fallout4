#include "havok/behavior/behavior/attachment/hkbattachmentsetup.h"
#include "havok/common/base/object/hkreferencedobject.h"

namespace hkString { void memCpy(void *, const void *, int); }

hkbAttachmentSetup::hkbAttachmentSetup(const hkbAttachmentSetup &arHkbAttachmentSetup) {
    hkString::memCpy(&m_blendInTime, &arHkbAttachmentSetup.m_blendInTime, 29);
}
