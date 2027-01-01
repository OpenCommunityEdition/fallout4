#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include <windows.h>

// @f4 0x142126a20
// Scaleform::HashSetBase<Scaleform::GFx::ResourceWeakLib::ResourceNode,Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp,Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp,Scaleform::AllocatorGH<   sf_hash.h:741
namespace f4m_142126a30 {
namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    SPInt NextInChain;
    UPInt HashValue;
    T Value;

    HashsetCachedEntry() : NextInChain(-2) {}
    HashsetCachedEntry(const HashsetCachedEntry& e)
        : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    HashsetCachedEntry(const T& key, SPInt next)
        : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    UPInt GetCachedHash(UPInt maskValue) const { (void)maskValue; return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
};

namespace GFx {

class Resource;

class ResourceLib {
public:
    class ResourceSlot;
};

class ResourceWeakLib {
public:
    struct ResourceNode {
        enum NodeType {
            Node_Resolver,
            Node_Resource
        };

        struct HashOp {};

        NodeType Type;
        union {
            ResourceLib::ResourceSlot* pResolver;
            Resource* pResource;
        };
    };
};

} // namespace GFx

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
    enum { HashMinSize = 8 };

    struct TableType {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    TableType* pTable;

    Entry& E(UPInt index) {
        return *(reinterpret_cast<Entry*>(pTable + 1) + index);
    }

    void setRawCapacity(void* pmemAddr, UPInt newSize);

    void checkExpand(void* pmemAddr) {
        if (pTable == 0) {
            setRawCapacity(pmemAddr, HashMinSize);
        } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }

    // src: PC_PDB_2019 0x142126a30
    template <class K>
    void add(void* pmemAddr, const K& key, UPInt hashValue) {
        checkExpand(pmemAddr);
        hashValue &= pTable->SizeMask;

        pTable->EntryCount++;

        SPInt index = hashValue;
        Entry* naturalEntry = &E(index);

        if (naturalEntry->IsEmpty()) {
            naturalEntry->NextInChain = -1;
            naturalEntry->Value = key;
        } else {
            SPInt blankIndex = index;
            do {
                blankIndex = (blankIndex + 1) & pTable->SizeMask;
            } while (!E(blankIndex).IsEmpty());

            Entry* blankEntry = &E(blankIndex);

            if (naturalEntry->GetCachedHash(pTable->SizeMask) == static_cast<UPInt>(index)) {
                ::new (blankEntry) Entry(*naturalEntry);
                naturalEntry->Value = key;
                naturalEntry->NextInChain = blankIndex;
            } else {
                SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
                for (;;) {
                    Entry* e = &E(collidedIndex);
                    if (e->NextInChain == index) {
                        ::new (blankEntry) Entry(*naturalEntry);
                        e->NextInChain = blankIndex;
                        break;
                    }
                    collidedIndex = e->NextInChain;
                }

                naturalEntry->Value = key;
                naturalEntry->NextInChain = -1;
            }
        }

        naturalEntry->SetCachedHash(hashValue);
    }
};

template void HashSetBase<
    GFx::ResourceWeakLib::ResourceNode,
    GFx::ResourceWeakLib::ResourceNode::HashOp,
    GFx::ResourceWeakLib::ResourceNode::HashOp,
    AllocatorGH<GFx::ResourceWeakLib::ResourceNode, 2>,
    HashsetCachedEntry<GFx::ResourceWeakLib::ResourceNode, GFx::ResourceWeakLib::ResourceNode::HashOp>
>::add<GFx::ResourceWeakLib::ResourceNode>(
    void* pmemAddr,
    const GFx::ResourceWeakLib::ResourceNode& key,
    UPInt hashValue);

} // namespace Scaleform
}   // namespace f4m_142126a30
