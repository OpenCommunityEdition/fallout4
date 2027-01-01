#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <string.h>

// @f4 0x1422ab9b0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,4,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1422ab9c0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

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

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_uint : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_uint::*AS3_ThunkFunc0_Method)(ASString& result);

// src: PC_PDB_2019 0x1422ab9c0
template <>
void ThunkFunc0<Instances::fl_vec::Vector_uint, 4, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_uint* obj = static_cast<Instances::fl_vec::Vector_uint*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*AS3_ThunkFunc0_Method)(args.r);
}
}   // namespace f4m_1422ab9c0

// @f4 0x1422aba20
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,0,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1422aba30 {
struct VU_1422aba30 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_1422aba30(uint32_t u) : VUInt(u) {}
};

struct Value_1422aba30 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422aba30 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_1422aba30(u);
    }
};

struct VM_1422aba30 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_1422aba30 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422aba30 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422aba30 AS3_ThunkFunc0_Method_2;

struct UnboxResult_1422aba30 {
    VM_1422aba30* vm;
    Value_1422aba30* result;
    uint32_t val;
    UnboxResult_1422aba30(VM_1422aba30& v, Value_1422aba30& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_1422aba30() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x1422aba30
void AS3_ThunkFunc0_Func(
    const void*,
    VM_1422aba30& vm,
    const ThunkInfo_1422aba30& ti,
    Value_1422aba30& result
) {
    UnboxResult_1422aba30 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + AS3_ThunkFunc0_Method_2.adj;
    AS3_ThunkFunc0_Method_2.fn(self, ur.val);
}
}   // namespace f4m_1422aba30

// @f4 0x1422abb60
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,3,bool>::Func   as3_marshalling.h:2626
namespace f4m_1422abb70 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a bool through its out-parameter
// and, unless the call raised an exception, stores the bool in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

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
        kBoolean,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    unsigned Flags;
    void* Bonus;
    VU value;
};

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

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Bool
{
    UnboxArgV0Bool(VM& vm, Value& result) : _vm(vm), Result(result), r(false) {}
    ~UnboxArgV0Bool()
    {
        if (!_vm.IsException())
            Result.SetBool(r);
    }

    VM& _vm;
    Value& Result;
    bool r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_double : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_double::*AS3_ThunkFunc0_Method_3)(bool& result);

// src: PC_PDB_2019 0x1422abb70
template <>
void ThunkFunc0<Instances::fl_vec::Vector_double, 3, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_vec::Vector_double*>(_this.GetObject())->*AS3_ThunkFunc0_Method_3)(args.r);
}
}   // namespace f4m_1422abb70

// @f4 0x1422abbd0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,4,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1422abbe0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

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

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_double : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_double::*AS3_ThunkFunc0_Method_4)(ASString& result);

// src: PC_PDB_2019 0x1422abbe0
template <>
void ThunkFunc0<Instances::fl_vec::Vector_double, 4, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_double* obj = static_cast<Instances::fl_vec::Vector_double*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_4)(args.r);
}
}   // namespace f4m_1422abbe0

// @f4 0x1422abc40
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,0,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1422abc50 {
namespace Scaleform { namespace GFx { namespace AS3 {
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
struct ThunkInfo;
class Value {
public:
    enum { kKindMask = 0x1f, kUInt = 3 };
    union V {
        V() {}
        V(uint32_t v) { VU = v; }
        uint32_t VU;
        struct { void* p1; void* p2; } VS;
    };
    void* GetObject() const { return value.VS.p1; }
    void SetUInt32(uint32_t v) {
        Flags = (Flags & ~kKindMask) | kUInt;
        value = V(v);
    }
    uint32_t Flags;   // 00
    void* Bonus;      // 08
    V value;          // 10
};
namespace Instances { namespace fl_vec {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class Vector_String : public ObjectBase, public ArrayBase {
};
}}
template <class T, int N, class R>
class ThunkFunc0 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
template <class T>
class UnboxArgV0 {
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r() {}
    __forceinline ~UnboxArgV0() {
        if (!vm.IsException())
            result.SetUInt32(r);
    }
    VM& vm;
    Value& result;
    T r;
};
}}}

using namespace Scaleform::GFx::AS3;
extern void (Instances::fl_vec::Vector_String::*AS3_ThunkFunc0_Method_5)(unsigned long& result);   // Method

// src: PC_PDB_2019 0x1422abc50
template <>
void ThunkFunc0<Instances::fl_vec::Vector_String, 0, unsigned long>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    Instances::fl_vec::Vector_String* self = static_cast<Instances::fl_vec::Vector_String*>(obj.GetObject());
    UnboxArgV0<unsigned long> args(vm, result);
    (self->*AS3_ThunkFunc0_Method_5)(args.r);
}
}   // namespace f4m_1422abc50

// @f4 0x1422abe70
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,3,bool>::Func   as3_marshalling.h:2626
namespace f4m_1422abe80 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Object;

class Value {
public:
    enum { kBoolean = 1, kKindMask = 0x1f };
    union VU {
        VU() {}
        VU(bool v) { VB = v; }
        bool VB;
        Object* VObj;
        struct {
            void* p0;
            void* p1;
        } VPair;
    };
    Object* GetObject() const { return value.VObj; }
    void SetKind(unsigned k) { Flags = (Flags & ~static_cast<unsigned>(kKindMask)) | k; }
    void SetBool(bool v) {
        SetKind(kBoolean);
        value = VU(v);
    }
    unsigned Flags;   // 00
    void* Bonus;      // 08
    VU value;         // 10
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

struct ThunkInfo;

template <typename R>
struct UnboxArgV0 {
    UnboxArgV0(VM& v, Value& res) : vm(v), result(res), r() {}
    ~UnboxArgV0() {
        if (!vm.IsException())
            result.SetBool(r);
    }
    VM& vm;
    Value& result;
    R r;
};

namespace Instances { namespace fl_vec {
class VectorBase {
public:
    virtual ~VectorBase();
};
class VectorStringData {
public:
    void* pData;
};
class Vector_String : public VectorBase, public VectorStringData {
};
}}

template <typename T, size_t N, typename R>
struct ThunkFunc0 {
    static void Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned, const Value*);
};

}}}

extern void (Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::*AS3_ThunkFunc0_Method_6)(bool&);   // ThunkFunc0<Vector_String,3,bool>::Method

// src: PC_PDB_2019 0x1422abe80
template <>
void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String, 3, bool>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned, const Value*) {
    Instances::fl_vec::Vector_String* obj = reinterpret_cast<Instances::fl_vec::Vector_String*>(_this.GetObject());
    UnboxArgV0<bool> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_6)(args.r);
}
}   // namespace f4m_1422abe80

// @f4 0x1422abee0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,4,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1422abef0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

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

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_String : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_String::*AS3_ThunkFunc0_Method_7)(ASString& result);

// src: PC_PDB_2019 0x1422abef0
template <>
void ThunkFunc0<Instances::fl_vec::Vector_String, 4, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_String* obj = static_cast<Instances::fl_vec::Vector_String*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_7)(args.r);
}
}   // namespace f4m_1422abef0

// @f4 0x1422abf50
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,0,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1422abf60 {
struct VU_1422abf60 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_1422abf60(uint32_t u) : VUInt(u) {}
};

struct Value_1422abf60 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422abf60 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_1422abf60(u);
    }
};

struct VM_1422abf60 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_1422abf60 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422abf60 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422abf60 AS3_ThunkFunc0_Method_8;

struct UnboxResult_1422abf60 {
    VM_1422abf60* vm;
    Value_1422abf60* result;
    uint32_t val;
    UnboxResult_1422abf60(VM_1422abf60& v, Value_1422abf60& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_1422abf60() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x1422abf60
void AS3_ThunkFunc0_Func_2(
    const void*,
    VM_1422abf60& vm,
    const ThunkInfo_1422abf60& ti,
    Value_1422abf60& result
) {
    UnboxResult_1422abf60 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + AS3_ThunkFunc0_Method_8.adj;
    AS3_ThunkFunc0_Method_8.fn(self, ur.val);
}
}   // namespace f4m_1422abf60

// @f4 0x1422ac090
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,3,bool>::Func   as3_marshalling.h:2626
namespace f4m_1422ac0a0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a bool through its out-parameter
// and, unless the call raised an exception, stores the bool in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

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
        kBoolean,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    unsigned Flags;
    void* Bonus;
    VU value;
};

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

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Bool
{
    UnboxArgV0Bool(VM& vm, Value& result) : _vm(vm), Result(result), r(false) {}
    ~UnboxArgV0Bool()
    {
        if (!_vm.IsException())
            Result.SetBool(r);
    }

    VM& _vm;
    Value& Result;
    bool r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_object : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_object::*AS3_ThunkFunc0_Method_9)(bool& result);

// src: PC_PDB_2019 0x1422ac0a0
template <>
void ThunkFunc0<Instances::fl_vec::Vector_object, 3, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_vec::Vector_object*>(_this.GetObject())->*AS3_ThunkFunc0_Method_9)(args.r);
}
}   // namespace f4m_1422ac0a0

// @f4 0x1422ac100
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,4,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1422ac110 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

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

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_object : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_object::*AS3_ThunkFunc0_Method_10)(ASString& result);

// src: PC_PDB_2019 0x1422ac110
template <>
void ThunkFunc0<Instances::fl_vec::Vector_object, 4, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_object* obj = static_cast<Instances::fl_vec::Vector_object*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_10)(args.r);
}
}   // namespace f4m_1422ac110

// @f4 0x1422ac2f0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,0,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1422ac300 {
struct VU_1422ac300 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_1422ac300(uint32_t u) : VUInt(u) {}
};

struct Value_1422ac300 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422ac300 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_1422ac300(u);
    }
};

struct VM_1422ac300 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_1422ac300 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422ac300 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422ac300 AS3_ThunkFunc0_Method_11;

struct UnboxResult_1422ac300 {
    VM_1422ac300* vm;
    Value_1422ac300* result;
    uint32_t val;
    UnboxResult_1422ac300(VM_1422ac300& v, Value_1422ac300& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_1422ac300() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x1422ac300
void AS3_ThunkFunc0_Func_3(
    const void*,
    VM_1422ac300& vm,
    const ThunkInfo_1422ac300& ti,
    Value_1422ac300& result
) {
    UnboxResult_1422ac300 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + AS3_ThunkFunc0_Method_11.adj;
    AS3_ThunkFunc0_Method_11.fn(self, ur.val);
}
}   // namespace f4m_1422ac300

// @f4 0x1422ac700
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,3,bool>::Func   as3_marshalling.h:2626
namespace f4m_1422ac710 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a bool through its out-parameter
// and, unless the call raised an exception, stores the bool in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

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
        kBoolean,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    unsigned Flags;
    void* Bonus;
    VU value;
};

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

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Bool
{
    UnboxArgV0Bool(VM& vm, Value& result) : _vm(vm), Result(result), r(false) {}
    ~UnboxArgV0Bool()
    {
        if (!_vm.IsException())
            Result.SetBool(r);
    }

    VM& _vm;
    Value& Result;
    bool r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_int : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_int::*AS3_ThunkFunc0_Method_12)(bool& result);

// src: PC_PDB_2019 0x1422ac710
template <>
void ThunkFunc0<Instances::fl_vec::Vector_int, 3, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_vec::Vector_int*>(_this.GetObject())->*AS3_ThunkFunc0_Method_12)(args.r);
}
}   // namespace f4m_1422ac710

// @f4 0x1422ac770
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,4,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1422ac780 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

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

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_int : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_int::*AS3_ThunkFunc0_Method_13)(ASString& result);

// src: PC_PDB_2019 0x1422ac780
template <>
void ThunkFunc0<Instances::fl_vec::Vector_int, 4, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_int* obj = static_cast<Instances::fl_vec::Vector_int*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_13)(args.r);
}
}   // namespace f4m_1422ac780

// @f4 0x1422ac7e0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,0,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1422ac7f0 {
struct VU_1422ac7f0 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_1422ac7f0(uint32_t u) : VUInt(u) {}
};

struct Value_1422ac7f0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422ac7f0 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_1422ac7f0(u);
    }
};

struct VM_1422ac7f0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_1422ac7f0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422ac7f0 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422ac7f0 AS3_ThunkFunc0_Method_14;

struct UnboxResult_1422ac7f0 {
    VM_1422ac7f0* vm;
    Value_1422ac7f0* result;
    uint32_t val;
    UnboxResult_1422ac7f0(VM_1422ac7f0& v, Value_1422ac7f0& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_1422ac7f0() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x1422ac7f0
void AS3_ThunkFunc0_Func_4(
    const void*,
    VM_1422ac7f0& vm,
    const ThunkInfo_1422ac7f0& ti,
    Value_1422ac7f0& result
) {
    UnboxResult_1422ac7f0 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + AS3_ThunkFunc0_Method_14.adj;
    AS3_ThunkFunc0_Method_14.fn(self, ur.val);
}
}   // namespace f4m_1422ac7f0

// @f4 0x1422ac920
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,3,bool>::Func   as3_marshalling.h:2626
namespace f4m_1422ac930 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a bool through its out-parameter
// and, unless the call raised an exception, stores the bool in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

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
        kBoolean,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    unsigned Flags;
    void* Bonus;
    VU value;
};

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

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Bool
{
    UnboxArgV0Bool(VM& vm, Value& result) : _vm(vm), Result(result), r(false) {}
    ~UnboxArgV0Bool()
    {
        if (!_vm.IsException())
            Result.SetBool(r);
    }

    VM& _vm;
    Value& Result;
    bool r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_uint : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_uint::*AS3_ThunkFunc0_Method_15)(bool& result);

// src: PC_PDB_2019 0x1422ac930
template <>
void ThunkFunc0<Instances::fl_vec::Vector_uint, 3, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_vec::Vector_uint*>(_this.GetObject())->*AS3_ThunkFunc0_Method_15)(args.r);
}
}   // namespace f4m_1422ac930

// @f4 0x1422acbc0
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>   as3_obj_vec_vectorbase.h:504
namespace f4m_1422acbd0 {
// src: PC_PDB_2019 0x1422acbd0

namespace Scaleform {

extern "C" const void* DAT_142ee5dd0[];
extern "C" const void* DAT_142ee5648[];

class MemoryHeap;

template <int SID>
class NewOverrideBase {
};

struct ArrayDefaultPolicy {
    ArrayDefaultPolicy() : Capacity(0) {}
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;
    ArrayDataBase() : Data(nullptr), Size(0), Policy() {}

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template <class T, int SID>
struct AllocatorDH {
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    ArrayDataDH(MemoryHeap* pheap) : pHeap(pheap) {}

    void PushBack(const T& val);

    const MemoryHeap* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    ArrayBase(MemoryHeap* pheap) : Data(pheap) {}

    void PushBack(const typename ArrayData::ValueType& val);

    ArrayData Data;
};

template <class T, int SID, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > {
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > BaseType;
    ArrayDH(MemoryHeap* pheap) : BaseType(pheap) {}

    void PushBack(const T& val) { this->Data.PushBack(val); }
};

template <class T, int SID, class Policy>
class ArrayLH_POD {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int SID, class Policy>
class ArrayLH {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int N1, int N2, int SID>
class ArrayPagedCC {
public:
    unsigned char Data[176];
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr(const Ptr& o);
    ~Ptr();
    Ptr& operator=(const Ptr& o);
    T* GetPtr() const { return pObject; }
};

namespace GFx {

class ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    union {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

class VM;
class Object;
class Class;
class Traits;
class VTable;
class VMAbcFile;
class WeakProxy;
struct TypeInfo;
struct ThunkInfo;
class GlobalSlotIndex;
class AbsoluteIndex;
class Multiname;
class PropRef;
struct SlotInfo {
    enum Attribute {};
};
struct CheckResult {
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};
template <int SID>
class RefCountCollector;

namespace InstanceTraits {
class Traits;
class Function;
}

namespace ClassTraits {
class Traits;
class ClassClass;
class Function;
namespace fl {
class Object;
class Namespace;
class Boolean;
class Number;
class int_;
class uint;
class String;
class Array;
class QName;
class Catch;
class Domain;
}
namespace fl_vec {
class Vector;
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
}
namespace fl_system {
class ApplicationDomain;
}
}

namespace Instances {
class Function;
class ThunkFunction;
namespace fl {
class Object;
class Namespace;
class Array;
class GlobalObject;
class GlobalObjectCPP;
class GlobalObjectScript;
class XMLList;
}
namespace fl_vec {
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
class Vector_object;
}
}

class VMAppDomain;
class XMLSupport;
class StringManager;
class FlashUI;
enum BuiltinTraitsType {};

template <class T>
class SPtr {
public:
    T* pObject;

    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }
};

template <class T>
class AutoPtr {
public:
    T* pObject;
    bool Owner;
};

class Value {
public:
    struct VStruct {
        union V1U {
            bool VBool;
            long VInt;
            unsigned long VUInt;
            ASStringNode* VStr;
            Object* VObj;
            Class* VClass;
            Instances::Function* VFunct;
            const ThunkInfo* VThunk;
            Instances::ThunkFunction* VThunkFunct;
            Instances::fl::Namespace* VNs;
            InstanceTraits::Traits* ITr;
            ClassTraits::Traits* CTr;
        } _1;
        union V2U {
            Object* VObj;
            Class* VClass;
            void* pRaw;
        } _2;
    };

    union VU {
        double VNumber;
        VStruct VS;
    };

    union Extra {
        WeakProxy* pWeakProxy;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    void Pick(Object* pObj);

    operator long() const { return value.VS._1.VInt; }
    operator unsigned long() const { return value.VS._1.VUInt; }
    operator ASStringNode*() const { return value.VS._1.VStr; }
    Object* GetObject() const { return value.VS._1.VObj; }
};

template <int SID>
class RefCountBaseGC : public NewOverrideBase<SID> {
public:
    const void* vftable;

    union {
        RefCountCollector<SID>* _pRCC;
        unsigned __int64 pRCCRaw;
    };
    union {
        const RefCountBaseGC<SID>* pNext;
        const RefCountBaseGC<SID>* pNextRoot;
    };
    union {
        const RefCountBaseGC<SID>* pPrev;
        const RefCountBaseGC<SID>* pPrevRoot;
    };
    unsigned long RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328> {
public:
};

class Slots {
public:
    unsigned char Data[48];
};

class AbsoluteIndex {
public:
    __int64 Index;
};

class Traits : public GASRefCountBase, public Slots {
public:
    const Class& AS3_Traits_GetConstructor() const;
    void* Alloc() const;

    VM& GetVM() const { return *pVM; }
    bool IsObjectType() const { return (Flags & 1) != 0; }

    AbsoluteIndex FirstOwnSlotInd;
    unsigned __int64 FixedValueSlotNumber;
    unsigned int MemSize;
    __int64 Flags;
    BuiltinTraitsType TraitsType;
    VM* pVM;
    SPtr<Class> pConstructor;
    SPtr<const Traits> pParent;
    AutoPtr<VTable> pVTable;
    ArrayDH<Value, 2, ArrayDefaultPolicy> InitScope;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    SPtr<Instances::fl::Namespace> Ns;
};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    bool IsParentTypeOf(const Traits& other) const;

    SPtr<InstanceTraits::Traits> ITraits;
};
} // namespace ClassTraits

class Object : public GASRefCountBase {
public:
    struct DynAttrsKey {
        class HashFunctor {};
    };
    class UserDataHolder;

    const Traits& GetTraits() const { return *pTraits; }
    Traits& GetTraits() { return *pTraits; }

    SPtr<Traits> pTraits;
    unsigned __int64 DynAttrs;
    UserDataHolder* pUserDataHolder;
};

class Instance : public Object {
public:
    Instance(InstanceTraits::Traits& t);
};

class Class : public Object {
public:
    const ClassTraits::Traits& GetClassTraits() const {
        return reinterpret_cast<const ClassTraits::Traits&>(GetTraits());
    }

    SPtr<Class> ParentClass;
    SPtr<Object> pPrototype;
};

namespace Instances {
namespace fl {
class Object : public Instance {
protected:
    Object(InstanceTraits::Traits& t);
};
} // namespace fl
} // namespace Instances

class ValueStack {
public:
    unsigned char Data[32];
};

class ValueRegisterFile {
public:
    unsigned char Data[40];
};

class VM : public NewOverrideBase<329> {
public:
    enum ErrorID {
        eNotImplementedError = 1001,
        eCheckTypeFailedError = 1034,
        eVectorFixedError = 1126,
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);
        ~Error() {}

        ErrorID ID;
        ASString Message;
    };

    class GCGuard {
    public:
        void* pGC;
    };

    const void* vftable;

    Traits& GetValueTraits(const Value& v) const;
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void AS3_VM_ThrowError(const Error& e);
    void AS3_VM_ThrowRangeError(const Error& e);
    void AS3_VM_ThrowTypeError(const Error& e);

    MemoryHeap* GetMemoryHeap() const { return MHeap; }
    const ClassTraits::Traits& GetClassTraitsArray() const {
        return reinterpret_cast<const ClassTraits::Traits&>(*TraitsArray.GetPtr());
    }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* const MHeap;
    SPtr<XMLSupport> XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<int, 6, 64, 329> CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
    SPtr<Instances::fl::Namespace> XMLNamespace;
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    SPtr<ClassTraits::fl::Array> TraitsArray;
};

class ArrayBase {
public:
    ArrayBase(VM& vm, const void* vt) : vftable(vt), Fixed(false), VMRef(vm) {}

    VM& GetVM() const { return VMRef; }
    bool GetFixed() const { return Fixed; }
    CheckResult CheckFixed() {
        if (Fixed) {
            GetVM().AS3_VM_ThrowRangeError(VM::Error(VM::eVectorFixedError, GetVM()));
        }
        return !Fixed;
    }

    const void* vftable;
    bool Fixed;
    VM& VMRef;
};

template <class ValueT>
class VectorBase : public AS3::ArrayBase {
public:
    VectorBase(MemoryHeap* pheap, VM& vm) : AS3::ArrayBase(vm, DAT_142ee5648), ValueA(pheap) {}

    void Append(const VectorBase<ValueT>& other);
    void PushBack(const ValueT& v) {
        if (CheckFixed()) {
            ValueA.PushBack(v);
        }
    }

    template <class T>
    void Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj);

    ArrayDH<ValueT, 2, ArrayDefaultPolicy> ValueA;
};

namespace Instances {
namespace fl_vec {

class Vector_int : public fl::Object {
public:
    Vector_int(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee5dd0, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_int& other) { V.Append(other.V); }
    void PushBack(long v);

    VectorBase<long> V;
};

class Vector_uint : public fl::Object {
public:
    Vector_uint(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee5dd0, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_uint& other) { V.Append(other.V); }
    void PushBack(unsigned long v);

    VectorBase<unsigned long> V;
};

class Vector_String : public fl::Object {
public:
    Vector_String(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee5dd0, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_String& other) { V.Append(other.V); }
    void PushBack(ASStringNode* v);

    VectorBase<Ptr<ASStringNode> > V;
};

class Vector_object : public fl::Object {
public:
    Vector_object(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee5dd0, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_object& other) { V.Append(other.V); }
    void PushBack(const Value& v) { V.PushBack(v); }

    VectorBase<Value> V;
};

} // namespace fl_vec
} // namespace Instances

template <class ValueT>
template <class T>
void VectorBase<ValueT>::Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj) {
    VM& vm = GetVM();
    const ClassTraits::Traits& ct = currObj.GetTraits().AS3_Traits_GetConstructor().GetClassTraits();
    InstanceTraits::Traits& it = reinterpret_cast<InstanceTraits::Traits&>(currObj.GetTraits());
    T* v = new (it.Alloc()) T(it);
    result.Pick(v);
    v->Append(currObj);

    for (unsigned int i = 0; i < argc; ++i) {
        const Value& val = argv[i];
        const Traits& vt = vm.GetValueTraits(val);
        const ClassTraits::Traits& arg_ct = vm.GetClassTraits(val);
        if (vt.IsObjectType()) {
            if (vm.GetClassTraitsArray().IsParentTypeOf(arg_ct)) {
                GetVM().AS3_VM_ThrowError(VM::Error(VM::eNotImplementedError, GetVM()));
                return;
            }
            if (&ct == &arg_ct) {
                v->Append(*static_cast<const T*>(val.GetObject()));
            } else {
                GetVM().AS3_VM_ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        } else {
            if (ct.IsParentTypeOf(GetVM().GetClassTraits(val))) {
                v->PushBack(val);
            } else {
                GetVM().AS3_VM_ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        }
    }
}

template void VectorBase<Ptr<ASStringNode>>::Concat<Instances::fl_vec::Vector_String>(Value&, unsigned int, const Value* const, Instances::fl_vec::Vector_String&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422acbd0

// @f4 0x1422acd90
// Scaleform::GFx::AS3::VectorBase<double>::Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>   as3_obj_vec_vectorbase.h:504
namespace f4m_1422acda0 {
extern const char DAT_142ee5b58[];
extern const char DAT_142ee5b80[];

namespace Scaleform
{
class MemoryHeap;

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}

    uint64_t Capacity;
};

template <class T>
struct ArrayDataBase
{
    ArrayDataBase() : Data(0), Size(0), Policy() {}

    T* Data;
    uint64_t Size;
    ArrayDefaultPolicy Policy;
};

template <class T>
struct ArrayDataDH : ArrayDataBase<T>
{
    ArrayDataDH(MemoryHeap* heap) : pHeap(heap) {}

    const MemoryHeap* pHeap;
};

// A dynamic array that allocates from a given heap.
template <class T>
class ArrayDH
{
public:
    explicit ArrayDH(MemoryHeap* heap) : Data(heap) {}

    ArrayDataDH<T> Data;
};

namespace GFx
{
class ASStringNode
{
public:
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    int32_t RefCount;

    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3
{
    class VM;
    class Class;
    class Object;
    class Value;

    namespace ClassTraits
    {
        class Traits;
    }

    class Traits
    {
    public:
        void* Alloc() const;
        Class& AS3_Traits_GetConstructor() const;
        Class& GetConstructor() const { return AS3_Traits_GetConstructor(); }
        bool IsArrayLike() const { return (Flags & 1) != 0; }
        VM& GetVM() const { return *pVM; }

        uint8_t TraitsData[0x70];
        uint8_t Flags;
        void* pParent;
        VM* pVM;
    };

    namespace ClassTraits
    {
        class Traits : public AS3::Traits
        {
        public:
            bool IsParentTypeOf(const Traits& other) const;
        };
    }

    namespace InstanceTraits
    {
        class Traits : public AS3::Traits
        {
        };
    }

    class Object
    {
    public:
        AS3::Traits& GetTraits() const { return *pTraits; }

        const void* pVtable;
        uint8_t RefCountData[0x20];
        AS3::Traits* pTraits;
        uint8_t DynamicAttrs[0x10];
    };

    class Class : public Object
    {
    public:
        const ClassTraits::Traits& GetClassTraits() const { return static_cast<const ClassTraits::Traits&>(GetTraits()); }
    };

    class Value
    {
    public:
        void Pick(Object* v);
        double AsNumber() const { return value.VNumber; }
        Object* GetObject() const { return value.VObj; }

        unsigned long Flags;
        void* Bonus;
        union
        {
            double VNumber;
            Object* VObj;
            uint64_t Raw[2];
        } value;
    };

    class VM
    {
    public:
        enum ErrorID
        {
            eNotImplementedYet = 1001,
            eCheckTypeFailedError = 1034
        };

        class Error
        {
        public:
            Error(ErrorID id, VM& vm);

            int ID;
            ASString Message;
        };

        Traits& GetValueTraits(const Value& v) const;
        const ClassTraits::Traits& GetClassTraits(const Value& v) const;
        const ClassTraits::Traits& GetClassTraitsArray() const { return *pClassTraitsArray; }
        MemoryHeap* GetMemoryHeap() const { return pHeap; }
        void AS3_VM_ThrowError(const Error& e);
        void ThrowError(const Error& e) { AS3_VM_ThrowError(e); }
        void ThrowUninitializedError(const Error& e);

        uint8_t VMHeader[0x30];
        MemoryHeap* pHeap;
        uint8_t VMState[0x1e0];
        const ClassTraits::Traits* pClassTraitsArray;
    };

    class ArrayBase
    {
    public:
        ArrayBase(VM& vm, const void* vtable)
        {
            Fixed = false;
            pVM = &vm;
            pVtable = vtable;
        }

        VM& GetVM() const { return *pVM; }

        const void* pVtable;
        bool Fixed;
        VM* pVM;
    };

    namespace Instances
    {
        namespace fl_vec
        {
            class Vector_double;
        }
    }

    template <class T>
    class VectorBase : public ArrayBase
    {
    public:
        VectorBase(MemoryHeap* heap, VM& vm) : ArrayBase(vm, DAT_142ee5b58), ValueA(heap) {}

        void Append(const VectorBase& other);

        template <class TR>
        void Concat(Value& result, unsigned argc, const Value* const argv, TR& currObj);

        ArrayDH<T> ValueA;
    };

    namespace Instances
    {
        namespace fl
        {
            class Object : public AS3::Object
            {
            public:
                InstanceTraits::Traits& GetInstanceTraits() const { return static_cast<InstanceTraits::Traits&>(GetTraits()); }

            protected:
                Object(InstanceTraits::Traits& t);
            };
        }

        namespace fl_vec
        {
            // Installs the vector class's virtual table once the Object part is built.
            class VectorInstance : public fl::Object
            {
            protected:
                VectorInstance(InstanceTraits::Traits& t, const void* vtable) : fl::Object(t) { pVtable = vtable; }
            };

            class Vector_double : public VectorInstance
            {
            public:
                Vector_double(InstanceTraits::Traits& t) : VectorInstance(t, DAT_142ee5b80), V(t.GetVM().GetMemoryHeap(), t.GetVM()) {}

                void PushBack(double v);

                VectorBase<double> V;
            };
        }
    }
}
}
}

// src: PC_PDB_2019 0x1422acda0
template <>
template <>
void Scaleform::GFx::AS3::VectorBase<double>::Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>(
    Scaleform::GFx::AS3::Value& result, unsigned argc, const Scaleform::GFx::AS3::Value* const argv,
    Scaleform::GFx::AS3::Instances::fl_vec::Vector_double& currObj)
{
    typedef Instances::fl_vec::Vector_double TR;

    VM& vm = GetVM();
    const ClassTraits::Traits& ctr = currObj.GetInstanceTraits().GetConstructor().GetClassTraits();
    InstanceTraits::Traits& itr = currObj.GetInstanceTraits();

    // The result is a new vector of the same type holding this vector's elements.
    TR* r = new (itr.Alloc()) TR(itr);
    result.Pick(r);
    r->V.Append(currObj.V);

    for (unsigned i = 0; i < argc; ++i)
    {
        const Value& arg = argv[i];
        const Traits& argTraits = vm.GetValueTraits(arg);
        const ClassTraits::Traits& argClassTraits = vm.GetClassTraits(arg);

        if (argTraits.IsArrayLike())
        {
            if (vm.GetClassTraitsArray().IsParentTypeOf(argClassTraits))
            {
                // Concatenating a plain Array is not supported.
                GetVM().ThrowError(VM::Error(VM::eNotImplementedYet, GetVM()));
                return;
            }

            if (&ctr != &argClassTraits)
            {
                GetVM().ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }

            r->V.Append(static_cast<TR*>(arg.GetObject())->V);
        }
        else
        {
            if (!ctr.IsParentTypeOf(GetVM().GetClassTraits(arg)))
            {
                GetVM().ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }

            r->PushBack(arg.AsNumber());
        }
    }
}
}   // namespace f4m_1422acda0

// @f4 0x1422acf60
// Scaleform::GFx::AS3::VectorBase<long>::Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>   as3_obj_vec_vectorbase.h:504
namespace f4m_1422acf70 {
// src: PC_PDB_2019 0x1422acf70

namespace Scaleform {

class MemoryHeap;

template <int SID>
class NewOverrideBase {
};

struct ArrayDefaultPolicy {
    ArrayDefaultPolicy() : Capacity(0) {}
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;
    ArrayDataBase() : Data(nullptr), Size(0), Policy() {}

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template <class T, int SID>
class AllocatorDH {
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    ArrayDataDH(MemoryHeap* pheap) : pHeap(pheap) {}

    void PushBack(const T& val);

    const MemoryHeap* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    ArrayBase(MemoryHeap* pheap) : Data(pheap) {}

    void PushBack(const typename ArrayData::ValueType& val);

    ArrayData Data;
};

template <class T, int SID, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > {
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > BaseType;
    ArrayDH(MemoryHeap* pheap) : BaseType(pheap) {}

    void PushBack(const T& val) { this->Data.PushBack(val); }
};

template <class T, int SID, class Policy>
class ArrayLH_POD {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int SID, class Policy>
class ArrayLH {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int N1, int N2, int SID>
class ArrayPagedCC {
public:
    unsigned char Data[176];
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr(const Ptr& o);
    ~Ptr();
    Ptr& operator=(const Ptr& o);
    T* GetPtr() const { return pObject; }
};

extern "C" const void* DAT_142ee56a0[];
extern "C" const void* DAT_142ee5670[];

namespace GFx {

class ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    union {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

class VM;
class Object;
class Class;
class Traits;
class VTable;
class VMAbcFile;
class WeakProxy;
struct TypeInfo;
struct ThunkInfo;
class GlobalSlotIndex;
class AbsoluteIndex;
class Multiname;
class PropRef;
struct SlotInfo {
    enum Attribute {};
};
struct CheckResult {
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};
template <int SID>
class RefCountCollector;

namespace InstanceTraits {
class Traits;
class Function;
}

namespace ClassTraits {
class Traits;
class ClassClass;
class Function;
namespace fl {
class Object;
class Namespace;
class Boolean;
class Number;
class int_;
class uint;
class String;
class Array;
class QName;
class Catch;
class Domain;
}
namespace fl_vec {
class Vector;
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
}
namespace fl_system {
class ApplicationDomain;
}
}

namespace Instances {
class Function;
class ThunkFunction;
namespace fl {
class Object;
class Namespace;
class Array;
class GlobalObject;
class GlobalObjectCPP;
class GlobalObjectScript;
class XMLList;
}
namespace fl_vec {
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
class Vector_object;
}
}

class VMAppDomain;
class XMLSupport;
class StringManager;
class FlashUI;
enum BuiltinTraitsType {};

template <class T>
class SPtr {
public:
    T* pObject;

    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }
};

template <class T>
class AutoPtr {
public:
    T* pObject;
    bool Owner;
};

class Value {
public:
    struct VStruct {
        union V1U {
            bool VBool;
            long VInt;
            unsigned long VUInt;
            ASStringNode* VStr;
            Object* VObj;
            Class* VClass;
            Instances::Function* VFunct;
            const ThunkInfo* VThunk;
            Instances::ThunkFunction* VThunkFunct;
            Instances::fl::Namespace* VNs;
            InstanceTraits::Traits* ITr;
            ClassTraits::Traits* CTr;
        } _1;
        union V2U {
            Object* VObj;
            Class* VClass;
            void* pRaw;
        } _2;
    };

    union VU {
        double VNumber;
        VStruct VS;
    };

    union Extra {
        WeakProxy* pWeakProxy;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    void Pick(Object* pObj);

    operator long() const { return value.VS._1.VInt; }
    operator unsigned long() const { return value.VS._1.VUInt; }
    operator ASStringNode*() const { return value.VS._1.VStr; }
    Object* GetObject() const { return value.VS._1.VObj; }
};

template <int SID>
class RefCountBaseGC : public NewOverrideBase<SID> {
public:
    const void* vftable;

    union {
        RefCountCollector<SID>* _pRCC;
        unsigned __int64 pRCCRaw;
    };
    union {
        const RefCountBaseGC<SID>* pNext;
        const RefCountBaseGC<SID>* pNextRoot;
    };
    union {
        const RefCountBaseGC<SID>* pPrev;
        const RefCountBaseGC<SID>* pPrevRoot;
    };
    unsigned long RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328> {
public:
};

class Slots {
public:
    unsigned char Data[48];
};

class AbsoluteIndex {
public:
    __int64 Index;
};

class Traits : public GASRefCountBase, public Slots {
public:

    const Class& AS3_Traits_GetConstructor() const;
    void* Alloc() const;

    VM& GetVM() const { return *pVM; }
    bool IsObjectType() const { return (Flags & 1) != 0; }

    AbsoluteIndex FirstOwnSlotInd;
    unsigned __int64 FixedValueSlotNumber;
    unsigned int MemSize;
    __int64 Flags;
    BuiltinTraitsType TraitsType;
    VM* pVM;
    SPtr<Class> pConstructor;
    SPtr<const Traits> pParent;
    AutoPtr<VTable> pVTable;
    ArrayDH<Value, 2, ArrayDefaultPolicy> InitScope;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:

    SPtr<Instances::fl::Namespace> Ns;
};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:

    bool IsParentTypeOf(const Traits& other) const;

    SPtr<InstanceTraits::Traits> ITraits;
};
} // namespace ClassTraits

class Object : public GASRefCountBase {
public:
    struct DynAttrsKey {
        class HashFunctor {};
    };
    class UserDataHolder;


    const Traits& GetTraits() const { return *pTraits; }
    Traits& GetTraits() { return *pTraits; }

    SPtr<Traits> pTraits;
    unsigned __int64 DynAttrs;
    UserDataHolder* pUserDataHolder;
};

class Instance : public Object {
public:
    Instance(InstanceTraits::Traits& t);
};

class Class : public Object {
public:

    const ClassTraits::Traits& GetClassTraits() const {
        return reinterpret_cast<const ClassTraits::Traits&>(GetTraits());
    }

    SPtr<Class> ParentClass;
    SPtr<Object> pPrototype;
};

namespace Instances {
namespace fl {
class Object : public Instance {
protected:
    Object(InstanceTraits::Traits& t);
public:
};
} // namespace fl
} // namespace Instances

class ValueStack {
public:
    unsigned char Data[32];
};

class ValueRegisterFile {
public:
    unsigned char Data[40];
};

class VM : public NewOverrideBase<329> {
public:
    enum ErrorID {
        eNotImplementedError = 1001,
        eCheckTypeFailedError = 1034,
        eVectorFixedError = 1126,
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);
        ~Error() {}

        ErrorID ID;
        ASString Message;
    };

    class GCGuard {
    public:
        void* pGC;
    };

    const void* vftable;

    Traits& GetValueTraits(const Value& v) const;
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void AS3_VM_ThrowError(const Error& e);
    void ThrowRangeError(const Error& e);
    void AS3_VM_ThrowTypeError(const Error& e);

    MemoryHeap* GetMemoryHeap() const { return MHeap; }
    const ClassTraits::Traits& GetClassTraitsArray() const {
        return reinterpret_cast<const ClassTraits::Traits&>(*TraitsArray.GetPtr());
    }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* const MHeap;
    SPtr<XMLSupport> XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<int, 6, 64, 329> CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
    SPtr<Instances::fl::Namespace> XMLNamespace;
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    SPtr<ClassTraits::fl::Array> TraitsArray;
};

class ArrayBase {
public:
    ArrayBase(VM& vm, const void* vt) : vftable(vt), Fixed(false), VMRef(vm) {}

    VM& GetVM() const { return VMRef; }
    bool GetFixed() const { return Fixed; }
    CheckResult CheckFixed() {
        if (Fixed) {
            GetVM().ThrowRangeError(VM::Error(VM::eVectorFixedError, GetVM()));
        }
        return !Fixed;
    }

    const void* vftable;
    bool Fixed;
    VM& VMRef;
};

template <class ValueT>
class VectorBase : public AS3::ArrayBase {
public:
    VectorBase(MemoryHeap* pheap, VM& vm) : AS3::ArrayBase(vm, DAT_142ee5670), ValueA(pheap) {}

    void Append(const VectorBase<ValueT>& other);
    void PushBack(const ValueT& v) {
        if (CheckFixed()) {
            ValueA.PushBack(v);
        }
    }

    template <class T>
    void Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj);

    ArrayDH<ValueT, 2, ArrayDefaultPolicy> ValueA;
};

namespace Instances {
namespace fl_vec {

class Vector_int : public fl::Object {
public:
    Vector_int(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee56a0, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_int& other) { V.Append(other.V); }
    void PushBack(long v);

    VectorBase<long> V;
};

class Vector_uint : public fl::Object {
public:
    Vector_uint(InstanceTraits::Traits& t)
        : fl::Object(t), V(t.GetVM().GetMemoryHeap(), t.GetVM()) {}

    void Append(const Vector_uint& other) { V.Append(other.V); }
    void PushBack(unsigned long v);

    VectorBase<unsigned long> V;
};

class Vector_String : public fl::Object {
public:
    Vector_String(InstanceTraits::Traits& t)
        : fl::Object(t), V(t.GetVM().GetMemoryHeap(), t.GetVM()) {}

    void Append(const Vector_String& other) { V.Append(other.V); }
    void PushBack(ASStringNode* v);

    VectorBase<Ptr<ASStringNode> > V;
};

class Vector_object : public fl::Object {
public:
    Vector_object(InstanceTraits::Traits& t)
        : fl::Object(t), V(t.GetVM().GetMemoryHeap(), t.GetVM()) {}

    void Append(const Vector_object& other) { V.Append(other.V); }
    void PushBack(const Value& v) { V.PushBack(v); }

    VectorBase<Value> V;
};

} // namespace fl_vec
} // namespace Instances

template <class ValueT>
template <class T>
void VectorBase<ValueT>::Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj) {
    VM& vm = GetVM();
    const ClassTraits::Traits& ct = currObj.GetTraits().AS3_Traits_GetConstructor().GetClassTraits();
    InstanceTraits::Traits& it = reinterpret_cast<InstanceTraits::Traits&>(currObj.GetTraits());
    T* v = new (it.Alloc()) T(it);
    result.Pick(v);
    v->Append(currObj);

    for (unsigned int i = 0; i < argc; ++i) {
        const Value& val = argv[i];
        const Traits& vt = vm.GetValueTraits(val);
        const ClassTraits::Traits& arg_ct = vm.GetClassTraits(val);
        if (vt.IsObjectType()) {
            if (vm.GetClassTraitsArray().IsParentTypeOf(arg_ct)) {
                GetVM().AS3_VM_ThrowError(VM::Error(VM::eNotImplementedError, GetVM()));
                return;
            }
            if (&ct == &arg_ct) {
                v->Append(*static_cast<const T*>(val.GetObject()));
            } else {
                GetVM().AS3_VM_ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        } else {
            if (ct.IsParentTypeOf(GetVM().GetClassTraits(val))) {
                v->PushBack(val);
            } else {
                GetVM().AS3_VM_ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        }
    }
}

template void VectorBase<long>::Concat<Instances::fl_vec::Vector_int>(Value&, unsigned int, const Value* const, Instances::fl_vec::Vector_int&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422acf70

// @f4 0x1422ad130
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>   as3_obj_vec_vectorbase.h:504
namespace f4m_1422ad140 {
// src: PC_PDB_2019 0x1422ad140

namespace Scaleform {

extern "C" const void* DAT_142ee6020[];
extern "C" const void* DAT_142ee5620[];

class MemoryHeap;

template <int SID>
class NewOverrideBase {
};

struct ArrayDefaultPolicy {
    ArrayDefaultPolicy() : Capacity(0) {}
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;
    ArrayDataBase() : Data(nullptr), Size(0), Policy() {}

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template <class T, int SID>
struct AllocatorDH {
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    ArrayDataDH(MemoryHeap* pheap) : pHeap(pheap) {}

    void PushBack(const T& val);

    const MemoryHeap* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    ArrayBase(MemoryHeap* pheap) : Data(pheap) {}

    void PushBack(const typename ArrayData::ValueType& val);

    ArrayData Data;
};

template <class T, int SID, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > {
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > BaseType;
    ArrayDH(MemoryHeap* pheap) : BaseType(pheap) {}

    void PushBack(const T& val) { this->Data.PushBack(val); }
};

template <class T, int SID, class Policy>
class ArrayLH_POD {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int SID, class Policy>
class ArrayLH {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int N1, int N2, int SID>
class ArrayPagedCC {
public:
    unsigned char Data[176];
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr(const Ptr& o);
    ~Ptr();
    Ptr& operator=(const Ptr& o);
    T* GetPtr() const { return pObject; }
};

namespace GFx {

class ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    union {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

class VM;
class Object;
class Class;
class Traits;
class VTable;
class VMAbcFile;
class WeakProxy;
struct TypeInfo;
struct ThunkInfo;
class GlobalSlotIndex;
class AbsoluteIndex;
class Multiname;
class PropRef;
struct SlotInfo {
    enum Attribute {};
};
struct CheckResult {
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};
template <int SID>
class RefCountCollector;

namespace InstanceTraits {
class Traits;
class Function;
}

namespace ClassTraits {
class Traits;
class ClassClass;
class Function;
namespace fl {
class Object;
class Namespace;
class Boolean;
class Number;
class int_;
class uint;
class String;
class Array;
class QName;
class Catch;
class Domain;
}
namespace fl_vec {
class Vector;
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
}
namespace fl_system {
class ApplicationDomain;
}
}

namespace Instances {
class Function;
class ThunkFunction;
namespace fl {
class Object;
class Namespace;
class Array;
class GlobalObject;
class GlobalObjectCPP;
class GlobalObjectScript;
class XMLList;
}
namespace fl_vec {
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
class Vector_object;
}
}

class VMAppDomain;
class XMLSupport;
class StringManager;
class FlashUI;
enum BuiltinTraitsType {};

template <class T>
class SPtr {
public:
    T* pObject;

    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }
};

template <class T>
class AutoPtr {
public:
    T* pObject;
    bool Owner;
};

class Value {
public:
    struct VStruct {
        union V1U {
            bool VBool;
            long VInt;
            unsigned long VUInt;
            ASStringNode* VStr;
            Object* VObj;
            Class* VClass;
            Instances::Function* VFunct;
            const ThunkInfo* VThunk;
            Instances::ThunkFunction* VThunkFunct;
            Instances::fl::Namespace* VNs;
            InstanceTraits::Traits* ITr;
            ClassTraits::Traits* CTr;
        } _1;
        union V2U {
            Object* VObj;
            Class* VClass;
            void* pRaw;
        } _2;
    };

    union VU {
        double VNumber;
        VStruct VS;
    };

    union Extra {
        WeakProxy* pWeakProxy;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    void Pick(Object* pObj);

    operator long() const { return value.VS._1.VInt; }
    operator unsigned long() const { return value.VS._1.VUInt; }
    operator ASStringNode*() const { return value.VS._1.VStr; }
    Object* GetObject() const { return value.VS._1.VObj; }
};

template <int SID>
class RefCountBaseGC : public NewOverrideBase<SID> {
public:
    const void* vftable;

    union {
        RefCountCollector<SID>* _pRCC;
        unsigned __int64 pRCCRaw;
    };
    union {
        const RefCountBaseGC<SID>* pNext;
        const RefCountBaseGC<SID>* pNextRoot;
    };
    union {
        const RefCountBaseGC<SID>* pPrev;
        const RefCountBaseGC<SID>* pPrevRoot;
    };
    unsigned long RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328> {
public:
};

class Slots {
public:
    unsigned char Data[48];
};

class AbsoluteIndex {
public:
    __int64 Index;
};

class Traits : public GASRefCountBase, public Slots {
public:
    const Class& AS3_Traits_GetConstructor() const;
    void* Alloc() const;

    VM& GetVM() const { return *pVM; }
    bool IsObjectType() const { return (Flags & 1) != 0; }

    AbsoluteIndex FirstOwnSlotInd;
    unsigned __int64 FixedValueSlotNumber;
    unsigned int MemSize;
    __int64 Flags;
    BuiltinTraitsType TraitsType;
    VM* pVM;
    SPtr<Class> pConstructor;
    SPtr<const Traits> pParent;
    AutoPtr<VTable> pVTable;
    ArrayDH<Value, 2, ArrayDefaultPolicy> InitScope;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    SPtr<Instances::fl::Namespace> Ns;
};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    bool IsParentTypeOf(const Traits& other) const;

    SPtr<InstanceTraits::Traits> ITraits;
};
} // namespace ClassTraits

class Object : public GASRefCountBase {
public:
    struct DynAttrsKey {
        class HashFunctor {};
    };
    class UserDataHolder;

    const Traits& GetTraits() const { return *pTraits; }
    Traits& GetTraits() { return *pTraits; }

    SPtr<Traits> pTraits;
    unsigned __int64 DynAttrs;
    UserDataHolder* pUserDataHolder;
};

class Instance : public Object {
public:
    Instance(InstanceTraits::Traits& t);
};

class Class : public Object {
public:
    const ClassTraits::Traits& GetClassTraits() const {
        return reinterpret_cast<const ClassTraits::Traits&>(GetTraits());
    }

    SPtr<Class> ParentClass;
    SPtr<Object> pPrototype;
};

namespace Instances {
namespace fl {
class Object : public Instance {
protected:
    Object(InstanceTraits::Traits& t);
};
} // namespace fl
} // namespace Instances

class ValueStack {
public:
    unsigned char Data[32];
};

class ValueRegisterFile {
public:
    unsigned char Data[40];
};

class VM : public NewOverrideBase<329> {
public:
    enum ErrorID {
        eNotImplementedError = 1001,
        eCheckTypeFailedError = 1034,
        eVectorFixedError = 1126,
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);
        ~Error() {}

        ErrorID ID;
        ASString Message;
    };

    class GCGuard {
    public:
        void* pGC;
    };

    const void* vftable;

    Traits& GetValueTraits(const Value& v) const;
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void AS3_VM_ThrowError(const Error& e);
    void AS3_VM_ThrowRangeError(const Error& e);
    void AS3_VM_ThrowTypeError(const Error& e);

    MemoryHeap* GetMemoryHeap() const { return MHeap; }
    const ClassTraits::Traits& GetClassTraitsArray() const {
        return reinterpret_cast<const ClassTraits::Traits&>(*TraitsArray.GetPtr());
    }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* const MHeap;
    SPtr<XMLSupport> XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<int, 6, 64, 329> CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
    SPtr<Instances::fl::Namespace> XMLNamespace;
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    SPtr<ClassTraits::fl::Array> TraitsArray;
};

class ArrayBase {
public:
    ArrayBase(VM& vm, const void* vt) : vftable(vt), Fixed(false), VMRef(vm) {}

    VM& GetVM() const { return VMRef; }
    bool GetFixed() const { return Fixed; }
    CheckResult CheckFixed() {
        if (Fixed) {
            GetVM().AS3_VM_ThrowRangeError(VM::Error(VM::eVectorFixedError, GetVM()));
        }
        return !Fixed;
    }

    const void* vftable;
    bool Fixed;
    VM& VMRef;
};

template <class ValueT>
class VectorBase : public AS3::ArrayBase {
public:
    VectorBase(MemoryHeap* pheap, VM& vm) : AS3::ArrayBase(vm, DAT_142ee5620), ValueA(pheap) {}

    void Append(const VectorBase<ValueT>& other);
    void PushBack(const ValueT& v) {
        if (CheckFixed()) {
            ValueA.PushBack(v);
        }
    }

    template <class T>
    void Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj);

    ArrayDH<ValueT, 2, ArrayDefaultPolicy> ValueA;
};

namespace Instances {
namespace fl_vec {

class Vector_int : public fl::Object {
public:
    Vector_int(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee6020, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_int& other) { V.Append(other.V); }
    void PushBack(long v);

    VectorBase<long> V;
};

class Vector_uint : public fl::Object {
public:
    Vector_uint(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee6020, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_uint& other) { V.Append(other.V); }
    void PushBack(unsigned long v);

    VectorBase<unsigned long> V;
};

class Vector_String : public fl::Object {
public:
    Vector_String(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee6020, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_String& other) { V.Append(other.V); }
    void PushBack(ASStringNode* v);

    VectorBase<Ptr<ASStringNode> > V;
};

class Vector_object : public fl::Object {
public:
    Vector_object(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee6020, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_object& other) { V.Append(other.V); }
    void PushBack(const Value& v) { V.PushBack(v); }

    VectorBase<Value> V;
};

} // namespace fl_vec
} // namespace Instances

template <class ValueT>
template <class T>
void VectorBase<ValueT>::Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj) {
    VM& vm = GetVM();
    const ClassTraits::Traits& ct = currObj.GetTraits().AS3_Traits_GetConstructor().GetClassTraits();
    InstanceTraits::Traits& it = reinterpret_cast<InstanceTraits::Traits&>(currObj.GetTraits());
    T* v = new (it.Alloc()) T(it);
    result.Pick(v);
    v->Append(currObj);

    for (unsigned int i = 0; i < argc; ++i) {
        const Value& val = argv[i];
        const Traits& vt = vm.GetValueTraits(val);
        const ClassTraits::Traits& arg_ct = vm.GetClassTraits(val);
        if (vt.IsObjectType()) {
            if (vm.GetClassTraitsArray().IsParentTypeOf(arg_ct)) {
                GetVM().AS3_VM_ThrowError(VM::Error(VM::eNotImplementedError, GetVM()));
                return;
            }
            if (&ct == &arg_ct) {
                v->Append(*static_cast<const T*>(val.GetObject()));
            } else {
                GetVM().AS3_VM_ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        } else {
            if (ct.IsParentTypeOf(GetVM().GetClassTraits(val))) {
                v->PushBack(val);
            } else {
                GetVM().AS3_VM_ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        }
    }
}

template void VectorBase<Value>::Concat<Instances::fl_vec::Vector_object>(Value&, unsigned int, const Value* const, Instances::fl_vec::Vector_object&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422ad140

// @f4 0x1422ad340
// Scaleform::GFx::AS3::VectorBase<unsigned long>::Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>   as3_obj_vec_vectorbase.h:504
namespace f4m_1422ad350 {
// src: PC_PDB_2019 0x1422ad350

namespace Scaleform {

extern "C" const void* DAT_142ee5910[];
extern "C" const void* DAT_142ee58e8[];

class MemoryHeap;

template <int SID>
class NewOverrideBase {
};

struct ArrayDefaultPolicy {
    ArrayDefaultPolicy() : Capacity(0) {}
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;
    ArrayDataBase() : Data(nullptr), Size(0), Policy() {}

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template <class T, int SID>
struct AllocatorDH {
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    ArrayDataDH(MemoryHeap* pheap) : pHeap(pheap) {}

    void PushBack(const T& val);

    const MemoryHeap* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    ArrayBase(MemoryHeap* pheap) : Data(pheap) {}

    void PushBack(const typename ArrayData::ValueType& val);

    ArrayData Data;
};

template <class T, int SID, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > {
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > BaseType;
    ArrayDH(MemoryHeap* pheap) : BaseType(pheap) {}

    void PushBack(const T& val) { this->Data.PushBack(val); }
};

template <class T, int SID, class Policy>
class ArrayLH_POD {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int SID, class Policy>
class ArrayLH {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int N1, int N2, int SID>
class ArrayPagedCC {
public:
    unsigned char Data[176];
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr(const Ptr& o);
    ~Ptr();
    Ptr& operator=(const Ptr& o);
    T* GetPtr() const { return pObject; }
};

namespace GFx {

class ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    union {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

class VM;
class Object;
class Class;
class Traits;
class VTable;
class VMAbcFile;
class WeakProxy;
struct TypeInfo;
struct ThunkInfo;
class GlobalSlotIndex;
class AbsoluteIndex;
class Multiname;
class PropRef;
struct SlotInfo {
    enum Attribute {};
};
struct CheckResult {
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};
template <int SID>
class RefCountCollector;

namespace InstanceTraits {
class Traits;
class Function;
}

namespace ClassTraits {
class Traits;
class ClassClass;
class Function;
namespace fl {
class Object;
class Namespace;
class Boolean;
class Number;
class int_;
class uint;
class String;
class Array;
class QName;
class Catch;
class Domain;
}
namespace fl_vec {
class Vector;
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
}
namespace fl_system {
class ApplicationDomain;
}
}

namespace Instances {
class Function;
class ThunkFunction;
namespace fl {
class Object;
class Namespace;
class Array;
class GlobalObject;
class GlobalObjectCPP;
class GlobalObjectScript;
class XMLList;
}
namespace fl_vec {
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
class Vector_object;
}
}

class VMAppDomain;
class XMLSupport;
class StringManager;
class FlashUI;
enum BuiltinTraitsType {};

template <class T>
class SPtr {
public:
    T* pObject;

    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }
};

template <class T>
class AutoPtr {
public:
    T* pObject;
    bool Owner;
};

class Value {
public:
    struct VStruct {
        union V1U {
            bool VBool;
            long VInt;
            unsigned long VUInt;
            ASStringNode* VStr;
            Object* VObj;
            Class* VClass;
            Instances::Function* VFunct;
            const ThunkInfo* VThunk;
            Instances::ThunkFunction* VThunkFunct;
            Instances::fl::Namespace* VNs;
            InstanceTraits::Traits* ITr;
            ClassTraits::Traits* CTr;
        } _1;
        union V2U {
            Object* VObj;
            Class* VClass;
            void* pRaw;
        } _2;
    };

    union VU {
        double VNumber;
        VStruct VS;
    };

    union Extra {
        WeakProxy* pWeakProxy;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    void Pick(Object* pObj);

    operator long() const { return value.VS._1.VInt; }
    operator unsigned long() const { return value.VS._1.VUInt; }
    operator ASStringNode*() const { return value.VS._1.VStr; }
    Object* GetObject() const { return value.VS._1.VObj; }
};

template <int SID>
class RefCountBaseGC : public NewOverrideBase<SID> {
public:
    const void* vftable;

    union {
        RefCountCollector<SID>* _pRCC;
        unsigned __int64 pRCCRaw;
    };
    union {
        const RefCountBaseGC<SID>* pNext;
        const RefCountBaseGC<SID>* pNextRoot;
    };
    union {
        const RefCountBaseGC<SID>* pPrev;
        const RefCountBaseGC<SID>* pPrevRoot;
    };
    unsigned long RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328> {
public:
};

class Slots {
public:
    unsigned char Data[48];
};

class AbsoluteIndex {
public:
    __int64 Index;
};

class Traits : public GASRefCountBase, public Slots {
public:
    const Class& AS3_Traits_GetConstructor() const;
    void* Alloc() const;

    VM& GetVM() const { return *pVM; }
    bool IsObjectType() const { return (Flags & 1) != 0; }

    AbsoluteIndex FirstOwnSlotInd;
    unsigned __int64 FixedValueSlotNumber;
    unsigned int MemSize;
    __int64 Flags;
    BuiltinTraitsType TraitsType;
    VM* pVM;
    SPtr<Class> pConstructor;
    SPtr<const Traits> pParent;
    AutoPtr<VTable> pVTable;
    ArrayDH<Value, 2, ArrayDefaultPolicy> InitScope;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    SPtr<Instances::fl::Namespace> Ns;
};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    bool IsParentTypeOf(const Traits& other) const;

    SPtr<InstanceTraits::Traits> ITraits;
};
} // namespace ClassTraits

class Object : public GASRefCountBase {
public:
    struct DynAttrsKey {
        class HashFunctor {};
    };
    class UserDataHolder;

    const Traits& GetTraits() const { return *pTraits; }
    Traits& GetTraits() { return *pTraits; }

    SPtr<Traits> pTraits;
    unsigned __int64 DynAttrs;
    UserDataHolder* pUserDataHolder;
};

class Instance : public Object {
public:
    Instance(InstanceTraits::Traits& t);
};

class Class : public Object {
public:
    const ClassTraits::Traits& GetClassTraits() const {
        return reinterpret_cast<const ClassTraits::Traits&>(GetTraits());
    }

    SPtr<Class> ParentClass;
    SPtr<Object> pPrototype;
};

namespace Instances {
namespace fl {
class Object : public Instance {
protected:
    Object(InstanceTraits::Traits& t);
};
} // namespace fl
} // namespace Instances

class ValueStack {
public:
    unsigned char Data[32];
};

class ValueRegisterFile {
public:
    unsigned char Data[40];
};

class VM : public NewOverrideBase<329> {
public:
    enum ErrorID {
        eNotImplementedError = 1001,
        eCheckTypeFailedError = 1034,
        eVectorFixedError = 1126,
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);
        ~Error() {}

        ErrorID ID;
        ASString Message;
    };

    class GCGuard {
    public:
        void* pGC;
    };

    const void* vftable;

    Traits& GetValueTraits(const Value& v) const;
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void AS3_VM_ThrowError(const Error& e);
    void AS3_VM_ThrowRangeError(const Error& e);
    void AS3_VM_ThrowTypeError(const Error& e);

    MemoryHeap* GetMemoryHeap() const { return MHeap; }
    const ClassTraits::Traits& GetClassTraitsArray() const {
        return reinterpret_cast<const ClassTraits::Traits&>(*TraitsArray.GetPtr());
    }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* const MHeap;
    SPtr<XMLSupport> XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<int, 6, 64, 329> CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
    SPtr<Instances::fl::Namespace> XMLNamespace;
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    SPtr<ClassTraits::fl::Array> TraitsArray;
};

class ArrayBase {
public:
    ArrayBase(VM& vm, const void* vt) : vftable(vt), Fixed(false), VMRef(vm) {}

    VM& GetVM() const { return VMRef; }
    bool GetFixed() const { return Fixed; }
    CheckResult CheckFixed() {
        if (Fixed) {
            GetVM().AS3_VM_ThrowRangeError(VM::Error(VM::eVectorFixedError, GetVM()));
        }
        return !Fixed;
    }

    const void* vftable;
    bool Fixed;
    VM& VMRef;
};

template <class ValueT>
class VectorBase : public AS3::ArrayBase {
public:
    VectorBase(MemoryHeap* pheap, VM& vm) : AS3::ArrayBase(vm, DAT_142ee58e8), ValueA(pheap) {}

    void Append(const VectorBase<ValueT>& other);
    void PushBack(const ValueT& v) {
        if (CheckFixed()) {
            ValueA.PushBack(v);
        }
    }

    template <class T>
    void Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj);

    ArrayDH<ValueT, 2, ArrayDefaultPolicy> ValueA;
};

namespace Instances {
namespace fl_vec {

class Vector_int : public fl::Object {
public:
    Vector_int(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee5910, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_int& other) { V.Append(other.V); }
    void PushBack(long v);

    VectorBase<long> V;
};

class Vector_uint : public fl::Object {
public:
    Vector_uint(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee5910, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_uint& other) { V.Append(other.V); }
    void PushBack(unsigned long v);

    VectorBase<unsigned long> V;
};

class Vector_String : public fl::Object {
public:
    Vector_String(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee5910, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_String& other) { V.Append(other.V); }
    void PushBack(ASStringNode* v);

    VectorBase<Ptr<ASStringNode> > V;
};

class Vector_object : public fl::Object {
public:
    Vector_object(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee5910, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_object& other) { V.Append(other.V); }
    void PushBack(const Value& v) { V.PushBack(v); }

    VectorBase<Value> V;
};

} // namespace fl_vec
} // namespace Instances

template <class ValueT>
template <class T>
void VectorBase<ValueT>::Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj) {
    VM& vm = GetVM();
    const ClassTraits::Traits& ct = currObj.GetTraits().AS3_Traits_GetConstructor().GetClassTraits();
    InstanceTraits::Traits& it = reinterpret_cast<InstanceTraits::Traits&>(currObj.GetTraits());
    T* v = new (it.Alloc()) T(it);
    result.Pick(v);
    v->Append(currObj);

    for (unsigned int i = 0; i < argc; ++i) {
        const Value& val = argv[i];
        const Traits& vt = vm.GetValueTraits(val);
        const ClassTraits::Traits& arg_ct = vm.GetClassTraits(val);
        if (vt.IsObjectType()) {
            if (vm.GetClassTraitsArray().IsParentTypeOf(arg_ct)) {
                GetVM().AS3_VM_ThrowError(VM::Error(VM::eNotImplementedError, GetVM()));
                return;
            }
            if (&ct == &arg_ct) {
                v->Append(*static_cast<const T*>(val.GetObject()));
            } else {
                GetVM().AS3_VM_ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        } else {
            if (ct.IsParentTypeOf(GetVM().GetClassTraits(val))) {
                v->PushBack(val);
            } else {
                GetVM().AS3_VM_ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        }
    }
}

template void VectorBase<unsigned long>::Concat<Instances::fl_vec::Vector_uint>(Value&, unsigned int, const Value* const, Instances::fl_vec::Vector_uint&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422ad350

// @f4 0x1422ad8f0
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::DeleteMultipleAt<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>   as3_obj_vec_vectorbase.h:938
namespace f4m_1422ad900 {
// src: PC_PDB_2019 0x1422ad900 (Scaleform/GFx/AS3/Obj/Vec/AS3_Obj_Vec_All.cpp)
// VectorBase<Value>::DeleteMultipleAt<Vector_object>: copies the removed values into the 'deleted' vector, then
// removes them.

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {
};

// src: Scaleform SDK (ArrayDataDH)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH {
    typedef T ValueType;

    void PushBack(const T& val);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
    const void* pHeap;
};

// src: Scaleform SDK (ArrayBase)
template <class ArrayData>
class ArrayBase {
public:
    typedef typename ArrayData::ValueType ValueType;

    UPInt GetSize() const { return Data.Size; }
    void PushBack(const ValueType& val) { Data.PushBack(val); }
    void RemoveMultipleAt(UPInt index, UPInt num);
    ValueType& operator[](UPInt index) { return Data.Data[index]; }

    ArrayData Data;
};

// src: Scaleform SDK (ArrayDH)
template <class T, int SID, class SizePolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
};

namespace GFx {

struct ASStringNode {
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

// src: Scaleform SDK (AS3 Value, 32 bytes)
class Value {
public:
    unsigned Flags;
    void* Bonus;
    void* value[2];
};

class VM {
public:
    enum ErrorID {
        eVectorFixedError = 1126
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        int ID;
        ASString Message;
    };

    void ThrowSecurityError(const Error& e);   // 0x1420d87c0, the name the shared symbols give this address
};

// src: PC_PDB_2019 (Scaleform::GFx::AS3::CheckResult)
class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

    bool Result;
};

// src: Scaleform SDK (AS3 ArrayBase)
class ArrayBase {
public:
    VM& GetVM() const { return *pVM; }

    bool CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* vtable;   // 00
    bool Fixed;     // 08
    VM* pVM;        // 10
};

namespace Instances { namespace fl_vec { class Vector_object; } }

// src: Scaleform SDK (AS3 VectorBase<T>)
template <class T>
class VectorBase : public ArrayBase {
public:
    CheckResult PushBack(const T& v)
    {
        if (CheckFixed())
        {
            ValueA.PushBack(v);
            return true;
        }
        return false;
    }

protected:
    template <class VectorType>
    void DeleteMultipleAt(UPInt pos, UPInt count, VectorType& deleted)
    {
        for (UPInt i = 0; i < count && pos + i < ValueA.GetSize(); ++i)
            deleted.PushBack(ValueA[pos + i]);
        ValueA.RemoveMultipleAt(pos, count);
    }

public:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 18
};

namespace Instances {
namespace fl {
// src: Scaleform SDK (AS3 Object instance, reduced)
class Object {
public:
    void* vtable;
    char m_unk08[0x38];
};
}

namespace fl_vec {
// src: Scaleform SDK (AS3 Vector.<*> instance)
class Vector_object : public fl::Object {
public:
    void PushBack(const Value& v) { V.PushBack(v); }

    VectorBase<Value> V;   // 40
};
}
}

template void VectorBase<Value>::DeleteMultipleAt<Instances::fl_vec::Vector_object>(UPInt pos, UPInt count, Instances::fl_vec::Vector_object& deleted);

}
}
}
}   // namespace f4m_1422ad900

// @f4 0x1422b1eb0
// Scaleform::GFx::AS3::VectorBase<long>::Pop<long>   as3_obj_vec_vectorbase.h:588
namespace f4m_1422b1ec0 {
// src: PDB 1.10.155

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    void Resize(size_t newSize);
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void Pop_1422b1ec0(long& result);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<long>::Pop_1422b1ec0(long& result) {
    if (!CheckFixed()) {
        return;
    }
    if (static_cast<uint32_t>(V.Size) > 0) {
        long val = V.Data[V.Size - 1];
        V.Resize(V.Size - 1);
        result = val;
    }
}
}   // namespace f4m_1422b1ec0

// @f4 0x1422b1f40
// Scaleform::GFx::AS3::VectorBase<unsigned long>::Pop<unsigned long>   as3_obj_vec_vectorbase.h:588
namespace f4m_1422b1f50 {
namespace Scaleform
{
	struct ArrayDefaultPolicy {};
	template <class T, int SID> struct AllocatorDH {};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataDH
	{
		void Resize(size_t newSize);
		T* Data;
		size_t Size;
		size_t Policy;
	};

	namespace GFx
	{
		class ASStringNode
		{
		public:
			void ReleaseNode();
			void Release()
			{
				if (--RefCount == 0)
					ReleaseNode();
			}
			uint8_t unk00[0x18];
			int RefCount;  // 18
		};

		class ASString
		{
		public:
			~ASString() { pNode->Release(); }
			ASStringNode* pNode;
		};

		namespace AS3
		{
			class VM
			{
			public:
				enum ErrorID { eVectorFixedError = 1126 };

				class Error
				{
				public:
					Error(ErrorID id, VM& vm);
					ErrorID ID;
					ASString Message;
				};

				void ThrowSecurityError(const Error& e);
			};

			template <class T>
			class VectorBase
			{
			public:
				bool CheckFixed() const
				{
					if (Fixed)
						GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
					return !Fixed;
				}
				VM& GetVM() const { return *pVM; }
				uint32_t GetSize() const { return static_cast<uint32_t>(V.Size); }

				template <class U> void Pop(U& result);

				uint64_t unk00;  // 00
				bool Fixed;      // 08
				VM* pVM;         // 10
				ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;  // 18
			};

			// src: PC_PDB_2019 0x1422b1f50
			template <>
			template <>
			void VectorBase<unsigned long>::Pop<unsigned long>(unsigned long& result)
			{
				if (CheckFixed() && GetSize() > 0) {
					const unsigned long back = V.Data[V.Size - 1];
					V.Resize(V.Size - 1);
					result = back;
				}
			}
		}
	}
}
}   // namespace f4m_1422b1f50

// @f4 0x1422b2060
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Pop<Scaleform::GFx::ASString>   as3_obj_vec_vectorbase.h:588
namespace f4m_1422b2070 {
namespace Scaleform
{

template <class T>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr<T>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    operator T*() const { return pObject; }

    T* pObject;
};

struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, int SID>
struct AllocatorDH
{
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase
{
public:
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

template <class T, int SID, class SizePolicy = ArrayDefaultPolicy>
class ArrayDataDH : public ArrayDataBase<T, AllocatorDH<T, SID>, SizePolicy>
{
public:
    const void* pHeap;
};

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
    uint32_t RefCount;
};

class ASStringManager
{
public:
    void* pHeap;
    void* pStringNodePages;
    void* pFreeStringNodes;
    void* pTextBufferPages;
    void* pFreeTextBuffers;
    void* pLog;
    size_t AllocSize;
    size_t StringSetTable;
    size_t StringSetBuckets;
    size_t StringSetCount;
    size_t StringSetReserve;
    size_t StringSetMask;
    size_t StringSetFlags;
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0)
            p->ReleaseNode();
    }

    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    void Clear()
    {
        AssignNode(&pNode->pManager->EmptyStringNode);
    }

    ASStringNode* pNode;
};

namespace AS3
{

class VM
{
public:
    enum ErrorID
    {
        eVectorFixedError = 1126
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int ID;
        ASString Message;
    };

    void ThrowSecurityError(const Error& e);
};

class VectorBaseBase
{
public:
    virtual ~VectorBaseBase();

    bool Fixed;
    VM* pVM;
};

template <class T>
class VectorBase : public VectorBaseBase
{
public:
    template <class RT>
    void Pop(RT& result);

    ArrayDataDH<T, 2> V;
};

}
}
}

// src: PC_PDB_2019 0x1422b2070
template <>
template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Pop<Scaleform::GFx::ASString>(
    Scaleform::GFx::ASString& result)
{
    if (Fixed) {
        VM* vm = pVM;
        vm->ThrowSecurityError(VM::Error(VM::eVectorFixedError, *vm));
    }

    if (!Fixed && static_cast<uint32_t>(V.Size) > 0) {
        ArrayDataDH<Ptr<GFx::ASStringNode>, 2>& arr = V;
        Ptr<GFx::ASStringNode> val(arr.Data[arr.Size - 1]);
        size_t oldSize = arr.Size;
        size_t newSize = oldSize - 1;
        arr.ResizeNoConstruct(arr.pHeap, newSize);
        if (newSize > oldSize) {
            Ptr<GFx::ASStringNode>* p = arr.Data + oldSize;
            size_t count = newSize - oldSize;
            while (count) {
                new (p) Ptr<GFx::ASStringNode>();
                ++p;
                --count;
            }
        }
        if (val)
            result.AssignNode(val);
        else
            result.Clear();
    }
}
}   // namespace f4m_1422b2070

// @f4 0x1422b3bf0
// Scaleform::Alg::ReverseArray<Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,2,Scaleform::ArrayDefaultPolicy> >   sf_alg.h:654
namespace f4m_1422b3c00 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount; // +0x18

    void AddRef() { ++RefCount; }
    void ReleaseNode();
};

class ASStringPtr {
public:
    ASStringNode* pNode;

    ASStringPtr(const ASStringPtr& o) {
        if (o.pNode)
            o.pNode->AddRef();
        pNode = o.pNode;
    }
    ~ASStringPtr() {
        if (pNode) {
            if (--pNode->RefCount == 0)
                pNode->ReleaseNode();
        }
    }
    ASStringPtr& operator=(const ASStringPtr& o) {
        if (o.pNode)
            o.pNode->AddRef();
        ASStringNode* old = pNode;
        if (old) {
            if (--old->RefCount == 0)
                old->ReleaseNode();
        }
        pNode = o.pNode;
        return *this;
    }
};

template <class T>
__forceinline void Swap(T& a, T& b) {
    T tmp(a);
    a = b;
    b = tmp;
}

class Arr_1422b3c00 {
public:
    ASStringPtr* Data; // +0x00
    unsigned __int64 Size; // +0x08

    void Reverse_1422b3c00();
};

void Arr_1422b3c00::Reverse_1422b3c00() {
    __int64 j = static_cast<__int64>(Size) - 1;
    for (__int64 i = 0; i < j; ++i, --j) {
        Swap(Data[i], Data[j]);
    }
}

}
}
}   // namespace f4m_1422b3c00

// @f4 0x1422b3ed0
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Shift<Scaleform::GFx::AS3::Value>   as3_obj_vec_vectorbase.h:638
namespace f4m_1422b3ee0 {
namespace Scaleform {

typedef size_t UPInt;

class MemoryHeap;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH {
    T* Data;
    UPInt Size;
    SizePolicy Policy;
    MemoryHeap* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    void RemoveAt(UPInt index);

    UPInt GetSize() const { return Data.Size; }

    ArrayData Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
public:
    T& operator[](UPInt index) { return this->Data.Data[index]; }
};

namespace GFx {

class ASStringManager;

class ASStringNode {
public:
    void ReleaseNode();

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class Value {
public:
    void Assign(const Value& other);

    Value& operator=(const Value& other) {
        Assign(other);
        return *this;
    }

    unsigned long Flags;
    void* Bonus;
    void* pValue;
    void* pValueExtra;
};

class VM {
public:
    enum ErrorID {
        eVectorFixedError = 1126
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        int ID;
        ASString Message;
    };

    void ThrowSecurityError(const Error& e);
};

class ArrayBase {
public:
    VM& GetVM() const { return VMRef; }

    bool CheckFixed() const {
        if (Fixed) {
            VM& vm = GetVM();
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }

    void* pUnknown00;
    bool Fixed;
    VM& VMRef;
};

template <class T>
class VectorBase : public ArrayBase {
public:
    template <class U>
    void Shift(U& result) {
        if (CheckFixed() && ValueA.GetSize() != 0) {
            result = ValueA[0];
            ValueA.RemoveAt(0);
        }
    }

    ArrayDH<T> ValueA;
};

// src: PC_PDB_2019 0x1422b3ee0
template void VectorBase<Value>::Shift<Value>(Value& result);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422b3ee0

// @f4 0x1422b4700
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Sort<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>   as3_obj_vec_vectorbase.h:651
namespace f4m_1422b4710 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Vec/AS3_Obj_Vec_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422b4710
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
template <typename T1, typename T2>
struct Pair
{
    T1 First;
    T2 Second;
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
public:
    static void*   Alloc(const void* pheap, UPInt size, const char*, unsigned);
    static void*   Realloc(void* p, UPInt newSize, const char*, unsigned);
    static void Free(void *p)
    {
        Memory::Free(p);
    }
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p)
    {
        ::new(p) T;
    }
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i=0; i< count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p);
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
    static bool IsMovable() ;
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return 0; }
    UPInt GetCapacity()    const      { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}
    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }
    UPInt GetCapacity() const
    {
        return Policy.GetCapacity();
    }
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            return;
        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();
        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                if (Allocator::IsMovable())
                {
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ready\\sflayout\\shadow_kept\\Src\\Kernel/SF_Array.h", 137);
                }
                else
                {
                    T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ready\\sflayout\\shadow_kept\\Src\\Kernel/SF_Array.h", 142);
                    UPInt i, s;
                    s = (Size < newCapacity) ? Size : newCapacity;
                    for (i = 0; i < s; ++i)
                    {
                        Allocator::Construct(&newData[i], Data[i]);
                        Allocator::Destruct(&Data[i]);
                    }
                    for (i = s; i < Size; ++i)
                    {
                        Allocator::Destruct(&Data[i]);
                    }
                    Allocator::Free(Data);
                    Data = newData;
                }
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ready\\sflayout\\shadow_kept\\Src\\Kernel/SF_Array.h", 161);
            }
            Policy.SetCapacity(newCapacity);
        }
    }
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    ArrayDataDH(MemoryHeap* heap)
        : BaseType(), pHeap(heap) { }
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if(newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    typedef ArrayBase<ArrayData>                SelfType;
    ArrayBase(MemoryHeap* heap)
        : Data(heap) {}
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Resize(UPInt newSize)       { Data.Resize(newSize); }
    const ValueType& At(UPInt index) const
    {
        return Data.Data[index];
    }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
    const SelfType& operator = (const SelfType& a)
    {
        Resize(a.GetSize());
        for (UPInt i = 0; i < Data.Size; i++) {
            *(Data.Data + i) = a[i];
        }
        return *this;
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >     BaseType;
    ArrayDH(MemoryHeap* heap) : BaseType(heap) {}
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
}
namespace Scaleform { namespace Alg {
template<class Array, class Less>
bool QuickSortSlicedSafe(Array& arr, UPInt start, UPInt end, Less less);
template<class Array, class Less>
bool QuickSortSafe(Array& arr, Less less)
{
    return QuickSortSlicedSafe(arr, 0, arr.GetSize(), less);
}
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template <typename T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
public:
    T* GetPtr() const { return pV; }
private:
    T* pV;
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    void    AddRef()
    {
        RefCount++;
    }
    void    Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
};
struct ASStringNodeHolder
{
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
public:
    ~ASString()
    {
        pNode->Release();
    }
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class VM;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;
public:
    SelfType& operator =(ObjType* p)
    {
        return SetPtr(p);
    }
    SelfType& operator =(Pickable<ObjType> v)
    {
        return Pick(v);
    }
public:
    SelfType& Pick(Pickable<ObjType> v)
    {
        if (v.GetPtr() != pObject)
        {
            Release();
            pObject = v.GetPtr();
        }
        return *this;
    }
public:
    SelfType& SetPtr(ObjType* p)
    {
        if (p != pObject)
        {
            if (p)
                p->AddRef();
            Release();
            pObject = p;
        }
        return *this;
    }
public:
    ObjType* operator->() const
    {
        return pObject;
    }
    operator ObjType*() const
    {
        return pObject;
    }
private:
    void Release()
    {
        if (pObject)
        {
            if ((Scaleform::UPInt)pObject & 1)
                pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class CheckResult
{
public:
    CheckResult(bool r)
        : Result(r)
    {
    }
public:
    operator bool() const
    {
        return Result;
    }
private:
    bool Result;
};
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
public:
    inline
    Value() : Flags(kUndefined)
    {
    }
    ~Value()
    {
        Release();
    }
public:
    void Assign(const Value& other);
public:
    Value& operator =(const Value& other) { Assign(other); return *this; }
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    CheckResult Convert2Int32(SInt32& result) const;
public:
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }
    static bool IsString(const KindType k) { return k == kString; }
    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }
    static bool IsFunction(const KindType k) { return k == kFunction; }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    static bool IsThunk(const KindType k) { return k == kThunk; }
    static bool IsThunkFunction(const KindType k) { return k == kThunkFunction; }
    static bool IsMethodInd(const KindType k) { return k == kMethodInd; }
    static bool IsVTableInd(const KindType k) { return k == kVTableInd; }
    static bool IsClosure(const KindType k) { return k > kThunkFunction; }
    static bool IsCallable(const KindType k) { return IsClosure(k) || IsFunction(k) || IsThunk(k) || IsThunkFunction(k) || IsMethodInd(k) || IsVTableInd(k) || k == kObject || k == kClass; }
    bool IsCallable() const { return IsCallable(GetKind()); }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void ReleaseInternal();
    void ReleaseWeakRef();
    inline
    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
    template <typename T> friend class SPtr;
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    enum
    {
        Flag_InRootList     = 0x80000000u,
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_DeleteLast     = 0x8000000,
        Flag_HasWeakRef     = 0x4000000,
        Flag_HasFinalize    = 0x2000000,
        Flag_InList         = 0x1000000,
        Flag_DelayedRelease = 0x0800000,
        Flag_ToBeFinalized  = 0x0400000,
        Mask_RefCount       = 0x03FFFFF
    };
    enum States
    {
        State_InUse     = 0,
        State_InCycle   = 1,
        State_Garbage   = 2,
        State_Root      = 3,
        State_Removed   = 4,
        State_TempInUse = 5
    };
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
    void Increment() const
    {
        ++RefCount;
    }
    unsigned Decrement() const
    {
        return ((--RefCount) & Mask_RefCount);
    }
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }
    void ReleaseInternal() const;
private:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
private:
    void Release() const;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_RefCountBaseGC.h
template <int Stat>
inline
void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
enum BuiltinTraitsType
{
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_Vector_object,
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch,
    Traits_DisplayObject_Begin,
    Traits_DisplayObject = Traits_DisplayObject_Begin,
    Traits_InteractiveObject,
    Traits_Shape,
    Traits_MorphShape,
    Traits_AVM1Movie,
    Traits_Bitmap,
    Traits_SimpleButton,
    Traits_DisplayObjectContainer,
    Traits_Sprite,
    Traits_MovieClip,
    Traits_Stage,
    Traits_Loader,
    Traits_DisplayObject_End, Traits_ByteArray, Traits_Vector_int, Traits_Vector_uint, Traits_Vector_double, Traits_Vector_String
};
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const;
public:
    Traits& GetTraits()
    {
        return *pTraits;
    }
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
public:
    typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
    struct Pair
    {
    };
    typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
    UPInt           FirstOwnSlotNum;
    const Slots*    Parent;
    VArrayType      VArray;
    SetType         Set;
};
class Traits : public GASRefCountBase, public Slots
{
public:
    VM& GetVM() const
    {
        return *pVM;
    }
public:
    void* Alloc() const;
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
public:
     void operator delete (void *ptr, void *ptr2) ;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    protected:
        Object(InstanceTraits::Traits& t);
    };
}}
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class FlashUI
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();
public:
    enum ErrorID
    {
        eOutOfMemoryError                               = 1000,
        eNotImplementedError                            = 1001,
        eInvalidPrecisionError                          = 1002,
        eInvalidRadixError                              = 1003,
        eInvokeOnIncompatibleObjectError                = 1004,
        eArrayIndexNotIntegerError                      = 1005,
        eCallOfNonFunctionError                         = 1006,
        eConstructOfNonFunctionError                    = 1007,
        eAmbiguousBindingError                          = 1008,
        eConvertNullToObjectError                       = 1009,
        eConvertUndefinedToObjectError                  = 1010,
        eIllegalOpcodeError                             = 1011,
        eLastInstExceedsCodeSizeError                   = 1012,
        eFindVarWithNoScopeError                        = 1013,
        eClassNotFoundError                             = 1014,
        eIllegalSetDxns                                 = 1015,
        eDescendentsError                               = 1016,
        eScopeStackOverflowError                        = 1017,
        eScopeStackUnderflowError                       = 1018,
        eGetScopeObjectBoundsError                      = 1019,
        eCannotFallOffMethodError                       = 1020,
        eInvalidBranchTargetError                       = 1021,
        eIllegalVoidError                               = 1022,
        eStackOverflowError                             = 1023,
        eStackUnderflowError                            = 1024,
        eInvalidRegisterError                           = 1025,
        eSlotExceedsCountError                          = 1026,
        eMethodInfoExceedsCountError                    = 1027,
        eDispIdExceedsCountError                        = 1028,
        eDispIdUndefinedError                           = 1029,
        eStackDepthUnbalancedError                      = 1030,
        eScopeDepthUnbalancedError                      = 1031,
        eCpoolIndexRangeError                           = 1032,
        eCpoolEntryWrongTypeError                       = 1033,
        eCheckTypeFailedError                           = 1034,
        eIllegalSuperCallError                          = 1035,
        eCannotAssignToMethodError                      = 1037,
        eRedefinedError                                 = 1038,
        eCannotVerifyUntilReferencedError               = 1039,
        eCantUseInstanceofOnNonObjectError              = 1040,
        eIsTypeMustBeClassError                         = 1041,
        eInvalidMagicError                              = 1042,
        eInvalidCodeLengthError                         = 1043,
        eInvalidMethodInfoFlagsError                    = 1044,
        eUnsupportedTraitsKindError                     = 1045,
        eMethodInfoOrderError                           = 1046,
        eMissingEntryPointError                         = 1047,
        ePrototypeTypeError                             = 1049,
        eConvertToPrimitiveError                        = 1050,
        eIllegalEarlyBindingError                       = 1051,
        eInvalidURIError                                = 1052,
        eIllegalOverrideError                           = 1053,
        eIllegalExceptionHandlerError                   = 1054,
        eWriteSealedError                               = 1056,
        eIllegalSlotError                               = 1057,
        eIllegalOperandTypeError                        = 1058,
        eClassInfoOrderError                            = 1059,
        eClassInfoExceedsCountError                     = 1060,
        eNumberOutOfRangeError                          = 1061,
        eWrongArgumentCountError                        = 1063,
        eCannotCallMethodAsConstructor                  = 1064,
        eUndefinedVarError                              = 1065,
        eFunctionConstructorError                       = 1066,
        eIllegalNativeMethodBodyError                   = 1067,
        eCannotMergeTypesError                          = 1068,
        eReadSealedError                                = 1069,
        ePropertyNotFoundError                          = 1069,
        eCallNotFoundError                              = 1070,
        eAlreadyBoundError                              = 1071,
        eZeroDispIdError                                = 1072,
        eDuplicateDispIdError                           = 1073,
        eConstWriteError                                = 1074,
        eMathNotFunctionError                           = 1075,
        eMathNotConstructorError                        = 1076,
        eWriteOnlyError                                 = 1077,
        eIllegalOpMultinameError                        = 1078,
        eIllegalNativeMethodError                       = 1079,
        eIllegalNamespaceError                          = 1080,
        eReadSealedErrorNs                              = 1081,
        eNoDefaultNamespaceError                        = 1082,
        eXMLPrefixNotBound                              = 1083,
        eXMLBadQName                                    = 1084,
        eXMLUnterminatedElementTag                      = 1085,
        eXMLOnlyWorksWithOneItemLists                   = 1086,
        eXMLAssignmentToIndexedXMLNotAllowed            = 1087,
        eXMLMarkupMustBeWellFormed                      = 1088,
        eXMLAssigmentOneItemLists                       = 1089,
        eXMLMalformedElement                            = 1090,
        eXMLUnterminatedCData                           = 1091,
        eXMLUnterminatedXMLDecl                         = 1092,
        eXMLUnterminatedDocTypeDecl                     = 1093,
        eXMLUnterminatedComment                         = 1094,
        eXMLUnterminatedAttribute                       = 1095,
        eXMLUnterminatedElement                         = 1096,
        eXMLUnterminatedProcessingInstruction           = 1097,
        eXMLNamespaceWithPrefixAndNoURI                 = 1098,
        eRegExpFlagsArgumentError                       = 1100,
        eNoScopeError                                   = 1101,
        eIllegalDefaultValue                            = 1102,
        eCannotExtendFinalClass                         = 1103,
        eXMLDuplicateAttribute                          = 1104,
        eCorruptABCError                                = 1107,
        eInvalidBaseClassError                          = 1108,
        eDanglingFunctionError                          = 1109,
        eCannotExtendError                              = 1110,
        eCannotImplementError                           = 1111,
        eCoerceArgumentCountError                       = 1112,
        eInvalidNewActivationError                      = 1113,
        eNoGlobalScopeError                             = 1114,
        eNotConstructorError                            = 1115,
        eApplyError                                     = 1116,
        eXMLInvalidName                                 = 1117,
        eXMLIllegalCyclicalLoop                         = 1118,
        eDeleteTypeError                                = 1119,
        eDeleteSealedError                              = 1120,
        eDuplicateMethodBodyError                       = 1121,
        eIllegalInterfaceMethodBodyError                = 1122,
        eFilterError                                    = 1123,
        eInvalidHasNextError                            = 1124,
        eOutOfRangeError                                = 1125,
        eVectorFixedError                               = 1126,
        eTypeAppOfNonParamType                          = 1127,
        eWrongTypeArgCountError                         = 1128,
        eFileOpenError                                  = 1500,
        eFileWriteError                                 = 1501,
        eScriptTimeoutError                             = 1502,
        eScriptTerminatedError                          = 1503,
        eEndOfFileError                                 = 1504,
        eStringIndexOutOfBoundsError                    = 1505,
        eInvalidRangeError                              = 1506,
        eNullArgumentError                              = 1507,
        eInvalidArgumentError                           = 1508,
        eShellCompressedDataError                       = 1509,
        eArrayFilterNonNullObjectError                  = 1510,
        eParamRangeError                                = 2006,
        eNullPointerError                               = 2007,
        eInvalidEnumError                               = 2008,
        eCannotInstantiateError                         = 2012,
        eArgumentError                                  = 2015,
        eAddObjectItselfError                           = 2024,
        eMustBeChildError                               = 2025,
        eMustBeNonNegative                              = 2027,
        eEOFError                                       = 2030,
        eCompressedDataError                            = 2058,
        eIllegalOperationError                          = 2077,
        eProxyGetPropertyError                          = 2088,
        eProxySetPropertyError                          = 2089,
        eProxyCallPropertyError                         = 2090,
        eProxyHasPropertyError                          = 2091,
        eProxyDeletePropertyError                       = 2092,
        eProxyGetDescendantsError                       = 2093,
        eProxyNextNameIndexError                        = 2105,
        eProxyNextNameError                             = 2106,
        eProxyNextValueError                            = 2107,
        eSceneNotFound                                  = 2108,
        eFrameLabelNotFoundInScene                      = 2109,
        eSWFHasInvalidData                              = 2136,
    };
public:
    class Error
    {
    public:
        Error(VM::ErrorID id, VM& vm);
    private:
        VM::ErrorID ID;
        ASString Message;
    };
public:
    MemoryHeap* GetMemoryHeap() const
    {
        return MHeap;
    }
public:
    void AS3_VM_ThrowRangeError(const Error& e);
    void AS3_VM_ThrowTypeError(const Error& e);
private:
    class GCGuard
    {
    };
private:
    bool                InDestructor;
    AS3::StringManager& StringManagerRef;
    GCGuard             GC;
    FlashUI&            UI;
    int                 InInitializer;
    MemoryHeap* const   MHeap;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Array : public Instances::fl::Object
    {
    public:
        enum SortFlags
        {
            SortFlags_CaseInsensitive    = 1,
            SortFlags_Descending         = 2,
            SortFlags_UniqueSort         = 4,
            SortFlags_ReturnIndexedArray = 8,
            SortFlags_Numeric            = 16,
            SortFlags_Locale             = 1024
        };
    };
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
typedef Pair<ASString, UInt32> StringIndPair;
typedef Pair<Value::Number, UInt32> NumberIndPair;
namespace Impl
{
class CompareAsNumberInd
{
public:
    typedef NumberIndPair DataType;
    CompareAsNumberInd(bool desc) : Desc(desc) {}
public:
    bool Equal(const DataType& a, const DataType& b) const
    {
        return a.First == b.First;
    }
private:
    const bool Desc;
};
class CompareAsStringInd
{
public:
    typedef StringIndPair DataType;
    CompareAsStringInd(bool desc, bool ci, bool use_locale)
        : Desc(desc)
        , CaseInsensitive(ci)
        , UseLocale(use_locale)
    {
    }
public:
    bool Equal(const DataType& a, const DataType& b) const
    {
        return Compare(a.First, b.First) == 0;
    }
private:
    int Compare(const ASString& a, const ASString& b) const;
private:
    const bool Desc;
    const bool CaseInsensitive;
    const bool UseLocale;
};
}
class ArrayBase
{
public:
    ArrayBase(VM& vm);
public:
    VM& GetVM() const { return VMRef; }
    bool GetFixed() const { return Fixed; }
public:
    CheckResult CheckFixed() const;
private:
    bool    Fixed;
    VM&     VMRef;
};
template <typename T>
class VectorBase : public ArrayBase
{
public:
    typedef ArrayDH<const T*>   ValuePtrArray;
public:
    class ArrayFunc
    {
    public:
        virtual ~ArrayFunc() {}
    public:
        virtual void operator()(UInt32 ind, const T& v) = 0;
    };
    void ForEach(ArrayFunc& f) const
    {
        const UPInt size = ValueA.GetSize();
        for (UInt32 i = 0; i < size; ++i)
            f(i, ValueA[i]);
    }
public:
    class CompareValuePtr
    {
    public:
        CompareValuePtr(VM& vm, const Value& f) : Vm(vm), Func(f) {}
    public:
        bool Equal(const T* a, const T* b) const;
    private:
        VM& Vm;
        const Value& Func;
    };
public:
    class Value2NumberCollector : public ArrayFunc
    {
    public:
        Value2NumberCollector(ArrayDH<NumberIndPair>& p)
            : Pairs(p)
        {
        }
    public:
        virtual void operator()(UInt32 ind, const T& v);
    private:
        ArrayDH<NumberIndPair>& Pairs;
    };
    class Value2StrCollector : public ArrayFunc
    {
    public:
        Value2StrCollector(VM& vm, ArrayDH<StringIndPair>& p)
            : Vm(vm)
            , Pairs(p)
        {
        }
    public:
        virtual void operator()(UInt32 , const T& v);
    private:
        VM& Vm;
        ArrayDH<StringIndPair>& Pairs;
    };
    class ValuePtrCollector : public ArrayFunc
    {
    public:
        ValuePtrCollector(ValuePtrArray& p) : Ptrs(p) {}
    public:
        virtual void operator()(UInt32 , const T& v);
    private:
        ValuePtrArray& Ptrs;
    };
public:
    VectorBase(MemoryHeap* heap, VM& vm)
        : ArrayBase(vm)
        , ValueA(heap)
    {
    }
public:
    virtual void  GetValue(UInt32 ind, Value& v) const ;
    void Append(const ArrayDH<T>& arr)
    {
        if (!CheckFixed())
            return;
        for (UPInt i = 0; i < arr.GetSize(); ++i)
            ValueA.PushBack(arr.At(i));
    }
    template <class I>
    void Sort(SPtr<I>& result, const Value& arg, I& currObj)
    {
        (result);(currObj);
        Value compareFunction;
        SInt32 flags = 0;
        if(arg.IsCallable())
            compareFunction = arg;
        else if (!arg.Convert2Int32(flags))
        {
            VM& vm = GetVM();
            return vm.AS3_VM_ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, vm
                ));
        }
        ArrayDH<T> newSA(GetVM().GetMemoryHeap());
        if (compareFunction.IsNullOrUndefined())
        {
            if ((flags & Instances::fl::Array::SortFlags_Numeric) != 0)
            {
                ArrayDH<NumberIndPair> pairs(GetVM().GetMemoryHeap());
                Value2NumberCollector vc(pairs);
                ForEach(vc);
                Impl::CompareAsNumberInd functor((flags & Instances::fl::Array::SortFlags_Descending) != 0);
                Alg::QuickSortSafe(pairs, functor);
                if ((flags & Instances::fl::Array::SortFlags_UniqueSort) != 0)
                {
                    for (UInt32 i = 1; i < pairs.GetSize(); ++i)
                    {
                        if (functor.Equal(pairs[i - 1], pairs[i]))
                        {
                            result = 0;
                            return;
                        }
                    }
                }
                for (UPInt i = 0; i < pairs.GetSize(); ++i)
                    newSA.PushBack(ValueA[pairs[i].Second]);
            }
            else
            {
                ArrayDH<StringIndPair> pairs(GetVM().GetMemoryHeap());
                Value2StrCollector vc(GetVM(), pairs);
                ForEach(vc);
                Impl::CompareAsStringInd functor (
                    (flags & Instances::fl::Array::SortFlags_Descending) != 0,
                    (flags & Instances::fl::Array::SortFlags_CaseInsensitive) != 0,
                    (flags & Instances::fl::Array::SortFlags_Locale) != 0
                    );
                Alg::QuickSortSafe(pairs, functor);
                if ((flags & Instances::fl::Array::SortFlags_UniqueSort) != 0)
                {
                    for (UInt32 i = 1; i < pairs.GetSize(); ++i)
                    {
                        if (functor.Equal(pairs[i - 1], pairs[i]))
                        {
                            result = 0;
                            return;
                        }
                    }
                }
                for (UPInt i = 0; i < pairs.GetSize(); ++i)
                    newSA.PushBack(ValueA[pairs[i].Second]);
            }
        } else
        {
            ValuePtrArray ptrs(GetVM().GetMemoryHeap());
            ValuePtrCollector vc(ptrs);
            ForEach(vc);
            CompareValuePtr functor(GetVM(), compareFunction);
            Alg::QuickSortSafe(ptrs, functor);
            if ((flags & Instances::fl::Array::SortFlags_UniqueSort) != 0)
            {
                for (UInt32 i = 1; i < ptrs.GetSize(); ++i)
                {
                    if (functor.Equal(ptrs[i - 1], ptrs[i]))
                    {
                        result = 0;
                        return;
                    }
                }
            }
            for (UPInt i = 0; i < ptrs.GetSize(); ++i)
                newSA.PushBack(typename ArrayDH<T>::ValueType(*ptrs[i]));
        }
        if (flags & Instances::fl::Array::SortFlags_ReturnIndexedArray)
        {
            typename I::TraitsType& itr = static_cast<typename I::TraitsType&>(currObj.GetTraits());
            result = itr.MakeInstance(itr);
            result->Append(newSA);
        } else
        {
            ValueA = newSA;
            result = &currObj;
        }
    }
private:
    ArrayDH<T>  ValueA;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits { namespace fl_vec
{
    class Vector_String;
}}
namespace Instances { namespace fl_vec
{
    class Vector_String : public Instances::fl::Object
    {
        friend class InstanceTraits::fl_vec::Vector_String;
    public:
        typedef InstanceTraits::fl_vec::Vector_String TraitsType;
    protected:
        Vector_String(InstanceTraits::Traits& t);
    public:
        void Append(const ArrayDH<Ptr<ASStringNode> >& arr) { V.Append(arr); }
    public:
        void AS3sort(SPtr<Instances::fl_vec::Vector_String>& result, const Value& comparefn);
    private:
        VectorBase<Ptr<ASStringNode> > V;
    };
}}
namespace InstanceTraits { namespace fl_vec
{
    class Vector_String : public fl::Object
    {
    public:
        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t)
        {
            return Pickable<Instances::fl_vec::Vector_String>(new(t.Alloc()) Instances::fl_vec::Vector_String(t));
        }
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_vec
{
    inline Vector_String::Vector_String(InstanceTraits::Traits& t)
    : Instances::fl::Object(t)
    , V(t.GetVM().GetMemoryHeap(), t.GetVM())
    {
    }
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
inline ArrayBase::ArrayBase(VM& vm)
: Fixed(false)
, VMRef(vm)
{
}
inline CheckResult ArrayBase::CheckFixed() const
{
    if (GetFixed())
        GetVM().AS3_VM_ThrowRangeError(VM::Error(VM::eVectorFixedError, GetVM() ));
    return !GetFixed();
}
}}}

namespace Scaleform { namespace GFx { namespace AS3 {
template void VectorBase<Ptr<ASStringNode>>::Sort<Instances::fl_vec::Vector_String>(SPtr<Instances::fl_vec::Vector_String>&, const Value&, Instances::fl_vec::Vector_String&);
}}}
}   // namespace f4m_1422b4710

// @f4 0x1422b5090
// Scaleform::GFx::AS3::VectorBase<double>::Sort<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>   as3_obj_vec_vectorbase.h:651
namespace f4m_1422b50a0 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Vec/AS3_Obj_Vec_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422b50a0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
namespace Scaleform {
template <typename T1, typename T2>
struct Pair
{
    T1 First;
    T2 Second;
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
public:
    static void*   Alloc(const void* pheap, UPInt size, const char*, unsigned);
    static void*   Realloc(void* p, UPInt newSize, const char*, unsigned);
    static void Free(void *p)
    {
        Memory::Free(p);
    }
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p)
    {
        ::new(p) T;
    }
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i=0; i< count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p);
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
    static bool IsMovable() ;
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return 0; }
    UPInt GetCapacity()    const      { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}
    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }
    UPInt GetCapacity() const
    {
        return Policy.GetCapacity();
    }
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            return;
        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();
        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                if (Allocator::IsMovable())
                {
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ready\\sflayout\\shadow_kept\\Src\\Kernel/SF_Array.h", 137);
                }
                else
                {
                    T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ready\\sflayout\\shadow_kept\\Src\\Kernel/SF_Array.h", 142);
                    UPInt i, s;
                    s = (Size < newCapacity) ? Size : newCapacity;
                    for (i = 0; i < s; ++i)
                    {
                        Allocator::Construct(&newData[i], Data[i]);
                        Allocator::Destruct(&Data[i]);
                    }
                    for (i = s; i < Size; ++i)
                    {
                        Allocator::Destruct(&Data[i]);
                    }
                    Allocator::Free(Data);
                    Data = newData;
                }
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ready\\sflayout\\shadow_kept\\Src\\Kernel/SF_Array.h", 161);
            }
            Policy.SetCapacity(newCapacity);
        }
    }
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    ArrayDataDH(MemoryHeap* heap)
        : BaseType(), pHeap(heap) { }
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if(newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    typedef ArrayBase<ArrayData>                SelfType;
    ArrayBase(MemoryHeap* heap)
        : Data(heap) {}
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Resize(UPInt newSize)       { Data.Resize(newSize); }
    const ValueType& At(UPInt index) const
    {
        return Data.Data[index];
    }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
    const SelfType& operator = (const SelfType& a)
    {
        Resize(a.GetSize());
        for (UPInt i = 0; i < Data.Size; i++) {
            *(Data.Data + i) = a[i];
        }
        return *this;
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >     BaseType;
    ArrayDH(MemoryHeap* heap) : BaseType(heap) {}
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
}
namespace Scaleform {
inline int __cdecl SFstrcmp(const char* dest, const char* src);
}
namespace Scaleform { namespace Alg {
template<class Array, class Less>
bool QuickSortSlicedSafe(Array& arr, UPInt start, UPInt end, Less less);
template<class Array, class Less>
bool QuickSortSafe(Array& arr, Less less)
{
    return QuickSortSlicedSafe(arr, 0, arr.GetSize(), less);
}
}}
namespace Scaleform {
class String
{
public:
    static int __stdcall   CompareNoCase(const char* a, const char* b);
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template <typename T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
public:
    T* GetPtr() const { return pV; }
private:
    T* pV;
};
template<class C>
class Ptr
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    void    Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
};
struct ASStringNodeHolder
{
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
public:
    const char* ToCStr() const          ;
public:
    int LocaleCompare_CaseCheck(const ASConstString& str, bool caseSensitive) const;
};
class ASString : public ASConstString
{
public:
    ~ASString()
    {
        pNode->Release();
    }
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class VM;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;
public:
    SelfType& operator =(ObjType* p)
    {
        return SetPtr(p);
    }
    SelfType& operator =(Pickable<ObjType> v)
    {
        return Pick(v);
    }
public:
    SelfType& Pick(Pickable<ObjType> v)
    {
        if (v.GetPtr() != pObject)
        {
            Release();
            pObject = v.GetPtr();
        }
        return *this;
    }
public:
    SelfType& SetPtr(ObjType* p)
    {
        if (p != pObject)
        {
            if (p)
                p->AddRef();
            Release();
            pObject = p;
        }
        return *this;
    }
public:
    ObjType* operator->() const
    {
        return pObject;
    }
    operator ObjType*() const
    {
        return pObject;
    }
private:
    void Release()
    {
        if (pObject)
        {
            if ((Scaleform::UPInt)pObject & 1)
                pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class CheckResult
{
public:
    CheckResult(bool r);
public:
    operator bool() const
    {
        return Result;
    }
private:
    bool Result;
};
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
public:
    inline
    Value() : Flags(kUndefined)
    {
    }
    ~Value()
    {
        Release();
    }
public:
    void Assign(const Value& other);
public:
    Value& operator =(const Value& other) { Assign(other); return *this; }
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    CheckResult Convert2Int32(SInt32& result) const;
public:
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }
    static bool IsString(const KindType k) { return k == kString; }
    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }
    static bool IsFunction(const KindType k) { return k == kFunction; }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    static bool IsThunk(const KindType k) { return k == kThunk; }
    static bool IsThunkFunction(const KindType k) { return k == kThunkFunction; }
    static bool IsMethodInd(const KindType k) { return k == kMethodInd; }
    static bool IsVTableInd(const KindType k) { return k == kVTableInd; }
    static bool IsClosure(const KindType k) { return k > kThunkFunction; }
    static bool IsCallable(const KindType k) { return IsClosure(k) || IsFunction(k) || IsThunk(k) || IsThunkFunction(k) || IsMethodInd(k) || IsVTableInd(k) || k == kObject || k == kClass; }
    bool IsCallable() const { return IsCallable(GetKind()); }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void ReleaseInternal();
    void ReleaseWeakRef();
    inline
    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
    template <typename T> friend class SPtr;
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    enum
    {
        Flag_InRootList     = 0x80000000u,
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_DeleteLast     = 0x8000000,
        Flag_HasWeakRef     = 0x4000000,
        Flag_HasFinalize    = 0x2000000,
        Flag_InList         = 0x1000000,
        Flag_DelayedRelease = 0x0800000,
        Flag_ToBeFinalized  = 0x0400000,
        Mask_RefCount       = 0x03FFFFF
    };
    enum States
    {
        State_InUse     = 0,
        State_InCycle   = 1,
        State_Garbage   = 2,
        State_Root      = 3,
        State_Removed   = 4,
        State_TempInUse = 5
    };
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
    void Increment() const
    {
        ++RefCount;
    }
    unsigned Decrement() const
    {;
        return ((--RefCount) & Mask_RefCount);
    }
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }
    void ReleaseInternal() const;
private:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
private:
    void Release() const;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
template <int Stat>
inline
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_GC.h:578 (RefCountBaseGC<Stat>::Release, debug params compiled out)
void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
enum BuiltinTraitsType
{
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_Vector_object,
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch,
    Traits_DisplayObject_Begin,
    Traits_DisplayObject = Traits_DisplayObject_Begin,
    Traits_InteractiveObject,
    Traits_Shape,
    Traits_MorphShape,
    Traits_AVM1Movie,
    Traits_Bitmap,
    Traits_SimpleButton,
    Traits_DisplayObjectContainer,
    Traits_Sprite,
    Traits_MovieClip,
    Traits_Stage,
    Traits_Loader,
    Traits_DisplayObject_End, Traits_ByteArray, Traits_Vector_int, Traits_Vector_uint, Traits_Vector_double, Traits_Vector_String
};
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const;
public:
    Traits& GetTraits()
    {
        return *pTraits;
    }
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
public:
    typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
    struct Pair
    {
    };
    typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
    UPInt           FirstOwnSlotNum;
    const Slots*    Parent;
    VArrayType      VArray;
    SetType         Set;
};
class Traits : public GASRefCountBase, public Slots
{
public:
    VM& GetVM() const
    {
        return *pVM;
    }
public:
    void* Alloc() const;
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
public:
     void operator delete (void *ptr, void *ptr2) ;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    protected:
        Object(InstanceTraits::Traits& t);
    };
}}
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class FlashUI
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();
public:
    enum ErrorID
    {
        eOutOfMemoryError                               = 1000,
        eNotImplementedError                            = 1001,
        eInvalidPrecisionError                          = 1002,
        eInvalidRadixError                              = 1003,
        eInvokeOnIncompatibleObjectError                = 1004,
        eArrayIndexNotIntegerError                      = 1005,
        eCallOfNonFunctionError                         = 1006,
        eConstructOfNonFunctionError                    = 1007,
        eAmbiguousBindingError                          = 1008,
        eConvertNullToObjectError                       = 1009,
        eConvertUndefinedToObjectError                  = 1010,
        eIllegalOpcodeError                             = 1011,
        eLastInstExceedsCodeSizeError                   = 1012,
        eFindVarWithNoScopeError                        = 1013,
        eClassNotFoundError                             = 1014,
        eIllegalSetDxns                                 = 1015,
        eDescendentsError                               = 1016,
        eScopeStackOverflowError                        = 1017,
        eScopeStackUnderflowError                       = 1018,
        eGetScopeObjectBoundsError                      = 1019,
        eCannotFallOffMethodError                       = 1020,
        eInvalidBranchTargetError                       = 1021,
        eIllegalVoidError                               = 1022,
        eStackOverflowError                             = 1023,
        eStackUnderflowError                            = 1024,
        eInvalidRegisterError                           = 1025,
        eSlotExceedsCountError                          = 1026,
        eMethodInfoExceedsCountError                    = 1027,
        eDispIdExceedsCountError                        = 1028,
        eDispIdUndefinedError                           = 1029,
        eStackDepthUnbalancedError                      = 1030,
        eScopeDepthUnbalancedError                      = 1031,
        eCpoolIndexRangeError                           = 1032,
        eCpoolEntryWrongTypeError                       = 1033,
        eCheckTypeFailedError                           = 1034,
        eIllegalSuperCallError                          = 1035,
        eCannotAssignToMethodError                      = 1037,
        eRedefinedError                                 = 1038,
        eCannotVerifyUntilReferencedError               = 1039,
        eCantUseInstanceofOnNonObjectError              = 1040,
        eIsTypeMustBeClassError                         = 1041,
        eInvalidMagicError                              = 1042,
        eInvalidCodeLengthError                         = 1043,
        eInvalidMethodInfoFlagsError                    = 1044,
        eUnsupportedTraitsKindError                     = 1045,
        eMethodInfoOrderError                           = 1046,
        eMissingEntryPointError                         = 1047,
        ePrototypeTypeError                             = 1049,
        eConvertToPrimitiveError                        = 1050,
        eIllegalEarlyBindingError                       = 1051,
        eInvalidURIError                                = 1052,
        eIllegalOverrideError                           = 1053,
        eIllegalExceptionHandlerError                   = 1054,
        eWriteSealedError                               = 1056,
        eIllegalSlotError                               = 1057,
        eIllegalOperandTypeError                        = 1058,
        eClassInfoOrderError                            = 1059,
        eClassInfoExceedsCountError                     = 1060,
        eNumberOutOfRangeError                          = 1061,
        eWrongArgumentCountError                        = 1063,
        eCannotCallMethodAsConstructor                  = 1064,
        eUndefinedVarError                              = 1065,
        eFunctionConstructorError                       = 1066,
        eIllegalNativeMethodBodyError                   = 1067,
        eCannotMergeTypesError                          = 1068,
        eReadSealedError                                = 1069,
        ePropertyNotFoundError                          = 1069,
        eCallNotFoundError                              = 1070,
        eAlreadyBoundError                              = 1071,
        eZeroDispIdError                                = 1072,
        eDuplicateDispIdError                           = 1073,
        eConstWriteError                                = 1074,
        eMathNotFunctionError                           = 1075,
        eMathNotConstructorError                        = 1076,
        eWriteOnlyError                                 = 1077,
        eIllegalOpMultinameError                        = 1078,
        eIllegalNativeMethodError                       = 1079,
        eIllegalNamespaceError                          = 1080,
        eReadSealedErrorNs                              = 1081,
        eNoDefaultNamespaceError                        = 1082,
        eXMLPrefixNotBound                              = 1083,
        eXMLBadQName                                    = 1084,
        eXMLUnterminatedElementTag                      = 1085,
        eXMLOnlyWorksWithOneItemLists                   = 1086,
        eXMLAssignmentToIndexedXMLNotAllowed            = 1087,
        eXMLMarkupMustBeWellFormed                      = 1088,
        eXMLAssigmentOneItemLists                       = 1089,
        eXMLMalformedElement                            = 1090,
        eXMLUnterminatedCData                           = 1091,
        eXMLUnterminatedXMLDecl                         = 1092,
        eXMLUnterminatedDocTypeDecl                     = 1093,
        eXMLUnterminatedComment                         = 1094,
        eXMLUnterminatedAttribute                       = 1095,
        eXMLUnterminatedElement                         = 1096,
        eXMLUnterminatedProcessingInstruction           = 1097,
        eXMLNamespaceWithPrefixAndNoURI                 = 1098,
        eRegExpFlagsArgumentError                       = 1100,
        eNoScopeError                                   = 1101,
        eIllegalDefaultValue                            = 1102,
        eCannotExtendFinalClass                         = 1103,
        eXMLDuplicateAttribute                          = 1104,
        eCorruptABCError                                = 1107,
        eInvalidBaseClassError                          = 1108,
        eDanglingFunctionError                          = 1109,
        eCannotExtendError                              = 1110,
        eCannotImplementError                           = 1111,
        eCoerceArgumentCountError                       = 1112,
        eInvalidNewActivationError                      = 1113,
        eNoGlobalScopeError                             = 1114,
        eNotConstructorError                            = 1115,
        eApplyError                                     = 1116,
        eXMLInvalidName                                 = 1117,
        eXMLIllegalCyclicalLoop                         = 1118,
        eDeleteTypeError                                = 1119,
        eDeleteSealedError                              = 1120,
        eDuplicateMethodBodyError                       = 1121,
        eIllegalInterfaceMethodBodyError                = 1122,
        eFilterError                                    = 1123,
        eInvalidHasNextError                            = 1124,
        eOutOfRangeError                                = 1125,
        eVectorFixedError                               = 1126,
        eTypeAppOfNonParamType                          = 1127,
        eWrongTypeArgCountError                         = 1128,
        eFileOpenError                                  = 1500,
        eFileWriteError                                 = 1501,
        eScriptTimeoutError                             = 1502,
        eScriptTerminatedError                          = 1503,
        eEndOfFileError                                 = 1504,
        eStringIndexOutOfBoundsError                    = 1505,
        eInvalidRangeError                              = 1506,
        eNullArgumentError                              = 1507,
        eInvalidArgumentError                           = 1508,
        eShellCompressedDataError                       = 1509,
        eArrayFilterNonNullObjectError                  = 1510,
        eParamRangeError                                = 2006,
        eNullPointerError                               = 2007,
        eInvalidEnumError                               = 2008,
        eCannotInstantiateError                         = 2012,
        eArgumentError                                  = 2015,
        eAddObjectItselfError                           = 2024,
        eMustBeChildError                               = 2025,
        eMustBeNonNegative                              = 2027,
        eEOFError                                       = 2030,
        eCompressedDataError                            = 2058,
        eIllegalOperationError                          = 2077,
        eProxyGetPropertyError                          = 2088,
        eProxySetPropertyError                          = 2089,
        eProxyCallPropertyError                         = 2090,
        eProxyHasPropertyError                          = 2091,
        eProxyDeletePropertyError                       = 2092,
        eProxyGetDescendantsError                       = 2093,
        eProxyNextNameIndexError                        = 2105,
        eProxyNextNameError                             = 2106,
        eProxyNextValueError                            = 2107,
        eSceneNotFound                                  = 2108,
        eFrameLabelNotFoundInScene                      = 2109,
        eSWFHasInvalidData                              = 2136,
    };
public:
    class Error
    {
    public:
        Error(VM::ErrorID id, VM& vm);
    private:
        VM::ErrorID ID;
        ASString Message;
    };
public:
    MemoryHeap* GetMemoryHeap() const
    {
        return MHeap;
    }
public:
    void ThrowRangeError(const Error& e);
    void AS3_VM_ThrowTypeError(const Error& e);
private:
    class GCGuard
    {
    };
private:
    bool                InDestructor;
    AS3::StringManager& StringManagerRef;
    GCGuard             GC;
    FlashUI&            UI;
    int                 InInitializer;
    MemoryHeap* const   MHeap;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Array : public Instances::fl::Object
    {
    public:
        enum SortFlags
        {
            SortFlags_CaseInsensitive    = 1,
            SortFlags_Descending         = 2,
            SortFlags_UniqueSort         = 4,
            SortFlags_ReturnIndexedArray = 8,
            SortFlags_Numeric            = 16,
            SortFlags_Locale             = 1024
        };
    };
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
typedef Pair<ASString, UInt32> StringIndPair;
typedef Pair<Value::Number, UInt32> NumberIndPair;
namespace Impl
{
class CompareAsNumberInd
{
public:
    typedef NumberIndPair DataType;
    CompareAsNumberInd(bool desc) : Desc(desc) {}
public:
    bool Equal(const DataType& a, const DataType& b) const
    {
        return a.First == b.First;
    }
private:
    const bool Desc;
};
class CompareAsStringInd
{
public:
    typedef StringIndPair DataType;
    CompareAsStringInd(bool desc, bool ci, bool use_locale)
        : Desc(desc)
        , CaseInsensitive(ci)
        , UseLocale(use_locale)
    {
    }
public:
    bool Equal(const DataType& a, const DataType& b) const
    {
        return Compare(a.First, b.First) == 0;
    }
private:
    int Compare(const ASString& a, const ASString& b) const;
private:
    const bool Desc;
    const bool CaseInsensitive;
    const bool UseLocale;
};
}
class ArrayBase
{
public:
    ArrayBase(VM& vm);
public:
    VM& GetVM() const { return VMRef; }
    bool GetFixed() const ;
public:
    CheckResult CheckFixed() const;
private:
    bool    Fixed;
    VM&     VMRef;
};
template <typename T>
class VectorBase : public ArrayBase
{
public:
    typedef ArrayDH<const T*>   ValuePtrArray;
public:
    class ArrayFunc
    {
    public:
        virtual ~ArrayFunc() {}
    public:
        virtual void operator()(UInt32 ind, const T& v) = 0;
    };
    void ForEach(ArrayFunc& f) const
    {
        const UPInt size = ValueA.GetSize();
        for (UInt32 i = 0; i < size; ++i)
            f(i, ValueA[i]);
    }
public:
    class CompareValuePtr
    {
    public:
        CompareValuePtr(VM& vm, const Value& f) : Vm(vm), Func(f) {}
    public:
        bool Equal(const T* a, const T* b) const;
    private:
        VM& Vm;
        const Value& Func;
    };
public:
    class Value2NumberCollector : public ArrayFunc
    {
    public:
        Value2NumberCollector(ArrayDH<NumberIndPair>& p)
            : Pairs(p)
        {
        }
    public:
        virtual void operator()(UInt32 ind, const T& v);
    private:
        ArrayDH<NumberIndPair>& Pairs;
    };
    class Value2StrCollector : public ArrayFunc
    {
    public:
        Value2StrCollector(VM& vm, ArrayDH<StringIndPair>& p)
            : Vm(vm)
            , Pairs(p)
        {
        }
    public:
        virtual void operator()(UInt32 , const T& v);
    private:
        VM& Vm;
        ArrayDH<StringIndPair>& Pairs;
    };
    class ValuePtrCollector : public ArrayFunc
    {
    public:
        ValuePtrCollector(ValuePtrArray& p) : Ptrs(p) {}
    public:
        virtual void operator()(UInt32 , const T& v);
    private:
        ValuePtrArray& Ptrs;
    };
public:
    VectorBase(MemoryHeap* heap, VM& vm)
        : ArrayBase(vm)
        , ValueA(heap)
    {
    }
public:
    virtual void  GetValue(UInt32 ind, Value& v) const ;
    void Append(const ArrayDH<T>& arr)
    {
        if (!CheckFixed())
            return;
        for (UPInt i = 0; i < arr.GetSize(); ++i)
            ValueA.PushBack(arr.At(i));
    }
    template <class I>
    void Sort(SPtr<I>& result, const Value& arg, I& currObj)
    {
        (result);(currObj);
        Value compareFunction;
        SInt32 flags = 0;
        if(arg.IsCallable())
            compareFunction = arg;
        else if (!arg.Convert2Int32(flags))
        {
            VM& vm = GetVM();
            return vm.AS3_VM_ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, vm
                ));
        }
        ArrayDH<T> newSA(GetVM().GetMemoryHeap());
        if (compareFunction.IsNullOrUndefined())
        {
            if ((flags & Instances::fl::Array::SortFlags_Numeric) != 0)
            {
                ArrayDH<NumberIndPair> pairs(GetVM().GetMemoryHeap());
                Value2NumberCollector vc(pairs);
                ForEach(vc);
                Impl::CompareAsNumberInd functor((flags & Instances::fl::Array::SortFlags_Descending) != 0);
                Alg::QuickSortSafe(pairs, functor);
                if ((flags & Instances::fl::Array::SortFlags_UniqueSort) != 0)
                {
                    for (UInt32 i = 1; i < pairs.GetSize(); ++i)
                    {
                        if (functor.Equal(pairs[i - 1], pairs[i]))
                        {
                            result = 0;
                            return;
                        }
                    }
                }
                for (UPInt i = 0; i < pairs.GetSize(); ++i)
                    newSA.PushBack(ValueA[pairs[i].Second]);
            }
            else
            {
                ArrayDH<StringIndPair> pairs(GetVM().GetMemoryHeap());
                Value2StrCollector vc(GetVM(), pairs);
                ForEach(vc);
                Impl::CompareAsStringInd functor (
                    (flags & Instances::fl::Array::SortFlags_Descending) != 0,
                    (flags & Instances::fl::Array::SortFlags_CaseInsensitive) != 0,
                    (flags & Instances::fl::Array::SortFlags_Locale) != 0
                    );
                Alg::QuickSortSafe(pairs, functor);
                if ((flags & Instances::fl::Array::SortFlags_UniqueSort) != 0)
                {
                    for (UInt32 i = 1; i < pairs.GetSize(); ++i)
                    {
                        if (functor.Equal(pairs[i - 1], pairs[i]))
                        {
                            result = 0;
                            return;
                        }
                    }
                }
                for (UPInt i = 0; i < pairs.GetSize(); ++i)
                    newSA.PushBack(ValueA[pairs[i].Second]);
            }
        } else
        {
            ValuePtrArray ptrs(GetVM().GetMemoryHeap());
            ValuePtrCollector vc(ptrs);
            ForEach(vc);
            CompareValuePtr functor(GetVM(), compareFunction);
            Alg::QuickSortSafe(ptrs, functor);
            if ((flags & Instances::fl::Array::SortFlags_UniqueSort) != 0)
            {
                for (UInt32 i = 1; i < ptrs.GetSize(); ++i)
                {
                    if (functor.Equal(ptrs[i - 1], ptrs[i]))
                    {
                        result = 0;
                        return;
                    }
                }
            }
            for (UPInt i = 0; i < ptrs.GetSize(); ++i)
                newSA.PushBack(typename ArrayDH<T>::ValueType(*ptrs[i]));
        }
        if (flags & Instances::fl::Array::SortFlags_ReturnIndexedArray)
        {
            typename I::TraitsType& itr = static_cast<typename I::TraitsType&>(currObj.GetTraits());
            result = itr.MakeInstance(itr);
            result->Append(newSA);
        } else
        {
            ValueA = newSA;
            result = &currObj;
        }
    }
private:
    ArrayDH<T>  ValueA;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits { namespace fl_vec
{
    class Vector_double;
}}
namespace Instances { namespace fl_vec
{
    class Vector_double : public Instances::fl::Object
    {
        friend class InstanceTraits::fl_vec::Vector_double;
    public:
        typedef InstanceTraits::fl_vec::Vector_double TraitsType;
    protected:
        Vector_double(InstanceTraits::Traits& t);
    public:
        typedef double ValueType;
        void Append(const ArrayDH<ValueType>& arr) { V.Append(arr); }
    public:
        void AS3sort(SPtr<Instances::fl_vec::Vector_double>& result, const Value& comparefn);
    private:
        VectorBase<ValueType> V;
    };
}}
namespace InstanceTraits { namespace fl_vec
{
    class Vector_double : public fl::Object
    {
    public:
        static Pickable<Instances::fl_vec::Vector_double> MakeInstance(Vector_double& t)
        {
            return Pickable<Instances::fl_vec::Vector_double>(new(t.Alloc()) Instances::fl_vec::Vector_double(t));
        }
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_vec
{
    Vector_double::Vector_double(InstanceTraits::Traits& t)
    : Instances::fl::Object(t)
    , V(t.GetVM().GetMemoryHeap(), t.GetVM())
    {
    }
    void Vector_double::AS3sort(SPtr<Instances::fl_vec::Vector_double>& result, const Value& comparefn)
    {
        V.Sort(result, comparefn, *this);
    }
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
int Impl::CompareAsStringInd::Compare(const ASString& a, const ASString& b) const
{
    if (UseLocale)
    {
        if (Desc)
            return b.LocaleCompare_CaseCheck(a, !CaseInsensitive);
        return a.LocaleCompare_CaseCheck(b, !CaseInsensitive);
    }
    int result = 0;
    if (CaseInsensitive)
        result = String::CompareNoCase(a.ToCStr(), b.ToCStr());
    else
        result = SFstrcmp(a.ToCStr(), b.ToCStr());
    if (Desc)
        result = -result;
    return result;
}
ArrayBase::ArrayBase(VM& vm)
: Fixed(false)
, VMRef(vm)
{
}
CheckResult ArrayBase::CheckFixed() const
{
    if (GetFixed())
        GetVM().ThrowRangeError(VM::Error(VM::eVectorFixedError, GetVM() ));
    return !GetFixed();
}
}}}
}   // namespace f4m_1422b50a0

// @f4 0x1422b5990
// Scaleform::GFx::AS3::VectorBase<long>::Sort<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>   as3_obj_vec_vectorbase.h:651
namespace f4m_1422b59a0 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Vec/AS3_Obj_Vec_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422b59a0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
namespace Scaleform {
template <typename T1, typename T2>
struct Pair
{
    T1 First;
    T2 Second;
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
public:
    static void*   Alloc(const void* pheap, UPInt size, const char*, unsigned);
    static void*   Realloc(void* p, UPInt newSize, const char*, unsigned);
    static void Free(void *p)
    {
        Memory::Free(p);
    }
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p)
    {
        ::new(p) T;
    }
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i=0; i< count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p);
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
    static bool IsMovable() ;
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return 0; }
    UPInt GetCapacity()    const      { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}
    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }
    UPInt GetCapacity() const
    {
        return Policy.GetCapacity();
    }
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            return;
        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();
        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                if (Allocator::IsMovable())
                {
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ready\\sflayout\\shadow_kept\\Src\\Kernel/SF_Array.h", 137);
                }
                else
                {
                    T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ready\\sflayout\\shadow_kept\\Src\\Kernel/SF_Array.h", 142);
                    UPInt i, s;
                    s = (Size < newCapacity) ? Size : newCapacity;
                    for (i = 0; i < s; ++i)
                    {
                        Allocator::Construct(&newData[i], Data[i]);
                        Allocator::Destruct(&Data[i]);
                    }
                    for (i = s; i < Size; ++i)
                    {
                        Allocator::Destruct(&Data[i]);
                    }
                    Allocator::Free(Data);
                    Data = newData;
                }
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ready\\sflayout\\shadow_kept\\Src\\Kernel/SF_Array.h", 161);
            }
            Policy.SetCapacity(newCapacity);
        }
    }
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    ArrayDataDH(MemoryHeap* heap)
        : BaseType(), pHeap(heap) { }
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if(newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    typedef ArrayBase<ArrayData>                SelfType;
    ArrayBase(MemoryHeap* heap)
        : Data(heap) {}
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Resize(UPInt newSize)       { Data.Resize(newSize); }
    const ValueType& At(UPInt index) const
    {
        return Data.Data[index];
    }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
    const SelfType& operator = (const SelfType& a)
    {
        Resize(a.GetSize());
        for (UPInt i = 0; i < Data.Size; i++) {
            *(Data.Data + i) = a[i];
        }
        return *this;
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >     BaseType;
    ArrayDH(MemoryHeap* heap) : BaseType(heap) {}
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
}
namespace Scaleform {
inline int __cdecl SFstrcmp(const char* dest, const char* src);
}
namespace Scaleform { namespace Alg {
template<class Array, class Less>
bool QuickSortSlicedSafe(Array& arr, UPInt start, UPInt end, Less less);
template<class Array, class Less>
bool QuickSortSafe(Array& arr, Less less)
{
    return QuickSortSlicedSafe(arr, 0, arr.GetSize(), less);
}
}}
namespace Scaleform {
class String
{
public:
    static int __stdcall   CompareNoCase(const char* a, const char* b);
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template <typename T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
public:
    T* GetPtr() const { return pV; }
private:
    T* pV;
};
template<class C>
class Ptr
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    void    Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
};
struct ASStringNodeHolder
{
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
public:
    const char* ToCStr() const          ;
public:
    int LocaleCompare_CaseCheck(const ASConstString& str, bool caseSensitive) const;
};
class ASString : public ASConstString
{
public:
    ~ASString()
    {
        pNode->Release();
    }
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class VM;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;
public:
    SelfType& operator =(ObjType* p)
    {
        return SetPtr(p);
    }
    SelfType& operator =(Pickable<ObjType> v)
    {
        return Pick(v);
    }
public:
    SelfType& Pick(Pickable<ObjType> v)
    {
        if (v.GetPtr() != pObject)
        {
            Release();
            pObject = v.GetPtr();
        }
        return *this;
    }
public:
    SelfType& SetPtr(ObjType* p)
    {
        if (p != pObject)
        {
            if (p)
                p->AddRef();
            Release();
            pObject = p;
        }
        return *this;
    }
public:
    ObjType* operator->() const
    {
        return pObject;
    }
    operator ObjType*() const
    {
        return pObject;
    }
private:
    void Release()
    {
        if (pObject)
        {
            if ((Scaleform::UPInt)pObject & 1)
                pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class CheckResult
{
public:
    CheckResult(bool r);
public:
    operator bool() const
    {
        return Result;
    }
private:
    bool Result;
};
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
public:
    inline
    Value() : Flags(kUndefined)
    {
    }
    inline
    explicit Value(SInt32 v)
    : Flags(kInt)
    , value(v)
    {
    }
    ~Value()
    {
        Release();
    }
public:
    void Assign(const Value& other);
public:
    Value& operator =(const Value& other) { Assign(other); return *this; }
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    CheckResult Convert2Int32(SInt32& result) const;
public:
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }
    static bool IsString(const KindType k) { return k == kString; }
    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }
    static bool IsFunction(const KindType k) { return k == kFunction; }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    static bool IsThunk(const KindType k) { return k == kThunk; }
    static bool IsThunkFunction(const KindType k) { return k == kThunkFunction; }
    static bool IsMethodInd(const KindType k) { return k == kMethodInd; }
    static bool IsVTableInd(const KindType k) { return k == kVTableInd; }
    static bool IsClosure(const KindType k) { return k > kThunkFunction; }
    static bool IsCallable(const KindType k) { return IsClosure(k) || IsFunction(k) || IsThunk(k) || IsThunkFunction(k) || IsMethodInd(k) || IsVTableInd(k) || k == kObject || k == kClass; }
    bool IsCallable() const { return IsCallable(GetKind()); }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void ReleaseInternal();
    void ReleaseWeakRef();
    inline
    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
    template <typename T> friend class SPtr;
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    enum
    {
        Flag_InRootList     = 0x80000000u,
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_DeleteLast     = 0x8000000,
        Flag_HasWeakRef     = 0x4000000,
        Flag_HasFinalize    = 0x2000000,
        Flag_InList         = 0x1000000,
        Flag_DelayedRelease = 0x0800000,
        Flag_ToBeFinalized  = 0x0400000,
        Mask_RefCount       = 0x03FFFFF
    };
    enum States
    {
        State_InUse     = 0,
        State_InCycle   = 1,
        State_Garbage   = 2,
        State_Root      = 3,
        State_Removed   = 4,
        State_TempInUse = 5
    };
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
    void Increment() const
    {
        ++RefCount;
    }
    unsigned Decrement() const
    {;
        return ((--RefCount) & Mask_RefCount);
    }
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }
    void ReleaseInternal() const;
private:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
private:
    void Release() const;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
template <int Stat>
inline
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_GC.h:578 (RefCountBaseGC<Stat>::Release, debug params compiled out)
void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
enum BuiltinTraitsType
{
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_Vector_object,
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch,
    Traits_DisplayObject_Begin,
    Traits_DisplayObject = Traits_DisplayObject_Begin,
    Traits_InteractiveObject,
    Traits_Shape,
    Traits_MorphShape,
    Traits_AVM1Movie,
    Traits_Bitmap,
    Traits_SimpleButton,
    Traits_DisplayObjectContainer,
    Traits_Sprite,
    Traits_MovieClip,
    Traits_Stage,
    Traits_Loader,
    Traits_DisplayObject_End, Traits_ByteArray, Traits_Vector_int, Traits_Vector_uint, Traits_Vector_double, Traits_Vector_String
};
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const;
public:
    Traits& GetTraits()
    {
        return *pTraits;
    }
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
public:
    typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
    struct Pair
    {
    };
    typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
    UPInt           FirstOwnSlotNum;
    const Slots*    Parent;
    VArrayType      VArray;
    SetType         Set;
};
class Traits : public GASRefCountBase, public Slots
{
public:
    VM& GetVM() const
    {
        return *pVM;
    }
public:
    void* Alloc() const;
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
public:
     void operator delete (void *ptr, void *ptr2) ;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    protected:
        Object(InstanceTraits::Traits& t);
    };
}}
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class FlashUI
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();
public:
    enum ErrorID
    {
        eOutOfMemoryError                               = 1000,
        eNotImplementedError                            = 1001,
        eInvalidPrecisionError                          = 1002,
        eInvalidRadixError                              = 1003,
        eInvokeOnIncompatibleObjectError                = 1004,
        eArrayIndexNotIntegerError                      = 1005,
        eCallOfNonFunctionError                         = 1006,
        eConstructOfNonFunctionError                    = 1007,
        eAmbiguousBindingError                          = 1008,
        eConvertNullToObjectError                       = 1009,
        eConvertUndefinedToObjectError                  = 1010,
        eIllegalOpcodeError                             = 1011,
        eLastInstExceedsCodeSizeError                   = 1012,
        eFindVarWithNoScopeError                        = 1013,
        eClassNotFoundError                             = 1014,
        eIllegalSetDxns                                 = 1015,
        eDescendentsError                               = 1016,
        eScopeStackOverflowError                        = 1017,
        eScopeStackUnderflowError                       = 1018,
        eGetScopeObjectBoundsError                      = 1019,
        eCannotFallOffMethodError                       = 1020,
        eInvalidBranchTargetError                       = 1021,
        eIllegalVoidError                               = 1022,
        eStackOverflowError                             = 1023,
        eStackUnderflowError                            = 1024,
        eInvalidRegisterError                           = 1025,
        eSlotExceedsCountError                          = 1026,
        eMethodInfoExceedsCountError                    = 1027,
        eDispIdExceedsCountError                        = 1028,
        eDispIdUndefinedError                           = 1029,
        eStackDepthUnbalancedError                      = 1030,
        eScopeDepthUnbalancedError                      = 1031,
        eCpoolIndexRangeError                           = 1032,
        eCpoolEntryWrongTypeError                       = 1033,
        eCheckTypeFailedError                           = 1034,
        eIllegalSuperCallError                          = 1035,
        eCannotAssignToMethodError                      = 1037,
        eRedefinedError                                 = 1038,
        eCannotVerifyUntilReferencedError               = 1039,
        eCantUseInstanceofOnNonObjectError              = 1040,
        eIsTypeMustBeClassError                         = 1041,
        eInvalidMagicError                              = 1042,
        eInvalidCodeLengthError                         = 1043,
        eInvalidMethodInfoFlagsError                    = 1044,
        eUnsupportedTraitsKindError                     = 1045,
        eMethodInfoOrderError                           = 1046,
        eMissingEntryPointError                         = 1047,
        ePrototypeTypeError                             = 1049,
        eConvertToPrimitiveError                        = 1050,
        eIllegalEarlyBindingError                       = 1051,
        eInvalidURIError                                = 1052,
        eIllegalOverrideError                           = 1053,
        eIllegalExceptionHandlerError                   = 1054,
        eWriteSealedError                               = 1056,
        eIllegalSlotError                               = 1057,
        eIllegalOperandTypeError                        = 1058,
        eClassInfoOrderError                            = 1059,
        eClassInfoExceedsCountError                     = 1060,
        eNumberOutOfRangeError                          = 1061,
        eWrongArgumentCountError                        = 1063,
        eCannotCallMethodAsConstructor                  = 1064,
        eUndefinedVarError                              = 1065,
        eFunctionConstructorError                       = 1066,
        eIllegalNativeMethodBodyError                   = 1067,
        eCannotMergeTypesError                          = 1068,
        eReadSealedError                                = 1069,
        ePropertyNotFoundError                          = 1069,
        eCallNotFoundError                              = 1070,
        eAlreadyBoundError                              = 1071,
        eZeroDispIdError                                = 1072,
        eDuplicateDispIdError                           = 1073,
        eConstWriteError                                = 1074,
        eMathNotFunctionError                           = 1075,
        eMathNotConstructorError                        = 1076,
        eWriteOnlyError                                 = 1077,
        eIllegalOpMultinameError                        = 1078,
        eIllegalNativeMethodError                       = 1079,
        eIllegalNamespaceError                          = 1080,
        eReadSealedErrorNs                              = 1081,
        eNoDefaultNamespaceError                        = 1082,
        eXMLPrefixNotBound                              = 1083,
        eXMLBadQName                                    = 1084,
        eXMLUnterminatedElementTag                      = 1085,
        eXMLOnlyWorksWithOneItemLists                   = 1086,
        eXMLAssignmentToIndexedXMLNotAllowed            = 1087,
        eXMLMarkupMustBeWellFormed                      = 1088,
        eXMLAssigmentOneItemLists                       = 1089,
        eXMLMalformedElement                            = 1090,
        eXMLUnterminatedCData                           = 1091,
        eXMLUnterminatedXMLDecl                         = 1092,
        eXMLUnterminatedDocTypeDecl                     = 1093,
        eXMLUnterminatedComment                         = 1094,
        eXMLUnterminatedAttribute                       = 1095,
        eXMLUnterminatedElement                         = 1096,
        eXMLUnterminatedProcessingInstruction           = 1097,
        eXMLNamespaceWithPrefixAndNoURI                 = 1098,
        eRegExpFlagsArgumentError                       = 1100,
        eNoScopeError                                   = 1101,
        eIllegalDefaultValue                            = 1102,
        eCannotExtendFinalClass                         = 1103,
        eXMLDuplicateAttribute                          = 1104,
        eCorruptABCError                                = 1107,
        eInvalidBaseClassError                          = 1108,
        eDanglingFunctionError                          = 1109,
        eCannotExtendError                              = 1110,
        eCannotImplementError                           = 1111,
        eCoerceArgumentCountError                       = 1112,
        eInvalidNewActivationError                      = 1113,
        eNoGlobalScopeError                             = 1114,
        eNotConstructorError                            = 1115,
        eApplyError                                     = 1116,
        eXMLInvalidName                                 = 1117,
        eXMLIllegalCyclicalLoop                         = 1118,
        eDeleteTypeError                                = 1119,
        eDeleteSealedError                              = 1120,
        eDuplicateMethodBodyError                       = 1121,
        eIllegalInterfaceMethodBodyError                = 1122,
        eFilterError                                    = 1123,
        eInvalidHasNextError                            = 1124,
        eOutOfRangeError                                = 1125,
        eVectorFixedError                               = 1126,
        eTypeAppOfNonParamType                          = 1127,
        eWrongTypeArgCountError                         = 1128,
        eFileOpenError                                  = 1500,
        eFileWriteError                                 = 1501,
        eScriptTimeoutError                             = 1502,
        eScriptTerminatedError                          = 1503,
        eEndOfFileError                                 = 1504,
        eStringIndexOutOfBoundsError                    = 1505,
        eInvalidRangeError                              = 1506,
        eNullArgumentError                              = 1507,
        eInvalidArgumentError                           = 1508,
        eShellCompressedDataError                       = 1509,
        eArrayFilterNonNullObjectError                  = 1510,
        eParamRangeError                                = 2006,
        eNullPointerError                               = 2007,
        eInvalidEnumError                               = 2008,
        eCannotInstantiateError                         = 2012,
        eArgumentError                                  = 2015,
        eAddObjectItselfError                           = 2024,
        eMustBeChildError                               = 2025,
        eMustBeNonNegative                              = 2027,
        eEOFError                                       = 2030,
        eCompressedDataError                            = 2058,
        eIllegalOperationError                          = 2077,
        eProxyGetPropertyError                          = 2088,
        eProxySetPropertyError                          = 2089,
        eProxyCallPropertyError                         = 2090,
        eProxyHasPropertyError                          = 2091,
        eProxyDeletePropertyError                       = 2092,
        eProxyGetDescendantsError                       = 2093,
        eProxyNextNameIndexError                        = 2105,
        eProxyNextNameError                             = 2106,
        eProxyNextValueError                            = 2107,
        eSceneNotFound                                  = 2108,
        eFrameLabelNotFoundInScene                      = 2109,
        eSWFHasInvalidData                              = 2136,
    };
public:
    class Error
    {
    public:
        Error(VM::ErrorID id, VM& vm);
    private:
        VM::ErrorID ID;
        ASString Message;
    };
public:
    MemoryHeap* GetMemoryHeap() const
    {
        return MHeap;
    }
public:
    void ThrowRangeError(const Error& e);
    void AS3_VM_ThrowTypeError(const Error& e);
private:
    class GCGuard
    {
    };
private:
    bool                InDestructor;
    AS3::StringManager& StringManagerRef;
    GCGuard             GC;
    FlashUI&            UI;
    int                 InInitializer;
    MemoryHeap* const   MHeap;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Array : public Instances::fl::Object
    {
    public:
        enum SortFlags
        {
            SortFlags_CaseInsensitive    = 1,
            SortFlags_Descending         = 2,
            SortFlags_UniqueSort         = 4,
            SortFlags_ReturnIndexedArray = 8,
            SortFlags_Numeric            = 16,
            SortFlags_Locale             = 1024
        };
    };
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform {
class FmtResource
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
typedef Pair<ASString, UInt32> StringIndPair;
typedef Pair<Value::Number, UInt32> NumberIndPair;
namespace Impl
{
class CompareAsNumberInd
{
public:
    typedef NumberIndPair DataType;
    CompareAsNumberInd(bool desc) : Desc(desc) {}
public:
    bool Equal(const DataType& a, const DataType& b) const
    {
        return a.First == b.First;
    }
private:
    const bool Desc;
};
class CompareAsStringInd
{
public:
    typedef StringIndPair DataType;
    CompareAsStringInd(bool desc, bool ci, bool use_locale)
        : Desc(desc)
        , CaseInsensitive(ci)
        , UseLocale(use_locale)
    {
    }
public:
    bool Equal(const DataType& a, const DataType& b) const
    {
        return Compare(a.First, b.First) == 0;
    }
private:
    int Compare(const ASString& a, const ASString& b) const;
private:
    const bool Desc;
    const bool CaseInsensitive;
    const bool UseLocale;
};
int CompareFunct(VM& vm, const Value& Funct, const Value& a, const Value& b);
}
class ArrayBase
{
public:
    ArrayBase(VM& vm);
public:
    VM& GetVM() const { return VMRef; }
    bool GetFixed() const ;
public:
    CheckResult CheckFixed() const;
private:
    bool    Fixed;
    VM&     VMRef;
};
template <typename T>
class VectorBase : public ArrayBase
{
public:
    typedef ArrayDH<const T*>   ValuePtrArray;
public:
    class ArrayFunc
    {
    public:
        virtual ~ArrayFunc() {}
    public:
        virtual void operator()(UInt32 ind, const T& v) = 0;
    };
    void ForEach(ArrayFunc& f) const
    {
        const UPInt size = ValueA.GetSize();
        for (UInt32 i = 0; i < size; ++i)
            f(i, ValueA[i]);
    }
public:
    class CompareValuePtr
    {
    public:
        CompareValuePtr(VM& vm, const Value& f) : Vm(vm), Func(f) {}
    public:
        bool Equal(const T* a, const T* b) const
        {
            return Impl::CompareFunct(GetVM(), Func, Value(*a), Value(*b)) == 0;
        }
    public:
        VM& GetVM() const { return Vm; }
    private:
        VM& Vm;
        const Value& Func;
    };
public:
    class Value2NumberCollector : public ArrayFunc
    {
    public:
        Value2NumberCollector(ArrayDH<NumberIndPair>& p)
            : Pairs(p)
        {
        }
    public:
        virtual void operator()(UInt32 ind, const T& v);
    private:
        ArrayDH<NumberIndPair>& Pairs;
    };
    class Value2StrCollector : public ArrayFunc
    {
    public:
        Value2StrCollector(VM& vm, ArrayDH<StringIndPair>& p)
            : Vm(vm)
            , Pairs(p)
        {
        }
    public:
        virtual void operator()(UInt32 , const T& v);
    private:
        VM& Vm;
        ArrayDH<StringIndPair>& Pairs;
    };
    class ValuePtrCollector : public ArrayFunc
    {
    public:
        ValuePtrCollector(ValuePtrArray& p) : Ptrs(p) {}
    public:
        virtual void operator()(UInt32 , const T& v);
    private:
        ValuePtrArray& Ptrs;
    };
public:
    VectorBase(MemoryHeap* heap, VM& vm)
        : ArrayBase(vm)
        , ValueA(heap)
    {
    }
public:
    virtual void  GetValue(UInt32 ind, Value& v) const ;
    void Append(const ArrayDH<T>& arr)
    {
        if (!CheckFixed())
            return;
        for (UPInt i = 0; i < arr.GetSize(); ++i)
            ValueA.PushBack(arr.At(i));
    }
    template <class I>
    void Sort(SPtr<I>& result, const Value& arg, I& currObj)
    {
        (result);(currObj);
        Value compareFunction;
        SInt32 flags = 0;
        if(arg.IsCallable())
            compareFunction = arg;
        else if (!arg.Convert2Int32(flags))
        {
            VM& vm = GetVM();
            return vm.AS3_VM_ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, vm
                ));
        }
        ArrayDH<T> newSA(GetVM().GetMemoryHeap());
        if (compareFunction.IsNullOrUndefined())
        {
            if ((flags & Instances::fl::Array::SortFlags_Numeric) != 0)
            {
                ArrayDH<NumberIndPair> pairs(GetVM().GetMemoryHeap());
                Value2NumberCollector vc(pairs);
                ForEach(vc);
                Impl::CompareAsNumberInd functor((flags & Instances::fl::Array::SortFlags_Descending) != 0);
                Alg::QuickSortSafe(pairs, functor);
                if ((flags & Instances::fl::Array::SortFlags_UniqueSort) != 0)
                {
                    for (UInt32 i = 1; i < pairs.GetSize(); ++i)
                    {
                        if (functor.Equal(pairs[i - 1], pairs[i]))
                        {
                            result = 0;
                            return;
                        }
                    }
                }
                for (UPInt i = 0; i < pairs.GetSize(); ++i)
                    newSA.PushBack(ValueA[pairs[i].Second]);
            }
            else
            {
                ArrayDH<StringIndPair> pairs(GetVM().GetMemoryHeap());
                Value2StrCollector vc(GetVM(), pairs);
                ForEach(vc);
                Impl::CompareAsStringInd functor (
                    (flags & Instances::fl::Array::SortFlags_Descending) != 0,
                    (flags & Instances::fl::Array::SortFlags_CaseInsensitive) != 0,
                    (flags & Instances::fl::Array::SortFlags_Locale) != 0
                    );
                Alg::QuickSortSafe(pairs, functor);
                if ((flags & Instances::fl::Array::SortFlags_UniqueSort) != 0)
                {
                    for (UInt32 i = 1; i < pairs.GetSize(); ++i)
                    {
                        if (functor.Equal(pairs[i - 1], pairs[i]))
                        {
                            result = 0;
                            return;
                        }
                    }
                }
                for (UPInt i = 0; i < pairs.GetSize(); ++i)
                    newSA.PushBack(ValueA[pairs[i].Second]);
            }
        } else
        {
            ValuePtrArray ptrs(GetVM().GetMemoryHeap());
            ValuePtrCollector vc(ptrs);
            ForEach(vc);
            CompareValuePtr functor(GetVM(), compareFunction);
            Alg::QuickSortSafe(ptrs, functor);
            if ((flags & Instances::fl::Array::SortFlags_UniqueSort) != 0)
            {
                for (UInt32 i = 1; i < ptrs.GetSize(); ++i)
                {
                    if (functor.Equal(ptrs[i - 1], ptrs[i]))
                    {
                        result = 0;
                        return;
                    }
                }
            }
            for (UPInt i = 0; i < ptrs.GetSize(); ++i)
                newSA.PushBack(typename ArrayDH<T>::ValueType(*ptrs[i]));
        }
        if (flags & Instances::fl::Array::SortFlags_ReturnIndexedArray)
        {
            typename I::TraitsType& itr = static_cast<typename I::TraitsType&>(currObj.GetTraits());
            result = itr.MakeInstance(itr);
            result->Append(newSA);
        } else
        {
            ValueA = newSA;
            result = &currObj;
        }
    }
private:
    ArrayDH<T>  ValueA;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits { namespace fl_vec
{
    class Vector_int;
}}
namespace Instances { namespace fl_vec
{
    class Vector_int : public Instances::fl::Object
    {
        friend class InstanceTraits::fl_vec::Vector_int;
    public:
        typedef InstanceTraits::fl_vec::Vector_int TraitsType;
    protected:
        Vector_int(InstanceTraits::Traits& t);
    public:
        void Append(const ArrayDH<SInt32>& arr) { V.Append(arr); }
    public:
        void AS3sort(SPtr<Instances::fl_vec::Vector_int>& result, const Value& comparefn);
    private:
        VectorBase<SInt32> V;
    };
}}
namespace InstanceTraits { namespace fl_vec
{
    class Vector_int : public fl::Object
    {
    public:
        static Pickable<Instances::fl_vec::Vector_int> MakeInstance(Vector_int& t)
        {
            return Pickable<Instances::fl_vec::Vector_int>(new(t.Alloc()) Instances::fl_vec::Vector_int(t));
        }
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_vec
{
    Vector_int::Vector_int(InstanceTraits::Traits& t)
    : Instances::fl::Object(t)
    , V(t.GetVM().GetMemoryHeap(), t.GetVM())
    {
    }
    void Vector_int::AS3sort(SPtr<Instances::fl_vec::Vector_int>& result, const Value& comparefn)
    {
        V.Sort(result, comparefn, *this);
    }
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
int Impl::CompareAsStringInd::Compare(const ASString& a, const ASString& b) const
{
    if (UseLocale)
    {
        if (Desc)
            return b.LocaleCompare_CaseCheck(a, !CaseInsensitive);
        return a.LocaleCompare_CaseCheck(b, !CaseInsensitive);
    }
    int result = 0;
    if (CaseInsensitive)
        result = String::CompareNoCase(a.ToCStr(), b.ToCStr());
    else
        result = SFstrcmp(a.ToCStr(), b.ToCStr());
    if (Desc)
        result = -result;
    return result;
}
ArrayBase::ArrayBase(VM& vm)
: Fixed(false)
, VMRef(vm)
{
}
CheckResult ArrayBase::CheckFixed() const
{
    if (GetFixed())
        GetVM().ThrowRangeError(VM::Error(VM::eVectorFixedError, GetVM() ));
    return !GetFixed();
}
}}}
}   // namespace f4m_1422b59a0

// @f4 0x1422b6320
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Sort<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>   as3_obj_vec_vectorbase.h:651
namespace f4m_1422b6330 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Vec/AS3_Obj_Vec_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422b6330
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
template <typename T1, typename T2>
struct Pair
{
    T1 First;
    T2 Second;
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
public:
    static void*   Alloc(const void* pheap, UPInt size, const char*, unsigned);
    static void*   Realloc(void* p, UPInt newSize, const char*, unsigned);
    static void Free(void *p)
    {
        Memory::Free(p);
    }
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p)
    {
        ::new(p) T;
    }
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i=0; i< count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p);
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
    static bool IsMovable() ;
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return 0; }
    UPInt GetCapacity()    const      { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}
    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }
    UPInt GetCapacity() const
    {
        return Policy.GetCapacity();
    }
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            return;
        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();
        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                if (Allocator::IsMovable())
                {
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ready\\sflayout\\shadow_kept\\Src\\Kernel/SF_Array.h", 137);
                }
                else
                {
                    T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ready\\sflayout\\shadow_kept\\Src\\Kernel/SF_Array.h", 142);
                    UPInt i, s;
                    s = (Size < newCapacity) ? Size : newCapacity;
                    for (i = 0; i < s; ++i)
                    {
                        Allocator::Construct(&newData[i], Data[i]);
                        Allocator::Destruct(&Data[i]);
                    }
                    for (i = s; i < Size; ++i)
                    {
                        Allocator::Destruct(&Data[i]);
                    }
                    Allocator::Free(Data);
                    Data = newData;
                }
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ready\\sflayout\\shadow_kept\\Src\\Kernel/SF_Array.h", 161);
            }
            Policy.SetCapacity(newCapacity);
        }
    }
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    ArrayDataDH(MemoryHeap* heap)
        : BaseType(), pHeap(heap) { }
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if(newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    typedef ArrayBase<ArrayData>                SelfType;
    ArrayBase(MemoryHeap* heap)
        : Data(heap) {}
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Resize(UPInt newSize)       { Data.Resize(newSize); }
    const ValueType& At(UPInt index) const
    {
        return Data.Data[index];
    }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
    const SelfType& operator = (const SelfType& a)
    {
        Resize(a.GetSize());
        for (UPInt i = 0; i < Data.Size; i++) {
            *(Data.Data + i) = a[i];
        }
        return *this;
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >     BaseType;
    ArrayDH(MemoryHeap* heap) : BaseType(heap) {}
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
}
namespace Scaleform { namespace Alg {
template<class Array, class Less>
bool QuickSortSlicedSafe(Array& arr, UPInt start, UPInt end, Less less);
template<class Array, class Less>
bool QuickSortSafe(Array& arr, Less less)
{
    return QuickSortSlicedSafe(arr, 0, arr.GetSize(), less);
}
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template <typename T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
public:
    T* GetPtr() const { return pV; }
private:
    T* pV;
};
template<class C>
class Ptr
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    void    Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
};
struct ASStringNodeHolder
{
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
public:
    ~ASString()
    {
        pNode->Release();
    }
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class VM;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;
public:
    SelfType& operator =(ObjType* p)
    {
        return SetPtr(p);
    }
    SelfType& operator =(Pickable<ObjType> v)
    {
        return Pick(v);
    }
public:
    SelfType& Pick(Pickable<ObjType> v)
    {
        if (v.GetPtr() != pObject)
        {
            Release();
            pObject = v.GetPtr();
        }
        return *this;
    }
public:
    SelfType& SetPtr(ObjType* p)
    {
        if (p != pObject)
        {
            if (p)
                p->AddRef();
            Release();
            pObject = p;
        }
        return *this;
    }
public:
    ObjType* operator->() const
    {
        return pObject;
    }
    operator ObjType*() const
    {
        return pObject;
    }
private:
    void Release()
    {
        if (pObject)
        {
            if ((Scaleform::UPInt)pObject & 1)
                pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class CheckResult
{
public:
    operator bool() const
    {
        return Result;
    }
private:
    bool Result;
};
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
public:
    inline
    Value(const Value& other)
    : Flags(other.Flags)
    , Bonus(other.Bonus)
    , value(other.value)
    {
        other.AddRef();
    }
    inline
    Value() : Flags(kUndefined)
    {
    }
    ~Value()
    {
        Release();
    }
public:
    void Assign(const Value& other);
public:
    Value& operator =(const Value& other) { Assign(other); return *this; }
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    CheckResult Convert2Int32(SInt32& result) const;
public:
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }
    static bool IsString(const KindType k) { return k == kString; }
    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }
    static bool IsFunction(const KindType k) { return k == kFunction; }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    static bool IsThunk(const KindType k) { return k == kThunk; }
    static bool IsThunkFunction(const KindType k) { return k == kThunkFunction; }
    static bool IsMethodInd(const KindType k) { return k == kMethodInd; }
    static bool IsVTableInd(const KindType k) { return k == kVTableInd; }
    static bool IsClosure(const KindType k) { return k > kThunkFunction; }
    static bool IsCallable(const KindType k) { return IsClosure(k) || IsFunction(k) || IsThunk(k) || IsThunkFunction(k) || IsMethodInd(k) || IsVTableInd(k) || k == kObject || k == kClass; }
    bool IsCallable() const { return IsCallable(GetKind()); }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void AddRefInternal() const;
    void ReleaseInternal();
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
    inline
    void AddRef() const
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
    inline
    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
    template <typename T> friend class SPtr;
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    enum
    {
        Flag_InRootList     = 0x80000000u,
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_DeleteLast     = 0x8000000,
        Flag_HasWeakRef     = 0x4000000,
        Flag_HasFinalize    = 0x2000000,
        Flag_InList         = 0x1000000,
        Flag_DelayedRelease = 0x0800000,
        Flag_ToBeFinalized  = 0x0400000,
        Mask_RefCount       = 0x03FFFFF
    };
    enum States
    {
        State_InUse     = 0,
        State_InCycle   = 1,
        State_Garbage   = 2,
        State_Root      = 3,
        State_Removed   = 4,
        State_TempInUse = 5
    };
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
    void Increment() const
    {
        ++RefCount;
    }
    unsigned Decrement() const
    {
        return ((--RefCount) & Mask_RefCount);
    }
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }
    void ReleaseInternal() const;
private:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
private:
    void Release() const;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_RefCountBaseGC.h
template <int Stat>
inline
void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
enum BuiltinTraitsType
{
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_Vector_object,
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch,
    Traits_DisplayObject_Begin,
    Traits_DisplayObject = Traits_DisplayObject_Begin,
    Traits_InteractiveObject,
    Traits_Shape,
    Traits_MorphShape,
    Traits_AVM1Movie,
    Traits_Bitmap,
    Traits_SimpleButton,
    Traits_DisplayObjectContainer,
    Traits_Sprite,
    Traits_MovieClip,
    Traits_Stage,
    Traits_Loader,
    Traits_DisplayObject_End, Traits_ByteArray, Traits_Vector_int, Traits_Vector_uint, Traits_Vector_double, Traits_Vector_String
};
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const;
public:
    Traits& GetTraits()
    {
        return *pTraits;
    }
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
public:
    typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
    struct Pair
    {
    };
    typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
    UPInt           FirstOwnSlotNum;
    const Slots*    Parent;
    VArrayType      VArray;
    SetType         Set;
};
class Traits : public GASRefCountBase, public Slots
{
public:
    VM& GetVM() const
    {
        return *pVM;
    }
public:
    void* Alloc() const;
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class RTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
public:
     void operator delete (void *ptr, void *ptr2) ;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    protected:
        Object(InstanceTraits::Traits& t);
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class FlashUI
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();
public:
    enum ErrorID
    {
        eOutOfMemoryError                               = 1000,
        eNotImplementedError                            = 1001,
        eInvalidPrecisionError                          = 1002,
        eInvalidRadixError                              = 1003,
        eInvokeOnIncompatibleObjectError                = 1004,
        eArrayIndexNotIntegerError                      = 1005,
        eCallOfNonFunctionError                         = 1006,
        eConstructOfNonFunctionError                    = 1007,
        eAmbiguousBindingError                          = 1008,
        eConvertNullToObjectError                       = 1009,
        eConvertUndefinedToObjectError                  = 1010,
        eIllegalOpcodeError                             = 1011,
        eLastInstExceedsCodeSizeError                   = 1012,
        eFindVarWithNoScopeError                        = 1013,
        eClassNotFoundError                             = 1014,
        eIllegalSetDxns                                 = 1015,
        eDescendentsError                               = 1016,
        eScopeStackOverflowError                        = 1017,
        eScopeStackUnderflowError                       = 1018,
        eGetScopeObjectBoundsError                      = 1019,
        eCannotFallOffMethodError                       = 1020,
        eInvalidBranchTargetError                       = 1021,
        eIllegalVoidError                               = 1022,
        eStackOverflowError                             = 1023,
        eStackUnderflowError                            = 1024,
        eInvalidRegisterError                           = 1025,
        eSlotExceedsCountError                          = 1026,
        eMethodInfoExceedsCountError                    = 1027,
        eDispIdExceedsCountError                        = 1028,
        eDispIdUndefinedError                           = 1029,
        eStackDepthUnbalancedError                      = 1030,
        eScopeDepthUnbalancedError                      = 1031,
        eCpoolIndexRangeError                           = 1032,
        eCpoolEntryWrongTypeError                       = 1033,
        eCheckTypeFailedError                           = 1034,
        eIllegalSuperCallError                          = 1035,
        eCannotAssignToMethodError                      = 1037,
        eRedefinedError                                 = 1038,
        eCannotVerifyUntilReferencedError               = 1039,
        eCantUseInstanceofOnNonObjectError              = 1040,
        eIsTypeMustBeClassError                         = 1041,
        eInvalidMagicError                              = 1042,
        eInvalidCodeLengthError                         = 1043,
        eInvalidMethodInfoFlagsError                    = 1044,
        eUnsupportedTraitsKindError                     = 1045,
        eMethodInfoOrderError                           = 1046,
        eMissingEntryPointError                         = 1047,
        ePrototypeTypeError                             = 1049,
        eConvertToPrimitiveError                        = 1050,
        eIllegalEarlyBindingError                       = 1051,
        eInvalidURIError                                = 1052,
        eIllegalOverrideError                           = 1053,
        eIllegalExceptionHandlerError                   = 1054,
        eWriteSealedError                               = 1056,
        eIllegalSlotError                               = 1057,
        eIllegalOperandTypeError                        = 1058,
        eClassInfoOrderError                            = 1059,
        eClassInfoExceedsCountError                     = 1060,
        eNumberOutOfRangeError                          = 1061,
        eWrongArgumentCountError                        = 1063,
        eCannotCallMethodAsConstructor                  = 1064,
        eUndefinedVarError                              = 1065,
        eFunctionConstructorError                       = 1066,
        eIllegalNativeMethodBodyError                   = 1067,
        eCannotMergeTypesError                          = 1068,
        eReadSealedError                                = 1069,
        ePropertyNotFoundError                          = 1069,
        eCallNotFoundError                              = 1070,
        eAlreadyBoundError                              = 1071,
        eZeroDispIdError                                = 1072,
        eDuplicateDispIdError                           = 1073,
        eConstWriteError                                = 1074,
        eMathNotFunctionError                           = 1075,
        eMathNotConstructorError                        = 1076,
        eWriteOnlyError                                 = 1077,
        eIllegalOpMultinameError                        = 1078,
        eIllegalNativeMethodError                       = 1079,
        eIllegalNamespaceError                          = 1080,
        eReadSealedErrorNs                              = 1081,
        eNoDefaultNamespaceError                        = 1082,
        eXMLPrefixNotBound                              = 1083,
        eXMLBadQName                                    = 1084,
        eXMLUnterminatedElementTag                      = 1085,
        eXMLOnlyWorksWithOneItemLists                   = 1086,
        eXMLAssignmentToIndexedXMLNotAllowed            = 1087,
        eXMLMarkupMustBeWellFormed                      = 1088,
        eXMLAssigmentOneItemLists                       = 1089,
        eXMLMalformedElement                            = 1090,
        eXMLUnterminatedCData                           = 1091,
        eXMLUnterminatedXMLDecl                         = 1092,
        eXMLUnterminatedDocTypeDecl                     = 1093,
        eXMLUnterminatedComment                         = 1094,
        eXMLUnterminatedAttribute                       = 1095,
        eXMLUnterminatedElement                         = 1096,
        eXMLUnterminatedProcessingInstruction           = 1097,
        eXMLNamespaceWithPrefixAndNoURI                 = 1098,
        eRegExpFlagsArgumentError                       = 1100,
        eNoScopeError                                   = 1101,
        eIllegalDefaultValue                            = 1102,
        eCannotExtendFinalClass                         = 1103,
        eXMLDuplicateAttribute                          = 1104,
        eCorruptABCError                                = 1107,
        eInvalidBaseClassError                          = 1108,
        eDanglingFunctionError                          = 1109,
        eCannotExtendError                              = 1110,
        eCannotImplementError                           = 1111,
        eCoerceArgumentCountError                       = 1112,
        eInvalidNewActivationError                      = 1113,
        eNoGlobalScopeError                             = 1114,
        eNotConstructorError                            = 1115,
        eApplyError                                     = 1116,
        eXMLInvalidName                                 = 1117,
        eXMLIllegalCyclicalLoop                         = 1118,
        eDeleteTypeError                                = 1119,
        eDeleteSealedError                              = 1120,
        eDuplicateMethodBodyError                       = 1121,
        eIllegalInterfaceMethodBodyError                = 1122,
        eFilterError                                    = 1123,
        eInvalidHasNextError                            = 1124,
        eOutOfRangeError                                = 1125,
        eVectorFixedError                               = 1126,
        eTypeAppOfNonParamType                          = 1127,
        eWrongTypeArgCountError                         = 1128,
        eFileOpenError                                  = 1500,
        eFileWriteError                                 = 1501,
        eScriptTimeoutError                             = 1502,
        eScriptTerminatedError                          = 1503,
        eEndOfFileError                                 = 1504,
        eStringIndexOutOfBoundsError                    = 1505,
        eInvalidRangeError                              = 1506,
        eNullArgumentError                              = 1507,
        eInvalidArgumentError                           = 1508,
        eShellCompressedDataError                       = 1509,
        eArrayFilterNonNullObjectError                  = 1510,
        eParamRangeError                                = 2006,
        eNullPointerError                               = 2007,
        eInvalidEnumError                               = 2008,
        eCannotInstantiateError                         = 2012,
        eArgumentError                                  = 2015,
        eAddObjectItselfError                           = 2024,
        eMustBeChildError                               = 2025,
        eMustBeNonNegative                              = 2027,
        eEOFError                                       = 2030,
        eCompressedDataError                            = 2058,
        eIllegalOperationError                          = 2077,
        eProxyGetPropertyError                          = 2088,
        eProxySetPropertyError                          = 2089,
        eProxyCallPropertyError                         = 2090,
        eProxyHasPropertyError                          = 2091,
        eProxyDeletePropertyError                       = 2092,
        eProxyGetDescendantsError                       = 2093,
        eProxyNextNameIndexError                        = 2105,
        eProxyNextNameError                             = 2106,
        eProxyNextValueError                            = 2107,
        eSceneNotFound                                  = 2108,
        eFrameLabelNotFoundInScene                      = 2109,
        eSWFHasInvalidData                              = 2136,
    };
public:
    class Error
    {
    public:
        Error(VM::ErrorID id, VM& vm);
    private:
        VM::ErrorID ID;
        ASString Message;
    };
public:
    MemoryHeap* GetMemoryHeap() const
    {
        return MHeap;
    }
public:
    void AS3_VM_ThrowTypeError(const Error& e);
private:
    class GCGuard
    {
    };
private:
    bool                InDestructor;
    AS3::StringManager& StringManagerRef;
    GCGuard             GC;
    FlashUI&            UI;
    int                 InInitializer;
    MemoryHeap* const   MHeap;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Array : public Instances::fl::Object
    {
    public:
        enum SortFlags
        {
            SortFlags_CaseInsensitive    = 1,
            SortFlags_Descending         = 2,
            SortFlags_UniqueSort         = 4,
            SortFlags_ReturnIndexedArray = 8,
            SortFlags_Numeric            = 16,
            SortFlags_Locale             = 1024
        };
    };
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform {
class FmtResource
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
typedef Pair<ASString, UInt32> StringIndPair;
typedef Pair<Value::Number, UInt32> NumberIndPair;
namespace Impl
{
class CompareAsNumberInd
{
public:
    typedef NumberIndPair DataType;
    CompareAsNumberInd(bool desc) : Desc(desc) {}
public:
    bool Equal(const DataType& a, const DataType& b) const
    {
        return a.First == b.First;
    }
private:
    const bool Desc;
};
class CompareAsStringInd
{
public:
    typedef StringIndPair DataType;
    CompareAsStringInd(bool desc, bool ci, bool use_locale)
        : Desc(desc)
        , CaseInsensitive(ci)
        , UseLocale(use_locale)
    {
    }
public:
    bool Equal(const DataType& a, const DataType& b) const
    {
        return Compare(a.First, b.First) == 0;
    }
private:
    int Compare(const ASString& a, const ASString& b) const;
private:
    const bool Desc;
    const bool CaseInsensitive;
    const bool UseLocale;
};
int CompareFunct(VM& vm, const Value& Funct, const Value& a, const Value& b);
}
class ArrayBase
{
public:
    ArrayBase(VM& vm);
public:
    VM& GetVM() const { return VMRef; }
public:
    CheckResult CheckFixed() const;
private:
    bool    Fixed;
    VM&     VMRef;
};
template <typename T>
class VectorBase : public ArrayBase
{
public:
    typedef ArrayDH<const T*>   ValuePtrArray;
public:
    class ArrayFunc
    {
    public:
        virtual ~ArrayFunc() {}
    public:
        virtual void operator()(UInt32 ind, const T& v) = 0;
    };
    void ForEach(ArrayFunc& f) const
    {
        const UPInt size = ValueA.GetSize();
        for (UInt32 i = 0; i < size; ++i)
            f(i, ValueA[i]);
    }
public:
    class CompareValuePtr
    {
    public:
        CompareValuePtr(VM& vm, const Value& f) : Vm(vm), Func(f) {}
    public:
        bool Equal(const T* a, const T* b) const;
    public:
        VM& GetVM() const { return Vm; }
    private:
        VM& Vm;
        const Value& Func;
    };
public:
    class Value2NumberCollector : public ArrayFunc
    {
    public:
        Value2NumberCollector(ArrayDH<NumberIndPair>& p)
            : Pairs(p)
        {
        }
    public:
        virtual void operator()(UInt32 ind, const T& v);
    private:
        ArrayDH<NumberIndPair>& Pairs;
    };
    class Value2StrCollector : public ArrayFunc
    {
    public:
        Value2StrCollector(VM& vm, ArrayDH<StringIndPair>& p)
            : Vm(vm)
            , Pairs(p)
        {
        }
    public:
        virtual void operator()(UInt32 , const T& v);
    private:
        VM& Vm;
        ArrayDH<StringIndPair>& Pairs;
    };
    class ValuePtrCollector : public ArrayFunc
    {
    public:
        ValuePtrCollector(ValuePtrArray& p) : Ptrs(p) {}
    public:
        virtual void operator()(UInt32 , const T& v);
    private:
        ValuePtrArray& Ptrs;
    };
public:
    VectorBase(MemoryHeap* heap, VM& vm)
        : ArrayBase(vm)
        , ValueA(heap)
    {
    }
public:
    virtual void  GetValue(UInt32 ind, Value& v) const ;
    void Append(const ArrayDH<T>& arr)
    {
        if (!CheckFixed())
            return;
        for (UPInt i = 0; i < arr.GetSize(); ++i)
            ValueA.PushBack(arr.At(i));
    }
    template <class I>
    void Sort(SPtr<I>& result, const Value& arg, I& currObj)
    {
        (result);(currObj);
        Value compareFunction;
        SInt32 flags = 0;
        if(arg.IsCallable())
            compareFunction = arg;
        else if (!arg.Convert2Int32(flags))
        {
            VM& vm = GetVM();
            return vm.AS3_VM_ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, vm
                ));
        }
        ArrayDH<T> newSA(GetVM().GetMemoryHeap());
        if (compareFunction.IsNullOrUndefined())
        {
            if ((flags & Instances::fl::Array::SortFlags_Numeric) != 0)
            {
                ArrayDH<NumberIndPair> pairs(GetVM().GetMemoryHeap());
                Value2NumberCollector vc(pairs);
                ForEach(vc);
                Impl::CompareAsNumberInd functor((flags & Instances::fl::Array::SortFlags_Descending) != 0);
                Alg::QuickSortSafe(pairs, functor);
                if ((flags & Instances::fl::Array::SortFlags_UniqueSort) != 0)
                {
                    for (UInt32 i = 1; i < pairs.GetSize(); ++i)
                    {
                        if (functor.Equal(pairs[i - 1], pairs[i]))
                        {
                            result = 0;
                            return;
                        }
                    }
                }
                for (UPInt i = 0; i < pairs.GetSize(); ++i)
                    newSA.PushBack(ValueA[pairs[i].Second]);
            }
            else
            {
                ArrayDH<StringIndPair> pairs(GetVM().GetMemoryHeap());
                Value2StrCollector vc(GetVM(), pairs);
                ForEach(vc);
                Impl::CompareAsStringInd functor (
                    (flags & Instances::fl::Array::SortFlags_Descending) != 0,
                    (flags & Instances::fl::Array::SortFlags_CaseInsensitive) != 0,
                    (flags & Instances::fl::Array::SortFlags_Locale) != 0
                    );
                Alg::QuickSortSafe(pairs, functor);
                if ((flags & Instances::fl::Array::SortFlags_UniqueSort) != 0)
                {
                    for (UInt32 i = 1; i < pairs.GetSize(); ++i)
                    {
                        if (functor.Equal(pairs[i - 1], pairs[i]))
                        {
                            result = 0;
                            return;
                        }
                    }
                }
                for (UPInt i = 0; i < pairs.GetSize(); ++i)
                    newSA.PushBack(ValueA[pairs[i].Second]);
            }
        } else
        {
            ValuePtrArray ptrs(GetVM().GetMemoryHeap());
            ValuePtrCollector vc(ptrs);
            ForEach(vc);
            CompareValuePtr functor(GetVM(), compareFunction);
            Alg::QuickSortSafe(ptrs, functor);
            if ((flags & Instances::fl::Array::SortFlags_UniqueSort) != 0)
            {
                for (UInt32 i = 1; i < ptrs.GetSize(); ++i)
                {
                    if (functor.Equal(ptrs[i - 1], ptrs[i]))
                    {
                        result = 0;
                        return;
                    }
                }
            }
            for (UPInt i = 0; i < ptrs.GetSize(); ++i)
                newSA.PushBack(typename ArrayDH<T>::ValueType(*ptrs[i]));
        }
        if (flags & Instances::fl::Array::SortFlags_ReturnIndexedArray)
        {
            typename I::TraitsType& itr = static_cast<typename I::TraitsType&>(currObj.GetTraits());
            result = itr.MakeInstance(itr);
            result->Append(newSA);
        } else
        {
            ValueA = newSA;
            result = &currObj;
        }
    }
private:
    ArrayDH<T>  ValueA;
};
template<>
inline
bool VectorBase<Value>::CompareValuePtr::Equal(const Value* a, const Value* b) const
{
    return Impl::CompareFunct(GetVM(), Func, *a, *b) == 0;
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits { namespace fl_vec
{
    class Vector_object;
}}
namespace Instances { namespace fl_vec
{
    class Vector_object : public Instances::fl::Object
    {
        friend class InstanceTraits::fl_vec::Vector_object;
    public:
        typedef InstanceTraits::fl_vec::Vector_object TraitsType;
    protected:
        Vector_object(InstanceTraits::Traits& t);
    public:
        typedef Value ValueType;
        void Append(const ArrayDH<ValueType>& arr) { V.Append(arr); }
    public:
        void AS3sort(SPtr<Instances::fl_vec::Vector_object>& result, const Value& comparefn);
    private:
        VectorBase<ValueType> V;
    };
}}
namespace InstanceTraits { namespace fl_vec
{
    class Vector_object : public RTraits
    {
    public:
        static Pickable<Instances::fl_vec::Vector_object> MakeInstance(Vector_object& t)
        {
            return Pickable<Instances::fl_vec::Vector_object>(new(t.Alloc()) Instances::fl_vec::Vector_object(t));
        }
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_vec
{
    inline Vector_object::Vector_object(InstanceTraits::Traits& t)
    : Instances::fl::Object(t)
    , V(t.GetVM().GetMemoryHeap(), t.GetVM())
    {
    }
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
inline ArrayBase::ArrayBase(VM& vm)
: Fixed(false)
, VMRef(vm)
{
}
}}}

namespace Scaleform { namespace GFx { namespace AS3 {
template void VectorBase<Value>::Sort<Instances::fl_vec::Vector_object>(SPtr<Instances::fl_vec::Vector_object>&, const Value&, Instances::fl_vec::Vector_object&);
}}}
}   // namespace f4m_1422b6330

// @f4 0x1422b6d30
// Scaleform::GFx::AS3::VectorBase<unsigned long>::Sort<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>   as3_obj_vec_vectorbase.h:651
namespace f4m_1422b6d40 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Vec/AS3_Obj_Vec_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422b6d40
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
namespace Scaleform {
template <typename T1, typename T2>
struct Pair
{
    T1 First;
    T2 Second;
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
public:
    static void*   Alloc(const void* pheap, UPInt size, const char*, unsigned);
    static void*   Realloc(void* p, UPInt newSize, const char*, unsigned);
    static void Free(void *p)
    {
        Memory::Free(p);
    }
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p)
    {
        ::new(p) T;
    }
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i=0; i< count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p);
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
    static bool IsMovable() ;
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return 0; }
    UPInt GetCapacity()    const      { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}
    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }
    UPInt GetCapacity() const
    {
        return Policy.GetCapacity();
    }
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            return;
        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();
        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                if (Allocator::IsMovable())
                {
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ext\\scaleform_gfx_4328\\Src\\Kernel/SF_Array.h", 137);
                }
                else
                {
                    T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ext\\scaleform_gfx_4328\\Src\\Kernel/SF_Array.h", 142);
                    UPInt i, s;
                    s = (Size < newCapacity) ? Size : newCapacity;
                    for (i = 0; i < s; ++i)
                    {
                        Allocator::Construct(&newData[i], Data[i]);
                        Allocator::Destruct(&Data[i]);
                    }
                    for (i = s; i < Size; ++i)
                    {
                        Allocator::Destruct(&Data[i]);
                    }
                    Allocator::Free(Data);
                    Data = newData;
                }
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ext\\scaleform_gfx_4328\\Src\\Kernel/SF_Array.h", 161);
            }
            Policy.SetCapacity(newCapacity);
        }
    }
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    ArrayDataDH(MemoryHeap* heap)
        : BaseType(), pHeap(heap) { }
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if(newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    typedef ArrayBase<ArrayData>                SelfType;
    ArrayBase(MemoryHeap* heap)
        : Data(heap) {}
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Resize(UPInt newSize)       { Data.Resize(newSize); }
    const ValueType& At(UPInt index) const
    {
        return Data.Data[index];
    }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
    const SelfType& operator = (const SelfType& a)
    {
        Resize(a.GetSize());
        for (UPInt i = 0; i < Data.Size; i++) {
            *(Data.Data + i) = a[i];
        }
        return *this;
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >     BaseType;
    ArrayDH(MemoryHeap* heap) : BaseType(heap) {}
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
}
namespace Scaleform {
inline int __cdecl SFstrcmp(const char* dest, const char* src);
}
namespace Scaleform { namespace Alg {
template<class Array, class Less>
bool QuickSortSlicedSafe(Array& arr, UPInt start, UPInt end, Less less);
template<class Array, class Less>
bool QuickSortSafe(Array& arr, Less less)
{
    return QuickSortSlicedSafe(arr, 0, arr.GetSize(), less);
}
}}
namespace Scaleform {
class String
{
public:
    static int __stdcall   CompareNoCase(const char* a, const char* b);
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template <typename T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
public:
    T* GetPtr() const { return pV; }
private:
    T* pV;
};
template<class C>
class Ptr
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    void    Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
};
struct ASStringNodeHolder
{
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
public:
    const char* ToCStr() const          ;
public:
    int LocaleCompare_CaseCheck(const ASConstString& str, bool caseSensitive) const;
};
class ASString : public ASConstString
{
public:
    ~ASString()
    {
        pNode->Release();
    }
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class VM;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;
public:
    SelfType& operator =(ObjType* p)
    {
        return SetPtr(p);
    }
    SelfType& operator =(Pickable<ObjType> v)
    {
        return Pick(v);
    }
public:
    SelfType& Pick(Pickable<ObjType> v)
    {
        if (v.GetPtr() != pObject)
        {
            Release();
            pObject = v.GetPtr();
        }
        return *this;
    }
public:
    SelfType& SetPtr(ObjType* p)
    {
        if (p != pObject)
        {
            if (p)
                p->AddRef();
            Release();
            pObject = p;
        }
        return *this;
    }
public:
    ObjType* operator->() const
    {
        return pObject;
    }
    operator ObjType*() const
    {
        return pObject;
    }
private:
    void Release()
    {
        if (pObject)
        {
            if ((Scaleform::UPInt)pObject & 1)
                pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class CheckResult
{
public:
    CheckResult(bool r);
public:
    operator bool() const
    {
        return Result;
    }
private:
    bool Result;
};
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
public:
    inline
    Value() : Flags(kUndefined)
    {
    }
    inline
    explicit Value(UInt32 v)
    : Flags(kUInt)
    , value(v)
    {
    }
    ~Value()
    {
        Release();
    }
public:
    void Assign(const Value& other);
public:
    Value& operator =(const Value& other) { Assign(other); return *this; }
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    CheckResult Convert2Int32(SInt32& result) const;
public:
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }
    static bool IsString(const KindType k) { return k == kString; }
    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }
    static bool IsFunction(const KindType k) { return k == kFunction; }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    static bool IsThunk(const KindType k) { return k == kThunk; }
    static bool IsThunkFunction(const KindType k) { return k == kThunkFunction; }
    static bool IsMethodInd(const KindType k) { return k == kMethodInd; }
    static bool IsVTableInd(const KindType k) { return k == kVTableInd; }
    static bool IsClosure(const KindType k) { return k > kThunkFunction; }
    static bool IsCallable(const KindType k) { return IsClosure(k) || IsFunction(k) || IsThunk(k) || IsThunkFunction(k) || IsMethodInd(k) || IsVTableInd(k) || k == kObject || k == kClass; }
    bool IsCallable() const { return IsCallable(GetKind()); }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void ReleaseInternal();
    void ReleaseWeakRef();
    inline
    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
    template <typename T> friend class SPtr;
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    enum
    {
        Flag_InRootList     = 0x80000000u,
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_DeleteLast     = 0x8000000,
        Flag_HasWeakRef     = 0x4000000,
        Flag_HasFinalize    = 0x2000000,
        Flag_InList         = 0x1000000,
        Flag_DelayedRelease = 0x0800000,
        Flag_ToBeFinalized  = 0x0400000,
        Mask_RefCount       = 0x03FFFFF
    };
    enum States
    {
        State_InUse     = 0,
        State_InCycle   = 1,
        State_Garbage   = 2,
        State_Root      = 3,
        State_Removed   = 4,
        State_TempInUse = 5
    };
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
    void Increment() const
    {
        ++RefCount;
    }
    unsigned Decrement() const
    {;
        return ((--RefCount) & Mask_RefCount);
    }
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }
    void ReleaseInternal() const;
private:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
private:
    void Release() const;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
template <int Stat>
inline
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_GC.h:578 (RefCountBaseGC<Stat>::Release, debug params compiled out)
void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
enum BuiltinTraitsType
{
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_ByteArray,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_Vector_int,
    Traits_Vector_uint,
    Traits_Vector_double,
    Traits_Vector_String,
    Traits_Vector_object,
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch,
    Traits_DisplayObject_Begin,
    Traits_DisplayObject = Traits_DisplayObject_Begin,
    Traits_InteractiveObject,
    Traits_Shape,
    Traits_MorphShape,
    Traits_AVM1Movie,
    Traits_Bitmap,
    Traits_SimpleButton,
    Traits_DisplayObjectContainer,
    Traits_Sprite,
    Traits_MovieClip,
    Traits_Stage,
    Traits_Loader,
    Traits_DisplayObject_End
};
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const;
public:
    Traits& GetTraits()
    {
        return *pTraits;
    }
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
public:
    typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
    struct Pair
    {
    };
    typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
    UPInt           FirstOwnSlotNum;
    const Slots*    Parent;
    VArrayType      VArray;
    SetType         Set;
};
class Traits : public GASRefCountBase, public Slots
{
public:
    VM& GetVM() const
    {
        return *pVM;
    }
public:
    void* Alloc() const;
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
public:
     void operator delete (void *ptr, void *ptr2) ;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    protected:
        Object(InstanceTraits::Traits& t);
    };
}}
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class FlashUI
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();
public:
    enum ErrorID
    {
        eOutOfMemoryError                               = 1000,
        eNotImplementedError                            = 1001,
        eInvalidPrecisionError                          = 1002,
        eInvalidRadixError                              = 1003,
        eInvokeOnIncompatibleObjectError                = 1004,
        eArrayIndexNotIntegerError                      = 1005,
        eCallOfNonFunctionError                         = 1006,
        eConstructOfNonFunctionError                    = 1007,
        eAmbiguousBindingError                          = 1008,
        eConvertNullToObjectError                       = 1009,
        eConvertUndefinedToObjectError                  = 1010,
        eIllegalOpcodeError                             = 1011,
        eLastInstExceedsCodeSizeError                   = 1012,
        eFindVarWithNoScopeError                        = 1013,
        eClassNotFoundError                             = 1014,
        eIllegalSetDxns                                 = 1015,
        eDescendentsError                               = 1016,
        eScopeStackOverflowError                        = 1017,
        eScopeStackUnderflowError                       = 1018,
        eGetScopeObjectBoundsError                      = 1019,
        eCannotFallOffMethodError                       = 1020,
        eInvalidBranchTargetError                       = 1021,
        eIllegalVoidError                               = 1022,
        eStackOverflowError                             = 1023,
        eStackUnderflowError                            = 1024,
        eInvalidRegisterError                           = 1025,
        eSlotExceedsCountError                          = 1026,
        eMethodInfoExceedsCountError                    = 1027,
        eDispIdExceedsCountError                        = 1028,
        eDispIdUndefinedError                           = 1029,
        eStackDepthUnbalancedError                      = 1030,
        eScopeDepthUnbalancedError                      = 1031,
        eCpoolIndexRangeError                           = 1032,
        eCpoolEntryWrongTypeError                       = 1033,
        eCheckTypeFailedError                           = 1034,
        eIllegalSuperCallError                          = 1035,
        eCannotAssignToMethodError                      = 1037,
        eRedefinedError                                 = 1038,
        eCannotVerifyUntilReferencedError               = 1039,
        eCantUseInstanceofOnNonObjectError              = 1040,
        eIsTypeMustBeClassError                         = 1041,
        eInvalidMagicError                              = 1042,
        eInvalidCodeLengthError                         = 1043,
        eInvalidMethodInfoFlagsError                    = 1044,
        eUnsupportedTraitsKindError                     = 1045,
        eMethodInfoOrderError                           = 1046,
        eMissingEntryPointError                         = 1047,
        ePrototypeTypeError                             = 1049,
        eConvertToPrimitiveError                        = 1050,
        eIllegalEarlyBindingError                       = 1051,
        eInvalidURIError                                = 1052,
        eIllegalOverrideError                           = 1053,
        eIllegalExceptionHandlerError                   = 1054,
        eWriteSealedError                               = 1056,
        eIllegalSlotError                               = 1057,
        eIllegalOperandTypeError                        = 1058,
        eClassInfoOrderError                            = 1059,
        eClassInfoExceedsCountError                     = 1060,
        eNumberOutOfRangeError                          = 1061,
        eWrongArgumentCountError                        = 1063,
        eCannotCallMethodAsConstructor                  = 1064,
        eUndefinedVarError                              = 1065,
        eFunctionConstructorError                       = 1066,
        eIllegalNativeMethodBodyError                   = 1067,
        eCannotMergeTypesError                          = 1068,
        eReadSealedError                                = 1069,
        ePropertyNotFoundError                          = 1069,
        eCallNotFoundError                              = 1070,
        eAlreadyBoundError                              = 1071,
        eZeroDispIdError                                = 1072,
        eDuplicateDispIdError                           = 1073,
        eConstWriteError                                = 1074,
        eMathNotFunctionError                           = 1075,
        eMathNotConstructorError                        = 1076,
        eWriteOnlyError                                 = 1077,
        eIllegalOpMultinameError                        = 1078,
        eIllegalNativeMethodError                       = 1079,
        eIllegalNamespaceError                          = 1080,
        eReadSealedErrorNs                              = 1081,
        eNoDefaultNamespaceError                        = 1082,
        eXMLPrefixNotBound                              = 1083,
        eXMLBadQName                                    = 1084,
        eXMLUnterminatedElementTag                      = 1085,
        eXMLOnlyWorksWithOneItemLists                   = 1086,
        eXMLAssignmentToIndexedXMLNotAllowed            = 1087,
        eXMLMarkupMustBeWellFormed                      = 1088,
        eXMLAssigmentOneItemLists                       = 1089,
        eXMLMalformedElement                            = 1090,
        eXMLUnterminatedCData                           = 1091,
        eXMLUnterminatedXMLDecl                         = 1092,
        eXMLUnterminatedDocTypeDecl                     = 1093,
        eXMLUnterminatedComment                         = 1094,
        eXMLUnterminatedAttribute                       = 1095,
        eXMLUnterminatedElement                         = 1096,
        eXMLUnterminatedProcessingInstruction           = 1097,
        eXMLNamespaceWithPrefixAndNoURI                 = 1098,
        eRegExpFlagsArgumentError                       = 1100,
        eNoScopeError                                   = 1101,
        eIllegalDefaultValue                            = 1102,
        eCannotExtendFinalClass                         = 1103,
        eXMLDuplicateAttribute                          = 1104,
        eCorruptABCError                                = 1107,
        eInvalidBaseClassError                          = 1108,
        eDanglingFunctionError                          = 1109,
        eCannotExtendError                              = 1110,
        eCannotImplementError                           = 1111,
        eCoerceArgumentCountError                       = 1112,
        eInvalidNewActivationError                      = 1113,
        eNoGlobalScopeError                             = 1114,
        eNotConstructorError                            = 1115,
        eApplyError                                     = 1116,
        eXMLInvalidName                                 = 1117,
        eXMLIllegalCyclicalLoop                         = 1118,
        eDeleteTypeError                                = 1119,
        eDeleteSealedError                              = 1120,
        eDuplicateMethodBodyError                       = 1121,
        eIllegalInterfaceMethodBodyError                = 1122,
        eFilterError                                    = 1123,
        eInvalidHasNextError                            = 1124,
        eOutOfRangeError                                = 1125,
        eVectorFixedError                               = 1126,
        eTypeAppOfNonParamType                          = 1127,
        eWrongTypeArgCountError                         = 1128,
        eFileOpenError                                  = 1500,
        eFileWriteError                                 = 1501,
        eScriptTimeoutError                             = 1502,
        eScriptTerminatedError                          = 1503,
        eEndOfFileError                                 = 1504,
        eStringIndexOutOfBoundsError                    = 1505,
        eInvalidRangeError                              = 1506,
        eNullArgumentError                              = 1507,
        eInvalidArgumentError                           = 1508,
        eShellCompressedDataError                       = 1509,
        eArrayFilterNonNullObjectError                  = 1510,
        eParamRangeError                                = 2006,
        eNullPointerError                               = 2007,
        eInvalidEnumError                               = 2008,
        eCannotInstantiateError                         = 2012,
        eArgumentError                                  = 2015,
        eAddObjectItselfError                           = 2024,
        eMustBeChildError                               = 2025,
        eMustBeNonNegative                              = 2027,
        eEOFError                                       = 2030,
        eCompressedDataError                            = 2058,
        eIllegalOperationError                          = 2077,
        eProxyGetPropertyError                          = 2088,
        eProxySetPropertyError                          = 2089,
        eProxyCallPropertyError                         = 2090,
        eProxyHasPropertyError                          = 2091,
        eProxyDeletePropertyError                       = 2092,
        eProxyGetDescendantsError                       = 2093,
        eProxyNextNameIndexError                        = 2105,
        eProxyNextNameError                             = 2106,
        eProxyNextValueError                            = 2107,
        eSceneNotFound                                  = 2108,
        eFrameLabelNotFoundInScene                      = 2109,
        eSWFHasInvalidData                              = 2136,
    };
public:
    class Error
    {
    public:
        Error(VM::ErrorID id, VM& vm);
    private:
        VM::ErrorID ID;
        ASString Message;
    };
public:
    MemoryHeap* GetMemoryHeap() const
    {
        return MHeap;
    }
public:
    void ThrowRangeError(const Error& e);
    void AS3_VM_ThrowTypeError(const Error& e);
private:
    class GCGuard
    {
    };
private:
    bool                InDestructor;
    AS3::StringManager& StringManagerRef;
    GCGuard             GC;
    FlashUI&            UI;
    int                 InInitializer;
    MemoryHeap* const   MHeap;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Array : public Instances::fl::Object
    {
    public:
        enum SortFlags
        {
            SortFlags_CaseInsensitive    = 1,
            SortFlags_Descending         = 2,
            SortFlags_UniqueSort         = 4,
            SortFlags_ReturnIndexedArray = 8,
            SortFlags_Numeric            = 16,
            SortFlags_Locale             = 1024
        };
    };
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform {
class FmtResource
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
typedef Pair<ASString, UInt32> StringIndPair;
typedef Pair<Value::Number, UInt32> NumberIndPair;
namespace Impl
{
class CompareAsNumberInd
{
public:
    typedef NumberIndPair DataType;
    CompareAsNumberInd(bool desc) : Desc(desc) {}
public:
    bool Equal(const DataType& a, const DataType& b) const
    {
        return a.First == b.First;
    }
private:
    const bool Desc;
};
class CompareAsStringInd
{
public:
    typedef StringIndPair DataType;
    CompareAsStringInd(bool desc, bool ci, bool use_locale)
        : Desc(desc)
        , CaseInsensitive(ci)
        , UseLocale(use_locale)
    {
    }
public:
    bool Equal(const DataType& a, const DataType& b) const
    {
        return Compare(a.First, b.First) == 0;
    }
private:
    int Compare(const ASString& a, const ASString& b) const;
private:
    const bool Desc;
    const bool CaseInsensitive;
    const bool UseLocale;
};
int CompareFunct(VM& vm, const Value& Funct, const Value& a, const Value& b);
}
class ArrayBase
{
public:
    ArrayBase(VM& vm);
public:
    VM& GetVM() const { return VMRef; }
    bool GetFixed() const ;
public:
    CheckResult CheckFixed() const;
private:
    bool    Fixed;
    VM&     VMRef;
};
template <typename T>
class VectorBase : public ArrayBase
{
public:
    typedef ArrayDH<const T*>   ValuePtrArray;
public:
    class ArrayFunc
    {
    public:
        virtual ~ArrayFunc() {}
    public:
        virtual void operator()(UInt32 ind, const T& v) = 0;
    };
    void ForEach(ArrayFunc& f) const
    {
        const UPInt size = ValueA.GetSize();
        for (UInt32 i = 0; i < size; ++i)
            f(i, ValueA[i]);
    }
public:
    class CompareValuePtr
    {
    public:
        CompareValuePtr(VM& vm, const Value& f) : Vm(vm), Func(f) {}
    public:
        bool Equal(const T* a, const T* b) const
        {
            return Impl::CompareFunct(GetVM(), Func, Value(*a), Value(*b)) == 0;
        }
    public:
        VM& GetVM() const { return Vm; }
    private:
        VM& Vm;
        const Value& Func;
    };
public:
    class Value2NumberCollector : public ArrayFunc
    {
    public:
        Value2NumberCollector(ArrayDH<NumberIndPair>& p)
            : Pairs(p)
        {
        }
    public:
        virtual void operator()(UInt32 ind, const T& v);
    private:
        ArrayDH<NumberIndPair>& Pairs;
    };
    class Value2StrCollector : public ArrayFunc
    {
    public:
        Value2StrCollector(VM& vm, ArrayDH<StringIndPair>& p)
            : Vm(vm)
            , Pairs(p)
        {
        }
    public:
        virtual void operator()(UInt32 , const T& v);
    private:
        VM& Vm;
        ArrayDH<StringIndPair>& Pairs;
    };
    class ValuePtrCollector : public ArrayFunc
    {
    public:
        ValuePtrCollector(ValuePtrArray& p) : Ptrs(p) {}
    public:
        virtual void operator()(UInt32 , const T& v);
    private:
        ValuePtrArray& Ptrs;
    };
public:
    VectorBase(MemoryHeap* heap, VM& vm)
        : ArrayBase(vm)
        , ValueA(heap)
    {
    }
public:
    virtual void  GetValue(UInt32 ind, Value& v) const ;
    void Append(const ArrayDH<T>& arr)
    {
        if (!CheckFixed())
            return;
        for (UPInt i = 0; i < arr.GetSize(); ++i)
            ValueA.PushBack(arr.At(i));
    }
    template <class I>
    void Sort(SPtr<I>& result, const Value& arg, I& currObj)
    {
        (result);(currObj);
        Value compareFunction;
        SInt32 flags = 0;
        if(arg.IsCallable())
            compareFunction = arg;
        else if (!arg.Convert2Int32(flags))
        {
            VM& vm = GetVM();
            return vm.AS3_VM_ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, vm
                ));
        }
        ArrayDH<T> newSA(GetVM().GetMemoryHeap());
        if (compareFunction.IsNullOrUndefined())
        {
            if ((flags & Instances::fl::Array::SortFlags_Numeric) != 0)
            {
                ArrayDH<NumberIndPair> pairs(GetVM().GetMemoryHeap());
                Value2NumberCollector vc(pairs);
                ForEach(vc);
                Impl::CompareAsNumberInd functor((flags & Instances::fl::Array::SortFlags_Descending) != 0);
                Alg::QuickSortSafe(pairs, functor);
                if ((flags & Instances::fl::Array::SortFlags_UniqueSort) != 0)
                {
                    for (UInt32 i = 1; i < pairs.GetSize(); ++i)
                    {
                        if (functor.Equal(pairs[i - 1], pairs[i]))
                        {
                            result = 0;
                            return;
                        }
                    }
                }
                for (UPInt i = 0; i < pairs.GetSize(); ++i)
                    newSA.PushBack(ValueA[pairs[i].Second]);
            }
            else
            {
                ArrayDH<StringIndPair> pairs(GetVM().GetMemoryHeap());
                Value2StrCollector vc(GetVM(), pairs);
                ForEach(vc);
                Impl::CompareAsStringInd functor (
                    (flags & Instances::fl::Array::SortFlags_Descending) != 0,
                    (flags & Instances::fl::Array::SortFlags_CaseInsensitive) != 0,
                    (flags & Instances::fl::Array::SortFlags_Locale) != 0
                    );
                Alg::QuickSortSafe(pairs, functor);
                if ((flags & Instances::fl::Array::SortFlags_UniqueSort) != 0)
                {
                    for (UInt32 i = 1; i < pairs.GetSize(); ++i)
                    {
                        if (functor.Equal(pairs[i - 1], pairs[i]))
                        {
                            result = 0;
                            return;
                        }
                    }
                }
                for (UPInt i = 0; i < pairs.GetSize(); ++i)
                    newSA.PushBack(ValueA[pairs[i].Second]);
            }
        } else
        {
            ValuePtrArray ptrs(GetVM().GetMemoryHeap());
            ValuePtrCollector vc(ptrs);
            ForEach(vc);
            CompareValuePtr functor(GetVM(), compareFunction);
            Alg::QuickSortSafe(ptrs, functor);
            if ((flags & Instances::fl::Array::SortFlags_UniqueSort) != 0)
            {
                for (UInt32 i = 1; i < ptrs.GetSize(); ++i)
                {
                    if (functor.Equal(ptrs[i - 1], ptrs[i]))
                    {
                        result = 0;
                        return;
                    }
                }
            }
            for (UPInt i = 0; i < ptrs.GetSize(); ++i)
                newSA.PushBack(typename ArrayDH<T>::ValueType(*ptrs[i]));
        }
        if (flags & Instances::fl::Array::SortFlags_ReturnIndexedArray)
        {
            typename I::TraitsType& itr = static_cast<typename I::TraitsType&>(currObj.GetTraits());
            result = itr.MakeInstance(itr);
            result->Append(newSA);
        } else
        {
            ValueA = newSA;
            result = &currObj;
        }
    }
private:
    ArrayDH<T>  ValueA;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits { namespace fl_vec
{
    class Vector_uint;
}}
namespace Instances { namespace fl_vec
{
    class Vector_uint : public Instances::fl::Object
    {
        friend class InstanceTraits::fl_vec::Vector_uint;
    public:
        typedef InstanceTraits::fl_vec::Vector_uint TraitsType;
    protected:
        Vector_uint(InstanceTraits::Traits& t);
    public:
        void Append(const ArrayDH<UInt32>& arr) { V.Append(arr); }
    public:
        void AS3sort(SPtr<Instances::fl_vec::Vector_uint>& result, const Value& comparefn);
    private:
        VectorBase<UInt32> V;
    };
}}
namespace InstanceTraits { namespace fl_vec
{
    class Vector_uint : public fl::Object
    {
    public:
        static Pickable<Instances::fl_vec::Vector_uint> MakeInstance(Vector_uint& t)
        {
            return Pickable<Instances::fl_vec::Vector_uint>(new(t.Alloc()) Instances::fl_vec::Vector_uint(t));
        }
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_vec
{
    Vector_uint::Vector_uint(InstanceTraits::Traits& t)
    : Instances::fl::Object(t)
    , V(t.GetVM().GetMemoryHeap(), t.GetVM())
    {
    }
    void Vector_uint::AS3sort(SPtr<Instances::fl_vec::Vector_uint>& result, const Value& comparefn)
    {
        V.Sort(result, comparefn, *this);
    }
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
int Impl::CompareAsStringInd::Compare(const ASString& a, const ASString& b) const
{
    if (UseLocale)
    {
        if (Desc)
            return b.LocaleCompare_CaseCheck(a, !CaseInsensitive);
        return a.LocaleCompare_CaseCheck(b, !CaseInsensitive);
    }
    int result = 0;
    if (CaseInsensitive)
        result = String::CompareNoCase(a.ToCStr(), b.ToCStr());
    else
        result = SFstrcmp(a.ToCStr(), b.ToCStr());
    if (Desc)
        result = -result;
    return result;
}
ArrayBase::ArrayBase(VM& vm)
: Fixed(false)
, VMRef(vm)
{
}
CheckResult ArrayBase::CheckFixed() const
{
    if (GetFixed())
        GetVM().ThrowRangeError(VM::Error(VM::eVectorFixedError, GetVM() ));
    return !GetFixed();
}
}}}
}   // namespace f4m_1422b6d40

// @f4 0x1422b76c0
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Splice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>   as3_obj_vec_vectorbase.h:833
namespace f4m_1422b76d0 {
// Scaleform GFx AS3: Vector.<String>.splice(), the VectorBase<T>::Splice template body.

namespace Scaleform {

typedef long SInt32;
typedef unsigned long UInt32;
typedef unsigned __int64 UPInt;

template <class C>
class Ptr
{
public:
    C* pObject;
};

namespace Alg {
template <class T>
inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
}

template <class T, int SID, class Policy>
class ArrayDH
{
public:
    UPInt GetSize() const { return Size; }

    T* Data;
    UPInt Size;
    UPInt Capacity;
    void* pHeap;
};

class ArrayDefaultPolicy
{
};

template <class T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
    T* GetPtr() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

namespace GFx {

struct ASStringNode
{
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Object;
class Traits;

class Value
{
public:
    CheckResult Convert2Int32(SInt32& result) const;
    CheckResult Convert2UInt32(UInt32& result) const;
    void Pick(Object* v);
    template <class T>
    void Pick(const Pickable<T>& v) { Pick(v.GetPtr()); }

    unsigned long Flags;
    void* Bonus;
    void* value[2];
};

// stand-in: only what Splice reaches
class VM
{
public:
    enum ErrorID
    {
        eOutOfRangeError = 1125,
        eVectorFixedError = 1126
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        int ID;
        ASString Message;
    };

    // ThrowRangeError is folded into this name in the symbol map
    void ThrowSecurityError(const Error& e);
};

// stand-in: only the fields reached here
class Object
{
public:
    Traits& GetTraits() const { return *pTraits; }

    void* unk00[5];
    Traits* pTraits;                              // +0x28
};

namespace Instances { namespace fl_vec { class Vector_String; } }

namespace InstanceTraits { namespace fl_vec {
class Vector_String
{
public:
    static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
};
} }

namespace Instances {
namespace fl {
class Object : public AS3::Object
{
};
}
namespace fl_vec {
class Vector_String : public fl::Object
{
public:
    typedef InstanceTraits::fl_vec::Vector_String TraitsType;

    TraitsType& GetInstanceTraits() const { return reinterpret_cast<TraitsType&>(GetTraits()); }
};
}
}

// stand-in: only the fields reached here
class ArrayBase
{
public:
    VM& GetVM() const { return VMRef; }

    CheckResult CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* unk00;
    bool Fixed;
    VM& VMRef;
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    UPInt GetSize() const { return ValueA.GetSize(); }

    template <class V>
    void Splice(Value& result, unsigned argc, const Value* const argv, V& currObj);

protected:
    void Insert(UPInt pos, unsigned argc, const Value* argv);
    template <class V>
    void DeleteMultipleAt(UPInt ind, UPInt num, V& v);

public:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
};

// src: PC_PDB_2019 0x1422b76d0
template <>
template <>
void VectorBase<Ptr<ASStringNode> >::Splice<Instances::fl_vec::Vector_String>(Value& result, unsigned argc, const Value* const argv, Instances::fl_vec::Vector_String& currObj)
{
    if (!CheckFixed())
        return;

    SInt32 startIndex = 0;
    if (argc > 0 && !argv[0].Convert2Int32(startIndex))
        return;

    UInt32 deleteCount = 0;
    const UInt32 size = static_cast<UInt32>(GetSize());
    if (startIndex < 0)
        startIndex += size;

    if (argc > 1)
    {
        if (!argv[1].Convert2UInt32(deleteCount))
            return;
        const SInt32 end = startIndex + deleteCount;
        if (end < 0 || static_cast<UInt32>(end) > size)
            return GetVM().ThrowSecurityError(VM::Error(VM::eOutOfRangeError, GetVM()));
    }
    else
        deleteCount = size - startIndex;

    // r is the PDB's stack local (the MakeInstance return slot); vec is its register copy.
    Pickable<Instances::fl_vec::Vector_String> vec(NULL);
    {
        Pickable<Instances::fl_vec::Vector_String> r = InstanceTraits::fl_vec::Vector_String::MakeInstance(currObj.GetInstanceTraits());
        vec = r;
    }
    result.Pick(vec);

    if (startIndex <= static_cast<SInt32>(size) && startIndex >= 0)
    {
        DeleteMultipleAt(startIndex, deleteCount, *vec);

        if (argc > 2)
        {
            startIndex = Alg::Min<SInt32>(static_cast<SInt32>(GetSize()), startIndex);
            Insert(startIndex, argc - 2, argv + 2);
        }
    }
}

} } } // namespace Scaleform::GFx::AS3
}   // namespace f4m_1422b76d0

// @f4 0x1422b7860
// Scaleform::GFx::AS3::VectorBase<double>::Splice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>   as3_obj_vec_vectorbase.h:833
namespace f4m_1422b7870 {
// Scaleform GFx AS3: Vector.<Number>.splice(), the VectorBase<T>::Splice template body.

namespace Scaleform {

typedef long SInt32;
typedef unsigned long UInt32;
typedef unsigned __int64 UPInt;

template <class C>
class Ptr
{
public:
    C* pObject;
};

namespace Alg {
template <class T>
inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
}

template <class T, int SID, class Policy>
class ArrayDH
{
public:
    UPInt GetSize() const { return Size; }

    T* Data;
    UPInt Size;
    UPInt Capacity;
    void* pHeap;
};

class ArrayDefaultPolicy
{
};

template <class T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
    T* GetPtr() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

namespace GFx {

struct ASStringNode
{
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Object;
class Traits;

class Value
{
public:
    CheckResult Convert2Int32(SInt32& result) const;
    CheckResult Convert2UInt32(UInt32& result) const;
    void Pick(Object* v);
    template <class T>
    void Pick(const Pickable<T>& v) { Pick(v.GetPtr()); }

    unsigned long Flags;
    void* Bonus;
    void* value[2];
};

// stand-in: only what Splice reaches
class VM
{
public:
    enum ErrorID
    {
        eOutOfRangeError = 1125,
        eVectorFixedError = 1126
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        int ID;
        ASString Message;
    };

    // ThrowRangeError is folded into this name in the symbol map
    void ThrowSecurityError(const Error& e);
};

// stand-in: only the fields reached here
class Object
{
public:
    Traits& GetTraits() const { return *pTraits; }

    void* unk00[5];
    Traits* pTraits;                              // +0x28
};

namespace Instances { namespace fl_vec { class Vector_double; } }

namespace InstanceTraits { namespace fl_vec {
class Vector_double
{
public:
    static Pickable<Instances::fl_vec::Vector_double> MakeInstance(Vector_double& t);
};
} }

namespace Instances {
namespace fl {
class Object : public AS3::Object
{
};
}
namespace fl_vec {
class Vector_double : public fl::Object
{
public:
    typedef InstanceTraits::fl_vec::Vector_double TraitsType;

    TraitsType& GetInstanceTraits() const { return reinterpret_cast<TraitsType&>(GetTraits()); }
};
}
}

// stand-in: only the fields reached here
class ArrayBase
{
public:
    VM& GetVM() const { return VMRef; }

    CheckResult CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* unk00;
    bool Fixed;
    VM& VMRef;
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    UPInt GetSize() const { return ValueA.GetSize(); }

    template <class V>
    void Splice(Value& result, unsigned argc, const Value* const argv, V& currObj);

protected:
    void Insert(UPInt pos, unsigned argc, const Value* argv);
    template <class V>
    void DeleteMultipleAt(UPInt ind, UPInt num, V& v);

public:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
};

// src: PC_PDB_2019 0x1422b7870
template <>
template <>
void VectorBase<double>::Splice<Instances::fl_vec::Vector_double>(Value& result, unsigned argc, const Value* const argv, Instances::fl_vec::Vector_double& currObj)
{
    if (!CheckFixed())
        return;

    SInt32 startIndex = 0;
    if (argc > 0 && !argv[0].Convert2Int32(startIndex))
        return;

    UInt32 deleteCount = 0;
    const UInt32 size = static_cast<UInt32>(GetSize());
    if (startIndex < 0)
        startIndex += size;

    if (argc > 1)
    {
        if (!argv[1].Convert2UInt32(deleteCount))
            return;
        const SInt32 end = startIndex + deleteCount;
        if (end < 0 || static_cast<UInt32>(end) > size)
            return GetVM().ThrowSecurityError(VM::Error(VM::eOutOfRangeError, GetVM()));
    }
    else
        deleteCount = size - startIndex;

    // r is the PDB's stack local (the MakeInstance return slot); vec is its register copy.
    Pickable<Instances::fl_vec::Vector_double> vec(NULL);
    {
        Pickable<Instances::fl_vec::Vector_double> r = InstanceTraits::fl_vec::Vector_double::MakeInstance(currObj.GetInstanceTraits());
        vec = r;
    }
    result.Pick(vec);

    if (startIndex <= static_cast<SInt32>(size) && startIndex >= 0)
    {
        DeleteMultipleAt(startIndex, deleteCount, *vec);

        if (argc > 2)
        {
            startIndex = Alg::Min<SInt32>(static_cast<SInt32>(GetSize()), startIndex);
            Insert(startIndex, argc - 2, argv + 2);
        }
    }
}

} } } // namespace Scaleform::GFx::AS3
}   // namespace f4m_1422b7870

// @f4 0x1422b7a00
// Scaleform::GFx::AS3::VectorBase<long>::Splice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>   as3_obj_vec_vectorbase.h:833
namespace f4m_1422b7a10 {
// Scaleform GFx AS3: Vector.<int>.splice(), the VectorBase<T>::Splice template body.

namespace Scaleform {

typedef long SInt32;
typedef unsigned long UInt32;
typedef unsigned __int64 UPInt;

template <class C>
class Ptr
{
public:
    C* pObject;
};

namespace Alg {
template <class T>
inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
}

template <class T, int SID, class Policy>
class ArrayDH
{
public:
    UPInt GetSize() const { return Size; }

    T* Data;
    UPInt Size;
    UPInt Capacity;
    void* pHeap;
};

class ArrayDefaultPolicy
{
};

template <class T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
    T* GetPtr() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

namespace GFx {

struct ASStringNode
{
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Object;
class Traits;

class Value
{
public:
    CheckResult Convert2Int32(SInt32& result) const;
    CheckResult Convert2UInt32(UInt32& result) const;
    void Pick(Object* v);
    template <class T>
    void Pick(const Pickable<T>& v) { Pick(v.GetPtr()); }

    unsigned long Flags;
    void* Bonus;
    void* value[2];
};

// stand-in: only what Splice reaches
class VM
{
public:
    enum ErrorID
    {
        eOutOfRangeError = 1125,
        eVectorFixedError = 1126
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        int ID;
        ASString Message;
    };

    // ThrowRangeError is folded into this name in the symbol map
    void ThrowSecurityError(const Error& e);
};

// stand-in: only the fields reached here
class Object
{
public:
    Traits& GetTraits() const { return *pTraits; }

    void* unk00[5];
    Traits* pTraits;                              // +0x28
};

namespace Instances { namespace fl_vec { class Vector_int; } }

namespace InstanceTraits { namespace fl_vec {
class Vector_int
{
public:
    static Pickable<Instances::fl_vec::Vector_int> MakeInstance(Vector_int& t);
};
} }

namespace Instances {
namespace fl {
class Object : public AS3::Object
{
};
}
namespace fl_vec {
class Vector_int : public fl::Object
{
public:
    typedef InstanceTraits::fl_vec::Vector_int TraitsType;

    TraitsType& GetInstanceTraits() const { return reinterpret_cast<TraitsType&>(GetTraits()); }
};
}
}

// stand-in: only the fields reached here
class ArrayBase
{
public:
    VM& GetVM() const { return VMRef; }

    CheckResult CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* unk00;
    bool Fixed;
    VM& VMRef;
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    UPInt GetSize() const { return ValueA.GetSize(); }

    template <class V>
    void Splice(Value& result, unsigned argc, const Value* const argv, V& currObj);

protected:
    void Insert(UPInt pos, unsigned argc, const Value* argv);
    template <class V>
    void DeleteMultipleAt(UPInt ind, UPInt num, V& v);

public:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
};

// src: PC_PDB_2019 0x1422b7a10
template <>
template <>
void VectorBase<SInt32>::Splice<Instances::fl_vec::Vector_int>(Value& result, unsigned argc, const Value* const argv, Instances::fl_vec::Vector_int& currObj)
{
    if (!CheckFixed())
        return;

    SInt32 startIndex = 0;
    if (argc > 0 && !argv[0].Convert2Int32(startIndex))
        return;

    UInt32 deleteCount = 0;
    const UInt32 size = static_cast<UInt32>(GetSize());
    if (startIndex < 0)
        startIndex += size;

    if (argc > 1)
    {
        if (!argv[1].Convert2UInt32(deleteCount))
            return;
        const SInt32 end = startIndex + deleteCount;
        if (end < 0 || static_cast<UInt32>(end) > size)
            return GetVM().ThrowSecurityError(VM::Error(VM::eOutOfRangeError, GetVM()));
    }
    else
        deleteCount = size - startIndex;

    // r is the PDB's stack local (the MakeInstance return slot); vec is its register copy.
    Pickable<Instances::fl_vec::Vector_int> vec(NULL);
    {
        Pickable<Instances::fl_vec::Vector_int> r = InstanceTraits::fl_vec::Vector_int::MakeInstance(currObj.GetInstanceTraits());
        vec = r;
    }
    result.Pick(vec);

    if (startIndex <= static_cast<SInt32>(size) && startIndex >= 0)
    {
        DeleteMultipleAt(startIndex, deleteCount, *vec);

        if (argc > 2)
        {
            startIndex = Alg::Min<SInt32>(static_cast<SInt32>(GetSize()), startIndex);
            Insert(startIndex, argc - 2, argv + 2);
        }
    }
}

} } } // namespace Scaleform::GFx::AS3
}   // namespace f4m_1422b7a10

// @f4 0x1422b7ba0
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Splice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>   as3_obj_vec_vectorbase.h:833
namespace f4m_1422b7bb0 {
// Scaleform GFx AS3: Vector.<Object>.splice(), the VectorBase<T>::Splice template body.

namespace Scaleform {

typedef long SInt32;
typedef unsigned long UInt32;
typedef unsigned __int64 UPInt;

template <class C>
class Ptr
{
public:
    C* pObject;
};

namespace Alg {
template <class T>
inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
}

template <class T, int SID, class Policy>
class ArrayDH
{
public:
    UPInt GetSize() const { return Size; }

    T* Data;
    UPInt Size;
    UPInt Capacity;
    void* pHeap;
};

class ArrayDefaultPolicy
{
};

template <class T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
    T* GetPtr() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

namespace GFx {

struct ASStringNode
{
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Object;
class Traits;

class Value
{
public:
    CheckResult Convert2Int32(SInt32& result) const;
    CheckResult Convert2UInt32(UInt32& result) const;
    void Pick(Object* v);
    template <class T>
    void Pick(const Pickable<T>& v) { Pick(v.GetPtr()); }

    unsigned long Flags;
    void* Bonus;
    void* value[2];
};

// stand-in: only what Splice reaches
class VM
{
public:
    enum ErrorID
    {
        eOutOfRangeError = 1125,
        eVectorFixedError = 1126
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        int ID;
        ASString Message;
    };

    // ThrowRangeError is folded into this name in the symbol map
    void ThrowSecurityError(const Error& e);
};

// stand-in: only the fields reached here
class Object
{
public:
    Traits& GetTraits() const { return *pTraits; }

    void* unk00[5];
    Traits* pTraits;                              // +0x28
};

namespace Instances { namespace fl_vec { class Vector_object; } }

namespace InstanceTraits { namespace fl_vec {
class Vector_object
{
public:
    static Pickable<Instances::fl_vec::Vector_object> MakeInstance(Vector_object& t);
};
} }

namespace Instances {
namespace fl {
class Object : public AS3::Object
{
};
}
namespace fl_vec {
class Vector_object : public fl::Object
{
public:
    typedef InstanceTraits::fl_vec::Vector_object TraitsType;

    TraitsType& GetInstanceTraits() const { return reinterpret_cast<TraitsType&>(GetTraits()); }
};
}
}

// stand-in: only the fields reached here
class ArrayBase
{
public:
    VM& GetVM() const { return VMRef; }

    CheckResult CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* unk00;
    bool Fixed;
    VM& VMRef;
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    UPInt GetSize() const { return ValueA.GetSize(); }

    template <class V>
    void Splice(Value& result, unsigned argc, const Value* const argv, V& currObj);

protected:
    void Insert(UPInt pos, unsigned argc, const Value* argv);
    template <class V>
    void DeleteMultipleAt(UPInt ind, UPInt num, V& v);

public:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
};

// src: PC_PDB_2019 0x1422b7bb0
template <>
template <>
void VectorBase<Value>::Splice<Instances::fl_vec::Vector_object>(Value& result, unsigned argc, const Value* const argv, Instances::fl_vec::Vector_object& currObj)
{
    if (!CheckFixed())
        return;

    SInt32 startIndex = 0;
    if (argc > 0 && !argv[0].Convert2Int32(startIndex))
        return;

    UInt32 deleteCount = 0;
    const UInt32 size = static_cast<UInt32>(GetSize());
    if (startIndex < 0)
        startIndex += size;

    if (argc > 1)
    {
        if (!argv[1].Convert2UInt32(deleteCount))
            return;
        const SInt32 end = startIndex + deleteCount;
        if (end < 0 || static_cast<UInt32>(end) > size)
            return GetVM().ThrowSecurityError(VM::Error(VM::eOutOfRangeError, GetVM()));
    }
    else
        deleteCount = size - startIndex;

    // r is the PDB's stack local (the MakeInstance return slot); vec is its register copy.
    Pickable<Instances::fl_vec::Vector_object> vec(NULL);
    {
        Pickable<Instances::fl_vec::Vector_object> r = InstanceTraits::fl_vec::Vector_object::MakeInstance(currObj.GetInstanceTraits());
        vec = r;
    }
    result.Pick(vec);

    if (startIndex <= static_cast<SInt32>(size) && startIndex >= 0)
    {
        DeleteMultipleAt(startIndex, deleteCount, *vec);

        if (argc > 2)
        {
            startIndex = Alg::Min<SInt32>(static_cast<SInt32>(GetSize()), startIndex);
            Insert(startIndex, argc - 2, argv + 2);
        }
    }
}

} } } // namespace Scaleform::GFx::AS3
}   // namespace f4m_1422b7bb0

// @f4 0x1422b7d40
// Scaleform::GFx::AS3::VectorBase<unsigned long>::Splice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>   as3_obj_vec_vectorbase.h:833
namespace f4m_1422b7d50 {
// Scaleform GFx AS3: Vector.<uint>.splice(), the VectorBase<T>::Splice template body.

namespace Scaleform {

typedef long SInt32;
typedef unsigned long UInt32;
typedef unsigned __int64 UPInt;

template <class C>
class Ptr
{
public:
    C* pObject;
};

namespace Alg {
template <class T>
inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
}

template <class T, int SID, class Policy>
class ArrayDH
{
public:
    UPInt GetSize() const { return Size; }

    T* Data;
    UPInt Size;
    UPInt Capacity;
    void* pHeap;
};

class ArrayDefaultPolicy
{
};

template <class T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
    T* GetPtr() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

namespace GFx {

struct ASStringNode
{
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Object;
class Traits;

class Value
{
public:
    CheckResult Convert2Int32(SInt32& result) const;
    CheckResult Convert2UInt32(UInt32& result) const;
    void Pick(Object* v);
    template <class T>
    void Pick(const Pickable<T>& v) { Pick(v.GetPtr()); }

    unsigned long Flags;
    void* Bonus;
    void* value[2];
};

// stand-in: only what Splice reaches
class VM
{
public:
    enum ErrorID
    {
        eOutOfRangeError = 1125,
        eVectorFixedError = 1126
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        int ID;
        ASString Message;
    };

    // ThrowRangeError is folded into this name in the symbol map
    void ThrowSecurityError(const Error& e);
};

// stand-in: only the fields reached here
class Object
{
public:
    Traits& GetTraits() const { return *pTraits; }

    void* unk00[5];
    Traits* pTraits;                              // +0x28
};

namespace Instances { namespace fl_vec { class Vector_uint; } }

namespace InstanceTraits { namespace fl_vec {
class Vector_uint
{
public:
    static Pickable<Instances::fl_vec::Vector_uint> MakeInstance(Vector_uint& t);
};
} }

namespace Instances {
namespace fl {
class Object : public AS3::Object
{
};
}
namespace fl_vec {
class Vector_uint : public fl::Object
{
public:
    typedef InstanceTraits::fl_vec::Vector_uint TraitsType;

    TraitsType& GetInstanceTraits() const { return reinterpret_cast<TraitsType&>(GetTraits()); }
};
}
}

// stand-in: only the fields reached here
class ArrayBase
{
public:
    VM& GetVM() const { return VMRef; }

    CheckResult CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* unk00;
    bool Fixed;
    VM& VMRef;
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    UPInt GetSize() const { return ValueA.GetSize(); }

    template <class V>
    void Splice(Value& result, unsigned argc, const Value* const argv, V& currObj);

protected:
    void Insert(UPInt pos, unsigned argc, const Value* argv);
    template <class V>
    void DeleteMultipleAt(UPInt ind, UPInt num, V& v);

public:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
};

// src: PC_PDB_2019 0x1422b7d50
template <>
template <>
void VectorBase<UInt32>::Splice<Instances::fl_vec::Vector_uint>(Value& result, unsigned argc, const Value* const argv, Instances::fl_vec::Vector_uint& currObj)
{
    if (!CheckFixed())
        return;

    SInt32 startIndex = 0;
    if (argc > 0 && !argv[0].Convert2Int32(startIndex))
        return;

    UInt32 deleteCount = 0;
    const UInt32 size = static_cast<UInt32>(GetSize());
    if (startIndex < 0)
        startIndex += size;

    if (argc > 1)
    {
        if (!argv[1].Convert2UInt32(deleteCount))
            return;
        const SInt32 end = startIndex + deleteCount;
        if (end < 0 || static_cast<UInt32>(end) > size)
            return GetVM().ThrowSecurityError(VM::Error(VM::eOutOfRangeError, GetVM()));
    }
    else
        deleteCount = size - startIndex;

    // r is the PDB's stack local (the MakeInstance return slot); vec is its register copy.
    Pickable<Instances::fl_vec::Vector_uint> vec(NULL);
    {
        Pickable<Instances::fl_vec::Vector_uint> r = InstanceTraits::fl_vec::Vector_uint::MakeInstance(currObj.GetInstanceTraits());
        vec = r;
    }
    result.Pick(vec);

    if (startIndex <= static_cast<SInt32>(size) && startIndex >= 0)
    {
        DeleteMultipleAt(startIndex, deleteCount, *vec);

        if (argc > 2)
        {
            startIndex = Alg::Min<SInt32>(static_cast<SInt32>(GetSize()), startIndex);
            Insert(startIndex, argc - 2, argv + 2);
        }
    }
}

} } } // namespace Scaleform::GFx::AS3
}   // namespace f4m_1422b7d50

// @f4 0x1422b8050
// Scaleform::Alg::Swap<Scaleform::GFx::ASString,unsigned long>   sf_alg.h:35
namespace f4m_1422b8060 {
namespace Scaleform {
namespace GFx {
class ASStringNode {
public:
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    void ReleaseNode();
    uint64_t unk00, unk08, unk10;
    unsigned RefCount;   // 18
};
class ASString {
public:
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    ASString& operator=(const ASString& src) { AssignNode(src.pNode); return *this; }
    void AssignNode(ASStringNode* pnode) { pnode->AddRef(); pNode->Release(); pNode = pnode; }
    ASStringNode* pNode;
};
}
template <class T1, class T2> struct Pair { T1 First; T2 Second; };
namespace Alg {
template <class T> inline void Swap(T& a, T& b) { T temp(a); a = b; b = temp; }
template <class T1, class T2> void Swap(Pair<T1, T2>& l, Pair<T1, T2>& r);
}
}

using namespace Scaleform;

// src: PC_PDB_2019 0x1422b8060
template <>
void Alg::Swap<GFx::ASString, unsigned long>(Pair<GFx::ASString, unsigned long>& l, Pair<GFx::ASString, unsigned long>& r) {
    Swap(l.First, r.First);
    Swap(l.Second, r.Second);
}
}   // namespace f4m_1422b8060

// @f4 0x1422b85d0
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform   as3_marshalling.h:683
namespace f4m_1422b85e0 {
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
class Vector_String : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x1422b85e0
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_vec::Vector_String>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_vec::Vector_String> from)
{
    to.AS3_Value_AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace f4m_1422b85e0

// @f4 0x1422b8640
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform   as3_marshalling.h:683
namespace f4m_1422b8650 {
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
class Vector_double : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x1422b8650
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_vec::Vector_double>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_vec::Vector_double> from)
{
    to.AS3_Value_AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace f4m_1422b8650

// @f4 0x1422b86b0
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::G   as3_marshalling.h:683
namespace f4m_1422b86c0 {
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
class Vector_int : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x1422b86c0
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_vec::Vector_int>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_vec::Vector_int> from)
{
    to.AS3_Value_AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace f4m_1422b86c0

// @f4 0x1422b8720
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform   as3_marshalling.h:683
namespace f4m_1422b8730 {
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
class Vector_object : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x1422b8730
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_vec::Vector_object>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_vec::Vector_object> from)
{
    to.AS3_Value_AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace f4m_1422b8730

// @f4 0x1422b8a00
// Scaleform::GFx::AS3::UnboxArgV1<long,Scaleform::GFx::ASString const &>::UnboxArgV1<long,Scaleform::GFx::ASString const &>   as3_marshalling.h:2268
namespace f4m_1422b8a10 {
namespace Scaleform {
namespace GFx {

struct ASStringManager;

struct ASStringNode {
    uint64_t qData0;
    ASStringManager* pManager;
    uint64_t qData2;
    uint32_t RefCount;
    uint32_t Reserved;
    uint64_t qData4;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* p) : pNode(p) {
        pNode->AddRef();
    }
    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString() {
        ASStringNode* n = pNode;
        if (--n->RefCount == 0) {
            n->ReleaseNode();
        }
    }
    void AssignNode(ASStringNode* p) {
        p->AddRef();
        pNode->Release();
        pNode = p;
    }
};

struct ASStringManager {
    uint64_t qFields[8];
    ASStringNode EmptyNode;
    ASStringNode NullNode;
};

namespace AS3 {

struct TypeInfo { uint64_t qUnused; };

class CheckResult {
public:
    bool bResult;
};

class Value;

extern "C" {
    void AS3_Value_ReleaseInternal(Value* self);
}

struct ValueUnion {
    union {
        long VInt;
        void* VObj;
    };
    uint64_t Extra;
};

class Value {
private:
    void ReleaseWeakRef();

public:
    uint32_t Flags;
    uint32_t Reserved;
    uint64_t Bonus;
    ValueUnion value;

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

    CheckResult Convert2String(ASString& result) const;

    bool IsNull() const {
        uint32_t k = Flags & 0x1fu;
        return ((k - 12u) <= 3u || k == 10u) && value.VObj == 0;
    }

    void AssignUnsafe(long v) {
        Flags = (Flags & 0xffffffe2u) | 2u;
        ValueUnion vu;
        vu.VInt = v;
        value = vu;
    }
};

struct ObjectTraits {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual bool Coerce(const Value& src, Value& dst);
};

class VM {
public:
    uint64_t qHeader[2];
    struct StringMgrHolder {
        uint64_t qFields[65];
        ASStringManager* pStringManager;
    }* pHolder;
    uint64_t qState[18];
    uint8_t bException;
    uint8_t bPad[7];
    uint64_t qMid[37];
    ObjectTraits* pObjectTraits;

    ASStringManager& GetStringManager() const {
        return *pHolder->pStringManager;
    }
    bool IsException() const { return bException != 0; }
};

namespace Impl {
    void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

template <class T>
class SPtr {
public:
    T* pObject;
    SPtr() : pObject(0) {}
};

class Class { uint64_t qF; };

namespace Instances {
namespace fl {
    class Object { uint64_t qF; };
}
namespace fl_display {
    class DisplayObject { uint64_t qF; };
}
namespace fl_utils {
    class ByteArray { uint64_t qF; };
}
namespace fl_text {
    class TextField { uint64_t qF; };
}
namespace fl_external {
    class ExtensionContext { uint64_t qF; };
}
namespace fl_vec {
    class Vector_object { uint64_t qF; };
}
namespace fl_geom {
    class Matrix { uint64_t qF; };
    class ColorTransform { uint64_t qF; };
}
namespace fl_net {
    class URLRequest { uint64_t qF; };
}
}

template <class A1>
struct DefArgs1 {
    ASString a1;
};

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;
    long res; UnboxResult(VM& v, Value& r) : vm(v), result(r), res(0) {}
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    ASString a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1<A1>& def);
};

// src: PC_PDB_2019 0x1422b8a10
template <class R, class A1>
UnboxArgV1<R, A1>::UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1<A1>& def)
    : UnboxResult<R>(v, r), a1(def.a1) {
    if (argc > 0) {
        if (argv[0].IsNull()) {
            a1.AssignNode(&a1.pNode->pManager->NullNode);
        } else {
            argv[0].Convert2String(a1);
        }
    }
}

template UnboxArgV1<long, const ASString&>::UnboxArgV1(
    VM&, Value&, unsigned int, const Value*, const DefArgs1<const ASString&>&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422b8a10

// @f4 0x1422bada0
// Scaleform::GFx::AS3::ClassTraits::fl_vec::Vector_int::~Vector_int
namespace f4m_1422badb0 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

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
class Traits {
public:
    virtual ~Traits();
    virtual void v1();
    virtual void v2();
    virtual void v3();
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
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
};
namespace InstanceTraits { namespace fl_vec { class Vector_int : public Object {}; } }
namespace ClassTraits { namespace fl_vec {
class __declspec(novtable) Vector_int : public Traits {
public:
    virtual ~Vector_int();
    SPtr<InstanceTraits::fl_vec::Vector_int> pInstanceTraits;   // c8
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422badb0
ClassTraits::fl_vec::Vector_int::~Vector_int() {
}
}   // namespace f4m_1422badb0

// @f4 0x1422bb6a0
// Scaleform::GFx::AS3::VectorBase<long>::CompareValuePtr::operator()   as3_obj_vec_vectorbase.h:256
namespace f4m_1422bb6b0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;

class Value
{
public:
    enum { kInt = 2 };

    Value(long v) throw() : Flags(kInt), Bonus(0), VInt(v) {}

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    long VInt;
    void* pad18;

    void AS3_Value_ReleaseInternal() throw();      // Release
    bool IsWeakRef() const throw() { return (Flags >> 9) & 1; }

    ~Value() throw()
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal();
        }
    }

private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
int CompareFunct(VM& vm, const Value& func, const Value& a, const Value& b);
}

template <class T>
class VectorBase
{
public:
    class CompareValuePtr
    {
    public:
        bool operator()(const T* a, const T* b) const;

        VM& Vm;
        const Value& Func;
    };
};

// src: PC_PDB_2019 0x1422bb6b0
template <>
bool VectorBase<long>::CompareValuePtr::operator()(const long* a, const long* b) const
{
    Value vb(*b);
    Value va(*a);
    return Impl::CompareFunct(Vm, Func, va, vb) < 0;
}

}
}
}
}   // namespace f4m_1422bb6b0

// @f4 0x1422bb8b0
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::CompareValuePtr::operator()   as3_obj_vec_vectorbase.h:256
namespace f4m_1422bb8c0 {
// src: PDB 1.10.155

extern "C" void AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
struct ASStringNode;
namespace AS3 {
class VM;
class Value {
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    uint64_t V1;
    uint64_t V2;

    Value(ASStringNode* p);
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
};
namespace Impl {
int CompareFunct(VM& vm, const Value& funct, const Value& a, const Value& b);
}
template <class T>
class VectorBase {
public:
    class CompareValuePtr {
    public:
        VM* pVM;
        const Value* Func;
        bool Call_1422bb8c0(const T* a, const T* b) const;
    };
};
}
}
}

template <>
bool Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::CompareValuePtr::Call_1422bb8c0(
    const Scaleform::Ptr<Scaleform::GFx::ASStringNode>* a,
    const Scaleform::Ptr<Scaleform::GFx::ASStringNode>* b) const
{
    GFx::ASStringNode* pa = a->pObject;
    VM& vm = *pVM;
    return Impl::CompareFunct(vm, *Func, Value(pa), Value(b->pObject)) < 0;
}
}   // namespace f4m_1422bb8c0

// @f4 0x1422bbb40
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Value2NumberCollector::operator()   as3_obj_vec_vectorbase.cpp:106
namespace f4m_1422bbb50 {
// src: PDB 1.10.155

extern "C" void AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
};
template <class T1, class T2>
struct Pair {
    T1 First;
    T2 Second;
    __forceinline Pair(const T1& f, const T2& s) : First(f), Second(s) {}
};
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void Reserve(const void* pheapAddr, size_t newCapacity);
    __forceinline void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < PolicyCapacity / 2) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > PolicyCapacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void ResizeNoConstruct(size_t newSize) {
        ArrayDataBase<T, Alloc, Policy>::ResizeNoConstruct(pHeap, newSize);
    }
    __forceinline void PushBack(const T& val) {
        ResizeNoConstruct(this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
    __forceinline void PushBack(const T& val) { Data.PushBack(val); }
};
namespace GFx {
struct ASStringNode;
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
private:
    void ReleaseWeakRef();
public:
    
    uint32_t Flags;
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }

    uint32_t unk04;
    void* Bonus;
    uint64_t V1;
    uint64_t V2;

    Value(ASStringNode* p);
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
    CheckResult Convert2Number(double& result) const;
};
template <class T>
class VectorBase {
public:
    class Value2NumberCollector {
    public:
        void* vftable;
        ArrayDH<Pair<double, unsigned long>>* Pairs;
        void Call_1422bbb50(unsigned long ind, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::Value2NumberCollector::Call_1422bbb50(
    unsigned long ind, const Scaleform::Ptr<Scaleform::GFx::ASStringNode>& v)
{
    double num;
    Value val(v.pObject);
    if (val.Convert2Number(num)) {
        Pairs->PushBack(Pair<double, unsigned long>(num, ind));
    }
}
}   // namespace f4m_1422bbb50

// @f4 0x1422bbce0
// Scaleform::GFx::AS3::VectorBase<long>::Value2StrCollector::operator()   as3_obj_vec_vectorbase.cpp:198
namespace f4m_1422bbcf0 {
// src: PDB 1.10.155

extern "C" void AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
class ASString {
public:
    ASStringNode* pNode;
    __forceinline ASString(ASStringNode* p) : pNode(p) {
        ++pNode->RefCount;
    }
    __forceinline ASString(const ASString& o) : pNode(o.pNode) {
        ++pNode->RefCount;
    }
    __forceinline ~ASString() {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
};
struct StringManagerBuiltins {
    uint8_t unk00[0x40];
    ASStringNode EmptyNode;
};
struct StringManager {
    uint8_t unk00[0x208];
    StringManagerBuiltins* pBuiltins;
};
}
template <class T1, class T2>
struct Pair {
    T1 First;
    T2 Second;
    __forceinline Pair(const T1& f, const T2& s) : First(f), Second(s) {}
};
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
    __forceinline void PushBack(const T& val) { Data.PushBack(val); }
};
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
private:
    void ReleaseWeakRef();
public:
    
    uint32_t Flags;
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }

    uint32_t unk04;
    void* Bonus;
    long Val;
    uint8_t unk14[0x0c];

    __forceinline Value(long v) : Flags(2), Bonus(0), Val(v) {}
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
    CheckResult Convert2String(ASString& result) const;
};
class VM {
public:
    uint8_t unk00[0x10];
    StringManager* pStringManager;
    __forceinline ASString CreateEmptyString() const {
        return ASString(&pStringManager->pBuiltins->EmptyNode);
    }
};
template <class T>
class VectorBase {
public:
    class Value2StrCollector {
    public:
        void* vftable;
        VM* pVM;
        ArrayDH<Pair<ASString, unsigned long>>* Pairs;
        void Call_1422bbcf0(unsigned long ind, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<long>::Value2StrCollector::Call_1422bbcf0(
    unsigned long ind, const long& v)
{
    GFx::ASString str(pVM->CreateEmptyString());
    if (!Value(v).Convert2String(str)) {
        return;
    }
    Pairs->PushBack(Pair<GFx::ASString, unsigned long>(str, ind));
}
}   // namespace f4m_1422bbcf0

// @f4 0x1422bbdf0
// Scaleform::GFx::AS3::VectorBase<unsigned long>::Value2StrCollector::operator()   as3_obj_vec_vectorbase.cpp:184
namespace f4m_1422bbe00 {
// src: PDB 1.10.155

extern "C" void AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
class ASString {
public:
    ASStringNode* pNode;
    __forceinline ASString(ASStringNode* p) : pNode(p) {
        ++pNode->RefCount;
    }
    __forceinline ASString(const ASString& o) : pNode(o.pNode) {
        ++pNode->RefCount;
    }
    __forceinline ~ASString() {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
};
struct StringManagerBuiltins {
    uint8_t unk00[0x40];
    ASStringNode EmptyNode;
};
struct StringManager {
    uint8_t unk00[0x208];
    StringManagerBuiltins* pBuiltins;
};
}
template <class T1, class T2>
struct Pair {
    T1 First;
    T2 Second;
    __forceinline Pair(const T1& f, const T2& s) : First(f), Second(s) {}
};
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
    __forceinline void PushBack(const T& val) { Data.PushBack(val); }
};
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
private:
    void ReleaseWeakRef();
public:
    
    uint32_t Flags;
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }

    uint32_t unk04;
    void* Bonus;
    unsigned long Val;
    uint8_t unk14[0x0c];

    __forceinline Value(unsigned long v) : Flags(3), Bonus(0), Val(v) {}
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
    CheckResult Convert2String(ASString& result) const;
};
class VM {
public:
    uint8_t unk00[0x10];
    StringManager* pStringManager;
    __forceinline ASString CreateEmptyString() const {
        return ASString(&pStringManager->pBuiltins->EmptyNode);
    }
};
template <class T>
class VectorBase {
public:
    class Value2StrCollector {
    public:
        void* vftable;
        VM* pVM;
        ArrayDH<Pair<ASString, unsigned long>>* Pairs;
        void Call_1422bbe00(unsigned long ind, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<unsigned long>::Value2StrCollector::Call_1422bbe00(
    unsigned long ind, const unsigned long& v)
{
    GFx::ASString str(pVM->CreateEmptyString());
    if (!Value(v).Convert2String(str)) {
        return;
    }
    Pairs->PushBack(Pair<GFx::ASString, unsigned long>(str, ind));
}
}   // namespace f4m_1422bbe00

// @f4 0x1422bc010
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Value2StrCollector::operator()   as3_obj_vec_vectorbase.cpp:161
namespace f4m_1422bc020 {
// src: PDB 1.10.155

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
class ASString {
public:
    ASStringNode* pNode;
    __forceinline ASString(ASStringNode* p) : pNode(p) {
        ++pNode->RefCount;
    }
    __forceinline ASString(const ASString& o) : pNode(o.pNode) {
        ++pNode->RefCount;
    }
    __forceinline ~ASString() {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
};
}
template <class T1, class T2>
struct Pair {
    T1 First;
    T2 Second;
    __forceinline Pair(const T1& f, const T2& s) : First(f), Second(s) {}
};
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
    __forceinline void PushBack(const T& val) { Data.PushBack(val); }
};
namespace GFx {
namespace AS3 {
template <class T>
class VectorBase {
public:
    class Value2StrCollector {
    public:
        void* vftable;
        void* pVM;
        ArrayDH<Pair<ASString, unsigned long>>* Pairs;
        void Call_1422bc020(unsigned long ind, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::Value2StrCollector::Call_1422bc020(
    unsigned long ind, const Scaleform::Ptr<Scaleform::GFx::ASStringNode>& v)
{
    GFx::ASString str(v.pObject);
    Pairs->PushBack(Pair<GFx::ASString, unsigned long>(str, ind));
}
}   // namespace f4m_1422bc020

// @f4 0x1422bc090
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Value2StrCollector::operator()   as3_obj_vec_vectorbase.cpp:147
namespace f4m_1422bc0a0 {
// src: PDB 1.10.155

namespace Scaleform {
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
class ASString {
public:
    ASStringNode* pNode;
    __forceinline ASString(ASStringNode* p) : pNode(p) {
        ++pNode->RefCount;
    }
    __forceinline ASString(const ASString& o) : pNode(o.pNode) {
        ++pNode->RefCount;
    }
    __forceinline ~ASString() {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
};
struct StringManagerBuiltins {
    uint8_t unk00[0x40];
    ASStringNode EmptyNode;
};
struct StringManager {
    uint8_t unk00[0x208];
    StringManagerBuiltins* pBuiltins;
};
}
template <class T1, class T2>
struct Pair {
    T1 First;
    T2 Second;
    __forceinline Pair(const T1& f, const T2& s) : First(f), Second(s) {}
};
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
    __forceinline void PushBack(const T& val) { Data.PushBack(val); }
};
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
public:
    uint8_t unk00[0x20];
    CheckResult Convert2String(ASString& result) const;
};
class VM {
public:
    uint8_t unk00[0x10];
    StringManager* pStringManager;
    __forceinline ASString CreateEmptyString() const {
        return ASString(&pStringManager->pBuiltins->EmptyNode);
    }
};
template <class T>
class VectorBase {
public:
    class Value2StrCollector {
    public:
        void* vftable;
        VM* pVM;
        ArrayDH<Pair<ASString, unsigned long>>* Pairs;
        void Call_1422bc0a0(unsigned long ind, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Value2StrCollector::Call_1422bc0a0(
    unsigned long ind, const Scaleform::GFx::AS3::Value& v)
{
    GFx::ASString str(pVM->CreateEmptyString());
    if (v.Convert2String(str)) {
        Pairs->PushBack(Pair<GFx::ASString, unsigned long>(str, ind));
    }
}
}   // namespace f4m_1422bc0a0

// @f4 0x1422be290
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3toLocaleString   as3_obj_vec_vector_string.cpp:181
namespace f4m_1422be2a0 {
// src: PC_PDB_2019 0x1422be2a0
// Scaleform AS3 Vector.<String>.toLocaleString: joins the elements with the VM's built-in "," string and stores the
// result in the caller's string.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    uint8_t unk00[0x18];
    int RefCount;
};

class ASString
{
public:
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    void operator=(const ASString& src) { AssignNode(src.pNode); }
    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    ASStringNode* pNode;
};

namespace AS3
{
class ASStringManager
{
public:
    const ASString& GetBuiltin(int index) const { return Builtins[index]; }

    ASString Builtins[15];
};

class VM
{
public:
    ASStringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    ASStringManager* pStringManager;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    uint8_t unk00[0x80];
    VM* pVM;
};

class ArrayBase
{
public:
    ASString ToString(const ASString& sep) const;
};

namespace Instances
{
namespace fl_vec
{
class Vector_String
{
public:
    void AS3toLocaleString(ASString& result);

    VM& GetVM() const { return pTraits->GetVM(); }

    uint8_t unk00[0x28];
    Traits* pTraits;
    uint8_t unk30[0x40 - 0x30];
    ArrayBase V;
};

void Vector_String::AS3toLocaleString(ASString& result)
{
    result = V.ToString(GetVM().GetStringManager().GetBuiltin(14));
}
}
}
}
}
}
}   // namespace f4m_1422be2a0

// @f4 0x1422be2f0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3toLocaleString   as3_obj_vec_vector_double.cpp:181
namespace f4m_1422be300 {
// src: PC_PDB_2019 0x1422be300
// Scaleform AS3 Vector.<double>.toLocaleString: joins the elements with the VM's built-in "," string and stores the
// result in the caller's string.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    uint8_t unk00[0x18];
    int RefCount;
};

class ASString
{
public:
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    void operator=(const ASString& src) { AssignNode(src.pNode); }
    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    ASStringNode* pNode;
};

namespace AS3
{
class ASStringManager
{
public:
    const ASString& GetBuiltin(int index) const { return Builtins[index]; }

    ASString Builtins[15];
};

class VM
{
public:
    ASStringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    ASStringManager* pStringManager;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    uint8_t unk00[0x80];
    VM* pVM;
};

class ArrayBase
{
public:
    ASString ToString(const ASString& sep) const;
};

namespace Instances
{
namespace fl_vec
{
class Vector_double
{
public:
    void AS3toLocaleString(ASString& result);

    VM& GetVM() const { return pTraits->GetVM(); }

    uint8_t unk00[0x28];
    Traits* pTraits;
    uint8_t unk30[0x40 - 0x30];
    ArrayBase V;
};

void Vector_double::AS3toLocaleString(ASString& result)
{
    result = V.ToString(GetVM().GetStringManager().GetBuiltin(14));
}
}
}
}
}
}
}   // namespace f4m_1422be300

// @f4 0x1422be350
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3toLocaleString   as3_obj_vec_vector_int.cpp:181
namespace f4m_1422be360 {
// src: PC_PDB_2019 0x1422be360
// Scaleform AS3 Vector.<int>.toLocaleString: joins the elements with the VM's built-in "," string and stores the
// result in the caller's string.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    uint8_t unk00[0x18];
    int RefCount;
};

class ASString
{
public:
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    void operator=(const ASString& src) { AssignNode(src.pNode); }
    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    ASStringNode* pNode;
};

namespace AS3
{
class ASStringManager
{
public:
    const ASString& GetBuiltin(int index) const { return Builtins[index]; }

    ASString Builtins[15];
};

class VM
{
public:
    ASStringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    ASStringManager* pStringManager;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    uint8_t unk00[0x80];
    VM* pVM;
};

class ArrayBase
{
public:
    ASString ToString(const ASString& sep) const;
};

namespace Instances
{
namespace fl_vec
{
class Vector_int
{
public:
    void AS3toLocaleString(ASString& result);

    VM& GetVM() const { return pTraits->GetVM(); }

    uint8_t unk00[0x28];
    Traits* pTraits;
    uint8_t unk30[0x40 - 0x30];
    ArrayBase V;
};

void Vector_int::AS3toLocaleString(ASString& result)
{
    result = V.ToString(GetVM().GetStringManager().GetBuiltin(14));
}
}
}
}
}
}
}   // namespace f4m_1422be360

// @f4 0x1422be410
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3toLocaleString   as3_obj_vec_vector_uint.cpp:181
namespace f4m_1422be420 {
// src: PC_PDB_2019 0x1422be420
// Scaleform AS3 Vector.<uint>.toLocaleString: joins the elements with the VM's built-in "," string and stores the
// result in the caller's string.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    uint8_t unk00[0x18];
    int RefCount;
};

class ASString
{
public:
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    void operator=(const ASString& src) { AssignNode(src.pNode); }
    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    ASStringNode* pNode;
};

namespace AS3
{
class ASStringManager
{
public:
    const ASString& GetBuiltin(int index) const { return Builtins[index]; }

    ASString Builtins[15];
};

class VM
{
public:
    ASStringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    ASStringManager* pStringManager;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    uint8_t unk00[0x80];
    VM* pVM;
};

class ArrayBase
{
public:
    ASString ToString(const ASString& sep) const;
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
    void AS3toLocaleString(ASString& result);

    VM& GetVM() const { return pTraits->GetVM(); }

    uint8_t unk00[0x28];
    Traits* pTraits;
    uint8_t unk30[0x40 - 0x30];
    ArrayBase V;
};

void Vector_uint::AS3toLocaleString(ASString& result)
{
    result = V.ToString(GetVM().GetStringManager().GetBuiltin(14));
}
}
}
}
}
}
}   // namespace f4m_1422be420

// @f4 0x1422be4d0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3toString   as3_obj_vec_vector_double.cpp:175
namespace f4m_1422be4e0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void ReleaseNode();

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    ~ASString() {
        pNode->Release();
    }

    void AssignNode(ASStringNode* pnode) {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    ASString& operator=(const ASString& src) {
        AssignNode(src.pNode);
        return *this;
    }
};

namespace AS3 {

class StringManager {
public:
    uint8_t pad00[0x70];
    ASString BuiltinComma;
};

class VM {
public:
    uint8_t pad00[0x10];
    StringManager* StringManagerRef;
};

class Traits {
public:
    uint8_t pad00[0x80];
    VM* pVM;
};

class ArrayBase {
public:
    ASString ToString(const ASString& sep) const;
};

template <typename T>
class VectorBase : public ArrayBase {
public:
    uint8_t pad00[0x38];
};

namespace Instances {

namespace fl {

class Object {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x10];
};

} // namespace fl

namespace fl_vec {

class Vector_double : public fl::Object {
public:
    VectorBase<double> V;

    void AS3toString(ASString& result);
};

// src: PC_PDB_2019 0x1422be4e0
void Vector_double::AS3toString(ASString& result) {
    result = V.ToString(pTraits->pVM->StringManagerRef->BuiltinComma);
}

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422be4e0

// @f4 0x1422be590
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3toString   as3_obj_vec_vector_object.cpp:176
namespace f4m_1422be5a0 {
namespace Scaleform { namespace GFx {
class ASStringNode {
public:
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    void ReleaseNode();
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int RefCount;   // 18
};
class ASString {
public:
    ~ASString() { pNode->Release(); }
    void AssignNode(ASStringNode* pnode) {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }
    ASString& operator=(const ASString& src) { AssignNode(src.pNode); return *this; }
    ASStringNode* pNode;
};
namespace AS3 {
enum BuiltinType { AS3Builtin_comma = 14 };
class StringManager {
public:
    const ASString& GetBuiltin(BuiltinType btype) const { return Builtins[btype]; }
    ASString Builtins[15];   // 00
};
class VM {
public:
    StringManager& GetStringManager() const { return *StringManagerRef; }
    uint64_t unk00;
    uint64_t unk08;
    StringManager* StringManagerRef;   // 10
};
class Traits {
public:
    VM& GetVM() const { return *pVM; }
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
    VM* pVM;   // 80
};
class ArrayBase {
public:
    ASString ToString(const ASString& sep) const;
};
class Object {
public:
    virtual ~Object();
    VM& GetVM() const { return GetTraits().GetVM(); }
    Traits& GetTraits() const { return *pTraits; }
    StringManager& GetStringManager() const { return GetVM().GetStringManager(); }
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Traits* pTraits;   // 28
    uint64_t unk30;
    uint64_t unk38;
};
namespace Instances { namespace fl_vec {
class Vector_object : public Object {
public:
    void AS3toString(ASString& result);
    ArrayBase V;   // 40
};
}}
}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3::Instances::fl_vec;

// src: PC_PDB_2019 0x1422be5a0
void Vector_object::AS3toString(ASString& result) {
    result = V.ToString(GetStringManager().GetBuiltin(AS3::AS3Builtin_comma));
}
}   // namespace f4m_1422be5a0

// @f4 0x1422bea70
// Scaleform::GFx::AS3::VectorBase<long>::Append   as3_obj_vec_vectorbase.h:370
namespace f4m_1422bea80 {
// src: PDB 1.10.155

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void Reserve(const void* pheapAddr, size_t newCapacity);
    __forceinline void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < PolicyCapacity / 2) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > PolicyCapacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void ResizeNoConstruct(size_t newSize) {
        ArrayDataBase<T, Alloc, Policy>::ResizeNoConstruct(pHeap, newSize);
    }
    __forceinline void PushBack(const T& val) {
        ResizeNoConstruct(this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void Append_1422bea80(const ArrayDH<long>& other);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<long>::Append_1422bea80(const ArrayDH<long>& other) {
    if (!CheckFixed()) {
        return;
    }
    for (size_t i = 0; i < other.Data.Size; ++i) {
        V.PushBack(other.Data.Data[i]);
    }
}
}   // namespace f4m_1422bea80

// @f4 0x1422beb60
// Scaleform::GFx::AS3::VectorBase<unsigned long>::Append   as3_obj_vec_vectorbase.h:362
namespace f4m_1422beb70 {
// src: PDB 1.10.155

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void Reserve(const void* pheapAddr, size_t newCapacity);
    __forceinline void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < PolicyCapacity / 2) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > PolicyCapacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void ResizeNoConstruct(size_t newSize) {
        ArrayDataBase<T, Alloc, Policy>::ResizeNoConstruct(pHeap, newSize);
    }
    __forceinline void PushBack(const T& val) {
        ResizeNoConstruct(this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void Append_1422beb70(const VectorBase<unsigned long>& other);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<unsigned long>::Append_1422beb70(const VectorBase<unsigned long>& other) {
    if (!CheckFixed()) {
        return;
    }
    for (size_t i = 0; i < static_cast<uint32_t>(other.V.Size); ++i) {
        V.PushBack(other.V.Data[i]);
    }
}
}   // namespace f4m_1422beb70

// @f4 0x1422bec60
// Scaleform::GFx::AS3::VectorBase<unsigned long>::Append   as3_obj_vec_vectorbase.h:370
namespace f4m_1422bec70 {
// src: PC_PDB_2019 0x1422bec70
// Scaleform::GFx::AS3::VectorBase<unsigned long>::Append
namespace Scaleform {

struct ArrayDefaultPolicy {
    uint64_t Capacity;
    uint64_t GetCapacity() const { return Capacity; }
};

template <class T, int SI>
struct AllocatorDH {
    static void Construct(T* p, const T& v) { if (p) *p = v; }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;                 // +0x00
    uint64_t Size;           // +0x08
    SizePolicy Policy;       // +0x10

    uint64_t GetCapacity() const { return Policy.GetCapacity(); }

    void Reserve(const void* heap, uint64_t newCapacity);

    void ResizeNoConstruct(const void* heap, uint64_t newSize) {
        const uint64_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (GetCapacity() >> 1))
                Reserve(heap, newSize);
        } else if (newSize > GetCapacity()) {
            Reserve(heap, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, int SI, class P>
struct ArrayDH : ArrayDataBase<T, AllocatorDH<T, SI>, P> {
    const void* pHeap;       // +0x18

    uint64_t GetSize() const { return this->Size; }
    const T& operator[](uint64_t i) const { return this->Data[i]; }

    void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        AllocatorDH<T, SI>::Construct(this->Data + this->Size - 1, val);
    }
};

namespace GFx {

struct ASStringNode {
    void ReleaseNode();
    uint8_t pad[0x18];
    uint32_t refCount;       // +0x18
};

struct ASString {
    ASStringNode* node;      // +0x00
    ~ASString() {
        ASStringNode* n = node;
        if (--n->refCount == 0)
            n->ReleaseNode();
    }
};

namespace AS3 {

class VM {
public:
    enum ErrorID { SecurityError = 0x466 };

    class Error {
    public:
        Error(ErrorID id, VM& vm);
        uint64_t reserved;   // +0x00
        ASString message;    // +0x08
    };

    void ThrowSecurityError(const Error& e);

    uint64_t reserved0;      // +0x00
    uint8_t sealed;          // +0x08
    uint8_t pad[7];
    VM* self;                // +0x10
};

template <class T>
class VectorBase : public VM {
public:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // +0x18
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

typedef Scaleform::ArrayDH<unsigned long, 2, Scaleform::ArrayDefaultPolicy> ArrT;
typedef Scaleform::GFx::AS3::VectorBase<unsigned long> VecT;

void AS3_VectorBase_Append(VecT* self, const ArrT& arr) {
    if (self->sealed) {
        Scaleform::GFx::AS3::VM* vm = self->self;
        vm->ThrowSecurityError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::SecurityError, *vm));
    }
    if (self->sealed)
        return;
    uint64_t i = 0;
    while (i < arr.GetSize()) {
        self->ValueA.PushBack(arr[i]);
        ++i;
    }
}
}   // namespace f4m_1422bec70

// @f4 0x1422bed50
// Scaleform::GFx::AS3::VectorBase<double>::Append   as3_obj_vec_vectorbase.h:362
namespace f4m_1422bed60 {
// src: PDB 1.10.155

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void Reserve(const void* pheapAddr, size_t newCapacity);
    __forceinline void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < PolicyCapacity / 2) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > PolicyCapacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void ResizeNoConstruct(size_t newSize) {
        ArrayDataBase<T, Alloc, Policy>::ResizeNoConstruct(pHeap, newSize);
    }
    __forceinline void PushBack(const T& val) {
        ResizeNoConstruct(this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void Append_1422bed60(const VectorBase<double>& other);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<double>::Append_1422bed60(const VectorBase<double>& other) {
    if (!CheckFixed()) {
        return;
    }
    for (size_t i = 0; i < static_cast<uint32_t>(other.V.Size); ++i) {
        V.PushBack(other.V.Data[i]);
    }
}
}   // namespace f4m_1422bed60

// @f4 0x1422bee40
// Scaleform::GFx::AS3::VectorBase<double>::Append   as3_obj_vec_vectorbase.h:370
namespace f4m_1422bee50 {
// src: PDB 1.10.155

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void Reserve(const void* pheapAddr, size_t newCapacity);
    __forceinline void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < PolicyCapacity / 2) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > PolicyCapacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void ResizeNoConstruct(size_t newSize) {
        ArrayDataBase<T, Alloc, Policy>::ResizeNoConstruct(pHeap, newSize);
    }
    __forceinline void PushBack(const T& val) {
        ResizeNoConstruct(this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void Append_1422bee50(const ArrayDH<double>& other);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<double>::Append_1422bee50(const ArrayDH<double>& other) {
    if (!CheckFixed()) {
        return;
    }
    for (size_t i = 0; i < other.Data.Size; ++i) {
        V.PushBack(other.Data.Data[i]);
    }
}
}   // namespace f4m_1422bee50

// @f4 0x1422bf000
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Append   as3_obj_vec_vectorbase.h:370
namespace f4m_1422bf010 {
// src: PDB 1.10.155

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(const Ptr<T>& o) {
        if (o.pObject) {
            ++o.pObject->RefCount;
        }
        pObject = o.pObject;
    }
};
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void Append_1422bf010(const ArrayDH<T>& other);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::Append_1422bf010(
    const Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>& other)
{
    if (!CheckFixed()) {
        return;
    }
    for (size_t i = 0; i < other.Data.Size; ++i) {
        V.PushBack(other.Data.Data[i]);
    }
}
}   // namespace f4m_1422bf010

// @f4 0x1422bf0c0
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Append   as3_obj_vec_vectorbase.h:362
namespace f4m_1422bf0d0 {
// src: PDB 1.10.155

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class Value {
private:
    void AddRefWeakRef() const;
public:
    
    uint32_t Flags;
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }

    uint32_t unk04;
    void* Bonus;
    uint64_t V1;
    uint64_t V2;

    void AddRefInternal() const;
    __forceinline Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , V1(other.V1)
        , V2(other.V2)
    {
        if (other.GetKind() > 9) {
            if (other.IsWeakRef()) {
                other.AddRefWeakRef();
            } else {
                other.AddRefInternal();
            }
        }
    }
};
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void Append_1422bf0d0(const VectorBase<Value>& other);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Append_1422bf0d0(const VectorBase<Value>& other) {
    if (!CheckFixed()) {
        return;
    }
    for (size_t i = 0; i < static_cast<uint32_t>(other.V.Size); ++i) {
        V.PushBack(other.V.Data[i]);
    }
}
}   // namespace f4m_1422bf0d0

// @f4 0x1422bf1d0
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Append   as3_obj_vec_vectorbase.h:370
namespace f4m_1422bf1e0 {
// Scaleform::String::InitStruct vftable
extern const void* const DAT_142eaf310[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

        T* pV;
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class MemoryHeap;

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorDH
    {
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }

        MemoryHeap* pHeap;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        void PushBack(const T& val) { Data.PushBack(val); }

        ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> Data;
    };

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class MsgFormat;

    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    class Formatter
    {
    public:
        virtual ~Formatter();
        virtual void vf08();
        virtual void vf10();
        virtual void Convert();

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // stand-in without virtuals: the game's InitStruct vftable (DAT_142eaf310) has no symbol-map
    // name, so the dtor stores it by hand.
    class String
    {
    public:
        class InitStruct
        {
        public:
            ~InitStruct() { vfptr = DAT_142eaf310; }

            const void* const* vfptr;
        };
    };

    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned long val);
        LongFormatter(long val);

        virtual void Convert();
        UPInt Scaleform_LongFormatter_GetSize() const;

        void SetBase(unsigned base) { Base = base; }
        void SetBigLetters(bool v) { BigLetters = v; }
        // returns the formatted text; the out-of-line helper has no symbol-map name
        StringDataPtr Scaleform_LongFormatter_GetResult() const;
        const char* ToCStr() const { return ValueStr; }

        unsigned int Base : 5;
        const bool SignedValue : 1;
        bool IsLongLong : 1;
        const __int64 Value;
        char Buff[29];
    };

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
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

            void Append(const char* str, UPInt len);

            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            struct ThunkInfo;

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eInvalidRadixError = 1003,
                    eInvokeOnIncompatibleObjectError = 1004,
                    eOutOfRangeError = 1125,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
            };

            class Object;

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
                    kNumber = 4
                };
                typedef double Number;

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                    {
                        if (other.IsWeakRef())
                            other.AddRefWeakRef();
                        else
                            other.AddRefInternal();
                    }
                }

                void Assign(const ASString& v);
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void AddRefWeakRef() const;
                void AddRefInternal() const;

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNumber() const { return GetKind() == kNumber; }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                void* Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Object
            {
            public:
                void* unk00[5];
                void* pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_String : public fl::Object
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
                    };
                }
            }

            // stand-in: only the fields reached here
            class ArrayBase
            {
            public:
                virtual void vf00();

                // ThrowRangeError is folded into ThrowSecurityError in the symbol map
                bool CheckFixed() const
                {
                    if (Fixed)
                    {
                        VM& vm = VMRef;
                        vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
                    }
                    return !Fixed;
                }

                bool Fixed;
                VM& VMRef;
            };

            template <class T>
            class VectorBase : public ArrayBase
            {
            public:
                void Append(const ArrayDH<T, 2, ArrayDefaultPolicy>& arr);

                ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
            };

            // src: PC_PDB_2019 0x1422bf1e0
            template <>
            void VectorBase<Value>::Append(const ArrayDH<Value, 2, ArrayDefaultPolicy>& arr)
            {
                if (!CheckFixed())
                    return;
                for (UPInt i = 0; i < arr.GetSize(); ++i)
                    ValueA.PushBack(arr[i]);
            }
        }
    }
}
}   // namespace f4m_1422bf1e0

// @f4 0x1422bf2e0
// Scaleform::GFx::AS3::ArrayBase::Append   as3_obj_vec_vectorbase.cpp:371
namespace f4m_1422bf2f0 {
// src: PC_PDB_2019 0x1422bf2f0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
        };

        // src: PDB 1.10.155 (class, base, the constructor from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        namespace AS3
        {
            class Value;

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck, operator bool)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}
                operator bool() const { return Result; }
                bool operator!() const { return !Result; }

            private:
                bool Result;
            };

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (class, IsParentTypeOf)
                class Traits
                {
                public:
                    bool IsParentTypeOf(const Traits& other) const;
                };
            }

            // src: PDB 1.10.155 (class, the error record, the error identifiers, the throw methods, GetClassTraits); the
            // members are gaps
            class VM
            {
            public:
                // src: PDB 1.10.155 (enumeration, the type check and fixed vector errors)
                enum ErrorID
                {
                    eCheckTypeFailedError = 0x40a,
                    eVectorFixedError = 0x466
                };

                // src: PDB 1.10.155 (class, members ID and Message, the constructor)
                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                // the map names these two calls ThrowSecurityError and ThrowUninitializedError (the PDB: ThrowRangeError and
                // ThrowTypeError); the shared map's names are what the checker binds
                void ThrowSecurityError(const Error& e);
                void ThrowUninitializedError(const Error& e);

                const ClassTraits::Traits& GetClassTraits(const Value& v) const;

            private:
                unsigned char unknown000[0x2d0];
            };

            namespace Impl
            {
                // src: PDB 1.10.155 (class, members Length and ValueA, GetSize, At); the members are gaps
                class SparseArray
                {
                public:
                    unsigned __int64 GetSize() const { return Length; }
                    const Value& At(unsigned __int64 index) const;

                private:
                    unsigned __int64 Length;
                    unsigned char unknown008[0x60];
                };
            }

            // src: PDB 1.10.155 (class template, base, the first three virtual slots, the reference count word)
            template <int Id>
            class RefCountCollector;

            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class Object : public GASRefCountBase
            {
            public:
                unsigned char unknown028[0x18];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };

                    // src: PDB 1.10.155 (class, base, member SA, GetSize, At)
                    class Array : public Object
                    {
                    public:
                        unsigned __int64 GetSize() const { return SA.GetSize(); }
                        const Value& At(unsigned __int64 index) const { return SA.At(index); }

                    private:
                        Impl::SparseArray SA;
                    };
                }
            }

            // src: PDB 1.10.155 (class, members Fixed and VMRef, the virtual slots, the check and append methods)
            class ArrayBase
            {
            public:
                virtual ~ArrayBase();

                VM& GetVM() const { return VMRef; }
                bool GetFixed() const { return Fixed; }

                // Check data type compatibility.
                CheckResult OfCorrectType(const Value& v, const ClassTraits::Traits& tr) const
                {
                    return tr.IsParentTypeOf(GetVM().GetClassTraits(v));
                }

                CheckResult OfCorrectType(const Instances::fl::Array& arr, const ClassTraits::Traits& tr) const;
                CheckResult CheckFixed() const;
                CheckResult CheckCorrectType(const Instances::fl::Array& arr, const ClassTraits::Traits& tr) const;

                virtual unsigned long GetArraySize() const = 0;
                virtual void GetValue(unsigned long, Value&) const = 0;
                virtual void GetValueUnsafe(unsigned long, Value&) const = 0;

                void Append(const Instances::fl::Array& arr, const ClassTraits::Traits& tr);

            protected:
                virtual void PushBackValueUnsafe(const Value& v) = 0;

            private:
                bool Fixed;
                VM& VMRef;
            };

            // src: PC_PDB_2019 0x1422cb150 (function name, parameter names)
            // @f4-second-body 0x1422cb150
            // every element of the array has to be of a type the given class traits are a parent of
            CheckResult ArrayBase::OfCorrectType(const Instances::fl::Array& arr, const ClassTraits::Traits& tr) const
            {
                for (unsigned position = 0; position < arr.GetSize(); ++position)
                {
                    const Value& item = arr.At(position);

                    if (!OfCorrectType(item, tr))
                        return false;
                }

                return true;
            }

            // src: PC_PDB_2019 0x1422c07e0 (function name)
            // @f4-second-body 0x1422c07e0
            // a fixed-length vector cannot grow: the range error is raised and the check fails
            CheckResult ArrayBase::CheckFixed() const
            {
                if (GetFixed())
                    GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));

                return !GetFixed();
            }

            // src: PC_PDB_2019 0x1422c0660 (function name, parameter names)
            // @f4-second-body 0x1422c0660
            // a wrong element type raises the type error and fails the check
            CheckResult ArrayBase::CheckCorrectType(const Instances::fl::Array& arr, const ClassTraits::Traits& tr) const
            {
                bool passed = true;

                if (!OfCorrectType(arr, tr))
                {
                    VM& machine = GetVM();

                    machine.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, machine));

                    passed = false;
                }

                return passed;
            }

            // written after the Scaleform GFx 4.3 source's structure: every element of the array is appended once the vector is
            // not fixed and every element has the right type
            void ArrayBase::Append(const Instances::fl::Array& arr, const ClassTraits::Traits& tr)
            {
                if (!CheckFixed() || !CheckCorrectType(arr, tr))
                    return;

                for (unsigned __int64 position = 0; position < arr.GetSize(); ++position)
                    PushBackValueUnsafe(arr.At(position));
            }
        }
    }
}
}   // namespace f4m_1422bf2f0

// @f4 0x1422bf7c0
// Scaleform::GFx::AS3::ArrayBase::AppendCoerce   as3_obj_vec_vectorbase.cpp:380
namespace f4m_1422bf7d0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace GFx
    {
        class ASStringNode
        {
        public:
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }

            const char* pData;
            void* pManager;
            void* pNextAlloc;
            unsigned RefCount;
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class VM
            {
            public:
                enum ErrorID
                {
                    eCheckTypeFailedError = 1034,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                void ThrowSecurityError(const Error& e);
                void ThrowUninitializedError(const Error& e);
            };

            class Value
            {
            public:
                Value() : Flags(0), Bonus(0) {}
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

                enum KindType
                {
                    kUndefined = 0,
                    kString = 10
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned long Flags;
                void* Bonus;
                void* value[2];
            };

            namespace Impl
            {
                class SparseArray
                {
                public:
                    UPInt GetSize() const { return Length; }
                    const Value& At(UPInt ind) const;

                    UPInt Length;
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    class Object
                    {
                    public:
                        virtual ~Object();

                        void* unk08[7];
                    };

                    class Array : public Object
                    {
                    public:
                        UPInt GetSize() const { return SA.GetSize(); }
                        const Value& At(UPInt ind) const { return SA.At(ind); }

                        Impl::SparseArray SA;
                    };
                }
            }

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    virtual void vf00();
                    virtual void vf08();
                    virtual void vf10();
                    virtual void vf18();
                    virtual void vf20();
                    virtual void vf28();
                    virtual void vf30();
                    virtual void vf38();
                    virtual void vf40();
                    virtual void vf48();
                    virtual void vf50();
                    virtual bool Coerce(const Value& value, Value& result) const;
                };
            }

            class ArrayBase
            {
            public:
                virtual ~ArrayBase();
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual void PushBack(const Value& v);

                VM& GetVM() const { return VMRef; }
                bool CheckFixed() const
                {
                    if (Fixed)
                    {
                        VM& vm = GetVM();
                        vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
                    }
                    return !Fixed;
                }

                void AppendCoerce(const Instances::fl::Array& arr, const ClassTraits::Traits& tr);

                bool Fixed;
                VM& VMRef;
            };

            // src: PC_PDB_2019 0x1422bf7d0
            void ArrayBase::AppendCoerce(const Instances::fl::Array& arr, const ClassTraits::Traits& tr)
            {
                if (!CheckFixed())
                    return;
                const UPInt size = arr.GetSize();
                for (UPInt i = 0; i < size; ++i)
                {
                    Value r;
                    if (!tr.Coerce(arr.At(i), r))
                        return GetVM().ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                    PushBack(r);
                }
            }
        }
    }
}
}   // namespace f4m_1422bf7d0

// @f4 0x1422bfdd0
// Scaleform::GFx::AS3::Classes::fl_vec::Vector_String::Call   as3_obj_vec_vector_string.cpp:482
namespace f4m_1422bfde0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

namespace AS3 {

class Value;
class Object;

namespace ClassTraits {
class Traits;
}

class Traits {
public:
    uint8_t unk00[0x80];
    class VM* pVM;
    uint8_t unk88[0x40];
    void* pInstTraits;
};

class VM {
public:
    enum ErrorID {
        eTypeCoercionFailedError = 0x40a,
        eWrongArgumentCountError = 0x458
    };
    class Error {
    public:
        uint64_t ID;
        ASStringNode* Message;
        Error(ErrorID id, VM& vm);
        ~Error() { Message->Release(); }
    };

    uint8_t unk00[0x210];
    ClassTraits::Traits* pElemTraits;

    Traits& GetValueTraits(const Value& v) const;
    void ThrowUninitializedError(const Error& e);
    void ThrowSecurityError(const Error& e);
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsUndefined() const { return (Flags & 0x1f) == 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k - 12U) <= 3U || k == 10U) && ValLo == 0;
    }

    void Assign(const Value& v);
    void Assign(Object* v);
};

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;
private:
    void ReleaseInternal() const;
public:
    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

class Object : public RefCountBaseGC<328> {
public:
    uint8_t unk24[0x04];
    Traits* pTraits;
};

class ArrayBase {
public:
    bool AppendCoerce(const Value& v, const ClassTraits::Traits& tr);
};

}  // namespace AS3
}  // namespace GFx

template <typename T>
class Pickable {
public:
    T* pV;
    Pickable() {}
    Pickable(T* p) : pV(p) {}
};

}  // namespace Scaleform

struct VecInst_1422bfde0 : public Scaleform::GFx::AS3::Object {
    uint8_t unk30[0x10];
    Scaleform::GFx::AS3::ArrayBase V;
};

struct VecSPtr_1422bfde0 {
    VecInst_1422bfde0* pObject;
    VecSPtr_1422bfde0(VecInst_1422bfde0* p) : pObject(p) {}
    ~VecSPtr_1422bfde0() {
        uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
        if ((raw & 1) == 0) {
            pObject->Release();
        }
    }
};

extern "C" Scaleform::Pickable<VecInst_1422bfde0>* fl_vec_Vector_String_MakeInstance(Scaleform::Pickable<VecInst_1422bfde0>* out, void* instTraits);

struct VecClass_1422bfde0 {
    uint8_t unk00[0x28];
    Scaleform::GFx::AS3::Traits* pTraits;

    void Call(const Scaleform::GFx::AS3::Value& _this, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv);
};

// src: PC_PDB_2019 0x1422bfde0
void VecClass_1422bfde0::Call(const Scaleform::GFx::AS3::Value&, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv) {
    if (argc == 1) {
        const Scaleform::GFx::AS3::Value& arg = argv[0];
        if (arg.IsUndefined() || arg.IsNull()) {
            result.Assign(arg);
        } else {
            if (&pTraits->pVM->GetValueTraits(arg) == pTraits->pInstTraits) {
                result.Assign(arg);
            } else {
                Scaleform::Pickable<VecInst_1422bfde0> pk;
                VecSPtr_1422bfde0 v(fl_vec_Vector_String_MakeInstance(&pk, pTraits->pInstTraits)->pV);
                Scaleform::GFx::AS3::VM* vm = v.pObject->pTraits->pVM;
                const Scaleform::GFx::AS3::ClassTraits::Traits& elemTr = *vm->pElemTraits;
                if (v.pObject->V.AppendCoerce(arg, elemTr)) {
                    result.Assign(v.pObject);
                } else {
                    Scaleform::GFx::AS3::VM* vm2 = pTraits->pVM;
                    vm2->ThrowUninitializedError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eTypeCoercionFailedError, *vm2));
                }
            }
        }
    } else {
        Scaleform::GFx::AS3::VM* vm = pTraits->pVM;
        vm->ThrowSecurityError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eWrongArgumentCountError, *vm));
    }
}
}   // namespace f4m_1422bfde0

// @f4 0x1422bff50
// Scaleform::GFx::AS3::Classes::fl_vec::Vector_double::Call   as3_obj_vec_vector_double.cpp:482
namespace f4m_1422bff60 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

namespace AS3 {

class Value;
class Object;

namespace ClassTraits {
class Traits;
}

class Traits {
public:
    uint8_t unk00[0x80];
    class VM* pVM;
    uint8_t unk88[0x40];
    void* pInstTraits;
};

class VM {
public:
    enum ErrorID {
        eTypeCoercionFailedError = 0x40a,
        eWrongArgumentCountError = 0x458
    };
    class Error {
    public:
        uint64_t ID;
        ASStringNode* Message;
        Error(ErrorID id, VM& vm);
        ~Error() { Message->Release(); }
    };

    uint8_t unk00[0x1f8];
    ClassTraits::Traits* pElemTraits;

    Traits& GetValueTraits(const Value& v) const;
    void ThrowUninitializedError(const Error& e);
    void ThrowSecurityError(const Error& e);
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsUndefined() const { return (Flags & 0x1f) == 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k - 12U) <= 3U || k == 10U) && ValLo == 0;
    }

    void Assign(const Value& v);
    void Assign(Object* v);
};

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;
private:
    void ReleaseInternal() const;
public:
    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

class Object : public RefCountBaseGC<328> {
public:
    uint8_t unk24[0x04];
    Traits* pTraits;
};

class ArrayBase {
public:
    bool AppendCoerce(const Value& v, const ClassTraits::Traits& tr);
};

}  // namespace AS3
}  // namespace GFx

template <typename T>
class Pickable {
public:
    T* pV;
    Pickable() {}
    Pickable(T* p) : pV(p) {}
};

}  // namespace Scaleform

struct VecInst_1422bff60 : public Scaleform::GFx::AS3::Object {
    uint8_t unk30[0x10];
    Scaleform::GFx::AS3::ArrayBase V;
};

struct VecSPtr_1422bff60 {
    VecInst_1422bff60* pObject;
    VecSPtr_1422bff60(VecInst_1422bff60* p) : pObject(p) {}
    ~VecSPtr_1422bff60() {
        uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
        if ((raw & 1) == 0) {
            pObject->Release();
        }
    }
};

extern "C" Scaleform::Pickable<VecInst_1422bff60>* fl_vec_Vector_double_MakeInstance(Scaleform::Pickable<VecInst_1422bff60>* out, void* instTraits);

struct VecClass_1422bff60 {
    uint8_t unk00[0x28];
    Scaleform::GFx::AS3::Traits* pTraits;

    void Call(const Scaleform::GFx::AS3::Value& _this, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv);
};

// src: PC_PDB_2019 0x1422bff60
void VecClass_1422bff60::Call(const Scaleform::GFx::AS3::Value&, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv) {
    if (argc == 1) {
        const Scaleform::GFx::AS3::Value& arg = argv[0];
        if (arg.IsUndefined() || arg.IsNull()) {
            result.Assign(arg);
        } else {
            if (&pTraits->pVM->GetValueTraits(arg) == pTraits->pInstTraits) {
                result.Assign(arg);
            } else {
                Scaleform::Pickable<VecInst_1422bff60> pk;
                VecSPtr_1422bff60 v(fl_vec_Vector_double_MakeInstance(&pk, pTraits->pInstTraits)->pV);
                Scaleform::GFx::AS3::VM* vm = v.pObject->pTraits->pVM;
                const Scaleform::GFx::AS3::ClassTraits::Traits& elemTr = *vm->pElemTraits;
                if (v.pObject->V.AppendCoerce(arg, elemTr)) {
                    result.Assign(v.pObject);
                } else {
                    Scaleform::GFx::AS3::VM* vm2 = pTraits->pVM;
                    vm2->ThrowUninitializedError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eTypeCoercionFailedError, *vm2));
                }
            }
        }
    } else {
        Scaleform::GFx::AS3::VM* vm = pTraits->pVM;
        vm->ThrowSecurityError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eWrongArgumentCountError, *vm));
    }
}
}   // namespace f4m_1422bff60

// @f4 0x1422c00d0
// Scaleform::GFx::AS3::Classes::fl_vec::Vector_int::Call   as3_obj_vec_vector_int.cpp:482
namespace f4m_1422c00e0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

namespace AS3 {

class Value;
class Object;

namespace ClassTraits {
class Traits;
}

class Traits {
public:
    uint8_t unk00[0x80];
    class VM* pVM;
    uint8_t unk88[0x40];
    void* pInstTraits;
};

class VM {
public:
    enum ErrorID {
        eTypeCoercionFailedError = 0x40a,
        eWrongArgumentCountError = 0x458
    };
    class Error {
    public:
        uint64_t ID;
        ASStringNode* Message;
        Error(ErrorID id, VM& vm);
        ~Error() { Message->Release(); }
    };

    uint8_t unk00[0x200];
    ClassTraits::Traits* pElemTraits;

    Traits& GetValueTraits(const Value& v) const;
    void ThrowUninitializedError(const Error& e);
    void ThrowSecurityError(const Error& e);
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsUndefined() const { return (Flags & 0x1f) == 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k - 12U) <= 3U || k == 10U) && ValLo == 0;
    }

    void Assign(const Value& v);
    void Assign(Object* v);
};

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;
private:
    void ReleaseInternal() const;
public:
    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

class Object : public RefCountBaseGC<328> {
public:
    uint8_t unk24[0x04];
    Traits* pTraits;
};

class ArrayBase {
public:
    bool AppendCoerce(const Value& v, const ClassTraits::Traits& tr);
};

}  // namespace AS3
}  // namespace GFx

template <typename T>
class Pickable {
public:
    T* pV;
    Pickable() {}
    Pickable(T* p) : pV(p) {}
};

}  // namespace Scaleform

struct VecInst_1422c00e0 : public Scaleform::GFx::AS3::Object {
    uint8_t unk30[0x10];
    Scaleform::GFx::AS3::ArrayBase V;
};

struct VecSPtr_1422c00e0 {
    VecInst_1422c00e0* pObject;
    VecSPtr_1422c00e0(VecInst_1422c00e0* p) : pObject(p) {}
    ~VecSPtr_1422c00e0() {
        uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
        if ((raw & 1) == 0) {
            pObject->Release();
        }
    }
};

extern "C" Scaleform::Pickable<VecInst_1422c00e0>* fl_vec_Vector_int_MakeInstance(Scaleform::Pickable<VecInst_1422c00e0>* out, void* instTraits);

struct VecClass_1422c00e0 {
    uint8_t unk00[0x28];
    Scaleform::GFx::AS3::Traits* pTraits;

    void Call(const Scaleform::GFx::AS3::Value& _this, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv);
};

// src: PC_PDB_2019 0x1422c00e0
void VecClass_1422c00e0::Call(const Scaleform::GFx::AS3::Value&, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv) {
    if (argc == 1) {
        const Scaleform::GFx::AS3::Value& arg = argv[0];
        if (arg.IsUndefined() || arg.IsNull()) {
            result.Assign(arg);
        } else {
            if (&pTraits->pVM->GetValueTraits(arg) == pTraits->pInstTraits) {
                result.Assign(arg);
            } else {
                Scaleform::Pickable<VecInst_1422c00e0> pk;
                VecSPtr_1422c00e0 v(fl_vec_Vector_int_MakeInstance(&pk, pTraits->pInstTraits)->pV);
                Scaleform::GFx::AS3::VM* vm = v.pObject->pTraits->pVM;
                const Scaleform::GFx::AS3::ClassTraits::Traits& elemTr = *vm->pElemTraits;
                if (v.pObject->V.AppendCoerce(arg, elemTr)) {
                    result.Assign(v.pObject);
                } else {
                    Scaleform::GFx::AS3::VM* vm2 = pTraits->pVM;
                    vm2->ThrowUninitializedError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eTypeCoercionFailedError, *vm2));
                }
            }
        }
    } else {
        Scaleform::GFx::AS3::VM* vm = pTraits->pVM;
        vm->ThrowSecurityError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eWrongArgumentCountError, *vm));
    }
}
}   // namespace f4m_1422c00e0

// @f4 0x1422c0250
// Scaleform::GFx::AS3::Classes::fl_vec::Vector_object::Call   as3_obj_vec_vector_object.cpp:514
namespace f4m_1422c0260 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

namespace AS3 {

class Value;
class Object;

namespace ClassTraits {
class Traits;
}

class Traits {
public:
    uint8_t unk00[0x80];
    class VM* pVM;
    uint8_t unk88[0x40];
    void* pInstTraits;
    ClassTraits::Traits* pElemTraits;
};

class VM {
public:
    enum ErrorID {
        eTypeCoercionFailedError = 0x40a,
        eWrongArgumentCountError = 0x458
    };
    class Error {
    public:
        uint64_t ID;
        ASStringNode* Message;
        Error(ErrorID id, VM& vm);
        ~Error() { Message->Release(); }
    };

    Traits& GetValueTraits(const Value& v) const;
    void ThrowUninitializedError(const Error& e);
    void ThrowSecurityError(const Error& e);
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsUndefined() const { return (Flags & 0x1f) == 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k - 12U) <= 3U || k == 10U) && ValLo == 0;
    }

    void Assign(const Value& v);
    void Assign(Object* v);
};

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;
private:
    void ReleaseInternal() const;
public:
    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

class Object : public RefCountBaseGC<328> {
public:
    uint8_t unk24[0x04];
    Traits* pTraits;
};

class ArrayBase {
public:
    bool AppendCoerce(const Value& v, const ClassTraits::Traits& tr);
};

}  // namespace AS3
}  // namespace GFx

template <typename T>
class Pickable {
public:
    T* pV;
    Pickable() {}
    Pickable(T* p) : pV(p) {}
};

}  // namespace Scaleform

struct VecInst_1422c0260 : public Scaleform::GFx::AS3::Object {
    uint8_t unk30[0x10];
    Scaleform::GFx::AS3::ArrayBase V;
};

struct VecSPtr_1422c0260 {
    VecInst_1422c0260* pObject;
    VecSPtr_1422c0260(VecInst_1422c0260* p) : pObject(p) {}
    ~VecSPtr_1422c0260() {
        uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
        if ((raw & 1) == 0) {
            pObject->Release();
        }
    }
};

extern "C" {
Scaleform::Pickable<VecInst_1422c0260>* fl_vec_Vector_object_MakeInstance(Scaleform::Pickable<VecInst_1422c0260>* out, void* instTraits);
Scaleform::GFx::AS3::Object* AS3_Traits_GetConstructor(Scaleform::GFx::AS3::Traits* tr);
}

struct VecClass_1422c0260 {
    uint8_t unk00[0x28];
    Scaleform::GFx::AS3::Traits* pTraits;

    void Call(const Scaleform::GFx::AS3::Value& _this, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv);
};

// src: PC_PDB_2019 0x1422c0260
void VecClass_1422c0260::Call(const Scaleform::GFx::AS3::Value&, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv) {
    if (argc == 1) {
        const Scaleform::GFx::AS3::Value& arg = argv[0];
        if (arg.IsUndefined() || arg.IsNull()) {
            result.Assign(arg);
        } else {
            if (&pTraits->pVM->GetValueTraits(arg) == pTraits->pInstTraits) {
                result.Assign(arg);
            } else {
                Scaleform::Pickable<VecInst_1422c0260> pk;
                VecSPtr_1422c0260 v(fl_vec_Vector_object_MakeInstance(&pk, pTraits->pInstTraits)->pV);
                const Scaleform::GFx::AS3::ClassTraits::Traits& elemTr = *AS3_Traits_GetConstructor(v.pObject->pTraits)->pTraits->pElemTraits;
                if (v.pObject->V.AppendCoerce(arg, elemTr)) {
                    result.Assign(v.pObject);
                } else {
                    Scaleform::GFx::AS3::VM* vm2 = pTraits->pVM;
                    vm2->ThrowUninitializedError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eTypeCoercionFailedError, *vm2));
                }
            }
        }
    } else {
        Scaleform::GFx::AS3::VM* vm = pTraits->pVM;
        vm->ThrowSecurityError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eWrongArgumentCountError, *vm));
    }
}
}   // namespace f4m_1422c0260

// @f4 0x1422c03e0
// Scaleform::GFx::AS3::Classes::fl_vec::Vector_uint::Call   as3_obj_vec_vector_uint.cpp:482
namespace f4m_1422c03f0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

namespace AS3 {

class Value;
class Object;

namespace ClassTraits {
class Traits;
}

class Traits {
public:
    uint8_t unk00[0x80];
    class VM* pVM;
    uint8_t unk88[0x40];
    void* pInstTraits;
};

class VM {
public:
    enum ErrorID {
        eTypeCoercionFailedError = 0x40a,
        eWrongArgumentCountError = 0x458
    };
    class Error {
    public:
        uint64_t ID;
        ASStringNode* Message;
        Error(ErrorID id, VM& vm);
        ~Error() { Message->Release(); }
    };

    uint8_t unk00[0x208];
    ClassTraits::Traits* pElemTraits;

    Traits& GetValueTraits(const Value& v) const;
    void ThrowUninitializedError(const Error& e);
    void ThrowSecurityError(const Error& e);
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsUndefined() const { return (Flags & 0x1f) == 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k - 12U) <= 3U || k == 10U) && ValLo == 0;
    }

    void Assign(const Value& v);
    void Assign(Object* v);
};

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;
private:
    void ReleaseInternal() const;
public:
    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

class Object : public RefCountBaseGC<328> {
public:
    uint8_t unk24[0x04];
    Traits* pTraits;
};

class ArrayBase {
public:
    bool AppendCoerce(const Value& v, const ClassTraits::Traits& tr);
};

}  // namespace AS3
}  // namespace GFx

template <typename T>
class Pickable {
public:
    T* pV;
    Pickable() {}
    Pickable(T* p) : pV(p) {}
};

}  // namespace Scaleform

struct VecInst_1422c03f0 : public Scaleform::GFx::AS3::Object {
    uint8_t unk30[0x10];
    Scaleform::GFx::AS3::ArrayBase V;
};

struct VecSPtr_1422c03f0 {
    VecInst_1422c03f0* pObject;
    VecSPtr_1422c03f0(VecInst_1422c03f0* p) : pObject(p) {}
    ~VecSPtr_1422c03f0() {
        uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
        if ((raw & 1) == 0) {
            pObject->Release();
        }
    }
};

extern "C" Scaleform::Pickable<VecInst_1422c03f0>* fl_vec_Vector_uint_MakeInstance(Scaleform::Pickable<VecInst_1422c03f0>* out, void* instTraits);

struct VecClass_1422c03f0 {
    uint8_t unk00[0x28];
    Scaleform::GFx::AS3::Traits* pTraits;

    void Call(const Scaleform::GFx::AS3::Value& _this, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv);
};

// src: PC_PDB_2019 0x1422c03f0
void VecClass_1422c03f0::Call(const Scaleform::GFx::AS3::Value&, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv) {
    if (argc == 1) {
        const Scaleform::GFx::AS3::Value& arg = argv[0];
        if (arg.IsUndefined() || arg.IsNull()) {
            result.Assign(arg);
        } else {
            if (&pTraits->pVM->GetValueTraits(arg) == pTraits->pInstTraits) {
                result.Assign(arg);
            } else {
                Scaleform::Pickable<VecInst_1422c03f0> pk;
                VecSPtr_1422c03f0 v(fl_vec_Vector_uint_MakeInstance(&pk, pTraits->pInstTraits)->pV);
                Scaleform::GFx::AS3::VM* vm = v.pObject->pTraits->pVM;
                const Scaleform::GFx::AS3::ClassTraits::Traits& elemTr = *vm->pElemTraits;
                if (v.pObject->V.AppendCoerce(arg, elemTr)) {
                    result.Assign(v.pObject);
                } else {
                    Scaleform::GFx::AS3::VM* vm2 = pTraits->pVM;
                    vm2->ThrowUninitializedError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eTypeCoercionFailedError, *vm2));
                }
            }
        }
    } else {
        Scaleform::GFx::AS3::VM* vm = pTraits->pVM;
        vm->ThrowSecurityError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eWrongArgumentCountError, *vm));
    }
}
}   // namespace f4m_1422c03f0

// @f4 0x1422c0560
// Scaleform::GFx::AS3::ArrayBase::CheckCallable   as3_obj_vec_vectorbase.cpp:284
namespace f4m_1422c0570 {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class Value {
public:
    enum KindType {
        kUndefined,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kThunkFunction,
        kString
    };
    enum {
        kKindMask = 0x1F
    };

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }

    unsigned long Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 1034
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID ID;
        ASString Message;
    };

    void ThrowUninitializedError(const Error& e);
};

class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class ArrayBase {
public:
    virtual ~ArrayBase();

    VM& GetVM() const { return VMRef; }
    CheckResult CheckCallable(const Value& callback) const;

    bool Fixed;
    VM& VMRef;
};

// src: PC_PDB_2019 0x1422c0570
CheckResult ArrayBase::CheckCallable(const Value& callback) const {
    const Value::KindType kind = callback.GetKind();
    if (kind > Value::kNumber && static_cast<unsigned int>(kind - Value::kClassTraits) > 3) {
        return true;
    }
    VM& vm = GetVM();
    vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
    return false;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422c0570

// @f4 0x1422c05d0
// Scaleform::GFx::AS3::ArrayBase::CheckCoerce   as3_obj_vec_vectorbase.cpp:303
namespace f4m_1422c05e0 {
// src: PC_PDB_2019 0x1422c05e0
namespace Scaleform { namespace GFx {
class ASStringNode { public: char nodeState[0x18]; int refs; void ReleaseNode(); void Release() { if (--refs == 0) ReleaseNode(); } };
namespace AS3 {
class Value;
namespace ClassTraits {
class Traits { public:
    struct Methods { void* preceding[11]; bool (*Coerce)(const Traits*,const Value&,Value&); };
    Methods* methods;
};
}
class VM {
public:
    enum ErrorID { CheckTypeFailed = 1034 };
    class Error { public:
        ErrorID id;
        ASStringNode* message;
        Error(ErrorID,VM&);
        ~Error() { message->Release(); }
    };
    void ThrowUninitializedError(const Error&);
};
class CheckResult { bool result; public: CheckResult(bool value) : result(value) {} };
class ArrayBase {
    char arrayState[16];
    VM* vm;
public:
    CheckResult CheckCoerce(const ClassTraits::Traits&,const Value&,Value&) const;
};
CheckResult ArrayBase::CheckCoerce(const ClassTraits::Traits& traits,const Value& input,Value& coerced) const {
    if (!traits.methods->Coerce(&traits,input,coerced)) {
        VM& machine = *vm;
        machine.ThrowUninitializedError(VM::Error(VM::CheckTypeFailed,machine));
        return false;
    }
    return true;
}
} } }
}   // namespace f4m_1422c05e0

// @f4 0x1422c0710
// Scaleform::GFx::AS3::ArrayBase::CheckCorrectType   as3_obj_vec_vectorbase.cpp:246
namespace f4m_1422c0720 {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class Value {
public:
    unsigned long Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace ClassTraits {
class Traits {
public:
    bool IsParentTypeOf(const Traits& other) const;
};
} // namespace ClassTraits

class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 1034
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID ID;
        ASString Message;
    };

    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void ThrowUninitializedError(const Error& e);
};

class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class ArrayBase {
public:
    virtual ~ArrayBase();

    VM& GetVM() const { return VMRef; }
    CheckResult CheckCorrectType(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const;

    bool Fixed;
    VM& VMRef;
};

// src: PC_PDB_2019 0x1422c0720
CheckResult ArrayBase::CheckCorrectType(unsigned int argc, const Value* const argv,
                                        const ClassTraits::Traits& tr) const {
    unsigned int i = 0;
    if (argc != 0) {
        for (; i < argc; ++i) {
            if (!tr.IsParentTypeOf(GetVM().GetClassTraits(argv[i]))) {
                VM& vm = GetVM();
                vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
                return false;
            }
        }
        return true;
    }
    return true;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422c0720

// @f4 0x1422c07d0
// Scaleform::GFx::AS3::ArrayBase::CheckFixed   as3_obj_vec_vectorbase.cpp:238
namespace f4m_1422c07e0 {
// src: PC_PDB_2019 0x1422c07e0
namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char*   pData;
    void*         pManager;
    ASStringNode* pNextAlloc;
    unsigned      RefCount;
};

class ASString
{
public:
    ~ASString()
    {
        pNode->Release();
    }

    ASStringNode* pNode;
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eVectorFixedError = 1126 };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int      ID;
        ASString Message;
    };

    void ThrowSecurityError(const Error& error);
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();

    CheckResult CheckFixed() const;

    bool Fixed;
    VM&  VMRef;
};

CheckResult ArrayBase::CheckFixed() const
{
    if (Fixed)
    {
        VM& vm = VMRef;
        vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
    }
    return !Fixed;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422c07e0

// @f4 0x1422c0a60
// Scaleform::GFx::AS3::Impl::CompareFunct   as3_obj_vec_vectorbase.cpp:51
namespace f4m_1422c0a70 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
class Value;

namespace Impl {
    // src: PC_PDB_2019 0x1422c0a70
    int CompareFunct(VM& vm, const Value& Funct, const Value& a, const Value& b);
}

class CheckResult {
    bool ok;
public:
    CheckResult(bool b = false) : ok(b) {}
    operator bool() const { return ok; }
};

extern "C" void AS3_Value_ReleaseInternal(void* val);
extern "C" bool GFx_NumberUtil_IsNEGATIVE_ZERO(double v);
extern "C" bool GFx_NumberUtil_IsPOSITIVE_ZERO(double v);

class Value {
    friend int Impl::CompareFunct(VM& vm, const Value& Funct, const Value& a, const Value& b);
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();

public:
    enum KindType {
        kNotANumber = 0
    };

    unsigned long Flags;
    uint64_t Bonus;
    struct VU {
        uint64_t v[2];
    } value;

    Value() : Flags(0), Bonus(0) {}

    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & 0x1f);
    }

    bool IsWeakRef() const
    {
        return (Flags >> 9) & 1;
    }

    Value(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        other.AddRef();
    }

    ~Value()
    {
        Release();
    }

    void Release()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }

    void AddRef() const
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

    CheckResult Convert2Number(double& v) const;
    static const Value& GetUndefined();
};

class VM {
    friend int Impl::CompareFunct(VM& vm, const Value& Funct, const Value& a, const Value& b);
    void ExecuteInternalUnsafe(const Value& funct, const Value& target, Value& result, unsigned int argc, const Value* argv, bool isNew);

public:
    char pad_00[0xa8];
    bool HandleException;
};

namespace NumberUtil {
    inline bool IsNEGATIVE_INFINITY(double v)
    {
        return *(const uint64_t*)&v == 0xfff0000000000000ULL;
    }
    inline bool IsPOSITIVE_INFINITY(double v)
    {
        return *(const uint64_t*)&v == 0x7ff0000000000000ULL;
    }
}

namespace Impl {

// src: PC_PDB_2019 0x1422c0a70
int CompareFunct(VM& vm, const Value& Funct, const Value& a, const Value& b)
{
    Value result;
    Value argv[2] = { a, b };
    const Value& target = Value::GetUndefined();
    vm.ExecuteInternalUnsafe(Funct, target, result, 2, argv, false);
    if (!vm.HandleException)
    {
        double n;
        if (result.Convert2Number(n))
        {
            if (NumberUtil::IsNEGATIVE_INFINITY(n))
                return -1;
            if (NumberUtil::IsPOSITIVE_INFINITY(n))
                return 1;
            if (GFx_NumberUtil_IsNEGATIVE_ZERO(n))
                return -1;
            if (GFx_NumberUtil_IsPOSITIVE_ZERO(n))
                return 1;
            if (n != 0.0)
                return n < 0.0 ? -1 : 1;
        }
    }
    return 0;
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422c0a70

// @f4 0x1422c1300
// Scaleform::GFx::AS3::VectorBase<long>::CompareValuePtr::Equal   as3_obj_vec_vectorbase.h:260
namespace f4m_1422c1310 {
// src: PC_PDB_2019 0x1422c1310
//
// Scaleform GFx AS3 vector support: the element comparison that a sorted vector
// uses. CompareValuePtr holds the virtual machine and the ActionScript function
// value that decides the order; Equal compares two elements by handing both,
// boxed as int values, to that function and reporting whether it says "equal".

namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
class Value;

// Drops the strong reference held by a value of a reference-counted type.
void AS3_Value_ReleaseInternal(Value* pvalue);

class Value
{
public:
    // The boxed element kinds this unit needs.
    enum ValueType
    {
        VT_Int    = 2,
        VT_UInt   = 3,
        VT_Number = 4
    };

    explicit Value(long v);
    ~Value();

private:
    void ReleaseWeakRef();

public:
    int      Type;              // 0x00: value type tag in the low five bits
    int      Flags;             // 0x04
    uint64_t Unk08;             // 0x08
    union
    {
        long   Int32Value;      // 0x10
        double NumberValue;
        void*  pData;
    } V;
    uint64_t Unk18;             // 0x18
};

// Boxes an integer as an int value.
inline Value::Value(long v)
{
    Type = VT_Int;
    Unk08 = 0;
    V.Int32Value = v;
}

// Releases whatever the value holds: only the reference-counted types (tags
// above 9) own anything, and bit 9 marks a weak reference on those.
inline Value::~Value()
{
    if ((Type & 0x1f) > 9)
    {
        if ((uint8_t)((uint32_t)Type >> 9) & 1)
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal(this);
    }
}

namespace Impl {

// Compares two values with the given function value: 0 when they are equal.
int CompareFunct(VM& vm, const Value& funct, const Value& first, const Value& second);

}

template<class T>
class VectorBase
{
public:
    struct CompareValuePtr
    {
        VM&           Vm;       // 0x00
        const Value&  Func;     // 0x08

        bool Equal(const T* a, const T* b) const
        {
            return Impl::CompareFunct(Vm, Func, Value(*a), Value(*b)) == 0;
        }
    };
};

template bool VectorBase<long>::CompareValuePtr::Equal(const long* a, const long* b) const;

}}}
}   // namespace f4m_1422c1310

// @f4 0x1422c13b0
// Scaleform::GFx::AS3::VectorBase<unsigned long>::CompareValuePtr::Equal   as3_obj_vec_vectorbase.h:260
namespace f4m_1422c13c0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;

class Value
{
public:
    enum { kUInt = 3 };

    Value(unsigned long v) throw() : Flags(kUInt), Bonus(0), VUInt(v) {}

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    unsigned long VUInt;
    void* pad18;

    void AS3_Value_ReleaseInternal() throw();      // Release
    bool IsWeakRef() const throw() { return (Flags >> 9) & 1; }

    ~Value() throw()
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal();
        }
    }

private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
int CompareFunct(VM& vm, const Value& func, const Value& a, const Value& b);
}

template <class T>
class VectorBase
{
public:
    class CompareValuePtr
    {
    public:
        bool Equal(const T* a, const T* b) const;

        VM& Vm;
        const Value& Func;
    };
};

// src: PC_PDB_2019 0x1422c13c0
template <>
bool VectorBase<unsigned long>::CompareValuePtr::Equal(const unsigned long* a, const unsigned long* b) const
{
    Value vb(*b);
    Value va(*a);
    return Impl::CompareFunct(Vm, Func, va, vb) == 0;
}

}
}
}
}   // namespace f4m_1422c13c0

// @f4 0x1422c1510
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::CompareValuePtr::Equal   as3_obj_vec_vectorbase.h:260
namespace f4m_1422c1520 {
// src: PDB 1.10.155

extern "C" void AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
struct ASStringNode;
namespace AS3 {
class VM;
class Value {
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    uint64_t V1;
    uint64_t V2;

    Value(ASStringNode* p);
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
};
namespace Impl {
int CompareFunct(VM& vm, const Value& funct, const Value& a, const Value& b);
}
template <class T>
class VectorBase {
public:
    class CompareValuePtr {
    public:
        VM* pVM;
        const Value* Func;
        bool Equal_1422c1520(const T* a, const T* b) const;
    };
};
}
}
}

template <>
bool Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::CompareValuePtr::Equal_1422c1520(
    const Scaleform::Ptr<Scaleform::GFx::ASStringNode>* a,
    const Scaleform::Ptr<Scaleform::GFx::ASStringNode>* b) const
{
    GFx::ASStringNode* pa = a->pObject;
    VM& vm = *pVM;
    return Impl::CompareFunct(vm, *Func, Value(pa), Value(b->pObject)) == 0;
}
}   // namespace f4m_1422c1520

// @f4 0x1422c2000
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,5,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1422c2010 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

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

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_String : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_String::*AS3_ThunkFunc0_Method_16)(ASString& result);

// src: PC_PDB_2019 0x1422c2010
template <>
void ThunkFunc0<Instances::fl_vec::Vector_String, 5, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_String* obj = static_cast<Instances::fl_vec::Vector_String*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_16)(args.r);
}
}   // namespace f4m_1422c2010

// @f4 0x1422c2070
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,16,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String> >::Func   as3_marshalling.h:2626
namespace f4m_1422c2080 {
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

namespace Instances { namespace fl_vec { 
class Vector_String : public AS3::Instances::fl::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_String::*AS3_ThunkFunc0_Method_17)(SPtr<Instances::fl_vec::Vector_String>& result);

// src: PC_PDB_2019 0x1422c2080
template <>
void ThunkFunc0<Instances::fl_vec::Vector_String, 16, SPtr<Instances::fl_vec::Vector_String> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_String* obj = static_cast<Instances::fl_vec::Vector_String*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_vec::Vector_String> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_17)(args.r);
}
}   // namespace f4m_1422c2080

// @f4 0x1422c2120
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,17,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1422c2130 {
namespace Scaleform { namespace GFx {

class ASStringManager;

// A shared string node; freed through the manager when its count drops to zero.
class ASStringNode {
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;          // 0x00
    ASStringManager* pManager;  // 0x08
    ASStringNode* pNextAlloc;   // 0x10
    uint32_t RefCount;          // 0x18
    uint32_t HashFlags;         // 0x1c
    uint32_t Size;              // 0x20
};

// Owns the string nodes; the empty string's node is embedded.
class ASStringManager {
public:
    ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

    uint8_t unk00[0x40];
    ASStringNode EmptyStringNode;   // 0x40
};

// A reference-counted string.
class ASString {
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

// The builtin strings and the manager that creates the rest.
class StringManager {
public:
    ASString CreateEmptyString() { return ASString(pStringManager->GetEmptyStringNode()); }

    ASStringNode* Builtins[65];        // 0x000
    ASStringManager* pStringManager;   // 0x208
};

class Object {};

class Value {
public:
    Object* GetObject() const { return value.VObj; }

    void AssignUnsafe(const ASString& v);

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
    virtual ~VM();

    StringManager& GetStringManager() const { return StringManagerRef; }
    bool IsException() const { return HandleException; }

    bool Initialized;                  // 0x08
    bool InDestructor;                 // 0x09
    bool LoadingAbcFile;               // 0x0a
    StringManager& StringManagerRef;   // 0x10
    uint8_t unk18[0xa8 - 0x18];
    bool HandleException;              // 0xa8
};

namespace Instances { namespace fl_vec {
class __multiple_inheritance Vector_String;
} }

} } }

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// The method table entry the thunk calls (Vector.<String> method 17).
extern void (Instances::fl_vec::Vector_String::* const AS3_ThunkFunc0_Method_18)(ASString& result);

namespace Scaleform { namespace GFx { namespace AS3 {

// Holds the string result of a thunked call and stores it in the AS3 result when no exception was thrown.
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& _vm, Value& result) : vm(_vm), Result(result), r(vm.GetStringManager().CreateEmptyString()) {}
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
    (_this->*AS3_ThunkFunc0_Method_18)(args.r);
}

// src: PC_PDB_2019 0x1422c2130
template struct ThunkFunc0<Instances::fl_vec::Vector_String, 17, ASString>;

} } }
}   // namespace f4m_1422c2130

// @f4 0x1422c2190
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,15,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1422c21a0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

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

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_String : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_String::*AS3_ThunkFunc0_Method_19)(ASString& result);

// src: PC_PDB_2019 0x1422c21a0
template <>
void ThunkFunc0<Instances::fl_vec::Vector_String, 15, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_String* obj = static_cast<Instances::fl_vec::Vector_String*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_19)(args.r);
}
}   // namespace f4m_1422c21a0

// @f4 0x1422c2200
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,5,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1422c2210 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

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

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_double : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_double::*AS3_ThunkFunc0_Method_20)(ASString& result);

// src: PC_PDB_2019 0x1422c2210
template <>
void ThunkFunc0<Instances::fl_vec::Vector_double, 5, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_double* obj = static_cast<Instances::fl_vec::Vector_double*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_20)(args.r);
}
}   // namespace f4m_1422c2210

// @f4 0x1422c2270
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,16,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double> >::Func   as3_marshalling.h:2626
namespace f4m_1422c2280 {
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

namespace Instances { namespace fl_vec { 
class Vector_double : public AS3::Instances::fl::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_double::*AS3_ThunkFunc0_Method_21)(SPtr<Instances::fl_vec::Vector_double>& result);

// src: PC_PDB_2019 0x1422c2280
template <>
void ThunkFunc0<Instances::fl_vec::Vector_double, 16, SPtr<Instances::fl_vec::Vector_double> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_double* obj = static_cast<Instances::fl_vec::Vector_double*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_vec::Vector_double> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_21)(args.r);
}
}   // namespace f4m_1422c2280

// @f4 0x1422c2320
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,17,double>::Func   as3_marshalling.h:2626
namespace f4m_1422c2330 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a number through its out-parameter
// and, unless the call raised an exception, stores the number in the result value.

// Scaleform::GFx::NumberUtil::NaN.
double GFx_NumberUtil_NaN();

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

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
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        double VNumber;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
        explicit VU(double v) { VNumber = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    void SetNumber(double v)
    {
        SetKind(kNumber);
        value = VU(v);
    }

    unsigned Flags;
    void* Bonus;
    VU value;
};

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

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Number
{
    UnboxArgV0Number(VM& vm, Value& result) : _vm(vm), Result(result), r(GFx_NumberUtil_NaN()) {}
    ~UnboxArgV0Number()
    {
        if (!_vm.IsException())
            Result.SetNumber(r);
    }

    VM& _vm;
    Value& Result;
    double r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_double : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_double::*AS3_ThunkFunc0_Method_22)(double& result);

// src: PC_PDB_2019 0x1422c2330
template <>
void ThunkFunc0<Instances::fl_vec::Vector_double, 17, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_double* obj = static_cast<Instances::fl_vec::Vector_double*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_22)(args.r);
}
}   // namespace f4m_1422c2330

// @f4 0x1422c2390
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,15,double>::Func   as3_marshalling.h:2626
namespace f4m_1422c23a0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a number through its out-parameter
// and, unless the call raised an exception, stores the number in the result value.

// Scaleform::GFx::NumberUtil::NaN.
double GFx_NumberUtil_NaN();

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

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
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        double VNumber;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
        explicit VU(double v) { VNumber = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    void SetNumber(double v)
    {
        SetKind(kNumber);
        value = VU(v);
    }

    unsigned Flags;
    void* Bonus;
    VU value;
};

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

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Number
{
    UnboxArgV0Number(VM& vm, Value& result) : _vm(vm), Result(result), r(GFx_NumberUtil_NaN()) {}
    ~UnboxArgV0Number()
    {
        if (!_vm.IsException())
            Result.SetNumber(r);
    }

    VM& _vm;
    Value& Result;
    double r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_double : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_double::*AS3_ThunkFunc0_Method_23)(double& result);

// src: PC_PDB_2019 0x1422c23a0
template <>
void ThunkFunc0<Instances::fl_vec::Vector_double, 15, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_double* obj = static_cast<Instances::fl_vec::Vector_double*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_23)(args.r);
}
}   // namespace f4m_1422c23a0

// @f4 0x1422c2400
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,5,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1422c2410 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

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

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_int : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_int::*AS3_ThunkFunc0_Method_24)(ASString& result);

// src: PC_PDB_2019 0x1422c2410
template <>
void ThunkFunc0<Instances::fl_vec::Vector_int, 5, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_int* obj = static_cast<Instances::fl_vec::Vector_int*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_24)(args.r);
}
}   // namespace f4m_1422c2410

// @f4 0x1422c2470
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,16,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int> >::Func   as3_marshalling.h:2626
namespace f4m_1422c2480 {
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

namespace Instances { namespace fl_vec { 
class Vector_int : public AS3::Instances::fl::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_int::*AS3_ThunkFunc0_Method_25)(SPtr<Instances::fl_vec::Vector_int>& result);

// src: PC_PDB_2019 0x1422c2480
template <>
void ThunkFunc0<Instances::fl_vec::Vector_int, 16, SPtr<Instances::fl_vec::Vector_int> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_int* obj = static_cast<Instances::fl_vec::Vector_int*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_vec::Vector_int> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_25)(args.r);
}
}   // namespace f4m_1422c2480

// @f4 0x1422c2520
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,17,long>::Func   as3_marshalling.h:2626
namespace f4m_1422c2530 {
struct VU_1422c2530 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_1422c2530(uint32_t u) : VUInt(u) {}
};

struct Value_1422c2530 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c2530 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe2U) | 2U;
        value = VU_1422c2530(u);
    }
};

struct VM_1422c2530 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_1422c2530 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422c2530 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c2530 AS3_ThunkFunc0_Method_26;

struct UnboxResult_1422c2530 {
    VM_1422c2530* vm;
    Value_1422c2530* result;
    uint32_t val;
    UnboxResult_1422c2530(VM_1422c2530& v, Value_1422c2530& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_1422c2530() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x1422c2530
void AS3_ThunkFunc0_Func_5(
    const void*,
    VM_1422c2530& vm,
    const ThunkInfo_1422c2530& ti,
    Value_1422c2530& result
) {
    UnboxResult_1422c2530 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + AS3_ThunkFunc0_Method_26.adj;
    AS3_ThunkFunc0_Method_26.fn(self, ur.val);
}
}   // namespace f4m_1422c2530

// @f4 0x1422c2590
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,15,long>::Func   as3_marshalling.h:2626
namespace f4m_1422c25a0 {
struct VU_1422c25a0 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_1422c25a0(uint32_t u) : VUInt(u) {}
};

struct Value_1422c25a0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c25a0 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe2U) | 2U;
        value = VU_1422c25a0(u);
    }
};

struct VM_1422c25a0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_1422c25a0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422c25a0 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c25a0 AS3_ThunkFunc0_Method_27;

struct UnboxResult_1422c25a0 {
    VM_1422c25a0* vm;
    Value_1422c25a0* result;
    uint32_t val;
    UnboxResult_1422c25a0(VM_1422c25a0& v, Value_1422c25a0& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_1422c25a0() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x1422c25a0
void AS3_ThunkFunc0_Func_6(
    const void*,
    VM_1422c25a0& vm,
    const ThunkInfo_1422c25a0& ti,
    Value_1422c25a0& result
) {
    UnboxResult_1422c25a0 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + AS3_ThunkFunc0_Method_27.adj;
    AS3_ThunkFunc0_Method_27.fn(self, ur.val);
}
}   // namespace f4m_1422c25a0

// @f4 0x1422c2600
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,5,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1422c2610 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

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

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_object : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_object::*AS3_ThunkFunc0_Method_28)(ASString& result);

// src: PC_PDB_2019 0x1422c2610
template <>
void ThunkFunc0<Instances::fl_vec::Vector_object, 5, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_object* obj = static_cast<Instances::fl_vec::Vector_object*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_28)(args.r);
}
}   // namespace f4m_1422c2610

// @f4 0x1422c2670
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,16,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object> >::Func   as3_marshalling.h:2626
namespace f4m_1422c2680 {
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

namespace Instances { namespace fl_vec { 
class Vector_object : public AS3::Instances::fl::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_object::*AS3_ThunkFunc0_Method_29)(SPtr<Instances::fl_vec::Vector_object>& result);

// src: PC_PDB_2019 0x1422c2680
template <>
void ThunkFunc0<Instances::fl_vec::Vector_object, 16, SPtr<Instances::fl_vec::Vector_object> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_object* obj = static_cast<Instances::fl_vec::Vector_object*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_vec::Vector_object> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_29)(args.r);
}
}   // namespace f4m_1422c2680

// @f4 0x1422c2760
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,5,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1422c2770 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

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

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_uint : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_uint::*AS3_ThunkFunc0_Method_30)(ASString& result);

// src: PC_PDB_2019 0x1422c2770
template <>
void ThunkFunc0<Instances::fl_vec::Vector_uint, 5, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_uint* obj = static_cast<Instances::fl_vec::Vector_uint*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_30)(args.r);
}
}   // namespace f4m_1422c2770

// @f4 0x1422c27d0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,16,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint> >::Func   as3_marshalling.h:2626
namespace f4m_1422c27e0 {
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

namespace Instances { namespace fl_vec { 
class Vector_uint : public AS3::Instances::fl::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_uint::*AS3_ThunkFunc0_Method_31)(SPtr<Instances::fl_vec::Vector_uint>& result);

// src: PC_PDB_2019 0x1422c27e0
template <>
void ThunkFunc0<Instances::fl_vec::Vector_uint, 16, SPtr<Instances::fl_vec::Vector_uint> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_uint* obj = static_cast<Instances::fl_vec::Vector_uint*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_vec::Vector_uint> args(vm, result);
    (obj->*AS3_ThunkFunc0_Method_31)(args.r);
}
}   // namespace f4m_1422c27e0

// @f4 0x1422c2880
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,17,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1422c2890 {
struct VU_1422c2890 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_1422c2890(uint32_t u) : VUInt(u) {}
};

struct Value_1422c2890 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c2890 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_1422c2890(u);
    }
};

struct VM_1422c2890 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_1422c2890 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422c2890 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c2890 AS3_ThunkFunc0_Method_32;

struct UnboxResult_1422c2890 {
    VM_1422c2890* vm;
    Value_1422c2890* result;
    uint32_t val;
    UnboxResult_1422c2890(VM_1422c2890& v, Value_1422c2890& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_1422c2890() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x1422c2890
void AS3_ThunkFunc0_Func_7(
    const void*,
    VM_1422c2890& vm,
    const ThunkInfo_1422c2890& ti,
    Value_1422c2890& result
) {
    UnboxResult_1422c2890 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + AS3_ThunkFunc0_Method_32.adj;
    AS3_ThunkFunc0_Method_32.fn(self, ur.val);
}
}   // namespace f4m_1422c2890

// @f4 0x1422c28f0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,15,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1422c2900 {
struct VU_1422c2900 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_1422c2900(uint32_t u) : VUInt(u) {}
};

struct Value_1422c2900 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c2900 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_1422c2900(u);
    }
};

struct VM_1422c2900 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_1422c2900 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422c2900 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c2900 AS3_ThunkFunc0_Method_33;

struct UnboxResult_1422c2900 {
    VM_1422c2900* vm;
    Value_1422c2900* result;
    uint32_t val;
    UnboxResult_1422c2900(VM_1422c2900& v, Value_1422c2900& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_1422c2900() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x1422c2900
void AS3_ThunkFunc0_Func_8(
    const void*,
    VM_1422c2900& vm,
    const ThunkInfo_1422c2900& ti,
    Value_1422c2900& result
) {
    UnboxResult_1422c2900 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + AS3_ThunkFunc0_Method_33.adj;
    AS3_ThunkFunc0_Method_33.fn(self, ur.val);
}
}   // namespace f4m_1422c2900

// @f4 0x1422c2960
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,6,Scaleform::GFx::ASString,Scaleform::GFx::ASString const &>::Func   as3_marshalling.h:2636
namespace f4m_1422c2970 {
struct ASStringNode_1422c2970;
struct ASString_1422c2970;
struct AS3Value_1422c2970;

extern "C" {
ASStringNode_1422c2970* GFx_ASStringManager_CreateConstStringNode(void* mgr, const char* s, size_t len, uint32_t flags);
void GFx_ASStringNode_ReleaseNode(ASStringNode_1422c2970* node);
struct CheckResult_1422c2970 { bool ok; };
CheckResult_1422c2970* AS3_Value_Convert2String(const AS3Value_1422c2970* self, CheckResult_1422c2970* out, ASString_1422c2970& res);
void AS3_Value_AssignUnsafe_2(AS3Value_1422c2970* self, const ASString_1422c2970& s);
extern uint8_t DAT_142c5aa80;
}

struct ASStringManager_1422c2970 {
    uint8_t unk00[0x40];
    uint8_t emptyNode[0x28];
    uint8_t nullNode[0x28];
};

struct ASStringNode_1422c2970 {
    uint8_t unk00[0x08];
    ASStringManager_1422c2970* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

struct ASString_1422c2970 {
    ASStringNode_1422c2970* pNode;

    ASString_1422c2970(ASStringNode_1422c2970* n) : pNode(n) {
        pNode->AddRef();
    }
    ASString_1422c2970(const ASString_1422c2970& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString_1422c2970() {
        pNode->Release();
    }
    void AssignNode(ASStringNode_1422c2970* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct AS3Value_1422c2970 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
};

struct StringManagerHolder_1422c2970 {
    uint8_t unk00[0x208];
    ASStringManager_1422c2970* mgr;
};

struct VM_1422c2970 {
    uint8_t unk00[0x10];
    StringManagerHolder_1422c2970* holder;
    uint8_t unk18[0x90];
    bool ExceptionThrown;

    ASStringManager_1422c2970* GetStringManager() const { return holder->mgr; }
};

struct ThunkInfo_1422c2970 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422c2970 {
    void (*fn)(void*, ASString_1422c2970&, const ASString_1422c2970&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c2970 AS3_ThunkFunc1_Method;

struct UnboxArgV0_1422c2970 {
    VM_1422c2970* vm;
    AS3Value_1422c2970* result;
    ASString_1422c2970 arg;

    UnboxArgV0_1422c2970(VM_1422c2970& v, AS3Value_1422c2970& r)
        : vm(&v), result(&r), arg(reinterpret_cast<ASStringNode_1422c2970*>(vm->holder->mgr->emptyNode)) {}
    ~UnboxArgV0_1422c2970() {
        if (!vm->ExceptionThrown) {
            AS3_Value_AssignUnsafe_2(result, arg);
        }
    }
};

struct UnboxArgV1_1422c2970 : public UnboxArgV0_1422c2970 {
    ASString_1422c2970 v1;

    UnboxArgV1_1422c2970(VM_1422c2970& vm, AS3Value_1422c2970& r, uint32_t argc, const AS3Value_1422c2970* argv, const ASString_1422c2970& def)
        : UnboxArgV0_1422c2970(vm, r), v1(def) {
        if (argc > 0) {
            if (argv[0].IsNull()) {
                ASStringNode_1422c2970* nn = reinterpret_cast<ASStringNode_1422c2970*>(v1.pNode->pManager->nullNode);
                v1.AssignNode(nn);
            } else {
                CheckResult_1422c2970 cr;
                AS3_Value_Convert2String(&argv[0], &cr, v1);
            }
        }
    }
};

struct ASStringDef_1422c2970 {
    ASStringNode_1422c2970* pNode;

    explicit ASStringDef_1422c2970(ASStringNode_1422c2970* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    ~ASStringDef_1422c2970() {
        pNode->Release();
    }
};

// src: PC_PDB_2019 0x1422c2970
void AS3_ThunkFunc1_Func(
    const void*,
    VM_1422c2970& vm,
    const ThunkInfo_1422c2970& ti,
    AS3Value_1422c2970& result,
    uint32_t argc,
    const AS3Value_1422c2970* argv
) {
    void* obj = ti.obj;
    ASStringManager_1422c2970* sm = vm.GetStringManager();
    ASStringDef_1422c2970 defStr(GFx_ASStringManager_CreateConstStringNode(sm, reinterpret_cast<const char*>(&DAT_142c5aa80), 1, 0));
    UnboxArgV1_1422c2970 args(vm, result, argc, argv, *reinterpret_cast<const ASString_1422c2970*>(&defStr));
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method.adj;
        AS3_ThunkFunc1_Method.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_1422c2970

// @f4 0x1422c2ac0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,19,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>,Scaleform::GFx::AS3::Value con   as3_marshalling.h:2636
namespace f4m_1422c2ad0 {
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

struct Obj_1422c2ad0 : public RefCountBaseGC<328> {};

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
extern "C" void AS3_Value_AssignUnsafe(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c2ad0* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422c2ad0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c2ad0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c2ad0 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c2ad0>&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c2ad0 AS3_ThunkFunc1_Method_2;

static inline void AssignSPtr_1422c2ad0(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c2ad0> p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef_1422c2ad0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}

static inline const Scaleform::GFx::AS3::Value& PassRef_1422c2ad0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c2ad0 {
    VM_1422c2ad0* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c2ad0> arg;

    UnboxArgV0_1422c2ad0(VM_1422c2ad0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c2ad0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c2ad0(r, arg);
        }
    }
};

struct UnboxArgV1_1422c2ad0 : public UnboxArgV0_1422c2ad0 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1_1422c2ad0(VM_1422c2ad0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0_1422c2ad0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422c2ad0
void AS3_ThunkFunc1_Func_2(
    const void*,
    VM_1422c2ad0& vm,
    const ThunkInfo_1422c2ad0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value defVal(PassRef_1422c2ad0(GetDef_1422c2ad0()));
    UnboxArgV1_1422c2ad0 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_2.adj;
        AS3_ThunkFunc1_Method_2.fn(self, args.arg, *args.v1);
    }
}
}   // namespace f4m_1422c2ad0

// @f4 0x1422c2ca0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,6,Scaleform::GFx::ASString,Scaleform::GFx::ASString const &>::Func   as3_marshalling.h:2636
namespace f4m_1422c2cb0 {
struct ASStringNode_1422c2cb0;
struct ASString_1422c2cb0;
struct AS3Value_1422c2cb0;

extern "C" {
ASStringNode_1422c2cb0* GFx_ASStringManager_CreateConstStringNode(void* mgr, const char* s, size_t len, uint32_t flags);
void GFx_ASStringNode_ReleaseNode(ASStringNode_1422c2cb0* node);
struct CheckResult_1422c2cb0 { bool ok; };
CheckResult_1422c2cb0* AS3_Value_Convert2String(const AS3Value_1422c2cb0* self, CheckResult_1422c2cb0* out, ASString_1422c2cb0& res);
void AS3_Value_AssignUnsafe_2(AS3Value_1422c2cb0* self, const ASString_1422c2cb0& s);
extern uint8_t DAT_142c5aa80;
}

struct ASStringManager_1422c2cb0 {
    uint8_t unk00[0x40];
    uint8_t emptyNode[0x28];
    uint8_t nullNode[0x28];
};

struct ASStringNode_1422c2cb0 {
    uint8_t unk00[0x08];
    ASStringManager_1422c2cb0* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

struct ASString_1422c2cb0 {
    ASStringNode_1422c2cb0* pNode;

    ASString_1422c2cb0(ASStringNode_1422c2cb0* n) : pNode(n) {
        pNode->AddRef();
    }
    ASString_1422c2cb0(const ASString_1422c2cb0& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString_1422c2cb0() {
        pNode->Release();
    }
    void AssignNode(ASStringNode_1422c2cb0* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct AS3Value_1422c2cb0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
};

struct StringManagerHolder_1422c2cb0 {
    uint8_t unk00[0x208];
    ASStringManager_1422c2cb0* mgr;
};

struct VM_1422c2cb0 {
    uint8_t unk00[0x10];
    StringManagerHolder_1422c2cb0* holder;
    uint8_t unk18[0x90];
    bool ExceptionThrown;

    ASStringManager_1422c2cb0* GetStringManager() const { return holder->mgr; }
};

struct ThunkInfo_1422c2cb0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422c2cb0 {
    void (*fn)(void*, ASString_1422c2cb0&, const ASString_1422c2cb0&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c2cb0 AS3_ThunkFunc1_Method_3;

struct UnboxArgV0_1422c2cb0 {
    VM_1422c2cb0* vm;
    AS3Value_1422c2cb0* result;
    ASString_1422c2cb0 arg;

    UnboxArgV0_1422c2cb0(VM_1422c2cb0& v, AS3Value_1422c2cb0& r)
        : vm(&v), result(&r), arg(reinterpret_cast<ASStringNode_1422c2cb0*>(vm->holder->mgr->emptyNode)) {}
    ~UnboxArgV0_1422c2cb0() {
        if (!vm->ExceptionThrown) {
            AS3_Value_AssignUnsafe_2(result, arg);
        }
    }
};

struct UnboxArgV1_1422c2cb0 : public UnboxArgV0_1422c2cb0 {
    ASString_1422c2cb0 v1;

    UnboxArgV1_1422c2cb0(VM_1422c2cb0& vm, AS3Value_1422c2cb0& r, uint32_t argc, const AS3Value_1422c2cb0* argv, const ASString_1422c2cb0& def)
        : UnboxArgV0_1422c2cb0(vm, r), v1(def) {
        if (argc > 0) {
            if (argv[0].IsNull()) {
                ASStringNode_1422c2cb0* nn = reinterpret_cast<ASStringNode_1422c2cb0*>(v1.pNode->pManager->nullNode);
                v1.AssignNode(nn);
            } else {
                CheckResult_1422c2cb0 cr;
                AS3_Value_Convert2String(&argv[0], &cr, v1);
            }
        }
    }
};

struct ASStringDef_1422c2cb0 {
    ASStringNode_1422c2cb0* pNode;

    explicit ASStringDef_1422c2cb0(ASStringNode_1422c2cb0* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    ~ASStringDef_1422c2cb0() {
        pNode->Release();
    }
};

// src: PC_PDB_2019 0x1422c2cb0
void AS3_ThunkFunc1_Func_3(
    const void*,
    VM_1422c2cb0& vm,
    const ThunkInfo_1422c2cb0& ti,
    AS3Value_1422c2cb0& result,
    uint32_t argc,
    const AS3Value_1422c2cb0* argv
) {
    void* obj = ti.obj;
    ASStringManager_1422c2cb0* sm = vm.GetStringManager();
    ASStringDef_1422c2cb0 defStr(GFx_ASStringManager_CreateConstStringNode(sm, reinterpret_cast<const char*>(&DAT_142c5aa80), 1, 0));
    UnboxArgV1_1422c2cb0 args(vm, result, argc, argv, *reinterpret_cast<const ASString_1422c2cb0*>(&defStr));
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_3.adj;
        AS3_ThunkFunc1_Method_3.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_1422c2cb0

// @f4 0x1422c2e00
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,19,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>,Scaleform::GFx::AS3::Value con   as3_marshalling.h:2636
namespace f4m_1422c2e10 {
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

struct Obj_1422c2e10 : public RefCountBaseGC<328> {};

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
extern "C" void AS3_Value_AssignUnsafe(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c2e10* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422c2e10 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c2e10 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c2e10 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c2e10>&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c2e10 AS3_ThunkFunc1_Method_4;

static inline void AssignSPtr_1422c2e10(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c2e10> p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef_1422c2e10() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}

static inline const Scaleform::GFx::AS3::Value& PassRef_1422c2e10(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c2e10 {
    VM_1422c2e10* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c2e10> arg;

    UnboxArgV0_1422c2e10(VM_1422c2e10& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c2e10() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c2e10(r, arg);
        }
    }
};

struct UnboxArgV1_1422c2e10 : public UnboxArgV0_1422c2e10 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1_1422c2e10(VM_1422c2e10& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0_1422c2e10(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422c2e10
void AS3_ThunkFunc1_Func_4(
    const void*,
    VM_1422c2e10& vm,
    const ThunkInfo_1422c2e10& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value defVal(PassRef_1422c2e10(GetDef_1422c2e10()));
    UnboxArgV1_1422c2e10 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_4.adj;
        AS3_ThunkFunc1_Method_4.fn(self, args.arg, *args.v1);
    }
}
}   // namespace f4m_1422c2e10

// @f4 0x1422c2fe0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,6,Scaleform::GFx::ASString,Scaleform::GFx::ASString const &>::Func   as3_marshalling.h:2636
namespace f4m_1422c2ff0 {
struct ASStringNode_1422c2ff0;
struct ASString_1422c2ff0;
struct AS3Value_1422c2ff0;

extern "C" {
ASStringNode_1422c2ff0* GFx_ASStringManager_CreateConstStringNode(void* mgr, const char* s, size_t len, uint32_t flags);
void GFx_ASStringNode_ReleaseNode(ASStringNode_1422c2ff0* node);
struct CheckResult_1422c2ff0 { bool ok; };
CheckResult_1422c2ff0* AS3_Value_Convert2String(const AS3Value_1422c2ff0* self, CheckResult_1422c2ff0* out, ASString_1422c2ff0& res);
void AS3_Value_AssignUnsafe_2(AS3Value_1422c2ff0* self, const ASString_1422c2ff0& s);
extern uint8_t DAT_142c5aa80;
}

struct ASStringManager_1422c2ff0 {
    uint8_t unk00[0x40];
    uint8_t emptyNode[0x28];
    uint8_t nullNode[0x28];
};

struct ASStringNode_1422c2ff0 {
    uint8_t unk00[0x08];
    ASStringManager_1422c2ff0* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

struct ASString_1422c2ff0 {
    ASStringNode_1422c2ff0* pNode;

    ASString_1422c2ff0(ASStringNode_1422c2ff0* n) : pNode(n) {
        pNode->AddRef();
    }
    ASString_1422c2ff0(const ASString_1422c2ff0& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString_1422c2ff0() {
        pNode->Release();
    }
    void AssignNode(ASStringNode_1422c2ff0* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct AS3Value_1422c2ff0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
};

struct StringManagerHolder_1422c2ff0 {
    uint8_t unk00[0x208];
    ASStringManager_1422c2ff0* mgr;
};

struct VM_1422c2ff0 {
    uint8_t unk00[0x10];
    StringManagerHolder_1422c2ff0* holder;
    uint8_t unk18[0x90];
    bool ExceptionThrown;

    ASStringManager_1422c2ff0* GetStringManager() const { return holder->mgr; }
};

struct ThunkInfo_1422c2ff0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422c2ff0 {
    void (*fn)(void*, ASString_1422c2ff0&, const ASString_1422c2ff0&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c2ff0 AS3_ThunkFunc1_Method_5;

struct UnboxArgV0_1422c2ff0 {
    VM_1422c2ff0* vm;
    AS3Value_1422c2ff0* result;
    ASString_1422c2ff0 arg;

    UnboxArgV0_1422c2ff0(VM_1422c2ff0& v, AS3Value_1422c2ff0& r)
        : vm(&v), result(&r), arg(reinterpret_cast<ASStringNode_1422c2ff0*>(vm->holder->mgr->emptyNode)) {}
    ~UnboxArgV0_1422c2ff0() {
        if (!vm->ExceptionThrown) {
            AS3_Value_AssignUnsafe_2(result, arg);
        }
    }
};

struct UnboxArgV1_1422c2ff0 : public UnboxArgV0_1422c2ff0 {
    ASString_1422c2ff0 v1;

    UnboxArgV1_1422c2ff0(VM_1422c2ff0& vm, AS3Value_1422c2ff0& r, uint32_t argc, const AS3Value_1422c2ff0* argv, const ASString_1422c2ff0& def)
        : UnboxArgV0_1422c2ff0(vm, r), v1(def) {
        if (argc > 0) {
            if (argv[0].IsNull()) {
                ASStringNode_1422c2ff0* nn = reinterpret_cast<ASStringNode_1422c2ff0*>(v1.pNode->pManager->nullNode);
                v1.AssignNode(nn);
            } else {
                CheckResult_1422c2ff0 cr;
                AS3_Value_Convert2String(&argv[0], &cr, v1);
            }
        }
    }
};

struct ASStringDef_1422c2ff0 {
    ASStringNode_1422c2ff0* pNode;

    explicit ASStringDef_1422c2ff0(ASStringNode_1422c2ff0* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    ~ASStringDef_1422c2ff0() {
        pNode->Release();
    }
};

// src: PC_PDB_2019 0x1422c2ff0
void AS3_ThunkFunc1_Func_5(
    const void*,
    VM_1422c2ff0& vm,
    const ThunkInfo_1422c2ff0& ti,
    AS3Value_1422c2ff0& result,
    uint32_t argc,
    const AS3Value_1422c2ff0* argv
) {
    void* obj = ti.obj;
    ASStringManager_1422c2ff0* sm = vm.GetStringManager();
    ASStringDef_1422c2ff0 defStr(GFx_ASStringManager_CreateConstStringNode(sm, reinterpret_cast<const char*>(&DAT_142c5aa80), 1, 0));
    UnboxArgV1_1422c2ff0 args(vm, result, argc, argv, *reinterpret_cast<const ASString_1422c2ff0*>(&defStr));
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_5.adj;
        AS3_ThunkFunc1_Method_5.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_1422c2ff0

// @f4 0x1422c3140
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,19,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>,Scaleform::GFx::AS3::Value const &>:   as3_marshalling.h:2636
namespace f4m_1422c3150 {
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

struct Obj_1422c3150 : public RefCountBaseGC<328> {};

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
extern "C" void AS3_Value_AssignUnsafe(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c3150* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422c3150 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c3150 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c3150 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c3150>&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c3150 AS3_ThunkFunc1_Method_6;

static inline void AssignSPtr_1422c3150(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c3150> p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef_1422c3150() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}

static inline const Scaleform::GFx::AS3::Value& PassRef_1422c3150(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c3150 {
    VM_1422c3150* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c3150> arg;

    UnboxArgV0_1422c3150(VM_1422c3150& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c3150() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c3150(r, arg);
        }
    }
};

struct UnboxArgV1_1422c3150 : public UnboxArgV0_1422c3150 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1_1422c3150(VM_1422c3150& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0_1422c3150(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422c3150
void AS3_ThunkFunc1_Func_6(
    const void*,
    VM_1422c3150& vm,
    const ThunkInfo_1422c3150& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value defVal(PassRef_1422c3150(GetDef_1422c3150()));
    UnboxArgV1_1422c3150 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_6.adj;
        AS3_ThunkFunc1_Method_6.fn(self, args.arg, *args.v1);
    }
}
}   // namespace f4m_1422c3150

// @f4 0x1422c3320
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,6,Scaleform::GFx::ASString,Scaleform::GFx::ASString const &>::Func   as3_marshalling.h:2636
namespace f4m_1422c3330 {
struct ASStringNode_1422c3330;
struct ASString_1422c3330;
struct AS3Value_1422c3330;

extern "C" {
ASStringNode_1422c3330* GFx_ASStringManager_CreateConstStringNode(void* mgr, const char* s, size_t len, uint32_t flags);
void GFx_ASStringNode_ReleaseNode(ASStringNode_1422c3330* node);
struct CheckResult_1422c3330 { bool ok; };
CheckResult_1422c3330* AS3_Value_Convert2String(const AS3Value_1422c3330* self, CheckResult_1422c3330* out, ASString_1422c3330& res);
void AS3_Value_AssignUnsafe_2(AS3Value_1422c3330* self, const ASString_1422c3330& s);
extern uint8_t DAT_142c5aa80;
}

struct ASStringManager_1422c3330 {
    uint8_t unk00[0x40];
    uint8_t emptyNode[0x28];
    uint8_t nullNode[0x28];
};

struct ASStringNode_1422c3330 {
    uint8_t unk00[0x08];
    ASStringManager_1422c3330* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

struct ASString_1422c3330 {
    ASStringNode_1422c3330* pNode;

    ASString_1422c3330(ASStringNode_1422c3330* n) : pNode(n) {
        pNode->AddRef();
    }
    ASString_1422c3330(const ASString_1422c3330& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString_1422c3330() {
        pNode->Release();
    }
    void AssignNode(ASStringNode_1422c3330* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct AS3Value_1422c3330 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
};

struct StringManagerHolder_1422c3330 {
    uint8_t unk00[0x208];
    ASStringManager_1422c3330* mgr;
};

struct VM_1422c3330 {
    uint8_t unk00[0x10];
    StringManagerHolder_1422c3330* holder;
    uint8_t unk18[0x90];
    bool ExceptionThrown;

    ASStringManager_1422c3330* GetStringManager() const { return holder->mgr; }
};

struct ThunkInfo_1422c3330 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422c3330 {
    void (*fn)(void*, ASString_1422c3330&, const ASString_1422c3330&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c3330 AS3_ThunkFunc1_Method_7;

struct UnboxArgV0_1422c3330 {
    VM_1422c3330* vm;
    AS3Value_1422c3330* result;
    ASString_1422c3330 arg;

    UnboxArgV0_1422c3330(VM_1422c3330& v, AS3Value_1422c3330& r)
        : vm(&v), result(&r), arg(reinterpret_cast<ASStringNode_1422c3330*>(vm->holder->mgr->emptyNode)) {}
    ~UnboxArgV0_1422c3330() {
        if (!vm->ExceptionThrown) {
            AS3_Value_AssignUnsafe_2(result, arg);
        }
    }
};

struct UnboxArgV1_1422c3330 : public UnboxArgV0_1422c3330 {
    ASString_1422c3330 v1;

    UnboxArgV1_1422c3330(VM_1422c3330& vm, AS3Value_1422c3330& r, uint32_t argc, const AS3Value_1422c3330* argv, const ASString_1422c3330& def)
        : UnboxArgV0_1422c3330(vm, r), v1(def) {
        if (argc > 0) {
            if (argv[0].IsNull()) {
                ASStringNode_1422c3330* nn = reinterpret_cast<ASStringNode_1422c3330*>(v1.pNode->pManager->nullNode);
                v1.AssignNode(nn);
            } else {
                CheckResult_1422c3330 cr;
                AS3_Value_Convert2String(&argv[0], &cr, v1);
            }
        }
    }
};

struct ASStringDef_1422c3330 {
    ASStringNode_1422c3330* pNode;

    explicit ASStringDef_1422c3330(ASStringNode_1422c3330* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    ~ASStringDef_1422c3330() {
        pNode->Release();
    }
};

// src: PC_PDB_2019 0x1422c3330
void AS3_ThunkFunc1_Func_7(
    const void*,
    VM_1422c3330& vm,
    const ThunkInfo_1422c3330& ti,
    AS3Value_1422c3330& result,
    uint32_t argc,
    const AS3Value_1422c3330* argv
) {
    void* obj = ti.obj;
    ASStringManager_1422c3330* sm = vm.GetStringManager();
    ASStringDef_1422c3330 defStr(GFx_ASStringManager_CreateConstStringNode(sm, reinterpret_cast<const char*>(&DAT_142c5aa80), 1, 0));
    UnboxArgV1_1422c3330 args(vm, result, argc, argv, *reinterpret_cast<const ASString_1422c3330*>(&defStr));
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_7.adj;
        AS3_ThunkFunc1_Method_7.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_1422c3330

// @f4 0x1422c3480
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,19,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>,Scaleform::GFx::AS3::Value con   as3_marshalling.h:2636
namespace f4m_1422c3490 {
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

struct Obj_1422c3490 : public RefCountBaseGC<328> {};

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
extern "C" void AS3_Value_AssignUnsafe(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c3490* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422c3490 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c3490 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c3490 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c3490>&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c3490 AS3_ThunkFunc1_Method_8;

static inline void AssignSPtr_1422c3490(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c3490> p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef_1422c3490() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}

static inline const Scaleform::GFx::AS3::Value& PassRef_1422c3490(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c3490 {
    VM_1422c3490* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c3490> arg;

    UnboxArgV0_1422c3490(VM_1422c3490& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c3490() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c3490(r, arg);
        }
    }
};

struct UnboxArgV1_1422c3490 : public UnboxArgV0_1422c3490 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1_1422c3490(VM_1422c3490& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0_1422c3490(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422c3490
void AS3_ThunkFunc1_Func_8(
    const void*,
    VM_1422c3490& vm,
    const ThunkInfo_1422c3490& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value defVal(PassRef_1422c3490(GetDef_1422c3490()));
    UnboxArgV1_1422c3490 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_8.adj;
        AS3_ThunkFunc1_Method_8.fn(self, args.arg, *args.v1);
    }
}
}   // namespace f4m_1422c3490

// @f4 0x1422c3660
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,6,Scaleform::GFx::ASString,Scaleform::GFx::ASString const &>::Func   as3_marshalling.h:2636
namespace f4m_1422c3670 {
struct ASStringNode_1422c3670;
struct ASString_1422c3670;
struct AS3Value_1422c3670;

extern "C" {
ASStringNode_1422c3670* GFx_ASStringManager_CreateConstStringNode(void* mgr, const char* s, size_t len, uint32_t flags);
void GFx_ASStringNode_ReleaseNode(ASStringNode_1422c3670* node);
struct CheckResult_1422c3670 { bool ok; };
CheckResult_1422c3670* AS3_Value_Convert2String(const AS3Value_1422c3670* self, CheckResult_1422c3670* out, ASString_1422c3670& res);
void AS3_Value_AssignUnsafe_2(AS3Value_1422c3670* self, const ASString_1422c3670& s);
extern uint8_t DAT_142c5aa80;
}

struct ASStringManager_1422c3670 {
    uint8_t unk00[0x40];
    uint8_t emptyNode[0x28];
    uint8_t nullNode[0x28];
};

struct ASStringNode_1422c3670 {
    uint8_t unk00[0x08];
    ASStringManager_1422c3670* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

struct ASString_1422c3670 {
    ASStringNode_1422c3670* pNode;

    ASString_1422c3670(ASStringNode_1422c3670* n) : pNode(n) {
        pNode->AddRef();
    }
    ASString_1422c3670(const ASString_1422c3670& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString_1422c3670() {
        pNode->Release();
    }
    void AssignNode(ASStringNode_1422c3670* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct AS3Value_1422c3670 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
};

struct StringManagerHolder_1422c3670 {
    uint8_t unk00[0x208];
    ASStringManager_1422c3670* mgr;
};

struct VM_1422c3670 {
    uint8_t unk00[0x10];
    StringManagerHolder_1422c3670* holder;
    uint8_t unk18[0x90];
    bool ExceptionThrown;

    ASStringManager_1422c3670* GetStringManager() const { return holder->mgr; }
};

struct ThunkInfo_1422c3670 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422c3670 {
    void (*fn)(void*, ASString_1422c3670&, const ASString_1422c3670&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c3670 AS3_ThunkFunc1_Method_9;

struct UnboxArgV0_1422c3670 {
    VM_1422c3670* vm;
    AS3Value_1422c3670* result;
    ASString_1422c3670 arg;

    UnboxArgV0_1422c3670(VM_1422c3670& v, AS3Value_1422c3670& r)
        : vm(&v), result(&r), arg(reinterpret_cast<ASStringNode_1422c3670*>(vm->holder->mgr->emptyNode)) {}
    ~UnboxArgV0_1422c3670() {
        if (!vm->ExceptionThrown) {
            AS3_Value_AssignUnsafe_2(result, arg);
        }
    }
};

struct UnboxArgV1_1422c3670 : public UnboxArgV0_1422c3670 {
    ASString_1422c3670 v1;

    UnboxArgV1_1422c3670(VM_1422c3670& vm, AS3Value_1422c3670& r, uint32_t argc, const AS3Value_1422c3670* argv, const ASString_1422c3670& def)
        : UnboxArgV0_1422c3670(vm, r), v1(def) {
        if (argc > 0) {
            if (argv[0].IsNull()) {
                ASStringNode_1422c3670* nn = reinterpret_cast<ASStringNode_1422c3670*>(v1.pNode->pManager->nullNode);
                v1.AssignNode(nn);
            } else {
                CheckResult_1422c3670 cr;
                AS3_Value_Convert2String(&argv[0], &cr, v1);
            }
        }
    }
};

struct ASStringDef_1422c3670 {
    ASStringNode_1422c3670* pNode;

    explicit ASStringDef_1422c3670(ASStringNode_1422c3670* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    ~ASStringDef_1422c3670() {
        pNode->Release();
    }
};

// src: PC_PDB_2019 0x1422c3670
void AS3_ThunkFunc1_Func_9(
    const void*,
    VM_1422c3670& vm,
    const ThunkInfo_1422c3670& ti,
    AS3Value_1422c3670& result,
    uint32_t argc,
    const AS3Value_1422c3670* argv
) {
    void* obj = ti.obj;
    ASStringManager_1422c3670* sm = vm.GetStringManager();
    ASStringDef_1422c3670 defStr(GFx_ASStringManager_CreateConstStringNode(sm, reinterpret_cast<const char*>(&DAT_142c5aa80), 1, 0));
    UnboxArgV1_1422c3670 args(vm, result, argc, argv, *reinterpret_cast<const ASString_1422c3670*>(&defStr));
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_9.adj;
        AS3_ThunkFunc1_Method_9.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_1422c3670

// @f4 0x1422c37c0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,19,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>,Scaleform::GFx::AS3::Value const &   as3_marshalling.h:2636
namespace f4m_1422c37d0 {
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

struct Obj_1422c37d0 : public RefCountBaseGC<328> {};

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
extern "C" void AS3_Value_AssignUnsafe(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c37d0* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422c37d0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c37d0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c37d0 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c37d0>&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c37d0 AS3_ThunkFunc1_Method_10;

static inline void AssignSPtr_1422c37d0(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c37d0> p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef_1422c37d0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}

static inline const Scaleform::GFx::AS3::Value& PassRef_1422c37d0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c37d0 {
    VM_1422c37d0* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c37d0> arg;

    UnboxArgV0_1422c37d0(VM_1422c37d0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c37d0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c37d0(r, arg);
        }
    }
};

struct UnboxArgV1_1422c37d0 : public UnboxArgV0_1422c37d0 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1_1422c37d0(VM_1422c37d0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0_1422c37d0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422c37d0
void AS3_ThunkFunc1_Func_10(
    const void*,
    VM_1422c37d0& vm,
    const ThunkInfo_1422c37d0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value defVal(PassRef_1422c37d0(GetDef_1422c37d0()));
    UnboxArgV1_1422c37d0 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_10.adj;
        AS3_ThunkFunc1_Method_10.fn(self, args.arg, *args.v1);
    }
}
}   // namespace f4m_1422c37d0

// @f4 0x1422c39a0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,7,bool,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::Func   as3_marshalling.h:2653
namespace f4m_1422c39b0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct VU_1422c39b0 {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    VU_1422c39b0() {}
    explicit VU_1422c39b0(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c39b0 value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetRet(bool v) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = VU_1422c39b0(v);
    }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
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

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422c39b0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c39b0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c39b0 {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c39b0 AS3_ThunkFunc2_Method;

static inline Scaleform::GFx::AS3::Value GetDef1_1422c39b0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c39b0() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c39b0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c39b0 {
    VM_1422c39b0* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0_1422c39b0(VM_1422c39b0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0_1422c39b0() {
        if (!vm->ExceptionThrown) {
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2_1422c39b0 : public UnboxArgV0_1422c39b0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c39b0(VM_1422c39b0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c39b0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c39b0 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c39b0(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c39b0
void AS3_ThunkFunc2_Func(
    const void*,
    VM_1422c39b0& vm,
    const ThunkInfo_1422c39b0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c39b0 defs(PassRef_1422c39b0(GetDef1_1422c39b0()), PassRef_1422c39b0(GetDef2_1422c39b0()));
    UnboxArgV2_1422c39b0 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc2_Method.adj;
        AS3_ThunkFunc2_Method.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c39b0

// @f4 0x1422c3e00
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,9,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>,Scaleform::GFx::AS3::Value cons   as3_marshalling.h:2653
namespace f4m_1422c3e10 {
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

struct Obj_1422c3e10 : public RefCountBaseGC<328> {};

struct VU_1422c3e10 {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c3e10 value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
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
extern "C" void AS3_Value_AssignUnsafe(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c3e10* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422c3e10 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c3e10 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c3e10 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c3e10>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c3e10 AS3_ThunkFunc2_Method_2;

static inline void AssignSPtr_1422c3e10(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c3e10> p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1_1422c3e10() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c3e10() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c3e10(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c3e10 {
    VM_1422c3e10* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c3e10> arg;

    UnboxArgV0_1422c3e10(VM_1422c3e10& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c3e10() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c3e10(r, arg);
        }
    }
};

struct UnboxArgV2_1422c3e10 : public UnboxArgV0_1422c3e10 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c3e10(VM_1422c3e10& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c3e10(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c3e10 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c3e10(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c3e10
void AS3_ThunkFunc2_Func_2(
    const void*,
    VM_1422c3e10& vm,
    const ThunkInfo_1422c3e10& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c3e10 defs(PassRef_1422c3e10(GetDef1_1422c3e10()), PassRef_1422c3e10(GetDef2_1422c3e10()));
    UnboxArgV2_1422c3e10 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc2_Method_2.adj;
        AS3_ThunkFunc2_Method_2.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c3e10

// @f4 0x1422c4110
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,21,long,Scaleform::GFx::ASString const &,long>::Func   as3_marshalling.h:2653
namespace f4m_1422c4120 {
struct ASStringNode_1422c4120;
extern void GFx_ASStringNode_ReleaseNode(ASStringNode_1422c4120* node);
struct CheckResult_1422c4120 { bool result; };
struct Value_1422c4120;
struct ASString_1422c4120;
extern CheckResult_1422c4120* AS3_Value_Convert2Int32(const Value_1422c4120* val, CheckResult_1422c4120* cr, int32_t& out);
extern CheckResult_1422c4120* AS3_Value_Convert2String(const Value_1422c4120* val, CheckResult_1422c4120* cr, ASString_1422c4120& out);

struct ASStringManager_1422c4120;
struct ASStringNode_1422c4120 {
    uint64_t unk00;
    ASStringManager_1422c4120* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_1422c4120 {
    uint8_t unk00[0x40];
    ASStringNode_1422c4120 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_1422c4120 nullNode;
};

struct ASString_1422c4120 {
    ASStringNode_1422c4120* pNode;

    __forceinline ASString_1422c4120(ASStringNode_1422c4120* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    __forceinline ASString_1422c4120(const ASString_1422c4120& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_1422c4120() {
        ASStringNode_1422c4120* n = pNode;
        if (--n->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_1422c4120* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_1422c4120* old = pNode;
        if (--old->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(old);
        }
        pNode = nn;
    }
};

struct VU_1422c4120 {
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
    __forceinline VU_1422c4120(int32_t v) : vint(v) {}
};

struct Value_1422c4120 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1422c4120 value;
    __forceinline void AssignUnsafe(int32_t v) {
        flags = (flags & ~0x1Fu) | 2u;
        value = VU_1422c4120(v);
    }
};

struct StringMgrHolder_1422c4120 {
    uint8_t unk00[0x208];
    ASStringManager_1422c4120* stringMgr;
};
struct VM_1422c4120 {
    uint8_t unk00[0x10];
    struct StringMgrHolder_1422c4120* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};

struct BaseA_1422c4120 { uint64_t a; };
struct BaseB_1422c4120 { uint64_t b; };
struct Target_1422c4120 : BaseA_1422c4120, BaseB_1422c4120 {};

typedef void (Target_1422c4120::*MethodPtr_1422c4120)(int32_t&, const ASString_1422c4120&, int32_t);
extern MethodPtr_1422c4120 AS3_ThunkFunc2_Method_3;

struct UnboxBase_1422c4120 {
    VM_1422c4120* vm;
    Value_1422c4120* result;
    int32_t r;

    __forceinline UnboxBase_1422c4120(VM_1422c4120& v, Value_1422c4120& res)
        : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase_1422c4120() {
        if (!vm->handleException) {
            result->AssignUnsafe(r);
        }
    }
};
struct UnboxArgV1_1422c4120 : UnboxBase_1422c4120 {
    ASString_1422c4120 a1;

    __forceinline UnboxArgV1_1422c4120(VM_1422c4120& v, Value_1422c4120& res, uint32_t argc, const Value_1422c4120* argv, const ASString_1422c4120& d1)
        : UnboxBase_1422c4120(v, res), a1(d1) {
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                a1.SetNull();
            } else {
                CheckResult_1422c4120 cr;
                AS3_Value_Convert2String(&argv[0], &cr, a1);
            }
        }
    }
};
struct UnboxArgV2_1422c4120 : UnboxArgV1_1422c4120 {
    int32_t a2;

    __forceinline UnboxArgV2_1422c4120(VM_1422c4120& v, Value_1422c4120& res, uint32_t argc, const Value_1422c4120* argv, const ASString_1422c4120& d1, int32_t d2)
        : UnboxArgV1_1422c4120(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_1422c4120 cr; AS3_Value_Convert2Int32(&argv[1], &cr, a2);
        }
    }
};

struct ThunkInfo_1422c4120 {};

struct ThunkFunc2_1422c4120 {
    static void Func(const ThunkInfo_1422c4120& ti, VM_1422c4120& vm, const Value_1422c4120& _this, Value_1422c4120& result, uint32_t argc, const Value_1422c4120* argv);
};

// src: PC_PDB_2019 0x1422c4120
void ThunkFunc2_1422c4120::Func(const ThunkInfo_1422c4120& ti, VM_1422c4120& vm, const Value_1422c4120& _this, Value_1422c4120& result, uint32_t argc, const Value_1422c4120* argv) {
    Target_1422c4120* obj = (Target_1422c4120*)_this.value.vptr.p1;
    ASString_1422c4120 def1(&vm.strHolder->stringMgr->emptyNode);
    UnboxArgV2_1422c4120 args(vm, result, argc, argv, def1, 0);
    if (!vm.handleException) {
        (obj->*AS3_ThunkFunc2_Method_3)(args.r, args.a1, args.a2);
    }
}
}   // namespace f4m_1422c4120

// @f4 0x1422c42b0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,22,long,Scaleform::GFx::ASString const &,long>::Func   as3_marshalling.h:2653
namespace f4m_1422c42c0 {
struct ASStringNode_1422c42c0;
extern void GFx_ASStringNode_ReleaseNode(ASStringNode_1422c42c0* node);
struct CheckResult_1422c42c0 { bool result; };
struct Value_1422c42c0;
struct ASString_1422c42c0;
extern CheckResult_1422c42c0* AS3_Value_Convert2Int32(const Value_1422c42c0* val, CheckResult_1422c42c0* cr, int32_t& out);
extern CheckResult_1422c42c0* AS3_Value_Convert2String(const Value_1422c42c0* val, CheckResult_1422c42c0* cr, ASString_1422c42c0& out);

struct ASStringManager_1422c42c0;
struct ASStringNode_1422c42c0 {
    uint64_t unk00;
    ASStringManager_1422c42c0* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_1422c42c0 {
    uint8_t unk00[0x40];
    ASStringNode_1422c42c0 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_1422c42c0 nullNode;
};

struct ASString_1422c42c0 {
    ASStringNode_1422c42c0* pNode;

    __forceinline ASString_1422c42c0(ASStringNode_1422c42c0* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    __forceinline ASString_1422c42c0(const ASString_1422c42c0& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_1422c42c0() {
        ASStringNode_1422c42c0* n = pNode;
        if (--n->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_1422c42c0* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_1422c42c0* old = pNode;
        if (--old->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(old);
        }
        pNode = nn;
    }
};

struct VU_1422c42c0 {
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
    __forceinline VU_1422c42c0(int32_t v) : vint(v) {}
};

struct Value_1422c42c0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1422c42c0 value;
    __forceinline void AssignUnsafe(int32_t v) {
        flags = (flags & ~0x1Fu) | 2u;
        value = VU_1422c42c0(v);
    }
};

struct StringMgrHolder_1422c42c0 {
    uint8_t unk00[0x208];
    ASStringManager_1422c42c0* stringMgr;
};
struct VM_1422c42c0 {
    uint8_t unk00[0x10];
    struct StringMgrHolder_1422c42c0* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};

struct BaseA_1422c42c0 { uint64_t a; };
struct BaseB_1422c42c0 { uint64_t b; };
struct Target_1422c42c0 : BaseA_1422c42c0, BaseB_1422c42c0 {};

typedef void (Target_1422c42c0::*MethodPtr_1422c42c0)(int32_t&, const ASString_1422c42c0&, int32_t);
extern MethodPtr_1422c42c0 AS3_ThunkFunc2_Method_4;

struct UnboxBase_1422c42c0 {
    VM_1422c42c0* vm;
    Value_1422c42c0* result;
    int32_t r;

    __forceinline UnboxBase_1422c42c0(VM_1422c42c0& v, Value_1422c42c0& res)
        : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase_1422c42c0() {
        if (!vm->handleException) {
            result->AssignUnsafe(r);
        }
    }
};
struct UnboxArgV1_1422c42c0 : UnboxBase_1422c42c0 {
    ASString_1422c42c0 a1;

    __forceinline UnboxArgV1_1422c42c0(VM_1422c42c0& v, Value_1422c42c0& res, uint32_t argc, const Value_1422c42c0* argv, const ASString_1422c42c0& d1)
        : UnboxBase_1422c42c0(v, res), a1(d1) {
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                a1.SetNull();
            } else {
                CheckResult_1422c42c0 cr;
                AS3_Value_Convert2String(&argv[0], &cr, a1);
            }
        }
    }
};
struct UnboxArgV2_1422c42c0 : UnboxArgV1_1422c42c0 {
    int32_t a2;

    __forceinline UnboxArgV2_1422c42c0(VM_1422c42c0& v, Value_1422c42c0& res, uint32_t argc, const Value_1422c42c0* argv, const ASString_1422c42c0& d1, int32_t d2)
        : UnboxArgV1_1422c42c0(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_1422c42c0 cr; AS3_Value_Convert2Int32(&argv[1], &cr, a2);
        }
    }
};

struct ThunkInfo_1422c42c0 {};

struct ThunkFunc2_1422c42c0 {
    static void Func(const ThunkInfo_1422c42c0& ti, VM_1422c42c0& vm, const Value_1422c42c0& _this, Value_1422c42c0& result, uint32_t argc, const Value_1422c42c0* argv);
};

// src: PC_PDB_2019 0x1422c42c0
void ThunkFunc2_1422c42c0::Func(const ThunkInfo_1422c42c0& ti, VM_1422c42c0& vm, const Value_1422c42c0& _this, Value_1422c42c0& result, uint32_t argc, const Value_1422c42c0* argv) {
    Target_1422c42c0* obj = (Target_1422c42c0*)_this.value.vptr.p1;
    ASString_1422c42c0 def1(&vm.strHolder->stringMgr->emptyNode);
    UnboxArgV2_1422c42c0 args(vm, result, argc, argv, def1, 0x7FFFFFFF);
    if (!vm.handleException) {
        (obj->*AS3_ThunkFunc2_Method_4)(args.r, args.a1, args.a2);
    }
}
}   // namespace f4m_1422c42c0

// @f4 0x1422c4450
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,11,bool,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::Func   as3_marshalling.h:2653
namespace f4m_1422c4460 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct VU_1422c4460 {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    VU_1422c4460() {}
    explicit VU_1422c4460(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c4460 value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetRet(bool v) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = VU_1422c4460(v);
    }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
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

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422c4460 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c4460 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c4460 {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c4460 AS3_ThunkFunc2_Method_5;

static inline Scaleform::GFx::AS3::Value GetDef1_1422c4460() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c4460() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c4460(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c4460 {
    VM_1422c4460* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0_1422c4460(VM_1422c4460& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0_1422c4460() {
        if (!vm->ExceptionThrown) {
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2_1422c4460 : public UnboxArgV0_1422c4460 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c4460(VM_1422c4460& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c4460(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c4460 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c4460(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c4460
void AS3_ThunkFunc2_Func_3(
    const void*,
    VM_1422c4460& vm,
    const ThunkInfo_1422c4460& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c4460 defs(PassRef_1422c4460(GetDef1_1422c4460()), PassRef_1422c4460(GetDef2_1422c4460()));
    UnboxArgV2_1422c4460 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc2_Method_5.adj;
        AS3_ThunkFunc2_Method_5.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c4460

// @f4 0x1422c46e0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String,14,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>,Scaleform::GFx::AS3::Value con   as3_marshalling.h:2653
namespace f4m_1422c46f0 {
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

struct Obj_1422c46f0 : public RefCountBaseGC<328> {};

struct VU_1422c46f0 {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c46f0 value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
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
extern "C" void AS3_Value_AssignUnsafe(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c46f0* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422c46f0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c46f0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c46f0 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c46f0>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c46f0 AS3_ThunkFunc2_Method_6;

static inline void AssignSPtr_1422c46f0(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c46f0> p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1_1422c46f0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c46f0() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c46f0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c46f0 {
    VM_1422c46f0* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c46f0> arg;

    UnboxArgV0_1422c46f0(VM_1422c46f0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c46f0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c46f0(r, arg);
        }
    }
};

struct UnboxArgV2_1422c46f0 : public UnboxArgV0_1422c46f0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c46f0(VM_1422c46f0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c46f0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c46f0 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c46f0(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c46f0
void AS3_ThunkFunc2_Func_4(
    const void*,
    VM_1422c46f0& vm,
    const ThunkInfo_1422c46f0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c46f0 defs(PassRef_1422c46f0(GetDef1_1422c46f0()), PassRef_1422c46f0(GetDef2_1422c46f0()));
    UnboxArgV2_1422c46f0 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc2_Method_6.adj;
        AS3_ThunkFunc2_Method_6.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c46f0

// @f4 0x1422c4990
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,7,bool,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::Func   as3_marshalling.h:2653
namespace f4m_1422c49a0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct VU_1422c49a0 {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    VU_1422c49a0() {}
    explicit VU_1422c49a0(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c49a0 value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetRet(bool v) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = VU_1422c49a0(v);
    }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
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

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422c49a0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c49a0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c49a0 {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c49a0 AS3_ThunkFunc2_Method_7;

static inline Scaleform::GFx::AS3::Value GetDef1_1422c49a0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c49a0() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c49a0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c49a0 {
    VM_1422c49a0* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0_1422c49a0(VM_1422c49a0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0_1422c49a0() {
        if (!vm->ExceptionThrown) {
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2_1422c49a0 : public UnboxArgV0_1422c49a0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c49a0(VM_1422c49a0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c49a0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c49a0 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c49a0(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c49a0
void AS3_ThunkFunc2_Func_5(
    const void*,
    VM_1422c49a0& vm,
    const ThunkInfo_1422c49a0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c49a0 defs(PassRef_1422c49a0(GetDef1_1422c49a0()), PassRef_1422c49a0(GetDef2_1422c49a0()));
    UnboxArgV2_1422c49a0 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc2_Method_7.adj;
        AS3_ThunkFunc2_Method_7.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c49a0

// @f4 0x1422c4be0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,8,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::Func   as3_marshalling.h:2653
namespace f4m_1422c4bf0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo;
class VM;
class Value;

extern "C" void AS3_Value_ReleaseInternal(void* val);

class Value {
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();

public:
    enum KindType {
        kNotANumber = 0
    };

    unsigned long Flags;
    uint64_t Bonus;
    struct VU {
        void* pInstance;
        uint64_t v[1];
    } value;

    Value() : Flags(0), Bonus(0) {}

    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & 0x1f);
    }

    bool IsWeakRef() const
    {
        return (Flags >> 9) & 1;
    }

    Value(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        other.AddRef();
    }

    ~Value()
    {
        Release();
    }

    void Release()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }

    void AddRef() const
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

    static const Value& GetUndefined();
    static const Value& GetNull();
};

class VM {
public:
    char pad_00[0xa8];
    bool HandleException;
};

template <typename A0, typename A1>
struct DefArgs2 {
    DefArgs2(const Value& a0, const Value& a1) : a0(a0), a1(a1) {}
    Value a0;
    Value a1;
};

namespace Instances {
namespace fl_vec {
    class Base1 { char b1[8]; };
    class Base2 { char b2[8]; };
    class Vector_double : public Base1, public Base2 {
    public:
        void Method(Value&, const Value&, const Value&);
    };
}
}

namespace Impl {
    template <typename T, int N, int ArgN, typename ArgType>
    Value GetMethodDefArg(void*);

    template <>
    inline Value GetMethodDefArg<Instances::fl_vec::Vector_double, 8, 0, const Value&>(void*)
    {
        return Value::GetUndefined();
    }

    template <>
    inline Value GetMethodDefArg<Instances::fl_vec::Vector_double, 8, 1, const Value&>(void*)
    {
        return Value::GetNull();
    }
}

typedef void (Instances::fl_vec::Vector_double::*MethodPtr)(Value&, const Value&, const Value&);
extern "C" {
    extern MethodPtr AS3_ThunkFunc2_Method_8;
}

template <typename T, int N, typename R, typename A1, typename A2>
struct ThunkFunc2 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1422c4bf0
template <>
void ThunkFunc2<
    Instances::fl_vec::Vector_double,
    8,
    const Value,
    const Value&,
    const Value&
>::Func(
    const ThunkInfo&,
    VM& vm,
    const Value& obj,
    Value& result,
    unsigned int argc,
    const Value* argv
)
{
    Instances::fl_vec::Vector_double* pThis = (Instances::fl_vec::Vector_double*)obj.value.pInstance;

    DefArgs2<const Value&, const Value&> def_ags(
        Impl::GetMethodDefArg<Instances::fl_vec::Vector_double, 8, 0, const Value&>(0),
        Impl::GetMethodDefArg<Instances::fl_vec::Vector_double, 8, 1, const Value&>(0)
    );

    const Value* a0 = (argc != 0) ? argv : &def_ags.a0;
    const Value* a1 = (argc > 1) ? argv + 1 : &def_ags.a1;

    if (!vm.HandleException)
    {
        (pThis->*AS3_ThunkFunc2_Method_8)(result, *a0, *a1);
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422c4bf0

// @f4 0x1422c4df0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,9,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>,Scaleform::GFx::AS3::Value cons   as3_marshalling.h:2653
namespace f4m_1422c4e00 {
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

struct Obj_1422c4e00 : public RefCountBaseGC<328> {};

struct VU_1422c4e00 {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c4e00 value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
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
extern "C" void AS3_Value_AssignUnsafe(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c4e00* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422c4e00 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c4e00 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c4e00 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c4e00>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c4e00 AS3_ThunkFunc2_Method_9;

static inline void AssignSPtr_1422c4e00(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c4e00> p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1_1422c4e00() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c4e00() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c4e00(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c4e00 {
    VM_1422c4e00* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c4e00> arg;

    UnboxArgV0_1422c4e00(VM_1422c4e00& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c4e00() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c4e00(r, arg);
        }
    }
};

struct UnboxArgV2_1422c4e00 : public UnboxArgV0_1422c4e00 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c4e00(VM_1422c4e00& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c4e00(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c4e00 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c4e00(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c4e00
void AS3_ThunkFunc2_Func_6(
    const void*,
    VM_1422c4e00& vm,
    const ThunkInfo_1422c4e00& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c4e00 defs(PassRef_1422c4e00(GetDef1_1422c4e00()), PassRef_1422c4e00(GetDef2_1422c4e00()));
    UnboxArgV2_1422c4e00 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc2_Method_9.adj;
        AS3_ThunkFunc2_Method_9.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c4e00

// @f4 0x1422c5100
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,21,long,double,long>::Func   as3_marshalling.h:2653
namespace f4m_1422c5110 {
// src: PC_PDB_2019 0x1422c5110
// Scaleform AS3 thunk for Vector_double method 21 (Number and int arguments, returns a int): unboxes the arguments (defaults
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace NumberUtil
{
double POSITIVE_INFINITY();
}

namespace AS3
{
namespace Instances
{
namespace fl_vec
{
class __multiple_inheritance Vector_double;
}
}

typedef void (Instances::fl_vec::Vector_double::*Vector_doubleMethod1422c5110)(long& result, double a0, long a1);
extern Vector_doubleMethod1422c5110 AS3_ThunkFunc2_Method_10;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Object;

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
        kThisKind = 2,
        kKindMask = 0x1f
    };

    struct VU
    {
        long V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2Number(double& result) const;

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(long v)
    {
        SetKind(kThisKind);
        VU u;
        u.V1 = v;
        value.vu = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU vu;
        void* V2Obj;
    } value;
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
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(0) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Number(a0);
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
void ThunkFunc2<Instances::fl_vec::Vector_double, 21, long, double, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_vec::Vector_double* self = reinterpret_cast<Instances::fl_vec::Vector_double*>(obj.GetObject());
    UnboxArgV2<long, double, long> args(
        vm, result, argc, argv,
        DefArgs2<double, long>(NumberUtil::POSITIVE_INFINITY(), 0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc2_Method_10)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_1422c5110

// @f4 0x1422c5210
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,22,long,double,long>::Func   as3_marshalling.h:2653
namespace f4m_1422c5220 {
extern double GFx_NumberUtil_NaN();

struct CheckResult_1422c5220 {
    bool result;
};

struct Value_1422c5220;
extern CheckResult_1422c5220* AS3_Value_Convert2Number(const Value_1422c5220* val, CheckResult_1422c5220* outRes, double& out);
extern CheckResult_1422c5220* AS3_Value_Convert2Int32(const Value_1422c5220* val, CheckResult_1422c5220* outRes, int32_t& out);

struct VU_1422c5220 {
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
    __forceinline VU_1422c5220(int32_t v) : vint(v) {}
};

struct Value_1422c5220 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1422c5220 value;

    __forceinline void AssignUnsafe(int32_t v) {
        flags = (flags & ~0x1Fu) | 2u;
        value = VU_1422c5220(v);
    }
};

struct VM_1422c5220 {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA_1422c5220 { uint64_t a; };
struct BaseB_1422c5220 { uint64_t b; };
struct Target_1422c5220 : BaseA_1422c5220, BaseB_1422c5220 {};

typedef void (Target_1422c5220::*MethodPtr_1422c5220)(int32_t&, double, int32_t);
extern MethodPtr_1422c5220 AS3_ThunkFunc2_Method_11;

struct UnboxBase_1422c5220 {
    VM_1422c5220* vm;
    Value_1422c5220* result;
    int32_t r;

    __forceinline UnboxBase_1422c5220(VM_1422c5220& v, Value_1422c5220& res)
        : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase_1422c5220() {
        if (!vm->handleException) {
            result->AssignUnsafe(r);
        }
    }
};

struct UnboxArgV1_1422c5220 : UnboxBase_1422c5220 {
    double a1;

    __forceinline UnboxArgV1_1422c5220(VM_1422c5220& v, Value_1422c5220& res, uint32_t argc, const Value_1422c5220* argv, double def1)
        : UnboxBase_1422c5220(v, res), a1(def1) {
        if (argc > 0) {
            CheckResult_1422c5220 cr;
            AS3_Value_Convert2Number(&argv[0], &cr, a1);
        }
    }
};

struct UnboxArgV2_1422c5220 : UnboxArgV1_1422c5220 {
    int32_t a2;

    __forceinline UnboxArgV2_1422c5220(VM_1422c5220& v, Value_1422c5220& res, uint32_t argc, const Value_1422c5220* argv, double def1, int32_t def2)
        : UnboxArgV1_1422c5220(v, res, argc, argv, def1), a2(def2) {
        if (!v.handleException && argc > 1) {
            CheckResult_1422c5220 cr;
            AS3_Value_Convert2Int32(&argv[1], &cr, a2);
        }
    }
};

struct ThunkInfo_1422c5220 {};

struct ThunkFunc2_1422c5220 {
    static void Func(const ThunkInfo_1422c5220& ti, VM_1422c5220& vm, const Value_1422c5220& _this, Value_1422c5220& result, uint32_t argc, const Value_1422c5220* argv);
};

// src: PC_PDB_2019 0x1422c5220
void ThunkFunc2_1422c5220::Func(const ThunkInfo_1422c5220& ti, VM_1422c5220& vm, const Value_1422c5220& _this, Value_1422c5220& result, uint32_t argc, const Value_1422c5220* argv) {
    Target_1422c5220* obj = (Target_1422c5220*)_this.value.vptr.p1;
    UnboxArgV2_1422c5220 args(vm, result, argc, argv, GFx_NumberUtil_NaN(), 0x7FFFFFFF);
    if (!vm.handleException) {
        (obj->*AS3_ThunkFunc2_Method_11)(args.r, args.a1, args.a2);
    }
}
}   // namespace f4m_1422c5220

// @f4 0x1422c5330
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,11,bool,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::Func   as3_marshalling.h:2653
namespace f4m_1422c5340 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct VU_1422c5340 {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    VU_1422c5340() {}
    explicit VU_1422c5340(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c5340 value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetRet(bool v) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = VU_1422c5340(v);
    }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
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

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422c5340 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c5340 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c5340 {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c5340 AS3_ThunkFunc2_Method_12;

static inline Scaleform::GFx::AS3::Value GetDef1_1422c5340() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c5340() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c5340(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c5340 {
    VM_1422c5340* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0_1422c5340(VM_1422c5340& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0_1422c5340() {
        if (!vm->ExceptionThrown) {
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2_1422c5340 : public UnboxArgV0_1422c5340 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c5340(VM_1422c5340& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c5340(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c5340 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c5340(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c5340
void AS3_ThunkFunc2_Func_7(
    const void*,
    VM_1422c5340& vm,
    const ThunkInfo_1422c5340& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c5340 defs(PassRef_1422c5340(GetDef1_1422c5340()), PassRef_1422c5340(GetDef2_1422c5340()));
    UnboxArgV2_1422c5340 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc2_Method_12.adj;
        AS3_ThunkFunc2_Method_12.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c5340

// @f4 0x1422c55c0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double,14,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>,Scaleform::GFx::AS3::Value con   as3_marshalling.h:2653
namespace f4m_1422c55d0 {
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

struct Obj_1422c55d0 : public RefCountBaseGC<328> {};

struct VU_1422c55d0 {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c55d0 value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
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
extern "C" void AS3_Value_AssignUnsafe(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c55d0* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422c55d0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c55d0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c55d0 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c55d0>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c55d0 AS3_ThunkFunc2_Method_13;

static inline void AssignSPtr_1422c55d0(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c55d0> p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1_1422c55d0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c55d0() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c55d0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c55d0 {
    VM_1422c55d0* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c55d0> arg;

    UnboxArgV0_1422c55d0(VM_1422c55d0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c55d0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c55d0(r, arg);
        }
    }
};

struct UnboxArgV2_1422c55d0 : public UnboxArgV0_1422c55d0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c55d0(VM_1422c55d0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c55d0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c55d0 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c55d0(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c55d0
void AS3_ThunkFunc2_Func_8(
    const void*,
    VM_1422c55d0& vm,
    const ThunkInfo_1422c55d0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c55d0 defs(PassRef_1422c55d0(GetDef1_1422c55d0()), PassRef_1422c55d0(GetDef2_1422c55d0()));
    UnboxArgV2_1422c55d0 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc2_Method_13.adj;
        AS3_ThunkFunc2_Method_13.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c55d0

// @f4 0x1422c5870
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,7,bool,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::Func   as3_marshalling.h:2653
namespace f4m_1422c5880 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct VU_1422c5880 {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    VU_1422c5880() {}
    explicit VU_1422c5880(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c5880 value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetRet(bool v) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = VU_1422c5880(v);
    }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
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

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422c5880 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c5880 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c5880 {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c5880 AS3_ThunkFunc2_Method_14;

static inline Scaleform::GFx::AS3::Value GetDef1_1422c5880() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c5880() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c5880(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c5880 {
    VM_1422c5880* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0_1422c5880(VM_1422c5880& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0_1422c5880() {
        if (!vm->ExceptionThrown) {
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2_1422c5880 : public UnboxArgV0_1422c5880 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c5880(VM_1422c5880& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c5880(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c5880 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c5880(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c5880
void AS3_ThunkFunc2_Func_9(
    const void*,
    VM_1422c5880& vm,
    const ThunkInfo_1422c5880& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c5880 defs(PassRef_1422c5880(GetDef1_1422c5880()), PassRef_1422c5880(GetDef2_1422c5880()));
    UnboxArgV2_1422c5880 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc2_Method_14.adj;
        AS3_ThunkFunc2_Method_14.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c5880

// @f4 0x1422c5cd0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,9,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>,Scaleform::GFx::AS3::Value const &,Sc   as3_marshalling.h:2653
namespace f4m_1422c5ce0 {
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

struct Obj_1422c5ce0 : public RefCountBaseGC<328> {};

struct VU_1422c5ce0 {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c5ce0 value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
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
extern "C" void AS3_Value_AssignUnsafe(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c5ce0* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422c5ce0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c5ce0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c5ce0 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c5ce0>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c5ce0 AS3_ThunkFunc2_Method_15;

static inline void AssignSPtr_1422c5ce0(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c5ce0> p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1_1422c5ce0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c5ce0() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c5ce0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c5ce0 {
    VM_1422c5ce0* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c5ce0> arg;

    UnboxArgV0_1422c5ce0(VM_1422c5ce0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c5ce0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c5ce0(r, arg);
        }
    }
};

struct UnboxArgV2_1422c5ce0 : public UnboxArgV0_1422c5ce0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c5ce0(VM_1422c5ce0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c5ce0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c5ce0 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c5ce0(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c5ce0
void AS3_ThunkFunc2_Func_10(
    const void*,
    VM_1422c5ce0& vm,
    const ThunkInfo_1422c5ce0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c5ce0 defs(PassRef_1422c5ce0(GetDef1_1422c5ce0()), PassRef_1422c5ce0(GetDef2_1422c5ce0()));
    UnboxArgV2_1422c5ce0 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc2_Method_15.adj;
        AS3_ThunkFunc2_Method_15.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c5ce0

// @f4 0x1422c5fe0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,21,long,long,long>::Func   as3_marshalling.h:2653
namespace f4m_1422c5ff0 {
// src: PC_PDB_2019 0x1422c5ff0
// Scaleform AS3 thunk for Vector_int method 21 (int and int arguments, returns a int): unboxes the arguments (defaults
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_vec
{
class __multiple_inheritance Vector_int;
}
}

typedef void (Instances::fl_vec::Vector_int::*Vector_intMethod1422c5ff0)(long& result, long a0, long a1);
extern Vector_intMethod1422c5ff0 AS3_ThunkFunc2_Method_16;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Object;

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
        kThisKind = 2,
        kKindMask = 0x1f
    };

    struct VU
    {
        long V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Int32(long& result) const;

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(long v)
    {
        SetKind(kThisKind);
        VU u;
        u.V1 = v;
        value.vu = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU vu;
        void* V2Obj;
    } value;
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
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(0) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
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
void ThunkFunc2<Instances::fl_vec::Vector_int, 21, long, long, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_vec::Vector_int* self = reinterpret_cast<Instances::fl_vec::Vector_int*>(obj.GetObject());
    UnboxArgV2<long, long, long> args(
        vm, result, argc, argv,
        DefArgs2<long, long>(0, 0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc2_Method_16)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_1422c5ff0

// @f4 0x1422c60e0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,22,long,long,long>::Func   as3_marshalling.h:2653
namespace f4m_1422c60f0 {
struct CheckResult_1422c60f0 { bool ok; };

struct VU_1422c60f0 {
    union {
        int32_t vInt;
        uint32_t vUInt;
        uint64_t raw0;
    };
    uint64_t raw1;
    explicit VU_1422c60f0(int32_t v) : vInt(v) {}
};

struct Value_1422c60f0 {
    uint32_t flags;
    uint32_t pad04;
    void* bonus;
    VU_1422c60f0 value;

    void SetSInt32(int32_t v) {
        flags = (flags & 0xffffffe2u) | 2u;
        VU_1422c60f0 vu(v);
        value = vu;
    }
};

struct VM_1422c60f0 { uint8_t pad00[0xa8]; bool exception; };
struct BaseA_1422c60f0 { void* a; };
struct BaseB_1422c60f0 { void* b; };
struct Obj_1422c60f0 : BaseA_1422c60f0, BaseB_1422c60f0 {};

typedef void (Obj_1422c60f0::*Method_1422c60f0)(int32_t&, int32_t, int32_t);
extern "C" Method_1422c60f0 AS3_ThunkFunc2_Method_17;
extern "C" CheckResult_1422c60f0* AS3_Value_Convert2Int32(const Value_1422c60f0* self, CheckResult_1422c60f0* outRet, int32_t* outVal);

struct CallState_1422c60f0 {
    VM_1422c60f0& vm;
    Value_1422c60f0& result;
    int32_t resVal;
    uint32_t pad14;
    int32_t a1;
    uint32_t pad1c;
    int32_t a2;
    CallState_1422c60f0(VM_1422c60f0& v, Value_1422c60f0& r) : vm(v), result(r), resVal(0), a1(0) {}
    ~CallState_1422c60f0() {
        if (!vm.exception) {
            result.SetSInt32(resVal);
        }
    }
};

// Dispatches a 2-argument Scaleform AS3 method returning a 32-bit integer.
// src: PC_PDB_2019 0x1422c60f0
void Func_1422c60f0(
    const void* ti,
    VM_1422c60f0& vm,
    const Value_1422c60f0& selfVal,
    Value_1422c60f0& result,
    uint32_t argc,
    const Value_1422c60f0* argv)
{
    (void)ti;
    Obj_1422c60f0* obj = reinterpret_cast<Obj_1422c60f0*>(selfVal.value.raw0);
    CallState_1422c60f0 st(vm, result);
    if (argc > 0) {
        CheckResult_1422c60f0 cr;
        AS3_Value_Convert2Int32(&argv[0], &cr, &st.a1);
    }
    st.a2 = 0x7fffffff;
    if (!vm.exception) {
        if (argc > 1) {
            CheckResult_1422c60f0 cr;
            AS3_Value_Convert2Int32(&argv[1], &cr, &st.a2);
        }
        if (!vm.exception) {
            (obj->*AS3_ThunkFunc2_Method_17)(st.resVal, st.a1, st.a2);
        }
    }
}
}   // namespace f4m_1422c60f0

// @f4 0x1422c61e0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,11,bool,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::Func   as3_marshalling.h:2653
namespace f4m_1422c61f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct VU_1422c61f0 {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    VU_1422c61f0() {}
    explicit VU_1422c61f0(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c61f0 value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetRet(bool v) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = VU_1422c61f0(v);
    }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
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

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422c61f0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c61f0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c61f0 {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c61f0 AS3_ThunkFunc2_Method_18;

static inline Scaleform::GFx::AS3::Value GetDef1_1422c61f0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c61f0() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c61f0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c61f0 {
    VM_1422c61f0* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0_1422c61f0(VM_1422c61f0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0_1422c61f0() {
        if (!vm->ExceptionThrown) {
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2_1422c61f0 : public UnboxArgV0_1422c61f0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c61f0(VM_1422c61f0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c61f0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c61f0 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c61f0(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c61f0
void AS3_ThunkFunc2_Func_11(
    const void*,
    VM_1422c61f0& vm,
    const ThunkInfo_1422c61f0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c61f0 defs(PassRef_1422c61f0(GetDef1_1422c61f0()), PassRef_1422c61f0(GetDef2_1422c61f0()));
    UnboxArgV2_1422c61f0 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc2_Method_18.adj;
        AS3_ThunkFunc2_Method_18.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c61f0

// @f4 0x1422c6470
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int,14,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>,Scaleform::GFx::AS3::Value const &,S   as3_marshalling.h:2653
namespace f4m_1422c6480 {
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

struct Obj_1422c6480 : public RefCountBaseGC<328> {};

struct VU_1422c6480 {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c6480 value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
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
extern "C" void AS3_Value_AssignUnsafe(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c6480* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422c6480 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c6480 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c6480 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c6480>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c6480 AS3_ThunkFunc2_Method_19;

static inline void AssignSPtr_1422c6480(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c6480> p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1_1422c6480() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c6480() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c6480(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c6480 {
    VM_1422c6480* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c6480> arg;

    UnboxArgV0_1422c6480(VM_1422c6480& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c6480() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c6480(r, arg);
        }
    }
};

struct UnboxArgV2_1422c6480 : public UnboxArgV0_1422c6480 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c6480(VM_1422c6480& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c6480(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c6480 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c6480(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c6480
void AS3_ThunkFunc2_Func_12(
    const void*,
    VM_1422c6480& vm,
    const ThunkInfo_1422c6480& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c6480 defs(PassRef_1422c6480(GetDef1_1422c6480()), PassRef_1422c6480(GetDef2_1422c6480()));
    UnboxArgV2_1422c6480 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc2_Method_19.adj;
        AS3_ThunkFunc2_Method_19.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c6480

// @f4 0x1422c6720
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,7,bool,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::Func   as3_marshalling.h:2653
namespace f4m_1422c6730 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct VU_1422c6730 {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    VU_1422c6730() {}
    explicit VU_1422c6730(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c6730 value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetRet(bool v) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = VU_1422c6730(v);
    }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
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

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422c6730 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c6730 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c6730 {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c6730 AS3_ThunkFunc2_Method_20;

static inline Scaleform::GFx::AS3::Value GetDef1_1422c6730() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c6730() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c6730(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c6730 {
    VM_1422c6730* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0_1422c6730(VM_1422c6730& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0_1422c6730() {
        if (!vm->ExceptionThrown) {
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2_1422c6730 : public UnboxArgV0_1422c6730 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c6730(VM_1422c6730& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c6730(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c6730 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c6730(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c6730
void AS3_ThunkFunc2_Func_13(
    const void*,
    VM_1422c6730& vm,
    const ThunkInfo_1422c6730& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c6730 defs(PassRef_1422c6730(GetDef1_1422c6730()), PassRef_1422c6730(GetDef2_1422c6730()));
    UnboxArgV2_1422c6730 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc2_Method_20.adj;
        AS3_ThunkFunc2_Method_20.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c6730

// @f4 0x1422c6b80
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,9,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>,Scaleform::GFx::AS3::Value cons   as3_marshalling.h:2653
namespace f4m_1422c6b90 {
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

struct Obj_1422c6b90 : public RefCountBaseGC<328> {};

struct VU_1422c6b90 {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c6b90 value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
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
extern "C" void AS3_Value_AssignUnsafe(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c6b90* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422c6b90 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c6b90 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c6b90 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c6b90>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c6b90 AS3_ThunkFunc2_Method_21;

static inline void AssignSPtr_1422c6b90(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c6b90> p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1_1422c6b90() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c6b90() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c6b90(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c6b90 {
    VM_1422c6b90* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c6b90> arg;

    UnboxArgV0_1422c6b90(VM_1422c6b90& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c6b90() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c6b90(r, arg);
        }
    }
};

struct UnboxArgV2_1422c6b90 : public UnboxArgV0_1422c6b90 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c6b90(VM_1422c6b90& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c6b90(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c6b90 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c6b90(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c6b90
void AS3_ThunkFunc2_Func_14(
    const void*,
    VM_1422c6b90& vm,
    const ThunkInfo_1422c6b90& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c6b90 defs(PassRef_1422c6b90(GetDef1_1422c6b90()), PassRef_1422c6b90(GetDef2_1422c6b90()));
    UnboxArgV2_1422c6b90 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc2_Method_21.adj;
        AS3_ThunkFunc2_Method_21.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c6b90

// @f4 0x1422c6e90
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,21,long,Scaleform::GFx::AS3::Value const &,long>::Func   as3_marshalling.h:2653
namespace f4m_1422c6ea0 {
struct Value_1422c6ea0;
struct CheckResult_1422c6ea0 { bool result; };

extern const Value_1422c6ea0& AS3_Value_GetUndefined();
extern void AS3_Value_AddRefWeakRef(const Value_1422c6ea0* v);
extern void AS3_Value_AddRefInternal(const Value_1422c6ea0* v);
extern void AS3_Value_ReleaseWeakRef(Value_1422c6ea0* v);
extern void AS3_Value_ReleaseInternal(Value_1422c6ea0* v);
extern CheckResult_1422c6ea0* AS3_Value_Convert2Int32(const Value_1422c6ea0* val, CheckResult_1422c6ea0* cr, int32_t& out);

struct VU_1422c6ea0 {
    union {
        int32_t vint;
        struct { void* p1; void* p2; } vptr;
    };
    __forceinline VU_1422c6ea0() {}
    __forceinline VU_1422c6ea0(int32_t v) : vint(v) {}
};

struct Value_1422c6ea0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1422c6ea0 value;

    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline Value_1422c6ea0(const Value_1422c6ea0& o)
        : flags(o.flags), bonus(o.bonus), value(o.value) {
        if ((int)(o.flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                AS3_Value_AddRefWeakRef(&o);
            } else {
                AS3_Value_AddRefInternal(&o);
            }
        }
    }
    __forceinline ~Value_1422c6ea0() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                AS3_Value_ReleaseWeakRef(this);
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
    __forceinline void AssignUnsafe(int32_t v) {
        flags = (flags & ~0x1Fu) | 2u;
        value = VU_1422c6ea0(v);
    }
};

struct DefArgs_1422c6ea0 {
    Value_1422c6ea0 d1;
    int32_t d2;
    __forceinline DefArgs_1422c6ea0(const Value_1422c6ea0& a, int32_t b) : d1(a), d2(b) {}
};

struct VM_1422c6ea0 { uint8_t unk00[0xA8]; bool handleException; };
struct BaseA_1422c6ea0 { uint64_t a; };
struct BaseB_1422c6ea0 { uint64_t b; };
struct Target_1422c6ea0 : BaseA_1422c6ea0, BaseB_1422c6ea0 {};
typedef void (Target_1422c6ea0::*MethodPtr_1422c6ea0)(int32_t&, const Value_1422c6ea0&, int32_t);
extern MethodPtr_1422c6ea0 AS3_ThunkFunc2_Method_22;

struct UnboxBase_1422c6ea0 {
    VM_1422c6ea0* vm; Value_1422c6ea0* result; int32_t r;
    __forceinline UnboxBase_1422c6ea0(VM_1422c6ea0& v, Value_1422c6ea0& res) : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase_1422c6ea0() {
        if (!vm->handleException) { result->AssignUnsafe(r); }
    }
};
struct UnboxArgV1_1422c6ea0 : UnboxBase_1422c6ea0 {
    const Value_1422c6ea0* a1;
    __forceinline UnboxArgV1_1422c6ea0(VM_1422c6ea0& v, Value_1422c6ea0& res, uint32_t argc, const Value_1422c6ea0* argv, const Value_1422c6ea0& d1)
        : UnboxBase_1422c6ea0(v, res), a1(argc > 0 ? &argv[0] : &d1) {}
};
struct UnboxArgV2_1422c6ea0 : UnboxArgV1_1422c6ea0 {
    int32_t a2;
    __forceinline UnboxArgV2_1422c6ea0(VM_1422c6ea0& v, Value_1422c6ea0& res, uint32_t argc, const Value_1422c6ea0* argv, const DefArgs_1422c6ea0& defs)
        : UnboxArgV1_1422c6ea0(v, res, argc, argv, defs.d1), a2(defs.d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_1422c6ea0 cr;
            AS3_Value_Convert2Int32(&argv[1], &cr, a2);
        }
    }
};
struct ThunkInfo_1422c6ea0 {};
struct ThunkFunc2_1422c6ea0 {
    static void Func(const ThunkInfo_1422c6ea0& ti, VM_1422c6ea0& vm, const Value_1422c6ea0& _this, Value_1422c6ea0& result, uint32_t argc, const Value_1422c6ea0* argv);
};
// src: PC_PDB_2019 0x1422c6ea0
void ThunkFunc2_1422c6ea0::Func(const ThunkInfo_1422c6ea0& ti, VM_1422c6ea0& vm, const Value_1422c6ea0& _this, Value_1422c6ea0& result, uint32_t argc, const Value_1422c6ea0* argv) {
    Target_1422c6ea0* obj = (Target_1422c6ea0*)_this.value.vptr.p1;
    DefArgs_1422c6ea0 defs(Value_1422c6ea0(AS3_Value_GetUndefined()), 0);
    UnboxArgV2_1422c6ea0 args(vm, result, argc, argv, defs);
    if (!vm.handleException) {
        (obj->*AS3_ThunkFunc2_Method_22)(args.r, *args.a1, args.a2);
    }
}
}   // namespace f4m_1422c6ea0

// @f4 0x1422c7060
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,22,long,Scaleform::GFx::AS3::Value const &,long>::Func   as3_marshalling.h:2653
namespace f4m_1422c7070 {
struct Value_1422c7070;
struct CheckResult_1422c7070 { bool result; };

extern const Value_1422c7070& AS3_Value_GetUndefined();
extern void AS3_Value_AddRefWeakRef(const Value_1422c7070* v);
extern void AS3_Value_AddRefInternal(const Value_1422c7070* v);
extern void AS3_Value_ReleaseWeakRef(Value_1422c7070* v);
extern void AS3_Value_ReleaseInternal(Value_1422c7070* v);
extern CheckResult_1422c7070* AS3_Value_Convert2Int32(const Value_1422c7070* val, CheckResult_1422c7070* cr, int32_t& out);

struct VU_1422c7070 {
    union {
        int32_t vint;
        struct { void* p1; void* p2; } vptr;
    };
    __forceinline VU_1422c7070() {}
    __forceinline VU_1422c7070(int32_t v) : vint(v) {}
};

struct Value_1422c7070 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1422c7070 value;

    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline Value_1422c7070(const Value_1422c7070& o)
        : flags(o.flags), bonus(o.bonus), value(o.value) {
        if ((int)(o.flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                AS3_Value_AddRefWeakRef(&o);
            } else {
                AS3_Value_AddRefInternal(&o);
            }
        }
    }
    __forceinline ~Value_1422c7070() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                AS3_Value_ReleaseWeakRef(this);
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
    __forceinline void AssignUnsafe(int32_t v) {
        flags = (flags & ~0x1Fu) | 2u;
        value = VU_1422c7070(v);
    }
};

struct DefArgs_1422c7070 {
    Value_1422c7070 d1;
    int32_t d2;
    __forceinline DefArgs_1422c7070(const Value_1422c7070& a, int32_t b) : d1(a), d2(b) {}
};

struct VM_1422c7070 { uint8_t unk00[0xA8]; bool handleException; };
struct BaseA_1422c7070 { uint64_t a; };
struct BaseB_1422c7070 { uint64_t b; };
struct Target_1422c7070 : BaseA_1422c7070, BaseB_1422c7070 {};
typedef void (Target_1422c7070::*MethodPtr_1422c7070)(int32_t&, const Value_1422c7070&, int32_t);
extern MethodPtr_1422c7070 AS3_ThunkFunc2_Method_23;

struct UnboxBase_1422c7070 {
    VM_1422c7070* vm; Value_1422c7070* result; int32_t r;
    __forceinline UnboxBase_1422c7070(VM_1422c7070& v, Value_1422c7070& res) : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase_1422c7070() {
        if (!vm->handleException) { result->AssignUnsafe(r); }
    }
};
struct UnboxArgV1_1422c7070 : UnboxBase_1422c7070 {
    const Value_1422c7070* a1;
    __forceinline UnboxArgV1_1422c7070(VM_1422c7070& v, Value_1422c7070& res, uint32_t argc, const Value_1422c7070* argv, const Value_1422c7070& d1)
        : UnboxBase_1422c7070(v, res), a1(argc > 0 ? &argv[0] : &d1) {}
};
struct UnboxArgV2_1422c7070 : UnboxArgV1_1422c7070 {
    int32_t a2;
    __forceinline UnboxArgV2_1422c7070(VM_1422c7070& v, Value_1422c7070& res, uint32_t argc, const Value_1422c7070* argv, const DefArgs_1422c7070& defs)
        : UnboxArgV1_1422c7070(v, res, argc, argv, defs.d1), a2(defs.d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_1422c7070 cr;
            AS3_Value_Convert2Int32(&argv[1], &cr, a2);
        }
    }
};
struct ThunkInfo_1422c7070 {};
struct ThunkFunc2_1422c7070 {
    static void Func(const ThunkInfo_1422c7070& ti, VM_1422c7070& vm, const Value_1422c7070& _this, Value_1422c7070& result, uint32_t argc, const Value_1422c7070* argv);
};
// src: PC_PDB_2019 0x1422c7070
void ThunkFunc2_1422c7070::Func(const ThunkInfo_1422c7070& ti, VM_1422c7070& vm, const Value_1422c7070& _this, Value_1422c7070& result, uint32_t argc, const Value_1422c7070* argv) {
    Target_1422c7070* obj = (Target_1422c7070*)_this.value.vptr.p1;
    DefArgs_1422c7070 defs(Value_1422c7070(AS3_Value_GetUndefined()), 0x7FFFFFFF);
    UnboxArgV2_1422c7070 args(vm, result, argc, argv, defs);
    if (!vm.handleException) {
        (obj->*AS3_ThunkFunc2_Method_23)(args.r, *args.a1, args.a2);
    }
}
}   // namespace f4m_1422c7070

// @f4 0x1422c7230
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,11,bool,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::Func   as3_marshalling.h:2653
namespace f4m_1422c7240 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct VU_1422c7240 {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    VU_1422c7240() {}
    explicit VU_1422c7240(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c7240 value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetRet(bool v) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = VU_1422c7240(v);
    }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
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

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422c7240 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c7240 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c7240 {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c7240 AS3_ThunkFunc2_Method_24;

static inline Scaleform::GFx::AS3::Value GetDef1_1422c7240() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c7240() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c7240(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c7240 {
    VM_1422c7240* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0_1422c7240(VM_1422c7240& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0_1422c7240() {
        if (!vm->ExceptionThrown) {
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2_1422c7240 : public UnboxArgV0_1422c7240 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c7240(VM_1422c7240& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c7240(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c7240 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c7240(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c7240
void AS3_ThunkFunc2_Func_15(
    const void*,
    VM_1422c7240& vm,
    const ThunkInfo_1422c7240& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c7240 defs(PassRef_1422c7240(GetDef1_1422c7240()), PassRef_1422c7240(GetDef2_1422c7240()));
    UnboxArgV2_1422c7240 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc2_Method_24.adj;
        AS3_ThunkFunc2_Method_24.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c7240

// @f4 0x1422c74c0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,14,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>,Scaleform::GFx::AS3::Value con   as3_marshalling.h:2653
namespace f4m_1422c74d0 {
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

struct Obj_1422c74d0 : public RefCountBaseGC<328> {};

struct VU_1422c74d0 {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c74d0 value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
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
extern "C" void AS3_Value_AssignUnsafe(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c74d0* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422c74d0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c74d0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c74d0 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c74d0>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c74d0 AS3_ThunkFunc2_Method_25;

static inline void AssignSPtr_1422c74d0(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c74d0> p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1_1422c74d0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c74d0() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c74d0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c74d0 {
    VM_1422c74d0* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c74d0> arg;

    UnboxArgV0_1422c74d0(VM_1422c74d0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c74d0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c74d0(r, arg);
        }
    }
};

struct UnboxArgV2_1422c74d0 : public UnboxArgV0_1422c74d0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c74d0(VM_1422c74d0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c74d0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c74d0 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c74d0(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c74d0
void AS3_ThunkFunc2_Func_16(
    const void*,
    VM_1422c74d0& vm,
    const ThunkInfo_1422c74d0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c74d0 defs(PassRef_1422c74d0(GetDef1_1422c74d0()), PassRef_1422c74d0(GetDef2_1422c74d0()));
    UnboxArgV2_1422c74d0 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc2_Method_25.adj;
        AS3_ThunkFunc2_Method_25.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c74d0

// @f4 0x1422c7770
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,7,bool,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::Func   as3_marshalling.h:2653
namespace f4m_1422c7780 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct VU_1422c7780 {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    VU_1422c7780() {}
    explicit VU_1422c7780(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c7780 value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetRet(bool v) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = VU_1422c7780(v);
    }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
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

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422c7780 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c7780 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c7780 {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c7780 AS3_ThunkFunc2_Method_26;

static inline Scaleform::GFx::AS3::Value GetDef1_1422c7780() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c7780() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c7780(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c7780 {
    VM_1422c7780* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0_1422c7780(VM_1422c7780& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0_1422c7780() {
        if (!vm->ExceptionThrown) {
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2_1422c7780 : public UnboxArgV0_1422c7780 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c7780(VM_1422c7780& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c7780(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c7780 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c7780(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c7780
void AS3_ThunkFunc2_Func_17(
    const void*,
    VM_1422c7780& vm,
    const ThunkInfo_1422c7780& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c7780 defs(PassRef_1422c7780(GetDef1_1422c7780()), PassRef_1422c7780(GetDef2_1422c7780()));
    UnboxArgV2_1422c7780 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc2_Method_26.adj;
        AS3_ThunkFunc2_Method_26.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c7780

// @f4 0x1422c7bd0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,9,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>,Scaleform::GFx::AS3::Value const &,   as3_marshalling.h:2653
namespace f4m_1422c7be0 {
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

struct Obj_1422c7be0 : public RefCountBaseGC<328> {};

struct VU_1422c7be0 {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c7be0 value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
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
extern "C" void AS3_Value_AssignUnsafe(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c7be0* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422c7be0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c7be0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c7be0 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c7be0>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c7be0 AS3_ThunkFunc2_Method_27;

static inline void AssignSPtr_1422c7be0(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c7be0> p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1_1422c7be0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c7be0() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c7be0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c7be0 {
    VM_1422c7be0* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c7be0> arg;

    UnboxArgV0_1422c7be0(VM_1422c7be0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c7be0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c7be0(r, arg);
        }
    }
};

struct UnboxArgV2_1422c7be0 : public UnboxArgV0_1422c7be0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c7be0(VM_1422c7be0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c7be0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c7be0 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c7be0(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c7be0
void AS3_ThunkFunc2_Func_18(
    const void*,
    VM_1422c7be0& vm,
    const ThunkInfo_1422c7be0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c7be0 defs(PassRef_1422c7be0(GetDef1_1422c7be0()), PassRef_1422c7be0(GetDef2_1422c7be0()));
    UnboxArgV2_1422c7be0 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc2_Method_27.adj;
        AS3_ThunkFunc2_Method_27.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c7be0

// @f4 0x1422c7ee0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,21,long,unsigned long,long>::Func   as3_marshalling.h:2653
namespace f4m_1422c7ef0 {
// src: PC_PDB_2019 0x1422c7ef0
// Scaleform AS3 thunk for Vector_uint method 21 (uint and int arguments, returns a int): unboxes the arguments (defaults
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_vec
{
class __multiple_inheritance Vector_uint;
}
}

typedef void (Instances::fl_vec::Vector_uint::*Vector_uintMethod1422c7ef0)(long& result, unsigned long a0, long a1);
extern Vector_uintMethod1422c7ef0 AS3_ThunkFunc2_Method_28;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Object;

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
        kThisKind = 2,
        kKindMask = 0x1f
    };

    struct VU
    {
        long V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(long v)
    {
        SetKind(kThisKind);
        VU u;
        u.V1 = v;
        value.vu = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU vu;
        void* V2Obj;
    } value;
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
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(0) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2UInt32(a0);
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
void ThunkFunc2<Instances::fl_vec::Vector_uint, 21, long, unsigned long, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_vec::Vector_uint* self = reinterpret_cast<Instances::fl_vec::Vector_uint*>(obj.GetObject());
    UnboxArgV2<long, unsigned long, long> args(
        vm, result, argc, argv,
        DefArgs2<unsigned long, long>(0, 0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc2_Method_28)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_1422c7ef0

// @f4 0x1422c7fe0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,22,long,unsigned long,long>::Func   as3_marshalling.h:2653
namespace f4m_1422c7ff0 {
struct CheckResult_1422c7ff0 { bool ok; };

struct VU_1422c7ff0 {
    union {
        int32_t vInt;
        uint32_t vUInt;
        uint64_t raw0;
    };
    uint64_t raw1;
    explicit VU_1422c7ff0(int32_t v) : vInt(v) {}
};

struct Value_1422c7ff0 {
    uint32_t flags;
    uint32_t pad04;
    void* bonus;
    VU_1422c7ff0 value;

    void SetSInt32(int32_t v) {
        flags = (flags & 0xffffffe2u) | 2u;
        VU_1422c7ff0 vu(v);
        value = vu;
    }
};

struct VM_1422c7ff0 { uint8_t pad00[0xa8]; bool exception; };
struct BaseA_1422c7ff0 { void* a; };
struct BaseB_1422c7ff0 { void* b; };
struct Obj_1422c7ff0 : BaseA_1422c7ff0, BaseB_1422c7ff0 {};

typedef void (Obj_1422c7ff0::*Method_1422c7ff0)(int32_t&, uint32_t, int32_t);
extern "C" Method_1422c7ff0 AS3_ThunkFunc2_Method_29;
extern "C" CheckResult_1422c7ff0* AS3_Value_Convert2Int32(const Value_1422c7ff0* self, CheckResult_1422c7ff0* outRet, int32_t* outVal);
extern "C" CheckResult_1422c7ff0* AS3_Value_Convert2UInt32(const Value_1422c7ff0* self, CheckResult_1422c7ff0* outRet, uint32_t* outVal);

struct CallState_1422c7ff0 {
    VM_1422c7ff0& vm;
    Value_1422c7ff0& result;
    int32_t resVal;
    uint32_t pad14;
    uint32_t a1;
    uint32_t pad1c;
    int32_t a2;
    CallState_1422c7ff0(VM_1422c7ff0& v, Value_1422c7ff0& r) : vm(v), result(r), resVal(0), a1(0) {}
    ~CallState_1422c7ff0() {
        if (!vm.exception) {
            result.SetSInt32(resVal);
        }
    }
};

// Dispatches a 2-argument Scaleform AS3 method returning a 32-bit integer.
// src: PC_PDB_2019 0x1422c7ff0
void Func_1422c7ff0(
    const void* ti,
    VM_1422c7ff0& vm,
    const Value_1422c7ff0& selfVal,
    Value_1422c7ff0& result,
    uint32_t argc,
    const Value_1422c7ff0* argv)
{
    (void)ti;
    Obj_1422c7ff0* obj = reinterpret_cast<Obj_1422c7ff0*>(selfVal.value.raw0);
    CallState_1422c7ff0 st(vm, result);
    if (argc > 0) {
        CheckResult_1422c7ff0 cr;
        AS3_Value_Convert2UInt32(&argv[0], &cr, &st.a1);
    }
    st.a2 = 0x7fffffff;
    if (!vm.exception) {
        if (argc > 1) {
            CheckResult_1422c7ff0 cr;
            AS3_Value_Convert2Int32(&argv[1], &cr, &st.a2);
        }
        if (!vm.exception) {
            (obj->*AS3_ThunkFunc2_Method_29)(st.resVal, st.a1, st.a2);
        }
    }
}
}   // namespace f4m_1422c7ff0

// @f4 0x1422c80e0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,11,bool,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Value const &>::Func   as3_marshalling.h:2653
namespace f4m_1422c80f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct VU_1422c80f0 {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    VU_1422c80f0() {}
    explicit VU_1422c80f0(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c80f0 value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetRet(bool v) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = VU_1422c80f0(v);
    }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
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

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422c80f0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c80f0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c80f0 {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c80f0 AS3_ThunkFunc2_Method_30;

static inline Scaleform::GFx::AS3::Value GetDef1_1422c80f0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c80f0() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c80f0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c80f0 {
    VM_1422c80f0* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0_1422c80f0(VM_1422c80f0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0_1422c80f0() {
        if (!vm->ExceptionThrown) {
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2_1422c80f0 : public UnboxArgV0_1422c80f0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c80f0(VM_1422c80f0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c80f0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c80f0 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c80f0(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c80f0
void AS3_ThunkFunc2_Func_19(
    const void*,
    VM_1422c80f0& vm,
    const ThunkInfo_1422c80f0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c80f0 defs(PassRef_1422c80f0(GetDef1_1422c80f0()), PassRef_1422c80f0(GetDef2_1422c80f0()));
    UnboxArgV2_1422c80f0 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc2_Method_30.adj;
        AS3_ThunkFunc2_Method_30.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c80f0

// @f4 0x1422c8370
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint,14,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>,Scaleform::GFx::AS3::Value const &   as3_marshalling.h:2653
namespace f4m_1422c8380 {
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

struct Obj_1422c8380 : public RefCountBaseGC<328> {};

struct VU_1422c8380 {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c8380 value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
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
extern "C" void AS3_Value_AssignUnsafe(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c8380* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct ThunkInfo_1422c8380 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c8380 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c8380 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c8380>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c8380 AS3_ThunkFunc2_Method_31;

static inline void AssignSPtr_1422c8380(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c8380> p) {
    AS3_Value_AssignUnsafe(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1_1422c8380() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1422c8380() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422c8380(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c8380 {
    VM_1422c8380* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c8380> arg;

    UnboxArgV0_1422c8380(VM_1422c8380& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c8380() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c8380(r, arg);
        }
    }
};

struct UnboxArgV2_1422c8380 : public UnboxArgV0_1422c8380 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1422c8380(VM_1422c8380& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1422c8380(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1422c8380 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1422c8380(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c8380
void AS3_ThunkFunc2_Func_20(
    const void*,
    VM_1422c8380& vm,
    const ThunkInfo_1422c8380& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1422c8380 defs(PassRef_1422c8380(GetDef1_1422c8380()), PassRef_1422c8380(GetDef2_1422c8380()));
    UnboxArgV2_1422c8380 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc2_Method_31.adj;
        AS3_ThunkFunc2_Method_31.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1422c8380

// @f4 0x1422c9140
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::GetProperty   as3_obj_vec_vector_string.cpp:342
namespace f4m_1422c9150 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint64_t f00[3];
    uint32_t RefCount;
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
    __forceinline ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;
    __forceinline CheckResult(bool r) { Result = r; }
    __forceinline operator bool() const { return Result; }
};

class Multiname;

class Value {
public:
    uint64_t f00[4];
    void Assign(ASStringNode* n);
    void Assign(const Value& v);
};

class VM {
public:
    enum ErrorID {
        eOutOfRangeError = 0x465
    };
    class Error {
    public:
        int32_t ID;
        ASString Message;
        Error(ErrorID id, VM& vm);
    };
    void ThrowSecurityError(const Error& e);
};

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

struct InstTraits_GP {
    uint64_t f00[0x10];
    VM* pVM;
};

class Object {
public:
    uint64_t f00[4];
    InstTraits_GP* pTraits;
    uint64_t f30[2];

    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
};

struct VectorObj_GP : public Object {
    uint64_t vbaseVtable;
    bool Fixed;
    VM* pVM;
    ASStringNode** Data;
    size_t Size;

    CheckResult fl_vec_Vector_String_GetProperty(const Multiname& prop_name, Value& value);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform



Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorObj_GP::fl_vec_Vector_String_GetProperty(
    const Multiname& prop_name,
    Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        if (ind < static_cast<unsigned long>(Size)) {
            value.Assign(Data[ind]);
            return CheckResult(true);
        }
        VM& vm = *pTraits->pVM;
        vm.ThrowSecurityError(VM::Error(VM::eOutOfRangeError, vm));
        return CheckResult(false);
    }
    return Object::GetProperty(prop_name, value);
}
}   // namespace f4m_1422c9150

// @f4 0x1422c9200
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::GetProperty   as3_obj_vec_vector_double.cpp:342
namespace f4m_1422c9210 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint64_t f00[3];
    uint32_t RefCount;
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
    __forceinline ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;
    __forceinline CheckResult(bool r) { Result = r; }
    __forceinline operator bool() const { return Result; }
};

class Multiname;

class Value {
public:
    uint64_t f00[4];
    void Assign(ASStringNode* n);
    void Assign(const Value& v);
};

class VM {
public:
    enum ErrorID {
        eOutOfRangeError = 0x465
    };
    class Error {
    public:
        int32_t ID;
        ASString Message;
        Error(ErrorID id, VM& vm);
    };
    void ThrowSecurityError(const Error& e);
};

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

struct InstTraits_GP {
    uint64_t f00[0x10];
    VM* pVM;
};

class Object {
public:
    uint64_t f00[4];
    InstTraits_GP* pTraits;
    uint64_t f30[2];

    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
};

struct VectorObj_GP : public Object {
    uint64_t vbaseVtable;
    bool Fixed;
    VM* pVM;
    double* Data;
    size_t Size;

    CheckResult fl_vec_Vector_double_GetProperty(const Multiname& prop_name, Value& value);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern "C" void fl_vec_Vector_double_Get(const void* self, unsigned long ind, Scaleform::GFx::AS3::Value& v);

Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorObj_GP::fl_vec_Vector_double_GetProperty(
    const Multiname& prop_name,
    Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        if (ind < static_cast<unsigned long>(Size)) {
            fl_vec_Vector_double_Get(this, ind, value);
            return CheckResult(true);
        }
        VM& vm = *pTraits->pVM;
        vm.ThrowSecurityError(VM::Error(VM::eOutOfRangeError, vm));
        return CheckResult(false);
    }
    return Object::GetProperty(prop_name, value);
}
}   // namespace f4m_1422c9210

// @f4 0x1422c92c0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::GetProperty   as3_obj_vec_vector_int.cpp:342
namespace f4m_1422c92d0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint64_t f00[3];
    uint32_t RefCount;
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
    __forceinline ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;
    __forceinline CheckResult(bool r) { Result = r; }
    __forceinline operator bool() const { return Result; }
};

class Multiname;

class Value {
public:
    uint64_t f00[4];
    void Assign(ASStringNode* n);
    void Assign(const Value& v);
};

class VM {
public:
    enum ErrorID {
        eOutOfRangeError = 0x465
    };
    class Error {
    public:
        int32_t ID;
        ASString Message;
        Error(ErrorID id, VM& vm);
    };
    void ThrowSecurityError(const Error& e);
};

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

struct InstTraits_GP {
    uint64_t f00[0x10];
    VM* pVM;
};

class Object {
public:
    uint64_t f00[4];
    InstTraits_GP* pTraits;
    uint64_t f30[2];

    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
};

struct VectorObj_GP : public Object {
    uint64_t vbaseVtable;
    bool Fixed;
    VM* pVM;
    long* Data;
    size_t Size;

    CheckResult fl_vec_Vector_int_GetProperty(const Multiname& prop_name, Value& value);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern "C" void fl_vec_Vector_int_Get(const void* self, unsigned long ind, Scaleform::GFx::AS3::Value& v);

Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorObj_GP::fl_vec_Vector_int_GetProperty(
    const Multiname& prop_name,
    Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        if (ind < static_cast<unsigned long>(Size)) {
            fl_vec_Vector_int_Get(this, ind, value);
            return CheckResult(true);
        }
        VM& vm = *pTraits->pVM;
        vm.ThrowSecurityError(VM::Error(VM::eOutOfRangeError, vm));
        return CheckResult(false);
    }
    return Object::GetProperty(prop_name, value);
}
}   // namespace f4m_1422c92d0

// @f4 0x1422c9380
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::GetProperty   as3_obj_vec_vector_object.cpp:359
namespace f4m_1422c9390 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint64_t f00[3];
    uint32_t RefCount;
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
    __forceinline ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;
    __forceinline CheckResult(bool r) { Result = r; }
    __forceinline operator bool() const { return Result; }
};

class Multiname;

class Value {
public:
    uint64_t f00[4];
    void Assign(ASStringNode* n);
    void Assign(const Value& v);
};

class VM {
public:
    enum ErrorID {
        eOutOfRangeError = 0x465
    };
    class Error {
    public:
        int32_t ID;
        ASString Message;
        Error(ErrorID id, VM& vm);
    };
    void ThrowSecurityError(const Error& e);
};

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

struct InstTraits_GP {
    uint64_t f00[0x10];
    VM* pVM;
};

class Object {
public:
    uint64_t f00[4];
    InstTraits_GP* pTraits;
    uint64_t f30[2];

    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
};

struct VectorObj_GP : public Object {
    uint64_t vbaseVtable;
    bool Fixed;
    VM* pVM;
    Value* Data;
    size_t Size;

    CheckResult fl_vec_Vector_object_GetProperty(const Multiname& prop_name, Value& value);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform



Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorObj_GP::fl_vec_Vector_object_GetProperty(
    const Multiname& prop_name,
    Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        if (ind < static_cast<unsigned long>(Size)) {
            value.Assign(Data[ind]);
            return CheckResult(true);
        }
        VM& vm = *pTraits->pVM;
        vm.ThrowSecurityError(VM::Error(VM::eOutOfRangeError, vm));
        return CheckResult(false);
    }
    return Object::GetProperty(prop_name, value);
}
}   // namespace f4m_1422c9390

// @f4 0x1422c9440
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::GetProperty   as3_obj_vec_vector_uint.cpp:342
namespace f4m_1422c9450 {
// src: PC_PDB_2019 0x1422c9450
//
// Reads one element of a Vector.<uint> by property name. A numeric name inside
// the vector reads the element, one outside it throws, anything else is left to
// the ordinary object property lookup.

namespace Scaleform { namespace GFx {

// The shared block behind a string. The number of strings still pointing at it
// sits at +0x18.
class ASStringNode
{
public:
    char*     pText;      // +0x00
    void*     pPool;      // +0x08
    uintptr_t Size;       // +0x10
    int       RefCount;   // +0x18
    int       Length;     // +0x1c
    void*     pExtra;     // +0x20

    void ReleaseNode();

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

// A string: one counted reference to a shared node.
class ASString
{
public:
    ASStringNode* pNode;   // +0x00

    ~ASString()
    {
        pNode->Release();
    }
};

}}

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;
class Multiname;

// What a property or conversion reports: nothing but a flag.
class CheckResult
{
public:
    bool Result;   // +0x00

    CheckResult(bool result) : Result(result) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
};

class VM;

// The machine an ActionScript program runs on.
class VM
{
public:
    enum ErrorID
    {
        kVectorRangeError = 0x465
    };

    // An error on its way to the handler: the id and the message built from it.
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID                      Code;      // +0x00
        Scaleform::GFx::ASString     Message;   // +0x08
    };

    void ThrowSecurityError(const Error& error);
};

// The runtime's global object; it is the machine's own base.
class Global : public VM
{
};

// The traits of an object: the global object they belong to sits at +0x80.
class Traits
{
public:
    const void* vfptr;    // +0x00
    void*       unk08;
    void*       unk10;
    void*       unk18;
    void*       unk20;
    void*       unk28;
    void*       unk30;
    void*       unk38;
    void*       unk40;
    void*       unk48;
    void*       unk50;
    void*       unk58;
    void*       unk60;
    void*       unk68;
    void*       unk70;
    void*       unk78;
    Global*     pGlobal;  // +0x80
};

// The base of every ActionScript object: a reference count, its traits, and
// the property operations it supports.
class Object
{
public:
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);

    VM& GetVM() const
    {
        return *pTraits->pGlobal;
    }

    void*   unk08;         // +0x08
    void*   unk10;
    void*   unk18;
    void*   unk20;
    Traits* pTraits;       // +0x28
};

// The element index a numeric property name stands for.
CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

namespace Instances {

namespace fl
{
class Object : public Scaleform::GFx::AS3::Object
{
public:
    void* unk30;
    void* unk38;
};
}

namespace fl_vec
{

// The storage of a vector: the elements, how many of them are used, and how
// many fit.
template <class T>
class VectorBase
{
public:
    T* GetData() const
    {
        return pData;
    }

    unsigned GetSize() const
    {
        return Size;
    }

    void*    unk00;
    void*    unk08;
    void*    unk10;
    T*       pData;      // +0x18
    unsigned Size;       // +0x20
    unsigned Capacity;   // +0x24
    void*    unk28;
    void*    unk30;
};

class Vector_uint : public fl::Object
{
public:
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);

    void Get(unsigned long ind, Value& value) const;

    VectorBase<unsigned long> V;   // +0x40
};

CheckResult Vector_uint::GetProperty(const Multiname& prop_name, Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind).Result)
    {
        if (ind < V.GetSize())
        {
            Get(ind, value);
            return CheckResult(true);
        }

        VM& vm = GetVM();
        vm.ThrowSecurityError(VM::Error(VM::kVectorRangeError, vm));
        return CheckResult(false);
    }
    return Object::GetProperty(prop_name, value);
}

}

}

} } }
}   // namespace f4m_1422c9450

// @f4 0x1422ca170
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Insert   as3_obj_vec_vectorbase.h:947
namespace f4m_1422ca180 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags;
    uint64_t Bonus;
    uint64_t V1;
    uint64_t V2;

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), V1(other.V1), V2(other.V2)
    {
        other.AddRef();
    }

    ~Value()
    {
        Release();
    }

private:
    void AddRef() const {
        int f = static_cast<int>(Flags);
        if ((f & 0x1f) > 9) {
            if (static_cast<uint8_t>(static_cast<uint32_t>(f) >> 9) & 1) {
                AddRefWeakRef();
            } else {
                AddRefInternal();
            }
        }
    }

    void Release() {
        int f = static_cast<int>(Flags);
        if ((f & 0x1f) > 9) {
            if (static_cast<uint8_t>(static_cast<uint32_t>(f) >> 9) & 1) {
                ReleaseWeakRef();
            } else {
                ReleaseInternal();
            }
        }
    }

    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();
    void ReleaseInternal();
};

class ArrayBase {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

} // namespace AS3
} // namespace GFx

struct ArrayDefaultPolicy {};

template <class T, int SID>
struct AllocatorDH {};

template <class T, class Alloc, class SizePolicy>
struct ArrayDataDH {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

template <class ArrayData>
class ArrayBase {
public:
    ArrayData Data;
    void InsertAt(unsigned __int64 index, const GFx::AS3::Value& val);
};

template <class T, int SID, class SizePolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
};

namespace GFx {
namespace AS3 {

template <class T>
class VectorBase : public ArrayBase {
protected:
    Scaleform::ArrayDH<T, 2, Scaleform::ArrayDefaultPolicy> ValueA;

    void Insert(unsigned __int64 pos, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1422ca180
template <>
void VectorBase<Value>::Insert(unsigned __int64 pos, unsigned int argc, const Value* argv)
{
    for (unsigned __int64 i = 0; i < argc; ++i) {
        ValueA.InsertAt(pos + i, Value(argv[i]));
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422ca180

// @f4 0x1422ca7b0
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::AS3::Value,Scaleform::AllocatorDH<Scaleform::GFx::AS3::Value,2>,Scaleform::ArrayDefaultPolicy> >::InsertMultipleAt   sf_array.h:613
namespace f4m_1422ca7c0 {
// Scaleform is built against the static C runtime: memmove is called directly, not through the import table, so this
// unit declares it itself instead of including the CRT headers (f4_common.h includes <string.h>, whose dllimport
// declaration gives the import-table call). Placement new is declared here for the same reason.
extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

inline void* __cdecl operator new(size_t, void* where) { return where; }
inline void __cdecl operator delete(void*, void*) {}

// Scaleform array (SF_Array.h): inserting several copies of one value; later elements move up.
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { ++RefCount; }
    void Release() const;

    mutable int RefCount;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T>
struct ConstructorMov
{
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorGH : ConstructorMov<T>
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) {}
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void Destruct(T*) {}
    static void DestructArray(T*, UPInt) {}
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorLH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void Clear() { Data.ResizeNoConstruct(&Data, 0); }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    void InsertAt(UPInt index, const ValueType& val)
    {
        Data.Resize(Data.Size + 1);
        if (index < Data.Size - 1)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);
        }
        ArrayData::AllocatorType::Construct(Data.Data + index, val);
    }

    void InsertMultipleAt(UPInt index, UPInt num, const ValueType& val)
    {
        Data.Resize(Data.Size + num);
        if (index < Data.Size - num)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + num, Data.Data + index, Data.Size - num - index);
        }
        for (UPInt i = 0; i < num; ++i)
            ArrayData::AllocatorType::Construct(Data.Data + index + i, val);
    }

    void RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::Destruct(Data.Data + index);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + 1, Data.Size - 1 - index);
            --Data.Size;
        }
    }

    void RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::DestructArray(Data.Data + index, num);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + num, Data.Size - num - index);
            Data.Size -= num;
        }
    }

    ArrayData Data;
};

namespace GFx { namespace AS3 {
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kThunk = 9
    };
    enum
    {
        kKindMask = 0x1F,
        kWeakRef = 0x200
    };

    struct VU
    {
        UPInt First;   // the value union, copied as two words
        UPInt Second;
    };

    Value() : Flags(kUndefined), pWeakProxy(0) {}
    Value(const Value& other) : Flags(other.Flags), pWeakProxy(other.pWeakProxy), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunk; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();   // ReleaseInternal; the shared symbol list does not name it

public:
    unsigned Flags;
    void* pWeakProxy;
    VU value;
};

namespace Instances { namespace fl_events {
class EventDispatcher
{
public:
    struct Listener
    {
        Listener() : Priority(0) {}

        int Priority;
        Value mValue;
    };
};
} }
} }

// src: PC_PDB_2019 0x1422ca7c0
template void ArrayBase<ArrayDataDH<GFx::AS3::Value, AllocatorDH<GFx::AS3::Value, 2>, ArrayDefaultPolicy> >::InsertMultipleAt(UPInt index, UPInt num, const ValueType& val);

}
}   // namespace f4m_1422ca7c0

// @f4 0x1422cbf30
// Scaleform::GFx::AS3::VectorBase<double>::PushBack   as3_obj_vec_vectorbase.h:606
namespace f4m_1422cbf40 {
extern "C" void AS3_Value_ReleaseWeakRef(void* v);
extern "C" void AS3_Value_ReleaseInternal(void* v);
extern "C" void Scaleform_ArrayDataBase_Reserve(void* arr, const void* heap, size_t newCap);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint64_t f00[3];
    uint32_t RefCount;
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
    __forceinline ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
};

namespace AS3 {

class Value {
public:
    struct FlagBits {
        uint32_t Kind : 5;
        uint32_t Unused : 4;
        uint32_t WeakRef : 1;
    };
    union {
        uint32_t Flags;
        FlagBits Bits;
    };
    uint32_t Pad04;
    void* Bonus;
    union {
        long i32;
        unsigned long u32;
        double f64;
        void* ptr;
    } value;
    uint64_t Extra;

    __forceinline Value() : Flags(0), Bonus(nullptr) {}
    __forceinline ~Value()
    {
        uint32_t f = Flags;
        if (static_cast<int>(f & 0x1F) > 9) {
            if (static_cast<uint8_t>(f >> 9) & 1) {
                AS3_Value_ReleaseWeakRef(this);
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 0x40A,
        eFixedRangeError = 0x466
    };
    class Error {
    public:
        int32_t ID;
        ASString Message;
        Error(ErrorID id, VM& vm);
    };
    void ThrowSecurityError(const Error& e);
    void ThrowUninitializedError(const Error& e);
};

namespace ClassTraits {
class Traits {
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual bool Coerce(const Value& value, Value& result) const;
};
} // namespace ClassTraits

struct ArrayDataDH_PB {
    double* Data;
    size_t Size;
    size_t Capacity;
    const void* pHeap;

    __forceinline void ResizeNoConstruct(size_t newSize)
    {
        size_t oldSize = Size;
        const void* heap = pHeap;
        if (newSize < oldSize) {
            if (newSize < (Capacity >> 1)) {
                Scaleform_ArrayDataBase_Reserve(this, heap, newSize);
            }
        } else if (newSize > Capacity) {
            Scaleform_ArrayDataBase_Reserve(this, heap, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    __forceinline void PushBack(double val)
    {
        ResizeNoConstruct(Size + 1);
        ::new (Data + Size - 1) double(val);
    }
};

template <typename T>
class VectorBase {
public:
    uint64_t vtable;
    bool Fixed;
    VM* pVM;
    ArrayDataDH_PB V;

    void PushBack(unsigned int argc, const Value* argv, const ClassTraits::Traits& tr);
};

template <>
void VectorBase<double>::PushBack(unsigned int argc, const Value* argv, const ClassTraits::Traits& tr)
{
    if (Fixed) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eFixedRangeError, vm));
    }
    if (Fixed) {
        return;
    }

    for (unsigned int i = 0; i < argc; ++i) {
        Value v;
        if (!tr.Coerce(argv[i], v)) {
            VM& vm = *pVM;
            vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
            return;
        }
        V.PushBack(v.value.f64);
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422cbf40

// @f4 0x1422cc100
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::PushBack   as3_obj_vec_vectorbase.h:598
namespace f4m_1422cc110 {
// src: PDB 1.10.155

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(const Ptr<T>& o) {
        if (o.pObject) {
            ++o.pObject->RefCount;
        }
        pObject = o.pObject;
    }
};
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void PushBack_1422cc110(const T& v);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::PushBack_1422cc110(
    const Scaleform::Ptr<Scaleform::GFx::ASStringNode>& v)
{
    if (!CheckFixed()) {
        return;
    }
    V.PushBack(v);
}
}   // namespace f4m_1422cc110

// @f4 0x1422cc1a0
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::PushBack   as3_obj_vec_vectorbase.h:606
namespace f4m_1422cc1b0 {
// src: PDB 1.10.155

extern "C" void AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) : pObject(p) {
        if (pObject) {
            ++pObject->RefCount;
        }
    }
    __forceinline Ptr(const Ptr<T>& o) {
        if (o.pObject) {
            ++o.pObject->RefCount;
        }
        pObject = o.pObject;
    }
    __forceinline ~Ptr() {
        T* old = pObject;
        if (old) {
            if (--old->RefCount == 0) {
                old->ReleaseNode();
            }
        }
    }
};
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class Value {
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    ASStringNode* VStr;
    uint64_t unk18;

    __forceinline Value() : Flags(0), Bonus(0) {}
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
};
namespace ClassTraits {
class Traits {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual bool CoerceValue(const Value& value, Value& result) const;
};
}
class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 0x40a,
        eVectorFixedError = 0x466
    };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
    void ThrowUninitializedError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void PushBack_1422cc1b0(unsigned argc, const Value* argv, const ClassTraits::Traits& tr);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::PushBack_1422cc1b0(
    unsigned argc, const Value* argv, const ClassTraits::Traits& tr)
{
    if (!CheckFixed()) {
        return;
    }
    for (unsigned i = 0; i < argc; ++i) {
        Value val;
        if (!tr.CoerceValue(argv[i], val)) {
            VM& vm = *pVM;
            vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
            return;
        }
        V.PushBack(Ptr<GFx::ASStringNode>(val.VStr));
    }
}
}   // namespace f4m_1422cc1b0

// @f4 0x1422cc3c0
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::PushBack   as3_obj_vec_vectorbase.h:606
namespace f4m_1422cc3d0 {
// src: PDB 1.10.155

extern "C" void AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class Value {
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    uint64_t V1;
    uint64_t V2;

    __forceinline Value() : Flags(0), Bonus(0) {}
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
};
namespace ClassTraits {
class Traits {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual bool CoerceValue(const Value& value, Value& result) const;
};
}
class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 0x40a,
        eVectorFixedError = 0x466
    };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
    void ThrowUninitializedError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
protected:
    void PushBackUnsafe(const Value& v);
public:
    void PushBack_1422cc3d0(unsigned argc, const Value* argv, const ClassTraits::Traits& tr);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::PushBack_1422cc3d0(
    unsigned argc, const Value* argv, const ClassTraits::Traits& tr)
{
    if (!CheckFixed()) {
        return;
    }
    for (unsigned i = 0; i < argc; ++i) {
        Value val;
        if (!tr.CoerceValue(argv[i], val)) {
            VM& vm = *pVM;
            vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
            return;
        }
        PushBackUnsafe(val);
    }
}
}   // namespace f4m_1422cc3d0

// @f4 0x1422cc5e0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::PushBack   as3_obj_vec_vector_uint.h:116
namespace f4m_1422cc5f0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int Stat>
struct AllocatorDH {};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;
    UPInt Size;
    SizePolicy Policy;
    void Reserve(const void* pheapAddr, UPInt newCapacity);
};

template <class T, int N, class SizePolicy>
struct ArrayDH : ArrayDataBase<T, AllocatorDH<T, N>, SizePolicy> {
    void* pHeap;

    void PushBack(const T& val)
    {
        void* pheap = pHeap;
        UPInt oldSize = this->Size;
        UPInt newSize = oldSize + 1;
        if (newSize < oldSize)
        {
            if (newSize < (this->Policy.Capacity >> 1))
                this->Reserve(pheap, newSize);
        }
        else if (newSize > this->Policy.Capacity)
        {
            this->Reserve(pheap, newSize + (newSize >> 2));
        }
        this->Size = newSize;
        T* p = this->Data + newSize - 1;
        if (p)
            *p = val;
    }
};

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

class ASString
{
public:
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    ASStringNode* pNode;
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eVectorFixedError = 0x466 };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ErrorID ID;
        ASString Message;       // 0x08
    };

    void ThrowSecurityError(const Error& err);
};

template <class T>
class VectorBase
{
public:
    bool CheckFixed()
    {
        if (Fixed)
        {
            VM& vm = VMRef;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return Fixed;
    }

    void* vptr;
    bool Fixed;             // 0x08
    VM& VMRef;              // 0x10
    ArrayDH<T, 2, ArrayDefaultPolicy> Data;     // 0x18
};

namespace Instances {

namespace fl {
class Object
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    char pad[0x40 - 8];
};
}

namespace fl_vec {

class Vector_uint : public fl::Object
{
public:
    void PushBack(unsigned long v);

    VectorBase<unsigned long> V;    // 0x40
};

// src: PC_PDB_2019 0x1422cc5f0
void Vector_uint::PushBack(unsigned long v)
{
    if (!V.CheckFixed())
        V.Data.PushBack(v);
}

}}}}}
}   // namespace f4m_1422cc5f0

// @f4 0x1422cc890
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::PushBackUnsafe   as3_obj_vec_vectorbase.h:963
namespace f4m_1422cc8a0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;
struct ArrayDefaultPolicy { UPInt Capacity; };
class MemoryHeap;

template<class T, int Stat> struct AllocatorDH {};

template<class T, class Allocator, class Policy>
class ArrayDataBase
{
public:
    void ResizeNoConstruct(const void* heap, UPInt size);
    T* Data;
    UPInt Size;
    Policy SizePolicy;
};

template<class T, int Stat, class Policy>
class ArrayDH : public ArrayDataBase<T, AllocatorDH<T, Stat>, Policy>
{
public:
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        new (this->Data + (this->Size - 1)) T(val);
    }
    MemoryHeap* pHeap;
};

namespace GFx { namespace AS3 {

class Value;
void AS3_Value_ReleaseInternal(Value* apValue);

class Value
{
public:
    Value(const Value& src) : Flags(src.Flags), Bonus(src.Bonus), value(src.value)
    {
        if (src.IsRefCounted())
        {
            if (src.IsWeakRef())
                src.AddRefWeakRef();
            else
                src.AddRefInternal();
        }
    }
    ~Value()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }

    enum KindType { kLastValueKind = 9 };  // kinds above this one hold a reference

    KindType GetKind() const { return (KindType)(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    bool IsRefCounted() const { return GetKind() > kLastValueKind; }

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();

    unsigned long Flags;
    struct Extra { void* pFirst; } Bonus;
    struct VU { void* First; void* Second; } value;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    void* uiUnknown08;  // meaning unknown
    void* uiUnknown10;  // meaning unknown
};

template<class T>
class VectorBase : public ArrayBase
{
protected:
    void PushBackUnsafe(const T& v);
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
};

// src: PC_PDB_2019 0x1422cc8a0
template<class T>
void VectorBase<T>::PushBackUnsafe(const T& v)
{
    T tmp(v);
    ValueA.PushBack(tmp);
}

template class VectorBase<Value>;

}}}
}   // namespace f4m_1422cc8a0

// @f4 0x1422cd8a0
// Scaleform::GFx::AS3::VectorBase<long>::Resize   as3_obj_vec_vectorbase.h:402
namespace f4m_1422cd8b0 {
// src: PC_PDB_2019 0x1422cd8b0 (Scaleform/GFx/AS3/Obj/Vec/AS3_Obj_Vec_All.cpp)

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {
};

// src: Scaleform SDK (ArrayDataDH)
template <class T, class Allocator, class SizePolicy>
class ArrayDataDH {
public:
    void Resize(UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
    const void* pHeap;
};

// src: Scaleform SDK (ArrayDH)
template <class T, int SID, class SizePolicy>
class ArrayDH {
public:
    typedef ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> BaseType;

    UPInt GetSize() const { return Data.Size; }
    void Resize(UPInt newSize) { Data.Resize(newSize); }
    T& operator[](UPInt index) { return Data.Data[index]; }

    BaseType Data;
};

namespace GFx {

struct ASStringNode {
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class VM {
public:
    enum ErrorID {
        eVectorFixedError = 1126
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        int ID;
        ASString Message;
    };

    void ThrowSecurityError(const Error& e);   // 0x1420d87c0, the name the shared symbols give this address
};

// src: PC_PDB_2019 (Scaleform::GFx::AS3::CheckResult)
class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

// src: Scaleform SDK (AS3 ArrayBase)
class ArrayBase {
public:
    VM& GetVM() const { return *pVM; }

    bool CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* vtable;   // 00
    bool Fixed;     // 08
    VM* pVM;        // 10
};

// src: Scaleform SDK (AS3 VectorBase<T>)
template <class T>
class VectorBase : public ArrayBase {
public:
    CheckResult Resize(UPInt newSise)
    {
        if (CheckFixed()) {
            UPInt i = ValueA.GetSize();
            ValueA.Resize(newSise);
            for (; i < newSise; ++i)
                ValueA[i] = T();
            return true;
        }
        return false;
    }

    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 18
};

template CheckResult VectorBase<long>::Resize(UPInt newSise);

}
}
}
}   // namespace f4m_1422cd8b0

// @f4 0x1422cda50
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Resize   as3_obj_vec_vectorbase.h:402
namespace f4m_1422cda60 {
// src: PDB 1.10.155

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr() : pObject(0) {}
    __forceinline Ptr(T* p) : pObject(p) {
        if (pObject) {
            ++pObject->RefCount;
        }
    }
    __forceinline Ptr<T>& operator=(const Ptr<T>& o) {
        if (o.pObject) {
            ++o.pObject->RefCount;
        }
        T* old = pObject;
        if (old) {
            if (--old->RefCount == 0) {
                old->ReleaseNode();
            }
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline ~Ptr() {
        T* old = pObject;
        if (old) {
            if (--old->RefCount == 0) {
                old->ReleaseNode();
            }
        }
    }
};
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void Resize(size_t newSize) {
        size_t oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize) {
            T* p = this->Data + oldSize;
            size_t cnt = newSize - oldSize;
            for (; cnt; --cnt, ++p) {
                ::new (p) T();
            }
        }
    }
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
struct StringManagerBuiltins {
    uint8_t unk00[0x68];
    ASStringNode NullNode;
};
struct StringManager {
    uint8_t unk00[0x208];
    StringManagerBuiltins* pBuiltins;
};
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class VM {
public:
    uint8_t unk00[0x10];
    StringManager* pStringManager;
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    CheckResult Resize_1422cda60(size_t newSize);
};
}
}
}

template <>
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::Resize_1422cda60(size_t newSize) {
    if (CheckFixed()) {
        size_t oldSize = V.Size;
        V.Resize(newSize);
        for (size_t i = oldSize; i < newSize; ++i) {
            V.Data[i] = Ptr<GFx::ASStringNode>(&pVM->pStringManager->pBuiltins->NullNode);
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1422cda60

// @f4 0x1422cdba0
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Resize   as3_obj_vec_vectorbase.h:402
namespace f4m_1422cdbb0 {
// src: PDB 1.10.155

extern "C" void AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
};
template <class ArrayData>
struct ArrayBase {
    ArrayData Data;
    void Resize(size_t newSize);
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
private:
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    uint64_t V1;
    uint64_t V2;

    static const Value& GetNull();
    void AddRefInternal() const;
    void Assign(const Value& other);
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , V1(other.V1)
        , V2(other.V2)
    {
        if (other.GetKind() > 9) {
            if (other.IsWeakRef()) {
                other.AddRefWeakRef();
            } else {
                other.AddRefInternal();
            }
        }
    }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
};
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayBase<ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    CheckResult Resize_1422cdbb0(size_t newSize);
};
}
}
}

template <>
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Resize_1422cdbb0(size_t newSize) {
    if (CheckFixed()) {
        size_t oldSize = V.Data.Size;
        V.Resize(newSize);
        for (size_t i = oldSize; i < newSize; ++i) {
            V.Data.Data[i].Assign(Value(Value::GetNull()));
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1422cdbb0

// @f4 0x1422ce0a0
// Scaleform::GFx::AS3::Classes::fl_vec::Vector::Resolve2Vector   as3_obj_vec_vector.cpp:53
namespace f4m_1422ce0b0 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Vec/AS3_Obj_Vec_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422ce0b0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
      void* operator new(UPInt sz, Scaleform::MemoryHeap* heap, int blocktype) { (blocktype); void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; }            void operator delete(void *p, Scaleform::MemoryHeap*, int) ;
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
public:
    typedef T                                                   ValueType;
private:
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
{
private:
    ValueType DefaultValue;
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
enum PickType { PickValue };
template <typename T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
    Pickable(T* p, PickType) : pV(p)
    {
        if (pV)
            pV->AddRef();
    }
public:
    T* GetPtr() const { return pV; }
private:
    T* pV;
};
template<class C>
class Ptr
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    void    Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
};
struct ASStringNodeHolder
{
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
public:
    ~ASString()
    {
        pNode->Release();
    }
    ASString    operator + (const char* str) const;
    ASString    operator + (const ASString& str) const;
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class VM;
class VMAppDomain;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    SPtr(const SPtr<ObjType>& other)
        : pObject(other.pObject)
    {
        AddRef();
    }
    ~SPtr()
    {
        Release();
    }
public:
    SPtr(Pickable<ObjType> v)
        : pObject(v.GetPtr())
    {
    }
public:
    ObjType* operator->() const
    {
        return pObject;
    }
    ObjType*  GetPtr() const
    {
        return pObject;
    }
    operator ObjType*() const
    {
        return pObject;
    }
private:
    void AddRef() const
    {
        if (pObject)
            pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
        {
            if ((Scaleform::UPInt)pObject & 1)
                pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
namespace Abc
{
    class MbiInd
    {
    };
}
}}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class GlobalObject;
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
typedef ValueArrayDH    ScopeStackType;
typedef ArrayLH<Instances::fl::GlobalObject*> TGlobalObjects;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
    template <typename T> friend class SPtr;
    template <typename T> friend class Scaleform::Pickable;
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    enum
    {
        Flag_InRootList     = 0x80000000u,
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_DeleteLast     = 0x8000000,
        Flag_HasWeakRef     = 0x4000000,
        Flag_HasFinalize    = 0x2000000,
        Flag_InList         = 0x1000000,
        Flag_DelayedRelease = 0x0800000,
        Flag_ToBeFinalized  = 0x0400000,
        Mask_RefCount       = 0x03FFFFF
    };
    enum States
    {
        State_InUse     = 0,
        State_InCycle   = 1,
        State_Garbage   = 2,
        State_Root      = 3,
        State_Removed   = 4,
        State_TempInUse = 5
    };
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
    void Increment() const
    {
        ++RefCount;;
    }
    unsigned Decrement() const
    {;
        return ((--RefCount) & Mask_RefCount);
    }
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }
    void ReleaseInternal() const;
protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC() ;
private:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
private:
    void Release() const;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
template <int Stat>
inline
void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
    class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
    typedef ArrayLH_POD<UPInt, StatMV_VM_AbcFile_Mem>  TOpCode;
typedef const TOpCode::ValueType*   TOpCodeVTP;
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable;
class SlotInfo
{
};
}}}
namespace Scaleform {
template<class T> class AutoPtr
{
private:
    T*   pObject;
    bool Owner;
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
class NamespaceSet : public GASRefCountBase
{
};
enum BuiltinTraitsType
{
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_ByteArray,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_Vector_int,
    Traits_Vector_uint,
    Traits_Vector_double,
    Traits_Vector_String,
    Traits_Vector_object,
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch,
    Traits_DisplayObject_Begin,
    Traits_DisplayObject = Traits_DisplayObject_Begin,
    Traits_InteractiveObject,
    Traits_Shape,
    Traits_MorphShape,
    Traits_AVM1Movie,
    Traits_Bitmap,
    Traits_SimpleButton,
    Traits_DisplayObjectContainer,
    Traits_Sprite,
    Traits_MovieClip,
    Traits_Stage,
    Traits_Loader,
    Traits_DisplayObject_End
};
namespace Instances
{
    namespace fl
    {
        class GlobalObjectCPP;
    }
}
class Object : public GASRefCountBase
{
public:
    ASString GetName() const;
public:
    const Traits& GetTraits() const
    {
        return *pTraits;
    }
    VM& GetVM() const;
private:
    SPtr<Traits>    pTraits;
};
class Class : public Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
public:
    typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
    struct Pair
    {
    };
    typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
    UPInt           FirstOwnSlotNum;
    const Slots*    Parent;
    VArrayType      VArray;
    SetType         Set;
};
namespace ClassTraits
{
    class ClassClass;
    class Function;
}
class Traits : public GASRefCountBase, public Slots
{
public:
    virtual bool IsGlobal() const;
public:
    Class& AS3_Traits_GetConstructor_2();
    Class& GetClass()
    {
        return AS3_Traits_GetConstructor_2();
    }
    enum QNameFormat { qnfWithColons, qnfWithDot };
    virtual ASString GetName() const = 0;
    virtual ASString GetQualifiedName(QNameFormat f = qnfWithColons) const = 0;
public:
    virtual unsigned GetFixedMemSize() const;
public:
    VM& GetVM() const
    {
        return *pVM;
    }
    virtual VMAbcFile* GetFilePtr() const;
    VMAppDomain& GetAppDomain() const;
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
    SPtr<Class>         pConstructor;
    SPtr<const Traits>  pParent;
    mutable AutoPtr<VTable> pVTable;
    ScopeStackType      InitScope;
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    public:
        InstanceTraits::Traits& GetInstanceTraits() const
        {
            return *ITraits;
        }
    public:
        virtual ASString GetName() const;
        virtual ASString GetQualifiedName(QNameFormat f = qnfWithColons) const;
    private:
        SPtr<InstanceTraits::Traits> ITraits;
    };
}
inline
VM& Object::GetVM() const
{
    return GetTraits().GetVM();
}
inline
ASString Object::GetName() const
{
    return GetTraits().GetName();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
namespace ClassTraits { namespace fl
{
    class Object : public Traits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace ClassTraits { namespace fl_vec
{
    class Vector;
}}
namespace Classes { namespace fl_vec
{
    class Vector : public Class
    {
    public:
        const ClassTraits::Traits& Resolve2Vector(const ClassTraits::Traits& elem) const;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Function;
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Namespace : public GASRefCountBase
    {
    };
}}
namespace ClassTraits { namespace fl
{
    class Namespace : public fl::Object
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class FlashUI
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
public:
    typedef Value ValueType;
protected:
    ValueType*  pCurrent;
    ValueType*  pStack;
};
class ValueStack : public VSBase
{
public:
    struct Page
    {
    };
private:
    Page*   pCurrentPage;
    Page*   pReserved;
};
class VRFBase
{
public:
    typedef Value ValueType;
protected:
    UInt16      ReservedNum;
    ValueType*  pRF;
};
class ValueRegisterFile : public VRFBase
{
public:
    struct Page
    {
    };
private:
    UInt16      MaxAllocatedPageSize;
    Page*       pCurrentPage;
    Page*       pReserved;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace ClassTraits {
    namespace fl
    {
        class Boolean;
        class Number;
        class int_;
        class uint;
        class String;
        class Array;
        class Catch;
        class QName;
        class Domain;
    }
    namespace fl_vec
    {
        class Vector_int;
        class Vector_uint;
        class Vector_double;
        class Vector_String;
    }
    namespace fl_system
    {
        class ApplicationDomain;
    }
}
template<class C, int SID = Stat_Default_Mem>
class AbcMultinameHash
{
};
class VMFile : public GASRefCountBase
{
public:
    void RegisterLoadedClass(const SPtr<ClassTraits::Traits>& tr)
    {
        LoadedClasses.PushBack(tr);
    }
private:
    typedef HashLH<Abc::MbiInd, SPtr<InstanceTraits::Traits>, FixedSizeHash<Abc::MbiInd>, StatMV_VM_VMAbcFile_Mem> TActivationTraitsCache;
    VM& VMRef;
    SPtr<VMAppDomain> AppDomain;
    AbcMultinameHash<SPtr<Instances::fl::Namespace>, StatMV_VM_VMAbcFile_Mem> IntNamespaces;
    ArrayLH<SPtr<NamespaceSet>, StatMV_VM_VMAbcFile_Mem> IntNamespaceSets;
    ArrayLH<SPtr<ASStringNode>, StatMV_VM_VMAbcFile_Mem> IntStrings;
    TActivationTraitsCache ActivationTraitsCache;
    ArrayLH<SPtr<ClassTraits::Traits>, StatMV_VM_VMAbcFile_Mem> LoadedClasses;
};
class VMAbcFile : public VMFile
{
};
typedef ValueRegisterFile RegistersType;
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
private:
    bool                        ACopy;
    UPInt                       ScopeStackBaseInd;
    mutable Abc::TOpCodeVTP     CP;
    RegistersType*              pRegisterFile;
    MemoryHeap*                 pHeap;
    VMAbcFile*                  pFile;
    Abc::MbiInd                 MBIIndex;
    const ScopeStackType*       pSavedScope;
    const Traits*               OriginationTraits;
    ScopeStackType*             pScopeStack;
    Value*                      PrevInitialStackPos;
    SPtr<Instances::fl::Namespace>  DefXMLNamespace;
    Value*                          PrevFirstStackPos;
    Value                           Invoker;
};
class XMLSupport : public GASRefCountBase
{
};
namespace InstanceTraits
{
    namespace fl
    {
        class GlobalObject;
    }
}
class VMAppDomain : public GASRefCountBase
{
public:
    void AddClassTrait(const ASString& name, const Instances::fl::Namespace& ns, ClassTraits::Traits* val);
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();
public:
    const ClassTraits::Traits* GetRegisteredClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain);
public:
    typedef ValueStack OpStackType;
    typedef ArrayPagedCC<CallFrame, 6, 64, StatMV_VM_VM_Mem> CallStackType;
public:
    MemoryHeap* GetMemoryHeap() const
    {
        return MHeap;
    }
public:
    Instances::fl::Namespace& GetVectorNamespace() const
    {
        return *VectorNamespace;
    }
public:
    Instances::fl::GlobalObjectCPP& GetGlobalObjectCPP()
    {
        return *GlobalObject;
    }
private:
    class GCGuard
    {
    };
private:
    bool                Initialized;
    AS3::StringManager& StringManagerRef;
    GCGuard             GC;
    FlashUI&            UI;
    int                 InInitializer;
    MemoryHeap* const   MHeap;
    SPtr<XMLSupport>    XMLSupport_;
    OpStackType         OpStack;
    RegistersType       RegisterFile;
    ScopeStackType      ScopeStack;
    bool                HandleException;
    Value               ExceptionObj;
    TGlobalObjects      GlobalObjects;
    CallStackType       CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace>          PublicNamespace;
    SPtr<Instances::fl::Namespace>          AS3Namespace;
    SPtr<Instances::fl::Namespace>          VectorNamespace;
    SPtr<Instances::fl::Namespace>          ProxyNamespace;
    SPtr<Instances::fl::Namespace>          XMLNamespace;
    SPtr<ClassTraits::ClassClass>               TraitsClassClass;
    SPtr<ClassTraits::fl::Object>               TraitsObject;
    SPtr<ClassTraits::fl::Namespace>            TraitsNamespace;
    SPtr<ClassTraits::Function>                 TraitsFunction;
    SPtr<ClassTraits::fl::Boolean>              TraitsBoolean;
    SPtr<ClassTraits::fl::Number>               TraitsNumber;
    SPtr<ClassTraits::fl::int_>                 TraitsInt;
    SPtr<ClassTraits::fl::uint>                 TraitsUint;
    SPtr<ClassTraits::fl::String>               TraitsString;
    SPtr<ClassTraits::fl::Array>                TraitsArray;
    SPtr<ClassTraits::fl::QName>                TraitsQName;
    SPtr<ClassTraits::fl::Catch>                TraitsCatch;
    SPtr<ClassTraits::fl_vec::Vector>           TraitsVector;
    SPtr<ClassTraits::fl_vec::Vector_int>       TraitsVector_int;
    SPtr<ClassTraits::fl_vec::Vector_uint>      TraitsVector_uint;
    SPtr<ClassTraits::fl_vec::Vector_double>    TraitsVector_Number;
    SPtr<ClassTraits::fl_vec::Vector_String>    TraitsVector_String;
    SPtr<ClassTraits::fl_system::ApplicationDomain>    TraitsApplicationDomain;
    SPtr<ClassTraits::fl::Domain>               TraitsDomain;
    SPtr<InstanceTraits::Traits>        TraitsNull;
    SPtr<InstanceTraits::Traits>        TraitsVoid;
    SPtr<InstanceTraits::Function>      NoFunctionTraits;
    SPtr<Instances::fl::Namespace>      DefXMLNamespace;
    SPtr<InstanceTraits::fl::GlobalObject>  TraitaGlobalObject;
    SPtr<Instances::fl::GlobalObjectCPP>    GlobalObject;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class GlobalObject : public Instances::fl::Object
    {
    };
    class GlobalObjectCPP : public GlobalObject
    {
    public:
        const SlotInfo& AddFixedSlot(Class& cl, Pickable<const Namespace> ns, UPInt& index);
    };
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace ClassTraits { namespace fl_vec
{
    class Vector_object : public fl::Object
    {
    public:
        Vector_object(VM& vm, const ASString& n, const ClassTraits::Traits& ect);
        virtual void ForEachChild_GC(Collector* prcc, RefCountBaseGC<Mem_Stat>::GcOp op) const;
    private:
        SPtr<const ClassTraits::Traits> EnclosedClassTraits;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Classes { namespace fl_vec
{
    const ClassTraits::Traits& Vector::Resolve2Vector(const ClassTraits::Traits& elem) const
    {
        VM& vm = GetVM();
        const ASString name = GetName() + "$" + elem.GetQualifiedName();
        VMAppDomain& ad = elem.GetAppDomain();
        const ClassTraits::Traits* vctr = vm.GetRegisteredClassTraits(name, vm.GetVectorNamespace(), ad);
        if (vctr == 0)
        {
            SPtr<ClassTraits::Traits> tr = Pickable<ClassTraits::Traits>(new(vm.GetMemoryHeap(),StatMV_VM_CTraits_Mem) ClassTraits::fl_vec::Vector_object(vm, name, elem));
            VMFile* elemFile = elem.GetFilePtr();
            if (elemFile)
            {
                elemFile->RegisterLoadedClass(tr);
            }
            else
            {
                UPInt index = 0;
                Class& class_ = tr->GetInstanceTraits().GetClass();
                vm.GetGlobalObjectCPP().AddFixedSlot(class_, Pickable<const Instances::fl::Namespace>(&vm.GetVectorNamespace(), PickValue), index);
            }
            ad.AddClassTrait(name, vm.GetVectorNamespace(), tr.GetPtr());
            vctr = tr;
        }
        return *vctr;
    }
}}
}}}
}   // namespace f4m_1422ce0b0

// @f4 0x1422ce360
// Scaleform::GFx::AS3::VectorBase<long>::Set   as3_obj_vec_vectorbase.h:422
namespace f4m_1422ce370 {
// src: PDB 1.10.155

extern "C" void AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    void Resize(size_t newSize);
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    long VInt;
    uint8_t unk14[0x0c];

    __forceinline Value() : Flags(0), Bonus(0) {}
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
};
namespace ClassTraits {
class Traits {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual bool CoerceValue(const Value& value, Value& result) const;
};
}
class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 0x40a,
        eVectorRangeError = 0x465,
        eVectorFixedError = 0x466
    };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
    void ThrowUninitializedError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    __forceinline CheckResult ResizeInline(size_t newSize) {
        if (CheckFixed()) {
            size_t oldSize = V.Size;
            V.Resize(newSize);
            for (size_t i = oldSize; i < newSize; ++i) {
                V.Data[i] = 0;
            }
            return true;
        }
        return false;
    }
    CheckResult Set_1422ce370(uint32_t ind, const Value& v, const ClassTraits::Traits& tr);
};
}
}
}

template <>
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<long>::Set_1422ce370(
    uint32_t ind, const Value& v, const ClassTraits::Traits& tr)
{
    if (Fixed && ind >= static_cast<uint32_t>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind > static_cast<uint32_t>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind == static_cast<uint32_t>(V.Size)) {
        if (!ResizeInline(ind + 1)) {
            return false;
        }
    }
    Value coerced;
    if (!tr.CoerceValue(v, coerced)) {
        VM& vm = *pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
        return false;
    }
    V.Data[ind] = coerced.VInt;
    return true;
}
}   // namespace f4m_1422ce370

// @f4 0x1422ce520
// Scaleform::GFx::AS3::VectorBase<double>::Set   as3_obj_vec_vectorbase.h:422
namespace f4m_1422ce530 {
// src: PDB 1.10.155

extern "C" void AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    double VNumber;
    uint64_t unk18;

    __forceinline Value() : Flags(0), Bonus(0) {}
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
};
namespace ClassTraits {
class Traits {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual bool CoerceValue(const Value& value, Value& result) const;
};
}
class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 0x40a,
        eVectorRangeError = 0x465
    };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
    void ThrowUninitializedError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    CheckResult Resize(size_t newSize);
    CheckResult Set_1422ce530(uint32_t ind, const Value& v, const ClassTraits::Traits& tr);
};
}
}
}

template <>
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<double>::Set_1422ce530(
    uint32_t ind, const Value& v, const ClassTraits::Traits& tr)
{
    if (Fixed && ind >= static_cast<uint32_t>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind > static_cast<uint32_t>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind == static_cast<uint32_t>(V.Size)) {
        if (!Resize(ind + 1)) {
            return false;
        }
    }
    Value coerced;
    if (!tr.CoerceValue(v, coerced)) {
        VM& vm = *pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
        return false;
    }
    V.Data[ind] = coerced.VNumber;
    return true;
}
}   // namespace f4m_1422ce530

// @f4 0x1422ce650
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Set   as3_obj_vec_vectorbase.h:422
namespace f4m_1422ce660 {
// src: PDB 1.10.155

extern "C" void AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr<T>& operator=(T* p) {
        if (p) {
            ++p->RefCount;
        }
        T* old = pObject;
        if (old) {
            if (--old->RefCount == 0) {
                old->ReleaseNode();
            }
        }
        pObject = p;
        return *this;
    }
};
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    ASStringNode* VStr;
    uint64_t unk18;

    __forceinline Value() : Flags(0), Bonus(0) {}
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
};
namespace ClassTraits {
class Traits {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual bool CoerceValue(const Value& value, Value& result) const;
};
}
class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 0x40a,
        eVectorRangeError = 0x465
    };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
    void ThrowUninitializedError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    CheckResult Resize(size_t newSize);
    CheckResult Set_1422ce660(uint32_t ind, const Value& v, const ClassTraits::Traits& tr);
};
}
}
}

template <>
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::Set_1422ce660(
    uint32_t ind, const Value& v, const ClassTraits::Traits& tr)
{
    if (Fixed && ind >= static_cast<uint32_t>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind > static_cast<uint32_t>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind == static_cast<uint32_t>(V.Size)) {
        if (!Resize(ind + 1)) {
            return false;
        }
    }
    Value coerced;
    if (!tr.CoerceValue(v, coerced)) {
        VM& vm = *pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
        return false;
    }
    V.Data[ind] = coerced.VStr;
    return true;
}
}   // namespace f4m_1422ce660

// @f4 0x1422ce7a0
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Set   as3_obj_vec_vectorbase.h:422
namespace f4m_1422ce7b0 {
// src: PDB 1.10.155

extern "C" void AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    uint64_t V1;
    uint64_t V2;

    __forceinline Value() : Flags(0), Bonus(0) {}
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
};
namespace ClassTraits {
class Traits {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual bool CoerceValue(const Value& value, Value& result) const;
};
}
class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 0x40a,
        eVectorRangeError = 0x465
    };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
    void ThrowUninitializedError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    CheckResult Resize(size_t newSize);
    void SetUnsafe(unsigned long ind, const Value& v);
    CheckResult Set_1422ce7b0(unsigned long ind, const Value& v, const ClassTraits::Traits& tr);
};
}
}
}

template <>
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Set_1422ce7b0(
    unsigned long ind, const Value& v, const ClassTraits::Traits& tr)
{
    if (Fixed && ind >= static_cast<unsigned long>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind > static_cast<unsigned long>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind == static_cast<unsigned long>(V.Size)) {
        if (!Resize(ind + 1)) {
            return false;
        }
    }
    Value coerced;
    if (!tr.CoerceValue(v, coerced)) {
        VM& vm = *pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
        return false;
    }
    SetUnsafe(ind, coerced);
    return true;
}
}   // namespace f4m_1422ce7b0

// @f4 0x1422cee00
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::SetUnsafe   as3_obj_vec_vectorbase.h:958
namespace f4m_1422cee10 {
void AS3_Value_ReleaseInternal(void* value);

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    Value(const Value& src)
        : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
    {
        src.AddRef();
    }
    ~Value()
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
    void Assign(const Value& other);

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
    void AddRef() const
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
};

class ArrayBase
{
public:
    char pad00[0x18];
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    // src: PC_PDB_2019 0x1422cee10
    void SetUnsafe(unsigned long ind, const Value& v);

    Value* ValueAData;          // 0x18
    uint64_t ValueASize;        // 0x20
    uint64_t ValueACapacity;    // 0x28
};

template <>
void VectorBase<Value>::SetUnsafe(unsigned long ind, const Value& v)
{
    Value tmp(v);
    ValueAData[ind].Assign(tmp);
}

}}}
}   // namespace f4m_1422cee10

// @f4 0x1422cf240
// Scaleform::GFx::AS3::ArrayBase::ToString   as3_obj_vec_vectorbase.cpp:322
namespace f4m_1422cf250 {
// src: PC_PDB_2019 0x1422cf250 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots)
namespace Scaleform
{
    class MemoryHeap;

    // src: PDB 1.10.155 (members, constructor, destructor, AppendString, operator+=, ToCStr, GetSize)
    class StringBuffer
    {
    public:
        StringBuffer(MemoryHeap* heap);
        ~StringBuffer();

        void AppendString(const char* str, __int64 len = -1);
        void operator+=(const char* str) { AppendString(str); }

        const char* ToCStr() const { return pData ? pData : ""; }
        unsigned __int64 GetSize() const { return Size; }

        char* pData;
        unsigned __int64 Size;
        unsigned __int64 BufferSize;
        unsigned __int64 GrowSize;
        bool LengthIsSize;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (members; the two-member union at 0x10 as its gap, AddRef)
        struct ASStringNode
        {
            void AddRef() { RefCount++; }

            const char* pData;
            ASStringManager* pManager;
            uint8_t unknown010[0x8];
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (CreateStringNode)
        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* chars, unsigned __int64 length);
        };

        // src: PDB 1.10.155 (member, ToCStr)
        class ASConstString
        {
        public:
            const char* ToCStr() const { return pNode->pData; }

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, constructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
        };

        namespace AS3
        {
            enum BuiltinType
            {
            };
        }

        // src: PDB 1.10.155 (the builtin string holders as a gap, pStringManager, pStaticStrings, CreateString)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const char* chars, unsigned __int64 length) const
            {
                return ASString(pStringManager->CreateStringNode(chars, length));
            }

            uint8_t unknown000[0x208];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (base: the builtin string manager with 65 strings)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (member, operator bool)
            class CheckResult
            {
            public:
                operator bool() const { return Result; }

                bool Result;
            };

            class WeakProxy;

            // src: PDB 1.10.155 (members, constructor, destructor, Convert2String, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                Value() : Flags(kUndefined) {}
                ~Value() { Release(); }

                CheckResult Convert2String(StringBuffer& out) const;

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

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
                Extra Bonus;
                uint8_t unknown010[0x10];

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (members at 0x10 and 0x30, GetStringManager, GetMemoryHeap)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                MemoryHeap* GetMemoryHeap() const { return MHeap; }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
                uint8_t unknown018[0x18];
                MemoryHeap* const MHeap;
            };

            // src: PDB 1.10.155 (members, virtual slots 0-3, GetVM)
            class ArrayBase
            {
            public:
                virtual ~ArrayBase();
                virtual unsigned long GetArraySize() const = 0;
                virtual void GetValue(unsigned long index, Value& value) const = 0;
                virtual void GetValueUnsafe(unsigned long index, Value& value) const = 0;

                VM& GetVM() const { return VMRef; }

                ASString ToString(const ASString& sep) const;

                bool Fixed;
                VM& VMRef;
            };

            // the elements' text joined with the separator between them; a failed conversion ends the join early
            ASString ArrayBase::ToString(const ASString& sep) const
            {
                StringBuffer text(GetVM().GetMemoryHeap());

                const unsigned long count = GetArraySize();
                for (unsigned long index = 0; index < count; ++index)
                {
                    if (index > 0)
                        text += sep.ToCStr();

                    Value element;
                    GetValueUnsafe(index, element);

                    if (!element.Convert2String(text))
                        break;
                }

                return GetVM().GetStringManager().CreateString(text.ToCStr(), text.GetSize());
            }
        }
    }
}
}   // namespace f4m_1422cf250

// @f4 0x1422cf650
// Scaleform::GFx::AS3::VectorBase<double>::Unshift   as3_obj_vec_vectorbase.h:622
namespace f4m_1422cf660 {
namespace Scaleform {

struct ArrayDefaultPolicy;
template<class T, int Stat> struct AllocatorDH;
template<class T, class Alloc, class Policy> struct ArrayDataDH
{
    typedef T ValueType;
    T* Data;
};

template<class Storage> class ArrayBase
{
public:
    void InsertMultipleAt(size_t pos, size_t count, const typename Storage::ValueType& value);
    Storage Data;
};

template<class T, int Stat, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Stat>, Policy> > {};

namespace GFx {

struct ASStringNode
{
    const char* pData;
    class ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;

    void ReleaseNode();
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASConstString
{
public:
    ~ASConstString() { pNode->Release(); }
    ASStringNode* pNode;
};
class ASString : public ASConstString {};

namespace AS3 {

class Value
{
public:
    unsigned long Flags;
    union Extra { void* uiUnknown08; /* meaning unknown */ } Bonus;
    union VU {
        double VNumber;
        // Inferred from the two-pointer representation of a bound callable.
        struct { void* Function; void* Receiver; } Closure;
    } value;
};

namespace ClassTraits {
class Traits
{
public:
    bool IsParentTypeOf(const Traits& other) const;
};
}

class VM
{
public:
    enum ErrorID { TypeErrorID = 0x40a, FixedVectorErrorID = 0x466 }; // inferred names
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ErrorID ID;
        ASString Message;
    };
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void ThrowSecurityError(const Error& error);
    void ThrowUninitializedError(const Error& error);
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
private:
    bool Result;
};

class ArrayBase
{
public:
    CheckResult CheckFixed() const
    {
        if (Fixed) {
            VM& vm = VMRef;
            vm.ThrowSecurityError(VM::Error(VM::FixedVectorErrorID, vm));
        }
        return !Fixed;
    }

    CheckResult OfCorrectType(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const
    {
        for (unsigned int i = 0; i < argc; ++i)
            if (!tr.IsParentTypeOf(VMRef.GetClassTraits(argv[i])))
                return false;
        return true;
    }

    CheckResult CheckCorrectType(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const
    {
        if (OfCorrectType(argc, argv, tr))
            return true;
        VM& vm = VMRef;
        vm.ThrowUninitializedError(VM::Error(VM::TypeErrorID, vm));
        return false;
    }

protected:
    virtual unsigned long GetArraySize() const = 0;
    bool Fixed; // inferred name
    VM& VMRef; // inferred name
};

template<class T>
class VectorBase : public ArrayBase
{
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
public:
    void Unshift(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr);
};

// src: PC_PDB_2019 0x1422cf660
template<class T>
void VectorBase<T>::Unshift(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr)
{
    if (!CheckFixed() || !CheckCorrectType(argc, argv, tr))
        return;
    ValueA.InsertMultipleAt(0, argc, T());
    for (unsigned int i = 0; i < argc; ++i)
        ValueA.Data.Data[i] = argv[i].value.VNumber;
}

template void VectorBase<double>::Unshift(unsigned int, const Value* const, const ClassTraits::Traits&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422cf660

// @f4 0x1422cf800
// Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Unshift   as3_obj_vec_vectorbase.h:622
namespace f4m_1422cf810 {
namespace Scaleform {

struct ArrayDefaultPolicy;
template<class T, int Stat> struct AllocatorDH;
template<class T, class Alloc, class Policy> struct ArrayDataDH
{
    typedef T ValueType;
    T* Data;
    size_t Size;
    void Resize(size_t);
};

template<class Storage> class ArrayBase
{
public:
    void InsertMultipleAt(size_t pos, size_t count, const typename Storage::ValueType& value);
    Storage Data;
};

template<class T, int Stat, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Stat>, Policy> > {};

template<class C> class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr& operator=(C* p)
    {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
    C* pObject;
};

namespace GFx {

struct ASStringNode
{
    const char* pData;
    class ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASConstString
{
public:
    ~ASConstString() { pNode->Release(); }
    ASStringNode* pNode;
};
class ASString : public ASConstString {};

namespace AS3 {

class Value
{
public:
    unsigned long Flags;
    union Extra { void* uiUnknown08; /* meaning unknown */ } Bonus;
    struct VU {
        union {
            long VInt;
            ASStringNode* VStr;
            void* Object; // inferred from the object representation
        };
        void* uiUnknown18; // meaning unknown
    } value;
};

namespace ClassTraits {
class Traits
{
public:
    bool IsParentTypeOf(const Traits& other) const;
};
}

class VM
{
public:
    enum ErrorID { TypeErrorID = 0x40a, FixedVectorErrorID = 0x466 }; // inferred names
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ErrorID ID;
        ASString Message;
    };
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void ThrowSecurityError(const Error& error);
    void ThrowUninitializedError(const Error& error);
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
private:
    bool Result;
};

class ArrayBase
{
public:
    CheckResult CheckFixed() const
    {
        if (Fixed) {
            VM& vm = VMRef;
            vm.ThrowSecurityError(VM::Error(VM::FixedVectorErrorID, vm));
        }
        return !Fixed;
    }

    CheckResult OfCorrectType(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const
    {
        for (unsigned int i = 0; i < argc; ++i)
            if (!tr.IsParentTypeOf(VMRef.GetClassTraits(argv[i])))
                return false;
        return true;
    }

    CheckResult CheckCorrectType(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const
    {
        if (OfCorrectType(argc, argv, tr))
            return true;
        VM& vm = VMRef;
        vm.ThrowUninitializedError(VM::Error(VM::TypeErrorID, vm));
        return false;
    }

protected:
    virtual unsigned long GetArraySize() const = 0;
    bool Fixed; // inferred name
    VM& VMRef; // inferred name
};

template<class T>
class VectorBase : public ArrayBase
{
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
public:
    void Unshift(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr);
};

// src: PC_PDB_2019 0x1422cf810
template<class T>
void VectorBase<T>::Unshift(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr)
{
    if (!CheckFixed() || !CheckCorrectType(argc, argv, tr))
        return;
    ValueA.InsertMultipleAt(0, argc, T());
    for (unsigned int i = 0; i < argc; ++i)
        ValueA.Data.Data[i] = argv[i].value.VStr;
}

template void VectorBase<Ptr<ASStringNode> >::Unshift(unsigned int, const Value* const, const ClassTraits::Traits&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422cf810

// @f4 0x1422cf950
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Unshift   as3_obj_vec_vectorbase.h:622
namespace f4m_1422cf960 {
namespace Scaleform
{
namespace GFx
{
class ASStringManager;

// src: reasoned from the string node's release operation
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;

    void ReleaseNode(); // src: PC_PDB_2019 0x1421aca00
};

class ASString
{
public:
    ~ASString()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }

private:
    ASStringNode* pNode; // src: reasoned from the string destructor
};

namespace AS3
{
namespace ClassTraits
{
class Traits
{
public:
    bool IsParentTypeOf(const Traits& other) const; // src: PC_PDB_2019 0x1420b4e80
};
}

class WeakProxy;
class Object;

// src: PC_PDB_2019 0x1422cf960
class Value
{
public:
    Value() : Flags(0)
    {
        Bonus.pWeakProxy = 0;
    }

    ~Value()
    {
        if (GetKind() > LastPrimitiveKind)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

private:
    enum Kind { LastPrimitiveKind = 9, KindMask = 0x1f };
    enum { WeakRefBit = 9 }; // src: reasoned from the release tests

    Kind GetKind() const { return static_cast<Kind>(Flags & KindMask); }
    bool IsWeakRef() const { return static_cast<unsigned char>(Flags >> WeakRefBit) & 1; }

    void ReleaseInternal(); // src: PC_PDB_2019 0x1420c6890
    void ReleaseWeakRef(); // src: PC_PDB_2019 0x1420c6b30

    unsigned long Flags;
    union Extra
    {
        WeakProxy* pWeakProxy;
    } Bonus;
    union VU
    {
        struct
        {
            Object* pReceiver;
            Object* pFunction;
        } Closure;
        double Number;
        ASStringNode* pString;
    } value;
};

class VM
{
public:
    // src: reasoned from the fixed-vector and type checks
    enum ErrorID
    {
        TypeCheckFailedError = 1034,
        VectorFixedError = 1126
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm); // src: PC_PDB_2019 0x14205fb80

    private:
        ErrorID ID;
        ASString Message;
    };

    const ClassTraits::Traits& GetClassTraits(const Value& value) const; // src: PC_PDB_2019 0x1420a3550
    void ThrowSecurityError(const Error& error) throw(); // Q14: exception specification for temporary cleanup. src: PC_PDB_2019 0x1420d87c0
    void ThrowUninitializedError(const Error& error) throw(); // Q14: exception specification for temporary cleanup. src: PC_PDB_2019 0x1420d8800
};

// src: PC_PDB_2019 0x1422c07e0
class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}

    operator bool() const { return Result; }

private:
    bool Result;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();

    // src: PC_PDB_2019 0x1422c07e0
    // Q14: This check is inlined into the vector operation.
    __forceinline CheckResult CheckFixed() const
    {
        if (Fixed)
        {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::VectorFixedError, vm));
        }
        return CheckResult(!Fixed);
    }

    // src: PC_PDB_2019 0x1422c0720
    // Q14: This check is inlined into the vector operation.
    __forceinline CheckResult CheckCorrectType(unsigned argc, const Value* const argv, const ClassTraits::Traits& tr) const
    {
        for (unsigned index = 0; index < argc; ++index)
        {
            const VM& vm = *pVM;
            const ClassTraits::Traits& valueTraits = vm.GetClassTraits(argv[index]);
            if (!tr.IsParentTypeOf(valueTraits))
            {
                VM& vm = *pVM;
                vm.ThrowUninitializedError(VM::Error(VM::TypeCheckFailedError, vm));
                return CheckResult(false);
            }
        }
        return CheckResult(true);
    }

protected:
    bool Fixed; // src: reasoned from the fixed-vector error
    VM* pVM; // src: reasoned from the VM member calls
};
}
}

class MemoryHeap;

// src: PC_PDB_2019 0x1422ca7c0
struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, int Stat>
struct AllocatorDH;

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH
{
    T* Data;
    size_t Size;
    SizePolicy Policy;
    MemoryHeap* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    void InsertMultipleAt(size_t index, size_t count, const GFx::AS3::Value& value) throw(); // Q14: exception specification for temporary cleanup. src: PC_PDB_2019 0x1422ca7c0

protected:
    ArrayData Data;
};

template <class T, int Stat, class SizePolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Stat>, SizePolicy> >
{
};

namespace GFx
{
namespace AS3
{
template <class T>
class VectorBase : public ArrayBase
{
public:
    void Unshift(unsigned argc, const Value* const argv, const ClassTraits::Traits& tr);

protected:
    void SetUnsafe(unsigned long index, const Value& value); // src: PC_PDB_2019 0x1422cee10

private:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA; // src: PC_PDB_2019 0x1422cf960
};

// src: PC_PDB_2019 0x1422cf960
template <>
void VectorBase<Value>::Unshift(unsigned argc, const Value* const argv, const ClassTraits::Traits& tr)
{
    if (CheckFixed() && CheckCorrectType(argc, argv, tr))
    {
        ValueA.InsertMultipleAt(0, argc, Value());

        for (unsigned index = 0; index < argc; ++index)
            SetUnsafe(index, argv[index]);
    }
}
}
}
}
}   // namespace f4m_1422cf960
