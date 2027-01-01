#include "f4_common.h"
#include <windows.h>
#include <math.h>

// @f4 0x14215b200
// Scaleform::GFx::AS3::Instances::FunctionBase::toStringProto   as3_obj_function.cpp:141
namespace f4m_14215b210 {
// src: PC_PDB_2019 0x14215b210 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d38004[];
extern uint8_t DAT_142eaf310[];
extern uint8_t DAT_142eafbf0[];
extern uint8_t DAT_142ec3a48[];
uint8_t* GFx_ASStringManager_CreateConstStringNode(uint8_t*, uint8_t*, uint64_t, uint32_t);
uint8_t* Scaleform_LongFormatter_ctor(uint8_t*, uint32_t);
void AS3_Value_Assign(uint8_t*, uint8_t*);
void GFx_ASString_Append(uint8_t*, uint8_t*, uint64_t);
void GFx_ASStringNode_ReleaseNode(uint8_t*);
void Scaleform_Formatter_dtor(uint8_t*);

void Instances_FunctionBase_toStringProto(uint8_t* a0, uint8_t* a1, uint8_t* a2, uint8_t* a3, uint32_t a4, uint8_t* a5)
{
    uint64_t l88;
    uint8_t l78[96];
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    uint8_t* r2;
    uint32_t t3;
    uint64_t t4;
    uint64_t t5;
    uint64_t t6;
    uint8_t* r7;
    uint32_t t8;
    uint64_t t9;
    uint64_t t10;
    uint64_t t11;
    uint8_t* r12;
    uint32_t t13;
    uint64_t t14;
    if (((*(uint32_t*)(a2) & 0x1f) != 0xe)) {
        if (((*(uint32_t*)(a2) & 0x1f) == 5)) {
            Scaleform_LongFormatter_ctor(((uint8_t*)l78), *(uint32_t*)(a2 + 0x10));
            t0 = *(uint64_t*)(a1 + 0x10);
            t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x208);
            r2 = GFx_ASStringManager_CreateConstStringNode((uint8_t*)t1, DAT_142ec3a48, (uint64_t)0x11, 0);
            l88 = (uint64_t)r2;
            *(uint32_t*)(r2 + 0x18) = (*(uint32_t*)(r2 + 0x18) + 1);
            *(uint32_t*)((uint8_t*)l78 + 0x30) = ((*(uint32_t*)((uint8_t*)l78 + 0x30) & 0xfffffff0u) | 0x10);
            ((void (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)l78) + 0x18))(((uint8_t*)l78));
            v0 = 0xffffffffffffffffull;
            do {
                v0 = (v0 + (uint64_t)1);
            } while ((*(uint8_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)l78 + 0x28) + v0)) != (uint8_t)0x0));
            GFx_ASString_Append((uint8_t*)&l88, (uint8_t*)*(uint64_t*)((uint8_t*)l78 + 0x28), v0);
            GFx_ASString_Append((uint8_t*)&l88, DAT_142d38004, (uint64_t)1);
            AS3_Value_Assign(a3, (uint8_t*)&l88);
            t3 = *(uint32_t*)((uint8_t*)(uint8_t*)l88 + 0x18);
            t4 = l88;
            *(uint32_t*)((uint8_t*)(uint8_t*)t4 + 0x18) = (t3 - 1);
            if (((t3 - 1) == 0)) {
                GFx_ASStringNode_ReleaseNode((uint8_t*)t4);
            }
            *(uint64_t*)((uint8_t*)l78 + 0x18) = (uint64_t)DAT_142eaf310;
            Scaleform_Formatter_dtor(((uint8_t*)l78));
        } else {
            t5 = *(uint64_t*)(a1 + 0x10);
            t6 = *(uint64_t*)((uint8_t*)(uint8_t*)t5 + 0x208);
            r7 = GFx_ASStringManager_CreateConstStringNode((uint8_t*)t6, DAT_142eafbf0, (uint64_t)0x16, 0);
            l88 = (uint64_t)r7;
            *(uint32_t*)(r7 + 0x18) = (*(uint32_t*)(r7 + 0x18) + 1);
            AS3_Value_Assign(a3, (uint8_t*)&l88);
            t8 = *(uint32_t*)((uint8_t*)(uint8_t*)l88 + 0x18);
            t9 = l88;
            *(uint32_t*)((uint8_t*)(uint8_t*)t9 + 0x18) = (t8 - 1);
            if (((t8 - 1) == 0)) {
                GFx_ASStringNode_ReleaseNode((uint8_t*)t9);
            }
        }
    } else {
        t10 = *(uint64_t*)(a1 + 0x10);
        t11 = *(uint64_t*)((uint8_t*)(uint8_t*)t10 + 0x208);
        r12 = GFx_ASStringManager_CreateConstStringNode((uint8_t*)t11, DAT_142eafbf0, (uint64_t)0x16, 0);
        l88 = (uint64_t)r12;
        *(uint32_t*)(r12 + 0x18) = (*(uint32_t*)(r12 + 0x18) + 1);
        AS3_Value_Assign(a3, (uint8_t*)&l88);
        t13 = *(uint32_t*)((uint8_t*)(uint8_t*)l88 + 0x18);
        t14 = l88;
        *(uint32_t*)((uint8_t*)(uint8_t*)t14 + 0x18) = (t13 - 1);
        if (((t13 - 1) == 0)) {
            GFx_ASStringNode_ReleaseNode((uint8_t*)t14);
        }
    }
}
}   // namespace f4m_14215b210

// @f4 0x14215fee0
// Scaleform::Alg::QuickSortSlicedSafe<Scaleform::ArrayDH<Scaleform::Pair<Scaleform::GFx::AS3::Value const *,unsigned long>,2,Scaleform::ArrayDefaultPolicy>,Scaleform::GFx::AS3::Impl::CompareValuePtr>   sf_alg.h:281
namespace f4m_14215fef0 {
// src: PC_PDB_2019 0x14215fef0

namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;

template <class T>
__forceinline void Swap(T& a, T& b)
{
    T temp(a);
    a = b;
    b = temp;
}

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH {
public:
    T* Data;
    UPInt Size;
    SizePolicy Policy;
    void* pHeap;

    __forceinline T& operator[](UPInt index) { return Data[index]; }
    __forceinline const T& operator[](UPInt index) const { return Data[index]; }
};

template <class F, class S>
struct Pair {
    F First;
    S Second;

    Pair() {}
    Pair(const F& f, const S& s) : First(f), Second(s) {}

    friend __forceinline void Swap(Pair& a, Pair& b)
    {
        Swap(a.First, b.First);
        Swap(a.Second, b.Second);
    }
};

namespace Alg {

template <class Array, class Less>
bool QuickSortSlicedSafe(Array& arr, UPInt start, UPInt end, Less less)
{
    enum {
        Threshold = 9,
        MaxStack  = 80
    };

    if (end - start < 2)
        return true;

    SPInt stack[MaxStack];
    SPInt* top   = stack;
    SPInt base   = (SPInt)start;
    SPInt limit  = (SPInt)end;

    for (;;)
    {
        SPInt len = limit - base;
        SPInt i, j, pivot;

        if (len > Threshold)
        {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);

            i = base + 1;
            j = limit - 1;

            if (less(arr[j], arr[i]))
                Swap(arr[j], arr[i]);
            if (less(arr[base], arr[i]))
                Swap(arr[base], arr[i]);
            if (less(arr[j], arr[base]))
                Swap(arr[j], arr[base]);

            for (;;)
            {
                do {
                    i++;
                    if (i >= limit)
                        return false;
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                    if (j < 0)
                        return false;
                } while (less(arr[base], arr[j]));

                if (i > j)
                    break;

                Swap(arr[i], arr[j]);
            }

            Swap(arr[base], arr[j]);

            if (j - base > limit - i)
            {
                top[0] = base;
                top[1] = j;
                base   = i;
            }
            else
            {
                top[0] = i;
                top[1] = limit;
                limit  = j;
            }
            top += 2;
        }
        else
        {
            j = base;
            i = j + 1;

            for (; i < limit; j = i, i++)
            {
                for (; less(arr[j + 1], arr[j]); j--)
                {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base)
                        break;
                }
            }
            if (top > stack)
            {
                top  -= 2;
                base  = top[0];
                limit = top[1];
            }
            else
            {
                break;
            }
        }
    }
    return true;
}

} // namespace Alg

namespace GFx {
namespace AS3 {

class VM;
class Value;

namespace Impl {

template <class F, class S, class T>
struct Triple {
    F First;
    S Second;
    T Third;

    Triple(const F& f, const S& s, const T& t) : First(f), Second(s), Third(t) {}
};

typedef Pair<const Value*, unsigned long> ValuePtrIdxPair;
typedef Pair<double, unsigned long> DoubleIdxPair;
typedef Triple<double, const Value*, unsigned long> DoubleValIdxTriple;

class CompareOn {
    VM& Vm;
    const ArrayDH<Value, 2, ArrayDefaultPolicy>& Fields;
    const ArrayDH<unsigned long, 2, ArrayDefaultPolicy>& Flags;

    double Compare(const Value& a, const Value& b) const;
public:
    __forceinline bool operator()(const ValuePtrIdxPair& a, const ValuePtrIdxPair& b) const
    {
        return Compare(*a.First, *b.First) < 0.0;
    }
};

class CompareValuePtr {
    const bool Desc;
    VM& Vm;
    const Value& Func;

    int Compare(const Value& a, const Value& b) const;
public:
    __forceinline bool operator()(const ValuePtrIdxPair& a, const ValuePtrIdxPair& b) const
    {
        if (Desc)
            return Compare(*b.First, *a.First) < 0;
        return Compare(*a.First, *b.First) < 0;
    }
};

class CompareAsNumber {
    const bool Desc;
public:
    __forceinline bool operator()(const DoubleValIdxTriple& a, const DoubleValIdxTriple& b) const
    {
        if (Desc)
            return b.First < a.First;
        return a.First < b.First;
    }
};

class CompareAsNumberInd {
    const bool Desc;
public:
    __forceinline bool operator()(const DoubleIdxPair& a, const DoubleIdxPair& b) const
    {
        if (Desc)
            return b.First < a.First;
        return a.First < b.First;
    }
};

} // namespace Impl
} // namespace AS3
} // namespace GFx

template bool Alg::QuickSortSlicedSafe<
    ArrayDH<Pair<const GFx::AS3::Value*, unsigned long>, 2, ArrayDefaultPolicy>,
    GFx::AS3::Impl::CompareValuePtr>(
    ArrayDH<Pair<const GFx::AS3::Value*, unsigned long>, 2, ArrayDefaultPolicy>&,
    UPInt, UPInt, GFx::AS3::Impl::CompareValuePtr);

} // namespace Scaleform
}   // namespace f4m_14215fef0

// @f4 0x1421602c0
// Scaleform::Alg::QuickSortSlicedSafe<Scaleform::ArrayDH<Scaleform::GFx::AS3::Impl::Triple<double,Scaleform::GFx::AS3::Value const *,unsigned long>,2,Scaleform::ArrayDefaultPolicy>,Scaleform::GFx::AS3::   sf_alg.h:281
namespace f4m_1421602d0 {
// src: PC_PDB_2019 0x1421602d0

namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;

template <class T>
__forceinline void Swap(T& a, T& b)
{
    T temp(a);
    a = b;
    b = temp;
}

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH {
public:
    T* Data;
    UPInt Size;
    SizePolicy Policy;
    void* pHeap;

    __forceinline T& operator[](UPInt index) { return Data[index]; }
    __forceinline const T& operator[](UPInt index) const { return Data[index]; }
};

template <class F, class S>
struct Pair {
    F First;
    S Second;

    Pair() {}
    Pair(const F& f, const S& s) : First(f), Second(s) {}

    friend __forceinline void Swap(Pair& a, Pair& b)
    {
        Swap(a.First, b.First);
        Swap(a.Second, b.Second);
    }
};

namespace Alg {

template <class Array, class Less>
bool QuickSortSlicedSafe(Array& arr, UPInt start, UPInt end, Less less)
{
    enum {
        Threshold = 9,
        MaxStack  = 80
    };

    if (end - start < 2)
        return true;

    SPInt stack[MaxStack];
    SPInt* top   = stack;
    SPInt base   = (SPInt)start;
    SPInt limit  = (SPInt)end;

    for (;;)
    {
        SPInt len = limit - base;
        SPInt i, j, pivot;

        if (len > Threshold)
        {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);

            i = base + 1;
            j = limit - 1;

            if (less(arr[j], arr[i]))
                Swap(arr[j], arr[i]);
            if (less(arr[base], arr[i]))
                Swap(arr[base], arr[i]);
            if (less(arr[j], arr[base]))
                Swap(arr[j], arr[base]);

            for (;;)
            {
                do {
                    i++;
                    if (i >= limit)
                        return false;
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                    if (j < 0)
                        return false;
                } while (less(arr[base], arr[j]));

                if (i > j)
                    break;

                Swap(arr[i], arr[j]);
            }

            Swap(arr[base], arr[j]);

            if (j - base > limit - i)
            {
                top[0] = base;
                top[1] = j;
                base   = i;
            }
            else
            {
                top[0] = i;
                top[1] = limit;
                limit  = j;
            }
            top += 2;
        }
        else
        {
            j = base;
            i = j + 1;

            for (; i < limit; j = i, i++)
            {
                for (; less(arr[j + 1], arr[j]); j--)
                {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base)
                        break;
                }
            }
            if (top > stack)
            {
                top  -= 2;
                base  = top[0];
                limit = top[1];
            }
            else
            {
                break;
            }
        }
    }
    return true;
}

} // namespace Alg

namespace GFx {
namespace AS3 {

class VM;
class Value;

namespace Impl {

template <class F, class S, class T>
struct Triple {
    F First;
    S Second;
    T Third;

    Triple(const F& f, const S& s, const T& t) : First(f), Second(s), Third(t) {}
};

typedef Pair<const Value*, unsigned long> ValuePtrIdxPair;
typedef Pair<double, unsigned long> DoubleIdxPair;
typedef Triple<double, const Value*, unsigned long> DoubleValIdxTriple;

class CompareOn {
    VM& Vm;
    const ArrayDH<Value, 2, ArrayDefaultPolicy>& Fields;
    const ArrayDH<unsigned long, 2, ArrayDefaultPolicy>& Flags;

    double Compare(const Value& a, const Value& b) const;
public:
    __forceinline bool operator()(const ValuePtrIdxPair& a, const ValuePtrIdxPair& b) const
    {
        return Compare(*a.First, *b.First) < 0.0;
    }
};

class CompareValuePtr {
    const bool Desc;
    VM& Vm;
    const Value& Func;

    int Compare(const Value& a, const Value& b) const;
public:
    __forceinline bool operator()(const ValuePtrIdxPair& a, const ValuePtrIdxPair& b) const
    {
        if (Desc)
            return Compare(*b.First, *a.First) < 0;
        return Compare(*a.First, *b.First) < 0;
    }
};

class CompareAsNumber {
    const bool Desc;
public:
    __forceinline bool operator()(const DoubleValIdxTriple& a, const DoubleValIdxTriple& b) const
    {
        if (Desc)
            return b.First < a.First;
        return a.First < b.First;
    }
};

class CompareAsNumberInd {
    const bool Desc;
public:
    __forceinline bool operator()(const DoubleIdxPair& a, const DoubleIdxPair& b) const
    {
        if (Desc)
            return b.First < a.First;
        return a.First < b.First;
    }
};

} // namespace Impl
} // namespace AS3
} // namespace GFx

template bool Alg::QuickSortSlicedSafe<
    ArrayDH<GFx::AS3::Impl::Triple<double, const GFx::AS3::Value*, unsigned long>, 2, ArrayDefaultPolicy>,
    GFx::AS3::Impl::CompareAsNumber>(
    ArrayDH<GFx::AS3::Impl::Triple<double, const GFx::AS3::Value*, unsigned long>, 2, ArrayDefaultPolicy>&,
    UPInt, UPInt, GFx::AS3::Impl::CompareAsNumber);

} // namespace Scaleform
}   // namespace f4m_1421602d0

// @f4 0x142192770
// Scaleform::GFx::AS3::InstanceTraits::Function::GetFunctionName   as3_obj_function.cpp:803
namespace f4m_142192780 {
// src: PC_PDB_2019 0x142192780 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142eaf310[];
extern uint8_t DAT_142ec3a60[];
uint8_t* GFx_ASStringManager_CreateConstStringNode(uint8_t*, uint8_t*, uint64_t, uint32_t);
void GFx_ASString_Append(uint8_t*, uint8_t*, uint64_t);
void Scaleform_LongFormatter_ctor(uint8_t*, uint32_t);
void Scaleform_Formatter_dtor(uint8_t*);

uint8_t* InstanceTraits_Function_GetFunctionName(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t l78[96];
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint8_t* r3;
    Scaleform_LongFormatter_ctor(((uint8_t*)l78), *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a2 + 0x10) + 0x28) + 0xf0));
    t0 = *(uint64_t*)(self + 0x80);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x10);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x208);
    r3 = GFx_ASStringManager_CreateConstStringNode((uint8_t*)t2, DAT_142ec3a60, (uint64_t)9, 0);
    *(uint64_t*)(a1) = (uint64_t)r3;
    *(uint32_t*)(r3 + 0x18) = (*(uint32_t*)(r3 + 0x18) + 1);
    *(uint32_t*)((uint8_t*)l78 + 0x30) = ((*(uint32_t*)((uint8_t*)l78 + 0x30) & 0xfffffff0u) | 0x10);
    ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)l78) + 0x18))(((uint8_t*)l78));
    v0 = 0xffffffffffffffffull;
    do {
        v0 = (v0 + (uint64_t)1);
    } while ((*(uint8_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)l78 + 0x28) + v0)) != (uint8_t)0x0));
    GFx_ASString_Append(a1, (uint8_t*)*(uint64_t*)((uint8_t*)l78 + 0x28), v0);
    *(uint64_t*)((uint8_t*)l78 + 0x18) = (uint64_t)DAT_142eaf310;
    Scaleform_Formatter_dtor(((uint8_t*)l78));
    return a1;
}
}   // namespace f4m_142192780

// @f4 0x142192b50
// Scaleform::GFx::AS3::Instances::fl::Date::GetLocalTZA   as3_obj_date.cpp:1077
namespace f4m_142192b60 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class Date
{
public:
    uint8_t unknown000[0x40];
    uint32_t unknown040;
    uint8_t unknown044;
    int GetLocalTZA(void) const;
};

int fl_Date_GetLocalTZA(Date const * object)
{
    uint32_t offset = object->unknown040;
    if (object->unknown044 != 0)
    {
        TIME_ZONE_INFORMATION info;
        uint32_t result = GetTimeZoneInformation(&info);
        uint32_t bias = info.Bias;
        if (result == 1)
            bias += info.StandardBias;
        else if (result == 2)
            bias += info.DaylightBias;
        offset = bias * 0xffff15a0;
    }
    return (int)offset;
}

}
}
}
}
}
}   // namespace f4m_142192b60

// @f4 0x142192d30
// Scaleform::GFx::AS3::InstanceTraits::MethodInd::GetMethodIndName   as3_obj_function.cpp:607
namespace f4m_142192d40 {
// src: PC_PDB_2019 0x142192d40 (Scaleform GFx 4.3.28, AS3_Obj_All.cpp). The stand-ins below carry only what this function
// reads; every offset comes from the image (constructor 0x1421b5960 LongFormatter::LongFormatter, the Formatter family's
// vtables 0x142ec4110 / 0x142ec4190 / 0x142eaf310) and the layouts the development build's symbols give.

extern uint8_t DAT_142eaf310[];        // Scaleform::String::InitStruct vftable: the text's buffer base in ~LongFormatter
extern uint8_t DAT_142ec3a60[];        // "Function-" (9 characters)

uint8_t* GFx_ASStringManager_CreateConstStringNode(void* manager, const char* text, uint64_t length, uint32_t flags);   // ASStringManager::CreateConstStringNode
void GFx_ASString_Append(void* result, const char* text, uint64_t length);                        // ASString::Append
void Scaleform_LongFormatter_ctor(void* formatter, unsigned long value);                                   // LongFormatter::LongFormatter
void Scaleform_Formatter_dtor(void* formatter);                                                       // Formatter::~Formatter

namespace Scaleform {

// Scaleform::LongFormatter (96 bytes): Formatter's vtable pointer, the text as a Scaleform::String subobject (+0x18, a
// polymorphic buffer base), the format flags (the radix in the low five bits), the value, the inline text buffer.
struct LongFormatterVTable                     // 0x142ec4110: Formatter's virtual table as LongFormatter sees it
{
    void (*slots[8])(class LongFormatter* self);
};

class LongFormatter
{
public:
    const LongFormatterVTable* vftable;        // +0x00: slot 3 is LongFormatter::Convert
    uint8_t unk08[0x10];                       // +0x08
    void** pBufferVftable;                     // +0x18: the String subobject's vftable (0x142ec4190 while it lives)
    uint8_t unk20[8];                          // +0x20
    const char* pText;                         // +0x28: the formatted text (the inline buffer at +0x5c while short)
    unsigned long Radix : 5;                   // +0x30: bits 0-4 (10 after construction)
    unsigned long unk30 : 27;                  // +0x30: the rest of the format flags
    uint8_t unk34[4];                          // +0x34
    uint64_t Value;                            // +0x38: the number being formatted
    uint8_t unk40[0x1c];                       // +0x40
    char InlineBuffer[4];                      // +0x5c
};

namespace GFx {

// Scaleform::GFx::ASStringNode: the refcount sits at +0x18.
class ASStringNode
{
public:
    uint8_t unk00[0x18];
    unsigned long RefCount;                    // +0x18
};

// Scaleform::GFx::ASString: one pointer to a refcounted string node.
class ASString
{
public:
    ASString() {}
    ASStringNode* pNode;
};

namespace AS3 {

// Scaleform::GFx::AS3::Value (32 bytes): Flags, the Bonus union (not read here) and the value union, which this function
// reads as a 32-bit unsigned; Flags, Bonus and value are the development build's names.
class Value
{
public:
    unsigned long Flags;                       // +0x00
    uint8_t Bonus[8];                          // +0x08: union Extra
    union VU                                   // +0x10
    {
        unsigned long VUInt32;
        uint64_t VUInt64;
        void* pObj;
    } value;
    uint8_t unk18[8];                          // +0x18
};

namespace InstanceTraits {

// The two hops from the traits to the AS3 string manager (nothing else of them is read here).
struct MethodIndHeap { uint8_t unk00[0x10]; struct MethodIndVM* pVM; };   // the traits' memory heap, +0x10 = its VM
struct MethodIndVM { uint8_t unk00[0x208]; void* pStringManager; };       // the VM, +0x208 = GetStringManager()

// Scaleform::GFx::AS3::InstanceTraits::MethodInd (240 bytes): the CTraits base holds the memory heap at +0x80.
class MethodInd
{
public:
    ASString GetMethodIndName(const Value& _this) const;

    uint8_t unk00[0x80];
    MethodIndHeap* pHeap;                      // +0x80
};

// src: PC_PDB_2019 0x142192d40
ASString MethodInd::GetMethodIndName(const Value& _this) const
{
    ASString result;
    LongFormatter f;
    // Q14: the method index is parked in a one-element array before it is handed to the constructor: the original's frame
    // keeps the third parameter's home slot free for the saved rbx (+0x18), which only happens when the load is not the
    // constructor call's own argument.
    unsigned long methodInd[1];
    methodInd[0] = _this.value.VUInt32;
    Scaleform_LongFormatter_ctor(&f, methodInd[0]);

    ASStringNode* pNode = (ASStringNode*)GFx_ASStringManager_CreateConstStringNode(pHeap->pVM->pStringManager, (const char*)DAT_142ec3a60, 9, 0);
    result.pNode = pNode;
    pNode->RefCount++;

    f.Radix = 16;
    f.vftable->slots[3](&f);                   // LongFormatter::Convert
    // The length of the text, as the original's byte loop counts it: the index starts one below the first character.
    int64_t length = -1;
    do
    {
        length++;
    } while (f.pText[length] != 0);
    GFx_ASString_Append(&result, f.pText, (uint64_t)length);

    f.pBufferVftable = (void**)DAT_142eaf310;  // ~LongFormatter: the String subobject's base takes over the buffer
    Scaleform_Formatter_dtor(&f);                         // ~Formatter
    return result;
}

}}}}
}   // namespace f4m_142192d40

// @f4 0x1421944c0
// Scaleform::GFx::AS3::InstanceTraits::Thunk::GetThunkName   as3_obj_function.cpp:555
namespace f4m_1421944d0 {
// src: PC_PDB_2019 0x1421944d0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142eaf310[];
extern uint8_t DAT_142ec3a60[];
uint8_t* GFx_ASStringManager_CreateConstStringNode(uint8_t*, uint8_t*, uint64_t, uint32_t);
void GFx_ASString_Append(uint8_t*, uint8_t*, uint64_t);
void Scaleform_LongFormatter_ctor(uint8_t*, uint32_t);
void Scaleform_Formatter_dtor(uint8_t*);

uint8_t* InstanceTraits_Thunk_GetThunkName(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t l78[96];
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint8_t* r3;
    Scaleform_LongFormatter_ctor(((uint8_t*)l78), *(uint32_t*)(a2 + 0x10));
    t0 = *(uint64_t*)(self + 0x80);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x10);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x208);
    r3 = GFx_ASStringManager_CreateConstStringNode((uint8_t*)t2, DAT_142ec3a60, (uint64_t)9, 0);
    *(uint64_t*)(a1) = (uint64_t)r3;
    *(uint32_t*)(r3 + 0x18) = (*(uint32_t*)(r3 + 0x18) + 1);
    *(uint32_t*)((uint8_t*)l78 + 0x30) = ((*(uint32_t*)((uint8_t*)l78 + 0x30) & 0xfffffff0u) | 0x10);
    ((void (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)l78) + 0x18))(((uint8_t*)l78));
    v0 = 0xffffffffffffffffull;
    do {
        v0 = (v0 + (uint64_t)1);
    } while ((*(uint8_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)l78 + 0x28) + v0)) != (uint8_t)0x0));
    GFx_ASString_Append(a1, (uint8_t*)*(uint64_t*)((uint8_t*)l78 + 0x28), v0);
    *(uint64_t*)((uint8_t*)l78 + 0x18) = (uint64_t)DAT_142eaf310;
    Scaleform_Formatter_dtor(((uint8_t*)l78));
    return a1;
}
}   // namespace f4m_1421944d0

// @f4 0x142194590
// Scaleform::GFx::AS3::InstanceTraits::ThunkFunction::GetThunkName   as3_obj_function.cpp:712
namespace f4m_1421945a0 {
// src: PC_PDB_2019 0x1421945a0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142eaf310[];
extern uint8_t DAT_142ec3a60[];
uint8_t* GFx_ASStringManager_CreateConstStringNode(uint8_t*, uint8_t*, uint64_t, uint32_t);
void GFx_ASString_Append(uint8_t*, uint8_t*, uint64_t);
void Scaleform_LongFormatter_ctor(uint8_t*, uint32_t);
void Scaleform_Formatter_dtor(uint8_t*);

uint8_t* InstanceTraits_ThunkFunction_GetThunkName(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t l78[96];
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint8_t* r3;
    Scaleform_LongFormatter_ctor(((uint8_t*)l78), *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a2 + 0x10) + 0x48));
    t0 = *(uint64_t*)(self + 0x80);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x10);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x208);
    r3 = GFx_ASStringManager_CreateConstStringNode((uint8_t*)t2, DAT_142ec3a60, (uint64_t)9, 0);
    *(uint64_t*)(a1) = (uint64_t)r3;
    *(uint32_t*)(r3 + 0x18) = (*(uint32_t*)(r3 + 0x18) + 1);
    *(uint32_t*)((uint8_t*)l78 + 0x30) = ((*(uint32_t*)((uint8_t*)l78 + 0x30) & 0xfffffff0u) | 0x10);
    ((void (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)l78) + 0x18))(((uint8_t*)l78));
    v0 = 0xffffffffffffffffull;
    do {
        v0 = (v0 + (uint64_t)1);
    } while ((*(uint8_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)l78 + 0x28) + v0)) != (uint8_t)0x0));
    GFx_ASString_Append(a1, (uint8_t*)*(uint64_t*)((uint8_t*)l78 + 0x28), v0);
    *(uint64_t*)((uint8_t*)l78 + 0x18) = (uint64_t)DAT_142eaf310;
    Scaleform_Formatter_dtor(((uint8_t*)l78));
    return a1;
}
}   // namespace f4m_1421945a0

// @f4 0x1421a3eb0
// Scaleform::GFx::AS3::Instances::fl::Date::applyDateArg   as3_obj_date.cpp:1005
namespace f4m_1421a3ec0 {
namespace Scaleform { namespace GFx {
namespace NumberUtil { double POSITIVE_INFINITY(); }
namespace AS3 { namespace Instances { namespace fl {
class Date {
    char instanceState[64];
    int LocalTZA;
    bool UseDST;
    double TimeValue;
public:
    enum DateEntry { year, month, day };
    struct DateHolder {
        double entries[3];
        double timeOfDay, zoneAdjustment;
        DateHolder(double time, double tza);
    };
    static double MakeDay(double, double, double);
    void applyDateArg(DateEntry arg, double value, double tza);
};
// src: PC_PDB_2019 0x1421a3ec0
void Date::applyDateArg(DateEntry arg, double value, double tza) {
    DateHolder holder(TimeValue, tza);
    holder.entries[arg] = value;
    double result = MakeDay(holder.entries[0], holder.entries[1], holder.entries[2]) * 86400000.0 + holder.timeOfDay - holder.zoneAdjustment;
    union { double value; uint64_t bits; } number;
    number.value = result;
    if ((number.bits & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL || fabs(result) > 8.64e15)
        TimeValue = NumberUtil::POSITIVE_INFINITY();
    else
        TimeValue = result > 0 ? floor(result) : ceil(result);
}
} } } } }
}   // namespace f4m_1421a3ec0

// @f4 0x1421a40d0
// Scaleform::GFx::AS3::Instances::fl::Date::applyTimeArg   as3_obj_date.cpp:999
namespace f4m_1421a40e0 {
namespace Scaleform { namespace GFx {

namespace NumberUtil {
double POSITIVE_INFINITY();

inline bool IsNaNOrInfinity(double value)
{
    union { double number; uint64_t bits; } representation;
    representation.number = value;
    const uint64_t exponent = 0x7ff0000000000000ULL;
    return (representation.bits & exponent) == exponent;
}
}

namespace AS3 {
template<int Stat> class RefCountCollector;

template<int Stat> class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();
private:
    // Reconstructed from the collector's list operations.
    RefCountCollector<Stat>* pCollector;
    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrev;
    unsigned RefCount;
};

class Traits;

class Object : public RefCountBaseGC<328>
{
    class UserDataHolder;
    // Inferred from the instance constructor, property lookup and SetUserData.
    Traits* pTraits;
    void* pDynamicAttributeTable;
    UserDataHolder* pUserData;
};

class Instance : public Object {};
namespace Instances { namespace fl {
class Object : public Instance {};

class Date : public Object
{
public:
    enum TimeEntry { Hour, Minute, Second, Millisecond }; // Names inferred from MakeTime.
    void applyTimeArg(TimeEntry arg, double value, double tza);

    static double MakeTime(double hour, double minute, double second, double ms);

    static double TimeClip(double time)
    {
        if (NumberUtil::IsNaNOrInfinity(time) || fabs(time) > 8.64e15)
            return NumberUtil::POSITIVE_INFINITY();
        return time > 0.0 ? floor(time) : ceil(time);
    }

    class TimeHolder
    {
    public:
        TimeHolder(double value, double tza);

        // Member names inferred from the constructor and MakeDate.
        double parts[4]; // Indexed hour, minute, second and millisecond components.
        double day;
        double zoneAdjustment;
    };

private:
    int LocalTZA;
    bool UseDST;
    double TimeValue;
};

// src: PC_PDB_2019 0x1421a40e0
void Date::applyTimeArg(TimeEntry arg, double value, double tza)
{
    TimeHolder t(TimeValue, tza);
    t.parts[arg] = value;
    TimeValue = TimeClip(t.day * 86400000.0
                         + MakeTime(t.parts[Hour], t.parts[Minute], t.parts[Second], t.parts[Millisecond])
                         - t.zoneAdjustment);
}

} } } } }
}   // namespace f4m_1421a40e0

// @f4 0x1421a41c0
// Scaleform::GFx::AS3::Instances::fl::Date::applyTimeArgs   as3_obj_date.cpp:953
namespace f4m_1421a41d0 {
// src: PC_PDB_2019 0x1421a41d0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, enum values)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            // src: PDB 1.10.155 (member, constructors, destructor, operator bool)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }

                bool Result;
            };

            // src: PDB 1.10.155 (members, KindType, unions, kind helpers, SetNumber, Convert2Number, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kNumber = 4,
                    kClassTraits = 9
                };

                union VU
                {
                    VU(double v) : VNumber(v) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                void SetKind(KindType v) { Flags = (Flags & ~0x1fu) | static_cast<unsigned long>(v); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void SetNumber(double v)
                {
                    Release();
                    SetKind(kNumber);
                    value = v;
                }

                CheckResult Convert2Number(double& result) const;

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            AS3_Value_ReleaseInternal();
                        }
                    }
                }

                void AS3_Value_ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                uint8_t unknown004[0xc];
                VU value;

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (layout)
            class Object
            {
            public:
                virtual ~Object();

                uint8_t unknown008[0x38];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, members, TimeEntry, TimeHolder with its members, constructor and MakeDate, applyTimeArgs)
                    class Date : public Object
                    {
                    public:
                        enum TimeEntry
                        {
                            Time_Hour = 0,
                            Time_Minute = 1,
                            Time_Second = 2,
                            Time_Ms = 3,
                            Time_Entry_Count = 4
                        };

                        struct TimeHolder
                        {
                            TimeHolder(double timeValue, double tza);
                            double MakeDate() const;

                            double Entries[4];
                            double Day;
                            double TZA;
                        };

                        void applyTimeArgs(Value& result, unsigned int argc, const Value* const argv, TimeEntry firstArg, double tza);

                        uint8_t unknown040[0x8];
                        double TimeValue;
                    };

                    void Date::applyTimeArgs(Value& result, unsigned int argc, const Value* const argv, TimeEntry firstArg, double tza)
                    {
                        if (argc > 0)
                        {
                            // the arguments fill the time fields from firstArg on; extra ones are ignored
                            TimeHolder t(TimeValue, tza);
                            if (argc > (unsigned int)(Time_Entry_Count - firstArg))
                            {
                                argc = Time_Entry_Count - firstArg;
                            }

                            if (!argv[0].Convert2Number(t.Entries[firstArg]))
                            {
                                return;
                            }
                            if (argc >= 2)
                            {
                                if (!argv[1].Convert2Number(t.Entries[firstArg + 1]))
                                {
                                    return;
                                }
                            }
                            if (argc >= 3)
                            {
                                if (!argv[2].Convert2Number(t.Entries[firstArg + 2]))
                                {
                                    return;
                                }
                            }
                            if (argc >= 4)
                            {
                                if (!argv[3].Convert2Number(t.Entries[firstArg + 3]))
                                {
                                    return;
                                }
                            }
                            TimeValue = t.MakeDate();
                        }
                        result.SetNumber(TimeValue);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421a41d0
