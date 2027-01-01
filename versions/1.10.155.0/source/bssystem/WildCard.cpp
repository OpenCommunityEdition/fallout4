#include <string.h>
#include "bscore/memorymanager.h"
#include "havok/animation/animation/mapper/hkaskeletonmapperutils.local.h"

namespace WildCard { int RecMatch(const char * apString, const char * apPattern, unsigned int aFlags); }
namespace WildCard { void MakeString(char * apDest, const char * apSrc, unsigned __int64 auiBufferLength, unsigned int aFlags); }

namespace WildCard {

bool Match(const char *apString, const char *apPattern, unsigned int aFlags) {
    unsigned __int64 fileLen = strlen(apString) + 1;
    unsigned __int64 patternLen = strlen(apPattern) + 1;
    MemoryManager::AutoScrapBuffer buffer(fileLen + patternLen, 8);
    char * cppat = static_cast<char *>(buffer.QPtr());
    char * cpfile = &cppat[fileLen];
    WildCard::MakeString(cppat, apString, fileLen, aFlags);
    WildCard::MakeString(cpfile, apPattern, patternLen, aFlags);
    return WildCard::RecMatch(cppat, cpfile, aFlags) == 1;
}

}  // namespace WildCard
