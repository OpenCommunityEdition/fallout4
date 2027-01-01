#include "havok/common/base/debugutil/tracestream/hktracestream.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkTraceStreamTitleClass;

const hkClass &hkTraceStream::Title::staticClass() {
    return hkTraceStreamTitleClass;
}
