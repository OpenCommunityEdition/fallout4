#include "havok/behavior/behavior/utils/hkbmessagelog.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbMessageLogClass;
extern const hkTypeInfo hkbMessageLogTypeInfo;

const hkInternalClassMember hkbMessageLog::Members[] = {
    {"messages", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbMessageLog, m_messages), 0},
    {"maxMessages", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbMessageLog, m_maxMessages), 0},
};

const hkClass hkbMessageLogClass(
    "hkbMessageLog",
    0,
    sizeof(hkbMessageLog),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbMessageLog::Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkbMessageLog::staticClass() {
    return hkbMessageLogClass;
}

static void finishLoadedObjecthkbMessageLog(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbMessageLog(f);
}

static void cleanupLoadedObjecthkbMessageLog(void *p) {
    static_cast<hkbMessageLog *>(p)->~hkbMessageLog();
}

const hkTypeInfo hkbMessageLogTypeInfo(
    "hkbMessageLog",
    "!hkbMessageLog",
    finishLoadedObjecthkbMessageLog,
    cleanupLoadedObjecthkbMessageLog,
    0,
    sizeof(hkbMessageLog));
