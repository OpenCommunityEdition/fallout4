#include <windows.h>
#include "scaleform/kernel/sf_atomic.h"

namespace Scaleform {

Lock::~Lock() {
    DeleteCriticalSection(&cs);
}

}  // namespace Scaleform
