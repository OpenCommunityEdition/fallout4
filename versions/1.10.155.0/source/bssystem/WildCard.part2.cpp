#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x141b46770
// WildCard::MatchAll   wildcard.cpp:197
namespace f4m_141b46780 {
// src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

// src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // Scratch memory released when the buffer goes out of scope.  src: PC_PDB_2019 (class name)
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(uint64_t size, uint64_t alignment);
        ~AutoScrapBuffer();

        void* GetPtr() const { return pData; }

        void* pData;
    };
};

// src: PC_PDB_2019 (namespace name)
namespace WildCard {
    bool MatchAny(const char* apString, const char* apPattern, unsigned int aFlags);
    bool MatchAll(const BSTArray<const char*, BSTArrayHeapAllocator>& arStringArray, const char* apPattern, unsigned int aFlags);
}

// Splits the pattern at '&' and requires every part to match at least one string.
// src: PC_PDB_2019 0x141b46780
bool WildCard::MatchAll(const BSTArray<const char*, BSTArrayHeapAllocator>& arStringArray, const char* apPattern, unsigned int aFlags)
{
    bool bFail = false;
    MemoryManager::AutoScrapBuffer buffer(strlen(apPattern) + 1, 8);
    char* pPart = static_cast<char*>(buffer.GetPtr());
    pPart[0] = '\0';
    unsigned int uiLength = 0;

    while (apPattern && *apPattern && !bFail) {
        if (*apPattern == '&') {
            bool bMatch = false;
            for (unsigned int i = 0; !bMatch && i < arStringArray.GetSize(); ++i) {
                bMatch = MatchAny(arStringArray[i], pPart, aFlags);
            }
            bFail = !bMatch;
            pPart[0] = '\0';
            uiLength = 0;
            ++apPattern;
        } else {
            pPart[uiLength++] = *apPattern;
            pPart[uiLength] = '\0';
            ++apPattern;
            if (!*apPattern) {
                bool bMatch = false;
                for (unsigned int i = 0; !bMatch && i < arStringArray.GetSize(); ++i) {
                    bMatch = MatchAny(arStringArray[i], pPart, aFlags);
                }
                bFail = !bMatch;
            }
        }
    }
    return !bFail;
}
}   // namespace f4m_141b46780
