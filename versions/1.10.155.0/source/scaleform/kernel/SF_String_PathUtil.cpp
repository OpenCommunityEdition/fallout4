#include "scaleform/kernel/sf_string.h"

namespace Scaleform { const char *ScanPathProtocol(const char *); }

namespace Scaleform {

bool String::HasProtocol(const char *apString) {
    return ScanPathProtocol(apString) != 0;
}

}  // namespace Scaleform
