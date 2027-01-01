#pragma once
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"

namespace BSStringUtilities {

// Splits a string at each of the characters of apSeparators. With abKeepEmpty there are also empty parts, between two separators and at
// the ends.
template <class StringType, class Allocator>
void Split(const char *apString, const char *apSeparators, BSTArray<StringType, Allocator> &arParts, bool abKeepEmpty) {
    unsigned int uiSize = static_cast<unsigned int>(BSstrlen(apString)) + 1;
    MemoryManager::AutoScrapBuffer buffer(uiSize, 8);
    char *pBuffer = static_cast<char *>(buffer.QPtr());
    strcpy_s(pBuffer, uiSize, apString);
    arParts.Clear(true);

    if (abKeepEmpty && uiSize > 1 && apSeparators && apString[0] == apSeparators[0])
        arParts.Add(StringType(""));

    char *pRest = nullptr;
    char *pPart = strtok_s(pBuffer, apSeparators, &pRest);
    while (pPart) {
        arParts.Add(StringType(pPart));
        if (abKeepEmpty) {
            while (*pRest && strchr(apSeparators, *pRest)) {
                *pRest = 0;
                arParts.Add(StringType(pRest));
                ++pRest;
            }
        }
        pPart = strtok_s(nullptr, apSeparators, &pRest);
    }

    if (abKeepEmpty && uiSize > 1 && strchr(apSeparators, apString[uiSize - 2]))
        arParts.Add(StringType(""));
}

// Splits a string where all of apSeparator is.
template <class StringType, class Allocator>
void SplitString(const char *apString, const char *apSeparator, BSTArray<StringType, Allocator> &arParts, bool abKeepEmpty) {
    unsigned int uiSize = static_cast<unsigned int>(BSstrlen(apString)) + 1;
    MemoryManager::AutoScrapBuffer buffer(uiSize, 8);
    char *pPart = static_cast<char *>(buffer.QPtr());
    strcpy_s(pPart, uiSize, apString);
    arParts.Clear(true);

    unsigned int uiSeparatorLength = static_cast<unsigned int>(BSstrlen(apSeparator));
    char *pSeparator = BSstristr(pPart, apSeparator);
    while (pSeparator) {
        *pSeparator = 0;
        if (abKeepEmpty || *pPart)
            arParts.Add(StringType(pPart));
        pPart = pSeparator + uiSeparatorLength;
        pSeparator = BSstristr(pPart, apSeparator);
    }
    if (abKeepEmpty || *pPart)
        arParts.Add(StringType(pPart));
}

}  // namespace BSStringUtilities
