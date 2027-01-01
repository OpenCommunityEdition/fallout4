#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Setting.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <new>
#include <windows.h>
#include "BSScrapArray.h"
#include <string.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x1425616f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshEdgeHandle,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:301
namespace f4m_142561700 {
class BSNavmeshInfo;

// src: PDB (BSNavmeshTriHandle)
struct BSNavmeshTriHandle
{
    bool operator==(const BSNavmeshTriHandle& other) const { return pNavmesh == other.pNavmesh && iTriangle == other.iTriangle; }

    BSNavmeshInfo* pNavmesh;   // 00
    uint16_t iTriangle;        // 08
};

// src: PDB (BSNavmeshEdgeHandle), 0x18 bytes
struct BSNavmeshEdgeHandle : BSNavmeshTriHandle
{
    bool operator==(const BSNavmeshEdgeHandle& other) const
    {
        return BSNavmeshTriHandle::operator==(other) && iEdgeIndex == other.iEdgeIndex;
    }

    int iEdgeIndex;   // 10
};

// src: modding community (BSTScatterTableEntry)
template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key key;                          // 00
    Value value;                      // 18
    BSTScatterTableEntry* pNext;      // 20
};

// src: PDB (BSTScatterTableKernel)
template <class Key, class Value>
class BSTScatterTableKernel
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const Key& aKey) const;

    uint32_t unk00;        // 00
    uint32_t uiSize;       // 04
    uint32_t uiFree;       // 08
    uint32_t uiLastFree;   // 0C
    Entry* pTerminator;    // 10
};

// src: PC_PDB_2019 0x142561700
template <class Key, class Value>
const BSTScatterTableEntry<Key, Value>* BSTScatterTableKernel<Key, Value>::GetAt(const Entry* apTable, unsigned int aHashValue, const Key& aKey) const
{
    const Entry* result = 0;
    if (apTable) {
        const Entry* entry = &apTable[aHashValue & (uiSize - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->key == aKey) {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != pTerminator);
        }
    }
    return result;
}

template class BSTScatterTableKernel<BSNavmeshEdgeHandle, unsigned short>;
}   // namespace f4m_142561700

// @f4 0x1425619f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshEdgeHandle,unsigned short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:360
namespace f4m_142561a00 {
unsigned char BSTScatterTableKernel_QContainsKey(__int64 a0, __int64 a1, int a2, __int64 a3)
{
    __int64 v1003;
    __int64 v1004;
    unsigned int v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1001;
    __int64 v1010;
    unsigned int v1011;
    unsigned int v1012;
    __int64 t2;
    __int64 t3;
    v1003 = (unsigned int)((unsigned int)0);
    v1004 = (__int64)((__int64)(a0));
    if ((__int64)(a1) != (__int64)0) {
        v1005 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 4));
        v1006 = (unsigned int)((unsigned int)(a2));
        v1007 = (unsigned int)(v1005 - (unsigned int)1);
        v1008 = (__int64)(v1007 & v1006);
        t2 = (__int64)(v1008 << (int)2);
        v1009 = (__int64)(v1008 + t2);
        t3 = (__int64)(v1009 << (int)3);
        v1001 = (__int64)((__int64)(a1) + t3);
        if (v1001 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1001) + 32) != v1003) {
                v1010 = (__int64)(*(__int64*)((char*)((__int64)(a3))));
                while (true) {
                    if ((__int64)*(__int64*)((char*)(v1001)) == v1010) {
                        v1011 = (unsigned int)(*(unsigned short*)((char*)((__int64)(a3)) + 8));
                        if ((unsigned short)*(unsigned short*)((char*)(v1001) + 8) == (unsigned short)(v1011)) {
                            v1012 = (unsigned int)(*(int*)((char*)((__int64)(a3)) + 16));
                            if ((int)*(int*)((char*)(v1001) + 16) == (int)(v1012)) {
                                v1003 = v1001;
                                break;
                            }
                        }
                    }
                    v1001 = (__int64)(*(__int64*)((char*)(v1001) + 32));
                    if (v1001 == (__int64)0) break;
                    if (v1001 == (__int64)*(__int64*)((char*)(v1004) + 16)) break;
                }
            }
        }
    }
    return (unsigned char)(v1003 != (__int64)0);
}
}   // namespace f4m_142561a00
