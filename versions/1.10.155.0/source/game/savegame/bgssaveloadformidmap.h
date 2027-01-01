#pragma once
#include "bscore/bsthashmap.h"

class BGSSaveLoadFile;
class BGSSaveLoadFormIDMap;
template <class T, class U> struct BSTDefaultScatterTable;

class BGSSaveLoadFormIDMap {
    BGSSaveLoadFormIDMap(const BGSSaveLoadFormIDMap &);
public:
    BGSSaveLoadFormIDMap();
    ~BGSSaveLoadFormIDMap();
    void Clear();
    void ClearMaps(bool abFreeMemory);
    unsigned int AddFormID(unsigned int aiFormID);
    unsigned int GetFormID(unsigned int aiFormIDIndex);
    unsigned int ConvertFormID(unsigned int aiFormID);
    void Save(BGSSaveLoadFile *apFile);
    void Load(BGSSaveLoadFile *apFile);
    void Swap(BGSSaveLoadFormIDMap &arRhs);
private:
    const BGSSaveLoadFormIDMap & operator=(const BGSSaveLoadFormIDMap &);
protected:
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> FormIDToIndexMap;
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> IndexToFormIDMap;
    unsigned int iCurrentIndex;
};
