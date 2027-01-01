#include <windows.h>
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

namespace hkString { int strLen(const char *); }
namespace hkString { void strCpy(char *, const char *); }

namespace hkString {

const char *strStr(const char *apString, const char *apString2) {
    return strstr(const_cast<char *>(apString), apString2);
}

const char *strChr(const char *apString, int aiValue) {
    return strchr(const_cast<char *>(apString), aiValue);
}

const char *strRchr(const char *apString, int aiValue) {
    return strrchr(const_cast<char *>(apString), aiValue);
}

char *strDup(const char *apString, hkMemoryAllocator &arMemoryAllocator) {
    void *pEasyAlloc = hkMemoryRouter::easyAlloc(arMemoryAllocator, strLen(apString) + 1);
    strCpy(static_cast<char *>(pEasyAlloc), apString);
    return static_cast<char *>(pEasyAlloc);
}

void strFree(char *apString, hkMemoryAllocator &arMemoryAllocator) {
    hkMemoryRouter::easyFree(arMemoryAllocator, apString);
}

}  // namespace hkString
