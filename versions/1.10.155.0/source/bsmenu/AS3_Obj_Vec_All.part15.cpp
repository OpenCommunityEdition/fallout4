#include "f4_common.h"
#include <new>
#include <emmintrin.h>
#include <cstring>
#include "BSSpinLock.h"
#include <stddef.h>
#include <atomic>
#include <cstdint>
#include <string.h>

// @f4 0x1422b9d40
// Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,2,Scaleform::ArrayDefaultPolicy>::~ArrayDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,2,Scaleform::ArrayDefaultPolicy>
namespace f4m_1422b9d50 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    unsigned __int64 m8; // +0x8
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object4* Scaleform_Memory_pGlobalHeap;
void GFx_ASStringNode_ReleaseNode(void*);

void Scaleform_ArrayDH_dtor(Object* apArg1)
{
    unsigned __int64 value = apArg1->m8;
    void* value3 = (uint8_t*)apArg1->m0 + (apArg1->m8 - 1) * 8;
    Object2* cur = (Object2*)value3;
    unsigned __int64 cur2 = value;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            void* value6 = cur->m0;
            if (--cur->m0->m18 == 0)
            {
                GFx_ASStringNode_ReleaseNode(value6);
            }
        }
        cur = (Object2*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace f4m_1422b9d50

// @f4 0x1422ba400
// Scaleform::GFx::AS3::UnboxArgV1<long,Scaleform::GFx::ASString const &>::~UnboxArgV1<long,Scaleform::GFx::ASString const &>
namespace f4m_1422ba410 {
// src: PC_PDB_2019 0x1422ba410
namespace Scaleform { namespace GFx { namespace AS3 {

}

class ASStringNode
{
public:
    void ReleaseNode() throw();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    char pad[0x18];
    int RefCount;
};

class ASString
{
public:
    ASStringNode* pNode;
    ~ASString() { pNode->Release(); }
};

namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1() {} };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2() {} };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6() {} };

}}}

// UnboxArgV1<long, const ASString&> keeps the argument as an ASString (the real name is not used: it needs the
// template's argument-cleaning machinery).
struct UnboxArgV1_1422ba410 : Scaleform::GFx::AS3::UnboxArgV0<long>
{
    Scaleform::GFx::ASString a0;
};

void AS3_UnboxArgV1_dtor(UnboxArgV1_1422ba410* p)
{
    p->~UnboxArgV1_1422ba410();
}
}   // namespace f4m_1422ba410

// @f4 0x1422ba7f0
// Scaleform::GFx::AS3::UnboxArgV2<long,Scaleform::GFx::ASString const &,long>::~UnboxArgV2<long,Scaleform::GFx::ASString const &,long>
namespace f4m_1422ba800 {
namespace Scaleform { namespace GFx {
struct ASStringNode
{
    char unk00[0x18];
    unsigned int RefCount;
    void ReleaseNode();
};
namespace AS3 {
struct VM { char unk00[0xa8]; bool bHandleException; };
struct VUnion { int VInt; int u4; long long u8; };
struct Value
{
    unsigned int Flags;
    unsigned int unk04;
    unsigned long long unk08;
    VUnion value;
};
struct UnboxArgV2
{
    VM* vm;
    Value* pResult;
    int Result;
    ASStringNode* pArg;
    void AS3_UnboxArgV2_dtor();
};
// src: PC_PDB_2019 0x1422ba800
void UnboxArgV2::AS3_UnboxArgV2_dtor()
{
    ASStringNode* n = pArg;
    if (--n->RefCount == 0)
        n->ReleaseNode();
    if (!vm->bHandleException)
    {
        Value* p = pResult;
        int r = Result;
        p->Flags = (p->Flags & ~0x1du) | 2;
        VUnion u;
        u.VInt = r;
        p->value = u;
    }
}
}}}
}   // namespace f4m_1422ba800

// @f4 0x1422ba840
// Scaleform::GFx::AS3::UnboxArgV2<long,long,long>::~UnboxArgV2<long,long,long>
namespace f4m_1422ba850 {
// src: PC_PDB_2019 0x1422ba850
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1() {} };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2() {} };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6() {} };

}}}

// The real name ~UnboxArgV2<long,unsigned long,long> already belongs to 0x1422ba890 (an identical copy).
void AS3_UnboxArgV2_dtor_2(Scaleform::GFx::AS3::UnboxArgV2<long, unsigned long, long>* p)
{
    p->~UnboxArgV2();
}
}   // namespace f4m_1422ba850

// @f4 0x1422ba880
// Scaleform::GFx::AS3::UnboxArgV2<long,unsigned long,long>::~UnboxArgV2<long,unsigned long,long>
namespace f4m_1422ba890 {
namespace Scaleform { namespace GFx { namespace AS3 {

struct VM
{
    char pad00[0xa8];
    bool HandleException;           // 0xa8
};

union V1U
{
    int32_t VInt;
    uint32_t VUInt;
    double VNumber;
    void* VObj;
};

union V2U
{
    void* VObj;
};

struct VStruct
{
    VStruct() {}
    VStruct(int32_t v) { _1.VInt = v; }
    V1U _1;
    V2U _2;
};

struct Value
{
    enum KindType { kInt = 2 };
    enum { kKindMask = 0x1F };
    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(int32_t v)
    {
        SetKind(kInt);
        value = VStruct(v);
    }

    uint32_t Flags;                 // 0x00
    uint32_t pad04;
    void* Bonus;                    // 0x08
    VStruct value;                  // 0x10
};

template <class T>
class UnboxArgV0
{
public:
    ~UnboxArgV0() throw()
    {
        if (!Vm.HandleException)
        {
            Value& result = Result;
            result.AssignUnsafe(r);
        }
    }

    VM& Vm;
    Value& Result;
    T r;
};

template <class R, class A0>
class UnboxArgV1 : public UnboxArgV0<R>
{
public:
    A0 a0;
};

template <class R, class A0, class A1>
class UnboxArgV2 : public UnboxArgV1<R, A0>
{
public:
    ~UnboxArgV2() throw();
    A1 a1;
};

// src: PC_PDB_2019 0x1422ba890
template <>
UnboxArgV2<long, unsigned long, long>::~UnboxArgV2() throw()
{
}

}}}
}   // namespace f4m_1422ba890

// @f4 0x1422ba8c0
// Scaleform::GFx::AS3::UnboxArgV2<long,double,long>::~UnboxArgV2<long,double,long>
namespace f4m_1422ba8d0 {
// src: PC_PDB_2019 0x1422ba8d0
// Scaleform AS3 UnboxArgV2<long, double, long>'s destructor: unless the VM is handling an exception, stores the returned long into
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
UnboxArgV2<long, double, long>::~UnboxArgV2()
{
}
}
}
}
}   // namespace f4m_1422ba8d0
