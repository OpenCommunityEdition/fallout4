#include "havok/behavior/behavior/utils/hkbdefaultmessagelog.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbDefaultMessageLogClass;
extern const hkTypeInfo hkbDefaultMessageLogTypeInfo;

const hkClass hkbDefaultMessageLogClass(
    "hkbDefaultMessageLog",
    0,
    sizeof(hkbDefaultMessageLog),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkbDefaultMessageLog::staticClass() {
    return hkbDefaultMessageLogClass;
}

static void finishLoadedObjecthkbDefaultMessageLog(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbDefaultMessageLog(f);
}

static void cleanupLoadedObjecthkbDefaultMessageLog(void *p) {
    static_cast<hkbDefaultMessageLog *>(p)->~hkbDefaultMessageLog();
}

const hkTypeInfo hkbDefaultMessageLogTypeInfo(
    "hkbDefaultMessageLog",
    "!hkbDefaultMessageLog",
    finishLoadedObjecthkbDefaultMessageLog,
    cleanupLoadedObjecthkbDefaultMessageLog,
    0,
    sizeof(hkbDefaultMessageLog));
