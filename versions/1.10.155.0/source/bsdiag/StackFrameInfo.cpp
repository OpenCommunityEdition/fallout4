#include "bsdiag/stackframeinfo.h"

namespace StackTrace {

StackFrameInfo::StackFrameInfo() : offset(0) {
    name[0] = 0;
    undName[0] = 0;
    undFullName[0] = 0;
    offsetFromSmybol = 0;
    offsetFromLine = 0;
    lineNumber = 0;
    lineFileName[0] = 0;
    symType = 0;
    moduleName[0] = 0;
    baseOfImage = 0;
    loadedImageName[0] = 0;
}

}  // namespace StackTrace
