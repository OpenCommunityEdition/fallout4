#include "havok/behavior/behavior/utils/hkbmessagelog.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbMessageLogClass;

const hkClass &hkbMessageLog::staticClass() {
    return hkbMessageLogClass;
}
