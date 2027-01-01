#include <iosfwd>
#include <string.h>
#include <xmemory0>
#include <xstring>
#include "facegen/lasterror.hpp"
#include "facegen/lasterror.local.h"
#include "sdk/zlib/zlib127/inftrees.h"

static FutErrorC lastError;
void fr2Assert(const char *fname, int line);
bool futGetLastErrorMessage(std::basic_string<char, std::char_traits<char>, std::allocator<char> > &txt);
void fr2Error(const char *fname, int line, const char *msg);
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

void futSetLastError(FutErrorCodeE err, std::basic_string<char, std::char_traits<char>, std::allocator<char> > txt) {
    if (!lastError.code) {
        unsigned __int64 n = txt._Mysize;
        lastError.code = err;
        if (static_cast<unsigned int>(n) >= 256)
            fr2Assert("lastError.cpp", 68);
        unsigned int len = static_cast<unsigned int>(n) < 256 ? n : 255;
        char *src = txt._Myres >= 16 ? txt._Bx._Ptr : txt._Bx._Buf;
        memcpy(lastError.txt, src, len);
        lastError.txt[len] = '\0';
    }
}

FutErrorCodeE futGetLastError(std::basic_string<char, std::char_traits<char>, std::allocator<char> > &txt) {
    txt.assign(lastError.txt);
    return lastError.code;
}

void futClearLastError() {
    lastError.txt[0] = 0;
    lastError.code = FUTERR_NONE;
}

void futPrintLastError() {
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > txt;
    futGetLastErrorMessage(txt);
    fr2Error("FUT System", 0, "Error");
}
