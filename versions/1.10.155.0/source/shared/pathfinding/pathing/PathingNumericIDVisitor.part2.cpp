#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <windows.h>

// @f4 0x14077b410
// PathingNumericIDVisitor::FixupNumericID   pathingnumericidvisitor.cpp:35
namespace f4m_14077b420 {
// src: PC_PDB_2019 0x14077b420

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiValue, unsigned int auiSeed);
}

template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

struct BSTDefaultScatterTable {};

template <class K, class V, class Table>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> entry_type;

    __forceinline const entry_type* Find(const K& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        const entry_type* pFound = 0;
        if (pTable) {
            const entry_type* pEntry = &pTable[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool GetAt(const K& akKey, V& arValue) const
    {
        const entry_type* pEntry = Find(akKey);
        bool bFound = pEntry != 0;
        if (bFound) {
            arValue = pEntry->value;
        }
        return bFound;
    }

    char pad00[0x0c];
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    char pad20[0x08];
    entry_type* pTable;
};

class BSPathingNumericIDVisitor
{
public:
    virtual void FixupNumericID(unsigned int& arInOutID) = 0;
};

class PathingNumericIDVisitor : public BSPathingNumericIDVisitor
{
public:
    virtual void FixupNumericID(unsigned int& arInOutID);

    const BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable>& CheckinIDRemap;
};

void PathingNumericIDVisitor::FixupNumericID(unsigned int& arInOutID)
{
    unsigned int uiNewID = arInOutID;
    CheckinIDRemap.GetAt(arInOutID, uiNewID);
    arInOutID = uiNewID;
}
}   // namespace f4m_14077b420
