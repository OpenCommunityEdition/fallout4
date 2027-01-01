#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include "BSTArray.h"
#include <cstdint>
#include <float.h>
#include <stdint.h>
#include <memory>
#include "BSSpinLock.h"
#include <string.h>
#include "havok_base.h"

// @f4 0x14256bdf0
// BSPlatform::BSBNetAccountInfo::AcceptLegalDocument   bsbnetaccountinfo.cpp:41
namespace f4m_14256be00 {
// The array's allocator functor for the length of one call.
template <class A> struct FunctorScope_14256be00
{
    FunctorScope_14256be00(A* apAllocator) : functor(apAllocator) {}
    ~FunctorScope_14256be00() { functor.allocator = 0; }
    BSTArrayAllocatorFunctor<A> functor;
};

// The element store is reserved while the functor lives; the item is written after it is gone.
static __forceinline uint32_t Reserve(BSTArrayHeapAllocator* apAllocator, BSTArrayBase* apBase)
{
    FunctorScope_14256be00<BSTArrayHeapAllocator> scope(apAllocator);
    return apBase->AddUninitialized(scope.functor, apAllocator->capacity, 4);
}

namespace BSPlatform {
class BSBNetAccountInfo {
public:
    void AcceptLegalDocument(int aiDocumentId);
    char pad0[0x28];
    typedef struct {
        void* data;
        uint32_t capacity;
        char pad_c[4];
        BSTArrayBase base;
    } Array;
    Array AcceptedLegalDocuments;
};
}

// src: PC_PDB_2019 0x14256be00
void BSPlatform::BSBNetAccountInfo::AcceptLegalDocument(int aiDocumentId)
{
    typedef struct { uint32_t v; } I; I i; i.v = 0;
    typedef struct { uint32_t v; } N; N n; n.v = AcceptedLegalDocuments.base.size;
    if (n.v != 0) {
        typedef struct { int* p; } P; P d; d.p = (int*)AcceptedLegalDocuments.data;
        do { if (d.p[i.v] == aiDocumentId) return; ++i.v; } while (i.v < n.v);
    }
    BSPlatform::BSBNetAccountInfo::Array* a = &AcceptedLegalDocuments;
    BSTArrayHeapAllocator* alloc = (BSTArrayHeapAllocator*)a;
    uint32_t index = Reserve(alloc, &a->base);
    if (index == 0xffffffff) return;
    int* item = (int*)a->data + index;
    if (item) *item = aiDocumentId;
}
}   // namespace f4m_14256be00

// @f4 0x14256be80
// BSPlatform::BSBNetAccountInfo::GetAcceptedLegalDocuments   bsbnetaccountinfo.cpp:64
namespace f4m_14256be90 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void BSTArray_CopyTo(void*);

void BSPlatform_BSBNetAccountInfo_GetAcceptedLegalDocuments(Object* apArg1)
{
    BSTArray_CopyTo(&apArg1->m28);
}
}   // namespace f4m_14256be90

// @f4 0x14256be90
// BSPlatform::BSBNetAccountInfo::Clear   bsbnetaccountinfo.cpp:72
namespace f4m_14256bea0 {
// src: PC_PDB_2019 0x14256bea0
// void BSPlatform::BSBNetAccountInfo::Clear() (BSPlatform/BSBNetAccountInfo.cpp): empties the account details.

extern const char DAT_142c4bb83[];   // ""

// src: PC_PDB_2019 (DynamicMemoryManagementPol<T,N>)
template <class T, int N>
class DynamicMemoryManagementPol
{
};

// src: PC_PDB_2019 (BSStringT<char,-1,DynamicMemoryManagementPol>)
template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N>
{
public:
    bool Set(const T* string, uint64_t maxLength = 0);

    T* pString;         // 00
    uint16_t sLen;      // 08
    uint16_t sMaxLen;   // 0a
};

// The heap array of accepted legal documents (BSTArray<int, BSTArrayHeapAllocator>).
struct IntArray14256bea0 : BSTArrayHeapAllocator, BSTArrayBase
{
    void Clear(bool abFreeMemory)
    {
        if (data) {
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {

// src: PC_PDB_2019 (BSPlatform::BSBNetAccountInfo)
class BSBNetAccountInfo
{
public:
    void Clear();

    BSStringT<char, -1, DynamicMemoryManagementPol> sEmailAddress;   // 00
    BSStringT<char, -1, DynamicMemoryManagementPol> sUsername;       // 10
    bool bNewsOptIn;                                                 // 20
    bool bCoppaCompliant;                                            // 21
    IntArray14256bea0 AcceptedLegalDocuments;                        // 28
};

void BSBNetAccountInfo::Clear()
{
    sEmailAddress.Set(DAT_142c4bb83);
    sUsername.Set(DAT_142c4bb83);
    bNewsOptIn = false;
    bCoppaCompliant = false;
    AcceptedLegalDocuments.Clear(true);
}

}   // namespace BSPlatform
}   // namespace f4m_14256bea0

// @f4 0x14256bef0
// BSPlatform::BSBNetAccountInfo::ValidForQuickCreate   bsbnetaccountinfo.cpp:87
namespace f4m_14256bf00 {
// Answers whether the 16-bit count at offset 0x8 is non-zero and the flag at offset 0x21 is set.
bool BSPlatform_BSBNetAccountInfo_ValidForQuickCreate(const char* object)
{
    return *reinterpret_cast<const unsigned short*>(object + 0x8) != 0 && object[0x21] != 0;
}
}   // namespace f4m_14256bf00
