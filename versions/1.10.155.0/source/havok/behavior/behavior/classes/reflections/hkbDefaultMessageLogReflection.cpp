#include "havok/behavior/behavior/utils/hkbdefaultmessagelog.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbDefaultMessageLogClass;

const hkClass &hkbDefaultMessageLog::staticClass() {
    return hkbDefaultMessageLogClass;
}
