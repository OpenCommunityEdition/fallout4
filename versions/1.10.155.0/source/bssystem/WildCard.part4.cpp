#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x141b46aa0
// WildCard::Match   wildcard.cpp:297
namespace f4m_141b46ab0 {
class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();
        void* pBuffer; // Name inferred: the constructor stores the scrap heap allocation here.
    };
};

namespace WildCard {
void MakeString(char* dest, const char* source, size_t size, unsigned int flags);
int RecMatch(const char* string, const char* pattern, unsigned int flags);

// src: PC_PDB_2019 0x141b46ab0
bool Match(const char* apString, const char* apPattern, unsigned int aFlags)
{
    const size_t stringSize = strlen(apString) + 1;
    const size_t patternSize = strlen(apPattern) + 1;
    MemoryManager::AutoScrapBuffer buffer(stringSize + patternSize, 8);
    char* string = static_cast<char*>(buffer.pBuffer);
    char* pattern = string + stringSize;
    MakeString(string, apString, stringSize, aFlags);
    MakeString(pattern, apPattern, patternSize, aFlags);
    return RecMatch(string, pattern, aFlags) == 1;
}
}
}   // namespace f4m_141b46ab0
