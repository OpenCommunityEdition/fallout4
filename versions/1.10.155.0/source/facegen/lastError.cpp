#include "facegen/lasterror.hpp"
#include "facegen/lasterror.local.h"
#include "sdk/zlib/zlib127/inftrees.h"

extern FutErrorC lastError;

FutErrorC::FutErrorC() : code(FUTERR_NONE) {
    txt[0] = 0;
}

bool futLastError() {
    return lastError.code != FUTERR_NONE;
}

void futSetLastError(FutErrorCodeE err) {
    if (lastError.code == FUTERR_NONE) {
        lastError.code = err;
        lastError.txt[0] = 0;
    }
}

void futClearLastError() {
    lastError.txt[0] = 0;
    lastError.code = FUTERR_NONE;
}
