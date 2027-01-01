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
    BSTHashMap<unsigned int, unsigned int> FormIDToIndexMap;
    BSTHashMap<unsigned int, unsigned int> IndexToFormIDMap;
    unsigned int iCurrentIndex;
};
