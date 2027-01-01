#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <windows.h>

// @f4 0x14222d600
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,41,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Stage> >::Func   as3_marshalling.h:2626
namespace f4m_14222d610 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class Stage : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::DisplayObject::*AS3_ThunkFunc0_Method)(SPtr<Instances::fl_display::Stage>& result);

// src: PC_PDB_2019 0x14222d610
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 41, SPtr<Instances::fl_display::Stage> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::Stage> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method)(args.r);
}
}   // namespace f4m_14222d610

// @f4 0x14222d6b0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties> >::Func   as3_marshalling.h:2626
namespace f4m_14222d6c0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_accessibility { 
class AccessibilityProperties : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::DisplayObject::*AS3_ThunkFunc0_Method_2)(SPtr<Instances::fl_accessibility::AccessibilityProperties>& result);

// src: PC_PDB_2019 0x14222d6c0
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 0, SPtr<Instances::fl_accessibility::AccessibilityProperties> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_accessibility::AccessibilityProperties> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_2)(args.r);
}
}   // namespace f4m_14222d6c0

// @f4 0x14222d8d0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Func   as3_marshalling.h:2636
namespace f4m_14222d8e0 {
struct AS3Value_14222d8e0;

extern "C" {
void AS3_Value_AddRefWeakRef(const AS3Value_14222d8e0* v);
void AS3_Value_AddRefInternal(const AS3Value_14222d8e0* v);
void AS3_Value_ReleaseWeakRef(AS3Value_14222d8e0* v);
void AS3_Value_ReleaseInternal(AS3Value_14222d8e0* v);
const AS3Value_14222d8e0& AS3_Value_GetUndefined();
}

struct VU_14222d8e0 {
    uint64_t lo;
    uint64_t hi;
};

struct AS3Value_14222d8e0 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14222d8e0 value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    AS3Value_14222d8e0(const AS3Value_14222d8e0& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                AS3_Value_AddRefWeakRef(&other);
            } else {
                AS3_Value_AddRefInternal(&other);
            }
        }
    }
    ~AS3Value_14222d8e0();
};

AS3Value_14222d8e0::~AS3Value_14222d8e0() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_14222d8e0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14222d8e0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14222d8e0 {
    void (*fn)(void*, AS3Value_14222d8e0&, const AS3Value_14222d8e0&);
    int32_t adj;
};

extern "C" MemberFnPtr_14222d8e0 AS3_ThunkFunc1_Method_2;

static inline AS3Value_14222d8e0 GetDef_14222d8e0() {
    return AS3_Value_GetUndefined();
}

static inline const AS3Value_14222d8e0& PassRef_14222d8e0(const AS3Value_14222d8e0& v) {
    return v;
}

struct UnboxArgV0_14222d8e0 {
    VM_14222d8e0* vm;
    AS3Value_14222d8e0* result;

    UnboxArgV0_14222d8e0(VM_14222d8e0& v, AS3Value_14222d8e0& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_14222d8e0 : public UnboxArgV0_14222d8e0 {
    const AS3Value_14222d8e0* v1;

    UnboxArgV1_14222d8e0(VM_14222d8e0& vm, AS3Value_14222d8e0& r, uint32_t argc, const AS3Value_14222d8e0* argv, const AS3Value_14222d8e0& def)
        : UnboxArgV0_14222d8e0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x14222d8e0
void AS3_ThunkFunc1_Func(
    const void*,
    VM_14222d8e0& vm,
    const ThunkInfo_14222d8e0& ti,
    AS3Value_14222d8e0& result,
    uint32_t argc,
    const AS3Value_14222d8e0* argv
) {
    void* obj = ti.obj;
    AS3Value_14222d8e0 defVal(PassRef_14222d8e0(GetDef_14222d8e0()));
    UnboxArgV1_14222d8e0 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_2.adj;
        AS3_ThunkFunc1_Method_2.fn(self, *args.result, *args.v1);
    }
}
}   // namespace f4m_14222d8e0

// @f4 0x14222da10
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,42,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Transform> >::Func   as3_marshalling.h:2626
namespace f4m_14222da20 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_geom { 
class Transform : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::DisplayObject::*AS3_ThunkFunc0_Method_4)(SPtr<Instances::fl_geom::Transform>& result);

// src: PC_PDB_2019 0x14222da20
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 42, SPtr<Instances::fl_geom::Transform> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_geom::Transform> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_4)(args.r);
}
}   // namespace f4m_14222da20

// @f4 0x14222dc10
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties    as3_marshalling.h:2636
namespace f4m_14222dc20 {
// Scaleform GFx AS3 method thunk: coerces the first argument to an object of the parameter's class and,
// unless that raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Converted arguments of a one-argument native method that writes its result value directly.
template <class T, const TypeInfo& TI>
struct UnboxArgV1Object
{
    UnboxArgV1Object(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
        {
            Value v;
            Impl::CoerceInternal(vm, TI, v, argv[0]);
            a0 = static_cast<T*>(v.GetObject());
        }
    }

    VM& _vm;
    Value& Result;
    T* a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_accessibility { 
class AccessibilityProperties : public AS3::Object
{
};
}}

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo AS3_fl_accessibility_AccessibilityPropertiesTI;
extern void (Instances::fl_display::DisplayObject::*AS3_ThunkFunc1_Method_4)(Value& result, Instances::fl_accessibility::AccessibilityProperties* a0);

// src: PC_PDB_2019 0x14222dc20
template <>
void ThunkFunc1<Instances::fl_display::DisplayObject, 1, const Value, Instances::fl_accessibility::AccessibilityProperties*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_accessibility::AccessibilityProperties, AS3_fl_accessibility_AccessibilityPropertiesTI> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_4)(args.Result, args.a0);
}
}   // namespace f4m_14222dc20

// @f4 0x14222df40
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,43,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Transform *>::Func   as3_marshalling.h:2636
namespace f4m_14222df50 {
// Scaleform GFx AS3 method thunk: coerces the first argument to an object of the parameter's class and,
// unless that raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Converted arguments of a one-argument native method that writes its result value directly.
template <class T, const TypeInfo& TI>
struct UnboxArgV1Object
{
    UnboxArgV1Object(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
        {
            Value v;
            Impl::CoerceInternal(vm, TI, v, argv[0]);
            a0 = static_cast<T*>(v.GetObject());
        }
    }

    VM& _vm;
    Value& Result;
    T* a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_geom { 
class Transform : public AS3::Object
{
};
}}

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo AS3_fl_geom_TransformTI;
extern void (Instances::fl_display::DisplayObject::*AS3_ThunkFunc1_Method_5)(Value& result, Instances::fl_geom::Transform* a0);

// src: PC_PDB_2019 0x14222df50
template <>
void ThunkFunc1<Instances::fl_display::DisplayObject, 43, const Value, Instances::fl_geom::Transform*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_geom::Transform, AS3_fl_geom_TransformTI> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_5)(args.Result, args.a0);
}
}   // namespace f4m_14222df50

// @f4 0x14222e060
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,1,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> >::Func   as3_marshalling.h:2626
namespace f4m_14222e070 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_geom { 
class Rectangle : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class BitmapData : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::BitmapData::*AS3_ThunkFunc0_Method_9)(SPtr<Instances::fl_geom::Rectangle>& result);

// src: PC_PDB_2019 0x14222e070
template <>
void ThunkFunc0<Instances::fl_display::BitmapData, 1, SPtr<Instances::fl_geom::Rectangle> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::BitmapData* obj = static_cast<Instances::fl_display::BitmapData*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_geom::Rectangle> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_9)(args.r);
}
}   // namespace f4m_14222e070

// @f4 0x14222e110
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Scene,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> >::Func   as3_marshalling.h:2626
namespace f4m_14222e120 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl { 
class Array : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class Scene : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Scene::*AS3_ThunkFunc0_Method_10)(SPtr<Instances::fl::Array>& result);

// src: PC_PDB_2019 0x14222e120
template <>
void ThunkFunc0<Instances::fl_display::Scene, 0, SPtr<Instances::fl::Array> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::Scene* obj = static_cast<Instances::fl_display::Scene*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl::Array> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_10)(args.r);
}
}   // namespace f4m_14222e120

// @f4 0x14222eae0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,6,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> >::Func   as3_marshalling.h:2626
namespace f4m_14222eaf0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class InteractiveObject : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class Stage : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Stage::*AS3_ThunkFunc0_Method_21)(SPtr<Instances::fl_display::InteractiveObject>& result);

// src: PC_PDB_2019 0x14222eaf0
template <>
void ThunkFunc0<Instances::fl_display::Stage, 6, SPtr<Instances::fl_display::InteractiveObject> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::Stage* obj = static_cast<Instances::fl_display::Stage*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::InteractiveObject> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_21)(args.r);
}
}   // namespace f4m_14222eaf0

// @f4 0x14222eb90
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject,5,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Func   as3_marshalling.h:2636
namespace f4m_14222eba0 {
struct AS3Value_14222eba0;

extern "C" {
void AS3_Value_AddRefWeakRef(const AS3Value_14222eba0* v);
void AS3_Value_AddRefInternal(const AS3Value_14222eba0* v);
void AS3_Value_ReleaseWeakRef(AS3Value_14222eba0* v);
void AS3_Value_ReleaseInternal(AS3Value_14222eba0* v);
const AS3Value_14222eba0& AS3_Value_GetUndefined();
}

struct VU_14222eba0 {
    uint64_t lo;
    uint64_t hi;
};

struct AS3Value_14222eba0 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14222eba0 value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    AS3Value_14222eba0(const AS3Value_14222eba0& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                AS3_Value_AddRefWeakRef(&other);
            } else {
                AS3_Value_AddRefInternal(&other);
            }
        }
    }
    ~AS3Value_14222eba0();
};

AS3Value_14222eba0::~AS3Value_14222eba0() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_14222eba0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14222eba0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14222eba0 {
    void (*fn)(void*, AS3Value_14222eba0&, const AS3Value_14222eba0&);
    int32_t adj;
};

extern "C" MemberFnPtr_14222eba0 AS3_ThunkFunc1_Method_7;

static inline AS3Value_14222eba0 GetDef_14222eba0() {
    return AS3_Value_GetUndefined();
}

static inline const AS3Value_14222eba0& PassRef_14222eba0(const AS3Value_14222eba0& v) {
    return v;
}

struct UnboxArgV0_14222eba0 {
    VM_14222eba0* vm;
    AS3Value_14222eba0* result;

    UnboxArgV0_14222eba0(VM_14222eba0& v, AS3Value_14222eba0& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_14222eba0 : public UnboxArgV0_14222eba0 {
    const AS3Value_14222eba0* v1;

    UnboxArgV1_14222eba0(VM_14222eba0& vm, AS3Value_14222eba0& r, uint32_t argc, const AS3Value_14222eba0* argv, const AS3Value_14222eba0& def)
        : UnboxArgV0_14222eba0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x14222eba0
void AS3_ThunkFunc1_Func_3(
    const void*,
    VM_14222eba0& vm,
    const ThunkInfo_14222eba0& ti,
    AS3Value_14222eba0& result,
    uint32_t argc,
    const AS3Value_14222eba0* argv
) {
    void* obj = ti.obj;
    AS3Value_14222eba0 defVal(PassRef_14222eba0(GetDef_14222eba0()));
    UnboxArgV1_14222eba0 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_7.adj;
        AS3_ThunkFunc1_Method_7.fn(self, *args.result, *args.v1);
    }
}
}   // namespace f4m_14222eba0

// @f4 0x14222f130
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,7,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *>::Func   as3_marshalling.h:2636
namespace f4m_14222f140 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			struct ThunkInfo;
			struct TypeInfo;
			namespace Instances { namespace fl_display { class Stage; class InteractiveObject; } }

			class Value
			{
			public:
				Value() : flags(0), bonus(0) {}
				~Value()
				{
					uint32_t f = flags;
					if (static_cast<int32_t>(f & 0x1F) > 9) {
						if (IsWeakFlag(f))
							ReleaseWeakRef();
						else
							AS3_Value_ReleaseInternal();
					}
				}
				static bool IsWeakFlag(uint32_t a_flags) { return ((a_flags >> 9) & 1) != 0; }
				void* GetObject() const { return object; }

				uint32_t flags;   // 00
				uint32_t pad04;   // 04
				void* bonus;      // 08
				void* object;     // 10
				uint64_t unk18;   // 18

			private:
				void ReleaseWeakRef();
				void AS3_Value_ReleaseInternal();  // ReleaseInternal
			};

			class VM
			{
			public:
				bool IsException() const { return exceptionPending; }
				uint8_t unk00[0xA8];
				bool exceptionPending;  // A8
			};

			namespace Impl { void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from); }

			template <class T, size_t N, class R, class A1>
			struct ThunkFunc1
			{
				static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
			};
		}
	}
}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo AS3_fl_display_InteractiveObjectTI;
extern int32_t DAT_1465808c8;
extern void (*AS3_ThunkFunc1_Method_9)(void* self, Value& result, Instances::fl_display::InteractiveObject* a1);

// src: PC_PDB_2019 0x14222f140
template <>
void ThunkFunc1<Instances::fl_display::Stage, 7, const Value, Instances::fl_display::InteractiveObject*>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
	char* self = static_cast<char*>(obj.GetObject());
	Instances::fl_display::InteractiveObject* a1 = 0;
	if (argc > 0) {
		Value v;
		Impl::CoerceInternal(vm, AS3_fl_display_InteractiveObjectTI, v, argv[0]);
		a1 = static_cast<Instances::fl_display::InteractiveObject*>(v.GetObject());
	}
	if (!vm.IsException())
		AS3_ThunkFunc1_Method_9(self + DAT_1465808c8, result, a1);
}
}   // namespace f4m_14222f140

// @f4 0x14222f1e0
// Scaleform::GFx::AS3::ThunkFunc4<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,4,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3:   as3_marshalling.h:2690
namespace f4m_14222f1f0 {
namespace Scaleform
{
    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;
        };

        // stand-in: only the empty (0x40) and null (0x68) string nodes are reached here
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
            ASStringManager* GetManager() const { return pNode->pManager; }
            void AssignNode(ASStringNode* p)
            {
                p->AddRef();
                pNode->Release();
                pNode = p;
            }
            void SetNull() { AssignNode(&GetManager()->NullStringNode); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsString() const { return GetKind() == kString; }
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                bool IsNull() const { return (IsObjectKind() || IsString()) && value.VS.p1 == 0; }
                CheckResult Convert2String(ASString& result) const;
                void* GetObject() const { return value.VS.p1; }

                Value() : Flags(kUndefined) { Bonus = 0; }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:

                unsigned long Flags;
                void* Bonus;
                union
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };

            enum BuiltinType
            {
                AS3BuiltinTypeCount = 65
            };

            // the AS3 builtin strings, then the string manager they came from
            class StringManager
            {
            public:
                ASString CreateEmptyString() { return ASString(pStringManager->GetEmptyStringNode()); }

                ASString Builtins[AS3BuiltinTypeCount];
                ASStringManager* pStringManager;
            };

            // stand-in: only the string manager (0x10) and the exception flag (0xa8) are reached here
            class VM
            {
            public:
                bool IsException() const { return HandleException; }
                StringManager& GetStringManager() const { return StringManagerRef; }

                void* unk00;
                void* unk08;
                StringManager& StringManagerRef;

                void* unk18;
                void* unk20;
                void* unk28;
                void* unk30;
                void* unk38;
                void* unk40;
                void* unk48;
                void* unk50;
                void* unk58;
                void* unk60;
                void* unk68;
                void* unk70;
                void* unk78;
                void* unk80;
                void* unk88;
                void* unk90;
                void* unk98;
                void* unkA0;
                bool HandleException;
            };

            template <typename T>
            struct Clean
            {
                typedef T type;
            };
            template <typename T>
            struct Clean<const T&>
            {
                typedef T type;
            };

            template <typename T0, typename T1>
            struct DefArgs2
            {
                DefArgs2(T0 a0, T1 a1) : _0(a0), _1(a1) {}

                typename Clean<T0>::type _0;
                typename Clean<T1>::type _1;
            };

            template <typename T0, typename T1, typename T2>
            struct DefArgs3 : public DefArgs2<T0, T1>
            {
                DefArgs3(T0 a0, T1 a1, T2 a2) : DefArgs2<T0, T1>(a0, a1), _2(a2) {}

                typename Clean<T2>::type _2;
            };

            template <typename T0, typename T1, typename T2, typename T3>
            struct DefArgs4 : public DefArgs3<T0, T1, T2>
            {
                DefArgs4(T0 a0, T1 a1, T2 a2, T3 a3) : DefArgs3<T0, T1, T2>(a0, a1, a2), _3(a3) {}

                typename Clean<T3>::type _3;
            };

            __forceinline void ReadArg(VM& vm, const Value& v, ASString& to)
            {
                if (v.IsNull())
                    to.SetNull();
                else
                    v.Convert2String(to);
            }

            // stand-in: the type description CoerceInternal checks against
            struct TypeInfo
            {
                unsigned Flags;
            };

            namespace Impl
            {
                void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
            }

            namespace Instances
            {
                namespace fl_display
                {
                    class BitmapData;
                }

                namespace fl_geom
                {
                    class Rectangle;
                    class Point;
                }

                namespace fl_filters
                {
                    class BitmapFilter;
                }
            }
        }
    }
}

// the argument classes' type descriptions
extern "C" const Scaleform::GFx::AS3::TypeInfo AS3_fl_display_BitmapDataTI;
extern "C" const Scaleform::GFx::AS3::TypeInfo AS3_fl_geom_RectangleTI;
extern "C" const Scaleform::GFx::AS3::TypeInfo AS3_fl_geom_PointTI;
extern "C" const Scaleform::GFx::AS3::TypeInfo AS3_fl_filters_BitmapFilterTI;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <class T>
            struct TypeInfoOf;

            template <>
            struct TypeInfoOf<Instances::fl_display::BitmapData>
            {
                static const TypeInfo& Get() { return AS3_fl_display_BitmapDataTI; }
            };

            template <>
            struct TypeInfoOf<Instances::fl_geom::Rectangle>
            {
                static const TypeInfo& Get() { return AS3_fl_geom_RectangleTI; }
            };

            template <>
            struct TypeInfoOf<Instances::fl_geom::Point>
            {
                static const TypeInfo& Get() { return AS3_fl_geom_PointTI; }
            };

            template <>
            struct TypeInfoOf<Instances::fl_filters::BitmapFilter>
            {
                static const TypeInfo& Get() { return AS3_fl_filters_BitmapFilterTI; }
            };

            template <class T>
            __forceinline void ReadArg(VM& vm, const Value& v, T*& to)
            {
                Value r;
                Impl::CoerceInternal(vm, TypeInfoOf<T>::Get(), r, v);
                to = static_cast<T*>(r.GetObject());
            }

            template <typename R>
            struct UnboxArgV0
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result) {}

                VM& vm;
                Value& Result;
            };

            template <typename R, typename T0>
            struct UnboxArgV1 : public UnboxArgV0<R>
            {
                template <typename DA>
                __forceinline UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV0<R>(vm, result)
                    , _0(da._0)
                {
                    if (argc > 0)
                        ReadArg(vm, argv[0], _0);
                }

                typename Clean<T0>::type _0;
            };

            template <typename R, typename T0, typename T1>
            struct UnboxArgV2 : public UnboxArgV1<R, T0>
            {
                UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da);

                typename Clean<T1>::type _1;
            };

            // the AS3 argument unboxing (out of line)
            template <typename R, typename T0, typename T1>
            UnboxArgV2<R, T0, T1>::UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da)
                : UnboxArgV1<R, T0>(vm, result, argc, argv, da)
                , _1(da._1)
            {
                if (!vm.IsException() && argc > 1)
                    ReadArg(vm, argv[1], _1);
            }

            template <typename R, typename T0, typename T1, typename T2>
            struct UnboxArgV3 : public UnboxArgV2<R, T0, T1>
            {
                template <typename DA>
                UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV2<R, T0, T1>(vm, result, argc, argv, da)
                    , _2(da._2)
                {
                    if (!vm.IsException() && argc > 2)
                        ReadArg(vm, argv[2], _2);
                }

                typename Clean<T2>::type _2;
            };

            template <typename R, typename T0, typename T1, typename T2, typename T3>
            struct UnboxArgV4 : public UnboxArgV3<R, T0, T1, T2>
            {
                UnboxArgV4(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs4<T0, T1, T2, T3>& da)
                    : UnboxArgV3<R, T0, T1, T2>(vm, result, argc, argv, da)
                    , _3(da._3)
                {
                    if (!vm.IsException() && argc > 3)
                        ReadArg(vm, argv[3], _3);
                }

                typename Clean<T3>::type _3;
            };

            struct ThunkInfo;

            // stand-in for the class object base
            class Class
            {
            public:
                void* unk00;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // stand-in for the second base (the bitmap drawable interface)
                    class BitmapDataBase2
                    {
                    public:
                        void* unk00;
                    };

                    class BitmapData : public Class, public BitmapDataBase2
                    {
                    };
                }
            }

            template <typename T, int N, typename R, typename A0, typename A1, typename A2, typename A3>
            struct ThunkFunc4
            {
                typedef void (T::*TMethod)(R&, A0, A1, A2, A3);

                static const TMethod& GetMethod();
                static void Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
            };
        }
    }
}

// BitmapData's method 3
extern "C" const Scaleform::GFx::AS3::ThunkFunc4<Scaleform::GFx::AS3::Instances::fl_display::BitmapData, 3, const Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Instances::fl_display::BitmapData*, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*, Scaleform::GFx::AS3::Instances::fl_geom::Point*, Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter*>::TMethod AS3_ThunkFunc4_Method;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <>
            inline const ThunkFunc4<Instances::fl_display::BitmapData, 3, const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*, Instances::fl_geom::Point*, Instances::fl_filters::BitmapFilter*>::TMethod& ThunkFunc4<Instances::fl_display::BitmapData, 3, const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*, Instances::fl_geom::Point*, Instances::fl_filters::BitmapFilter*>::GetMethod()
            {
                return AS3_ThunkFunc4_Method;
            }

            // src: PC_PDB_2019 0x14222f1f0
            template <>
            void ThunkFunc4<Instances::fl_display::BitmapData, 3, const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*, Instances::fl_geom::Point*, Instances::fl_filters::BitmapFilter*>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
            {
                Instances::fl_display::BitmapData* obj = static_cast<Instances::fl_display::BitmapData*>(_this.GetObject());
                DefArgs4<Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*, Instances::fl_geom::Point*, Instances::fl_filters::BitmapFilter*> da(0, 0, 0, 0);
                UnboxArgV4<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*, Instances::fl_geom::Point*, Instances::fl_filters::BitmapFilter*> args(vm, result, argc, argv, da);
                if (!vm.IsException())
                    (obj->*GetMethod())(args.Result, args._0, args._1, args._2, args._3);
            }
        }
    }
}
}   // namespace f4m_14222f1f0

// @f4 0x14222f830
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Sprite,2,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> >::Func   as3_marshalling.h:2626
namespace f4m_14222f840 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class Sprite : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Sprite::*AS3_ThunkFunc0_Method_26)(SPtr<Instances::fl_display::DisplayObject>& result);

// src: PC_PDB_2019 0x14222f840
template <>
void ThunkFunc0<Instances::fl_display::Sprite, 2, SPtr<Instances::fl_display::DisplayObject> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::Sprite* obj = static_cast<Instances::fl_display::Sprite*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::DisplayObject> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_26)(args.r);
}
}   // namespace f4m_14222f840

// @f4 0x14222fa60
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,5,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::BitmapData> >::Func   as3_marshalling.h:2626
namespace f4m_14222fa70 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class BitmapData : public AS3::Instances::fl::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::BitmapData::*AS3_ThunkFunc0_Method_28)(SPtr<Instances::fl_display::BitmapData>& result);

// src: PC_PDB_2019 0x14222fa70
template <>
void ThunkFunc0<Instances::fl_display::BitmapData, 5, SPtr<Instances::fl_display::BitmapData> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::BitmapData* obj = static_cast<Instances::fl_display::BitmapData*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::BitmapData> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_28)(args.r);
}
}   // namespace f4m_14222fa70

// @f4 0x14222fe70
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Sprite,3,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Graphics> >::Func   as3_marshalling.h:2626
namespace f4m_14222fe80 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
public:
    uint32_t RefCount;   // 20
};
class Object : public RefCountBaseGC<328> {
};
template <class T>
class SPtr {
public:
    SPtr() {}
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    template <class U> SPtr(const SPtr<U>& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    T* GetPtr() const { return pObject; }
    T* pObject;
};
class Value {
public:
    void* GetObject() const { return VObj; }
    void* VObj0;
    void* VObj1;
    void* VObj;
    void* VObj3;
    void AS3_Value_AssignUnsafe(Object* v);   // Value::AssignUnsafe
    __forceinline void Assign(SPtr<Object> v);
};
__forceinline void Value::Assign(SPtr<Object> v) { AS3_Value_AssignUnsafe(v.GetPtr()); }
class VM {
public:
    bool IsException() const { return HandleException; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    bool HandleException;   // a8
};
namespace Instances { namespace fl_display {
class Graphics : public Object {};
class Sprite : public Object {};
}}
struct ThunkInfo;
template <class T>
class UnboxArgV0 {
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result) { r.pObject = 0; }
    __forceinline ~UnboxArgV0() {
        if (!vm.IsException()) {
            Value& rResult = result;
            rResult.Assign(r);
        }
    }
    VM& vm;          // 00
    Value& result;   // 08
    T r;             // 10
};
template <class T, int N, class R>
class ThunkFunc0 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern "C" void (*AS3_ThunkFunc0_Method_29)(void* self, SPtr<Instances::fl_display::Graphics>& result);   // Method (member pointer code)
extern "C" int DAT_1465807a8;                                                            // Method (this adjustment)

// src: PC_PDB_2019 0x14222fe80
template <>
void ThunkFunc0<Instances::fl_display::Sprite, 3, SPtr<Instances::fl_display::Graphics> >::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    UnboxArgV0<SPtr<Instances::fl_display::Graphics> > args(vm, result);
    AS3_ThunkFunc0_Method_29(static_cast<char*>(obj.GetObject()) + DAT_1465807a8, args.r);
}
}   // namespace f4m_14222fe80

// @f4 0x142230210
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,5,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot> >::Func   as3_marshalling.h:2626
namespace f4m_142230220 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_text { 
class TextSnapshot : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class DisplayObjectContainer : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::DisplayObjectContainer::*AS3_ThunkFunc0_Method_32)(SPtr<Instances::fl_text::TextSnapshot>& result);

// src: PC_PDB_2019 0x142230220
template <>
void ThunkFunc0<Instances::fl_display::DisplayObjectContainer, 5, SPtr<Instances::fl_text::TextSnapshot> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObjectContainer* obj = static_cast<Instances::fl_display::DisplayObjectContainer*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_text::TextSnapshot> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_32)(args.r);
}
}   // namespace f4m_142230220

// @f4 0x142230350
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,8,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> >::Func   as3_marshalling.h:2626
namespace f4m_142230360 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl { 
class Array : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::DisplayObject::*AS3_ThunkFunc0_Method_33)(SPtr<Instances::fl::Array>& result);

// src: PC_PDB_2019 0x142230360
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 8, SPtr<Instances::fl::Array> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl::Array> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_33)(args.r);
}
}   // namespace f4m_142230360

// @f4 0x142230400
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Sprite,4,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Sprite> >::Func   as3_marshalling.h:2626
namespace f4m_142230410 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class Sprite : public AS3::Instances::fl::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Sprite::*AS3_ThunkFunc0_Method_34)(SPtr<Instances::fl_display::Sprite>& result);

// src: PC_PDB_2019 0x142230410
template <>
void ThunkFunc0<Instances::fl_display::Sprite, 4, SPtr<Instances::fl_display::Sprite> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::Sprite* obj = static_cast<Instances::fl_display::Sprite*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::Sprite> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_34)(args.r);
}
}   // namespace f4m_142230410

// @f4 0x1422304b0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_display::LoaderInfo,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo>,Scaleform::GFx::AS3::Value cons   as3_marshalling.h:2636
namespace f4m_1422304c0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

private:
    void ReleaseInternal() const;

public:
    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <typename T>
class SPtr {
public:
    T* pObject;

    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<T*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct Obj_1422304c0 : public RefCountBaseGC<328> {};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), ValLo(other.ValLo), ValHi(other.ValHi) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                other.AddRefWeakRef();
            } else {
                other.AddRefInternal();
            }
        }
    }

    ~Value();
};

}
}
}

extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* self);
extern "C" void AS3_Value_AssignUnsafe(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422304c0* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422304c0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422304c0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422304c0 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422304c0>&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422304c0 AS3_ThunkFunc1_Method_11;

static inline void AssignSPtr_1422304c0(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422304c0> p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef_1422304c0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}

static inline const Scaleform::GFx::AS3::Value& PassRef_1422304c0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422304c0 {
    VM_1422304c0* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422304c0> arg;

    UnboxArgV0_1422304c0(VM_1422304c0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422304c0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422304c0(r, arg);
        }
    }
};

struct UnboxArgV1_1422304c0 : public UnboxArgV0_1422304c0 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1_1422304c0(VM_1422304c0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0_1422304c0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422304c0
void AS3_ThunkFunc1_Func_6(
    const void*,
    VM_1422304c0& vm,
    const ThunkInfo_1422304c0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value defVal(PassRef_1422304c0(GetDef_1422304c0()));
    UnboxArgV1_1422304c0 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_11.adj;
        AS3_ThunkFunc1_Method_11.fn(self, args.arg, *args.v1);
    }
}
}   // namespace f4m_1422304c0

// @f4 0x1422307b0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,1,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain> >::Func   as3_marshalling.h:2626
namespace f4m_1422307c0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_system { 
class ApplicationDomain : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class LoaderInfo : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::LoaderInfo::*AS3_ThunkFunc0_Method_36)(SPtr<Instances::fl_system::ApplicationDomain>& result);

// src: PC_PDB_2019 0x1422307c0
template <>
void ThunkFunc0<Instances::fl_display::LoaderInfo, 1, SPtr<Instances::fl_system::ApplicationDomain> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::LoaderInfo* obj = static_cast<Instances::fl_display::LoaderInfo*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_system::ApplicationDomain> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_36)(args.r);
}
}   // namespace f4m_1422307c0

// @f4 0x142230af0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,6,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,Scaleform::GFx   as3_marshalling.h:2636
namespace f4m_142230b00 {
struct AS3Value_142230b00;
struct AS3Obj_142230b00;

extern "C" {
void AS3_Value_ReleaseWeakRef(AS3Value_142230b00* v);
void AS3_Value_ReleaseInternal(AS3Value_142230b00* v);
void AS3_Impl_CoerceInternal(void* vm, const void* typeInfo, AS3Value_142230b00* outVal, const AS3Value_142230b00* srcVal);
void AS3_Value_AssignUnsafe(AS3Value_142230b00* val, AS3Obj_142230b00* obj);
void AS3_RefCountBaseGC_ReleaseInternal(const AS3Obj_142230b00* obj);
extern uint8_t AS3_fl_display_DisplayObjectTI;
}

struct AS3Obj_142230b00 {
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            AS3_RefCountBaseGC_ReleaseInternal(this);
        }
    }
};

struct SPtr_142230b00 {
    AS3Obj_142230b00* pObject;

    SPtr_142230b00() : pObject(0) {}
    SPtr_142230b00(const SPtr_142230b00& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr_142230b00() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<AS3Obj_142230b00*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct AS3Value_142230b00 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_142230b00() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    ~AS3Value_142230b00();
};

AS3Value_142230b00::~AS3Value_142230b00() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_142230b00 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_142230b00 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_142230b00 {
    void (*fn)(void*, SPtr_142230b00&, AS3Obj_142230b00*);
    int32_t adj;
};

extern "C" MemberFnPtr_142230b00 AS3_ThunkFunc1_Method_12;

static inline void AssignSPtr_142230b00(AS3Value_142230b00* result, SPtr_142230b00 p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

struct UnboxArgV0_142230b00 {
    VM_142230b00* vm;
    AS3Value_142230b00* result;
    SPtr_142230b00 arg;

    UnboxArgV0_142230b00(VM_142230b00& v, AS3Value_142230b00& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_142230b00() {
        if (!vm->ExceptionThrown) {
            AS3Value_142230b00* r = result;
            AssignSPtr_142230b00(r, arg);
        }
    }
};

struct UnboxArgV1_142230b00 : public UnboxArgV0_142230b00 {
    AS3Obj_142230b00* v1;

    UnboxArgV1_142230b00(VM_142230b00& vm, AS3Value_142230b00& r, uint32_t argc, const AS3Value_142230b00* argv)
        : UnboxArgV0_142230b00(vm, r), v1(0) {
        if (argc > 0) {
            AS3Value_142230b00 conv;
            AS3_Impl_CoerceInternal(&vm, &AS3_fl_display_DisplayObjectTI, &conv, &argv[0]);
            v1 = reinterpret_cast<AS3Obj_142230b00*>(conv.ValLo);
        }
    }
};

// src: PC_PDB_2019 0x142230b00
void AS3_ThunkFunc1_Func_7(
    const void*,
    VM_142230b00& vm,
    const ThunkInfo_142230b00& ti,
    AS3Value_142230b00& result,
    uint32_t argc,
    const AS3Value_142230b00* argv
) {
    void* obj = ti.obj;
    UnboxArgV1_142230b00 args(vm, result, argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_12.adj;
        AS3_ThunkFunc1_Method_12.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_142230b00

// @f4 0x142230c30
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,9,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl::Array *>::Func   as3_marshalling.h:2636
namespace f4m_142230c40 {
// Scaleform GFx AS3 method thunk: coerces the first argument to an object of the parameter's class and,
// unless that raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Converted arguments of a one-argument native method that writes its result value directly.
template <class T, const TypeInfo& TI>
struct UnboxArgV1Object
{
    UnboxArgV1Object(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
        {
            Value v;
            Impl::CoerceInternal(vm, TI, v, argv[0]);
            a0 = static_cast<T*>(v.GetObject());
        }
    }

    VM& _vm;
    Value& Result;
    T* a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl { 
class Array : public AS3::Object
{
};
}}

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo AS3_fl_ArrayTI;
extern void (Instances::fl_display::DisplayObject::*AS3_ThunkFunc1_Method_13)(Value& result, Instances::fl::Array* a0);

// src: PC_PDB_2019 0x142230c40
template <>
void ThunkFunc1<Instances::fl_display::DisplayObject, 9, const Value, Instances::fl::Array*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl::Array, AS3_fl_ArrayTI> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_13)(args.Result, args.a0);
}
}   // namespace f4m_142230c40

// @f4 0x142230ce0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Sprite,5,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Sprite *>::Func   as3_marshalling.h:2636
namespace f4m_142230cf0 {
// src: PC_PDB_2019 0x142230cf0
// Scaleform AS3 thunk for Sprite method 5 (one Sprite argument, result written straight into the result value):
// coerces the argument to a Sprite (null when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;
class VM;
struct TypeInfo;

class Value
{
public:
    enum
    {
        kKindMask = 0x1f,
        kWeakRef = 0x200
    };

    Value() : Flags(0), pBonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    enum KindType
    {
        kUndefined = 0
    };

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Object* GetObject() const { return pObj; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();   // drops the reference of a counted value

public:
    uint32_t Flags;
    uint32_t pad04;
    void* pBonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Impl
{
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

namespace Instances
{
namespace fl_display
{
class __multiple_inheritance Sprite;
}
}
namespace Instances
{
namespace fl_display
{
class Sprite;
}
}

extern const TypeInfo AS3_fl_display_SpriteTI;   // the Sprite class's type info

typedef void (Instances::fl_display::Sprite::*SpriteMethod142230cf0)(const Value& result,
                                                             Instances::fl_display::Sprite* a0);
extern SpriteMethod142230cf0 AS3_ThunkFunc1_Method_14;   // the thunk's method pointer (code, this adjustment)

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class T>
inline void ReadArgObject(VM& vm, const TypeInfo& ti, const Value& arg, T*& result)
{
    Value coerced;
    Impl::CoerceInternal(vm, ti, coerced, arg);
    result = reinterpret_cast<T*>(coerced.GetObject());
}

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            ReadArgObject(avm, AS3_fl_display_SpriteTI, argv[0], a0);
    }

    A0 a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_display::Sprite, 5, const Value, Instances::fl_display::Sprite*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Instances::fl_display::Sprite* self = reinterpret_cast<Instances::fl_display::Sprite*>(obj.GetObject());
    UnboxArgV1<const Value, Instances::fl_display::Sprite*> args(
        vm, result, argc, argv, DefArgs1<Instances::fl_display::Sprite*>(0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc1_Method_14)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_142230cf0

// @f4 0x142230d90
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,11,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> >::Func   as3_marshalling.h:2626
namespace f4m_142230da0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_geom { 
class Rectangle : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class Stage : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Stage::*AS3_ThunkFunc0_Method_38)(SPtr<Instances::fl_geom::Rectangle>& result);

// src: PC_PDB_2019 0x142230da0
template <>
void ThunkFunc0<Instances::fl_display::Stage, 11, SPtr<Instances::fl_geom::Rectangle> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::Stage* obj = static_cast<Instances::fl_display::Stage*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_geom::Rectangle> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_38)(args.r);
}
}   // namespace f4m_142230da0

// @f4 0x142230e40
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,2,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray> >::Func   as3_marshalling.h:2626
namespace f4m_142230e50 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_utils { 
class ByteArray : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class LoaderInfo : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::LoaderInfo::*AS3_ThunkFunc0_Method_39)(SPtr<Instances::fl_utils::ByteArray>& result);

// src: PC_PDB_2019 0x142230e50
template <>
void ThunkFunc0<Instances::fl_display::LoaderInfo, 2, SPtr<Instances::fl_utils::ByteArray> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::LoaderInfo* obj = static_cast<Instances::fl_display::LoaderInfo*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_utils::ByteArray> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_39)(args.r);
}
}   // namespace f4m_142230e50

// @f4 0x1422312a0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,7,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,Scaleform::GFx   as3_marshalling.h:2653
namespace f4m_1422312b0 {
struct RefObj_1422312b0;
extern void AS3_RefCountBaseGC_ReleaseInternal(RefObj_1422312b0* obj);
struct CheckResult_1422312b0 { bool result; };
struct Value_1422312b0;
struct VM_1422312b0;
extern CheckResult_1422312b0* AS3_Value_Convert2Int32(const Value_1422312b0* val, CheckResult_1422312b0* cr, int32_t& out);
extern void AS3_Impl_CoerceInternal(VM_1422312b0* vm, const void* ti, Value_1422312b0* dst, const Value_1422312b0* src);
extern uint8_t AS3_fl_display_DisplayObjectTI[];
extern void AS3_Value_ReleaseWeakRef(Value_1422312b0* val);
extern void AS3_Value_ReleaseInternal(Value_1422312b0* val);
extern void AS3_Value_AssignUnsafe(Value_1422312b0* val, RefObj_1422312b0* obj);

struct RefObj_1422312b0 {
    uint8_t unk00[0x20];
    uint32_t refCount;
};

struct SPtr_1422312b0 {
    RefObj_1422312b0* pObject;

    __forceinline SPtr_1422312b0(RefObj_1422312b0* p = 0) : pObject(p) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline SPtr_1422312b0(const SPtr_1422312b0& o) : pObject(o.pObject) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline ~SPtr_1422312b0() {
        if (pObject && !(((uintptr_t)pObject) & 1u)) {
            RefObj_1422312b0* p = pObject;
            uint32_t rc = p->refCount;
            if (rc & 0x3FFFFFu) {
                p->refCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(p);
            }
        }
    }
};

struct VU_1422312b0 {
    union {
        bool vbool;
        int32_t vint;
        uint32_t vuint;
        double vnumber;
        struct {
            void* p1;
            void* p2;
        } vptr;
    };
    __forceinline VU_1422312b0() {}
};

struct Value_1422312b0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1422312b0 value;
    __forceinline Value_1422312b0() : flags(0), bonus(0) {}
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline ~Value_1422312b0() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                AS3_Value_ReleaseWeakRef(this);
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
    __forceinline void AssignUnsafe(const SPtr_1422312b0& v) {
        SPtr_1422312b0 tmp(v);
        AS3_Value_AssignUnsafe(this, tmp.pObject);
    }
};

struct VM_1422312b0 {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA_1422312b0 { uint64_t a; };
struct BaseB_1422312b0 { uint64_t b; };
struct Target_1422312b0 : BaseA_1422312b0, BaseB_1422312b0 {};

typedef void (Target_1422312b0::*MethodPtr_1422312b0)(SPtr_1422312b0&, void*, int32_t);
extern MethodPtr_1422312b0 AS3_ThunkFunc2_Method;

struct UnboxBase_1422312b0 {
    VM_1422312b0* vm; Value_1422312b0* result; SPtr_1422312b0 r;
    __forceinline UnboxBase_1422312b0(VM_1422312b0& v, Value_1422312b0& res) : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase_1422312b0() { if (!vm->handleException) { result->AssignUnsafe(r); } }
};
struct UnboxArgV1_1422312b0 : UnboxBase_1422312b0 {
    void* a1;

    __forceinline UnboxArgV1_1422312b0(VM_1422312b0& v, Value_1422312b0& res, uint32_t argc, const Value_1422312b0* argv, void* d1)
        : UnboxBase_1422312b0(v, res), a1(d1) {
        if (argc > 0) {
            Value_1422312b0 tmp;
            AS3_Impl_CoerceInternal(&v, AS3_fl_display_DisplayObjectTI, &tmp, &argv[0]);
            a1 = tmp.value.vptr.p1;
        }
    }
};
struct UnboxArgV2_1422312b0 : UnboxArgV1_1422312b0 {
    int32_t a2;

    __forceinline UnboxArgV2_1422312b0(VM_1422312b0& v, Value_1422312b0& res, uint32_t argc, const Value_1422312b0* argv, void* d1, int32_t d2)
        : UnboxArgV1_1422312b0(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_1422312b0 cr; AS3_Value_Convert2Int32(&argv[1], &cr, a2);
        }
    }
};

struct ThunkInfo_1422312b0 {};

struct ThunkFunc2_1422312b0 {
    static void Func(const ThunkInfo_1422312b0& ti, VM_1422312b0& vm, const Value_1422312b0& _this, Value_1422312b0& result, uint32_t argc, const Value_1422312b0* argv);
};

// src: PC_PDB_2019 0x1422312b0
void ThunkFunc2_1422312b0::Func(const ThunkInfo_1422312b0& ti, VM_1422312b0& vm, const Value_1422312b0& _this, Value_1422312b0& result, uint32_t argc, const Value_1422312b0* argv) {
    Target_1422312b0* obj = (Target_1422312b0*)_this.value.vptr.p1;
    UnboxArgV2_1422312b0 args(vm, result, argc, argv, 0, 0);
    if (!vm.handleException) {
        (obj->*AS3_ThunkFunc2_Method)(args.r, args.a1, args.a2);
    }
}
}   // namespace f4m_1422312b0

// @f4 0x142231480
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Sprite,6,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform> >::Func   as3_marshalling.h:2626
namespace f4m_142231490 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_media { 
class SoundTransform : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class Sprite : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Sprite::*AS3_ThunkFunc0_Method_42)(SPtr<Instances::fl_media::SoundTransform>& result);

// src: PC_PDB_2019 0x142231490
template <>
void ThunkFunc0<Instances::fl_display::Sprite, 6, SPtr<Instances::fl_media::SoundTransform> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::Sprite* obj = static_cast<Instances::fl_display::Sprite*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_media::SoundTransform> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_42)(args.r);
}
}   // namespace f4m_142231490

// @f4 0x1422315a0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,12,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::Func   as3_marshalling.h:2636
namespace f4m_1422315b0 {
// Scaleform GFx AS3 method thunk: coerces the first argument to an object of the parameter's class and,
// unless that raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Converted arguments of a one-argument native method that writes its result value directly.
template <class T, const TypeInfo& TI>
struct UnboxArgV1Object
{
    UnboxArgV1Object(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
        {
            Value v;
            Impl::CoerceInternal(vm, TI, v, argv[0]);
            a0 = static_cast<T*>(v.GetObject());
        }
    }

    VM& _vm;
    Value& Result;
    T* a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_geom { 
class Rectangle : public AS3::Object
{
};
}}

namespace Instances { namespace fl_display { 
class Stage : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo AS3_fl_geom_RectangleTI;
extern void (Instances::fl_display::Stage::*AS3_ThunkFunc1_Method_16)(Value& result, Instances::fl_geom::Rectangle* a0);

// src: PC_PDB_2019 0x1422315b0
template <>
void ThunkFunc1<Instances::fl_display::Stage, 12, const Value, Instances::fl_geom::Rectangle*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::Stage* obj = static_cast<Instances::fl_display::Stage*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_geom::Rectangle, AS3_fl_geom_RectangleTI> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_16)(args.Result, args.a0);
}
}   // namespace f4m_1422315b0

// @f4 0x1422319c0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Sprite,7,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_media::SoundTransform *>::Func   as3_marshalling.h:2636
namespace f4m_1422319d0 {
// Scaleform GFx AS3 method thunk: coerces the first argument to an object of the parameter's class and,
// unless that raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Converted arguments of a one-argument native method that writes its result value directly.
template <class T, const TypeInfo& TI>
struct UnboxArgV1Object
{
    UnboxArgV1Object(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
        {
            Value v;
            Impl::CoerceInternal(vm, TI, v, argv[0]);
            a0 = static_cast<T*>(v.GetObject());
        }
    }

    VM& _vm;
    Value& Result;
    T* a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_media { 
class SoundTransform : public AS3::Object
{
};
}}

namespace Instances { namespace fl_display { 
class Sprite : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo AS3_fl_media_SoundTransformTI;
extern void (Instances::fl_display::Sprite::*AS3_ThunkFunc1_Method_18)(Value& result, Instances::fl_media::SoundTransform* a0);

// src: PC_PDB_2019 0x1422319d0
template <>
void ThunkFunc1<Instances::fl_display::Sprite, 7, const Value, Instances::fl_media::SoundTransform*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::Sprite* obj = static_cast<Instances::fl_display::Sprite*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_media::SoundTransform, AS3_fl_media_SoundTransformTI> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_18)(args.Result, args.a0);
}
}   // namespace f4m_1422319d0

// @f4 0x142231ae0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> >::Func   as3_marshalling.h:2626
namespace f4m_142231af0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class SimpleButton : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::SimpleButton::*AS3_ThunkFunc0_Method_46)(SPtr<Instances::fl_display::DisplayObject>& result);

// src: PC_PDB_2019 0x142231af0
template <>
void ThunkFunc0<Instances::fl_display::SimpleButton, 0, SPtr<Instances::fl_display::DisplayObject> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::SimpleButton* obj = static_cast<Instances::fl_display::SimpleButton*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::DisplayObject> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_46)(args.r);
}
}   // namespace f4m_142231af0

// @f4 0x142231e80
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,12,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo> >::Func   as3_marshalling.h:2626
namespace f4m_142231e90 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class LoaderInfo : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::DisplayObject::*AS3_ThunkFunc0_Method_48)(SPtr<Instances::fl_display::LoaderInfo>& result);

// src: PC_PDB_2019 0x142231e90
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 12, SPtr<Instances::fl_display::LoaderInfo> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::LoaderInfo> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_48)(args.r);
}
}   // namespace f4m_142231e90

// @f4 0x142232170
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::Func   as3_marshalling.h:2636
namespace f4m_142232180 {
// Scaleform GFx AS3 method thunk: coerces the first argument to an object of the parameter's class and,
// unless that raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Converted arguments of a one-argument native method that writes its result value directly.
template <class T, const TypeInfo& TI>
struct UnboxArgV1Object
{
    UnboxArgV1Object(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
        {
            Value v;
            Impl::CoerceInternal(vm, TI, v, argv[0]);
            a0 = static_cast<T*>(v.GetObject());
        }
    }

    VM& _vm;
    Value& Result;
    T* a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Object
{
};
}}

namespace Instances { namespace fl_display { 
class SimpleButton : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo AS3_fl_display_DisplayObjectTI;
extern void (Instances::fl_display::SimpleButton::*AS3_ThunkFunc1_Method_20)(Value& result, Instances::fl_display::DisplayObject* a0);

// src: PC_PDB_2019 0x142232180
template <>
void ThunkFunc1<Instances::fl_display::SimpleButton, 1, const Value, Instances::fl_display::DisplayObject*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::SimpleButton* obj = static_cast<Instances::fl_display::SimpleButton*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_display::DisplayObject, AS3_fl_display_DisplayObjectTI> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_20)(args.Result, args.a0);
}
}   // namespace f4m_142232180

// @f4 0x142232240
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,54,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,Scaleform::GFx::AS3::Instance   as3_marshalling.h:2636
namespace f4m_142232250 {
struct AS3Value_142232250;
struct AS3Obj_142232250;

extern "C" {
void AS3_Value_ReleaseWeakRef(AS3Value_142232250* v);
void AS3_Value_ReleaseInternal(AS3Value_142232250* v);
void AS3_Impl_CoerceInternal(void* vm, const void* typeInfo, AS3Value_142232250* outVal, const AS3Value_142232250* srcVal);
void AS3_Value_AssignUnsafe(AS3Value_142232250* val, AS3Obj_142232250* obj);
void AS3_RefCountBaseGC_ReleaseInternal(const AS3Obj_142232250* obj);
extern uint8_t AS3_fl_display_DisplayObjectTI;
}

struct AS3Obj_142232250 {
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            AS3_RefCountBaseGC_ReleaseInternal(this);
        }
    }
};

struct SPtr_142232250 {
    AS3Obj_142232250* pObject;

    SPtr_142232250() : pObject(0) {}
    SPtr_142232250(const SPtr_142232250& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr_142232250() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<AS3Obj_142232250*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct AS3Value_142232250 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_142232250() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    ~AS3Value_142232250();
};

AS3Value_142232250::~AS3Value_142232250() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_142232250 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_142232250 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_142232250 {
    void (*fn)(void*, SPtr_142232250&, AS3Obj_142232250*);
    int32_t adj;
};

extern "C" MemberFnPtr_142232250 AS3_ThunkFunc1_Method_21;

static inline void AssignSPtr_142232250(AS3Value_142232250* result, SPtr_142232250 p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

struct UnboxArgV0_142232250 {
    VM_142232250* vm;
    AS3Value_142232250* result;
    SPtr_142232250 arg;

    UnboxArgV0_142232250(VM_142232250& v, AS3Value_142232250& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_142232250() {
        if (!vm->ExceptionThrown) {
            AS3Value_142232250* r = result;
            AssignSPtr_142232250(r, arg);
        }
    }
};

struct UnboxArgV1_142232250 : public UnboxArgV0_142232250 {
    AS3Obj_142232250* v1;

    UnboxArgV1_142232250(VM_142232250& vm, AS3Value_142232250& r, uint32_t argc, const AS3Value_142232250* argv)
        : UnboxArgV0_142232250(vm, r), v1(0) {
        if (argc > 0) {
            AS3Value_142232250 conv;
            AS3_Impl_CoerceInternal(&vm, &AS3_fl_display_DisplayObjectTI, &conv, &argv[0]);
            v1 = reinterpret_cast<AS3Obj_142232250*>(conv.ValLo);
        }
    }
};

// src: PC_PDB_2019 0x142232250
void AS3_ThunkFunc1_Func_8(
    const void*,
    VM_142232250& vm,
    const ThunkInfo_142232250& ti,
    AS3Value_142232250& result,
    uint32_t argc,
    const AS3Value_142232250* argv
) {
    void* obj = ti.obj;
    UnboxArgV1_142232250 args(vm, result, argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_21.adj;
        AS3_ThunkFunc1_Method_21.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_142232250

// @f4 0x142232380
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,13,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> >::Func   as3_marshalling.h:2626
namespace f4m_142232390 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Instances::fl::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::DisplayObject::*AS3_ThunkFunc0_Method_52)(SPtr<Instances::fl_display::DisplayObject>& result);

// src: PC_PDB_2019 0x142232390
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 13, SPtr<Instances::fl_display::DisplayObject> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::DisplayObject> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_52)(args.r);
}
}   // namespace f4m_142232390

// @f4 0x142232430
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,6,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> >::Func   as3_marshalling.h:2626
namespace f4m_142232440 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class LoaderInfo : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::LoaderInfo::*AS3_ThunkFunc0_Method_53)(SPtr<Instances::fl::Object>& result);

// src: PC_PDB_2019 0x142232440
template <>
void ThunkFunc0<Instances::fl_display::LoaderInfo, 6, SPtr<Instances::fl::Object> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::LoaderInfo* obj = static_cast<Instances::fl_display::LoaderInfo*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl::Object> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_53)(args.r);
}
}   // namespace f4m_142232440

// @f4 0x142232a80
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,55,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,Scaleform::GFx::AS3::Instance   as3_marshalling.h:2636
namespace f4m_142232a90 {
struct AS3Value_142232a90;
struct AS3Obj_142232a90;

extern "C" {
void AS3_Value_ReleaseWeakRef(AS3Value_142232a90* v);
void AS3_Value_ReleaseInternal(AS3Value_142232a90* v);
void AS3_Impl_CoerceInternal(void* vm, const void* typeInfo, AS3Value_142232a90* outVal, const AS3Value_142232a90* srcVal);
void AS3_Value_AssignUnsafe(AS3Value_142232a90* val, AS3Obj_142232a90* obj);
void AS3_RefCountBaseGC_ReleaseInternal(const AS3Obj_142232a90* obj);
extern uint8_t AS3_fl_display_DisplayObjectTI;
}

struct AS3Obj_142232a90 {
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            AS3_RefCountBaseGC_ReleaseInternal(this);
        }
    }
};

struct SPtr_142232a90 {
    AS3Obj_142232a90* pObject;

    SPtr_142232a90() : pObject(0) {}
    SPtr_142232a90(const SPtr_142232a90& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr_142232a90() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<AS3Obj_142232a90*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct AS3Value_142232a90 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_142232a90() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    ~AS3Value_142232a90();
};

AS3Value_142232a90::~AS3Value_142232a90() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_142232a90 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_142232a90 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_142232a90 {
    void (*fn)(void*, SPtr_142232a90&, AS3Obj_142232a90*);
    int32_t adj;
};

extern "C" MemberFnPtr_142232a90 AS3_ThunkFunc1_Method_22;

static inline void AssignSPtr_142232a90(AS3Value_142232a90* result, SPtr_142232a90 p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

struct UnboxArgV0_142232a90 {
    VM_142232a90* vm;
    AS3Value_142232a90* result;
    SPtr_142232a90 arg;

    UnboxArgV0_142232a90(VM_142232a90& v, AS3Value_142232a90& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_142232a90() {
        if (!vm->ExceptionThrown) {
            AS3Value_142232a90* r = result;
            AssignSPtr_142232a90(r, arg);
        }
    }
};

struct UnboxArgV1_142232a90 : public UnboxArgV0_142232a90 {
    AS3Obj_142232a90* v1;

    UnboxArgV1_142232a90(VM_142232a90& vm, AS3Value_142232a90& r, uint32_t argc, const AS3Value_142232a90* argv)
        : UnboxArgV0_142232a90(vm, r), v1(0) {
        if (argc > 0) {
            AS3Value_142232a90 conv;
            AS3_Impl_CoerceInternal(&vm, &AS3_fl_display_DisplayObjectTI, &conv, &argv[0]);
            v1 = reinterpret_cast<AS3Obj_142232a90*>(conv.ValLo);
        }
    }
};

// src: PC_PDB_2019 0x142232a90
void AS3_ThunkFunc1_Func_9(
    const void*,
    VM_142232a90& vm,
    const ThunkInfo_142232a90& ti,
    AS3Value_142232a90& result,
    uint32_t argc,
    const AS3Value_142232a90* argv
) {
    void* obj = ti.obj;
    UnboxArgV1_142232a90 args(vm, result, argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_22.adj;
        AS3_ThunkFunc1_Method_22.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_142232a90

// @f4 0x142232bc0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,14,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::Func   as3_marshalling.h:2636
namespace f4m_142232bd0 {
// src: PC_PDB_2019 0x142232bd0
// Scaleform AS3 thunk for DisplayObject method 14 (one DisplayObject argument, result written straight into the result value):
// coerces the argument to a DisplayObject (null when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;
class VM;
struct TypeInfo;

class Value
{
public:
    enum
    {
        kKindMask = 0x1f,
        kWeakRef = 0x200
    };

    Value() : Flags(0), pBonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    enum KindType
    {
        kUndefined = 0
    };

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Object* GetObject() const { return pObj; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();   // drops the reference of a counted value

public:
    uint32_t Flags;
    uint32_t pad04;
    void* pBonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Impl
{
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

namespace Instances
{
namespace fl_display
{
class __multiple_inheritance DisplayObject;
}
}
namespace Instances
{
namespace fl_display
{
class DisplayObject;
}
}

extern const TypeInfo AS3_fl_display_DisplayObjectTI;   // the DisplayObject class's type info

typedef void (Instances::fl_display::DisplayObject::*DisplayObjectMethod142232bd0)(const Value& result,
                                                             Instances::fl_display::DisplayObject* a0);
extern DisplayObjectMethod142232bd0 AS3_ThunkFunc1_Method_23;   // the thunk's method pointer (code, this adjustment)

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class T>
inline void ReadArgObject(VM& vm, const TypeInfo& ti, const Value& arg, T*& result)
{
    Value coerced;
    Impl::CoerceInternal(vm, ti, coerced, arg);
    result = reinterpret_cast<T*>(coerced.GetObject());
}

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            ReadArgObject(avm, AS3_fl_display_DisplayObjectTI, argv[0], a0);
    }

    A0 a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_display::DisplayObject, 14, const Value, Instances::fl_display::DisplayObject*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* self = reinterpret_cast<Instances::fl_display::DisplayObject*>(obj.GetObject());
    UnboxArgV1<const Value, Instances::fl_display::DisplayObject*> args(
        vm, result, argc, argv, DefArgs1<Instances::fl_display::DisplayObject*>(0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc1_Method_23)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_142232bd0

// @f4 0x142232d60
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,7,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Func   as3_marshalling.h:2636
namespace f4m_142232d70 {
struct AS3Value_142232d70;

extern "C" {
void AS3_Value_AddRefWeakRef(const AS3Value_142232d70* v);
void AS3_Value_AddRefInternal(const AS3Value_142232d70* v);
void AS3_Value_ReleaseWeakRef(AS3Value_142232d70* v);
void AS3_Value_ReleaseInternal(AS3Value_142232d70* v);
const AS3Value_142232d70& AS3_Value_GetUndefined();
}

struct VU_142232d70 {
    uint64_t lo;
    uint64_t hi;
};

struct AS3Value_142232d70 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_142232d70 value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    AS3Value_142232d70(const AS3Value_142232d70& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                AS3_Value_AddRefWeakRef(&other);
            } else {
                AS3_Value_AddRefInternal(&other);
            }
        }
    }
    ~AS3Value_142232d70();
};

AS3Value_142232d70::~AS3Value_142232d70() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_142232d70 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_142232d70 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_142232d70 {
    void (*fn)(void*, AS3Value_142232d70&, const AS3Value_142232d70&);
    int32_t adj;
};

extern "C" MemberFnPtr_142232d70 AS3_ThunkFunc1_Method_24;

static inline AS3Value_142232d70 GetDef_142232d70() {
    return AS3_Value_GetUndefined();
}

static inline const AS3Value_142232d70& PassRef_142232d70(const AS3Value_142232d70& v) {
    return v;
}

struct UnboxArgV0_142232d70 {
    VM_142232d70* vm;
    AS3Value_142232d70* result;

    UnboxArgV0_142232d70(VM_142232d70& v, AS3Value_142232d70& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_142232d70 : public UnboxArgV0_142232d70 {
    const AS3Value_142232d70* v1;

    UnboxArgV1_142232d70(VM_142232d70& vm, AS3Value_142232d70& r, uint32_t argc, const AS3Value_142232d70* argv, const AS3Value_142232d70& def)
        : UnboxArgV0_142232d70(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x142232d70
void AS3_ThunkFunc1_Func_10(
    const void*,
    VM_142232d70& vm,
    const ThunkInfo_142232d70& ti,
    AS3Value_142232d70& result,
    uint32_t argc,
    const AS3Value_142232d70* argv
) {
    void* obj = ti.obj;
    AS3Value_142232d70 defVal(PassRef_142232d70(GetDef_142232d70()));
    UnboxArgV1_142232d70 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_24.adj;
        AS3_ThunkFunc1_Method_24.fn(self, *args.result, *args.v1);
    }
}
}   // namespace f4m_142232d70

// @f4 0x142233020
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Sprite,10,Scaleform::GFx::AS3::Value const ,bool,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::Func   as3_marshalling.h:2653
namespace f4m_142233030 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo { uint64_t qUnused; };
struct TypeInfo { uint64_t qUnused; };

class Value;

extern "C" {
    void AS3_Value_ReleaseInternal(Value* self);
    extern const TypeInfo AS3_fl_geom_RectangleTI;
}

class Value {
private:
    void ReleaseWeakRef();

public:
    uint32_t Flags;
    uint32_t Reserved;
    uint64_t Bonus;
    void* pObj;
    uint64_t Extra;

    Value() : Flags(0), Bonus(0) {}
    ~Value() {
        uint32_t f = Flags;
        if (static_cast<int>(f & 0x1fu) > 9) {
            if (static_cast<uint8_t>(f >> 9) & 1u) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool Convert2Boolean() const;
};

class VM {
public:
    uint64_t qState[21];
    uint8_t bException;

    bool IsException() const { return bException != 0; }
};

namespace Impl {
    void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

namespace Instances {
namespace fl_geom {
    class Rectangle { uint64_t qFields; };
}
namespace fl_display {
    class BaseA { uint64_t qA; };
    class BaseB { uint64_t qB; };
    class Sprite : public BaseA, public BaseB {};
}
}

typedef void (Instances::fl_display::Sprite::*SpriteMethod)(Value&, bool, Instances::fl_geom::Rectangle*);

extern "C" {
    extern SpriteMethod AS3_ThunkFunc2_Method_2;
}

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;

    UnboxResult(VM& v, Value& r) : vm(v), result(r) {}
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    bool a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv)
        : UnboxResult<R>(v, r), a1(false) {
        if (argc > 0) {
            a1 = argv[0].Convert2Boolean();
        }
    }
};

template <class R, class A1, class A2>
struct UnboxArgV2 : public UnboxArgV1<R, A1> {
    A2 a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv)
        : UnboxArgV1<R, A1>(v, r, argc, argv), a2(0) {
        if (!v.IsException() && argc > 1) {
            Value tmp;
            Impl::CoerceInternal(v, AS3_fl_geom_RectangleTI, tmp, argv[1]);
            a2 = static_cast<A2>(tmp.pObj);
        }
    }
};

template <class T, int N, class R, class A1, class A2>
struct ThunkFunc2 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x142233030
template <class T, int N, class R, class A1, class A2>
void ThunkFunc2<T, N, R, A1, A2>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv) {
    T* pThis = static_cast<T*>(obj.pObj);
    bool a1 = false;
    if (argc > 0) {
        a1 = argv[0].Convert2Boolean();
    }
    A2 a2 = 0;
    if (!vm.IsException() && argc > 1) {
        Value tmp;
        Impl::CoerceInternal(vm, AS3_fl_geom_RectangleTI, tmp, argv[1]);
        a2 = static_cast<A2>(tmp.pObj);
    }
    if (!vm.IsException()) {
        (pThis->*AS3_ThunkFunc2_Method_2)(result, a1, a2);
    }
}

template void ThunkFunc2<Instances::fl_display::Sprite, 10, const Value, bool, Instances::fl_geom::Rectangle*>::Func(
    const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142233030

// @f4 0x142233250
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,12,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *,unsigned long>::Func   as3_marshalling.h:2653
namespace f4m_142233260 {
// src: PC_PDB_2019 0x142233260
// Scaleform AS3 thunk for BitmapData method 12 (a Rectangle and a uint argument, result written straight into the
// result value): coerces the first argument to a Rectangle (null when missing), converts the second (0 when
// missing, skipped after an exception), then, unless the VM is handling an exception, calls the method through the
// thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;
class VM;
struct TypeInfo;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    enum
    {
        kKindMask = 0x1f
    };

    enum KindType
    {
        kUndefined = 0
    };

    Value() : Flags(0), pBonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Object* GetObject() const { return pObj; }
    CheckResult Convert2UInt32(unsigned long& result) const;

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();   // drops the reference of a counted value

public:
    uint32_t Flags;
    uint32_t pad04;
    void* pBonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Impl
{
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

namespace Instances
{
namespace fl_display
{
class __multiple_inheritance BitmapData;
}
namespace fl_geom
{
class Rectangle;
}
}

extern const TypeInfo AS3_fl_geom_RectangleTI;   // the Rectangle class's type info

typedef void (Instances::fl_display::BitmapData::*BitmapDataMethod142233260)(const Value& result,
                                                                             Instances::fl_geom::Rectangle* a0,
                                                                             unsigned long a1);
extern BitmapDataMethod142233260 AS3_ThunkFunc2_Method_3;   // the thunk's method pointer (code, this adjustment)

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
};

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class T>
inline void ReadArgObject(VM& vm, const TypeInfo& ti, const Value& arg, T*& result)
{
    Value coerced;
    Impl::CoerceInternal(vm, ti, coerced, arg);
    result = reinterpret_cast<T*>(coerced.GetObject());
}

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            ReadArgObject(avm, AS3_fl_geom_RectangleTI, argv[0], a0);
    }

    A0 a0;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV1<R, A0>
{
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs2<A0, A1>& da)
        : UnboxArgV1<R, A0>(avm, aresult, argc, argv, da), a1(da.d1)
    {
        if (!avm.IsException() && argc > 1)
            argv[1].Convert2UInt32(a1);
    }

    A1 a1;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc2<Instances::fl_display::BitmapData, 12, const Value, Instances::fl_geom::Rectangle*,
                unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                                     const Value* argv)
{
    Instances::fl_display::BitmapData* self = reinterpret_cast<Instances::fl_display::BitmapData*>(obj.GetObject());
    UnboxArgV2<const Value, Instances::fl_geom::Rectangle*, unsigned long> args(
        vm, result, argc, argv, DefArgs2<Instances::fl_geom::Rectangle*, unsigned long>(0, 0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc2_Method_3)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_142233260

// @f4 0x142233440
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,56,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>,Scaleform::GFx::AS3::Instances::f   as3_marshalling.h:2636
namespace f4m_142233450 {
struct AS3Value_142233450;
struct AS3Obj_142233450;

extern "C" {
void AS3_Value_ReleaseWeakRef(AS3Value_142233450* v);
void AS3_Value_ReleaseInternal(AS3Value_142233450* v);
void AS3_Impl_CoerceInternal(void* vm, const void* typeInfo, AS3Value_142233450* outVal, const AS3Value_142233450* srcVal);
void AS3_Value_AssignUnsafe(AS3Value_142233450* val, AS3Obj_142233450* obj);
void AS3_RefCountBaseGC_ReleaseInternal(const AS3Obj_142233450* obj);
extern uint8_t AS3_fl_geom_PointTI;
}

struct AS3Obj_142233450 {
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            AS3_RefCountBaseGC_ReleaseInternal(this);
        }
    }
};

struct SPtr_142233450 {
    AS3Obj_142233450* pObject;

    SPtr_142233450() : pObject(0) {}
    SPtr_142233450(const SPtr_142233450& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr_142233450() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<AS3Obj_142233450*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct AS3Value_142233450 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_142233450() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    ~AS3Value_142233450();
};

AS3Value_142233450::~AS3Value_142233450() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_142233450 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_142233450 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_142233450 {
    void (*fn)(void*, SPtr_142233450&, AS3Obj_142233450*);
    int32_t adj;
};

extern "C" MemberFnPtr_142233450 AS3_ThunkFunc1_Method_25;

static inline void AssignSPtr_142233450(AS3Value_142233450* result, SPtr_142233450 p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

struct UnboxArgV0_142233450 {
    VM_142233450* vm;
    AS3Value_142233450* result;
    SPtr_142233450 arg;

    UnboxArgV0_142233450(VM_142233450& v, AS3Value_142233450& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_142233450() {
        if (!vm->ExceptionThrown) {
            AS3Value_142233450* r = result;
            AssignSPtr_142233450(r, arg);
        }
    }
};

struct UnboxArgV1_142233450 : public UnboxArgV0_142233450 {
    AS3Obj_142233450* v1;

    UnboxArgV1_142233450(VM_142233450& vm, AS3Value_142233450& r, uint32_t argc, const AS3Value_142233450* argv)
        : UnboxArgV0_142233450(vm, r), v1(0) {
        if (argc > 0) {
            AS3Value_142233450 conv;
            AS3_Impl_CoerceInternal(&vm, &AS3_fl_geom_PointTI, &conv, &argv[0]);
            v1 = reinterpret_cast<AS3Obj_142233450*>(conv.ValLo);
        }
    }
};

// src: PC_PDB_2019 0x142233450
void AS3_ThunkFunc1_Func_11(
    const void*,
    VM_142233450& vm,
    const ThunkInfo_142233450& ti,
    AS3Value_142233450& result,
    uint32_t argc,
    const AS3Value_142233450* argv
) {
    void* obj = ti.obj;
    UnboxArgV1_142233450 args(vm, result, argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_25.adj;
        AS3_ThunkFunc1_Method_25.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_142233450

// @f4 0x1422335f0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,8,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> >::Func   as3_marshalling.h:2626
namespace f4m_142233600 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class LoaderInfo : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::LoaderInfo::*AS3_ThunkFunc0_Method_57)(SPtr<Instances::fl_display::DisplayObject>& result);

// src: PC_PDB_2019 0x142233600
template <>
void ThunkFunc0<Instances::fl_display::LoaderInfo, 8, SPtr<Instances::fl_display::DisplayObject> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::LoaderInfo* obj = static_cast<Instances::fl_display::LoaderInfo*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::DisplayObject> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_57)(args.r);
}
}   // namespace f4m_142233600

// @f4 0x1422337b0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,4,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> >::Func   as3_marshalling.h:2626
namespace f4m_1422337c0 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { ++RefCount; RefCount &= 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
public:
    uint32_t RefCount;   // 20
};
class Object : public RefCountBaseGC<328> {
};
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    T* GetPtr() const { return pObject; }
    T* pObject;
};
class Value {
public:
    void AS3_Value_AssignUnsafe(Object* v);   // AssignUnsafe
    template <class U> void Assign(SPtr<U> v) { AS3_Value_AssignUnsafe(v.GetPtr()); }
    Object* GetObject() const { return pObj; }
    uint32_t Flags;
    void* Bonus;
    Object* pObj;
    void* pad18;
};
class VM {
public:
    bool IsException() const { return HandleException; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    bool HandleException;   // a8
};
namespace Instances { namespace fl_display { class DisplayObject : public Object {}; class SimpleButton; } }
struct ThunkInfo;
template <class T, int N, class R> struct ThunkFunc0 { static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv); };

template <class T>
class UnboxArgV0 {
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result) {}
    ~UnboxArgV0() {
        if (!vm.IsException()) {
            Value& rResult = result;
            rResult.Assign(r);
        }
    }
    template <class U> void Assign(SPtr<U> v) { result.AS3_Value_AssignUnsafe(v.GetPtr()); }
    VM& vm;          // 00
    Value& result;   // 08
    T r;             // 10
};
}}}

using namespace Scaleform::GFx::AS3;
typedef SPtr<Instances::fl_display::DisplayObject> DOPtr;

// The bound method (Instances::fl_display::SimpleButton::*)(SPtr<DisplayObject>& result) is stored as a
// 16-byte multiple-inheritance member pointer: code address + this adjustment.
extern "C" void (*AS3_ThunkFunc0_Method_58)(void* self, DOPtr& result);
extern "C" int DAT_1465806b8;

// src: PC_PDB_2019 0x1422337c0
template <>
void ThunkFunc0<Instances::fl_display::SimpleButton, 4, DOPtr>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned, const Value*) {
    UnboxArgV0<DOPtr> args(vm, result);
    AS3_ThunkFunc0_Method_58(reinterpret_cast<char*>(_this.GetObject()) + DAT_1465806b8, args.r);
}
}   // namespace f4m_1422337c0

// @f4 0x142233a60
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,57,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D>,Scaleform::GFx::AS3::Instances   as3_marshalling.h:2636
namespace f4m_142233a70 {
struct AS3Value_142233a70;
struct AS3Obj_142233a70;

extern "C" {
void AS3_Value_ReleaseWeakRef(AS3Value_142233a70* v);
void AS3_Value_ReleaseInternal(AS3Value_142233a70* v);
void AS3_Impl_CoerceInternal(void* vm, const void* typeInfo, AS3Value_142233a70* outVal, const AS3Value_142233a70* srcVal);
void AS3_Value_AssignUnsafe(AS3Value_142233a70* val, AS3Obj_142233a70* obj);
void AS3_RefCountBaseGC_ReleaseInternal(const AS3Obj_142233a70* obj);
extern uint8_t AS3_fl_geom_PointTI;
}

struct AS3Obj_142233a70 {
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            AS3_RefCountBaseGC_ReleaseInternal(this);
        }
    }
};

struct SPtr_142233a70 {
    AS3Obj_142233a70* pObject;

    SPtr_142233a70() : pObject(0) {}
    SPtr_142233a70(const SPtr_142233a70& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr_142233a70() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<AS3Obj_142233a70*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct AS3Value_142233a70 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_142233a70() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    ~AS3Value_142233a70();
};

AS3Value_142233a70::~AS3Value_142233a70() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_142233a70 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_142233a70 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_142233a70 {
    void (*fn)(void*, SPtr_142233a70&, AS3Obj_142233a70*);
    int32_t adj;
};

extern "C" MemberFnPtr_142233a70 AS3_ThunkFunc1_Method_27;

static inline void AssignSPtr_142233a70(AS3Value_142233a70* result, SPtr_142233a70 p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

struct UnboxArgV0_142233a70 {
    VM_142233a70* vm;
    AS3Value_142233a70* result;
    SPtr_142233a70 arg;

    UnboxArgV0_142233a70(VM_142233a70& v, AS3Value_142233a70& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_142233a70() {
        if (!vm->ExceptionThrown) {
            AS3Value_142233a70* r = result;
            AssignSPtr_142233a70(r, arg);
        }
    }
};

struct UnboxArgV1_142233a70 : public UnboxArgV0_142233a70 {
    AS3Obj_142233a70* v1;

    UnboxArgV1_142233a70(VM_142233a70& vm, AS3Value_142233a70& r, uint32_t argc, const AS3Value_142233a70* argv)
        : UnboxArgV0_142233a70(vm, r), v1(0) {
        if (argc > 0) {
            AS3Value_142233a70 conv;
            AS3_Impl_CoerceInternal(&vm, &AS3_fl_geom_PointTI, &conv, &argv[0]);
            v1 = reinterpret_cast<AS3Obj_142233a70*>(conv.ValLo);
        }
    }
};

// src: PC_PDB_2019 0x142233a70
void AS3_ThunkFunc1_Func_12(
    const void*,
    VM_142233a70& vm,
    const ThunkInfo_142233a70& ti,
    AS3Value_142233a70& result,
    uint32_t argc,
    const AS3Value_142233a70* argv
) {
    void* obj = ti.obj;
    UnboxArgV1_142233a70 args(vm, result, argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_27.adj;
        AS3_ThunkFunc1_Method_27.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_142233a70

// @f4 0x142233d00
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,13,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array>,Scaleform::GFx::AS3::Instance   as3_marshalling.h:2636
namespace f4m_142233d10 {
struct AS3Value_142233d10;
struct AS3Obj_142233d10;

extern "C" {
void AS3_Value_ReleaseWeakRef(AS3Value_142233d10* v);
void AS3_Value_ReleaseInternal(AS3Value_142233d10* v);
void AS3_Impl_CoerceInternal(void* vm, const void* typeInfo, AS3Value_142233d10* outVal, const AS3Value_142233d10* srcVal);
void AS3_Value_AssignUnsafe(AS3Value_142233d10* val, AS3Obj_142233d10* obj);
void AS3_RefCountBaseGC_ReleaseInternal(const AS3Obj_142233d10* obj);
extern uint8_t AS3_fl_geom_PointTI;
}

struct AS3Obj_142233d10 {
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            AS3_RefCountBaseGC_ReleaseInternal(this);
        }
    }
};

struct SPtr_142233d10 {
    AS3Obj_142233d10* pObject;

    SPtr_142233d10() : pObject(0) {}
    SPtr_142233d10(const SPtr_142233d10& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr_142233d10() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<AS3Obj_142233d10*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct AS3Value_142233d10 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_142233d10() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    ~AS3Value_142233d10();
};

AS3Value_142233d10::~AS3Value_142233d10() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_142233d10 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_142233d10 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_142233d10 {
    void (*fn)(void*, SPtr_142233d10&, AS3Obj_142233d10*);
    int32_t adj;
};

extern "C" MemberFnPtr_142233d10 AS3_ThunkFunc1_Method_28;

static inline void AssignSPtr_142233d10(AS3Value_142233d10* result, SPtr_142233d10 p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

struct UnboxArgV0_142233d10 {
    VM_142233d10* vm;
    AS3Value_142233d10* result;
    SPtr_142233d10 arg;

    UnboxArgV0_142233d10(VM_142233d10& v, AS3Value_142233d10& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_142233d10() {
        if (!vm->ExceptionThrown) {
            AS3Value_142233d10* r = result;
            AssignSPtr_142233d10(r, arg);
        }
    }
};

struct UnboxArgV1_142233d10 : public UnboxArgV0_142233d10 {
    AS3Obj_142233d10* v1;

    UnboxArgV1_142233d10(VM_142233d10& vm, AS3Value_142233d10& r, uint32_t argc, const AS3Value_142233d10* argv)
        : UnboxArgV0_142233d10(vm, r), v1(0) {
        if (argc > 0) {
            AS3Value_142233d10 conv;
            AS3_Impl_CoerceInternal(&vm, &AS3_fl_geom_PointTI, &conv, &argv[0]);
            v1 = reinterpret_cast<AS3Obj_142233d10*>(conv.ValLo);
        }
    }
};

// src: PC_PDB_2019 0x142233d10
void AS3_ThunkFunc1_Func_13(
    const void*,
    VM_142233d10& vm,
    const ThunkInfo_142233d10& ti,
    AS3Value_142233d10& result,
    uint32_t argc,
    const AS3Value_142233d10* argv
) {
    void* obj = ti.obj;
    UnboxArgV1_142233d10 args(vm, result, argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_28.adj;
        AS3_ThunkFunc1_Method_28.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_142233d10

// @f4 0x142233e40
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,5,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::Func   as3_marshalling.h:2636
namespace f4m_142233e50 {
// Scaleform GFx AS3 method thunk: coerces the first argument to an object of the parameter's class and,
// unless that raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Converted arguments of a one-argument native method that writes its result value directly.
template <class T, const TypeInfo& TI>
struct UnboxArgV1Object
{
    UnboxArgV1Object(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
        {
            Value v;
            Impl::CoerceInternal(vm, TI, v, argv[0]);
            a0 = static_cast<T*>(v.GetObject());
        }
    }

    VM& _vm;
    Value& Result;
    T* a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Object
{
};
}}

namespace Instances { namespace fl_display { 
class SimpleButton : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo AS3_fl_display_DisplayObjectTI;
extern void (Instances::fl_display::SimpleButton::*AS3_ThunkFunc1_Method_29)(Value& result, Instances::fl_display::DisplayObject* a0);

// src: PC_PDB_2019 0x142233e50
template <>
void ThunkFunc1<Instances::fl_display::SimpleButton, 5, const Value, Instances::fl_display::DisplayObject*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::SimpleButton* obj = static_cast<Instances::fl_display::SimpleButton*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_display::DisplayObject, AS3_fl_display_DisplayObjectTI> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_29)(args.Result, args.a0);
}
}   // namespace f4m_142233e50

// @f4 0x142233fe0
// Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_display::Sprite,12,Scaleform::GFx::AS3::Value const ,long,bool,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::Func   as3_marshalling.h:2671
namespace f4m_142233ff0 {
struct CheckResult_142233ff0 { bool result; };
struct Value_142233ff0;
struct VM_142233ff0;

extern CheckResult_142233ff0* AS3_Value_Convert2Int32(const Value_142233ff0* val, CheckResult_142233ff0* cr, int32_t& out);
extern bool AS3_Value_Convert2Boolean(const Value_142233ff0* val);
extern void AS3_Impl_CoerceInternal(VM_142233ff0* vm, const void* ti, Value_142233ff0* dst, const Value_142233ff0* src);
extern void AS3_Value_ReleaseWeakRef(Value_142233ff0* val);
extern void AS3_Value_ReleaseInternal(Value_142233ff0* val);

extern uint8_t AS3_fl_geom_RectangleTI[];

struct VU_142233ff0 {
    union {
        void* p1;
        struct { void* a; void* b; } vptr;
    };
};

struct Value_142233ff0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_142233ff0 value;

    __forceinline Value_142233ff0() : flags(0), bonus(0) {}
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline ~Value_142233ff0() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                AS3_Value_ReleaseWeakRef(this);
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

struct VM_142233ff0 { uint8_t unk00[0xA8]; bool handleException; };
struct BaseA_142233ff0 { uint64_t a; };
struct BaseB_142233ff0 { uint64_t b; };
struct Target_142233ff0 : BaseA_142233ff0, BaseB_142233ff0 {};
typedef void (Target_142233ff0::*MethodPtr_142233ff0)(Value_142233ff0&, int32_t, bool, void*);
extern MethodPtr_142233ff0 AS3_ThunkFunc3_Method_2;

struct UnboxBase_142233ff0 {
    VM_142233ff0* vm; Value_142233ff0* result;
    __forceinline UnboxBase_142233ff0(VM_142233ff0& v, Value_142233ff0& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1_142233ff0 : UnboxBase_142233ff0 {
    int32_t a1;
    __forceinline UnboxArgV1_142233ff0(VM_142233ff0& v, Value_142233ff0& res, uint32_t argc, const Value_142233ff0* argv, int32_t d1) : UnboxBase_142233ff0(v, res), a1(d1) {
        if (argc > 0) { CheckResult_142233ff0 cr; AS3_Value_Convert2Int32(&argv[0], &cr, a1); }
    }
};
struct UnboxArgV2_142233ff0 : UnboxArgV1_142233ff0 {
    bool a2;
    __forceinline UnboxArgV2_142233ff0(VM_142233ff0& v, Value_142233ff0& res, uint32_t argc, const Value_142233ff0* argv, int32_t d1, bool d2) : UnboxArgV1_142233ff0(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) { a2 = AS3_Value_Convert2Boolean(&argv[1]); }
    }
};
struct UnboxArgV3_142233ff0 : UnboxArgV2_142233ff0 {
    void* a3;
    __forceinline UnboxArgV3_142233ff0(VM_142233ff0& v, Value_142233ff0& res, uint32_t argc, const Value_142233ff0* argv, int32_t d1, bool d2, void* d3) : UnboxArgV2_142233ff0(v, res, argc, argv, d1, d2), a3(d3) {
        if (!v.handleException && argc > 2) { Value_142233ff0 tmp; AS3_Impl_CoerceInternal(&v, AS3_fl_geom_RectangleTI, &tmp, &argv[2]); a3 = tmp.value.p1; }
    }
};
struct ThunkInfo_142233ff0 {};
struct ThunkFunc3_142233ff0 {
    static void Func(const ThunkInfo_142233ff0& ti, VM_142233ff0& vm, const Value_142233ff0& _this, Value_142233ff0& result, uint32_t argc, const Value_142233ff0* argv);
};
// src: PC_PDB_2019 0x142233ff0
void ThunkFunc3_142233ff0::Func(const ThunkInfo_142233ff0& ti, VM_142233ff0& vm, const Value_142233ff0& _this, Value_142233ff0& result, uint32_t argc, const Value_142233ff0* argv) {
    Target_142233ff0* obj = (Target_142233ff0*)_this.value.p1;
    UnboxArgV3_142233ff0 args(vm, result, argc, argv, 0, false, 0);
    if (!vm.handleException) { (obj->*AS3_ThunkFunc3_Method_2)(*args.result, args.a1, args.a2, args.a3); }
}
}   // namespace f4m_142233ff0

// @f4 0x142234350
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,14,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,Scaleform::GFx::AS3::Instances::   as3_marshalling.h:2653
namespace f4m_142234360 {
extern void (*AS3_ThunkFunc2_Method_4)(void* self, void* out, void* a0, void* a1);
extern int DAT_14657fa18;

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
class RefCountBaseGC
{
    template <class T> friend class SPtr;
    void ReleaseInternal() const throw();
    char pad[0x20];
public:
    uint32_t RefCount;
};

template <class T>
class SPtr
{
public:
    SPtr() throw() : pObject(0) {}
    SPtr(const SPtr& o) throw() : pObject(o.pObject)
    {
        if (pObject)
        {
            pObject->RefCount = pObject->RefCount + 1;
            pObject->RefCount &= 0x8FBFFFFF;
        }
    }
    ~SPtr() throw()
    {
        T* p = pObject;
        if (p && !((uintptr_t)p & 1) && (p->RefCount & 0x3FFFFF))
        {
            p->RefCount = p->RefCount - 1;
            p->ReleaseInternal();
        }
    }
    T* pObject;
};

namespace Instances {
namespace fl_geom {
class Rectangle : public RefCountBaseGC<328>
{
};
}
namespace fl_display {
class BitmapData
{
};
}
namespace fl_filters {
class BitmapFilter
{
};
}
}

struct ThunkInfo
{
    char data[0x30];
};

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
};

class Value
{
public:
    void AS3_Value_AssignUnsafe(Instances::fl_geom::Rectangle* apObj) throw();
    uint32_t Flags;
    char pad[4];
    void* Bonus;
    void* object;
    char pad2[8];
};

template <class A, class B> struct DefArgs2
{
    A _0;
    B _1;
};

template <class T0, class T1, class T2>
class UnboxArgV2
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    VM* vm;
    Value* result;
    T0 r;
    T1 a0;
    T2 a1;
};

template <class Obj, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args);
};

}
}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142234360
template <>
void ThunkFunc2<Instances::fl_display::BitmapData, 14, SPtr<Instances::fl_geom::Rectangle>, Instances::fl_geom::Rectangle*, Instances::fl_filters::BitmapFilter*>::Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args)
{
    void* self = obj.object;
    DefArgs2<Instances::fl_geom::Rectangle*, Instances::fl_filters::BitmapFilter*> def_ags;
    def_ags._0 = 0;
    def_ags._1 = 0;
    UnboxArgV2<SPtr<Instances::fl_geom::Rectangle>, Instances::fl_geom::Rectangle*, Instances::fl_filters::BitmapFilter*> a(vm, result, argc, args, def_ags);
    if (!vm.HandleException)
        AS3_ThunkFunc2_Method_4((char*)self + DAT_14657fa18, &a.r, a.a0, a.a1);
    if (!a.vm->HandleException)
    {
        Value* res = a.result;
        SPtr<Instances::fl_geom::Rectangle> tmp(a.r);
        res->AS3_Value_AssignUnsafe(tmp.pObject);
    }
}
}   // namespace f4m_142234360

// @f4 0x142234450
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,6,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> >::Func   as3_marshalling.h:2626
namespace f4m_142234460 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
public:
    uint32_t RefCount;   // 20
};
class Object : public RefCountBaseGC<328> {
};
template <class T>
class SPtr {
public:
    SPtr() {}
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    template <class U> SPtr(const SPtr<U>& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    T* GetPtr() const { return pObject; }
    T* pObject;
};
class Value {
public:
    void* GetObject() const { return VObj; }
    void* VObj0;
    void* VObj1;
    void* VObj;
    void* VObj3;
    void AS3_Value_AssignUnsafe(Object* v);   // Value::AssignUnsafe
    __forceinline void Assign(SPtr<Object> v);
};
__forceinline void Value::Assign(SPtr<Object> v) { AS3_Value_AssignUnsafe(v.GetPtr()); }
class VM {
public:
    bool IsException() const { return HandleException; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    bool HandleException;   // a8
};
namespace Instances { namespace fl_display { class DisplayObject : public Object {}; class SimpleButton : public Object {}; } }
struct ThunkInfo;
template <class T>
class UnboxArgV0 {
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result) { r.pObject = 0; }
    __forceinline ~UnboxArgV0() {
        if (!vm.IsException()) {
            Value& rResult = result;
            rResult.Assign(r);
        }
    }
    VM& vm;          // 00
    Value& result;   // 08
    T r;             // 10
};
template <class T, int N, class R>
class ThunkFunc0 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern "C" void (*AS3_ThunkFunc0_Method_64)(void* self, SPtr<Instances::fl_display::DisplayObject>& result);   // Method (member pointer code)
extern "C" int DAT_1465806d8;                                                            // Method (this adjustment)

// src: PC_PDB_2019 0x142234460
template <>
void ThunkFunc0<Instances::fl_display::SimpleButton, 6, SPtr<Instances::fl_display::DisplayObject> >::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    UnboxArgV0<SPtr<Instances::fl_display::DisplayObject> > args(vm, result);
    AS3_ThunkFunc0_Method_64(static_cast<char*>(obj.GetObject()) + DAT_1465806d8, args.r);
}
}   // namespace f4m_142234460

// @f4 0x142234860
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,7,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::Func   as3_marshalling.h:2636
namespace f4m_142234870 {
// Scaleform GFx AS3 method thunk: coerces the first argument to an object of the parameter's class and,
// unless that raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Converted arguments of a one-argument native method that writes its result value directly.
template <class T, const TypeInfo& TI>
struct UnboxArgV1Object
{
    UnboxArgV1Object(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
        {
            Value v;
            Impl::CoerceInternal(vm, TI, v, argv[0]);
            a0 = static_cast<T*>(v.GetObject());
        }
    }

    VM& _vm;
    Value& Result;
    T* a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Object
{
};
}}

namespace Instances { namespace fl_display { 
class SimpleButton : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo AS3_fl_display_DisplayObjectTI;
extern void (Instances::fl_display::SimpleButton::*AS3_ThunkFunc1_Method_31)(Value& result, Instances::fl_display::DisplayObject* a0);

// src: PC_PDB_2019 0x142234870
template <>
void ThunkFunc1<Instances::fl_display::SimpleButton, 7, const Value, Instances::fl_display::DisplayObject*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::SimpleButton* obj = static_cast<Instances::fl_display::SimpleButton*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_display::DisplayObject, AS3_fl_display_DisplayObjectTI> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_31)(args.Result, args.a0);
}
}   // namespace f4m_142234870

// @f4 0x142234910
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,15,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,long>::Func   as3_marshalling.h:2636
namespace f4m_142234920 {
extern void (*AS3_ThunkFunc1_Method_32)(void* self, void* out, long a0);
extern int DAT_146580038;

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo { char data[0x30]; };

class SPtrBase;

template <int Stat>
class RefCountBaseGC
{
    friend class SPtrBase;
    void ReleaseInternal() const throw();
public:
    char pad00[0x20];
    uint32_t RefCount;       // 0x20
};
typedef RefCountBaseGC<328> RefObject;

class SPtrBase
{
public:
    SPtrBase() throw() : pObject(0) {}
    ~SPtrBase() throw()
    {
        RefObject* p = pObject;
        if (p && !((uintptr_t)p & 1))
        {
            uint32_t bits = p->RefCount;
            if (bits & 0x3fffff)
            {
                p->RefCount = bits - 1;
                p->ReleaseInternal();
            }
        }
    }
    RefObject* pObject;
};

class CheckResult { public: bool b; };

class Value
{
public:
    void AssignUnsafe(const SPtrBase& s) throw();
    void AS3_Value_AssignUnsafe(RefObject* p) throw();
    CheckResult Convert2Int32(long& v) const throw();
    uint32_t Flags;
    char pad[4];
    void* Bonus;
    void* object;
    char pad2[8];
};

inline void Value::AssignUnsafe(const SPtrBase& s) throw()
{
    SPtrBase copy;
    copy.pObject = s.pObject;
    if (copy.pObject)
    {
        copy.pObject->RefCount++;
        copy.pObject->RefCount &= 0x8fbfffff;
    }
    AS3_Value_AssignUnsafe(copy.pObject);
}

class VM { public: char pad00[0xa8]; bool HandleException; };

namespace Instances { namespace fl_display { class DisplayObjectContainer; class DisplayObject; } }

template <class T> class SPtr : public SPtrBase {};

template <class Obj, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};

struct UnboxArgV1_SPtr_long
{
    UnboxArgV1_SPtr_long(VM& v, Value& res, unsigned argc, const Value* argv) throw()
        : vm(&v), result(&res), a0(0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }
    VM* vm;
    Value* result;
    SPtrBase r;
    long a0;
};

// src: PC_PDB_2019 0x142234920
template <>
void ThunkFunc1<Instances::fl_display::DisplayObjectContainer, 15, SPtr<Instances::fl_display::DisplayObject>, long>::Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    void* self = obj.object;
    UnboxArgV1_SPtr_long a(vm, result, argc, argv);
    if (!vm.HandleException)
        AS3_ThunkFunc1_Method_32((char*)self + DAT_146580038, &a.r, a.a0);
    if (!a.vm->HandleException)
        a.result->AssignUnsafe(a.r);
}

}}}
}   // namespace f4m_142234920

// @f4 0x142234da0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,19,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> >::Func   as3_marshalling.h:2626
namespace f4m_142234db0 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int Stat>
			class RefCountBaseGC
			{
			public:
				void AddRef()
				{
					++RefCount;
					RefCount &= 0x8FBFFFFF;
				}
				void Release()
				{
					if ((RefCount & 0x3FFFFF) != 0) {
						--RefCount;
						ReleaseInternal();
					}
				}
				uint8_t unk00[0x20];
				uint32_t RefCount;  // 20

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl { class Object : public RefCountBaseGC<328> {}; }
				namespace fl_display { class DisplayObject; }
			}

			template <class T>
			class SPtr
			{
			public:
				SPtr() : pObject(0) {}
				SPtr(const SPtr& other) : pObject(other.pObject)
				{
					if (pObject)
						pObject->AddRef();
				}
				~SPtr()
				{
					if (pObject) {
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
				T* GetPtr() const { return pObject; }
				T* pObject;
			};

			class Value
			{
			public:
				void* GetObjectPtr() const { return pObject; }
				uint8_t unk00[0x10];
				void* pObject;  // 10
				void AS3_Value_AssignUnsafe(Instances::fl::Object* obj);  // AssignUnsafe
			};

			class VM
			{
			public:
				bool IsException() const { return HandleException; }
				uint8_t unk00[0xA8];
				bool HandleException;  // A8
			};

			template <class R>
			class UnboxArgV0
			{
			public:
				UnboxArgV0(VM& a_vm, Value& a_result) : vm(a_vm), result(a_result), r() {}
				~UnboxArgV0()
				{
					if (!vm.IsException()) {
						Value& res = result;
						R tmp(r);
						res.AS3_Value_AssignUnsafe(tmp.GetPtr());
					}
				}

				VM& vm;          // 00
				Value& result;   // 08
				R r;             // 10
			};

			struct ThunkInfo;

			template <class T, size_t N, class R>
			struct ThunkFunc0
			{
				static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
			};
		}
	}
}

using namespace Scaleform::GFx::AS3;

extern int32_t DAT_14657fc98;
extern void (*AS3_ThunkFunc0_Method_67)(void* self, SPtr<Instances::fl::Object>* result);

// src: PC_PDB_2019 0x142234db0
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 19, SPtr<Instances::fl::Object> >::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*)
{
	char* self = static_cast<char*>(obj.GetObjectPtr());
	UnboxArgV0<SPtr<Instances::fl::Object> > args(vm, result);
	AS3_ThunkFunc0_Method_67(self + DAT_14657fc98, &args.r);
}
}   // namespace f4m_142234db0

// @f4 0x142234e50
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,12,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Loader> >::Func   as3_marshalling.h:2626
namespace f4m_142234e60 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class Loader : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class LoaderInfo : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::LoaderInfo::*AS3_ThunkFunc0_Method_68)(SPtr<Instances::fl_display::Loader>& result);

// src: PC_PDB_2019 0x142234e60
template <>
void ThunkFunc0<Instances::fl_display::LoaderInfo, 12, SPtr<Instances::fl_display::Loader> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::LoaderInfo* obj = static_cast<Instances::fl_display::LoaderInfo*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::Loader> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_68)(args.r);
}
}   // namespace f4m_142234e60

// @f4 0x142234f70
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,8,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform> >::Func   as3_marshalling.h:2626
namespace f4m_142234f80 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_media { 
class SoundTransform : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class SimpleButton : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::SimpleButton::*AS3_ThunkFunc0_Method_70)(SPtr<Instances::fl_media::SoundTransform>& result);

// src: PC_PDB_2019 0x142234f80
template <>
void ThunkFunc0<Instances::fl_display::SimpleButton, 8, SPtr<Instances::fl_media::SoundTransform> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::SimpleButton* obj = static_cast<Instances::fl_display::SimpleButton*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_media::SoundTransform> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_70)(args.r);
}
}   // namespace f4m_142234f80

// @f4 0x142235020
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,60,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>,Scaleform::GFx::AS3::Instances::f   as3_marshalling.h:2636
namespace f4m_142235030 {
struct AS3Value_142235030;
struct AS3Obj_142235030;

extern "C" {
void AS3_Value_ReleaseWeakRef(AS3Value_142235030* v);
void AS3_Value_ReleaseInternal(AS3Value_142235030* v);
void AS3_Impl_CoerceInternal(void* vm, const void* typeInfo, AS3Value_142235030* outVal, const AS3Value_142235030* srcVal);
void AS3_Value_AssignUnsafe(AS3Value_142235030* val, AS3Obj_142235030* obj);
void AS3_RefCountBaseGC_ReleaseInternal(const AS3Obj_142235030* obj);
extern uint8_t AS3_fl_geom_PointTI;
}

struct AS3Obj_142235030 {
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            AS3_RefCountBaseGC_ReleaseInternal(this);
        }
    }
};

struct SPtr_142235030 {
    AS3Obj_142235030* pObject;

    SPtr_142235030() : pObject(0) {}
    SPtr_142235030(const SPtr_142235030& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr_142235030() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<AS3Obj_142235030*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct AS3Value_142235030 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_142235030() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    ~AS3Value_142235030();
};

AS3Value_142235030::~AS3Value_142235030() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_142235030 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_142235030 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_142235030 {
    void (*fn)(void*, SPtr_142235030&, AS3Obj_142235030*);
    int32_t adj;
};

extern "C" MemberFnPtr_142235030 AS3_ThunkFunc1_Method_33;

static inline void AssignSPtr_142235030(AS3Value_142235030* result, SPtr_142235030 p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

struct UnboxArgV0_142235030 {
    VM_142235030* vm;
    AS3Value_142235030* result;
    SPtr_142235030 arg;

    UnboxArgV0_142235030(VM_142235030& v, AS3Value_142235030& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_142235030() {
        if (!vm->ExceptionThrown) {
            AS3Value_142235030* r = result;
            AssignSPtr_142235030(r, arg);
        }
    }
};

struct UnboxArgV1_142235030 : public UnboxArgV0_142235030 {
    AS3Obj_142235030* v1;

    UnboxArgV1_142235030(VM_142235030& vm, AS3Value_142235030& r, uint32_t argc, const AS3Value_142235030* argv)
        : UnboxArgV0_142235030(vm, r), v1(0) {
        if (argc > 0) {
            AS3Value_142235030 conv;
            AS3_Impl_CoerceInternal(&vm, &AS3_fl_geom_PointTI, &conv, &argv[0]);
            v1 = reinterpret_cast<AS3Obj_142235030*>(conv.ValLo);
        }
    }
};

// src: PC_PDB_2019 0x142235030
void AS3_ThunkFunc1_Func_15(
    const void*,
    VM_142235030& vm,
    const ThunkInfo_142235030& ti,
    AS3Value_142235030& result,
    uint32_t argc,
    const AS3Value_142235030* argv
) {
    void* obj = ti.obj;
    UnboxArgV1_142235030 args(vm, result, argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_33.adj;
        AS3_ThunkFunc1_Method_33.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_142235030

// @f4 0x1422355c0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,20,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Func   as3_marshalling.h:2636
namespace f4m_1422355d0 {
struct AS3Value_1422355d0;

extern "C" {
void AS3_Value_AddRefWeakRef(const AS3Value_1422355d0* v);
void AS3_Value_AddRefInternal(const AS3Value_1422355d0* v);
void AS3_Value_ReleaseWeakRef(AS3Value_1422355d0* v);
void AS3_Value_ReleaseInternal(AS3Value_1422355d0* v);
const AS3Value_1422355d0& AS3_Value_GetUndefined();
}

struct VU_1422355d0 {
    uint64_t lo;
    uint64_t hi;
};

struct AS3Value_1422355d0 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422355d0 value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    AS3Value_1422355d0(const AS3Value_1422355d0& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                AS3_Value_AddRefWeakRef(&other);
            } else {
                AS3_Value_AddRefInternal(&other);
            }
        }
    }
    ~AS3Value_1422355d0();
};

AS3Value_1422355d0::~AS3Value_1422355d0() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422355d0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422355d0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422355d0 {
    void (*fn)(void*, AS3Value_1422355d0&, const AS3Value_1422355d0&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422355d0 AS3_ThunkFunc1_Method_34;

static inline AS3Value_1422355d0 GetDef_1422355d0() {
    return AS3_Value_GetUndefined();
}

static inline const AS3Value_1422355d0& PassRef_1422355d0(const AS3Value_1422355d0& v) {
    return v;
}

struct UnboxArgV0_1422355d0 {
    VM_1422355d0* vm;
    AS3Value_1422355d0* result;

    UnboxArgV0_1422355d0(VM_1422355d0& v, AS3Value_1422355d0& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_1422355d0 : public UnboxArgV0_1422355d0 {
    const AS3Value_1422355d0* v1;

    UnboxArgV1_1422355d0(VM_1422355d0& vm, AS3Value_1422355d0& r, uint32_t argc, const AS3Value_1422355d0* argv, const AS3Value_1422355d0& def)
        : UnboxArgV0_1422355d0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422355d0
void AS3_ThunkFunc1_Func_16(
    const void*,
    VM_1422355d0& vm,
    const ThunkInfo_1422355d0& ti,
    AS3Value_1422355d0& result,
    uint32_t argc,
    const AS3Value_1422355d0* argv
) {
    void* obj = ti.obj;
    AS3Value_1422355d0 defVal(PassRef_1422355d0(GetDef_1422355d0()));
    UnboxArgV1_1422355d0 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_34.adj;
        AS3_ThunkFunc1_Method_34.fn(self, *args.result, *args.v1);
    }
}
}   // namespace f4m_1422355d0

// @f4 0x142235800
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,9,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_media::SoundTransform *>::Func   as3_marshalling.h:2636
namespace f4m_142235810 {
// Scaleform GFx AS3 method thunk: coerces the first argument to an object of the parameter's class and,
// unless that raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Converted arguments of a one-argument native method that writes its result value directly.
template <class T, const TypeInfo& TI>
struct UnboxArgV1Object
{
    UnboxArgV1Object(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
        {
            Value v;
            Impl::CoerceInternal(vm, TI, v, argv[0]);
            a0 = static_cast<T*>(v.GetObject());
        }
    }

    VM& _vm;
    Value& Result;
    T* a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_media { 
class SoundTransform : public AS3::Object
{
};
}}

namespace Instances { namespace fl_display { 
class SimpleButton : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo AS3_fl_media_SoundTransformTI;
extern void (Instances::fl_display::SimpleButton::*AS3_ThunkFunc1_Method_36)(Value& result, Instances::fl_media::SoundTransform* a0);

// src: PC_PDB_2019 0x142235810
template <>
void ThunkFunc1<Instances::fl_display::SimpleButton, 9, const Value, Instances::fl_media::SoundTransform*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::SimpleButton* obj = static_cast<Instances::fl_display::SimpleButton*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_media::SoundTransform, AS3_fl_media_SoundTransformTI> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_36)(args.Result, args.a0);
}
}   // namespace f4m_142235810

// @f4 0x1422358b0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,61,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>,Scaleform::GFx::AS3::Instances::f   as3_marshalling.h:2636
namespace f4m_1422358c0 {
struct AS3Value_1422358c0;
struct AS3Obj_1422358c0;

extern "C" {
void AS3_Value_ReleaseWeakRef(AS3Value_1422358c0* v);
void AS3_Value_ReleaseInternal(AS3Value_1422358c0* v);
void AS3_Impl_CoerceInternal(void* vm, const void* typeInfo, AS3Value_1422358c0* outVal, const AS3Value_1422358c0* srcVal);
void AS3_Value_AssignUnsafe(AS3Value_1422358c0* val, AS3Obj_1422358c0* obj);
void AS3_RefCountBaseGC_ReleaseInternal(const AS3Obj_1422358c0* obj);
extern uint8_t AS3_fl_geom_Vector3DTI;
}

struct AS3Obj_1422358c0 {
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            AS3_RefCountBaseGC_ReleaseInternal(this);
        }
    }
};

struct SPtr_1422358c0 {
    AS3Obj_1422358c0* pObject;

    SPtr_1422358c0() : pObject(0) {}
    SPtr_1422358c0(const SPtr_1422358c0& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr_1422358c0() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<AS3Obj_1422358c0*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct AS3Value_1422358c0 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_1422358c0() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    ~AS3Value_1422358c0();
};

AS3Value_1422358c0::~AS3Value_1422358c0() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422358c0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422358c0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422358c0 {
    void (*fn)(void*, SPtr_1422358c0&, AS3Obj_1422358c0*);
    int32_t adj;
};

extern "C" MemberFnPtr_1422358c0 AS3_ThunkFunc1_Method_37;

static inline void AssignSPtr_1422358c0(AS3Value_1422358c0* result, SPtr_1422358c0 p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

struct UnboxArgV0_1422358c0 {
    VM_1422358c0* vm;
    AS3Value_1422358c0* result;
    SPtr_1422358c0 arg;

    UnboxArgV0_1422358c0(VM_1422358c0& v, AS3Value_1422358c0& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422358c0() {
        if (!vm->ExceptionThrown) {
            AS3Value_1422358c0* r = result;
            AssignSPtr_1422358c0(r, arg);
        }
    }
};

struct UnboxArgV1_1422358c0 : public UnboxArgV0_1422358c0 {
    AS3Obj_1422358c0* v1;

    UnboxArgV1_1422358c0(VM_1422358c0& vm, AS3Value_1422358c0& r, uint32_t argc, const AS3Value_1422358c0* argv)
        : UnboxArgV0_1422358c0(vm, r), v1(0) {
        if (argc > 0) {
            AS3Value_1422358c0 conv;
            AS3_Impl_CoerceInternal(&vm, &AS3_fl_geom_Vector3DTI, &conv, &argv[0]);
            v1 = reinterpret_cast<AS3Obj_1422358c0*>(conv.ValLo);
        }
    }
};

// src: PC_PDB_2019 0x1422358c0
void AS3_ThunkFunc1_Func_18(
    const void*,
    VM_1422358c0& vm,
    const ThunkInfo_1422358c0& ti,
    AS3Value_1422358c0& result,
    uint32_t argc,
    const AS3Value_1422358c0* argv
) {
    void* obj = ti.obj;
    UnboxArgV1_1422358c0 args(vm, result, argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_37.adj;
        AS3_ThunkFunc1_Method_37.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_1422358c0

// @f4 0x1422359f0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,17,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *,long   as3_marshalling.h:2653
namespace f4m_142235a00 {
// src: PC_PDB_2019 0x142235a00
// Scaleform AS3 thunk for DisplayObjectContainer method 17 (a DisplayObject and a int argument, result written straight into the
// result value): coerces the first argument to a DisplayObject (null when missing), converts the second (0 when
// missing, skipped after an exception), then, unless the VM is handling an exception, calls the method through the
// thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;
class VM;
struct TypeInfo;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    enum
    {
        kKindMask = 0x1f
    };

    enum KindType
    {
        kUndefined = 0
    };

    Value() : Flags(0), pBonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Object* GetObject() const { return pObj; }
    CheckResult Convert2Int32(long& result) const;

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();   // drops the reference of a counted value

public:
    uint32_t Flags;
    uint32_t pad04;
    void* pBonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Impl
{
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

namespace Instances
{
namespace fl_display
{
class __multiple_inheritance DisplayObjectContainer;
}
}
namespace Instances
{
namespace fl_display
{
class DisplayObject;
}
}

extern const TypeInfo AS3_fl_display_DisplayObjectTI;   // the DisplayObject class's type info

typedef void (Instances::fl_display::DisplayObjectContainer::*DisplayObjectContainerMethod142235a00)(const Value& result,
                                                                             Instances::fl_display::DisplayObject* a0,
                                                                             long a1);
extern DisplayObjectContainerMethod142235a00 AS3_ThunkFunc2_Method_6;   // the thunk's method pointer (code, this adjustment)

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
};

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class T>
inline void ReadArgObject(VM& vm, const TypeInfo& ti, const Value& arg, T*& result)
{
    Value coerced;
    Impl::CoerceInternal(vm, ti, coerced, arg);
    result = reinterpret_cast<T*>(coerced.GetObject());
}

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            ReadArgObject(avm, AS3_fl_display_DisplayObjectTI, argv[0], a0);
    }

    A0 a0;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV1<R, A0>
{
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs2<A0, A1>& da)
        : UnboxArgV1<R, A0>(avm, aresult, argc, argv, da), a1(da.d1)
    {
        if (!avm.IsException() && argc > 1)
            argv[1].Convert2Int32(a1);
    }

    A1 a1;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc2<Instances::fl_display::DisplayObjectContainer, 17, const Value, Instances::fl_display::DisplayObject*,
                long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                                     const Value* argv)
{
    Instances::fl_display::DisplayObjectContainer* self = reinterpret_cast<Instances::fl_display::DisplayObjectContainer*>(obj.GetObject());
    UnboxArgV2<const Value, Instances::fl_display::DisplayObject*, long> args(
        vm, result, argc, argv, DefArgs2<Instances::fl_display::DisplayObject*, long>(0, 0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc2_Method_6)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_142235a00

// @f4 0x142235c60
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,14,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> >::Func   as3_marshalling.h:2626
namespace f4m_142235c70 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class LoaderInfo : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::LoaderInfo::*AS3_ThunkFunc0_Method_74)(SPtr<Instances::fl::Object>& result);

// src: PC_PDB_2019 0x142235c70
template <>
void ThunkFunc0<Instances::fl_display::LoaderInfo, 14, SPtr<Instances::fl::Object> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::LoaderInfo* obj = static_cast<Instances::fl_display::LoaderInfo*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl::Object> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_74)(args.r);
}
}   // namespace f4m_142235c70

// @f4 0x142235d10
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,21,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer> >::Func   as3_marshalling.h:2626
namespace f4m_142235d20 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class DisplayObjectContainer : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::DisplayObject::*AS3_ThunkFunc0_Method_75)(SPtr<Instances::fl_display::DisplayObjectContainer>& result);

// src: PC_PDB_2019 0x142235d20
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 21, SPtr<Instances::fl_display::DisplayObjectContainer> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::DisplayObjectContainer> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_75)(args.r);
}
}   // namespace f4m_142235d20

// @f4 0x142236190
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,18,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray>,Scaleform::GFx::AS3::Instances:   as3_marshalling.h:2636
namespace f4m_1422361a0 {
struct AS3Value_1422361a0;
struct AS3Obj_1422361a0;

extern "C" {
void AS3_Value_ReleaseWeakRef(AS3Value_1422361a0* v);
void AS3_Value_ReleaseInternal(AS3Value_1422361a0* v);
void AS3_Impl_CoerceInternal(void* vm, const void* typeInfo, AS3Value_1422361a0* outVal, const AS3Value_1422361a0* srcVal);
void AS3_Value_AssignUnsafe(AS3Value_1422361a0* val, AS3Obj_1422361a0* obj);
void AS3_RefCountBaseGC_ReleaseInternal(const AS3Obj_1422361a0* obj);
extern uint8_t AS3_fl_geom_RectangleTI;
}

struct AS3Obj_1422361a0 {
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            AS3_RefCountBaseGC_ReleaseInternal(this);
        }
    }
};

struct SPtr_1422361a0 {
    AS3Obj_1422361a0* pObject;

    SPtr_1422361a0() : pObject(0) {}
    SPtr_1422361a0(const SPtr_1422361a0& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr_1422361a0() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<AS3Obj_1422361a0*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct AS3Value_1422361a0 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_1422361a0() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    ~AS3Value_1422361a0();
};

AS3Value_1422361a0::~AS3Value_1422361a0() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422361a0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422361a0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422361a0 {
    void (*fn)(void*, SPtr_1422361a0&, AS3Obj_1422361a0*);
    int32_t adj;
};

extern "C" MemberFnPtr_1422361a0 AS3_ThunkFunc1_Method_38;

static inline void AssignSPtr_1422361a0(AS3Value_1422361a0* result, SPtr_1422361a0 p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

struct UnboxArgV0_1422361a0 {
    VM_1422361a0* vm;
    AS3Value_1422361a0* result;
    SPtr_1422361a0 arg;

    UnboxArgV0_1422361a0(VM_1422361a0& v, AS3Value_1422361a0& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422361a0() {
        if (!vm->ExceptionThrown) {
            AS3Value_1422361a0* r = result;
            AssignSPtr_1422361a0(r, arg);
        }
    }
};

struct UnboxArgV1_1422361a0 : public UnboxArgV0_1422361a0 {
    AS3Obj_1422361a0* v1;

    UnboxArgV1_1422361a0(VM_1422361a0& vm, AS3Value_1422361a0& r, uint32_t argc, const AS3Value_1422361a0* argv)
        : UnboxArgV0_1422361a0(vm, r), v1(0) {
        if (argc > 0) {
            AS3Value_1422361a0 conv;
            AS3_Impl_CoerceInternal(&vm, &AS3_fl_geom_RectangleTI, &conv, &argv[0]);
            v1 = reinterpret_cast<AS3Obj_1422361a0*>(conv.ValLo);
        }
    }
};

// src: PC_PDB_2019 0x1422361a0
void AS3_ThunkFunc1_Func_19(
    const void*,
    VM_1422361a0& vm,
    const ThunkInfo_1422361a0& ti,
    AS3Value_1422361a0& result,
    uint32_t argc,
    const AS3Value_1422361a0* argv
) {
    void* obj = ti.obj;
    UnboxArgV1_1422361a0 args(vm, result, argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_38.adj;
        AS3_ThunkFunc1_Method_38.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_1422361a0

// @f4 0x1422364a0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,22,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> >::Func   as3_marshalling.h:2626
namespace f4m_1422364b0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Instances::fl::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::DisplayObject::*AS3_ThunkFunc0_Method_80)(SPtr<Instances::fl_display::DisplayObject>& result);

// src: PC_PDB_2019 0x1422364b0
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 22, SPtr<Instances::fl_display::DisplayObject> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::DisplayObject> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_80)(args.r);
}
}   // namespace f4m_1422364b0

// @f4 0x142236740
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,19,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>,Scaleform::GFx::AS3::Instances:   as3_marshalling.h:2636
namespace f4m_142236750 {
struct AS3Value_142236750;
struct AS3Obj_142236750;

extern "C" {
void AS3_Value_ReleaseWeakRef(AS3Value_142236750* v);
void AS3_Value_ReleaseInternal(AS3Value_142236750* v);
void AS3_Impl_CoerceInternal(void* vm, const void* typeInfo, AS3Value_142236750* outVal, const AS3Value_142236750* srcVal);
void AS3_Value_AssignUnsafe(AS3Value_142236750* val, AS3Obj_142236750* obj);
void AS3_RefCountBaseGC_ReleaseInternal(const AS3Obj_142236750* obj);
extern uint8_t AS3_fl_geom_RectangleTI;
}

struct AS3Obj_142236750 {
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            AS3_RefCountBaseGC_ReleaseInternal(this);
        }
    }
};

struct SPtr_142236750 {
    AS3Obj_142236750* pObject;

    SPtr_142236750() : pObject(0) {}
    SPtr_142236750(const SPtr_142236750& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr_142236750() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<AS3Obj_142236750*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct AS3Value_142236750 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_142236750() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    ~AS3Value_142236750();
};

AS3Value_142236750::~AS3Value_142236750() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_142236750 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_142236750 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_142236750 {
    void (*fn)(void*, SPtr_142236750&, AS3Obj_142236750*);
    int32_t adj;
};

extern "C" MemberFnPtr_142236750 AS3_ThunkFunc1_Method_40;

static inline void AssignSPtr_142236750(AS3Value_142236750* result, SPtr_142236750 p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

struct UnboxArgV0_142236750 {
    VM_142236750* vm;
    AS3Value_142236750* result;
    SPtr_142236750 arg;

    UnboxArgV0_142236750(VM_142236750& v, AS3Value_142236750& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_142236750() {
        if (!vm->ExceptionThrown) {
            AS3Value_142236750* r = result;
            AssignSPtr_142236750(r, arg);
        }
    }
};

struct UnboxArgV1_142236750 : public UnboxArgV0_142236750 {
    AS3Obj_142236750* v1;

    UnboxArgV1_142236750(VM_142236750& vm, AS3Value_142236750& r, uint32_t argc, const AS3Value_142236750* argv)
        : UnboxArgV0_142236750(vm, r), v1(0) {
        if (argc > 0) {
            AS3Value_142236750 conv;
            AS3_Impl_CoerceInternal(&vm, &AS3_fl_geom_RectangleTI, &conv, &argv[0]);
            v1 = reinterpret_cast<AS3Obj_142236750*>(conv.ValLo);
        }
    }
};

// src: PC_PDB_2019 0x142236750
void AS3_ThunkFunc1_Func_21(
    const void*,
    VM_142236750& vm,
    const ThunkInfo_142236750& ti,
    AS3Value_142236750& result,
    uint32_t argc,
    const AS3Value_142236750* argv
) {
    void* obj = ti.obj;
    UnboxArgV1_142236750 args(vm, result, argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_40.adj;
        AS3_ThunkFunc1_Method_40.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_142236750

// @f4 0x142236930
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,3,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> >::Func   as3_marshalling.h:2626
namespace f4m_142236940 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl { 
class Array : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class MovieClip : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::MovieClip::*AS3_ThunkFunc0_Method_82)(SPtr<Instances::fl::Array>& result);

// src: PC_PDB_2019 0x142236940
template <>
void ThunkFunc0<Instances::fl_display::MovieClip, 3, SPtr<Instances::fl::Array> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::MovieClip* obj = static_cast<Instances::fl_display::MovieClip*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl::Array> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_82)(args.r);
}
}   // namespace f4m_142236940

// @f4 0x1422369e0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,16,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> >::Func   as3_marshalling.h:2626
namespace f4m_1422369f0 {
namespace Scaleform { namespace GFx { namespace AS3 {

// The garbage-collected reference count of AS3 objects.
template <int Stat>
class RefCountBaseGC {
public:
    enum { Flag_Mask = 0x70400000, RefCount_Mask = 0x3fffff };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Flag_Mask;
    }
    void Release() const
    {
        if ((RefCount & RefCount_Mask) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;   // 0x20
};

// A strong reference to a garbage-collected object; the low bit marks a pointer that is not owned.
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject) {
            if ((size_t)pObject & 1)
                pObject = (T*)((size_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Object : public RefCountBaseGC<328> {};

namespace Instances { namespace fl {
class Object : public AS3::Object {};
} }

namespace Instances { namespace fl { class Object; } }

class Value {
public:
    Object* GetObject() const { return value.VObj; }

    void AS3_Value_AssignUnsafe(Object* v);   // AssignUnsafe(Object*)
    void AssignUnsafe(const SPtr<Instances::fl::Object>& v) { SPtr<Instances::fl::Object> keep(v); AS3_Value_AssignUnsafe(keep.GetPtr()); }

    unsigned long Flags;
    void* Bonus;
    union VU {
        Object* VObj;
        void* VPtr;
    } value;
    uint8_t unk18[8];
};

struct ThunkInfo;

class VM {
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;   // 0xa8
};

namespace Instances { namespace fl_display {
class __multiple_inheritance LoaderInfo;
} }

} } }

using namespace Scaleform::GFx::AS3;

// The method table entry the thunk calls (LoaderInfo method 16).
extern void (Instances::fl_display::LoaderInfo::* const AS3_ThunkFunc0_Method_83)(SPtr<Instances::fl::Object>& result);

namespace Scaleform { namespace GFx { namespace AS3 {


// Holds the result of a thunked call and stores it in the AS3 result when no exception was thrown.
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& vm;
    Value& Result;
    R r;
};

template <class T, size_t N, class R>
struct ThunkFunc0 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R>
void ThunkFunc0<T, N, R>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*)
{
    T* _this = (T*)obj.GetObject();
    UnboxArgV0<R> args(vm, result);
    (_this->*AS3_ThunkFunc0_Method_83)(args.r);
}

// src: PC_PDB_2019 0x1422369f0
template struct ThunkFunc0<Instances::fl_display::LoaderInfo, 16, SPtr<Instances::fl::Object> >;

} } }
}   // namespace f4m_1422369f0

// @f4 0x142236b90
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,12,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> >::Func   as3_marshalling.h:2626
namespace f4m_142236ba0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class SimpleButton : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::SimpleButton::*AS3_ThunkFunc0_Method_86)(SPtr<Instances::fl_display::DisplayObject>& result);

// src: PC_PDB_2019 0x142236ba0
template <>
void ThunkFunc0<Instances::fl_display::SimpleButton, 12, SPtr<Instances::fl_display::DisplayObject> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::SimpleButton* obj = static_cast<Instances::fl_display::SimpleButton*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::DisplayObject> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_86)(args.r);
}
}   // namespace f4m_142236ba0

// @f4 0x142236e40
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,4,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Scene> >::Func   as3_marshalling.h:2626
namespace f4m_142236e50 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class Scene : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class MovieClip : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::MovieClip::*AS3_ThunkFunc0_Method_87)(SPtr<Instances::fl_display::Scene>& result);

// src: PC_PDB_2019 0x142236e50
template <>
void ThunkFunc0<Instances::fl_display::MovieClip, 4, SPtr<Instances::fl_display::Scene> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::MovieClip* obj = static_cast<Instances::fl_display::MovieClip*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::Scene> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_87)(args.r);
}
}   // namespace f4m_142236e50

// @f4 0x142236ef0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,17,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Func   as3_marshalling.h:2636
namespace f4m_142236f00 {
struct AS3Value_142236f00;

extern "C" {
void AS3_Value_AddRefWeakRef(const AS3Value_142236f00* v);
void AS3_Value_AddRefInternal(const AS3Value_142236f00* v);
void AS3_Value_ReleaseWeakRef(AS3Value_142236f00* v);
void AS3_Value_ReleaseInternal(AS3Value_142236f00* v);
const AS3Value_142236f00& AS3_Value_GetUndefined();
}

struct VU_142236f00 {
    uint64_t lo;
    uint64_t hi;
};

struct AS3Value_142236f00 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_142236f00 value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    AS3Value_142236f00(const AS3Value_142236f00& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                AS3_Value_AddRefWeakRef(&other);
            } else {
                AS3_Value_AddRefInternal(&other);
            }
        }
    }
    ~AS3Value_142236f00();
};

AS3Value_142236f00::~AS3Value_142236f00() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_142236f00 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_142236f00 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_142236f00 {
    void (*fn)(void*, AS3Value_142236f00&, const AS3Value_142236f00&);
    int32_t adj;
};

extern "C" MemberFnPtr_142236f00 AS3_ThunkFunc1_Method_42;

static inline AS3Value_142236f00 GetDef_142236f00() {
    return AS3_Value_GetUndefined();
}

static inline const AS3Value_142236f00& PassRef_142236f00(const AS3Value_142236f00& v) {
    return v;
}

struct UnboxArgV0_142236f00 {
    VM_142236f00* vm;
    AS3Value_142236f00* result;

    UnboxArgV0_142236f00(VM_142236f00& v, AS3Value_142236f00& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_142236f00 : public UnboxArgV0_142236f00 {
    const AS3Value_142236f00* v1;

    UnboxArgV1_142236f00(VM_142236f00& vm, AS3Value_142236f00& r, uint32_t argc, const AS3Value_142236f00* argv, const AS3Value_142236f00& def)
        : UnboxArgV0_142236f00(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x142236f00
void AS3_ThunkFunc1_Func_23(
    const void*,
    VM_142236f00& vm,
    const ThunkInfo_142236f00& ti,
    AS3Value_142236f00& result,
    uint32_t argc,
    const AS3Value_142236f00* argv
) {
    void* obj = ti.obj;
    AS3Value_142236f00 defVal(PassRef_142236f00(GetDef_142236f00()));
    UnboxArgV1_142236f00 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_42.adj;
        AS3_ThunkFunc1_Method_42.fn(self, *args.result, *args.v1);
    }
}
}   // namespace f4m_142236f00

// @f4 0x1422374d0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,13,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::Func   as3_marshalling.h:2636
namespace f4m_1422374e0 {
// Scaleform GFx AS3 method thunk: coerces the first argument to an object of the parameter's class and,
// unless that raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Converted arguments of a one-argument native method that writes its result value directly.
template <class T, const TypeInfo& TI>
struct UnboxArgV1Object
{
    UnboxArgV1Object(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
        {
            Value v;
            Impl::CoerceInternal(vm, TI, v, argv[0]);
            a0 = static_cast<T*>(v.GetObject());
        }
    }

    VM& _vm;
    Value& Result;
    T* a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Object
{
};
}}

namespace Instances { namespace fl_display { 
class SimpleButton : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo AS3_fl_display_DisplayObjectTI;
extern void (Instances::fl_display::SimpleButton::*AS3_ThunkFunc1_Method_43)(Value& result, Instances::fl_display::DisplayObject* a0);

// src: PC_PDB_2019 0x1422374e0
template <>
void ThunkFunc1<Instances::fl_display::SimpleButton, 13, const Value, Instances::fl_display::DisplayObject*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::SimpleButton* obj = static_cast<Instances::fl_display::SimpleButton*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_display::DisplayObject, AS3_fl_display_DisplayObjectTI> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_43)(args.Result, args.a0);
}
}   // namespace f4m_1422374e0

// @f4 0x142237a90
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,21,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object>,Scaleform::GFx::AS3::Instances::fl_geom:   as3_marshalling.h:2636
namespace f4m_142237aa0 {
struct AS3Value_142237aa0;
struct AS3Obj_142237aa0;

extern "C" {
void AS3_Value_ReleaseWeakRef(AS3Value_142237aa0* v);
void AS3_Value_ReleaseInternal(AS3Value_142237aa0* v);
void AS3_Impl_CoerceInternal(void* vm, const void* typeInfo, AS3Value_142237aa0* outVal, const AS3Value_142237aa0* srcVal);
void AS3_Value_AssignUnsafe(AS3Value_142237aa0* val, AS3Obj_142237aa0* obj);
void AS3_RefCountBaseGC_ReleaseInternal(const AS3Obj_142237aa0* obj);
extern uint8_t AS3_fl_geom_RectangleTI;
}

struct AS3Obj_142237aa0 {
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            AS3_RefCountBaseGC_ReleaseInternal(this);
        }
    }
};

struct SPtr_142237aa0 {
    AS3Obj_142237aa0* pObject;

    SPtr_142237aa0() : pObject(0) {}
    SPtr_142237aa0(const SPtr_142237aa0& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr_142237aa0() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<AS3Obj_142237aa0*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct AS3Value_142237aa0 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_142237aa0() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    ~AS3Value_142237aa0();
};

AS3Value_142237aa0::~AS3Value_142237aa0() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_142237aa0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_142237aa0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_142237aa0 {
    void (*fn)(void*, SPtr_142237aa0&, AS3Obj_142237aa0*);
    int32_t adj;
};

extern "C" MemberFnPtr_142237aa0 AS3_ThunkFunc1_Method_44;

static inline void AssignSPtr_142237aa0(AS3Value_142237aa0* result, SPtr_142237aa0 p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

struct UnboxArgV0_142237aa0 {
    VM_142237aa0* vm;
    AS3Value_142237aa0* result;
    SPtr_142237aa0 arg;

    UnboxArgV0_142237aa0(VM_142237aa0& v, AS3Value_142237aa0& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_142237aa0() {
        if (!vm->ExceptionThrown) {
            AS3Value_142237aa0* r = result;
            AssignSPtr_142237aa0(r, arg);
        }
    }
};

struct UnboxArgV1_142237aa0 : public UnboxArgV0_142237aa0 {
    AS3Obj_142237aa0* v1;

    UnboxArgV1_142237aa0(VM_142237aa0& vm, AS3Value_142237aa0& r, uint32_t argc, const AS3Value_142237aa0* argv)
        : UnboxArgV0_142237aa0(vm, r), v1(0) {
        if (argc > 0) {
            AS3Value_142237aa0 conv;
            AS3_Impl_CoerceInternal(&vm, &AS3_fl_geom_RectangleTI, &conv, &argv[0]);
            v1 = reinterpret_cast<AS3Obj_142237aa0*>(conv.ValLo);
        }
    }
};

// src: PC_PDB_2019 0x142237aa0
void AS3_ThunkFunc1_Func_24(
    const void*,
    VM_142237aa0& vm,
    const ThunkInfo_142237aa0& ti,
    AS3Value_142237aa0& result,
    uint32_t argc,
    const AS3Value_142237aa0* argv
) {
    void* obj = ti.obj;
    UnboxArgV1_142237aa0 args(vm, result, argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_44.adj;
        AS3_ThunkFunc1_Method_44.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_142237aa0

// @f4 0x142237eb0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,19,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher> >::Func   as3_marshalling.h:2626
namespace f4m_142237ec0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_events { 
class EventDispatcher : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class LoaderInfo : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::LoaderInfo::*AS3_ThunkFunc0_Method_93)(SPtr<Instances::fl_events::EventDispatcher>& result);

// src: PC_PDB_2019 0x142237ec0
template <>
void ThunkFunc0<Instances::fl_display::LoaderInfo, 19, SPtr<Instances::fl_events::EventDispatcher> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::LoaderInfo* obj = static_cast<Instances::fl_display::LoaderInfo*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_events::EventDispatcher> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_93)(args.r);
}
}   // namespace f4m_142237ec0

// @f4 0x142238330
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Bitmap,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::BitmapData> >::Func   as3_marshalling.h:2626
namespace f4m_142238340 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class BitmapData : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class Bitmap : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Bitmap::*AS3_ThunkFunc0_Method_94)(SPtr<Instances::fl_display::BitmapData>& result);

// src: PC_PDB_2019 0x142238340
template <>
void ThunkFunc0<Instances::fl_display::Bitmap, 0, SPtr<Instances::fl_display::BitmapData> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::Bitmap* obj = static_cast<Instances::fl_display::Bitmap*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::BitmapData> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_94)(args.r);
}
}   // namespace f4m_142238340

// @f4 0x142238870
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,8,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> >::Func   as3_marshalling.h:2626
namespace f4m_142238880 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl { 
class Array : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class MovieClip : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::MovieClip::*AS3_ThunkFunc0_Method_100)(SPtr<Instances::fl::Array>& result);

// src: PC_PDB_2019 0x142238880
template <>
void ThunkFunc0<Instances::fl_display::MovieClip, 8, SPtr<Instances::fl::Array> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::MovieClip* obj = static_cast<Instances::fl_display::MovieClip*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl::Array> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_100)(args.r);
}
}   // namespace f4m_142238880

// @f4 0x142238990
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Graphics,7,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *>::Func   as3_marshalling.h:2636
namespace f4m_1422389a0 {
// Scaleform GFx AS3 method thunk: coerces the first argument to an object of the parameter's class and,
// unless that raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Converted arguments of a one-argument native method that writes its result value directly.
template <class T, const TypeInfo& TI>
struct UnboxArgV1Object
{
    UnboxArgV1Object(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
        {
            Value v;
            Impl::CoerceInternal(vm, TI, v, argv[0]);
            a0 = static_cast<T*>(v.GetObject());
        }
    }

    VM& _vm;
    Value& Result;
    T* a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_object : public AS3::Object
{
};
}}

namespace Instances { namespace fl_display { 
class Graphics : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo AS3_fl_vec_Vector_objectTI;
extern void (Instances::fl_display::Graphics::*AS3_ThunkFunc1_Method_45)(Value& result, Instances::fl_vec::Vector_object* a0);

// src: PC_PDB_2019 0x1422389a0
template <>
void ThunkFunc1<Instances::fl_display::Graphics, 7, const Value, Instances::fl_vec::Vector_object*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::Graphics* obj = static_cast<Instances::fl_display::Graphics*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_vec::Vector_object, AS3_fl_vec_Vector_objectTI> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_45)(args.Result, args.a0);
}
}   // namespace f4m_1422389a0

// @f4 0x142238cc0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Bitmap,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *>::Func   as3_marshalling.h:2636
namespace f4m_142238cd0 {
// Scaleform GFx AS3 method thunk: coerces the first argument to an object of the parameter's class and,
// unless that raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Converted arguments of a one-argument native method that writes its result value directly.
template <class T, const TypeInfo& TI>
struct UnboxArgV1Object
{
    UnboxArgV1Object(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
        {
            Value v;
            Impl::CoerceInternal(vm, TI, v, argv[0]);
            a0 = static_cast<T*>(v.GetObject());
        }
    }

    VM& _vm;
    Value& Result;
    T* a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class BitmapData : public AS3::Object
{
};
}}

namespace Instances { namespace fl_display { 
class Bitmap : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo AS3_fl_display_BitmapDataTI;
extern void (Instances::fl_display::Bitmap::*AS3_ThunkFunc1_Method_46)(Value& result, Instances::fl_display::BitmapData* a0);

// src: PC_PDB_2019 0x142238cd0
template <>
void ThunkFunc1<Instances::fl_display::Bitmap, 1, const Value, Instances::fl_display::BitmapData*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::Bitmap* obj = static_cast<Instances::fl_display::Bitmap*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_display::BitmapData, AS3_fl_display_BitmapDataTI> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_46)(args.Result, args.a0);
}
}   // namespace f4m_142238cd0

// @f4 0x142239160
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Loader,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> >::Func   as3_marshalling.h:2626
namespace f4m_142239170 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class Loader : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Loader::*AS3_ThunkFunc0_Method_105)(SPtr<Instances::fl_display::DisplayObject>& result);

// src: PC_PDB_2019 0x142239170
template <>
void ThunkFunc0<Instances::fl_display::Loader, 0, SPtr<Instances::fl_display::DisplayObject> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::Loader* obj = static_cast<Instances::fl_display::Loader*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::DisplayObject> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_105)(args.r);
}
}   // namespace f4m_142239170

// @f4 0x142239730
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Loader,1,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo> >::Func   as3_marshalling.h:2626
namespace f4m_142239740 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class LoaderInfo : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class Loader : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Loader::*AS3_ThunkFunc0_Method_110)(SPtr<Instances::fl_display::LoaderInfo>& result);

// src: PC_PDB_2019 0x142239740
template <>
void ThunkFunc0<Instances::fl_display::Loader, 1, SPtr<Instances::fl_display::LoaderInfo> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::Loader* obj = static_cast<Instances::fl_display::Loader*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::LoaderInfo> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_110)(args.r);
}
}   // namespace f4m_142239740

// @f4 0x142239cc0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,31,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> >::Func   as3_marshalling.h:2626
namespace f4m_142239cd0 {
extern void (*AS3_ThunkFunc0_Method_111)(void* self, void* out);
extern int DAT_14657fd58;

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
class RefCountBaseGC
{
    template <class T> friend class SPtr;
    void ReleaseInternal() const throw();
    char pad[0x20];
public:
    uint32_t RefCount;
};

template <class T>
class SPtr
{
public:
    SPtr() throw() : pObject(0) {}
    SPtr(const SPtr& o) throw() : pObject(o.pObject)
    {
        if (pObject)
        {
            pObject->RefCount = pObject->RefCount + 1;
            pObject->RefCount &= 0x8FBFFFFF;
        }
    }
    ~SPtr() throw()
    {
        T* p = pObject;
        if (p && !((uintptr_t)p & 1) && (p->RefCount & 0x3FFFFF))
        {
            p->RefCount = p->RefCount - 1;
            p->ReleaseInternal();
        }
    }
    T* pObject;
};

namespace Instances {
namespace fl_geom {
class Rectangle : public RefCountBaseGC<328>
{
};
}
namespace fl_display {
class DisplayObject
{
};
}
}

struct ThunkInfo
{
    char data[0x30];
};

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
};

class Value
{
public:
    void AS3_Value_AssignUnsafe(Instances::fl_geom::Rectangle* apObj) throw();
    uint32_t Flags;
    char pad[4];
    void* Bonus;
    void* object;
    char pad2[8];
};

template <class Obj, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args);
};

}
}
}

using namespace Scaleform::GFx::AS3;

struct UnboxArgV0_Rect
{
    UnboxArgV0_Rect(VM& v, Value& res) throw() : vm(&v), result(&res) {}
    VM* vm;
    Value* result;
    SPtr<Instances::fl_geom::Rectangle> r;
};

// src: PC_PDB_2019 0x142239cd0
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 31, SPtr<Instances::fl_geom::Rectangle> >::Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args)
{
    UnboxArgV0_Rect a(vm, result);
    AS3_ThunkFunc0_Method_111((char*)obj.object + DAT_14657fd58, &a.r);
    if (!a.vm->HandleException)
    {
        Value* res = a.result;
        SPtr<Instances::fl_geom::Rectangle> tmp(a.r);
        res->AS3_Value_AssignUnsafe(tmp.pObject);
    }
}
}   // namespace f4m_142239cd0

// @f4 0x14223a2b0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,32,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::Func   as3_marshalling.h:2636
namespace f4m_14223a2c0 {
// Scaleform GFx AS3 method thunk: coerces the first argument to an object of the parameter's class and,
// unless that raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Converted arguments of a one-argument native method that writes its result value directly.
template <class T, const TypeInfo& TI>
struct UnboxArgV1Object
{
    UnboxArgV1Object(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
        {
            Value v;
            Impl::CoerceInternal(vm, TI, v, argv[0]);
            a0 = static_cast<T*>(v.GetObject());
        }
    }

    VM& _vm;
    Value& Result;
    T* a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_geom { 
class Rectangle : public AS3::Object
{
};
}}

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo AS3_fl_geom_RectangleTI;
extern void (Instances::fl_display::DisplayObject::*AS3_ThunkFunc1_Method_48)(Value& result, Instances::fl_geom::Rectangle* a0);

// src: PC_PDB_2019 0x14223a2c0
template <>
void ThunkFunc1<Instances::fl_display::DisplayObject, 32, const Value, Instances::fl_geom::Rectangle*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_geom::Rectangle, AS3_fl_geom_RectangleTI> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_48)(args.Result, args.a0);
}
}   // namespace f4m_14223a2c0

// @f4 0x14223a520
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Shape,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Graphics> >::Func   as3_marshalling.h:2626
namespace f4m_14223a530 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class Graphics : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class Shape : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Shape::*AS3_ThunkFunc0_Method_114)(SPtr<Instances::fl_display::Graphics>& result);

// src: PC_PDB_2019 0x14223a530
template <>
void ThunkFunc0<Instances::fl_display::Shape, 0, SPtr<Instances::fl_display::Graphics> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::Shape* obj = static_cast<Instances::fl_display::Shape*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::Graphics> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_114)(args.r);
}
}   // namespace f4m_14223a530

// @f4 0x14223ad70
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,35,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot> >::Func   as3_marshalling.h:2626
namespace f4m_14223ad80 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_text { 
class TextSnapshot : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class Stage : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Stage::*AS3_ThunkFunc0_Method_116)(SPtr<Instances::fl_text::TextSnapshot>& result);

// src: PC_PDB_2019 0x14223ad80
template <>
void ThunkFunc0<Instances::fl_display::Stage, 35, SPtr<Instances::fl_text::TextSnapshot> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::Stage* obj = static_cast<Instances::fl_display::Stage*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_text::TextSnapshot> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_116)(args.r);
}
}   // namespace f4m_14223ad80

// @f4 0x14223b710
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,38,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,Scaleform::GFx::AS3::Instances   as3_marshalling.h:2636
namespace f4m_14223b720 {
struct AS3Value_14223b720;
struct AS3Obj_14223b720;

extern "C" {
void AS3_Value_ReleaseWeakRef(AS3Value_14223b720* v);
void AS3_Value_ReleaseInternal(AS3Value_14223b720* v);
void AS3_Impl_CoerceInternal(void* vm, const void* typeInfo, AS3Value_14223b720* outVal, const AS3Value_14223b720* srcVal);
void AS3_Value_AssignUnsafe(AS3Value_14223b720* val, AS3Obj_14223b720* obj);
void AS3_RefCountBaseGC_ReleaseInternal(const AS3Obj_14223b720* obj);
extern uint8_t AS3_fl_display_DisplayObjectTI;
}

struct AS3Obj_14223b720 {
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            AS3_RefCountBaseGC_ReleaseInternal(this);
        }
    }
};

struct SPtr_14223b720 {
    AS3Obj_14223b720* pObject;

    SPtr_14223b720() : pObject(0) {}
    SPtr_14223b720(const SPtr_14223b720& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr_14223b720() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<AS3Obj_14223b720*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct AS3Value_14223b720 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_14223b720() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    ~AS3Value_14223b720();
};

AS3Value_14223b720::~AS3Value_14223b720() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_14223b720 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14223b720 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14223b720 {
    void (*fn)(void*, SPtr_14223b720&, AS3Obj_14223b720*);
    int32_t adj;
};

extern "C" MemberFnPtr_14223b720 AS3_ThunkFunc1_Method_49;

static inline void AssignSPtr_14223b720(AS3Value_14223b720* result, SPtr_14223b720 p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

struct UnboxArgV0_14223b720 {
    VM_14223b720* vm;
    AS3Value_14223b720* result;
    SPtr_14223b720 arg;

    UnboxArgV0_14223b720(VM_14223b720& v, AS3Value_14223b720& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_14223b720() {
        if (!vm->ExceptionThrown) {
            AS3Value_14223b720* r = result;
            AssignSPtr_14223b720(r, arg);
        }
    }
};

struct UnboxArgV1_14223b720 : public UnboxArgV0_14223b720 {
    AS3Obj_14223b720* v1;

    UnboxArgV1_14223b720(VM_14223b720& vm, AS3Value_14223b720& r, uint32_t argc, const AS3Value_14223b720* argv)
        : UnboxArgV0_14223b720(vm, r), v1(0) {
        if (argc > 0) {
            AS3Value_14223b720 conv;
            AS3_Impl_CoerceInternal(&vm, &AS3_fl_display_DisplayObjectTI, &conv, &argv[0]);
            v1 = reinterpret_cast<AS3Obj_14223b720*>(conv.ValLo);
        }
    }
};

// src: PC_PDB_2019 0x14223b720
void AS3_ThunkFunc1_Func_26(
    const void*,
    VM_14223b720& vm,
    const ThunkInfo_14223b720& ti,
    AS3Value_14223b720& result,
    uint32_t argc,
    const AS3Value_14223b720* argv
) {
    void* obj = ti.obj;
    UnboxArgV1_14223b720 args(vm, result, argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_49.adj;
        AS3_ThunkFunc1_Method_49.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_14223b720

// @f4 0x14223bb10
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Stage,39,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,Scaleform::GFx::AS3::Instances   as3_marshalling.h:2653
namespace f4m_14223bb20 {
struct RefObj_14223bb20;
extern void AS3_RefCountBaseGC_ReleaseInternal(RefObj_14223bb20* obj);
struct CheckResult_14223bb20 { bool result; };
struct Value_14223bb20;
struct VM_14223bb20;
extern CheckResult_14223bb20* AS3_Value_Convert2Int32(const Value_14223bb20* val, CheckResult_14223bb20* cr, int32_t& out);
extern void AS3_Impl_CoerceInternal(VM_14223bb20* vm, const void* ti, Value_14223bb20* dst, const Value_14223bb20* src);
extern uint8_t AS3_fl_display_DisplayObjectTI[];
extern void AS3_Value_ReleaseWeakRef(Value_14223bb20* val);
extern void AS3_Value_ReleaseInternal(Value_14223bb20* val);
extern void AS3_Value_AssignUnsafe(Value_14223bb20* val, RefObj_14223bb20* obj);

struct RefObj_14223bb20 {
    uint8_t unk00[0x20];
    uint32_t refCount;
};

struct SPtr_14223bb20 {
    RefObj_14223bb20* pObject;

    __forceinline SPtr_14223bb20(RefObj_14223bb20* p = 0) : pObject(p) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline SPtr_14223bb20(const SPtr_14223bb20& o) : pObject(o.pObject) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline ~SPtr_14223bb20() {
        if (pObject && !(((uintptr_t)pObject) & 1u)) {
            RefObj_14223bb20* p = pObject;
            uint32_t rc = p->refCount;
            if (rc & 0x3FFFFFu) {
                p->refCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(p);
            }
        }
    }
};

struct VU_14223bb20 {
    union {
        bool vbool;
        int32_t vint;
        uint32_t vuint;
        double vnumber;
        struct {
            void* p1;
            void* p2;
        } vptr;
    };
    __forceinline VU_14223bb20() {}
};

struct Value_14223bb20 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_14223bb20 value;
    __forceinline Value_14223bb20() : flags(0), bonus(0) {}
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline ~Value_14223bb20() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                AS3_Value_ReleaseWeakRef(this);
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
    __forceinline void AssignUnsafe(const SPtr_14223bb20& v) {
        SPtr_14223bb20 tmp(v);
        AS3_Value_AssignUnsafe(this, tmp.pObject);
    }
};

struct VM_14223bb20 {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA_14223bb20 { uint64_t a; };
struct BaseB_14223bb20 { uint64_t b; };
struct Target_14223bb20 : BaseA_14223bb20, BaseB_14223bb20 {};

typedef void (Target_14223bb20::*MethodPtr_14223bb20)(SPtr_14223bb20&, void*, int32_t);
extern MethodPtr_14223bb20 AS3_ThunkFunc2_Method_10;

struct UnboxBase_14223bb20 {
    VM_14223bb20* vm; Value_14223bb20* result; SPtr_14223bb20 r;
    __forceinline UnboxBase_14223bb20(VM_14223bb20& v, Value_14223bb20& res) : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase_14223bb20() { if (!vm->handleException) { result->AssignUnsafe(r); } }
};
struct UnboxArgV1_14223bb20 : UnboxBase_14223bb20 {
    void* a1;

    __forceinline UnboxArgV1_14223bb20(VM_14223bb20& v, Value_14223bb20& res, uint32_t argc, const Value_14223bb20* argv, void* d1)
        : UnboxBase_14223bb20(v, res), a1(d1) {
        if (argc > 0) {
            Value_14223bb20 tmp;
            AS3_Impl_CoerceInternal(&v, AS3_fl_display_DisplayObjectTI, &tmp, &argv[0]);
            a1 = tmp.value.vptr.p1;
        }
    }
};
struct UnboxArgV2_14223bb20 : UnboxArgV1_14223bb20 {
    int32_t a2;

    __forceinline UnboxArgV2_14223bb20(VM_14223bb20& v, Value_14223bb20& res, uint32_t argc, const Value_14223bb20* argv, void* d1, int32_t d2)
        : UnboxArgV1_14223bb20(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_14223bb20 cr; AS3_Value_Convert2Int32(&argv[1], &cr, a2);
        }
    }
};

struct ThunkInfo_14223bb20 {};

struct ThunkFunc2_14223bb20 {
    static void Func(const ThunkInfo_14223bb20& ti, VM_14223bb20& vm, const Value_14223bb20& _this, Value_14223bb20& result, uint32_t argc, const Value_14223bb20* argv);
};

// src: PC_PDB_2019 0x14223bb20
void ThunkFunc2_14223bb20::Func(const ThunkInfo_14223bb20& ti, VM_14223bb20& vm, const Value_14223bb20& _this, Value_14223bb20& result, uint32_t argc, const Value_14223bb20* argv) {
    Target_14223bb20* obj = (Target_14223bb20*)_this.value.vptr.p1;
    UnboxArgV2_14223bb20 args(vm, result, argc, argv, 0, 0);
    if (!vm.handleException) {
        (obj->*AS3_ThunkFunc2_Method_10)(args.r, args.a1, args.a2);
    }
}
}   // namespace f4m_14223bb20

// @f4 0x14223c460
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,39,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> >::Func   as3_marshalling.h:2626
namespace f4m_14223c470 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.AS3_Value_AssignUnsafe(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_geom { 
class Rectangle : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::DisplayObject::*AS3_ThunkFunc0_Method_121)(SPtr<Instances::fl_geom::Rectangle>& result);

// src: PC_PDB_2019 0x14223c470
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 39, SPtr<Instances::fl_geom::Rectangle> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_geom::Rectangle> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_121)(args.r);
}
}   // namespace f4m_14223c470

// @f4 0x14223c6a0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,34,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::Func   as3_marshalling.h:2636
namespace f4m_14223c6b0 {
// Scaleform GFx AS3 method thunk: coerces the first argument to an object of the parameter's class and,
// unless that raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Converted arguments of a one-argument native method that writes its result value directly.
template <class T, const TypeInfo& TI>
struct UnboxArgV1Object
{
    UnboxArgV1Object(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
        {
            Value v;
            Impl::CoerceInternal(vm, TI, v, argv[0]);
            a0 = static_cast<T*>(v.GetObject());
        }
    }

    VM& _vm;
    Value& Result;
    T* a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_geom { 
class Rectangle : public AS3::Object
{
};
}}

namespace Instances { namespace fl_display { 
class BitmapData : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo AS3_fl_geom_RectangleTI;
extern void (Instances::fl_display::BitmapData::*AS3_ThunkFunc1_Method_50)(Value& result, Instances::fl_geom::Rectangle* a0);

// src: PC_PDB_2019 0x14223c6b0
template <>
void ThunkFunc1<Instances::fl_display::BitmapData, 34, const Value, Instances::fl_geom::Rectangle*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::BitmapData* obj = static_cast<Instances::fl_display::BitmapData*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_geom::Rectangle, AS3_fl_geom_RectangleTI> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_50)(args.Result, args.a0);
}
}   // namespace f4m_14223c6b0

// @f4 0x14223c830
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,40,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::Func   as3_marshalling.h:2636
namespace f4m_14223c840 {
// Scaleform GFx AS3 method thunk: coerces the first argument to an object of the parameter's class and,
// unless that raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Converted arguments of a one-argument native method that writes its result value directly.
template <class T, const TypeInfo& TI>
struct UnboxArgV1Object
{
    UnboxArgV1Object(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
        {
            Value v;
            Impl::CoerceInternal(vm, TI, v, argv[0]);
            a0 = static_cast<T*>(v.GetObject());
        }
    }

    VM& _vm;
    Value& Result;
    T* a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_geom { 
class Rectangle : public AS3::Object
{
};
}}

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo AS3_fl_geom_RectangleTI;
extern void (Instances::fl_display::DisplayObject::*AS3_ThunkFunc1_Method_51)(Value& result, Instances::fl_geom::Rectangle* a0);

// src: PC_PDB_2019 0x14223c840
template <>
void ThunkFunc1<Instances::fl_display::DisplayObject, 40, const Value, Instances::fl_geom::Rectangle*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_geom::Rectangle, AS3_fl_geom_RectangleTI> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_51)(args.Result, args.a0);
}
}   // namespace f4m_14223c840

// @f4 0x14223c9e0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> >::Func   as3_marshalling.h:2626
namespace f4m_14223c9f0 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
public:
    uint32_t RefCount;   // 20
};
class Object : public RefCountBaseGC<328> {
};
template <class T>
class SPtr {
public:
    SPtr() {}
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    template <class U> SPtr(const SPtr<U>& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    T* GetPtr() const { return pObject; }
    T* pObject;
};
class Value {
public:
    void* GetObject() const { return VObj; }
    void* VObj0;
    void* VObj1;
    void* VObj;
    void* VObj3;
    void AS3_Value_AssignUnsafe(Object* v);   // Value::AssignUnsafe
    __forceinline void Assign(SPtr<Object> v);
};
__forceinline void Value::Assign(SPtr<Object> v) { AS3_Value_AssignUnsafe(v.GetPtr()); }
class VM {
public:
    bool IsException() const { return HandleException; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    bool HandleException;   // a8
};
namespace Instances { namespace fl { class Object : public AS3::Object {}; }
namespace fl_display { class InteractiveObject : public AS3::Object {}; } }
struct ThunkInfo;
template <class T>
class UnboxArgV0 {
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result) { r.pObject = 0; }
    __forceinline ~UnboxArgV0() {
        if (!vm.IsException()) {
            Value& rResult = result;
            rResult.Assign(r);
        }
    }
    VM& vm;          // 00
    Value& result;   // 08
    T r;             // 10
};
template <class T, int N, class R>
class ThunkFunc0 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern "C" void (*AS3_ThunkFunc0_Method_123)(void* self, SPtr<Instances::fl::Object>& result);   // Method (member pointer code)
extern "C" int DAT_146580238;                                                            // Method (this adjustment)

// src: PC_PDB_2019 0x14223c9f0
template <>
void ThunkFunc0<Instances::fl_display::InteractiveObject, 0, SPtr<Instances::fl::Object> >::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    UnboxArgV0<SPtr<Instances::fl::Object> > args(vm, result);
    AS3_ThunkFunc0_Method_123(static_cast<char*>(obj.GetObject()) + DAT_146580238, args.r);
}
}   // namespace f4m_14223c9f0

// @f4 0x14223d1c0
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_14223d1d0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_accessibility {
class AccessibilityProperties;
} // namespace fl_accessibility
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_accessibility_AccessibilityPropertiesTI;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a AccessibilityProperties object, coercing it to that type first.  src: PC_PDB_2019 0x14223d1d0
template <>
void Convert<Instances::fl_accessibility::AccessibilityProperties*, Value>(VM& vm, Instances::fl_accessibility::AccessibilityProperties*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_accessibility_AccessibilityPropertiesTI, v, from);
    to = static_cast<Instances::fl_accessibility::AccessibilityProperties*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223d1d0

// @f4 0x14223d220
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_14223d230 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_display {
class BitmapData;
} // namespace fl_display
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_display_BitmapDataTI;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a BitmapData object, coercing it to that type first.  src: PC_PDB_2019 0x14223d230
template <>
void Convert<Instances::fl_display::BitmapData*, Value>(VM& vm, Instances::fl_display::BitmapData*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_display_BitmapDataTI, v, from);
    to = static_cast<Instances::fl_display::BitmapData*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223d230

// @f4 0x14223d2e0
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_14223d2f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_geom {
class ColorTransform;
} // namespace fl_geom
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_geom_ColorTransformTI;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a ColorTransform object, coercing it to that type first.  src: PC_PDB_2019 0x14223d2f0
template <>
void Convert<Instances::fl_geom::ColorTransform*, Value>(VM& vm, Instances::fl_geom::ColorTransform*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_geom_ColorTransformTI, v, from);
    to = static_cast<Instances::fl_geom::ColorTransform*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223d2f0

// @f4 0x14223d340
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_14223d350 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_display {
class DisplayObject;
} // namespace fl_display
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_display_DisplayObjectTI;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a DisplayObject object, coercing it to that type first.  src: PC_PDB_2019 0x14223d350
template <>
void Convert<Instances::fl_display::DisplayObject*, Value>(VM& vm, Instances::fl_display::DisplayObject*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_display_DisplayObjectTI, v, from);
    to = static_cast<Instances::fl_display::DisplayObject*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223d350

// @f4 0x14223d3a0
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_system::LoaderContext *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_14223d3b0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_system {
class LoaderContext;
} // namespace fl_system
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_system_LoaderContextTI;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a LoaderContext object, coercing it to that type first.  src: PC_PDB_2019 0x14223d3b0
template <>
void Convert<Instances::fl_system::LoaderContext*, Value>(VM& vm, Instances::fl_system::LoaderContext*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_system_LoaderContextTI, v, from);
    to = static_cast<Instances::fl_system::LoaderContext*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223d3b0

// @f4 0x14223d460
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_14223d470 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

// src: Scaleform SDK (Value::ReleaseInternal)
void AS3_Value_ReleaseInternal(Value* value) throw();

// src: Scaleform SDK (AS3::Value: kind in the low 5 bits of the flags, weak-reference bit 9, then the payload)
class Value
{
public:
    Value() : flags(0), pWeakProxy(0) {}
    ~Value() throw()
    {
        if ((int)kind > 9) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }

    bool IsWeakRef() const { return weakRef != 0; }
    void* GetObject() const { return pObject; }

private:
    void ReleaseWeakRef() throw();

    union
    {
        unsigned int flags;     // 00
        struct
        {
            unsigned int kind : 5;
            unsigned int unknown : 4;
            unsigned int weakRef : 1;
        };
    };
    void* pWeakProxy;       // 08
    void* pObject;          // 10
    void* pExtra;           // 18
};

namespace Instances { namespace fl { class Object; } }

// src: Scaleform SDK (AS3 class traits; Coerce is virtual slot 11)
class Traits
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual bool Coerce(const Value& value, Value& result) const;
};

// src: PC_PDB_2019 (Scaleform::GFx::AS3::VM, reduced to the member used here)
class VM
{
public:
    Traits& GetClassTraitsObject() const { return *TraitsObject; }

    char unk000[0x1d8];
    Traits* TraitsObject;   // 1d8
};

template <class To, class From>
void Convert(VM& vm, To& to, const From& from);

// src: PC_PDB_2019 0x14223d470
// Coerces an AS3 value to an Object instance pointer.
template <>
void Convert<Instances::fl::Object*, Value>(VM& vm, Instances::fl::Object*& to, const Value& from)
{
    Value result;
    if (vm.GetClassTraitsObject().Coerce(from, result))
        to = static_cast<Instances::fl::Object*>(result.GetObject());
}

}}}   // Scaleform::GFx::AS3
}   // namespace f4m_14223d470

// @f4 0x14223d4d0
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_geom::Point *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_14223d4e0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_geom {
class Point;
} // namespace fl_geom
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_geom_PointTI;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a Point object, coercing it to that type first.  src: PC_PDB_2019 0x14223d4e0
template <>
void Convert<Instances::fl_geom::Point*, Value>(VM& vm, Instances::fl_geom::Point*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_geom_PointTI, v, from);
    to = static_cast<Instances::fl_geom::Point*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223d4e0

// @f4 0x14223d590
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_14223d5a0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_media {
class SoundTransform;
} // namespace fl_media
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_media_SoundTransformTI;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a SoundTransform object, coercing it to that type first.  src: PC_PDB_2019 0x14223d5a0
template <>
void Convert<Instances::fl_media::SoundTransform*, Value>(VM& vm, Instances::fl_media::SoundTransform*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_media_SoundTransformTI, v, from);
    to = static_cast<Instances::fl_media::SoundTransform*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223d5a0

// @f4 0x14223d5f0
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_display::Sprite *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_14223d600 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_display {
class Sprite;
} // namespace fl_display
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_display_SpriteTI;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a Sprite object, coercing it to that type first.  src: PC_PDB_2019 0x14223d600
template <>
void Convert<Instances::fl_display::Sprite*, Value>(VM& vm, Instances::fl_display::Sprite*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_display_SpriteTI, v, from);
    to = static_cast<Instances::fl_display::Sprite*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223d600

// @f4 0x14223d650
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_geom::Transform *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_14223d660 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_geom {
class Transform;
} // namespace fl_geom
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_geom_TransformTI;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a Transform object, coercing it to that type first.  src: PC_PDB_2019 0x14223d660
template <>
void Convert<Instances::fl_geom::Transform*, Value>(VM& vm, Instances::fl_geom::Transform*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_geom_TransformTI, v, from);
    to = static_cast<Instances::fl_geom::Transform*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223d660

// @f4 0x14223d6b0
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_14223d6c0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_geom {
class Vector3D;
} // namespace fl_geom
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_geom_Vector3DTI;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a Vector3D object, coercing it to that type first.  src: PC_PDB_2019 0x14223d6c0
template <>
void Convert<Instances::fl_geom::Vector3D*, Value>(VM& vm, Instances::fl_geom::Vector3D*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_geom_Vector3DTI, v, from);
    to = static_cast<Instances::fl_geom::Vector3D*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223d6c0

// @f4 0x14223d770
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_14223d780 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_vec {
class Vector_int;
} // namespace fl_vec
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_vec_Vector_intTI;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a Vector_int object, coercing it to that type first.  src: PC_PDB_2019 0x14223d780
template <>
void Convert<Instances::fl_vec::Vector_int*, Value>(VM& vm, Instances::fl_vec::Vector_int*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_vec_Vector_intTI, v, from);
    to = static_cast<Instances::fl_vec::Vector_int*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223d780

// @f4 0x14223d7d0
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_14223d7e0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;

struct TypeInfo;

namespace Instances {
namespace fl_vec {
class Vector_object;
}
}

class Value;

}
}
}

extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* self);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kThunk = 9
    };

    unsigned long Flags;
    void* pWeakProxy;
    void* VObj;
    void* Pad;

    Value() : Flags(0), pWeakProxy(nullptr) {}

    ~Value() {
        if (GetKind() > kThunk) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1F);
    }

    bool IsWeakRef() const {
        return ((Flags & 0x200) != 0);
    }

    void* GetObject() const {
        return VObj;
    }

private:
    void ReleaseWeakRef();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
}

extern const TypeInfo AS3_fl_vec_Vector_objectTI;

template <typename To, typename From>
void Convert(VM& vm, To& to, const From& from);

// src: PC_PDB_2019 0x14223d7e0
template <>
void Convert<Instances::fl_vec::Vector_object*, Value>(
    VM& vm, Instances::fl_vec::Vector_object*& to, const Value& from) {
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_vec_Vector_objectTI, v, from);
    to = static_cast<Instances::fl_vec::Vector_object*>(v.GetObject());
}

}
}
}
}   // namespace f4m_14223d7e0

// @f4 0x14223d830
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_14223d840 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_vec {
class Vector_uint;
} // namespace fl_vec
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_vec_Vector_uintTI;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a Vector_uint object, coercing it to that type first.  src: PC_PDB_2019 0x14223d840
template <>
void Convert<Instances::fl_vec::Vector_uint*, Value>(VM& vm, Instances::fl_vec::Vector_uint*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_vec_Vector_uintTI, v, from);
    to = static_cast<Instances::fl_vec::Vector_uint*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223d840

// @f4 0x142240b20
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instan   as3_marshalling.h:999
namespace f4m_142240b30 {
// Scaleform GFx AS3: coerces a value to an object of the target class through a temporary value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

}}}

extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_accessibility_AccessibilityPropertiesTI;

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);

// Coerces a value of type From to type To.
template <class From, class To>
struct Coerce
{
    Coerce(VM& vm, To& to, const From& from);
};

}

namespace Instances { namespace fl_accessibility { 
class AccessibilityProperties;
}}

// src: PC_PDB_2019 0x142240b30
template <>
Impl::Coerce<Value, Instances::fl_accessibility::AccessibilityProperties*>::Coerce(VM& vm, Instances::fl_accessibility::AccessibilityProperties*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_accessibility_AccessibilityPropertiesTI, v, from);
    to = static_cast<Instances::fl_accessibility::AccessibilityProperties*>(v.GetObject());
}

}}}
}   // namespace f4m_142240b30

// @f4 0x142240ba0
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_display::Bi   as3_marshalling.h:999
namespace f4m_142240bb0 {
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
class Object;
struct TypeInfo;
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    Value() : Flags(0), Bonus(0) {}
    ~Value() { Release(); }
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Object* GetObject() const { return pObj; }
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal();
        }
    }
private:
    void ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();   // ReleaseInternal
public:
    uint32_t Flags;
    void* Bonus;
    Object* pObj;
    void* pad18;
};
namespace Instances { namespace fl_display { class BitmapData; } }
namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
template <class From, class To>
struct Coerce {
    Coerce(VM& vm, To& to, const From& from);
};
}
}}}
extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_display_BitmapDataTI;   // fl_display::BitmapDataTI

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142240bb0
template <>
Impl::Coerce<Value, Instances::fl_display::BitmapData*>::Coerce(VM& vm, Instances::fl_display::BitmapData*& to, const Value& from) {
    Value v;
    CoerceInternal(vm, AS3_fl_display_BitmapDataTI, v, from);
    to = reinterpret_cast<Instances::fl_display::BitmapData*>(v.GetObject());
}
}   // namespace f4m_142240bb0

// @f4 0x142240c20
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_filters::   as3_marshalling.h:999
namespace f4m_142240c30 {
// Scaleform GFx AS3: coerces a value to an object of the target class through a temporary value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

}}}

extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_filters_BitmapFilterTI;

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);

// Coerces a value of type From to type To.
template <class From, class To>
struct Coerce
{
    Coerce(VM& vm, To& to, const From& from);
};

}

namespace Instances { namespace fl_filters { 
class BitmapFilter;
}}

// src: PC_PDB_2019 0x142240c30
template <>
Impl::Coerce<Value, Instances::fl_filters::BitmapFilter*>::Coerce(VM& vm, Instances::fl_filters::BitmapFilter*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_filters_BitmapFilterTI, v, from);
    to = static_cast<Instances::fl_filters::BitmapFilter*>(v.GetObject());
}

}}}
}   // namespace f4m_142240c30

// @f4 0x142240ca0
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_geom::Colo   as3_marshalling.h:999
namespace f4m_142240cb0 {
// Scaleform GFx AS3: coerces a value to an object of the target class through a temporary value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

}}}

extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_geom_ColorTransformTI;

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);

// Coerces a value of type From to type To.
template <class From, class To>
struct Coerce
{
    Coerce(VM& vm, To& to, const From& from);
};

}

namespace Instances { namespace fl_geom { 
class ColorTransform;
}}

// src: PC_PDB_2019 0x142240cb0
template <>
Impl::Coerce<Value, Instances::fl_geom::ColorTransform*>::Coerce(VM& vm, Instances::fl_geom::ColorTransform*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_geom_ColorTransformTI, v, from);
    to = static_cast<Instances::fl_geom::ColorTransform*>(v.GetObject());
}

}}}
}   // namespace f4m_142240cb0

// @f4 0x142240d20
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_display:   as3_marshalling.h:999
namespace f4m_142240d30 {
// Scaleform GFx AS3: coerces a value to an object of the target class through a temporary value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

}}}

extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_display_DisplayObjectTI;

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);

// Coerces a value of type From to type To.
template <class From, class To>
struct Coerce
{
    Coerce(VM& vm, To& to, const From& from);
};

}

namespace Instances { namespace fl_display { 
class DisplayObject;
}}

// src: PC_PDB_2019 0x142240d30
template <>
Impl::Coerce<Value, Instances::fl_display::DisplayObject*>::Coerce(VM& vm, Instances::fl_display::DisplayObject*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_display_DisplayObjectTI, v, from);
    to = static_cast<Instances::fl_display::DisplayObject*>(v.GetObject());
}

}}}
}   // namespace f4m_142240d30

// @f4 0x142240da0
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_system::LoaderContext *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_system::L   as3_marshalling.h:999
namespace f4m_142240db0 {
// Scaleform GFx AS3: coerces a value to an object of the target class through a temporary value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

}}}

extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_system_LoaderContextTI;

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);

// Coerces a value of type From to type To.
template <class From, class To>
struct Coerce
{
    Coerce(VM& vm, To& to, const From& from);
};

}

namespace Instances { namespace fl_system { 
class LoaderContext;
}}

// src: PC_PDB_2019 0x142240db0
template <>
Impl::Coerce<Value, Instances::fl_system::LoaderContext*>::Coerce(VM& vm, Instances::fl_system::LoaderContext*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_system_LoaderContextTI, v, from);
    to = static_cast<Instances::fl_system::LoaderContext*>(v.GetObject());
}

}}}
}   // namespace f4m_142240db0

// @f4 0x142240e20
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_geom::Matrix *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_geom::Matrix *>   as3_marshalling.h:999
namespace f4m_142240e30 {
// Scaleform GFx AS3: coerces a value to an object of the target class through a temporary value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

}}}

extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_geom_MatrixTI;

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);

// Coerces a value of type From to type To.
template <class From, class To>
struct Coerce
{
    Coerce(VM& vm, To& to, const From& from);
};

}

namespace Instances { namespace fl_geom { 
class Matrix;
}}

// src: PC_PDB_2019 0x142240e30
template <>
Impl::Coerce<Value, Instances::fl_geom::Matrix*>::Coerce(VM& vm, Instances::fl_geom::Matrix*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_geom_MatrixTI, v, from);
    to = static_cast<Instances::fl_geom::Matrix*>(v.GetObject());
}

}}}
}   // namespace f4m_142240e30

// @f4 0x142240f20
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_geom::Point *>   as3_marshalling.h:999
namespace f4m_142240f30 {
// Scaleform GFx AS3: coerces a value to an object of the target class through a temporary value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

}}}

extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_geom_PointTI;

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);

// Coerces a value of type From to type To.
template <class From, class To>
struct Coerce
{
    Coerce(VM& vm, To& to, const From& from);
};

}

namespace Instances { namespace fl_geom { 
class Point;
}}

// src: PC_PDB_2019 0x142240f30
template <>
Impl::Coerce<Value, Instances::fl_geom::Point*>::Coerce(VM& vm, Instances::fl_geom::Point*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_geom_PointTI, v, from);
    to = static_cast<Instances::fl_geom::Point*>(v.GetObject());
}

}}}
}   // namespace f4m_142240f30

// @f4 0x142240fa0
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle   as3_marshalling.h:999
namespace f4m_142240fb0 {
// Scaleform GFx AS3: coerces a value to an object of the target class through a temporary value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

}}}

extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_geom_RectangleTI;

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);

// Coerces a value of type From to type To.
template <class From, class To>
struct Coerce
{
    Coerce(VM& vm, To& to, const From& from);
};

}

namespace Instances { namespace fl_geom { 
class Rectangle;
}}

// src: PC_PDB_2019 0x142240fb0
template <>
Impl::Coerce<Value, Instances::fl_geom::Rectangle*>::Coerce(VM& vm, Instances::fl_geom::Rectangle*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_geom_RectangleTI, v, from);
    to = static_cast<Instances::fl_geom::Rectangle*>(v.GetObject());
}

}}}
}   // namespace f4m_142240fb0

// @f4 0x142241020
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_media::SoundTransform *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_media::So   as3_marshalling.h:999
namespace f4m_142241030 {
// Scaleform GFx AS3: coerces a value to an object of the target class through a temporary value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

}}}

extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_media_SoundTransformTI;

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);

// Coerces a value of type From to type To.
template <class From, class To>
struct Coerce
{
    Coerce(VM& vm, To& to, const From& from);
};

}

namespace Instances { namespace fl_media { 
class SoundTransform;
}}

// src: PC_PDB_2019 0x142241030
template <>
Impl::Coerce<Value, Instances::fl_media::SoundTransform*>::Coerce(VM& vm, Instances::fl_media::SoundTransform*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_media_SoundTransformTI, v, from);
    to = static_cast<Instances::fl_media::SoundTransform*>(v.GetObject());
}

}}}
}   // namespace f4m_142241030

// @f4 0x1422410a0
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_display::Sprite *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_display::Sprite   as3_marshalling.h:999
namespace f4m_1422410b0 {
// Scaleform GFx AS3: coerces a value to an object of the target class through a temporary value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

}}}

extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_display_SpriteTI;

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);

// Coerces a value of type From to type To.
template <class From, class To>
struct Coerce
{
    Coerce(VM& vm, To& to, const From& from);
};

}

namespace Instances { namespace fl_display { 
class Sprite;
}}

// src: PC_PDB_2019 0x1422410b0
template <>
Impl::Coerce<Value, Instances::fl_display::Sprite*>::Coerce(VM& vm, Instances::fl_display::Sprite*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_display_SpriteTI, v, from);
    to = static_cast<Instances::fl_display::Sprite*>(v.GetObject());
}

}}}
}   // namespace f4m_1422410b0

// @f4 0x142241120
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_geom::Transform *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_geom::Transform   as3_marshalling.h:999
namespace f4m_142241130 {
// Scaleform GFx AS3: coerces a value to an object of the target class through a temporary value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

}}}

extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_geom_TransformTI;

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);

// Coerces a value of type From to type To.
template <class From, class To>
struct Coerce
{
    Coerce(VM& vm, To& to, const From& from);
};

}

namespace Instances { namespace fl_geom { 
class Transform;
}}

// src: PC_PDB_2019 0x142241130
template <>
Impl::Coerce<Value, Instances::fl_geom::Transform*>::Coerce(VM& vm, Instances::fl_geom::Transform*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_geom_TransformTI, v, from);
    to = static_cast<Instances::fl_geom::Transform*>(v.GetObject());
}

}}}
}   // namespace f4m_142241130

// @f4 0x142241220
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_vec::Vector_double *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_vec::Vector_   as3_marshalling.h:999
namespace f4m_142241230 {
// Scaleform GFx AS3: coerces a value to an object of the target class through a temporary value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

}}}

extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_vec_Vector_doubleTI;

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);

// Coerces a value of type From to type To.
template <class From, class To>
struct Coerce
{
    Coerce(VM& vm, To& to, const From& from);
};

}

namespace Instances { namespace fl_vec { 
class Vector_double;
}}

// src: PC_PDB_2019 0x142241230
template <>
Impl::Coerce<Value, Instances::fl_vec::Vector_double*>::Coerce(VM& vm, Instances::fl_vec::Vector_double*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_vec_Vector_doubleTI, v, from);
    to = static_cast<Instances::fl_vec::Vector_double*>(v.GetObject());
}

}}}
}   // namespace f4m_142241230

// @f4 0x1422412a0
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_vec::Vector_int *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_vec::Vector_int   as3_marshalling.h:999
namespace f4m_1422412b0 {
// Scaleform GFx AS3: coerces a value to an object of the target class through a temporary value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

}}}

extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_vec_Vector_intTI;

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);

// Coerces a value of type From to type To.
template <class From, class To>
struct Coerce
{
    Coerce(VM& vm, To& to, const From& from);
};

}

namespace Instances { namespace fl_vec { 
class Vector_int;
}}

// src: PC_PDB_2019 0x1422412b0
template <>
Impl::Coerce<Value, Instances::fl_vec::Vector_int*>::Coerce(VM& vm, Instances::fl_vec::Vector_int*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_vec_Vector_intTI, v, from);
    to = static_cast<Instances::fl_vec::Vector_int*>(v.GetObject());
}

}}}
}   // namespace f4m_1422412b0

// @f4 0x142241320
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_vec::Vector_   as3_marshalling.h:999
namespace f4m_142241330 {
// Scaleform GFx AS3: coerces a value to an object of the target class through a temporary value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

}}}

extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_vec_Vector_objectTI;

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);

// Coerces a value of type From to type To.
template <class From, class To>
struct Coerce
{
    Coerce(VM& vm, To& to, const From& from);
};

}

namespace Instances { namespace fl_vec { 
class Vector_object;
}}

// src: PC_PDB_2019 0x142241330
template <>
Impl::Coerce<Value, Instances::fl_vec::Vector_object*>::Coerce(VM& vm, Instances::fl_vec::Vector_object*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_vec_Vector_objectTI, v, from);
    to = static_cast<Instances::fl_vec::Vector_object*>(v.GetObject());
}

}}}
}   // namespace f4m_142241330

// @f4 0x1422413a0
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_vec::Vector_ui   as3_marshalling.h:999
namespace f4m_1422413b0 {
// Scaleform GFx AS3: coerces a value to an object of the target class through a temporary value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

}}}

extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_vec_Vector_uintTI;

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);

// Coerces a value of type From to type To.
template <class From, class To>
struct Coerce
{
    Coerce(VM& vm, To& to, const From& from);
};

}

namespace Instances { namespace fl_vec { 
class Vector_uint;
}}

// src: PC_PDB_2019 0x1422413b0
template <>
Impl::Coerce<Value, Instances::fl_vec::Vector_uint*>::Coerce(VM& vm, Instances::fl_vec::Vector_uint*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_vec_Vector_uintTI, v, from);
    to = static_cast<Instances::fl_vec::Vector_uint*>(v.GetObject());
}

}}}
}   // namespace f4m_1422413b0

// @f4 0x142241420
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx:   as3_marshalling.h:683
namespace f4m_142241430 {
// Scaleform GFx AS3: stores an object reference in a value; the by-value reference is released on return.

namespace Scaleform { namespace GFx { namespace AS3 {

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Object : public GASRefCountBase
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object; a pointer with the low bit set is a weak reference that is not
// counted.
template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) != 0)
                pObject = reinterpret_cast<T*>(reinterpret_cast<size_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Impl {

// Converts From to To without checking the type.
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

}

namespace Instances { namespace fl_accessibility { 
class AccessibilityProperties : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x142241430
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_accessibility::AccessibilityProperties>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_accessibility::AccessibilityProperties> from)
{
    to.AS3_Value_AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace f4m_142241430

// @f4 0x142241490
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Sc   as3_marshalling.h:683
namespace f4m_1422414a0 {
// Scaleform GFx AS3: stores an object reference in a value; the by-value reference is released on return.

namespace Scaleform { namespace GFx { namespace AS3 {

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Object : public GASRefCountBase
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object; a pointer with the low bit set is a weak reference that is not
// counted.
template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) != 0)
                pObject = reinterpret_cast<T*>(reinterpret_cast<size_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Impl {

// Converts From to To without checking the type.
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

}

namespace Instances { namespace fl_system { 
class ApplicationDomain : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x1422414a0
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_system::ApplicationDomain>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_system::ApplicationDomain> from)
{
    to.AS3_Value_AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace f4m_1422414a0

// @f4 0x142241500
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::BitmapData>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scalefor   as3_marshalling.h:683
namespace f4m_142241510 {
// Scaleform GFx AS3: stores an object reference in a value; the by-value reference is released on return.

namespace Scaleform { namespace GFx { namespace AS3 {

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Object : public GASRefCountBase
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object; a pointer with the low bit set is a weak reference that is not
// counted.
template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) != 0)
                pObject = reinterpret_cast<T*>(reinterpret_cast<size_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Impl {

// Converts From to To without checking the type.
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

}

namespace Instances { namespace fl_display { 
class BitmapData : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x142241510
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_display::BitmapData>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_display::BitmapData> from)
{
    to.AS3_Value_AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace f4m_142241510

// @f4 0x142241570
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::   as3_marshalling.h:683
namespace f4m_142241580 {
// Scaleform GFx AS3: stores an object reference in a value; the by-value reference is released on return.

namespace Scaleform { namespace GFx { namespace AS3 {

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Object : public GASRefCountBase
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object; a pointer with the low bit set is a weak reference that is not
// counted.
template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) != 0)
                pObject = reinterpret_cast<T*>(reinterpret_cast<size_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Impl {

// Converts From to To without checking the type.
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

}

namespace Instances { namespace fl_utils { 
class ByteArray : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x142241580
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_utils::ByteArray>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_utils::ByteArray> from)
{
    to.AS3_Value_AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace f4m_142241580

// @f4 0x1422415e0
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scale   as3_marshalling.h:683
namespace f4m_1422415f0 {
// Scaleform GFx AS3: stores an object reference in a value; the by-value reference is released on return.

namespace Scaleform { namespace GFx { namespace AS3 {

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Object : public GASRefCountBase
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object; a pointer with the low bit set is a weak reference that is not
// counted.
template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) != 0)
                pObject = reinterpret_cast<T*>(reinterpret_cast<size_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Impl {

// Converts From to To without checking the type.
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

}

namespace Instances { namespace fl_display { 
class DisplayObject : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x1422415f0
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_display::DisplayObject>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_display::DisplayObject> from)
{
    to.AS3_Value_AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace f4m_1422415f0

// @f4 0x142241650
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::S   as3_marshalling.h:683
namespace f4m_142241660 {
// Scaleform GFx AS3: stores an object reference in a value; the by-value reference is released on return.

namespace Scaleform { namespace GFx { namespace AS3 {

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Object : public GASRefCountBase
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object; a pointer with the low bit set is a weak reference that is not
// counted.
template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) != 0)
                pObject = reinterpret_cast<T*>(reinterpret_cast<size_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Impl {

// Converts From to To without checking the type.
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

}

namespace Instances { namespace fl_display { 
class DisplayObjectContainer : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x142241660
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_display::DisplayObjectContainer>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_display::DisplayObjectContainer> from)
{
    to.AS3_Value_AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace f4m_142241660

// @f4 0x1422416c0
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scal   as3_marshalling.h:683
namespace f4m_1422416d0 {
// Scaleform GFx AS3: stores an object reference in a value; the by-value reference is released on return.

namespace Scaleform { namespace GFx { namespace AS3 {

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Object : public GASRefCountBase
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object; a pointer with the low bit set is a weak reference that is not
// counted.
template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) != 0)
                pObject = reinterpret_cast<T*>(reinterpret_cast<size_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Impl {

// Converts From to To without checking the type.
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

}

namespace Instances { namespace fl_events { 
class EventDispatcher : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x1422416d0
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_events::EventDispatcher>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_events::EventDispatcher> from)
{
    to.AS3_Value_AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace f4m_1422416d0

// @f4 0x1422417a0
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Loader>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::G   as3_marshalling.h:683
namespace f4m_1422417b0 {
// Scaleform GFx AS3: stores an object reference in a value; the by-value reference is released on return.

namespace Scaleform { namespace GFx { namespace AS3 {

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Object : public GASRefCountBase
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object; a pointer with the low bit set is a weak reference that is not
// counted.
template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) != 0)
                pObject = reinterpret_cast<T*>(reinterpret_cast<size_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Impl {

// Converts From to To without checking the type.
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

}

namespace Instances { namespace fl_display { 
class Loader : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x1422417b0
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_display::Loader>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_display::Loader> from)
{
    to.AS3_Value_AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace f4m_1422417b0

// @f4 0x142241810
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scalefor   as3_marshalling.h:683
namespace f4m_142241820 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int Stat>
			class RefCountBaseGC
			{
			public:
				void AddRef() { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
				void Release()
				{
					if ((RefCount & 0x3FFFFF) != 0) {
						--RefCount;
						ReleaseInternal();
					}
				}
				uint8_t unk00[0x20];
				uint32_t RefCount;  // 20

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl { class Object : public RefCountBaseGC<328> {}; }
				namespace fl_display { class LoaderInfo : public fl::Object {}; }
			}

			template <class T>
			class SPtr
			{
			public:
				SPtr(const SPtr& other) : pObject(other.pObject)
				{
					if (pObject)
						pObject->AddRef();
				}
				~SPtr()
				{
					if (pObject) {
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
				T* GetPtr() const { return pObject; }
				T* pObject;
			};

			class Value
			{
			public:
				void AS3_Value_AssignUnsafe(Instances::fl::Object* obj);  // AssignUnsafe
			};

			namespace Impl
			{
				template <class To, class From>
				struct ConvertUnsafe
				{
					ConvertUnsafe(Value& to, To from);
				};

				// src: PC_PDB_2019 0x142241820
				template <>
				ConvertUnsafe<SPtr<Instances::fl_display::LoaderInfo>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_display::LoaderInfo> from)
				{
					to.AS3_Value_AssignUnsafe(from.GetPtr());
				}
			}
		}
	}
}
}   // namespace f4m_142241820

// @f4 0x1422418f0
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::G   as3_marshalling.h:683
namespace f4m_142241900 {
// Scaleform GFx AS3: stores an object reference in a value; the by-value reference is released on return.

namespace Scaleform { namespace GFx { namespace AS3 {

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Object : public GASRefCountBase
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object; a pointer with the low bit set is a weak reference that is not
// counted.
template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) != 0)
                pObject = reinterpret_cast<T*>(reinterpret_cast<size_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Impl {

// Converts From to To without checking the type.
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

}

namespace Instances { namespace fl_geom { 
class Rectangle : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x142241900
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_geom::Rectangle>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_geom::Rectangle> from)
{
    to.AS3_Value_AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace f4m_142241900

// @f4 0x142241960
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Scene>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GF   as3_marshalling.h:683
namespace f4m_142241970 {
// Scaleform GFx AS3: stores an object reference in a value; the by-value reference is released on return.

namespace Scaleform { namespace GFx { namespace AS3 {

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Object : public GASRefCountBase
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object; a pointer with the low bit set is a weak reference that is not
// counted.
template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) != 0)
                pObject = reinterpret_cast<T*>(reinterpret_cast<size_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Impl {

// Converts From to To without checking the type.
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

}

namespace Instances { namespace fl_display { 
class Scene : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x142241970
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_display::Scene>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_display::Scene> from)
{
    to.AS3_Value_AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace f4m_142241970

// @f4 0x1422419d0
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scalef   as3_marshalling.h:683
namespace f4m_1422419e0 {
// Scaleform GFx AS3: stores an object reference in a value; the by-value reference is released on return.

namespace Scaleform { namespace GFx { namespace AS3 {

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Object : public GASRefCountBase
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object; a pointer with the low bit set is a weak reference that is not
// counted.
template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) != 0)
                pObject = reinterpret_cast<T*>(reinterpret_cast<size_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Impl {

// Converts From to To without checking the type.
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

}

namespace Instances { namespace fl_media { 
class SoundTransform : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x1422419e0
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_media::SoundTransform>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_media::SoundTransform> from)
{
    to.AS3_Value_AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace f4m_1422419e0

// @f4 0x142241a40
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Sprite>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::G   as3_marshalling.h:683
namespace f4m_142241a50 {
// Scaleform GFx AS3: stores an object reference in a value; the by-value reference is released on return.

namespace Scaleform { namespace GFx { namespace AS3 {

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Object : public GASRefCountBase
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object; a pointer with the low bit set is a weak reference that is not
// counted.
template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) != 0)
                pObject = reinterpret_cast<T*>(reinterpret_cast<size_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Impl {

// Converts From to To without checking the type.
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

}

namespace Instances { namespace fl_display { 
class Sprite : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x142241a50
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_display::Sprite>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_display::Sprite> from)
{
    to.AS3_Value_AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace f4m_142241a50

// @f4 0x142241ab0
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Stage>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GF   as3_marshalling.h:683
namespace f4m_142241ac0 {
// Scaleform GFx AS3: stores an object reference in a value; the by-value reference is released on return.

namespace Scaleform { namespace GFx { namespace AS3 {

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Object : public GASRefCountBase
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object; a pointer with the low bit set is a weak reference that is not
// counted.
template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) != 0)
                pObject = reinterpret_cast<T*>(reinterpret_cast<size_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Impl {

// Converts From to To without checking the type.
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

}

namespace Instances { namespace fl_display { 
class Stage : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x142241ac0
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_display::Stage>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_display::Stage> from)
{
    to.AS3_Value_AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace f4m_142241ac0

// @f4 0x142241b20
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform   as3_marshalling.h:683
namespace f4m_142241b30 {
// Scaleform GFx AS3: stores an object reference in a value; the by-value reference is released on return.

namespace Scaleform { namespace GFx { namespace AS3 {

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Object : public GASRefCountBase
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object; a pointer with the low bit set is a weak reference that is not
// counted.
template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) != 0)
                pObject = reinterpret_cast<T*>(reinterpret_cast<size_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Impl {

// Converts From to To without checking the type.
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

}

namespace Instances { namespace fl_text { 
class TextSnapshot : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x142241b30
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_text::TextSnapshot>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_text::TextSnapshot> from)
{
    to.AS3_Value_AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace f4m_142241b30

// @f4 0x142241b90
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Transform>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::G   as3_marshalling.h:683
namespace f4m_142241ba0 {
// Scaleform GFx AS3: stores an object reference in a value; the by-value reference is released on return.

namespace Scaleform { namespace GFx { namespace AS3 {

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Object : public GASRefCountBase
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object; a pointer with the low bit set is a weak reference that is not
// counted.
template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) != 0)
                pObject = reinterpret_cast<T*>(reinterpret_cast<size_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Impl {

// Converts From to To without checking the type.
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

}

namespace Instances { namespace fl_geom { 
class Transform : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x142241ba0
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_geom::Transform>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_geom::Transform> from)
{
    to.AS3_Value_AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace f4m_142241ba0

// @f4 0x142241c00
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GF   as3_marshalling.h:683
namespace f4m_142241c10 {
// Scaleform GFx AS3: stores an object reference in a value; the by-value reference is released on return.

namespace Scaleform { namespace GFx { namespace AS3 {

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Object : public GASRefCountBase
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object; a pointer with the low bit set is a weak reference that is not
// counted.
template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) != 0)
                pObject = reinterpret_cast<T*>(reinterpret_cast<size_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Impl {

// Converts From to To without checking the type.
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

}

namespace Instances { namespace fl_geom { 
class Vector3D : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x142241c10
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_geom::Vector3D>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_geom::Vector3D> from)
{
    to.AS3_Value_AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace f4m_142241c10

// @f4 0x142241c70
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::   as3_marshalling.h:683
namespace f4m_142241c80 {
// Scaleform GFx AS3: stores an object reference in a value; the by-value reference is released on return.

namespace Scaleform { namespace GFx { namespace AS3 {

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Object : public GASRefCountBase
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object; a pointer with the low bit set is a weak reference that is not
// counted.
template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) != 0)
                pObject = reinterpret_cast<T*>(reinterpret_cast<size_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void AS3_Value_AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Impl {

// Converts From to To without checking the type.
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

}

namespace Instances { namespace fl_vec { 
class Vector_uint : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x142241c80
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_vec::Vector_uint>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_vec::Vector_uint> from)
{
    to.AS3_Value_AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace f4m_142241c80

// @f4 0x1422430e0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_media::SoundTransform *>::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instanc   as3_marshalling.h:2268
namespace f4m_1422430f0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Object;

// A script value: the kind in the low five bits of Flags, bit 9 marks a weak reference.
class Value {
public:
    enum KindType { kUndefined, kLastPlainKind = 9 };
    enum { kKindMask = 0x1f };

    Value() : Flags(0), Bonus(0) {}
    ~Value() { Release(); }

    KindType GetKind() const { return (KindType)(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kLastPlainKind; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Object* GetObject() const { return VObj; }

    void Release()
    {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal();
        }
    }

private:
    void ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();    // releases a strong reference

public:
    unsigned long Flags;
    void* Bonus;
    Object* VObj;
    void* unk18;
};

struct TypeInfo;
class VM;

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

namespace Instances { namespace fl_media { class SoundTransform; } }

// The class type of flash.media.SoundTransform.
extern const TypeInfo AS3_fl_media_SoundTransformTI;

// Default values of the arguments of a thunked call.
template <typename T1>
struct DefArgs1 {
    T1 d0;
};

// Holds the VM and the result slot of a thunked call.
template <typename R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, R& result) : vm(vm), Result(result) {}

    VM& vm;
    R& Result;
};

// Reads the first argument of a thunked call as an instance pointer, or keeps its default when it is missing.
template <typename R, typename T1>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs1<T1>& da)
        : UnboxArgV0<R>(vm, result)
        , a0(da.d0)
    {
        if (argc > 0)
        {
            Value v;
            Impl::CoerceInternal(vm, AS3_fl_media_SoundTransformTI, v, argv[0]);
            a0 = (T1)v.GetObject();
        }
    }

    T1 a0;
};

// src: PC_PDB_2019 0x1422430f0
template UnboxArgV1<const Value, Instances::fl_media::SoundTransform*>::UnboxArgV1(VM&, Value&, unsigned, const Value*, const DefArgs1<Instances::fl_media::SoundTransform*>&);

} } }
}   // namespace f4m_1422430f0

// @f4 0x142243320
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *>::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances:   as3_marshalling.h:2268
namespace f4m_142243330 {
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
class Object;
struct TypeInfo;
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    Value() : Flags(0), Bonus(0) {}
    ~Value() { Release(); }
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Object* GetObject() const { return pObj; }
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal();
        }
    }
private:
    void ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();   // ReleaseInternal
public:
    uint32_t Flags;
    void* Bonus;
    Object* pObj;
    void* pad18;
};
namespace Instances { namespace fl_vec { class Vector_object; } }
namespace Impl { void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value); }
}}}
extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_vec_Vector_objectTI;   // fl_vec::Vector_objectTI
namespace Scaleform { namespace GFx { namespace AS3 {
inline void ConvertVecObj(VM& vm, Instances::fl_vec::Vector_object*& to, const Value& from) {
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_vec_Vector_objectTI, v, from);
    to = reinterpret_cast<Instances::fl_vec::Vector_object*>(v.GetObject());
}
template <class T> struct DefArgs1 { T d0; };
template <class T> class UnboxArgV0;
template <>
class UnboxArgV0<const Value> {
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result) {}
    VM& vm;          // 00
    Value& result;   // 08
};
template <class T, class A0>
class UnboxArgV1 : public UnboxArgV0<T> {
public:
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs1<A0>& da) : UnboxArgV0<T>(vm, result), a0(da.d0) {
        if (argc > 0)
            ConvertVecObj(vm, a0, argv[0]);
    }
    A0 a0;   // 10
};
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142243330
template UnboxArgV1<const Value, Instances::fl_vec::Vector_object*>::UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs1<Instances::fl_vec::Vector_object*>& da);
}   // namespace f4m_142243330

// @f4 0x1422433b0
// Scaleform::GFx::AS3::UnboxArgV1<long,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *>::UnboxArgV1<long,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *>   as3_marshalling.h:2268
namespace f4m_1422433c0 {
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
class Object;
struct TypeInfo;
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    Value() : Flags(0), Bonus(0) {}
    ~Value() { Release(); }
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Object* GetObject() const { return pObj; }
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal();
        }
    }
private:
    void ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();   // ReleaseInternal
public:
    uint32_t Flags;
    void* Bonus;
    Object* pObj;
    void* pad18;
};
namespace Instances { namespace fl_display { class BitmapData; } }
namespace Impl { void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value); }
}}}
extern const Scaleform::GFx::AS3::TypeInfo AS3_fl_display_BitmapDataTI;   // fl_display::BitmapDataTI
namespace Scaleform { namespace GFx { namespace AS3 {
inline void ConvertBmpData(VM& vm, Instances::fl_display::BitmapData*& to, const Value& from) {
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_display_BitmapDataTI, v, from);
    to = reinterpret_cast<Instances::fl_display::BitmapData*>(v.GetObject());
}
template <class T> struct DefArgs1 { T d0; };
template <class T> class UnboxArgV0;
template <>
class UnboxArgV0<long> {
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r(0) {}
    VM& vm;          // 00
    Value& result;   // 08
    long r;          // 10
};
template <class T, class A0>
class UnboxArgV1 : public UnboxArgV0<T> {
public:
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs1<A0>& da) : UnboxArgV0<T>(vm, result), a0(da.d0) {
        if (argc > 0)
            ConvertBmpData(vm, a0, argv[0]);
    }
    A0 a0;   // 18
};
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422433c0
template UnboxArgV1<long, Instances::fl_display::BitmapData*>::UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs1<Instances::fl_display::BitmapData*>& da);
}   // namespace f4m_1422433c0

// @f4 0x142243a00
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::UnboxArgV1<Scaleform::GFx::A   as3_marshalling.h:2268
namespace f4m_142243a10 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo {};
class Value;

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

namespace Instances {
namespace fl_geom {
class Rectangle;
}
namespace fl_display {
class DisplayObject;
}
}

template <typename T>
class SPtr {
public:
    T* pObject;
    SPtr() : pObject(0) {}
};

template <typename T1>
struct DefArgs1 {
    T1 v1;
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* v);
extern Scaleform::GFx::AS3::TypeInfo AS3_fl_display_DisplayObjectTI;

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags;
    void* Bonus;
    void* VObj;
    void* VObj2;

    Value() : Flags(0), Bonus(0) {}
    ~Value() {
        int kind = static_cast<int>(Flags & 0x1f);
        if (kind > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return ((Flags & 0x200) >> 9) != 0;
    }

private:
    void ReleaseWeakRef();
};

template <typename R, typename A1>
class UnboxArgV1 {
public:
    VM* vm;
    Value* result;
    R res;
    A1 v1;

    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<A1>& da);
};

// src: PC_PDB_2019 0x142243a10
template <>
UnboxArgV1<SPtr<Instances::fl_geom::Rectangle>, Instances::fl_display::DisplayObject*>::UnboxArgV1(
    VM& vm,
    Value& result,
    unsigned int argc,
    const Value* argv,
    const DefArgs1<Instances::fl_display::DisplayObject*>& da)
    : vm(&vm), result(&result), res(), v1(da.v1) {
    if (argc != 0) {
        Value coerced;
        Impl::CoerceInternal(vm, AS3_fl_display_DisplayObjectTI, coerced, argv[0]);
        v1 = static_cast<Instances::fl_display::DisplayObject*>(coerced.VObj);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142243a10

// @f4 0x1422440b0
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3::Instances::fl_geom::Matrix *>::UnboxArgV2<Scaleform::GFx   as3_marshalling.h:2342
namespace f4m_1422440c0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
}
}
}

extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* self);

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct TypeInfo {};

class VM {
public:
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    void* ValLo;
    uint64_t ValHi;

    Value() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    inline ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

private:
    void ReleaseWeakRef();
};

extern "C" const Scaleform::GFx::AS3::TypeInfo AS3_fl_display_BitmapDataTI;
extern "C" const Scaleform::GFx::AS3::TypeInfo AS3_fl_geom_MatrixTI;

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

namespace Instances {
namespace fl_display {
class BitmapData;
}
namespace fl_geom {
class Matrix;
}
}  // namespace Instances

template <class T1, class T2>
struct DefArgs2 {
    T1 a1;
    T2 a2;
};

template <class R, class T1, class T2>
struct UnboxArgV2 {
    VM* vm;
    Value* result;
    T1 a1;
    T2 a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
};

// src: PC_PDB_2019 0x1422440c0
template <>
UnboxArgV2<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Matrix*>::UnboxArgV2(
    VM& v,
    Value& r,
    unsigned int argc,
    const Value* argv,
    const DefArgs2<Instances::fl_display::BitmapData*, Instances::fl_geom::Matrix*>& da)
    : vm(&v), result(&r), a1(da.a1) {
    if (argc != 0) {
        Value tmp;
        Impl::CoerceInternal(v, AS3_fl_display_BitmapDataTI, tmp, argv[0]);
        a1 = static_cast<Instances::fl_display::BitmapData*>(tmp.ValLo);
    }
    a2 = da.a2;
    if (!v.ExceptionThrown && argc > 1) {
        Value tmp;
        Impl::CoerceInternal(v, AS3_fl_geom_MatrixTI, tmp, argv[1]);
        a2 = static_cast<Instances::fl_geom::Matrix*>(tmp.ValLo);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422440c0

// @f4 0x1422441d0
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::UnboxArgV2<Scaleform::   as3_marshalling.h:2342
namespace f4m_1422441e0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
}
}
}

extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* self);

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct TypeInfo {};

class VM {
public:
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    void* ValLo;
    uint64_t ValHi;

    Value() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    inline ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

private:
    void ReleaseWeakRef();
};

extern "C" const Scaleform::GFx::AS3::TypeInfo AS3_fl_display_BitmapDataTI;
extern "C" const Scaleform::GFx::AS3::TypeInfo AS3_fl_geom_RectangleTI;

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

namespace Instances {
namespace fl_display {
class BitmapData;
}
namespace fl_geom {
class Rectangle;
}
}  // namespace Instances

template <class T1, class T2>
struct DefArgs2 {
    T1 a1;
    T2 a2;
};

template <class R, class T1, class T2>
struct UnboxArgV2 {
    VM* vm;
    Value* result;
    T1 a1;
    T2 a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
};

// src: PC_PDB_2019 0x1422441e0
template <>
UnboxArgV2<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*>::UnboxArgV2(
    VM& v,
    Value& r,
    unsigned int argc,
    const Value* argv,
    const DefArgs2<Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*>& da)
    : vm(&v), result(&r), a1(da.a1) {
    if (argc != 0) {
        Value tmp;
        Impl::CoerceInternal(v, AS3_fl_display_BitmapDataTI, tmp, argv[0]);
        a1 = static_cast<Instances::fl_display::BitmapData*>(tmp.ValLo);
    }
    a2 = da.a2;
    if (!v.ExceptionThrown && argc > 1) {
        Value tmp;
        Impl::CoerceInternal(v, AS3_fl_geom_RectangleTI, tmp, argv[1]);
        a2 = static_cast<Instances::fl_geom::Rectangle*>(tmp.ValLo);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422441e0

// @f4 0x1422442f0
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *,Scaleform::GFx::AS3::Instances::fl_system::LoaderContext *>::UnboxArgV2<Scalefor   as3_marshalling.h:2342
namespace f4m_142244300 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
}
}
}

extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* self);

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct TypeInfo {};

class VM {
public:
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    void* ValLo;
    uint64_t ValHi;

    Value() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    inline ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

private:
    void ReleaseWeakRef();
};

extern "C" const Scaleform::GFx::AS3::TypeInfo AS3_fl_utils_ByteArrayTI;
extern "C" const Scaleform::GFx::AS3::TypeInfo AS3_fl_system_LoaderContextTI;

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

namespace Instances {
namespace fl_utils {
class ByteArray;
}
namespace fl_system {
class LoaderContext;
}
}  // namespace Instances

template <class T1, class T2>
struct DefArgs2 {
    T1 a1;
    T2 a2;
};

template <class R, class T1, class T2>
struct UnboxArgV2 {
    VM* vm;
    Value* result;
    T1 a1;
    T2 a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
};

// src: PC_PDB_2019 0x142244300
template <>
UnboxArgV2<const Value, Instances::fl_utils::ByteArray*, Instances::fl_system::LoaderContext*>::UnboxArgV2(
    VM& v,
    Value& r,
    unsigned int argc,
    const Value* argv,
    const DefArgs2<Instances::fl_utils::ByteArray*, Instances::fl_system::LoaderContext*>& da)
    : vm(&v), result(&r), a1(da.a1) {
    if (argc != 0) {
        Value tmp;
        Impl::CoerceInternal(v, AS3_fl_utils_ByteArrayTI, tmp, argv[0]);
        a1 = static_cast<Instances::fl_utils::ByteArray*>(tmp.ValLo);
    }
    a2 = da.a2;
    if (!v.ExceptionThrown && argc > 1) {
        Value tmp;
        Impl::CoerceInternal(v, AS3_fl_system_LoaderContextTI, tmp, argv[1]);
        a2 = static_cast<Instances::fl_system::LoaderContext*>(tmp.ValLo);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142244300

// @f4 0x1422444e0
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::UnboxArgV2<S   as3_marshalling.h:2342
namespace f4m_1422444f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
}
}
}

extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* self);

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct TypeInfo {};

class VM {
public:
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    void* ValLo;
    uint64_t ValHi;

    Value() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    inline ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

private:
    void ReleaseWeakRef();
};

extern "C" const Scaleform::GFx::AS3::TypeInfo AS3_fl_display_DisplayObjectTI;
extern "C" const Scaleform::GFx::AS3::TypeInfo AS3_fl_display_DisplayObjectTI;

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

namespace Instances {
namespace fl_display {
class DisplayObject;
}
}  // namespace Instances

template <class T1, class T2>
struct DefArgs2 {
    T1 a1;
    T2 a2;
};

template <class R, class T1, class T2>
struct UnboxArgV2 {
    VM* vm;
    Value* result;
    T1 a1;
    T2 a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
};

// src: PC_PDB_2019 0x1422444f0
template <>
UnboxArgV2<const Value, Instances::fl_display::DisplayObject*, Instances::fl_display::DisplayObject*>::UnboxArgV2(
    VM& v,
    Value& r,
    unsigned int argc,
    const Value* argv,
    const DefArgs2<Instances::fl_display::DisplayObject*, Instances::fl_display::DisplayObject*>& da)
    : vm(&v), result(&r), a1(da.a1) {
    if (argc != 0) {
        Value tmp;
        Impl::CoerceInternal(v, AS3_fl_display_DisplayObjectTI, tmp, argv[0]);
        a1 = static_cast<Instances::fl_display::DisplayObject*>(tmp.ValLo);
    }
    a2 = da.a2;
    if (!v.ExceptionThrown && argc > 1) {
        Value tmp;
        Impl::CoerceInternal(v, AS3_fl_display_DisplayObjectTI, tmp, argv[1]);
        a2 = static_cast<Instances::fl_display::DisplayObject*>(tmp.ValLo);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422444f0

// @f4 0x142244910
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *,Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *>::UnboxArgV2<Scaleform::GFx   as3_marshalling.h:2342
namespace f4m_142244920 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
}
}
}

extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* self);

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct TypeInfo {};

class VM {
public:
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    void* ValLo;
    uint64_t ValHi;

    Value() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    inline ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

private:
    void ReleaseWeakRef();
};

extern "C" const Scaleform::GFx::AS3::TypeInfo AS3_fl_geom_RectangleTI;
extern "C" const Scaleform::GFx::AS3::TypeInfo AS3_fl_utils_ByteArrayTI;

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

namespace Instances {
namespace fl_geom {
class Rectangle;
}
namespace fl_utils {
class ByteArray;
}
}  // namespace Instances

template <class T1, class T2>
struct DefArgs2 {
    T1 a1;
    T2 a2;
};

template <class R, class T1, class T2>
struct UnboxArgV2 {
    VM* vm;
    Value* result;
    T1 a1;
    T2 a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
};

// src: PC_PDB_2019 0x142244920
template <>
UnboxArgV2<const Value, Instances::fl_geom::Rectangle*, Instances::fl_utils::ByteArray*>::UnboxArgV2(
    VM& v,
    Value& r,
    unsigned int argc,
    const Value* argv,
    const DefArgs2<Instances::fl_geom::Rectangle*, Instances::fl_utils::ByteArray*>& da)
    : vm(&v), result(&r), a1(da.a1) {
    if (argc != 0) {
        Value tmp;
        Impl::CoerceInternal(v, AS3_fl_geom_RectangleTI, tmp, argv[0]);
        a1 = static_cast<Instances::fl_geom::Rectangle*>(tmp.ValLo);
    }
    a2 = da.a2;
    if (!v.ExceptionThrown && argc > 1) {
        Value tmp;
        Impl::CoerceInternal(v, AS3_fl_utils_ByteArrayTI, tmp, argv[1]);
        a2 = static_cast<Instances::fl_utils::ByteArray*>(tmp.ValLo);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142244920

// @f4 0x142244a30
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *,Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform *>::UnboxArgV2<Scaleform:   as3_marshalling.h:2342
namespace f4m_142244a40 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
}
}
}

extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* self);

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct TypeInfo {};

class VM {
public:
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    void* ValLo;
    uint64_t ValHi;

    Value() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    inline ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

private:
    void ReleaseWeakRef();
};

extern "C" const Scaleform::GFx::AS3::TypeInfo AS3_fl_geom_RectangleTI;
extern "C" const Scaleform::GFx::AS3::TypeInfo AS3_fl_geom_ColorTransformTI;

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

namespace Instances {
namespace fl_geom {
class Rectangle;
class ColorTransform;
}
}  // namespace Instances

template <class T1, class T2>
struct DefArgs2 {
    T1 a1;
    T2 a2;
};

template <class R, class T1, class T2>
struct UnboxArgV2 {
    VM* vm;
    Value* result;
    T1 a1;
    T2 a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
};

// src: PC_PDB_2019 0x142244a40
template <>
UnboxArgV2<const Value, Instances::fl_geom::Rectangle*, Instances::fl_geom::ColorTransform*>::UnboxArgV2(
    VM& v,
    Value& r,
    unsigned int argc,
    const Value* argv,
    const DefArgs2<Instances::fl_geom::Rectangle*, Instances::fl_geom::ColorTransform*>& da)
    : vm(&v), result(&r), a1(da.a1) {
    if (argc != 0) {
        Value tmp;
        Impl::CoerceInternal(v, AS3_fl_geom_RectangleTI, tmp, argv[0]);
        a1 = static_cast<Instances::fl_geom::Rectangle*>(tmp.ValLo);
    }
    a2 = da.a2;
    if (!v.ExceptionThrown && argc > 1) {
        Value tmp;
        Impl::CoerceInternal(v, AS3_fl_geom_ColorTransformTI, tmp, argv[1]);
        a2 = static_cast<Instances::fl_geom::ColorTransform*>(tmp.ValLo);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142244a40

// @f4 0x142244b50
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *,Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint *>::UnboxArgV2<Scaleform::GFx   as3_marshalling.h:2342
namespace f4m_142244b60 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
}
}
}

extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* self);

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct TypeInfo {};

class VM {
public:
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    void* ValLo;
    uint64_t ValHi;

    Value() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    inline ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

private:
    void ReleaseWeakRef();
};

extern "C" const Scaleform::GFx::AS3::TypeInfo AS3_fl_geom_RectangleTI;
extern "C" const Scaleform::GFx::AS3::TypeInfo AS3_fl_vec_Vector_uintTI;

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

namespace Instances {
namespace fl_geom {
class Rectangle;
}
namespace fl_vec {
class Vector_uint;
}
}  // namespace Instances

template <class T1, class T2>
struct DefArgs2 {
    T1 a1;
    T2 a2;
};

template <class R, class T1, class T2>
struct UnboxArgV2 {
    VM* vm;
    Value* result;
    T1 a1;
    T2 a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
};

// src: PC_PDB_2019 0x142244b60
template <>
UnboxArgV2<const Value, Instances::fl_geom::Rectangle*, Instances::fl_vec::Vector_uint*>::UnboxArgV2(
    VM& v,
    Value& r,
    unsigned int argc,
    const Value* argv,
    const DefArgs2<Instances::fl_geom::Rectangle*, Instances::fl_vec::Vector_uint*>& da)
    : vm(&v), result(&r), a1(da.a1) {
    if (argc != 0) {
        Value tmp;
        Impl::CoerceInternal(v, AS3_fl_geom_RectangleTI, tmp, argv[0]);
        a1 = static_cast<Instances::fl_geom::Rectangle*>(tmp.ValLo);
    }
    a2 = da.a2;
    if (!v.ExceptionThrown && argc > 1) {
        Value tmp;
        Impl::CoerceInternal(v, AS3_fl_vec_Vector_uintTI, tmp, argv[1]);
        a2 = static_cast<Instances::fl_vec::Vector_uint*>(tmp.ValLo);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142244b60

// @f4 0x142244c70
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_net::URLRequest *,Scaleform::GFx::AS3::Instances::fl_system::LoaderContext *>::UnboxArgV2<Scaleform   as3_marshalling.h:2342
namespace f4m_142244c80 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
}
}
}

extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* self);

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct TypeInfo {};

class VM {
public:
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    void* ValLo;
    uint64_t ValHi;

    Value() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    inline ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

private:
    void ReleaseWeakRef();
};

extern "C" const Scaleform::GFx::AS3::TypeInfo AS3_fl_net_URLRequestTI;
extern "C" const Scaleform::GFx::AS3::TypeInfo AS3_fl_system_LoaderContextTI;

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

namespace Instances {
namespace fl_net {
class URLRequest;
}
namespace fl_system {
class LoaderContext;
}
}  // namespace Instances

template <class T1, class T2>
struct DefArgs2 {
    T1 a1;
    T2 a2;
};

template <class R, class T1, class T2>
struct UnboxArgV2 {
    VM* vm;
    Value* result;
    T1 a1;
    T2 a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
};

// src: PC_PDB_2019 0x142244c80
template <>
UnboxArgV2<const Value, Instances::fl_net::URLRequest*, Instances::fl_system::LoaderContext*>::UnboxArgV2(
    VM& v,
    Value& r,
    unsigned int argc,
    const Value* argv,
    const DefArgs2<Instances::fl_net::URLRequest*, Instances::fl_system::LoaderContext*>& da)
    : vm(&v), result(&r), a1(da.a1) {
    if (argc != 0) {
        Value tmp;
        Impl::CoerceInternal(v, AS3_fl_net_URLRequestTI, tmp, argv[0]);
        a1 = static_cast<Instances::fl_net::URLRequest*>(tmp.ValLo);
    }
    a2 = da.a2;
    if (!v.ExceptionThrown && argc > 1) {
        Value tmp;
        Impl::CoerceInternal(v, AS3_fl_system_LoaderContextTI, tmp, argv[1]);
        a2 = static_cast<Instances::fl_system::LoaderContext*>(tmp.ValLo);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142244c80

// @f4 0x142245a60
// Scaleform::GFx::AS3::UnboxArgV3<long,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::Un   as3_marshalling.h:2442
namespace f4m_142245a70 {
// src: PC_PDB_2019 0x142245a70

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;
class VM;

namespace Instances { namespace fl_display { class BitmapData; } }
namespace Instances { namespace fl_geom { class Rectangle; class Point; } }

struct TypeInfo { };

extern TypeInfo AS3_fl_geom_PointTI;

void AS3_Value_ReleaseInternal(Value* value);

class Value
{
public:
    Value() : Flags(0), Bonus(0) {}

    ~Value()
    {
        int kind = Flags & 0x1f;
        if (kind > 9)
        {
            bool isWeakRef = (Flags >> 9) & 1;
            if (isWeakRef)
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }

    unsigned long Flags;
    unsigned long Unused;
    unsigned long long Bonus;
    union VU
    {
        void*              Obj;
        long long          Int;
        double             Num;
        unsigned long long Words[2];
    } value;

private:
    void ReleaseWeakRef();
};

class VM
{
public:
    unsigned char Reserved[0xa8];
    bool HandleException;
};

namespace Impl
{
    void CoerceInternal(VM& vm, const TypeInfo& typeInfo, Value& out, const Value& in);
}

template <class T1, class T2>
struct DefArgs2
{
    T1 Arg1;
    T2 Arg2;
};

template <class T1, class T2, class T3>
struct DefArgs3 : public DefArgs2<T1, T2>
{
    T3 Arg3;
};

template <class T1, class T2, class T3>
class UnboxArgV2
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv,
               const DefArgs2<T2, T3>& da);

protected:
    VM* pVM;
    Value* pResult;
    T1 Result;
    T2 Arg1;
    T3 Arg2;
};

typedef Instances::fl_display::BitmapData* BitmapDataPtr;
typedef Instances::fl_geom::Rectangle* RectanglePtr;
typedef Instances::fl_geom::Point* PointPtr;
typedef DefArgs3<BitmapDataPtr, RectanglePtr, PointPtr> BitmapDefArgs;

template <class T1, class T2, class T3, class T4>
class UnboxArgV3 : public UnboxArgV2<T1, T2, T3>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv,
               const DefArgs3<T2, T3, T4>& da);

    T4 Arg3;
};

template <class T1, class T2, class T3, class T4>
UnboxArgV3<T1, T2, T3, T4>::UnboxArgV3(VM& vm, Value& result, unsigned int argc,
                                       const Value* argv, const DefArgs3<T2, T3, T4>& da)
    : UnboxArgV2<T1, T2, T3>(vm, result, argc, argv, da), Arg3(da.Arg3)
{
    if (!vm.HandleException && argc > 2)
    {
        Value converted;
        Impl::CoerceInternal(vm, AS3_fl_geom_PointTI, converted, argv[2]);
        Arg3 = (T4)converted.value.Obj;
    }
}

template class UnboxArgV3<long, BitmapDataPtr, RectanglePtr, PointPtr>;

}}}
}   // namespace f4m_142245a70

// @f4 0x142248aa0
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::ByteAr   as3_marshalling.h:2156
namespace f4m_142248ab0 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
public:
    uint32_t RefCount;   // 20
};
class Object : public RefCountBaseGC<328> {
};
template <class T>
class SPtr {
public:
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    T* GetPtr() const { return pObject; }
    T* pObject;
};
class Value {
public:
    void AS3_Value_AssignUnsafe(Object* v);   // AssignUnsafe
    template <class U> void Assign(SPtr<U> v) { AS3_Value_AssignUnsafe(v.GetPtr()); }
};
class VM {
public:
    bool IsException() const { return HandleException; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    bool HandleException;   // a8
};
namespace Instances { namespace fl_utils { class ByteArray : public Object {}; } }

template <class T>
class UnboxArgV0 {
public:
    ~UnboxArgV0();
    template <class U> void Assign(SPtr<U> v) { result.AS3_Value_AssignUnsafe(v.GetPtr()); }
    VM& vm;          // 00
    Value& result;   // 08
    T r;             // 10
};
}}}

using namespace Scaleform::GFx::AS3;
typedef UnboxArgV0<SPtr<Instances::fl_utils::ByteArray> > UnboxBA;

// src: PC_PDB_2019 0x142248ab0
template <>
UnboxBA::~UnboxArgV0() {
    if (!vm.IsException()) {
        Value& rResult = result;
        rResult.Assign(r);
    }
}
}   // namespace f4m_142248ab0

// @f4 0x142248fa0
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangl   as3_marshalling.h:2156
namespace f4m_142248fb0 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int Stat>
			class RefCountBaseGC
			{
			public:
				void AddRef() { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
				void Release()
				{
					if ((RefCount & 0x3FFFFF) != 0) {
						--RefCount;
						ReleaseInternal();
					}
				}
				uint8_t unk00[0x20];
				uint32_t RefCount;  // 20

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl { class Object : public RefCountBaseGC<328> {}; }
				namespace fl_geom { class Rectangle : public fl::Object {}; }
			}

			template <class T>
			class SPtr
			{
			public:
				SPtr(const SPtr& other) : pObject(other.pObject)
				{
					if (pObject)
						pObject->AddRef();
				}
				~SPtr()
				{
					if (pObject) {
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
				T* GetPtr() const { return pObject; }
				T* pObject;
			};

			class Value
			{
			public:
				void AS3_Value_AssignUnsafe(Instances::fl::Object* obj);  // AssignUnsafe
			};

			class VM
			{
			public:
				bool IsException() const { return HandleException; }
				uint8_t unk00[0xA8];
				bool HandleException;  // A8
			};

			template <class R>
			class UnboxArgV0
			{
			public:
				~UnboxArgV0();

				VM& vm;          // 00
				Value& result;   // 08
				R r;             // 10
			};

			// src: PC_PDB_2019 0x142248fb0
			template <>
			UnboxArgV0<SPtr<Instances::fl_geom::Rectangle> >::~UnboxArgV0()
			{
				if (!vm.IsException()) {
					Value& res = result;
					SPtr<Instances::fl_geom::Rectangle> tmp(r);
					res.AS3_Value_AssignUnsafe(tmp.GetPtr());
				}
			}
		}
	}
}
}   // namespace f4m_142248fb0

// @f4 0x1422490e0
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::S   as3_marshalling.h:2156
namespace f4m_1422490f0 {
// src: PC_PDB_2019 0x1422490f0
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<
//     Scaleform::GFx::AS3::Instances::fl_media::SoundTransform> >::~UnboxArgV0()

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;
class VM;

void AS3_Value_AssignUnsafe(Value* result, void* p);

namespace Instances { namespace fl_media {

// Stand-in for the AS3 SoundTransform instance. Only the GC reference count at
// offset 0x20 is touched here.
class SoundTransform
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    mutable unsigned RefCount;   // 0x20: low 22 bits are the strong count

    void AddRef() const
    {
        RefCount = (RefCount + 1) & 0x8FBFFFFFu;
    }
};

} }

// ReleaseInternal of the GC reference counter.
void AS3_RefCountBaseGC_ReleaseInternal(const Instances::fl_media::SoundTransform* p);

// Smart pointer to an AS3 heap object. A tagged pointer (bit 0 set) carries no
// strong reference and is only untagged when it goes away.
template<class T>
class SPtr
{
public:
    T* pObject;

    SPtr() : pObject(0) {}
    SPtr(const SPtr& src) : pObject(src.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() { Release(); }

    T* GetPtr() const { return pObject; }

    void Release()
    {
        T* p = pObject;
        if (p)
        {
            if ((uintptr_t)p & 1)
                pObject = (T*)((uintptr_t)p - 1);
            else if (p->RefCount & 0x3FFFFFu)
            {
                --p->RefCount;
                AS3_RefCountBaseGC_ReleaseInternal(p);
            }
        }
    }
};

class Value
{
public:
    void AssignUnsafe(void* p) { AS3_Value_AssignUnsafe(this, p); }
};

class VM
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    bool  ShuttingDown;     // 0xA8: set once the VM is torn down
};

// Holds one unboxed argument and writes it back into the result value when it
// goes out of scope, keeping the argument alive across the assignment.
template<class T>
class UnboxArgV0
{
public:
    VM&    Vm;      // 0x00
    Value& Result;  // 0x08
    T      r;       // 0x10

    ~UnboxArgV0();
};

template<class T>
UnboxArgV0<T>::~UnboxArgV0()
{
    if (!Vm.ShuttingDown)
    {
        Value* result = &Result;
        T arg(r);
        result->AssignUnsafe(arg.GetPtr());
    }
}

template class UnboxArgV0<SPtr<Instances::fl_media::SoundTransform> >;

} }
}
}   // namespace f4m_1422490f0
