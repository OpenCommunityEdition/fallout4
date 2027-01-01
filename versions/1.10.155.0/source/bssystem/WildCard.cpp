#include <string.h>
#include "bscore/memorymanager.h"
#include "havok/animation/animation/mapper/hkaskeletonmapperutils.local.h"

namespace WildCard { int RecMatch(const char *apString, const char *apPattern, unsigned int aFlags); }
namespace WildCard { void MakeString(char *apDest, const char *apSrc, unsigned __int64 auiBufferLength, unsigned int aFlags); }

namespace WildCard {

int RecMatch(const char *apString, const char *apPattern, unsigned int aFlags) {
    char c = *apPattern++;
    if (!c)
        return !*apString;
    if (c == '?')
        return apString ? RecMatch(&apString[1], apPattern, aFlags) : 0;
    if (c == '*') {
        if (!*apPattern)
            return 1;
        while (*apString) {
            int i = RecMatch(apString, apPattern, aFlags);
            if (i)
                return i;
            ++apString;
        }
        return 2;
    }
    if (c == '[') {
        char cc = *apString;
        if (!cc)
            return 0;
        bool binvert = *apPattern == '^';
        if (binvert)
            ++apPattern;
        const char *cpend = apPattern;
        bool blit = false;
        while (*cpend) {
            if (blit) {
                blit = false;
            } else if (*cpend == '\\') {
                blit = true;
            } else if (*cpend == ']')
                break;
            ++cpend;
        }
        if (*cpend != ']')
            return 0;
        char first = '\0';
        blit = *apPattern == '-';
        while (apPattern < cpend) {
            if (aFlags & 0x10 && !blit && *apPattern == '\\') {
                blit = true;
            } else if (!blit && *apPattern == '-') {
                first = apPattern[-1];
            } else {
                if (apPattern[1] != '-') {
                    if (!first)
                        first = *apPattern;
                    for (; first <= *apPattern; ++first) {
                        if (first == cc)
                            return !binvert ? RecMatch(&apString[1], &cpend[1], aFlags) : 0;
                    }
                }
                blit = false;
                first = '\0';
            }
            ++apPattern;
        }
        return binvert ? RecMatch(&apString[1], &cpend[1], aFlags) : 0;
    }
    if (aFlags & 0x10 && c == '\\') {
        c = *apPattern++;
        if (!c)
            return 0;
    }
    return c == *apString ? RecMatch(&apString[1], apPattern, aFlags) : 0;
}



}  // namespace WildCard
