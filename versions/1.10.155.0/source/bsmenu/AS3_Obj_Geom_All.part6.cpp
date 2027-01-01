#include "f4_common.h"
#include <stdint.h>
#include <type_traits>
#include <atomic>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <math.h>
#include <new>
#include <string.h>

// @f4 0x1423c77f0
// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::~UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>
namespace f4m_1423c7800 {
struct Config_1423c7800
{
    char pad00[0xa8];
    uint8_t locked;         // 0xa8
};

struct Payload_1423c7800
{
    uint8_t value;
    uint64_t extra;
};

struct Dest_1423c7800
{
    uint32_t flags;         // 0x00
    char pad04[0x0c];
    Payload_1423c7800 payload;  // 0x10
};

struct Source_1423c7800
{
    Config_1423c7800* config;   // 0x00
    Dest_1423c7800* dest;       // 0x08
    uint8_t value;              // 0x10

    void AS3_UnboxArgV1_dtor_6();
};

void Source_1423c7800::AS3_UnboxArgV1_dtor_6()
{
    if (!config->locked)
    {
        Dest_1423c7800* d = dest;
        uint8_t v = value;
        d->flags = (d->flags & 0xffffffe1) | 1;   // mark set, clear kind bits
        Payload_1423c7800 p;
        p.value = v;
        d->payload = p;
    }
}
}   // namespace f4m_1423c7800

// @f4 0x1423c7870
// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *>::~UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *>
namespace f4m_1423c7880 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload_1423c7880
{
    union
    {
        bool b;
        long long i;
    };
    long long extra;
};

struct ValueSlot
{
    unsigned int typeFlags;
    unsigned int unused;
    unsigned long long reserved;
    ValuePayload_1423c7880 payload;
};

struct SetBoolContext_1423c7880
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload_1423c7880 p;
    p.b = value;
    slot->payload = p;
}

void AS3_UnboxArgV1_dtor_8(SetBoolContext_1423c7880* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_1423c7880

// @f4 0x1423c78f0
// Scaleform::GFx::AS3::UnboxArgV2<double,Scaleform::GFx::AS3::Instances::fl_geom::Point *,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::~UnboxArgV2<double,Scaleform::GFx::AS3::Instances::fl_geom::P
namespace f4m_1423c7900 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(double value) : VNumber(value) {}

        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetNumber(double v)
    {
        SetKind(kNumber);
        value = VU(v);
    }

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

namespace Instances {
namespace fl_geom {
class Point;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
inline UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetNumber(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};

template <class R, class A0>
inline UnboxArgV1<R, A0>::~UnboxArgV1()
{
}

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    ~UnboxArgV2();

    A1 a1;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV2<double, Instances::fl_geom::Point*, Instances::fl_geom::Point*>::~UnboxArgV2()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423c7900

// @f4 0x1423c7930
// Scaleform::GFx::AS3::UnboxArgV2<double,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *>::~UnboxArgV2<double,Scaleform::GFx::AS3::Instances::fl_g
namespace f4m_1423c7940 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(double value) : VNumber(value) {}

        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetNumber(double v)
    {
        SetKind(kNumber);
        value = VU(v);
    }

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

namespace Instances {
namespace fl_geom {
class Vector3D;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
inline UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetNumber(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};

template <class R, class A0>
inline UnboxArgV1<R, A0>::~UnboxArgV1()
{
}

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    ~UnboxArgV2();

    A1 a1;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV2<double, Instances::fl_geom::Vector3D*, Instances::fl_geom::Vector3D*>::~UnboxArgV2()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423c7940

// @f4 0x1423c79e0
// Scaleform::GFx::AS3::UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,bool>::~UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,bool>
namespace f4m_1423c79f0 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload_1423c79f0
{
    union
    {
        bool b;
        long long i;
    };
    long long extra;
};

struct ValueSlot
{
    unsigned int typeFlags;
    unsigned int unused;
    unsigned long long reserved;
    ValuePayload_1423c79f0 payload;
};

struct SetBoolContext_1423c79f0
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload_1423c79f0 p;
    p.b = value;
    slot->payload = p;
}

void AS3_UnboxArgV2_dtor_2(SetBoolContext_1423c79f0* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_1423c79f0

// @f4 0x1423c7a20
// Scaleform::GFx::AS3::UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *,Scaleform::GFx::ASString const &>::~UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *
namespace f4m_1423c7a30 {
// Scaleform::GFx::AS3::UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *,Scaleform::GFx::ASString const &>::~UnboxArgV2  // src: PDB 1.10.155

namespace Scaleform {
    namespace GFx {
        struct ASStringNode {
            const char* pData;
            void* pManager;
            ASStringNode* pNext;
            uint32_t refCount;
            uint32_t hashFlags;
            uint32_t size;
        };

        struct ASString {
            ASStringNode* pNode;
        };

        namespace AS3 {
            struct VM {
                char pad00[0xa8];
                bool HandleException;
            };

            struct Value {
                union V1U {
                    bool VBool;
                    uint64_t pad;
                };

                union V2U {
                    void* VObj;
                    uint64_t pad;
                };

                struct VStruct {
                    V1U _1;
                    V2U _2;
                };

                union VU {
                    long double VNumber;
                    VStruct VS;
                };

                uint32_t Flags;
                char pad04[4];
                void* Bonus;
                VU value;
            };

            struct UnboxArgV2 {
                VM* Vm;
                Value* Result;
                bool r;
                char pad11[7];
                void* a0;
                ASString a1;
            };
        }
    }
}

extern void GFx_ASStringNode_ReleaseNode(Scaleform::GFx::ASStringNode* pNode);

void AS3_UnboxArgV2_dtor_3(Scaleform::GFx::AS3::UnboxArgV2* thisPtr)
{
    Scaleform::GFx::ASStringNode* pNode = thisPtr->a1.pNode;
    if (--pNode->refCount == 0)
        GFx_ASStringNode_ReleaseNode(pNode);

    if (!thisPtr->Vm->HandleException)
    {
        Scaleform::GFx::AS3::Value* result = thisPtr->Result;
        bool r = thisPtr->r;
        result->Flags = (result->Flags & 0xFFFFFFE1) | 1;
        Scaleform::GFx::AS3::Value::VStruct vs;
        vs._1.VBool = r;
        result->value.VS = vs;
    }
}
}   // namespace f4m_1423c7a30

// @f4 0x1423c7ac0
// Scaleform::GFx::AS3::UnboxArgV3<bool,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,double,bool>::~UnboxArgV3<bool,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,double,bool>
namespace f4m_1423c7ad0 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload_1423c7ad0
{
    union
    {
        bool b;
        long long i;
    };
    long long extra;
};

struct ValueSlot
{
    unsigned int typeFlags;
    unsigned int unused;
    unsigned long long reserved;
    ValuePayload_1423c7ad0 payload;
};

struct SetBoolContext_1423c7ad0
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload_1423c7ad0 p;
    p.b = value;
    slot->payload = p;
}

void AS3_UnboxArgV3_dtor(SetBoolContext_1423c7ad0* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_1423c7ad0
