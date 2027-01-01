#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a87970
// hkxAttributeHolder::findAttributeGroupByName   hkxattributeholder.cpp:25
namespace f4m_141a87980 {
extern uint64_t hkString_strCasecmp(uint64_t, uint64_t);

uint64_t * hkxAttributeHolder_findAttributeGroupByName(int64_t argument1,int64_t argument2)
{
  int value1;
  uint64_t value2;
  int value3;
  int64_t value4;
  uint64_t *value5;

  if (argument2 == 0) {
    return (uint64_t *)0x0;
  }
  value3 = 0;
  if (0 < *(int *)(argument1 + 0x18)) {
    value4 = 0;
    do {
      value5 = (uint64_t *)(*(int64_t *)(argument1 + 0x10) + value4);
      value2 = *value5 & 0xfffffffffffffffe;
      if ((value2 != 0) && (value1 = (int)hkString_strCasecmp((uint64_t)(value2), (uint64_t)(argument2)), value1 == 0)) {
        return value5;
      }
      value3 = value3 + 1;
      value4 = value4 + 0x18;
    } while (value3 < *(int *)(argument1 + 0x18));
  }
  return (uint64_t *)0x0;
}
}   // namespace f4m_141a87980

// @f4 0x141a87cb0
// hkxAttributeGroup::hkxAttributeGroup   hkxattributegroup.h:35
namespace f4m_141a87cc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    unsigned int m14; // +0x14
};

void hkStringPtr_ctor(void*, void*);
void hkxAttributeGroup_op_assign(void*, void*);

void* hkxAttributeGroup_ctor(Object* apArg1, void* apArg2)
{
    hkStringPtr_ctor(apArg1, apArg2);
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m14 = 0x80000000;
    hkxAttributeGroup_op_assign(apArg1, apArg2);
    return apArg1;
}
}   // namespace f4m_141a87cc0

// @f4 0x141a87cf0
// hkArray<hkxAttributeGroup,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_141a87d00 {
// src: PC_PDB_2019 0x141a87d00
// Havok array copy assignment for one attribute group per element.

extern "C" {
void hkStringPtr_ctor(void* apStringPtr);
void hkxAttributeGroup_dtor(void* apGroup);
void hkxAttributeGroup_op_assign(void* apDest, const void* apSource);
}

class hkxAttributeGroup
{
public:
    void* mName;                        // 0x00 (a string pointer)
    void* mAttributes;                  // 0x08
    int mCount;                         // 0x10
    int mFlags;                         // 0x14

    hkxAttributeGroup(const hkxAttributeGroup& a)
    {
        hkStringPtr_ctor(this);
        mAttributes = 0;
        mCount = 0;
        mFlags = 0x80000000u;
        hkxAttributeGroup_op_assign(this, &a);
    }

    hkxAttributeGroup& operator=(const hkxAttributeGroup& a)
    {
        hkxAttributeGroup_op_assign(this, &a);
        return *this;
    }

    ~hkxAttributeGroup()
    {
        hkxAttributeGroup_dtor(this);
    }
};

typedef hkArray<hkxAttributeGroup, hkContainerHeapAllocator> AttributeArray;

AttributeArray* hkArray_op_assign(AttributeArray* pThis, const AttributeArray& a)
{
    *pThis = a;
    return pThis;
}
}   // namespace f4m_141a87d00

// @f4 0x141a87e40
// hkArrayBase<hkxAttributeGroup>::_reserve   hkarray.inl:76
namespace f4m_141a87e50 {
struct HashSlot;
struct HashTable;

struct HashSlot_141a87e50
{
    uint32_t value;
};

struct HashTable_141a87e50
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*, void*, HashTable*, int, int);

HashSlot_141a87e50* hkArrayBase_reserve(HashTable_141a87e50* table, HashSlot_141a87e50* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(reinterpret_cast<HashSlot*>(slot), key, reinterpret_cast<HashTable*>(table), capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141a87e50

// @f4 0x141a87e90
// hkArrayBase<hkxAttributeGroup>::copy   hkarray.inl:99
namespace f4m_141a87ea0 {
void hkxAttributeGroup_op_assign(unsigned __int64, unsigned __int64);

void hkArrayBase_copy(unsigned __int64 apArg1, unsigned __int64 apArg2, int apArg3)
{
    if (apArg3 > 0)
    {
        unsigned __int64 cur = apArg1;
        unsigned __int64 cur2 = (unsigned int)apArg3;
        do
        {
            hkxAttributeGroup_op_assign(cur, (apArg2 - apArg1) + cur);
            cur = cur + 0x18;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
}
}   // namespace f4m_141a87ea0
