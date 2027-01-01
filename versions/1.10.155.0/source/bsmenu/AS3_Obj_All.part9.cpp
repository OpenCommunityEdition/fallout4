#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <cstring>
#include <intrin.h>
#include <stdarg.h>
#include <atomic>
#include <windows.h>
#include <cmath>
#include <stdint.h>

// @f4 0x142168e20
// Scaleform::GFx::AS3::Instances::fl::ConstStringHash<Scaleform::GFx::AS3::ClassInfo const *>::~ConstStringHash<Scaleform::GFx::AS3::ClassInfo const *>
namespace f4m_142168e30 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <class T, int Stat>
struct AllocatorGH
{
    static void Free(void* address)
    {
        if (address)
            Scaleform_Memory_pGlobalHeap->Free(address);
    }
};

struct ConstStringKey
{
    unsigned char m_pad[8];
};

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF;
    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetCachedEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
namespace Instances
{
namespace fl
{
typedef const ClassInfo* ClassInfoPtr;
typedef HashNode<ConstStringKey, ClassInfoPtr, int> ConstStringNode;
typedef HashsetCachedEntry<ConstStringNode, ConstStringNode::NodeHashF> ConstStringEntry;

template <class T>
class ConstStringHash
{
public:
    ~ConstStringHash();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        ConstStringEntry* Entries() { return reinterpret_cast<ConstStringEntry*>(this + 1); }
    };

    TableType* pTable;
};

// src: PC_PDB_2019 0x142168e30
template <>
ConstStringHash<ClassInfoPtr>::~ConstStringHash()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorGH<ClassInfoPtr, 2>::Free(pTable);
        pTable = 0;
    }
}
}
}
}
}
}
}   // namespace f4m_142168e30

// @f4 0x142169c50
// Scaleform::GFx::AS3::UnboxArgV1<double,Scaleform::GFx::AS3::Value const &>::~UnboxArgV1<double,Scaleform::GFx::AS3::Value const &>
namespace f4m_142169c60 {
namespace Scaleform { namespace GFx { namespace AS3 {

struct VMState_142169c60
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ValueData_142169c60
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct Value_142169c60
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ValueData_142169c60 data;

    void SetNumber(double value)
    {
        ValueData_142169c60 temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

template<class T>
class UnboxArgV0_169c60
{
public:
    VMState_142169c60* vm;
    Value_142169c60* result;
};

template<class T0, class T1>
class UnboxArgV1_169c60 : public UnboxArgV0_169c60<T0>
{
public:
    T1 a0;
    ~UnboxArgV1_169c60();
};

// src: PC_PDB_2019 0x142169c60
template<>
UnboxArgV1_169c60<double, double>::~UnboxArgV1_169c60()
{
    if (!this->vm->exceptionRaised)
        this->result->SetNumber(a0);
}

}}}
}   // namespace f4m_142169c60

// @f4 0x14216a1a0
// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::ASString const &>::~UnboxArgV1<bool,Scaleform::GFx::ASString const &>
namespace f4m_14216a1b0 {
struct RefCounted_142161530;

struct RefCounted_14216a1b0 {
    uint8_t unk00[0x18];          
    uint32_t refCount;            
};
void GFx_ASStringNode_ReleaseNode(RefCounted_142161530*);

struct Observed_14216a1b0 {
    uint8_t unk00[0xa8];          
    uint8_t flagA8;               
};

struct Payload_14216a1b0 {
    uint8_t first;                
    uint8_t unk01[0xf];           
};

struct Target_14216a1b0 {
    uint32_t flags;               
    uint8_t unk04[0xc];           
    Payload_14216a1b0 payload;    
};

struct Context_14216a1b0 {
    Observed_14216a1b0* observed; 
    Target_14216a1b0* target;     
    uint8_t byte10;               
    uint8_t unk11[7];             
    RefCounted_14216a1b0* refObj; 
};

void AS3_UnboxArgV1_dtor_7(Context_14216a1b0* context)
{
    RefCounted_14216a1b0* ref = context->refObj;
    if (--ref->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_142161530*)ref);

    if (context->observed->flagA8 == 0)
    {
        Target_14216a1b0* target = context->target;
        uint8_t first = context->byte10;
        target->flags = (target->flags & 0xffffffe1u) | 1u;
        Payload_14216a1b0 payload;
        payload.first = first;
        target->payload = payload;
    }
}
}   // namespace f4m_14216a1b0

// @f4 0x14216a240
// Scaleform::GFx::AS3::UnboxArgV1<bool,double>::~UnboxArgV1<bool,double>
namespace f4m_14216a250 {
// src: PC_PDB_2019 0x14216a250 (AS3 UnboxArgV1/V2/V3<bool, ...>::~UnboxArg)
// Destructor: unless the VM is in exception state, store the converted boolean into the result Value.
namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(bool v) { VBool = v; }
    union { bool VBool; unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetBool(bool b)
    {
        Flags = (Flags & ~0x1eu) | 1;
        value = ValueUnion(b);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct UnboxArgV1Bool {
    VM *vm;
    Value *result;
    bool r;
};
} } }
using namespace Scaleform::GFx::AS3;

void AS3_UnboxArgV1_dtor_9(UnboxArgV1Bool *self)
{
    if (!self->vm->HandleException) {
        Value *out = self->result;
        bool converted = self->r;
        out->SetBool(converted);
    }
}
}   // namespace f4m_14216a250

// @f4 0x14216a2b0
// Scaleform::GFx::AS3::UnboxArgV2<long,Scaleform::GFx::AS3::Value const &,long>::~UnboxArgV2<long,Scaleform::GFx::AS3::Value const &,long>
namespace f4m_14216a2c0 {
// src: PC_PDB_2019 0x14216a2c0
// Scaleform AS3 UnboxArgV2<long, Scaleform::GFx::AS3::Value const&, long>'s destructor: unless the VM is handling an exception, stores the returned long into
// the result value (kind set, the value union copied whole from a temporary).

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    enum
    {
        kThisKind = 2,
        kKindMask = 0x1f
    };

    struct VU
    {
        long V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(long v)
    {
        SetKind(kThisKind);
        VU u;
        u.V1 = v;
        value = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    VU value;
};

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    __forceinline ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV0<R>
{
    ~UnboxArgV2();

    A0 a0;
    A1 a1;
};

template <>
UnboxArgV2<long, Scaleform::GFx::AS3::Value const&, long>::~UnboxArgV2()
{
}
}
}
}
}   // namespace f4m_14216a2c0

// @f4 0x14216a2f0
// Scaleform::GFx::AS3::UnboxArgV2<double,double,double>::~UnboxArgV2<double,double,double>
namespace f4m_14216a300 {
// src: PC_PDB_2019 0x14216a300
// Scaleform AS3 UnboxArgV2<double, double, double>'s destructor: unless the VM is handling an exception, stores the returned double into
// the result value (kind set, the value union copied whole from a temporary).

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    enum
    {
        kThisKind = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(double v)
    {
        SetKind(kThisKind);
        VU u;
        u.V1 = v;
        value = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    VU value;
};

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    __forceinline ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV0<R>
{
    ~UnboxArgV2();

    A0 a0;
    A1 a1;
};

template <>
UnboxArgV2<double, double, double>::~UnboxArgV2()
{
}
}
}
}
}   // namespace f4m_14216a300

// @f4 0x14216a370
// Scaleform::GFx::AS3::UnboxArgV2<bool,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::~UnboxArgV2<bool,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>
namespace f4m_14216a380 {
// src: PC_PDB_2019 0x14216a380
// Scaleform AS3 UnboxArgV2<bool, Scaleform::GFx::AS3::Value const&, Scaleform::GFx::AS3::Value const&>'s destructor: unless the VM is handling an exception, stores the returned bool into
// the result value (kind set, the value union copied whole from a temporary).

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    enum
    {
        kThisKind = 1,
        kKindMask = 0x1f
    };

    struct VU
    {
        bool V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(bool v)
    {
        SetKind(kThisKind);
        VU u;
        u.V1 = v;
        value = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    VU value;
};

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    __forceinline ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV0<R>
{
    ~UnboxArgV2();

    A0 a0;
    A1 a1;
};

template <>
UnboxArgV2<bool, Scaleform::GFx::AS3::Value const&, Scaleform::GFx::AS3::Value const&>::~UnboxArgV2()
{
}
}
}
}
}   // namespace f4m_14216a380
