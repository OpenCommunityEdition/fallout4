#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "TESForm.h"
#include "MemoryManager.h"

// @f4 0x14024a7e0
// PowerUtils::PowerGrid::RemoveEdgeFromNode   workshop.cpp:3597
namespace f4m_14024a7f0 {
// src: PC_PDB_2019 0x14024a7f0

namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned int auiValue, unsigned int auiStart);
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiValue, unsigned int auiStart);
}

// src: PC_PDB_2019 (class name)
class TESObjectREFR : public TESForm {
};

namespace PowerUtils {
// One edge of the power grid: the node it leads to and the wire/connector that makes it.
struct GridConnection {
    GridConnection(unsigned int auiToNode, unsigned int auiConnection) : uiToNode(auiToNode), uiConnection(auiConnection) {}
    bool operator==(const GridConnection& a) const { return uiToNode == a.uiToNode && uiConnection == a.uiConnection; }

    unsigned int uiToNode;
    unsigned int uiConnection;
};
}

// src: PC_PDB_2019 (class name)
template <class K>
struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const K& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        return uiCRC;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection> {
    unsigned int operator()(const PowerUtils::GridConnection& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aKey), 0);
        return uiCRC;
    }
};

// src: PC_PDB_2019 (class name)
struct BSTScatterTableDefaultKVStorage {
};
// src: PC_PDB_2019 (class name)
struct BSTSetKeyValuePolicy {
};

// src: PC_PDB_2019 (class name)
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    ~BSTScatterTableEntry() { pNext = 0; }
    const K& GetKey() const { return key; }

    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class Storage>
struct BSTScatterTableEntry<K, K, Storage> {
    ~BSTScatterTableEntry() { pNext = 0; }
    const K& GetKey() const { return key; }

    K key;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 (class name)
template <class Entry>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class name)
template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef Hash hasher;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

// src: PC_PDB_2019 (class name)
template <class Traits>
struct BSTScatterTableKernel {
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    uint32_t unk00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    entry_type* pSentinel;
};

// src: PC_PDB_2019 (class name)
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public BSTScatterTableHeapAllocator<typename Traits::entry_type> {
public:
    typedef typename Traits::entry_type entry_type;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;

    unsigned int size() const { return this->uiCapacity - this->uiFree; }

    __forceinline entry_type* Find(entry_type* apEntries, unsigned int auiHash, key_type aKey) const
    {
        entry_type* pResult = 0;
        if (apEntries) {
            entry_type* p = &apEntries[auiHash & (this->uiCapacity - 1)];
            if (p && p->pNext) {
                do {
                    if (p->GetKey() == aKey) {
                        pResult = p;
                        break;
                    }
                    p = p->pNext;
                } while (p && p != this->pSentinel);
            }
        }
        return pResult;
    }

    __forceinline bool GetAt(key_type aKey, mapped_type& aValue) const
    {
        const unsigned int uiHash = typename Traits::hasher()(aKey);
        entry_type* p = Find(this->pEntries, uiHash, aKey);
        bool bFound = p != 0;
        if (bFound) {
            aValue = p->value;
        }
        return bFound;
    }

    __forceinline bool RemoveAt(key_type aKey)
    {
        const unsigned int uiHash = typename Traits::hasher()(aKey);
        if (this->pEntries) {
            entry_type* pEntry = &this->pEntries[uiHash & (this->uiCapacity - 1)];
            if (pEntry->pNext) {
                entry_type* pPrev = 0;
                do {
                    if (pEntry->GetKey() == aKey) {
                        entry_type* pNext = pEntry->pNext;
                        if (pNext == this->pSentinel) {
                            if (pPrev) {
                                pPrev->pNext = this->pSentinel;
                            }
                            pEntry->~entry_type();
                        } else {
                            pEntry->~entry_type();
                            memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                            pNext->pNext = 0;
                        }
                        ++this->uiFree;
                        return true;
                    }
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                } while (pEntry != this->pSentinel);
            }
        }
        return false;
    }

protected:
    ~BSTScatterTableBase();
};

// src: PC_PDB_2019 (class name)
template <class Traits>
class BSTScatterTable : public BSTScatterTableBase<Traits> {
public:
    ~BSTScatterTable() {}
};

// The word in front of the table.
struct BSTScatterTableHeader {
    void* unk00;
};

// src: PC_PDB_2019 (class name)
template <class K, class V>
struct BSTDefaultScatterTable {
    typedef BSTScatterTable<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > Type;
};

// src: PC_PDB_2019 (class name)
template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTScatterTableHeader, public Table<K, V>::Type {
};

// src: PC_PDB_2019 (class name)
template <class K, template <class> class Hash>
class BSTSet : public BSTScatterTableHeader,
               public BSTScatterTable<BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, Hash<K>,
                   BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> > {
public:
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

namespace PowerUtils {
// src: PC_PDB_2019 (class name)
class PowerGrid {
public:
    typedef BSTSet<GridConnection, BSTScatterTableDefaultHashPolicy> ConnectionSet;

private:
    void RemoveEdgeFromNode(TESObjectREFR* apFromNode, TESObjectREFR* apToNode, TESObjectREFR* apConnection);

public:
    BSTHashMap<unsigned int, ConnectionSet*, BSTDefaultScatterTable> AdjacencyMap;  // +0x00
    uint64_t LoadGameDataA[3];                                                        // +0x30 (BSTArray<GridSaveLoadData>)
    unsigned int LoadElement;                                                         // +0x48
    uint64_t CurrentlyPoweredA[3];                                                    // +0x50 (BSTArray<unsigned int>)
    float fCapacity;                                                                  // +0x68
    float fLoad;                                                                      // +0x6c
};

// src: PC_PDB_2019 0x14024a7f0
void PowerGrid::RemoveEdgeFromNode(TESObjectREFR* apFromNode, TESObjectREFR* apToNode, TESObjectREFR* apConnection)
{
    ConnectionSet* pConnections;
    if (AdjacencyMap.GetAt(apFromNode->iFormID, pConnections)) {
        if (pConnections) {
            GridConnection kConnection(apToNode->iFormID, apConnection ? apConnection->iFormID : 0);
            pConnections->RemoveAt(kConnection);
            if (pConnections->size() == 0) {
                delete pConnections;
                AdjacencyMap.RemoveAt(apFromNode->iFormID);
            }
        }
    }
}
}
}   // namespace f4m_14024a7f0
