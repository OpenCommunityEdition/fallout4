#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x141ed2120
// hkbExpressionData::hkbExpressionData
namespace f4m_141ed2130 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
    unsigned char m11; // +0x11
    unsigned char m12; // +0x12
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
    unsigned char m11; // +0x11
    unsigned char m12; // +0x12
};

void hkStringPtr_ctor(void*, void*);

void* hkbExpressionData_ctor(Object2* apArg1, Object* apArg2)
{
    hkStringPtr_ctor(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    apArg1->m10 = apArg2->m10;
    apArg1->m11 = apArg2->m11;
    apArg1->m12 = apArg2->m12;
    return apArg1;
}
}   // namespace f4m_141ed2130

// @f4 0x141ed21a0
// hkRefPtr<hkbExpressionDataArray>::~hkRefPtr<hkbExpressionDataArray>   hkrefptr.inl:61
namespace f4m_141ed21b0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141ed21b0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141ed21b0();
};

hkRefPtr_141ed21b0::~hkRefPtr_141ed21b0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141ed21b0

// @f4 0x141ed2520
// hkbExpressionData::operator=
namespace f4m_141ed2530 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
    unsigned char m11; // +0x11
    unsigned char m12; // +0x12
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
    unsigned char m11; // +0x11
    unsigned char m12; // +0x12
};

void hkStringPtr_op_assign(void*, void*);

void* hkbExpressionData_op_assign(Object2* apArg1, Object* apArg2)
{
    hkStringPtr_op_assign(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    apArg1->m10 = apArg2->m10;
    apArg1->m11 = apArg2->m11;
    apArg1->m12 = apArg2->m12;
    return apArg1;
}
}   // namespace f4m_141ed2530

// @f4 0x141ed2630
// hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>::_reserve   hkarray.inl:76
namespace f4m_141ed2640 {
struct HashSlot_141ed2640
{
    uint32_t value;
};

struct HashTable_141ed2640
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141ed2640* slot, void* key, HashTable_141ed2640* table, int capacity, int mode);

HashSlot_141ed2640* hkArrayBase_reserve(HashTable_141ed2640* table, HashSlot_141ed2640* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 2);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141ed2640

// @f4 0x141ed2680
// hkArrayBase<hkbExpressionData>::_reserve   hkarray.inl:76
namespace f4m_141ed2690 {
struct HashSlot_141ed2640;
struct HashTable_141ed2640;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141ed2640*,void*,HashTable_141ed2640*,int,int);

HashSlot* hkArrayBase_reserve_2(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141ed2640*)slot, key, (HashTable_141ed2640*)table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141ed2690

// @f4 0x141ed2730
// hkArrayBase<hkbExpressionData>::copy   hkarray.inl:99
namespace f4m_141ed2740 {
// Copies n expression entries from one Havok array buffer to another, element by element.

// src: PC_PDB_2019 (class name)
class hkStringPtr {
public:
    // src: PC_PDB_2019 0x1414b0210
    hkStringPtr& operator=(const hkStringPtr& other);

    const char* m_stringAndFlag;
};

// src: PC_PDB_2019 (class name); field names: Havok SDK
struct hkbExpressionData {
    hkStringPtr m_expression;
    int32_t m_assignmentVariableIndex;
    int32_t m_assignmentEventIndex;
    int8_t m_eventMode;
    bool m_raisedEvent;
    bool m_wasTrueInPreviousFrame;
};

// src: PC_PDB_2019 (class name)
template <typename T>
class hkArrayBase {
public:
    static void copy(T* dst, const T* src, int n);
};

// src: PC_PDB_2019 0x141ed2740
template <typename T>
void hkArrayBase<T>::copy(T* dst, const T* src, int n)
{
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
}

template class hkArrayBase<hkbExpressionData>;
}   // namespace f4m_141ed2740

// @f4 0x141ed2950
// hkRefPtr<hkbExpressionDataArray>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141ed2960 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_141ed2960 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141ed2960
template <>
void hkRefPtr<Obj_141ed2960>::setAndDontIncrementRefCount(Obj_141ed2960* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141ed2960
