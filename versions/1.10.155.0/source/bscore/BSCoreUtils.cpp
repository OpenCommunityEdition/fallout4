#include "bscore/bscoreutils.h"

namespace BSCoreUtils {

void StackTrace::SetCaptureDepth(unsigned int aDepth) {
    uiFramesS = aDepth < 64 ? aDepth : 64;
}

}  // namespace BSCoreUtils
