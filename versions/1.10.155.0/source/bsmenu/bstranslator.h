#pragma once
#include "bscore/bsthashmap.h"

class BSFixedStringWCS;
template <class T, class U> struct BSTDefaultScatterTable;

class BSTranslator {
public:
    typedef BSTHashMap<BSFixedStringWCS, BSFixedStringWCS, BSTDefaultScatterTable> MapType;
    void AddTranslation(const BSFixedStringWCS & arString, const BSFixedStringWCS & arTranslation);
    bool GetTranslation(BSFixedStringWCS & arTranslation, const BSFixedStringWCS & arString) const;
private:
    BSTHashMap<BSFixedStringWCS, BSFixedStringWCS, BSTDefaultScatterTable> TranslationMap;  // 0x0
};
