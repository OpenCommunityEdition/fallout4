#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>

// @f4 0x14024c660
// BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl   bstbtree.h:259
namespace f4m_14024c670 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    int m8;
    int mc;
    void* m10;
    Object2* m18;
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20;
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20;
    uint8_t pad28[0x40];
    int m68;
};

struct Object4
{
    int m0;
    uint8_t pad4[0x1c];
    void* m20;
    void* m28;
    uint8_t pad30[0x38];
    int m68;
};

struct StackObj40
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
};

struct StackObj50
{
    void* m0;
    int m8;
};

unsigned char BSTBTreePolicy_InsertEntry(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);

int BSTBTreePolicy_SetAtImpl(Object* arKey, void* arValue, void* apArg1)
{
    unsigned char tmp;
    StackObj50 tmp2;
    StackObj40 tmp3;
    int tmp4;
    if (arKey->m10 == 0)
    {
        Object3* value4;
        if (arKey->m18 != 0)
        {
            void* value = arKey->m18;
            arKey->m18 = (Object2*)arKey->m18->m20;
            value4 = (Object3*)value;
        }
        else
        {
            void* result = BSTObjectArenaScrapAlloc_Allocate(arKey, 0x80);
            arKey->mc += 8;
            value4 = (Object3*)result;
        }
        value4->m68 = 0;
        arKey->m10 = value4;
        value4->m20 = 0;
    }
    void* value5 = arKey->m10;
    tmp2.m0 = &tmp;
    tmp3.m8 = 0;
    tmp4 = 0;
    tmp2.m8 = 1;
    unsigned char result2 = BSTBTreePolicy_InsertEntry(arKey, value5, &tmp4, &tmp3, arValue, apArg1, &tmp2, 0);
    if (tmp4 != 0)
    {
        Object4* value9;
        if (arKey->m18 != 0)
        {
            void* value7 = arKey->m18;
            arKey->m18 = (Object2*)arKey->m18->m20;
            value9 = (Object4*)value7;
        }
        else
        {
            void* result3 = BSTObjectArenaScrapAlloc_Allocate(arKey, 0x80);
            arKey->mc += 8;
            value9 = (Object4*)result3;
        }
        value9->m68 = 1;
        value9->m20 = value5;
        value9->m0 = tmp3.m0;
        value9->m28 = tmp3.m8;
        arKey->m10 = value9;
    }
    arKey->m8 += tmp2.m8;
    return result2;
}
}   // namespace f4m_14024c670

// @f4 0x14024cd40
// BSTArray<PowerUtils::GridSaveLoadData,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_14024cd50 {
extern "C" {
bool __fastcall BSTArrayHeapAllocator_Allocate(void* alloc, uint32_t newCap, uint32_t elemSize);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize);
}

struct Elem_14024cd50 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    Elem_14024cd50() : a(0), b(0), c(0) {}
};

struct Arr_14024cd50 : public BSTArrayHeapAllocator {
    uint32_t uiSize;

    __forceinline void ConstructRange(uint32_t start, uint32_t count) {
        Elem_14024cd50* p = reinterpret_cast<Elem_14024cd50*>(data) + start;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem_14024cd50();
            ++p;
        }
    }

    bool SetSize(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x14024cd50
bool Arr_14024cd50::SetSize(uint32_t auiNewSize) {
    bool bResult = true;
    if (auiNewSize == 0) {
        if (reinterpret_cast<Elem_14024cd50*>(data)) {
            uiSize = 0;
        }
    } else if (auiNewSize == uiSize) {
        bResult = true;
    } else {
        if (auiNewSize > capacity) {
            if (capacity == 0) {
                bResult = BSTArrayHeapAllocator_Allocate(this, auiNewSize, sizeof(Elem_14024cd50));
            } else {
                bResult = BSTArrayHeapAllocator_Reallocate(this, auiNewSize, uiSize, 0, 0, sizeof(Elem_14024cd50));
            }
            if (bResult) {
                ConstructRange(uiSize, auiNewSize - uiSize);
            }
        } else if (auiNewSize >= uiSize) {
            ConstructRange(uiSize, auiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = auiNewSize;
    }
    return bResult;
}
}   // namespace f4m_14024cd50
