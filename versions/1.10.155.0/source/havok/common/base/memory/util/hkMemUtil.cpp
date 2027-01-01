#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

namespace hkMemUtil { void memCpyBackwards(void *, const void *, int); }

namespace hkMemUtil {

void memCpy(void *apBuffer, const void *apBuffer2, int aiValue) {
    memcpy(apBuffer, apBuffer2, aiValue);
}

void memSet(void *apArg1, int apArg2, int apArg3) {
    memset(apArg1, apArg2, static_cast<unsigned int>(apArg3));
}

void memMove(void *apBuffer, const void *apBuffer2, int aiValue) {
    if (apBuffer > apBuffer2)
        memCpyBackwards(apBuffer, apBuffer2, aiValue);
    else if (apBuffer < apBuffer2)
        memmove(apBuffer, apBuffer2, aiValue);
}

}  // namespace hkMemUtil
