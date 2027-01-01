#include "f4_common.h"
#include <new>
#include <cstdint>
#include <stdint.h>
#include <algorithm>
#include <string.h>

// @f4 0x142249620
// Scaleform::GFx::AS3::UnboxArgV1<long,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::~UnboxArgV1<long,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>
namespace f4m_142249630 {
// src: PC_PDB_2019 0x142249630
struct Obj { char m_gap[0xa8]; unsigned char m_flag; };
struct Target
{
    unsigned int m_flags;
    char m_gap0[0xc];
    unsigned __int64 m_a;
    unsigned __int64 m_b;
};
struct Source
{
    Obj* m_obj;
    Target* m_target;
    unsigned int m_value;
};
union Local { unsigned int m_u; unsigned __int64 m_q; };

void AS3_UnboxArgV1_dtor_2(Source* s)
{
    if (s->m_obj->m_flag != 0) return;
    Target* t = s->m_target;
    unsigned int v = s->m_value;
    t->m_flags = (t->m_flags & 0xffffffe2u) | 2u;
    unsigned __int64 raw[2];
    *(unsigned int*)raw = v;
    t->m_a = raw[0];
    t->m_b = raw[1];
}
}   // namespace f4m_142249630

// @f4 0x142249f80
// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::~UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>
namespace f4m_142249f90 {
// src: PC_PDB_2019 0x142249f90 (AS3 UnboxArgV1/V2/V3<bool, ...>::~UnboxArg)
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

void AS3_UnboxArgV1_dtor_3(UnboxArgV1Bool *self)
{
    if (!self->vm->HandleException) {
        Value *out = self->result;
        bool converted = self->r;
        out->SetBool(converted);
    }
}
}   // namespace f4m_142249f90

// @f4 0x14224a170
// Scaleform::GFx::AS3::UnboxArgV2<unsigned long,long,long>::~UnboxArgV2<unsigned long,long,long>
namespace f4m_14224a180 {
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
                enum KindType
                {
                    kUInt = 3,
                    kKindMask = 0x1F
                };

                union V1U
                {
                    uint32_t VUInt;
                    int32_t VInt;
                    double VNumber;
                    void* VObj;
                };

                union VU
                {
                    V1U _1;
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                    VU() {}
                    VU(uint32_t v) { _1.VUInt = v; }
                };

                void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }
                void SetUInt32(uint32_t v)
                {
                    SetKind(kUInt);
                    value = VU(v);
                }

                uint32_t Flags;
                void* Bonus;
                VU value;
            };

            inline void ToValue(uint32_t v, Value& result) { result.SetUInt32(v); }

            template <class R>
            class UnboxArgV0
            {
            public:
                ~UnboxArgV0()
                {
                    if (!vm.IsException())
                        ToValue(r, result);
                }

                VM& vm;
                Value& result;
                R r;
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
                ~UnboxArgV2();

                A1 a1;
            };

            // src: PC_PDB_2019 0x14224a180
            template <>
            UnboxArgV2<unsigned long, long, long>::~UnboxArgV2()
            {
            }
        }
    }
}
}   // namespace f4m_14224a180

// @f4 0x14224a330
// Scaleform::GFx::AS3::UnboxArgV3<bool,double,double,bool>::~UnboxArgV3<bool,double,double,bool>
namespace f4m_14224a340 {
// src: PC_PDB_2019 0x14224a340 (AS3 UnboxArgV1/V2/V3<bool, ...>::~UnboxArg)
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

void AS3_UnboxArgV3_dtor(UnboxArgV1Bool *self)
{
    if (!self->vm->HandleException) {
        Value *out = self->result;
        bool converted = self->r;
        out->SetBool(converted);
    }
}
}   // namespace f4m_14224a340

// @f4 0x14224a530
// Scaleform::GFx::AS3::UnboxArgV5<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point *,unsigned long,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Instances::fl_geom::Point *,unsigned long>::
namespace f4m_14224a540 {
// src: PC_PDB_2019 0x14224a540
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

void AS3_UnboxArgV5_dtor_2(Scaleform::GFx::AS3::UnboxArgV5<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point*,unsigned long,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Instances::fl_geom::Point*,unsigned long>* p)
{
    p->~UnboxArgV5();
}
}   // namespace f4m_14224a540

// @f4 0x14224a5a0
// Scaleform::GFx::AS3::UnboxArgV6<long,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *,Scaleform::GFx::AS3::Instances::fl_geom::Point *,long
namespace f4m_14224a5b0 {
// src: PC_PDB_2019 0x14224a5b0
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

void AS3_UnboxArgV6_dtor(Scaleform::GFx::AS3::UnboxArgV6<long,Scaleform::GFx::AS3::Instances::fl_display::BitmapData*,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*,Scaleform::GFx::AS3::Instances::fl_geom::Point*,long,long,unsigned long>* p)
{
    p->~UnboxArgV6();
}
}   // namespace f4m_14224a5b0
