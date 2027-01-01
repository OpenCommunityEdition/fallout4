#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "Setting.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSExtraData.h"
#include "MemoryManager.h"
#include <new>
#include "TESObjectREFR.h"
#include "BSSimpleList.h"
#include <string.h>
#include "BSHandleRefObject.h"
#include "hkPlanarPrelude.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include <stdlib.h>

// @f4 0x140241d30
// BSTArray<BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140241d40 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};
struct NiQuaternion { float w, x, y, z; };
struct BSIntrusiveRefCounted { long refCount; };

namespace BSConnectPoint {
class Parent : public BSIntrusiveRefCounted {
    BSFixedString ParentName, Name;
    NiQuaternion Rot;
    NiPoint3 Pos;
    float fScale;
public:
    static void operator delete(void* ptr) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(ptr, false);
    }
};
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefPolicy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* previous = pPtr;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
            delete previous;
    }
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};
typedef BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> ParentPtr;
template<>
// src: PC_PDB_2019 0x140241d40
void BSTArray<ParentPtr, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    ParentPtr* first = static_cast<ParentPtr*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~ParentPtr();
}
}   // namespace f4m_140241d40
