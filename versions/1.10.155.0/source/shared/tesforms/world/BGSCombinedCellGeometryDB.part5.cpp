#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"

// @f4 0x14035dea0
// BGSCombinedCellGeometryDB::CDX::GetRefrKeys   bgscombinedcellgeometrydb.cpp:1309
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14035deb0 {
#define BSTARRAY_SPECIAL_MEMBERS

void BSBTreeFile_BPTree_CursorGoto(void* a, void* b, void* c);
bool BSBTreeFile_BPTree_CursorNext(void* a, void* b, void* c);

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void push_back(const T& val) {
        uint32_t idx = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, sizeof(T));
        T* dst = (T*)data + idx;
        if (dst) {
            *dst = val;
        }
    }
};

namespace BGSCombinedCellGeometryDB {

struct CDXInfoKey {
    uint64_t a;
    uint64_t b;
};

struct LoadTask {
    uint8_t pad0[0x100];
    BSTArray<uint32_t> refrKeys;
    uint8_t pad1[0x1c];
    uint32_t cellId;
};

struct CDX {
    uint8_t pad0[0x18];
    uint8_t Tr;

    void BGSCombinedCellGeometryDB_CDX_GetRefrKeys(void* aCursor, const CDXInfoKey& aCellKey, LoadTask* apTask);
};

void CDX::BGSCombinedCellGeometryDB_CDX_GetRefrKeys(void* aCursor, const CDXInfoKey& aCellKey, LoadTask* apTask)
{
    if (apTask->refrKeys.size == 0) {
        uint64_t keyPrefix = (aCellKey.a & 0xffffffffffffff86ULL) | 6;
        CDXInfoKey workingKey;
        {
            CDXInfoKey startRefrKey;
            startRefrKey.b = 0;
            workingKey.a = 0;
            workingKey.b = 0;
            startRefrKey.a = keyPrefix;
            BSBTreeFile_BPTree_CursorGoto(&Tr, aCursor, &startRefrKey);
        }
        if (BSBTreeFile_BPTree_CursorNext(&Tr, aCursor, &workingKey) && workingKey.a == keyPrefix) {
            uint32_t prev = apTask->cellId & 0xff000000;
            apTask->cellId = (uint32_t)(workingKey.b >> 32);
            *((uint8_t*)&apTask->cellId + 3) = 0;
            apTask->cellId |= prev;
            do {
                apTask->refrKeys.push_back((uint32_t)workingKey.b);
            } while (BSBTreeFile_BPTree_CursorNext(&Tr, aCursor, &workingKey) && workingKey.a == keyPrefix);
        }
    }
}

}
}   // namespace f4m_14035deb0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
