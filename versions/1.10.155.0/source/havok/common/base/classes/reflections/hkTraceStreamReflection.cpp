#include "havok/common/base/debugutil/tracestream/hktracestream.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkTraceStreamTitleClass;
extern const hkTypeInfo hkTraceStreamTitleTypeInfo;

static const hkInternalClassMember hkTraceStream_TitleClass_Members[] = {
    {"value", 0, 0, hkClassMember::TYPE_CHAR, hkClassMember::TYPE_VOID, 32, 0, HK_OFFSET_OF(hkTraceStream::Title, m_value), 0},
};

const hkClass hkTraceStreamTitleClass(
    "hkTraceStreamTitle",
    0,
    sizeof(hkTraceStream::Title),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkTraceStream_TitleClass_Members),
    1,
    0,
    0,
    1,
    0);

const hkClass &hkTraceStream::Title::staticClass() {
    return hkTraceStreamTitleClass;
}

static void cleanupLoadedObjecthkTraceStreamTitle(void *p) {
    static_cast<hkTraceStream::Title *>(p)->~Title();
}

const hkTypeInfo hkTraceStreamTitleTypeInfo(
    "hkTraceStreamTitle",
    "!hkTraceStream::Title",
    0,
    cleanupLoadedObjecthkTraceStreamTitle,
    0,
    sizeof(hkTraceStream::Title));
