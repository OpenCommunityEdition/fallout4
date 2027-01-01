#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include <type_traits>

// @f4 0x14240fea0
// Scaleform::GFx::AS3::DefArgs3<Scaleform::GFx::AS3::Instances::fl_display::Sprite *,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &>::~DefArgs3<Scaleform::GFx::AS3::Instances::fl_disp
namespace f4m_14240feb0 {
// An object with a plain (not interlocked) reference count at +0x18.
struct CountedObject_14240feb0
{
	void* m_00;        // 00
	void* m_08;        // 08
	void* m_10;        // 10
	int   m_refCount;  // 18
};

void GFx_ASStringNode_ReleaseNode(CountedObject_14240feb0* a_object);

// Holds two counted objects at +8 and +0x10.
struct CountedPair_14240feb0
{
	void*                    m_00;      // 00
	CountedObject_14240feb0* m_first;   // 08
	CountedObject_14240feb0* m_second;  // 10

	void AS3_DefArgs3_dtor();
};

// Drops one reference on each object, the second first; an object whose count reaches zero goes to GFx_ASStringNode_ReleaseNode.
void CountedPair_14240feb0::AS3_DefArgs3_dtor()
{
	CountedObject_14240feb0* second = m_second;
	if (--second->m_refCount == 0)
		GFx_ASStringNode_ReleaseNode(second);
	CountedObject_14240feb0* first = m_first;
	if (--first->m_refCount == 0)
		GFx_ASStringNode_ReleaseNode(first);
}
}   // namespace f4m_14240feb0

// @f4 0x142410020
// Scaleform::GFx::AS3::UnboxArgV1<unsigned long,unsigned long>::~UnboxArgV1<unsigned long,unsigned long>
namespace f4m_142410030 {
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
        VU(uint32_t value) : VUInt(value) {}

        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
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
        value.SetUInt32(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV1<unsigned long, unsigned long>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142410030

// @f4 0x142410060
// Scaleform::GFx::AS3::UnboxArgV1<unsigned long,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::~UnboxArgV1<unsigned long,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>
namespace f4m_142410070 {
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
        VU(uint32_t value) : VUInt(value) {}

        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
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
namespace fl_display {
class DisplayObject;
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
        value.SetUInt32(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV1<unsigned long, Instances::fl_display::DisplayObject*>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142410070

// @f4 0x1424100a0
// Scaleform::GFx::AS3::UnboxArgV1<unsigned long,Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *>::~UnboxArgV1<unsigned long,Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject
namespace f4m_1424100b0 {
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
        VU(uint32_t value) : VUInt(value) {}

        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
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
namespace fl_display {
class InteractiveObject;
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
        value.SetUInt32(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV1<unsigned long, Instances::fl_display::InteractiveObject*>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1424100b0

// @f4 0x1424100e0
// Scaleform::GFx::AS3::UnboxArgV1<unsigned long,Scaleform::GFx::AS3::Instances::fl_text::TextField *>::~UnboxArgV1<unsigned long,Scaleform::GFx::AS3::Instances::fl_text::TextField *>
namespace f4m_1424100f0 {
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
        VU(uint32_t value) : VUInt(value) {}

        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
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
namespace fl_text {
class TextField;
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
        value.SetUInt32(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV1<unsigned long, Instances::fl_text::TextField*>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1424100f0

// @f4 0x142410120
// Scaleform::GFx::AS3::UnboxArgV1<double,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::~UnboxArgV1<double,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>
namespace f4m_142410130 {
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
namespace fl_display {
class DisplayObject;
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


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV1<double, Instances::fl_display::DisplayObject*>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142410130

// @f4 0x142410550
// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *>::~UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *>
namespace f4m_142410560 {
struct MovieState
{
    uint8_t state[0xa8];
    bool callbackSuppressed;
};

union ValuePayload
{
    bool boolean;
    uint64_t words[2];

    explicit ValuePayload(bool value) : boolean(value) {}
};

struct MovieValue
{
    uint32_t type;
    void* objectInterface;
    ValuePayload payload;

};

inline void SetBoolean(bool value, MovieValue* result)
{
    result->type = (result->type & ~0x1fu) | 1u;
    result->payload = ValuePayload(value);
}

struct CallbackContext
{
    const MovieState* movie;
    MovieValue* result;
    bool value;
};

void AS3_UnboxArgV1_dtor_9(const CallbackContext* context)
{
    if (!context->movie->callbackSuppressed)
    {
        SetBoolean(context->value, context->result);
    }
}
}   // namespace f4m_142410560

// @f4 0x142410590
// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_text::TextField *>::~UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_text::TextField *>
namespace f4m_1424105a0 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload_1424105a0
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
    ValuePayload_1424105a0 payload;
};

struct SetBoolContext_1424105a0
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload_1424105a0 p;
    p.b = value;
    slot->payload = p;
}

void AS3_UnboxArgV1_dtor_10(SetBoolContext_1424105a0* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_1424105a0

// @f4 0x1424106f0
// Scaleform::GFx::AS3::UnboxArgV2<bool,unsigned long,unsigned long>::~UnboxArgV2<bool,unsigned long,unsigned long>
namespace f4m_142410700 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload_142410700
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
    ValuePayload_142410700 payload;
};

struct SetBoolContext_142410700
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload_142410700 p;
    p.b = value;
    slot->payload = p;
}

void AS3_UnboxArgV2_dtor(SetBoolContext_142410700* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_142410700

// @f4 0x142410730
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Sprite *,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &>::~UnboxArgV3<S
namespace f4m_142410740 {
struct Counted_142410740
{
    char pad[0x18];
    int refCount;
};

struct Pair_142410740
{
    char pad[0x18];
    Counted_142410740* first;
    Counted_142410740* second;
};

void GFx_ASStringNode_ReleaseNode(Counted_142410740* obj);

void AS3_UnboxArgV3_dtor(Pair_142410740* self)
{
    Counted_142410740* b = self->second;
    if (--b->refCount == 0)
        GFx_ASStringNode_ReleaseNode(b);
    Counted_142410740* a = self->first;
    if (--a->refCount == 0)
        GFx_ASStringNode_ReleaseNode(a);
}
}   // namespace f4m_142410740
