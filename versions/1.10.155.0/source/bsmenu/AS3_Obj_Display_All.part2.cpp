#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <windows.h>

// @f4 0x14222edb0
// Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_display::Stage,47,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool>::Func   as3_marshalling.h:2671
namespace f4m_14222edc0 {
struct ASStringNode_14222edc0;
extern void GFx_ASStringNode_ReleaseNode(ASStringNode_14222edc0* node);
struct CheckResult_14222edc0 { bool result; };
struct Value_14222edc0;
struct VM_14222edc0;
struct ASString_14222edc0;
extern bool AS3_Value_Convert2Boolean(const Value_14222edc0* val);
extern CheckResult_14222edc0* AS3_Value_Convert2String(const Value_14222edc0* val, CheckResult_14222edc0* cr, ASString_14222edc0& out);
extern const Value_14222edc0& AS3_Value_GetUndefined();
extern void AS3_Value_AddRefWeakRef(const Value_14222edc0* v);
extern void AS3_Value_AddRefInternal(const Value_14222edc0* v);
extern void AS3_Value_ReleaseWeakRef(Value_14222edc0* val);
extern void AS3_Value_ReleaseInternal(Value_14222edc0* val);

struct ASStringManager_14222edc0;
struct ASStringNode_14222edc0 {
    uint64_t unk00;
    ASStringManager_14222edc0* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_14222edc0 {
    uint8_t unk00[0x40];
    ASStringNode_14222edc0 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_14222edc0 nullNode;
};

struct ASString_14222edc0 {
    ASStringNode_14222edc0* pNode;

    __forceinline ASString_14222edc0(ASStringNode_14222edc0* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    __forceinline ASString_14222edc0(ASStringNode_14222edc0* n, int) : pNode(n) {
        ++pNode->refCount;
    }
    __forceinline ASString_14222edc0(const ASString_14222edc0& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_14222edc0() {
        ASStringNode_14222edc0* n = pNode;
        if (--n->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_14222edc0* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_14222edc0* old = pNode;
        if (--old->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(old);
        }
        pNode = nn;
    }
};

struct VU_14222edc0 {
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
    __forceinline VU_14222edc0() {}
};

struct Value_14222edc0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_14222edc0 value;
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline Value_14222edc0(const Value_14222edc0& o)
        : flags(o.flags), bonus(o.bonus), value(o.value) {
        if ((int)(o.flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                AS3_Value_AddRefWeakRef(&o);
            } else {
                AS3_Value_AddRefInternal(&o);
            }
        }
    }
    __forceinline ~Value_14222edc0() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                AS3_Value_ReleaseWeakRef(this);
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

struct StringMgrHolder_14222edc0 {
    uint8_t unk00[0x208];
    ASStringManager_14222edc0* stringMgr;
};
struct VM_14222edc0 {
    uint8_t unk00[0x10];
    StringMgrHolder_14222edc0* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};
struct DefArgs_14222edc0 {
    ASString_14222edc0 d1;
    Value_14222edc0 d2;
    bool d3;
    __forceinline DefArgs_14222edc0(const ASString_14222edc0& p1, const Value_14222edc0& p2, bool p3) : d1(p1), d2(p2), d3(p3) {}
};

struct BaseA_14222edc0 { uint64_t a; };
struct BaseB_14222edc0 { uint64_t b; };
struct Target_14222edc0 : BaseA_14222edc0, BaseB_14222edc0 {};

typedef void (Target_14222edc0::*MethodPtr_14222edc0)(Value_14222edc0&, const ASString_14222edc0&, const Value_14222edc0&, bool);
extern MethodPtr_14222edc0 AS3_ThunkFunc3_Method;

struct UnboxBase_14222edc0 {
    VM_14222edc0* vm;
    Value_14222edc0* result;
    __forceinline UnboxBase_14222edc0(VM_14222edc0& v, Value_14222edc0& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1_14222edc0 : UnboxBase_14222edc0 {
    ASString_14222edc0 a1;

    __forceinline UnboxArgV1_14222edc0(VM_14222edc0& v, Value_14222edc0& res, uint32_t argc, const Value_14222edc0* argv, const DefArgs_14222edc0& defs)
        : UnboxBase_14222edc0(v, res), a1(defs.d1) {
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                a1.SetNull();
            } else {
                CheckResult_14222edc0 cr;
                AS3_Value_Convert2String(&argv[0], &cr, a1);
            }
        }
    }
};
struct UnboxArgV2_14222edc0 : UnboxArgV1_14222edc0 {
    const Value_14222edc0* a2;

    __forceinline UnboxArgV2_14222edc0(VM_14222edc0& v, Value_14222edc0& res, uint32_t argc, const Value_14222edc0* argv, const DefArgs_14222edc0& defs)
        : UnboxArgV1_14222edc0(v, res, argc, argv, defs), a2(argc > 1 ? &argv[1] : &defs.d2) {
    }
};
struct UnboxArgV3_14222edc0 : UnboxArgV2_14222edc0 {
    bool a3;

    __forceinline UnboxArgV3_14222edc0(VM_14222edc0& v, Value_14222edc0& res, uint32_t argc, const Value_14222edc0* argv, const DefArgs_14222edc0& defs)
        : UnboxArgV2_14222edc0(v, res, argc, argv, defs), a3(defs.d3) {
        if (!v.handleException && argc > 2) {
            a3 = AS3_Value_Convert2Boolean(&argv[2]);
        }
    }
};

struct ThunkInfo_14222edc0 {};

struct ThunkFunc3_14222edc0 {
    static void Func(const ThunkInfo_14222edc0& ti, VM_14222edc0& vm, const Value_14222edc0& _this, Value_14222edc0& result, uint32_t argc, const Value_14222edc0* argv);
};

// src: PC_PDB_2019 0x14222edc0
void ThunkFunc3_14222edc0::Func(const ThunkInfo_14222edc0& ti, VM_14222edc0& vm, const Value_14222edc0& _this, Value_14222edc0& result, uint32_t argc, const Value_14222edc0* argv) {
    Target_14222edc0* obj = (Target_14222edc0*)_this.value.vptr.p1;
    StringMgrHolder_14222edc0& sm = *vm.strHolder;
    DefArgs_14222edc0 defs(ASString_14222edc0(&sm.stringMgr->emptyNode, 0), Value_14222edc0(AS3_Value_GetUndefined()), false);
    UnboxArgV3_14222edc0 args(vm, result, argc, argv, defs);
    if (!vm.handleException) {
        (obj->*AS3_ThunkFunc3_Method)(*args.result, args.a1, *args.a2, args.a3);
    }
}
}   // namespace f4m_14222edc0

// @f4 0x14223c0a0
// Scaleform::GFx::AS3::ThunkFunc5<Scaleform::GFx::AS3::Instances::fl_display::Stage,40,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool,long,boo   as3_marshalling.h:2710
namespace f4m_14223c0b0 {
struct ASStringNode_14223c0b0;
extern void GFx_ASStringNode_ReleaseNode(ASStringNode_14223c0b0* node);
struct CheckResult_14223c0b0 { bool result; };
struct Value_14223c0b0;
struct VM_14223c0b0;
struct ASString_14223c0b0;
extern CheckResult_14223c0b0* AS3_Value_Convert2Int32(const Value_14223c0b0* val, CheckResult_14223c0b0* cr, int32_t& out);
extern bool AS3_Value_Convert2Boolean(const Value_14223c0b0* val);
extern CheckResult_14223c0b0* AS3_Value_Convert2String(const Value_14223c0b0* val, CheckResult_14223c0b0* cr, ASString_14223c0b0& out);
extern const Value_14223c0b0& AS3_Value_GetUndefined();
extern void AS3_Value_AddRefWeakRef(const Value_14223c0b0* v);
extern void AS3_Value_AddRefInternal(const Value_14223c0b0* v);
extern void AS3_Value_ReleaseWeakRef(Value_14223c0b0* val);
extern void AS3_Value_ReleaseInternal(Value_14223c0b0* val);

struct ASStringManager_14223c0b0;
struct ASStringNode_14223c0b0 {
    uint64_t unk00;
    ASStringManager_14223c0b0* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_14223c0b0 {
    uint8_t unk00[0x40];
    ASStringNode_14223c0b0 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_14223c0b0 nullNode;
};

struct ASString_14223c0b0 {
    ASStringNode_14223c0b0* pNode;

    __forceinline ASString_14223c0b0(ASStringNode_14223c0b0* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    __forceinline ASString_14223c0b0(ASStringNode_14223c0b0* n, int) : pNode(n) {
        ++pNode->refCount;
    }
    __forceinline ASString_14223c0b0(const ASString_14223c0b0& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_14223c0b0() {
        ASStringNode_14223c0b0* n = pNode;
        if (--n->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_14223c0b0* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_14223c0b0* old = pNode;
        if (--old->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(old);
        }
        pNode = nn;
    }
};

struct VU_14223c0b0 {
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
    __forceinline VU_14223c0b0() {}
};

struct Value_14223c0b0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_14223c0b0 value;
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline Value_14223c0b0(const Value_14223c0b0& o)
        : flags(o.flags), bonus(o.bonus), value(o.value) {
        if ((int)(o.flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                AS3_Value_AddRefWeakRef(&o);
            } else {
                AS3_Value_AddRefInternal(&o);
            }
        }
    }
    __forceinline ~Value_14223c0b0() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                AS3_Value_ReleaseWeakRef(this);
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

struct StringMgrHolder_14223c0b0 {
    uint8_t unk00[0x208];
    ASStringManager_14223c0b0* stringMgr;
};
struct VM_14223c0b0 {
    uint8_t unk00[0x10];
    StringMgrHolder_14223c0b0* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};
struct DefArgs1_14223c0b0 {
    ASString_14223c0b0 d1;
    __forceinline DefArgs1_14223c0b0(const ASString_14223c0b0& p1) : d1(p1) {}
};
struct DefArgs2_14223c0b0 : DefArgs1_14223c0b0 {
    Value_14223c0b0 d2;
    __forceinline DefArgs2_14223c0b0(const ASString_14223c0b0& p1, const Value_14223c0b0& p2) : DefArgs1_14223c0b0(p1), d2(p2) {}
};
struct DefArgs3_14223c0b0 : DefArgs2_14223c0b0 {
    bool d3;
    __forceinline DefArgs3_14223c0b0(const ASString_14223c0b0& p1, const Value_14223c0b0& p2, bool p3) : DefArgs2_14223c0b0(p1, p2), d3(p3) {}
};
struct DefArgs4_14223c0b0 : DefArgs3_14223c0b0 {
    int32_t d4;
    __forceinline DefArgs4_14223c0b0(const ASString_14223c0b0& p1, const Value_14223c0b0& p2, bool p3, int32_t p4) : DefArgs3_14223c0b0(p1, p2, p3), d4(p4) {}
};
struct DefArgs5_14223c0b0 : DefArgs4_14223c0b0 {
    bool d5;
    __forceinline DefArgs5_14223c0b0(const ASString_14223c0b0& p1, const Value_14223c0b0& p2, bool p3, int32_t p4, bool p5) : DefArgs4_14223c0b0(p1, p2, p3, p4), d5(p5) {}
};
typedef DefArgs5_14223c0b0 DefArgs_14223c0b0;

struct BaseA_14223c0b0 { uint64_t a; };
struct BaseB_14223c0b0 { uint64_t b; };
struct Target_14223c0b0 : BaseA_14223c0b0, BaseB_14223c0b0 {};

typedef void (Target_14223c0b0::*MethodPtr_14223c0b0)(Value_14223c0b0&, const ASString_14223c0b0&, const Value_14223c0b0&, bool, int32_t, bool);
extern MethodPtr_14223c0b0 AS3_ThunkFunc5_Method_2;

struct UnboxBase_14223c0b0 {
    VM_14223c0b0* vm;
    Value_14223c0b0* result;
    __forceinline UnboxBase_14223c0b0(VM_14223c0b0& v, Value_14223c0b0& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1_14223c0b0 : UnboxBase_14223c0b0 {
    ASString_14223c0b0 a1;

    __forceinline UnboxArgV1_14223c0b0(VM_14223c0b0& v, Value_14223c0b0& res, uint32_t argc, const Value_14223c0b0* argv, const DefArgs_14223c0b0& defs)
        : UnboxBase_14223c0b0(v, res), a1(defs.d1) {
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                a1.SetNull();
            } else {
                CheckResult_14223c0b0 cr;
                AS3_Value_Convert2String(&argv[0], &cr, a1);
            }
        }
    }
};
struct UnboxArgV2_14223c0b0 : UnboxArgV1_14223c0b0 {
    const Value_14223c0b0* a2;

    __forceinline UnboxArgV2_14223c0b0(VM_14223c0b0& v, Value_14223c0b0& res, uint32_t argc, const Value_14223c0b0* argv, const DefArgs_14223c0b0& defs)
        : UnboxArgV1_14223c0b0(v, res, argc, argv, defs), a2(argc > 1 ? &argv[1] : &defs.d2) {
    }
};
struct UnboxArgV3_14223c0b0 : UnboxArgV2_14223c0b0 {
    bool a3;

    __forceinline UnboxArgV3_14223c0b0(VM_14223c0b0& v, Value_14223c0b0& res, uint32_t argc, const Value_14223c0b0* argv, const DefArgs_14223c0b0& defs)
        : UnboxArgV2_14223c0b0(v, res, argc, argv, defs), a3(defs.d3) {
        if (!v.handleException && argc > 2) {
            a3 = AS3_Value_Convert2Boolean(&argv[2]);
        }
    }
};
struct UnboxArgV4_14223c0b0 : UnboxArgV3_14223c0b0 {
    int32_t a4;

    __forceinline UnboxArgV4_14223c0b0(VM_14223c0b0& v, Value_14223c0b0& res, uint32_t argc, const Value_14223c0b0* argv, const DefArgs_14223c0b0& defs)
        : UnboxArgV3_14223c0b0(v, res, argc, argv, defs), a4(defs.d4) {
        if (!v.handleException && argc > 3) {
            CheckResult_14223c0b0 cr; AS3_Value_Convert2Int32(&argv[3], &cr, a4);
        }
    }
};
struct UnboxArgV5_14223c0b0 : UnboxArgV4_14223c0b0 {
    bool a5;

    __forceinline UnboxArgV5_14223c0b0(VM_14223c0b0& v, Value_14223c0b0& res, uint32_t argc, const Value_14223c0b0* argv, const DefArgs_14223c0b0& defs)
        : UnboxArgV4_14223c0b0(v, res, argc, argv, defs), a5(defs.d5) {
        if (!v.handleException && argc > 4) {
            a5 = AS3_Value_Convert2Boolean(&argv[4]);
        }
    }
};

struct ThunkInfo_14223c0b0 {};

struct ThunkFunc5_14223c0b0 {
    static void Func(const ThunkInfo_14223c0b0& ti, VM_14223c0b0& vm, const Value_14223c0b0& _this, Value_14223c0b0& result, uint32_t argc, const Value_14223c0b0* argv);
};

// src: PC_PDB_2019 0x14223c0b0
void ThunkFunc5_14223c0b0::Func(const ThunkInfo_14223c0b0& ti, VM_14223c0b0& vm, const Value_14223c0b0& _this, Value_14223c0b0& result, uint32_t argc, const Value_14223c0b0* argv) {
    Target_14223c0b0* obj = (Target_14223c0b0*)_this.value.vptr.p1;
    StringMgrHolder_14223c0b0& sm = *vm.strHolder;
    DefArgs_14223c0b0 defs(ASString_14223c0b0(&sm.stringMgr->emptyNode, 0), Value_14223c0b0(AS3_Value_GetUndefined()), false, 0, false);
    UnboxArgV5_14223c0b0 args(vm, result, argc, argv, defs);
    if (!vm.handleException) {
        (obj->*AS3_ThunkFunc5_Method_2)(*args.result, args.a1, *args.a2, args.a3, args.a4, args.a5);
    }
}
}   // namespace f4m_14223c0b0

// @f4 0x142249740
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray>,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::~UnboxArgV1<Scaleform::GFx::AS3::S
namespace f4m_142249750 {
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
    template <class U> SPtr(const SPtr<U>& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    T* GetPtr() const { return pObject; }
    T* pObject;
};
class Value {
public:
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
namespace Instances { namespace fl_geom { class Rectangle : public Object {}; } namespace fl_utils { class ByteArray : public Object {}; } }

template <class T>
class UnboxArgV0 {
public:
    __forceinline ~UnboxArgV0() {
        if (!vm.IsException())
        {
            Value& rResult = result;
            rResult.Assign(r);
        }
    }
    VM& vm;          // 00
    Value& result;   // 08
    T r;             // 10
};
template <class T, class A0>
class UnboxArgV1 : public UnboxArgV0<T> {
public:
    ~UnboxArgV1();
    A0 a0;   // 18
};
}}}

using namespace Scaleform::GFx::AS3;
typedef UnboxArgV1<SPtr<Instances::fl_utils::ByteArray>, Instances::fl_geom::Rectangle*> UnboxRect;

// src: PC_PDB_2019 0x142249750
template <>
UnboxRect::~UnboxArgV1() {
}
}   // namespace f4m_142249750

// @f4 0x1422497e0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,Scaleform::GFx::ASString const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform:
namespace f4m_1422497f0 {
// src: PC_PDB_2019 0x1422497f0
// Scaleform AS3 UnboxArgV1<SPtr<DisplayObject>, const ASString&>'s destructor: drops the unboxed string argument,
// then (unless the VM is handling an exception) boxes the returned display object into the result value, and
// finally drops the returned pointer.

namespace Scaleform
{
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
    int RefCount;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl_display
{
class DisplayObject : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    template <class U>
    SPtr(const SPtr<U>& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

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
    void AS3_Value_AssignUnsafe(Object* apObject);   // stores the object into the value
};

template <class T>
inline void BoxArgV(Value& arResult, const SPtr<T>& arValue)
{
    Value& rResult = arResult;
    SPtr<Object> value(arValue);
    rResult.AS3_Value_AssignUnsafe(value.pObject);
}

template <class T>
struct UnboxClean
{
    typedef T type;
};

template <class T>
struct UnboxClean<const T&>
{
    typedef T type;
};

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

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    ~UnboxArgV1();

    typename UnboxClean<A0>::type a0;
};

template <>
UnboxArgV1<SPtr<Instances::fl_display::DisplayObject>, const ASString&>::~UnboxArgV1()
{
}
}
}
}
}   // namespace f4m_1422497f0

// @f4 0x1422499d0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo>,Scaleform::GFx::AS3::Value const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::
namespace f4m_1422499e0 {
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

			class VM
			{
			public:
				bool IsException() const { return HandleException; }
				uint8_t unk00[0xA8];
				bool HandleException;  // A8
			};

			template <class R, class A1>
			class UnboxArgV1
			{
			public:
				~UnboxArgV1();

				VM& vm;          // 00
				Value& result;   // 08
				R r;             // 10
				A1 _1;           // 18
			};

			// src: PC_PDB_2019 0x1422499e0
			template <>
			UnboxArgV1<SPtr<Instances::fl_display::LoaderInfo>, const Value&>::~UnboxArgV1()
			{
				if (!vm.IsException()) {
					Value& res = result;
					SPtr<Instances::fl_display::LoaderInfo> tmp(r);
					res.AS3_Value_AssignUnsafe(tmp.GetPtr());
				}
			}
		}
	}
}
}   // namespace f4m_1422499e0

// @f4 0x142249c50
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,unsigned long>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_g
namespace f4m_142249c60 {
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
    template <class U> SPtr(const SPtr<U>& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    T* GetPtr() const { return pObject; }
    T* pObject;
};
class Value {
public:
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
namespace Instances { namespace fl_geom { class Rectangle : public Object {}; } }

template <class T>
class UnboxArgV0 {
public:
    __forceinline ~UnboxArgV0() {
        if (!vm.IsException())
        {
            Value& rResult = result;
            rResult.Assign(r);
        }
    }
    VM& vm;          // 00
    Value& result;   // 08
    T r;             // 10
};
template <class T, class A0>
class UnboxArgV1 : public UnboxArgV0<T> {
public:
    ~UnboxArgV1();
    A0 a0;   // 18
};
}}}

using namespace Scaleform::GFx::AS3;
typedef UnboxArgV1<SPtr<Instances::fl_geom::Rectangle>, unsigned long> UnboxRect;

// src: PC_PDB_2019 0x142249c60
template <>
UnboxRect::~UnboxArgV1() {
}
}   // namespace f4m_142249c60

// @f4 0x14224eb60
// Scaleform::GFx::AS3::Instances::fl_display::Bitmap::AS3Constructor   as3_obj_display_bitmap.cpp:148
namespace f4m_14224eb70 {
namespace Scaleform {
namespace Render { class TreeNode; }
namespace GFx {

class MovieDefImpl;

// The interned string node of the GFx string manager (layout from its use here; RefCount at 0x18).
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

    const char* pData;              // 0x00
    void* pManager;                 // 0x08
    ASStringNode* pNextAlloc;       // 0x10
    int RefCount;                   // 0x18
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    const char* ToCStr() const { return pNode->pData; }

    ASStringNode* pNode;
};

class ASStringManager
{
public:
    ASString CreateEmptyString() { return ASString(&EmptyStringNode); }

    void* unk00;            // 0x00
    void* unk08;            // 0x08
    void* unk10;            // 0x10
    void* unk18;            // 0x18
    void* unk20;            // 0x20
    void* unk28;            // 0x28
    void* unk30;            // 0x30
    void* unk38;            // 0x38
    ASStringNode EmptyStringNode;   // 0x40
};

namespace AS3 {

class VMAppDomain;
class Traits;
class VM;

template <class T>
class SPtr
{
public:
    T* GetPtr() const { return pObject; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    SPtr& SetPtr(T* p);

    T* pObject;
};

class CheckResult
{
public:
    operator bool() const { return Result; }
    bool Result;
};

class Value
{
public:
    CheckResult Convert2String(ASString& result) const;
    bool Convert2Boolean() const;

    void* GetObject() const { return value.VObj; }

    unsigned long Flags;            // 0x00
    void* Bonus;                    // 0x08
    union VU
    {
        void* VObj;
        double VNumber;
    } value;                        // 0x10
    void* value2;                   // 0x18
};

class StringManager
{
public:
    ASStringManager* GetStringManager() const { return pStringManager; }
    ASString CreateEmptyString() { return pStringManager->CreateEmptyString(); }

    ASString Builtins[65];          // 0x000 (builtin strings; the count is inferred from the offset)
    ASStringManager* pStringManager;   // 0x208
};

class VM
{
public:
    bool IsOfType(const Value& v, const char* type_name, VMAppDomain& appDomain);
    StringManager& GetStringManager() const { return *StringManagerRef; }
    VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

    void* unk00;                    // 0x00
    void* unk08;                    // 0x08
    StringManager* StringManagerRef;   // 0x10
    void* unk18;            // 0x18
    void* unk20;            // 0x20
    void* unk28;            // 0x28
    void* unk30;            // 0x30
    void* unk38;            // 0x38
    void* unk40;            // 0x40
    void* unk48;            // 0x48
    void* unk50;            // 0x50
    void* unk58;            // 0x58
    void* unk60;            // 0x60
    void* unk68;            // 0x68
    void* unk70;            // 0x70
    void* unk78;            // 0x78
    void* unk80;            // 0x80
    void* unk88;            // 0x88
    void* unk90;            // 0x90
    void* unk98;            // 0x98
    void* unkA0;            // 0xa0
    void* unkA8;            // 0xa8
    void* unkB0;            // 0xb0
    void* unkB8;            // 0xb8
    void* unkC0;            // 0xc0
    void* unkC8;            // 0xc8
    void* unkD0;            // 0xd0
    void* unkD8;            // 0xd8
    void* unkE0;            // 0xe0
    void* unkE8;            // 0xe8
    void* unkF0;            // 0xf0
    void* unkF8;            // 0xf8
    void* unk100;           // 0x100
    void* unk108;           // 0x108
    void* unk110;           // 0x110
    void* unk118;           // 0x118
    void* unk120;           // 0x120
    void* unk128;           // 0x128
    void* unk130;           // 0x130
    void* unk138;           // 0x138
    void* unk140;           // 0x140
    void* unk148;           // 0x148
    void* unk150;           // 0x150
    void* unk158;           // 0x158
    void* unk160;           // 0x160
    void* unk168;           // 0x168
    void* unk170;           // 0x170
    void* unk178;           // 0x178
    void* unk180;           // 0x180
    void* unk188;           // 0x188
    void* unk190;           // 0x190
    void* unk198;           // 0x198
    VMAppDomain* CurrentDomain;     // 0x1a0
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    void* unk00;            // 0x00
    void* unk08;            // 0x08
    void* unk10;            // 0x10
    void* unk18;            // 0x18
    void* unk20;            // 0x20
    void* unk28;            // 0x28
    void* unk30;            // 0x30
    void* unk38;            // 0x38
    void* unk40;            // 0x40
    void* unk48;            // 0x48
    void* unk50;            // 0x50
    void* unk58;            // 0x58
    void* unk60;            // 0x60
    void* unk68;            // 0x68
    void* unk70;            // 0x70
    void* unk78;            // 0x78
    VM* pVM;                        // 0x80
};

class AvmBitmap
{
public:
    void SetResourceMovieDef(MovieDefImpl* md);
    Render::TreeNode* RecreateRenderNode() const;
};

namespace Instances {
namespace fl_display {

class BitmapData
{
public:
    MovieDefImpl* GetMovieDef() const { return pDefImpl; }

    void* unk00;            // 0x00
    void* unk08;            // 0x08
    void* unk10;            // 0x10
    void* unk18;            // 0x18
    void* unk20;            // 0x20
    void* unk28;            // 0x28
    void* unk30;            // 0x30
    void* unk38;            // 0x38
    void* unk40;            // 0x40
    void* unk48;            // 0x48
    MovieDefImpl* pDefImpl;         // 0x50
};

class DisplayObject
{
public:
    virtual ~DisplayObject();
    VM& GetVM() const { return pTraits->GetVM(); }

    void* unk08;                    // 0x08
    void* unk10;                    // 0x10
    void* unk18;                    // 0x18
    void* unk20;                    // 0x20
    SPtr<Traits> pTraits;           // 0x28
    void* unk30;            // 0x30
    void* unk38;            // 0x38
    void* unk40;            // 0x40
    void* unk48;            // 0x48
    void* unk50;            // 0x50
    void* unk58;            // 0x58
    AvmBitmap* pDispObj;            // 0x60
    void* unk68;                    // 0x68
};

class Bitmap : public DisplayObject
{
public:
    enum PixelSnappingType { PixelSnapping_Never, PixelSnapping_Always, PixelSnapping_Auto };

    virtual void AS3Constructor(unsigned argc, const Value* argv);
    AvmBitmap* GetAvmBitmap() const { return pDispObj; }

protected:
    PixelSnappingType String2PixelSnapping(const char* str);

public:
    SPtr<BitmapData> pBitmapData;   // 0x70
    PixelSnappingType PixelSnapping;   // 0x78
    bool Smoothing;                 // 0x7c
};

// src: PC_PDB_2019 0x14224eb70
void Bitmap::AS3Constructor(unsigned argc, const Value* argv)
{
    if (argc >= 1)
    {
        if (GetVM().IsOfType(argv[0], "flash.display.BitmapData", GetVM().GetCurrentAppDomain()))
        {
            pBitmapData.SetPtr(static_cast<BitmapData*>(argv[0].GetObject()));
            if (GetAvmBitmap())
            {
                BitmapData* bd = pBitmapData;
                // Q14: a null bitmap data passes through as the null movie def (the game reuses the pointer)
                MovieDefImpl* md = reinterpret_cast<MovieDefImpl*>(bd);
                if (bd)
                    md = bd->GetMovieDef();
                GetAvmBitmap()->SetResourceMovieDef(md);
            }
        }
        if (argc >= 2)
        {
            ASString str = GetVM().GetStringManager().CreateEmptyString();
            if (!argv[1].Convert2String(str))
                return;
            PixelSnapping = String2PixelSnapping(str.ToCStr());
            if (argc >= 3)
                Smoothing = argv[2].Convert2Boolean();
        }
        if (GetAvmBitmap())
            GetAvmBitmap()->RecreateRenderNode();
    }
}

}
}
}
}
}
}   // namespace f4m_14224eb70

// @f4 0x14224ed70
// Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath::AS3Constructor   as3_obj_display_graphicspath.cpp:141
namespace f4m_14224ed80 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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

            const char* pData;
            void* pManager;
            void* pNextAlloc;
            unsigned RefCount;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator=(const ASString& src)
            {
                src.pNode->AddRef();
                pNode->Release();
                pNode = src.pNode;
            }

            const char* ToCStr() const { return pNode->pData; }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                virtual ~RefCountBaseGC();

                void* unk08[3];
                unsigned RefCount;
            };

            class VM
            {
            public:
                enum ErrorID
                {
                    eWrongArgumentCountError = 1063
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                // VM::ThrowError (no symbol-map name)
                void ThrowArgumentError(const Error& e);
            };

            void AS3_VM_ThrowArgumentError(VM* vm, const VM::Error& e);
            inline void VM::ThrowArgumentError(const Error& e) { AS3_VM_ThrowArgumentError(this, e); }

            class Traits
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual ASString GetName() const;

                char unk08[0x78];
                VM* pVM;
            };

            class Object : public RefCountBaseGC<328>
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                ASString GetName() const { return pTraits->GetName(); }

                Traits* pTraits;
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
                Object* GetObject() const { return (Object*)value.VS.p1; }
                ASString AsString() const { return ASString((ASStringNode*)value.VS.p1); }

                unsigned long Flags;
                void* Bonus;
                union VU
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };

            template <class T>
            class SPtr
            {
            public:
                SPtr& SetPtr(T* p);

                T* pObject;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    public:
                        VM& GetVM() const { return *pTraits->pVM; }

                        void* unk30[2];
                    };
                }

                namespace fl_vec
                {
                    class Vector_int : public fl::Object
                    {
                    };

                    class Vector_double : public fl::Object
                    {
                    };
                }

                namespace fl_display
                {
                    class GraphicsPath : public fl::Object
                    {
                    public:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);

                        SPtr<fl_vec::Vector_int> commands;
                        SPtr<fl_vec::Vector_double> data;
                        ASString Winding;
                    };

                    // src: PC_PDB_2019 0x14224ed80
                    void GraphicsPath::AS3Constructor(unsigned argc, const Value* argv)
                    {
                        if (argc > 3)
                            return GetVM().ThrowArgumentError(VM::Error(VM::eWrongArgumentCountError, GetVM()));
                        if (argc > 0)
                        {
                            if (argv[0].IsObjectKind() || strcmp(argv[0].GetObject()->GetName().ToCStr(), "Vector$int") == 0)
                                commands.SetPtr(static_cast<fl_vec::Vector_int*>(argv[0].GetObject()));
                            else
                                return;
                        }
                        if (argc > 1)
                        {
                            if (argv[1].IsObjectKind() || strcmp(argv[0].GetObject()->GetName().ToCStr(), "Vector$double") == 0)
                                data.SetPtr(static_cast<fl_vec::Vector_double*>(argv[0].GetObject()));
                            else
                                return;
                        }
                        if (argc > 2 && argv[2].IsString())
                            Winding = argv[2].AsString();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14224ed80

// @f4 0x14224f600
// Scaleform::ConstructorCPP<Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr>::Construct   sf_allocator.h:399
namespace f4m_14224f610 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    Value(const Value& src);

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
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

inline Value::Value(const Value& src)
    : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
{
    src.AddRef();
}

}}}


namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {
class MovieClip
{
public:
    class FrameScript
    {
    public:
        struct Descr
        {
            Value Method;       // 0x00
            uint32_t Frame;     // 0x20
        };
    };
};
}}}}}

namespace Scaleform {

template <class T>
class ConstructorCPP
{
public:
    static void Construct(void* p, const T& source);
};

typedef GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr Descr_14224f610;

// src: PC_PDB_2019 0x14224f610
template <class T>
void ConstructorCPP<T>::Construct(void* p, const T& source)
{
    new (p) T(source);
}

template class ConstructorCPP<Descr_14224f610>;

}
}   // namespace f4m_14224f610

// @f4 0x14224fe50
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::CreateLibraryObject   as3_obj_display_bitmapdata.cpp:1137
namespace f4m_14224fe60 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* p);
};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    __forceinline ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    __forceinline Ptr& operator=(C* p)
    {
        if (p)
            p->AddRef();
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }
    C* GetPtr() const { return pObject; }
    C* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }

    C* pObject;
};

class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        long RefCount;

        void Release()
        {
            if (_InterlockedExchangeAdd(&RefCount, -1) - 1 == 0)
                Scaleform_Memory_pGlobalHeap->Free(this);
        }
    };

    String(const char* pdata);
    ~String() { GetData()->Release(); }
    DataDesc* GetData() const { return (DataDesc*)((unsigned __int64)pData & ~(unsigned __int64)3); }

    DataDesc* pData;
};

class RefCountVImpl
{
public:
    void Release();

    void* pVTable;
    long RefCount;
};

class Log : public RefCountVImpl
{
public:
    void LogWarning(const char* pfmt, ...);
};

namespace Render
{
class ImageBase
{
public:
    virtual ~ImageBase();
    virtual void AddRef();
    virtual void Release();
};
}

namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned RefCount;

    void ReleaseNode();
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
    const char* ToCStr() const { return pNode->pData; }

    ASStringNode* pNode;
};

class Resource
{
public:
    enum ResourceType
    {
        RT_Image = 1
    };

    virtual ~Resource();
    virtual void GetKey();
    virtual unsigned GetResourceTypeCode() const;

    void AddRef();
    void Release();
    ResourceType GetResourceType() const { return (ResourceType)((GetResourceTypeCode() & 0xFF00) >> 8); }

    long RefCount;
    void* pLib;
};

class ImageResource : public Resource
{
public:
    Render::ImageBase* GetImage() const { return pImage; }

    Render::ImageBase* pImage;
};

class MovieDefImpl : public Resource
{
};

class ResourceBinding
{
public:
    MovieDefImpl* GetOwnerDefImpl() const { return pOwnerDefImpl; }

    char Pad00[0x48];
    MovieDefImpl* pOwnerDefImpl;
};

struct ResourceBindData
{
    Ptr<Resource> pResource;
    ResourceBinding* pBinding;

    ResourceBindData() : pBinding(0) {}
};

class StateBag
{
public:
    Ptr<Log> GetLog() const;

    void* pImpl;
};

class MovieImplHead
{
public:
    char Pad00[0x10];
};

class MovieImpl : public MovieImplHead, public StateBag
{
public:
    bool FindExportedResource(MovieDefImpl* localDef, ResourceBindData* presBindData, const String& symbol);
    __forceinline Log* GetLog() const { return StateBag::GetLog().GetPtr(); }
};

namespace AS3
{
class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }

    char Pad00[0x10];
    MovieImpl* pMovieImpl;
};

namespace Instances { namespace fl { class Object; } }

class ASVM
{
public:
    MovieDefImpl* GetResourceMovieDef(Instances::fl::Object* instance) const;
    MovieImpl* GetMovieImpl() const { return pMovieRoot->GetMovieImpl(); }
    __forceinline Log* GetLog() const { return GetMovieImpl()->GetLog(); }

    char Pad00[0x2d0];
    MovieRoot* pMovieRoot;
};

class Traits
{
public:
    enum QNameFormat
    {
        qnfWithColons,
        qnfWithDot
    };

    virtual ~Traits();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual ASString GetQualifiedName(QNameFormat f) const;

    bool IsUserDefined() const { return ((Flags >> 4) & 1) != 0; }
    ASVM& GetVM() const { return *pVM; }

    char Pad08[0x68];
    unsigned short Flags;
    char Pad72[0xe];
    ASVM* pVM;
};

namespace Instances
{
namespace fl
{
class Object
{
public:
    const Traits& GetTraits() const { return *pTraits; }
    ASVM& GetVM() const { return GetTraits().GetVM(); }

    char Pad00[0x28];
    Traits* pTraits;
    char Pad30[0x10];
};
}

namespace fl_display
{
class BitmapData : public fl::Object
{
public:
    bool CreateLibraryObject(ImageResource* imgRes, MovieDefImpl* defImpl);

    Ptr<ImageResource> pImageResource;
    Ptr<Render::ImageBase> pImage;
    Ptr<MovieDefImpl> pDefImpl;
    unsigned Width;
    unsigned Height;
    bool Transparent;
    unsigned ClearColor;
};

// src: PC_PDB_2019 0x14224fe60
bool BitmapData::CreateLibraryObject(ImageResource* imgRes, MovieDefImpl* defImpl)
{
    if (imgRes)
    {
        pImageResource = imgRes;
        pImage = imgRes->GetImage();
        pDefImpl = defImpl;
        return false;
    }

    ASVM& asvm = GetVM();
    MovieDefImpl* pdefImpl = asvm.GetResourceMovieDef(this);
    if (pdefImpl && GetTraits().IsUserDefined())
    {
        ASString className = GetTraits().GetQualifiedName(Traits::qnfWithDot);
        ResourceBindData resBindData;
        if (!asvm.GetMovieImpl()->FindExportedResource(pdefImpl, &resBindData, className.ToCStr()))
        {
            MovieRoot* proot = asvm.pMovieRoot;
            if (proot->GetMovieImpl()->GetLog())
                proot->GetMovieImpl()->GetLog()->LogWarning("Attaching a bitmap with class '%s' failed", className.ToCStr());
            return false;
        }
        else if (resBindData.pResource)
        {
            if (resBindData.pResource->GetResourceType() == Resource::RT_Image)
            {
                ImageResource* pimageRes = static_cast<ImageResource*>(resBindData.pResource.GetPtr());
                pImageResource = pimageRes;
                pImage = pimageRes->GetImage();
                if (resBindData.pBinding)
                    pDefImpl = resBindData.pBinding->GetOwnerDefImpl();
                else
                    pDefImpl = pdefImpl;
            }
        }
    }
    return false;
}
}
}
}
}
}
}   // namespace f4m_14224fe60

// @f4 0x1422500f0
// Scaleform::GFx::AS3::Instances::fl_display::Bitmap::CreateStageObject   as3_obj_display_bitmap.cpp:193
namespace f4m_142250100 {
// src: PC_PDB_2019 0x142250100 (function name, local names)
// src: PDB 1.10.155 (class, struct, union, member, method, enumerator and parameter names, layouts, virtual slots, base
// classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (class)
    template <int Id>
    class NewOverrideBase
    {
    };

    // src: PDB 1.10.155 (member, assignment from an object, the conversion to a pointer)
    template <class Element>
    class Ptr
    {
    public:
        operator Element*() const { return pObject; }

        // takes over the reference the caller holds
        const Ptr& operator=(Element& object)
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = &object;
            return *this;
        }

    private:
        Element* pObject;
    };

    // src: PDB 1.10.155 (slot 0, member)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

    private:
        int RefCount;
    };

    // src: PDB 1.10.155 (base, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void Release() const;
    };

    // src: PDB 1.10.155 (base; size)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    private:
        uint8_t unknown010[0x8];
    };

    // src: PDB 1.10.155 (base)
    template <class Parent, int Id>
    class RefCountBaseStatImpl : public Parent
    {
    };

    // src: PDB 1.10.155 (base)
    template <class Owner, int Id>
    class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Id>
    {
    };

    namespace GFx
    {
        class ASStringNode;
        class CharacterDef;
        class MovieDefImpl;
        class MovieImpl;
        class InteractiveObject;

        // src: PDB 1.10.155 (member, constructors, the invalid id)
        class ResourceId
        {
        public:
            enum IdTypeConstants
            {
                InvalidId = 0x40000
            };

            explicit ResourceId() { Id = InvalidId; }
            ResourceId(const ResourceId& src) { Id = src.Id; }

        private:
            unsigned long Id;
        };

        // src: PDB 1.10.155 (enumeration, the enumerator used here)
        class CharacterDef
        {
        public:
            enum CharacterDefType
            {
                Bitmap = 8
            };
        };

        // src: PDB 1.10.155 (slots 0 and 2, the type enumeration and its masks, GetResourceType)
        class Resource
        {
        public:
            enum ResourceType
            {
                RT_Image = 1,
                RT_TypeCode_Mask = 0xFF00,
                RT_TypeCode_Shift = 8
            };

            virtual ~Resource();
            virtual void unknown008();
            virtual unsigned int GetResourceTypeCode() const;

            ResourceType GetResourceType() const
            {
                return (ResourceType)((GetResourceTypeCode() & RT_TypeCode_Mask) >> RT_TypeCode_Shift);
            }
        };

        // src: PDB 1.10.155 (base)
        class ImageResource : public Resource
        {
        };

        // src: PDB 1.10.155 (members, constructor)
        struct CharacterCreateInfo
        {
            CharacterCreateInfo() : pCharDef(0), pBindDefImpl(0), pResource(0) {}

            CharacterDef* pCharDef;
            MovieDefImpl* pBindDefImpl;
            Resource* pResource;
        };

        // src: PDB 1.10.155 (slot 0)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
        };

        // src: PDB 1.10.155 (bases, member, GetAvmObjImpl): the display object's ActionScript side sits
        // AvmObjOffset four-byte units into it
        class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>
        {
        public:
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
            }

        private:
            uint8_t unknown018[0x55];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (slots 0 and 4 with their names); the slots this function does not call are named by
        // their vtable offsets
        class ASSupport
        {
        public:
            virtual ~ASSupport();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual DisplayObjectBase* CreateCharacterInstance(MovieImpl* movieRoot, const CharacterCreateInfo& ccinfo,
                                                               InteractiveObject* pparent, ResourceId rid,
                                                               CharacterDef::CharacterDefType type) = 0;
        };

        // src: PDB 1.10.155 (members, GetMovieImpl, GetASSupport)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }
            ASSupport* GetASSupport() const { return pASSupport; }

        private:
            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
            Ptr<ASSupport> pASSupport;
        };

        namespace AS3
        {
            class Object;
            class WeakProxy;
            class VMAppDomain;
            class MovieRoot;

            // src: PDB 1.10.155 (member, constructors, the conversion to bool)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}

                operator bool() const { return Result; }

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, members, the kinds used here and the masks, constructor, destructor, Release
            // and the helpers it calls): an ActionScript value; its value union as the PDB declares it, of which
            // only the number is used here
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kClassTraits = 9
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}
                    VU(float number) : VNumber(number) {}

                    double VNumber;
                    VStruct VS;
                };

                Value(float number) : Flags(kNumber), value(number) {}
                ~Value() { Release(); }

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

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
                            ReleaseInternal();
                        }
                    }
                }

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, constructor, destructor, the conversions and member access, Release)
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                operator T*() const { return pObject; }
                T* operator->() const { return pObject; }

            private:
                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            // src: PDB 1.10.155 (ConstructBuiltinObject, constructBuiltinObject and their parameters; size)
            class VM
            {
            public:
                template <class Instance>
                CheckResult ConstructBuiltinObject(SPtr<Instance>& pobj, const char* gname, unsigned int argc = 0,
                                                   const Value* argv = 0)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(pobj), gname, argc, argv);
                }

            private:
                CheckResult constructBuiltinObject(SPtr<Object>& pobj, const char* gname, unsigned int argc,
                                                   const Value* argv);

                uint8_t unknown000[0x2d0];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object;
                }
            }

            // src: PDB 1.10.155 (base, member, GetMovieRoot, GetResourceMovieDef)
            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }
                MovieDefImpl* GetResourceMovieDef(Instances::fl::Object* instance) const;

            private:
                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (base, member, GetVM, GetAppDomain)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }
                VMAppDomain& GetAppDomain() const;

            private:
                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

            private:
                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base; size)
                    class Object : public AS3::Object
                    {
                    private:
                        uint8_t unknown030[0x10];
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (base; size)
                    class EventDispatcher : public fl::Object
                    {
                    private:
                        uint8_t unknown040[0x18];
                    };
                }

                namespace fl_display
                {
                    class BitmapData;

                    // src: PDB 1.10.155 (base, member, FindLibarySymbol)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        bool FindLibarySymbol(CharacterCreateInfo* pccinfo, MovieDefImpl* movieDef) const;

                    protected:
                        uint8_t unknown058[0x8];
                        Ptr<GFx::DisplayObject> pDispObj;
                    };
                }
            }

            // src: PDB 1.10.155 (base, FindLibrarySymbolInAllABCs)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                bool FindLibrarySymbolInAllABCs(const Instances::fl_display::DisplayObject* pobj,
                                                CharacterCreateInfo* pccinfo);
            };

            // src: PDB 1.10.155 (bases, AssignAS3Obj, SetAppDomain)
            class AvmDisplayObj : public AvmDisplayObjBase, public NewOverrideBase<323>
            {
            public:
                void AssignAS3Obj(Instances::fl_display::DisplayObject* pobj);
                void SetAppDomain(VMAppDomain& appDomain);
            };

            // the ActionScript side of a display object, none for none
            inline AvmDisplayObj* ToAvmDisplayObj(GFx::DisplayObject* po)
            {
                if (!po)
                {
                    return 0;
                }
                return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
            }

            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, CreateLibraryObject)
                    class BitmapData : public fl::Object
                    {
                    public:
                        bool CreateLibraryObject(ImageResource* pimgRes, MovieDefImpl* movieDef);
                    };

                    // src: PDB 1.10.155 (base, SetBitmapData, CreateStageObject)
                    class Bitmap : public DisplayObject
                    {
                    public:
                        void SetBitmapData(BitmapData* pbmpData);

                    protected:
                        virtual GFx::DisplayObject* CreateStageObject();
                    };

                    // The stage object of a Bitmap made by ActionScript's new: the library symbol linked to this
                    // class (in its own movie, else in any loaded one), created as a bitmap character; when that
                    // symbol is an image, a BitmapData of it is created and attached. Nothing without a movie.
                    GFx::DisplayObject* Bitmap::CreateStageObject()
                    {
                        if (!pDispObj)
                        {
                            ASVM& machine = static_cast<ASVM&>(GetVM());
                            MovieRoot* movieRoot = machine.GetMovieRoot();

                            MovieDefImpl* movieDef = machine.GetResourceMovieDef(this);

                            if (movieDef)
                            {
                                CharacterCreateInfo ccinfo;
                                ccinfo.pCharDef = 0;

                                if (!FindLibarySymbol(&ccinfo, movieDef))
                                {
                                    if (!movieRoot->FindLibrarySymbolInAllABCs(this, &ccinfo))
                                    {
                                        ccinfo.pCharDef = 0;
                                        ccinfo.pResource = 0;
                                    }
                                }

                                pDispObj = *static_cast<GFx::DisplayObject*>(movieRoot->GetASSupport()->CreateCharacterInstance(
                                    movieRoot->GetMovieImpl(), ccinfo, 0, ResourceId(), CharacterDef::Bitmap));
                                AvmDisplayObj* avmObject = ToAvmDisplayObj(pDispObj);
                                avmObject->AssignAS3Obj(this);
                                avmObject->SetAppDomain(GetTraits().GetAppDomain());

                                if (ccinfo.pResource && ccinfo.pResource->GetResourceType() == Resource::RT_Image)
                                {
                                    Value params[] = { Value(0.f), Value(0.f) };
                                    SPtr<BitmapData> bmpData;
                                    if (machine.ConstructBuiltinObject(bmpData, "flash.display.BitmapData", 2, params))
                                    {
                                        if (bmpData->CreateLibraryObject(static_cast<ImageResource*>(ccinfo.pResource),
                                                                         ccinfo.pBindDefImpl))
                                        {
                                            SetBitmapData(bmpData);
                                        }
                                    }
                                }
                            }
                        }
                        return pDispObj;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142250100

// @f4 0x142250e90
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::FindLibarySymbol   as3_obj_display_displayobject.cpp:1217
namespace f4m_142250ea0 {
// src: PC_PDB_2019 0x142250ea0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, virtual slots, enum values)
namespace Scaleform
{
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008();
        virtual void unknown010();
        virtual void unknown018();
        virtual void unknown020();
        virtual void unknown028();
        virtual void unknown030();
        virtual void unknown038();
        virtual void unknown040();
        virtual void unknown048();
        virtual void unknown050();
        virtual void unknown058();
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (members, HeapType, GetData)
    class String
    {
    public:
        enum HeapType
        {
            HT_Mask = 3
        };

        struct DataDesc
        {
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    Scaleform_Memory_pGlobalHeap->Free(this);
                }
            }

            unsigned __int64 Size;
            long RefCount;
            char Data[1];
        };

        String(const char* text);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~(unsigned __int64)HT_Mask); }

        unsigned __int64 HeapTypeBits;
    };

    namespace GFx
    {
        class MovieDefImpl;

        // src: PDB 1.10.155 (members, slots, ResourceType)
        class Resource
        {
        public:
            enum ResourceType
            {
                RT_CharacterDef_Bit = 0x80,
                RT_TypeCode_Mask = 0xff00,
                RT_TypeCode_Shift = 8
            };

            virtual ~Resource();
            virtual void unknown008();
            virtual unsigned int GetResourceTypeCode() const;

            void Release();
            ResourceType GetResourceType() const
            {
                return ResourceType((GetResourceTypeCode() & RT_TypeCode_Mask) >> RT_TypeCode_Shift);
            }

            long RefCount;
            void* pLib;
        };

        // src: PDB 1.10.155 (base)
        class CharacterDef : public Resource
        {
        };

        // src: PDB 1.10.155 (members, GetOwnerDefImpl; the two-member union as its used member plus a gap)
        class ResourceBinding
        {
        public:
            MovieDefImpl* GetOwnerDefImpl() const { return pOwnerDefImpl; }

            uint8_t unknown000[0x48];
            union
            {
                MovieDefImpl* pOwnerDefImpl;
                uint8_t unknown048[0x8];
            };
        };

        // src: PDB 1.10.155 (members)
        struct CharacterCreateInfo
        {
            CharacterDef* pCharDef;
            MovieDefImpl* pBindDefImpl;
            Resource* pResource;
        };

        // src: PDB 1.10.155 (members, Release, ReleaseNode)
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            const char* pData;
            uint8_t unknown008[0x10];
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, ToCStr)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
        };

        // src: PDB 1.10.155 (base, destructor)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };
    }

    template <class> class Ptr;

    // src: PDB 1.10.155 (member, destructor, GetPtr, operator->)
    template <>
    class Ptr<GFx::Resource>
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        GFx::Resource* operator->() const { return pObject; }
        GFx::Resource* GetPtr() const { return pObject; }

        GFx::Resource* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members)
        struct ResourceBindData
        {
            Ptr<Resource> pResource;
            ResourceBinding* pBinding;

            ResourceBindData() : pBinding(0) {}
        };

        // src: PDB 1.10.155 (FindExportedResource)
        class MovieImpl
        {
        public:
            bool FindExportedResource(MovieDefImpl* owner, ResourceBindData* result, const String& exportName);
        };

        // src: PDB 1.10.155 (member)
        class ASMovieRootBase
        {
        public:
            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (member, GetPtr)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (size)
            class VM
            {
            public:
                uint8_t unknown000[0x2d0];
            };

            // src: PDB 1.10.155 (base)
            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (base, member, GetMovieImpl)
            class ASVM : public VM
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieRoot->pMovieImpl; }

                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (slots 1 and 5, QNameFormat, members, GetVM, GetParent, IsAbcObject, IsUserDefined)
            class Traits
            {
            public:
                enum QNameFormat
                {
                    qnfWithColons = 0,
                    qnfWithDot = 1
                };

                virtual void unknown000();
                virtual ~Traits();
                virtual void unknown010();
                virtual void unknown018();
                virtual void unknown020();
                virtual ASString GetQualifiedName(QNameFormat style) const = 0;

                VM& GetVM() const { return *pVM; }
                const Traits* GetParent() const { return pParent.GetPtr(); }
                // flag bit 4 marks traits that come from ABC byte code
                bool IsAbcObject() const { return (Flags & 0x10) != 0; }
                bool IsUserDefined() const { return IsAbcObject(); }

                uint8_t unknown008[0x68];
                __int64 Flags;
                uint8_t unknown078[0x8];
                VM* pVM;
                uint8_t unknown088[0x8];
                SPtr<const Traits> pParent;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                const Traits& GetTraits() const { return *pTraits.GetPtr(); }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base)
                    class EventDispatcher : public Object
                    {
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, FindLibarySymbol)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        bool FindLibarySymbol(CharacterCreateInfo* pccinfo, MovieDefImpl* pdefImpl) const;
                    };

                    bool DisplayObject::FindLibarySymbol(CharacterCreateInfo* pccinfo, MovieDefImpl* pdefImpl) const
                    {
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        pccinfo->pCharDef = 0;
                        pccinfo->pResource = 0;
                        pccinfo->pBindDefImpl = pdefImpl;

                        // walk up the class chain until some class is bound to an exported symbol
                        const Traits* traits = &GetTraits();
                        while (traits && traits->IsUserDefined() && !pccinfo->pCharDef && !pccinfo->pResource)
                        {
                            ASString className = traits->GetQualifiedName(Traits::qnfWithDot);
                            ResourceBindData resBindData;
                            if (vm.GetMovieImpl()->FindExportedResource(pdefImpl, &resBindData, className.ToCStr()))
                            {
                                if (resBindData.pResource->GetResourceType() & Resource::RT_CharacterDef_Bit)
                                {
                                    pccinfo->pCharDef = static_cast<CharacterDef*>(resBindData.pResource.GetPtr());
                                }
                                else
                                {
                                    pccinfo->pResource = resBindData.pResource.GetPtr();
                                }
                                pccinfo->pBindDefImpl = resBindData.pBinding->GetOwnerDefImpl();
                            }
                            else
                            {
                                traits = traits->GetParent();
                            }
                        }
                        return pccinfo->pCharDef != 0 || pccinfo->pResource != 0;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142250ea0

// @f4 0x142251cd0
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::GetImageResource   as3_obj_display_bitmapdata.cpp:1188
namespace f4m_142251ce0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo {
    AllocInfo(unsigned int statId) : StatId(statId) {}
    unsigned int StatId;
};

class MemoryHeap {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void* AllocAutoHeap(const void* paddr, UPInt size, const AllocInfo* info);  // 70
};

}  // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

namespace Render {
    class ImageBase;
    class DrawableImage;
}

template <class C>
class Ptr {
public:
    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }

    // Takes ownership of a newly created object (no AddRef).
    void SetPtr(C* p)
    {
        if (pObject)
            pObject->Release();
        pObject = p;
    }

    C* pObject;
};

namespace GFx {

    class Resource {
    public:
        enum ResourceUse { Use_None = 0, Use_Bitmap = 1 };

        void* operator new(UPInt size, const void* paddr)
        {
            AllocInfo info(2);
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(paddr, size, &info);
        }
        void operator delete(void* p, const void* paddr);

        void Release();

        void* pVtable;   // 00 (vtable kept opaque: no virtual calls here)
        char pad08[0x18 - 0x08];
    };

    class ImageResource : public Resource {
    public:
        ImageResource(Render::ImageBase* pimage, ResourceUse use);

        Render::ImageBase* pImage;  // 18
        char pad20[0x68 - 0x20];
    };

    namespace AS3 {
        namespace Instances {
            namespace fl {
                class Object {
                public:
                    char pad00[0x40];
                };
            }

            namespace fl_display {
                class BitmapData : public fl::Object {
                public:
                    ImageResource* GetImageResource();
                    Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bmp);

                    Ptr<ImageResource> pImageResource;  // 40
                    Ptr<Render::ImageBase> pImage;      // 48
                };
            }
        }
    }
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform;
using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x142251ce0
ImageResource* AS3::Instances::fl_display::BitmapData::GetImageResource()
{
    if (!pImageResource) {
        if (!pImage)
            getDrawableImageFromBitmapData(this);
        if (pImage) {
            ImageResource* pres = new (pImage.GetPtr()) ImageResource(pImage, Resource::Use_Bitmap);
            pImageResource.SetPtr(pres);
            return pres;
        }
        return 0;
    }
    return pImageResource;
}
}   // namespace f4m_142251ce0

// @f4 0x1422528e0
// Scaleform::GFx::AS3::Instances::fl_display::Loader::InitInstance   as3_obj_display_loader.cpp:212
namespace f4m_1422528f0 {
// src: PC_PDB_2019 0x1422528f0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, constructor)
    class StringDataPtr
    {
    public:
        StringDataPtr(const char* str) : pStr(str), Size(str ? strlen(str) : 0) {}

        const char* pStr;
        unsigned __int64 Size;
    };

    // src: PDB 1.10.155 (member, operator->)
    template <class T>
    class Ptr
    {
    public:
        operator T*() const { return pObject; }
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        class AvmDisplayObjBase;

        // src: PDB 1.10.155 (member, GetAvmObjImpl)
        class DisplayObjectBase
        {
        public:
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
            }

            uint8_t unknown000[0x6d];
            unsigned char AvmObjOffset;
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (class)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
        };

        namespace AS3
        {
            class VM;
            class VMAppDomain;
            class Value;
            template <int Id> class RefCountCollector;

            // src: PDB 1.10.155 (members, AddRef, Release, ReleaseInternal)
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>* prcc,
                                             void (*op)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffff; }
                void Release() const
                {
                    if ((RefCount & 0x3fffff) == 0)
                    {
                        return;
                    }
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            protected:
                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (member, constructor, destructor, AddRef, Release, operator->, GetPtr, SetPtr)
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* p) : pObject(p) { AddRef(); }
                ~SPtr() { Release(); }

                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }
                SPtr& SetPtr(T* p);
                SPtr& operator=(T* p) { return SetPtr(p); }

                T* pObject;

            private:
                void AddRef() const
                {
                    if (pObject)
                    {
                        pObject->AddRef();
                    }
                }
                void Release() const
                {
                    if (pObject && !(reinterpret_cast<unsigned __int64>(pObject) & 1))
                    {
                        pObject->Release();
                    }
                }
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class Traits;

            // src: PDB 1.10.155 (members, GetVM, InitInstance)
            class Object : public GASRefCountBase
            {
            public:
                virtual void InitInstance(bool extCall);

                VM& GetVM() const;

                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            inline VM& Object::GetVM() const { return pTraits.GetPtr()->GetVM(); }

            // src: PDB 1.10.155 (members, GetClass, GetCurrentAppDomain)
            class VM
            {
            public:
                Class* GetClass(const StringDataPtr& gname, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain.GetPtr(); }

                uint8_t unknown000[0x1a0];
                SPtr<VMAppDomain> CurrentDomain;
            };

            // src: PDB 1.10.155 (ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc = 0, const Value* argv = 0)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);
            };

            namespace Instances
            {
                namespace fl_display
                {
                    class DisplayObject;
                    class Loader;
                }

                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (size)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        uint8_t unknown040[0x18];
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, member, SetLoader)
                    class LoaderInfo : public fl_events::EventDispatcher
                    {
                    public:
                        void SetLoader(Loader* loader) { pLoader = loader; }

                        uint8_t unknown058[0x10];
                        SPtr<Loader> pLoader;
                    };

                    // src: PDB 1.10.155 (base, members)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        virtual GFx::DisplayObject* CreateStageObject();

                        SPtr<LoaderInfo> pLoaderInfo;
                        Ptr<GFx::DisplayObject> pDispObj;
                        uint8_t unknown068[0x8];
                    };

                    // src: PDB 1.10.155 (base, members)
                    class InteractiveObject : public DisplayObject
                    {
                    public:
                        uint8_t unknown070[0x8];
                    };

                    class DisplayObjectContainer : public InteractiveObject
                    {
                    };

                    // src: PDB 1.10.155 (base, member)
                    class Loader : public DisplayObjectContainer
                    {
                    public:
                        virtual void InitInstance(bool extCall);
                        virtual GFx::DisplayObject* CreateStageObject();

                        SPtr<LoaderInfo> pContentLoaderInfo;
                    };
                }
            }

            // src: PDB 1.10.155 (base, members, GetAS3Obj)
            class AvmDisplayObj : public GFx::AvmDisplayObjBase
            {
            public:
                Instances::fl_display::DisplayObject* GetAS3Obj() const
                {
                    Instances::fl_display::DisplayObject* obj =
                        pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
                    unsigned __int64 value = reinterpret_cast<unsigned __int64>(obj);
                    if (value & 1)
                    {
                        value -= 1;
                    }
                    return reinterpret_cast<Instances::fl_display::DisplayObject*>(value);
                }

                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
            };

            // src: PDB 1.10.155 (function name)
            inline AvmDisplayObj* ToAvmDisplayObj(GFx::DisplayObject* po)
            {
                if (!po)
                {
                    return 0;
                }
                return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
            }

            namespace Instances
            {
                namespace fl_display
                {
                    void Loader::InitInstance(bool extCall)
                    {
                        ASVM& vm = static_cast<ASVM&>(GetVM());

                        if (!extCall)
                        {
                            SPtr<AS3::Object> loaderInfoClass =
                                vm.GetClass("flash.display.LoaderInfo", vm.GetCurrentAppDomain());
                            vm.ConstructInstance(pContentLoaderInfo, loaderInfoClass.GetPtr());
                            pContentLoaderInfo->SetLoader(this);
                            Loader::CreateStageObject();
                        }
                        else
                        {
                            if (pDispObj)
                            {
                                DisplayObject* displayObject = ToAvmDisplayObj(pDispObj)->GetAS3Obj();
                                if (displayObject && displayObject->pLoaderInfo.GetPtr())
                                {
                                    displayObject->pLoaderInfo->SetLoader(this);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422528f0

// @f4 0x1422541d0
// Scaleform::GFx::AS3::Instances::fl_display::Loader::QueueInitEvent   as3_obj_display_loader.cpp:304
namespace f4m_1422541e0 {
// src: PC_PDB_2019 0x1422541e0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (slot 0, member, AddRef, Release)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

        void AddRef() const { RefCount++; }
        void Release() const;

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (AddRef, Release)
    class RefCountImpl
    {
    public:
        void Scaleform_RefCountImpl_AddRef();   // RefCountImpl::AddRef (src: PDB 1.10.155)
        void Scaleform_RefCountImpl_Release();   // RefCountImpl::Release (src: PDB 1.10.155)
    };

    template <class T> class Ptr;

    namespace GFx
    {
        class DisplayObject : public RefCountNTSImpl
        {
        };

        namespace AS3
        {
            class NotifyLoadInitC : public RefCountImpl
            {
            };
        }
    }

    // src: PDB 1.10.155 (member, operator=, conversion)
    template <>
    class Ptr<GFx::DisplayObject>
    {
    public:
        Ptr& operator=(GFx::DisplayObject* p)
        {
            if (p)
            {
                p->AddRef();
            }
            if (pObject)
            {
                pObject->Release();
            }
            pObject = p;
            return *this;
        }

        operator GFx::DisplayObject*() const { return pObject; }

        GFx::DisplayObject* pObject;
    };

    // src: PDB 1.10.155 (member, constructors, destructor, operator=)
    template <>
    class Ptr<GFx::AS3::NotifyLoadInitC>
    {
    public:
        Ptr(const Ptr& src) : pObject(src.pObject)
        {
            if (pObject)
            {
                pObject->Scaleform_RefCountImpl_AddRef();
            }
        }
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Scaleform_RefCountImpl_Release();
            }
        }

        Ptr& operator=(GFx::AS3::NotifyLoadInitC* p)
        {
            if (p)
            {
                p->Scaleform_RefCountImpl_AddRef();
            }
            if (pObject)
            {
                pObject->Scaleform_RefCountImpl_Release();
            }
            pObject = p;
            return *this;
        }

        Ptr& operator=(const Ptr& src)
        {
            if (src.pObject)
            {
                src.pObject->Scaleform_RefCountImpl_AddRef();
            }
            if (pObject)
            {
                pObject->Scaleform_RefCountImpl_Release();
            }
            pObject = src.pObject;
            return *this;
        }

        GFx::AS3::NotifyLoadInitC* pObject;
    };

    namespace GFx
    {
        namespace AS3
        {
            class VM;

            namespace Instances
            {
                namespace fl_display
                {
                    class DisplayObject;
                    class LoaderInfo;
                }
            }

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator=, SetPtr)
            template <>
            class SPtr<Instances::fl_display::DisplayObject>
            {
            public:
                SPtr& operator=(Instances::fl_display::DisplayObject* p) { return SetPtr(p); }
                SPtr& SetPtr(Instances::fl_display::DisplayObject* p);

                Instances::fl_display::DisplayObject* pObject;
            };

            // src: PDB 1.10.155 (member, conversion)
            template <>
            class SPtr<Instances::fl_display::LoaderInfo>
            {
            public:
                operator Instances::fl_display::LoaderInfo*() const { return pObject; }

                Instances::fl_display::LoaderInfo* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, SetUndefined, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kClassTraits = 9
                };

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                void SetKind(KindType kind) { Flags = (Flags & ~0x1f) | kind; }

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

                void SetUndefined()
                {
                    Release();
                    SetKind(kUndefined);
                }

                void AS3_Value_ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                uint8_t unknown004[0x1c];

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (ActionLevel, ActionEntry, ActionQueueType, InsertEmptyAction)
            class MovieRoot
            {
            public:
                enum ActionLevel
                {
                    AL_Manual = 6
                };

                struct ActionEntry
                {
                    enum EntryType
                    {
                        Entry_None = 0,
                        Entry_Event = 1,
                        Entry_Function = 2,
                        Entry_CFunction = 3
                    };

                    typedef void (*CFunctionPtr)(const ActionEntry& entry);

                    // forced inline, as the library declares it
                    __forceinline void SetAction(DisplayObject* pcharacter, Instances::fl_display::DisplayObject* pas3, CFunctionPtr func)
                    {
                        Type = Entry_CFunction;
                        pCharacter = pcharacter;
                        pAS3Obj = pas3;
                        CFunction = func;
                        Function.SetUndefined();
                        pNLoadInitCL = 0;
                    }

                    ActionEntry* pNextEntry;
                    EntryType Type;
                    Ptr<DisplayObject> pCharacter;
                    SPtr<Instances::fl_display::DisplayObject> pAS3Obj;
                    uint8_t unknown020[0x18];
                    Value Function;
                    CFunctionPtr CFunction;
                    Ptr<NotifyLoadInitC> pNLoadInitCL;
                };

                class ActionQueueType
                {
                public:
                    ActionEntry* InsertEntry(ActionLevel lvl);
                };

                ActionEntry* InsertEmptyAction(ActionLevel lvl) { return ActionQueue.InsertEntry(lvl); }

                uint8_t unknown000[0x88];
                ActionQueueType ActionQueue;
            };

            // src: PDB 1.10.155 (member)
            class VM
            {
            public:
                uint8_t unknown000[0x2d0];
            };

            // src: PDB 1.10.155 (base, member, GetMovieRoot)
            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }

                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
                uint8_t unknown030[0x30];
            };

            namespace Instances
            {
                namespace fl_display
                {
                    void Instances_fl_display_ExecuteInitEventCFunc(const MovieRoot::ActionEntry& entry);   // ExecuteInitEventCFunc (src: PDB 1.10.155)

                    // src: PDB 1.10.155 (member)
                    class DisplayObject : public Object
                    {
                    public:
                        Ptr<GFx::DisplayObject> pDispObj;
                    };

                    class DisplayObjectContainer : public DisplayObject
                    {
                    public:
                        uint8_t unknown068[0x10];
                    };

                    // src: PDB 1.10.155 (base, member, QueueInitEvent)
                    class Loader : public DisplayObjectContainer
                    {
                    public:
                        void QueueInitEvent(GFx::DisplayObject* obj, Ptr<NotifyLoadInitC> pnLoadInitCL);

                        SPtr<LoaderInfo> pContentLoaderInfo;
                    };

                    void Loader::QueueInitEvent(GFx::DisplayObject* obj, Ptr<NotifyLoadInitC> pnLoadInitCL)
                    {
                        if (pContentLoaderInfo)
                        {
                            MovieRoot* root = static_cast<const ASVM&>(GetVM()).GetMovieRoot();
                            MovieRoot::ActionEntry* entry = root->InsertEmptyAction(MovieRoot::AL_Manual);
                            if (entry)
                            {
                                entry->SetAction(pDispObj, this, Instances_fl_display_ExecuteInitEventCFunc);
                                entry->pCharacter = obj;
                                entry->pNLoadInitCL = pnLoadInitCL;
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422541e0

// @f4 0x142255280
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Set   as3_obj_display_movieclip.cpp:749
namespace f4m_142255290 {
namespace Scaleform {
class MemoryHeap {
    struct VTable {
        void *heapOperations[10];
        void *(*Alloc)(MemoryHeap *, size_t, void *);
        void *(*Realloc)(MemoryHeap *, void *, size_t);
    };
    const VTable *operations;

  public:
    void *Alloc(size_t size) { return operations->Alloc(this, size, 0); }
    void *Realloc(void *p, size_t size) { return operations->Realloc(this, p, size); }
};
extern MemoryHeap *Scaleform_Memory_pGlobalHeap;

namespace Alg {
template <class Array, class Less> void QuickSortSliced(Array &, size_t, size_t, Less);
}
namespace GFx {
namespace AS3 {
class Value {
    unsigned Flags;
    void *Bonus, *V1, *V2;
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();
    void ReleaseInternal();

  public:
    enum Kind { RefCounted = 10 };
    Kind kind() const { return static_cast<Kind>(Flags & 31); }
    static const Value &GetUndefined();
    void Assign(const Value &);
    Value(const Value &v) : Flags(v.Flags), Bonus(v.Bonus), V1(v.V1), V2(v.V2) {
        if (v.kind() > 9) {
            if (static_cast<unsigned char>(v.Flags >> 9) & 1)
                v.AddRefWeakRef();
            else
                v.AddRefInternal();
        }
    }
    ~Value() {
        if (kind() > 9) {
            if (static_cast<unsigned char>(Flags >> 9) & 1)
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
};

namespace Instances {
namespace fl_display {
class MovieClip {
  public:
    class FrameScript {
      public:
        struct Descr {
            Value Script;
            unsigned Frame;
            Descr(unsigned frame) : Script(Value::GetUndefined()), Frame(frame) {}
            Descr(const Descr &);
            void operator=(const Descr &other) {
                Script.Assign(other.Script);
                Frame = other.Frame;
            }
        };
        unsigned char *pData;
        unsigned short Count, TotalFrames;
        int bitmapSize() const { return ((TotalFrames + 31) / 32) * 4; }
        Descr *scripts() const { return reinterpret_cast<Descr *>(pData + bitmapSize()); }
        bool contains(unsigned frame) const { return (pData[size_t(frame) >> 3] & (1 << (frame & 7))) != 0; }
        void mark(unsigned frame) { pData[size_t(frame) >> 3] |= 1 << (frame & 7); }
        ptrdiff_t lowerBound(const Descr *table, const Descr &key) const {
            ptrdiff_t first = 0;
            for (ptrdiff_t remaining = Count; remaining > 0;) {
                ptrdiff_t half = remaining >> 1;
                ptrdiff_t middle = first + half;
                if (table[middle].Frame < key.Frame) {
                    first = middle + 1;
                    remaining -= half + 1;
                } else
                    remaining = half;
            }
            return first;
        }
        void resize(unsigned capacity) {
            const size_t size = bitmapSize() + capacity * sizeof(Descr);
            pData = static_cast<unsigned char *>(Scaleform_Memory_pGlobalHeap->Realloc(pData, size));
        }
        void sortScripts(Descr *sorted, unsigned valid);
        void Set(MemoryHeap *, unsigned, unsigned, const Descr *);
    };
};
typedef MovieClip::FrameScript::Descr Descr;
extern bool Alg_OperatorLess_Compare(const Descr &, const Descr &);

inline void MovieClip::FrameScript::sortScripts(Descr *sorted, unsigned valid) {
    if (Count != valid) {
        Count = static_cast<unsigned short>(valid);
        resize(Count);
    }
    Alg::QuickSortSliced(sorted, 0, Count, Alg_OperatorLess_Compare);
}
// src: PC_PDB_2019 0x142255290
void MovieClip::FrameScript::Set(MemoryHeap *pheap, unsigned totalFrames, unsigned cnt,
                                 const Descr *pdescriptors) {
    Descr *table;
    unsigned valid = 0;
    if (pData) {
        valid = Count;
        unsigned added = 0;
        for (ptrdiff_t i = int(cnt) - 1; i >= 0; --i) {
            unsigned frame = pdescriptors[i].Frame;
            if (frame >= TotalFrames)
                continue;
            if (!contains(frame)) {
                ++added;
                continue;
            }
            Descr *table = scripts();
            ptrdiff_t first = lowerBound(table, Descr(frame));
            table[first] = pdescriptors[i];
        }
        unsigned capacity = Count + added;
        if (added) {
            resize(capacity);
            table = scripts();
            int pos = int(capacity) - 1;
            for (int i = int(cnt) - 1; pos >= Count && i >= 0; --i) {
                unsigned frame = pdescriptors[i].Frame;
                if (frame < TotalFrames && !contains(frame)) {
                    new (table + pos--) Descr(pdescriptors[i]);
                    mark(frame);
                    ++valid;
                }
            }
            if (capacity != valid)
                memcpy(table + Count, table + valid, (capacity - valid) * sizeof(Descr));
            Count = static_cast<unsigned short>(capacity);
        }
    } else if (cnt) {
        Count = (unsigned short)(cnt < totalFrames ? cnt : totalFrames);
        TotalFrames = (unsigned short)totalFrames;
        pData = static_cast<unsigned char *>(pheap->Alloc(bitmapSize() + Count * sizeof(Descr)));
        if (!pData)
            return;
        memset(pData, 0, (TotalFrames + 7) / 8);
        Descr *initial = scripts();
        int i = Count - 1;
        int pos = i;
        for (; i >= 0; --i) {
            unsigned frame = pdescriptors[i].Frame;
            if (frame < TotalFrames && !contains(frame)) {
                new (initial + pos--) Descr(pdescriptors[i]);
                mark(frame);
                ++valid;
            }
        }
        if (Count != valid)
            memcpy(initial, initial + (Count - valid), valid * sizeof(Descr));
    }
    sortScripts(scripts(), valid);
}
}
}
}
}
}
}   // namespace f4m_142255290

// @f4 0x142256420
// Scaleform::GFx::AS3::AS3Vectoruint_DIPixelProvider::WriteNextPixel   as3_obj_display_bitmapdata.cpp:82
namespace f4m_142256430 {
namespace Scaleform
{
	typedef unsigned long UInt32;

	namespace Render
	{
		class DIPixelProvider
		{
		public:
			virtual ~DIPixelProvider();
			virtual void WriteNextPixel(UInt32 pixel) = 0;
		};
	}

	namespace GFx
	{
		namespace AS3
		{
			class CheckResult
			{
			public:
				bool Result;
			};

			namespace ClassTraits
			{
				class Traits;
			}

			class VM
			{
			public:
				const ClassTraits::Traits& GetClassTraitsUInt() const { return *TraitsUint; }

				char pad00[0x208];
				ClassTraits::Traits* TraitsUint;
			};

			class Traits
			{
			public:
				VM& GetVM() const { return *pVM; }

				char pad00[0x80];
				VM* pVM;
			};

			class Value;
			void AS3_Value_ReleaseInternal(Value* v); // Value::ReleaseInternal

			class Value
			{
			public:
				enum KindType
				{
					kUInt = 3,
					kString = 9
				};

				Value(UInt32 v) : Flags(kUInt), Bonus(0) { value.VU = v; }
				~Value()
				{
					if (IsRefCounted())
						Release();
				}

				KindType GetKind() const { return (KindType)(Flags & 0x1f); }
				bool IsRefCounted() const { return GetKind() > kString; }
				bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
				void Release()
				{
					if (IsWeakRef())
						ReleaseWeakRef();
					else
						AS3_Value_ReleaseInternal(this);
				}

			private:
				void ReleaseWeakRef();

				UInt32 Flags;
				void* Bonus;
				union
				{
					UInt32 VU;
					void* VP;
				} value;
				void* pExtra;
			};

			template <class T> class VectorBase
			{
			public:
				CheckResult Set(UInt32 ind, const Value& v, const ClassTraits::Traits& tr);
			};

			namespace Instances
			{
				namespace fl_vec
				{
					class Vector_uint
					{
					public:
						const Traits& GetTraits() const { return *pTraits; }
						VM& GetVM() const { return GetTraits().GetVM(); }

						char pad00[0x28];
						Traits* pTraits;
						char pad30[0x40 - 0x30];
						VectorBase<UInt32> V;
					};
				}
			}

			class AS3Vectoruint_DIPixelProvider : public Render::DIPixelProvider
			{
			public:
				virtual void WriteNextPixel(UInt32 pixel);

				UInt32 Location;
				Instances::fl_vec::Vector_uint& PixelVector;
			};

			// src: PC_PDB_2019 0x142256430 (Scaleform 4 AS3_Obj_Display_BitmapData.cpp)
			void AS3Vectoruint_DIPixelProvider::WriteNextPixel(UInt32 pixel)
			{
				PixelVector.V.Set(Location++, Value(pixel), PixelVector.GetVM().GetClassTraitsUInt());
			}
		}
	}
}
}   // namespace f4m_142256430

// @f4 0x1422566c0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::addChildAt   as3_obj_display_displayobjectcontainer.cpp:189
namespace f4m_1422566d0 {
// src: PC_PDB_2019 0x1422566d0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetPtr, conversion)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }
        operator T*() const { return pObject; }
        T* operator->() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (members, GetSize)
    template <class T, int Id, class Sizing>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, ReleaseNode, Release)
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, destructor)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };

        class AvmDisplayObjContainerBase
        {
        };

        // src: PDB 1.10.155 (slots up to ToAvmDispContainerBase)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
        };

        class DisplayObjContainer;

        // src: PDB 1.10.155 (members, GetAvmObjImpl, CharToDisplayObjContainer_Unsafe)
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();

            // the AVM object sits AvmObjOffset 32-bit words after the display object
            AvmDisplayObjBase* GetAvmObjImpl() { return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset); }

            DisplayObjContainer* CharToDisplayObjContainer_Unsafe();

            uint8_t unknown008[0x65];
            unsigned char AvmObjOffset;
            uint8_t unknown06e[0x2];
        };

        // src: PDB 1.10.155 (base, layout)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            uint8_t unknown070[0x20];
        };

        // src: PDB 1.10.155 (base, layout)
        class InteractiveObject : public DisplayObject
        {
        public:
            uint8_t unknown090[0x48];
        };

        // src: PDB 1.10.155 (member, GetCount)
        class DisplayList
        {
        public:
            struct DisplayEntry;

            unsigned __int64 GetCount() const { return DisplayObjectArray.GetSize(); }

            ArrayLH<DisplayEntry, 2, ArrayDefaultPolicy> DisplayObjectArray;
        };

        // src: PDB 1.10.155 (base, member, GetNumChildren)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            unsigned int GetNumChildren() const { return static_cast<unsigned int>(mDisplayList.GetCount()); }

            DisplayList mDisplayList;
        };

        inline DisplayObjContainer* DisplayObjectBase::CharToDisplayObjContainer_Unsafe()
        {
            return static_cast<DisplayObjContainer*>(this);
        }

        namespace AS3
        {
            // src: PDB 1.10.155 (bases' size, AddChildAt)
            class AvmInteractiveObj : public AvmDisplayObjBase
            {
            public:
                uint8_t unknown008[0x40];
            };

            // src: PDB 1.10.155 (bases, AddChildAt)
            class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
            {
            public:
                void AddChildAt(DisplayObjectBase* ch, unsigned int index);

                uint8_t unknown048[0x8];
            };

            // src: PDB 1.10.155 (ToAvmDisplayObjContainer); forced inline, as the library declares it
            __forceinline AvmDisplayObjContainer* ToAvmDisplayObjContainer(DisplayObjContainer* container)
            {
                if (!container)
                {
                    return 0;
                }
                return static_cast<AvmDisplayObjContainer*>(container->GetAvmObjImpl()->ToAvmDispContainerBase());
            }

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, AddRef, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffff; }
                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, operator*, operator=, SetPtr, Release)
            template <class T>
            class SPtr
            {
            public:
                T& operator*() const { return *pObject; }

                SPtr& operator=(T* p) { return SetPtr(p); }

                SPtr& SetPtr(T* p)
                {
                    if (p != pObject)
                    {
                        if (p)
                        {
                            p->AddRef();
                        }
                        Release();
                        pObject = p;
                    }
                    return *this;
                }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            // src: PDB 1.10.155 (ErrorID, Error, throw helpers)
            class VM
            {
            public:
                enum ErrorID
                {
                    eParamRangeError = 0x7d6,
                    eNullPointerError = 0x7d7,
                    eAddObjectItselfError = 0x7e8
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void AS3_VM_ThrowTypeError(const Error& error);   // VM::ThrowTypeError (src: PDB 1.10.155)
                void AS3_VM_ThrowArgumentError(const Error& error);   // VM::ThrowArgumentError (src: PDB 1.10.155)
                void AS3_VM_ThrowRangeError(const Error& error);   // VM::ThrowRangeError (src: PDB 1.10.155)
            };

            // src: PDB 1.10.155 (base, members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, members, slot CreateStageObject)
                    class DisplayObject : public AS3::Object
                    {
                    public:
                        virtual void unknownVirtual018();
                        virtual void unknownVirtual020();
                        virtual void unknownVirtual028();
                        virtual void unknownVirtual030();
                        virtual void unknownVirtual038();
                        virtual void unknownVirtual040();
                        virtual void unknownVirtual048();
                        virtual void unknownVirtual050();
                        virtual void unknownVirtual058();
                        virtual void unknownVirtual060();
                        virtual void unknownVirtual068();
                        virtual void unknownVirtual070();
                        virtual void unknownVirtual078();
                        virtual void unknownVirtual080();
                        virtual void unknownVirtual088();
                        virtual void unknownVirtual090();
                        virtual void unknownVirtual098();
                        virtual GFx::DisplayObject* CreateStageObject();

                        uint8_t unknown030[0x30];
                        Ptr<GFx::DisplayObject> pDispObj;
                    };

                    // src: PDB 1.10.155 (bases, addChildAt)
                    class DisplayObjectContainer : public DisplayObject
                    {
                    public:
                        void addChildAt(SPtr<DisplayObject>& result, DisplayObject* child, long index);
                    };

                    void DisplayObjectContainer::addChildAt(SPtr<DisplayObject>& result, DisplayObject* child, long index)
                    {
                        if (!child)
                        {
                            return GetVM().AS3_VM_ThrowTypeError(VM::Error(VM::eNullPointerError, GetVM()));
                        }
                        if (child == this)
                        {
                            return GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eAddObjectItselfError, GetVM()));
                        }

                        GFx::DisplayObjContainer* container = pDispObj->CharToDisplayObjContainer_Unsafe();

                        // the child needs its stage object before it can be placed
                        if (!child->pDispObj)
                        {
                            child->CreateStageObject();
                        }

                        result = 0;
                        if (index < 0 || index > static_cast<long>(container->GetNumChildren()))
                        {
                            GetVM().AS3_VM_ThrowRangeError(VM::Error(VM::eParamRangeError, GetVM()));
                        }
                        else
                        {
                            ToAvmDisplayObjContainer(container)->AddChildAt(child->pDispObj, index);
                            result = child;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422566d0

// @f4 0x1422568e0
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::addFrameScript   as3_obj_display_movieclip.cpp:320
namespace f4m_1422568f0 {
// src: PC_PDB_2019 0x1422568f0 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
// src: PDB 1.10.155 (class and its first slots)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, void*) = 0;
    virtual void DestroyArena(size_t) = 0;
    virtual bool ArenaIsEmpty(size_t) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
    virtual void SetLimitHandler(void*) = 0;
    virtual void SetLimit(size_t) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t, const void*) = 0;
    virtual void* Alloc(size_t, size_t, const void*) = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void Free(void*) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

// src: PDB 1.10.155 (Free)
class Memory
{
public:
    static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
};

// src: PDB 1.10.155 (class template and its delete operator)
template <int Tag>
class NewOverrideBase
{
public:
    static void operator delete(void* ptr) { Memory::Free(ptr); }
};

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

// src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode)
class ASStringManager
{
public:
    ASStringNode* GetNullStringNode() { return &NullStringNode; }

    unsigned char unknown000[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
    unsigned char unknown090[0x10];
};

// src: PDB 1.10.155 (struct, member pNode)
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, base, GetNode, GetManager, IsNull, GetSize, IsEmpty, operator[], SubstringNode)
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

    ASStringNode* GetNode() const { return pNode; }
    ASStringManager* GetManager() const { return pNode->pManager; }
    bool IsNull() const { return pNode == GetManager()->GetNullStringNode(); }
    unsigned int GetSize() const { return pNode->Size; }
    bool IsEmpty() const { return GetSize() == 0; }
    char operator[](unsigned int index) const { return pNode->pData[index]; }

    ASStringNode* SubstringNode(int start, int end) const;
};

// src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, Substring)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
    ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
};

// src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, GetBuiltinNodeHolder,
// GetBuiltin)
template <class Builtin, unsigned int Count>
class ASStringBuiltinManagerT
{
public:
    const ASStringNodeHolder& GetBuiltinNodeHolder(Builtin type) const { return Builtins[type]; }

    // a built-in node holder read as the string it holds
    const ASString& GetBuiltin(Builtin type) const
    {
        return reinterpret_cast<const ASString&>(GetBuiltinNodeHolder(type));
    }

    ASStringNodeHolder Builtins[Count];
    ASStringManager* pStringManager;
    const char** pStaticStrings;
};

namespace AS3
{
class Object;
class Traits;
class VM;
class StringManager;
class Multiname;
class AbsoluteIndex;

template <int Id>
class RefCountCollector;

namespace Instances
{
namespace fl
{
class XMLList;
}
}

// src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
// Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference
// count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
// the PDB lacks the enumerators); the collector links before it are one gap
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
public:
    enum States
    {
        State_InUse = 0,
        State_InCycle = 1,
        State_Garbage = 2,
        State_Root = 3,
        State_Removed = 4,
        State_TempInUse = 5
    };

    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();

    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }

    void Release() const
    {
        if (IsRefCntZero())
            return;

        Decrement();
        ReleaseInternal();
    }

private:
    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void Increment() const { ++RefCount; }
    void Decrement() const { --RefCount; }
    void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
    void ReleaseInternal() const;

    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;
};

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Namespace : public GASRefCountBase
{
public:
    unsigned char unknown028[0x40];
};
}
}

// src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, SetPtr,
// the assignment from a pointer, GetPtr, operator*, the conversion to a pointer, AddRef, Release); a pointer
// with its low bit set holds no reference
template <class T>
class SPtr
{
public:
    SPtr(T* v = 0) : pObject(v) { AddRef(); }
    ~SPtr() { Release(); }

    SPtr& SetPtr(T* object);

    SPtr& operator=(T* object) { return SetPtr(object); }

    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    operator T*() const { return pObject; }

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
            if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            else
                pObject->Release();
        }
    }

public:
    T* pObject;
};

// src: PDB 1.10.155 (class, base, members RefCount and pObject, AddRef, Release): the proxy a weak value holds
class WeakProxy : public NewOverrideBase<328>
{
public:
    void AddRef() const { ++RefCount; }

    void Release() const
    {
        if (--RefCount == 0)
            delete this;
    }

    mutable int RefCount;
    GASRefCountBase* pObject;
};

// src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck)
class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}

    void DoNotCheck() const {}
    operator bool() const { return Result; }

private:
    bool Result;
};

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
// enumerators, GetKind, IsString, IsObject, GetObjectA, AsString, operator=, Assign, AssignUnsafe, the
// weak-reference and kind helpers, AddRef, AddRefString, AddRefObject, AddRefClosure, AddRefInternal,
// AddRefWeakRef, Release, ReleaseInternal, ReleaseWeakRef, SetKind, SetWeakRef)
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kThunk = 5,
        kMethodInd = 6,
        kVTableInd = 7,
        kInstanceTraits = 8,
        kClassTraits = 9,
        kString = 10,
        kNamespace = 11,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction = 15,
        kThunkClosure = 16,
        kVTableIndClosure = 17
    };

    Value() : Flags(0), Bonus() {}
    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) { other.AddRef(); }

    CheckResult Convert2Int32(long& result) const;
    Value(const ASString& v);
    ~Value() { Release(); }

    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

    static bool IsString(const KindType k) { return k == kString; }
    bool IsString() const { return IsString(GetKind()); }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }

    Object* GetObjectA() const { return value.VS._1.VObj; }
    ASString AsString() const { return ASString(value); }

    Value& operator=(const ASString& v)
    {
        Assign(v);
        return *this;
    }

    Value& operator=(const Value& v)
    {
        Assign(v);
        return *this;
    }

    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }
    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }

    void SetNull()
    {
        Release();
        SetKind(kObject);
        value = static_cast<Object*>(0);
    }

    static const Value& GetUndefined();
    CheckResult ToStringValue(StringManager& sm);

    void Assign(const ASString& v);
    void Assign(const Value& other);
    void AssignUnsafe(const Value& other);

private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        Extra() : pWeakProxy(0) {}

        WeakProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors)
    union V1U
    {
        ASStringNode* VStr;
        Object* VObj;
        Instances::fl::Namespace* VNs;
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
        VU() {}
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }

        operator ASStringNode*() const { return VS._1.VStr; }

        double VNumber;
        VStruct VS;
    };

    // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
    void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }

    void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefObject() const;
    void AddRefClosure() const;
    void AddRefInternal() const;
    void ReleaseInternal();

    void AddRefWeakRef() const;
    void ReleaseWeakRef();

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

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PDB 1.10.155 (class)
class StringManager
{
};


}
}
}

namespace Scaleform
{
// src: PDB 1.10.155 (struct, member Capacity, GetCapacity, SetCapacity, GetGranularity)
struct ArrayDefaultPolicy
{
    size_t GetCapacity() const { return Capacity; }
    void SetCapacity(size_t capacity) { Capacity = capacity; }
    size_t GetGranularity() const { return 4; }
    bool NeverShrinking() const { return false; }

    size_t Capacity;
};

// src: PDB 1.10.155 (struct, member StatId, the constructor from an id, a file name and a line)
struct AllocInfo
{
    AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId) {}

    unsigned StatId;
};

// src: PDB 1.10.155 (class template, Alloc and Free)
template <int StatTag>
class AllocatorBaseGH
{
public:
    static void* Alloc(const void*, size_t size, const char*, unsigned)
    {
        AllocInfo info(StatTag, 0, 0);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* ptr)
    {
        if (ptr)
            Memory::Free(ptr);
    }
};

// src: PDB 1.10.155 (struct template, Construct, Destruct, DestructArray)
template <class T>
struct ConstructorCPP
{
    static bool IsMovable() { return false; }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, size_t count)
    {
        T* q = p + (count - 1);
        for (size_t i = 0; i < count; ++i, --q)
            q->~T();
    }
};

// src: PDB 1.10.155 (struct template, the bases)
template <class T, int StatTag>
struct AllocatorGH_CPP : public AllocatorBaseGH<StatTag>, public ConstructorCPP<T>
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy, the destructor, Reserve, ResizeNoConstruct)
template <class T, class AllocType, class Policy>
struct ArrayDataBase
{
    ArrayDataBase() : Data(0), Size(0) { Policy_.Capacity = 0; }
    ~ArrayDataBase()
    {
        AllocType::DestructArray(Data, Size);
        AllocType::Free(Data);
    }

    // sets the storage to at least the capacity (rounded to the granularity); the elements move over
    void Reserve(const void* pheapAddr, size_t newCapacity)
    {
        if (Policy_.NeverShrinking() && newCapacity < Policy_.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                AllocType::Free(Data);
                Data = 0;
            }
            Policy_.SetCapacity(0);
        }
        else
        {
            size_t gran = Policy_.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                T* newData = static_cast<T*>(AllocType::Alloc(pheapAddr, sizeof(T) * newCapacity, 0, 0));
                size_t i, s = (Size < newCapacity) ? Size : newCapacity;
                for (i = 0; i < s; ++i)
                {
                    AllocType::Construct(&newData[i], Data[i]);
                    AllocType::Destruct(&Data[i]);
                }
                for (i = s; i < Size; ++i)
                    AllocType::Destruct(&Data[i]);
                AllocType::Free(Data);
                Data = newData;
            }
            else
            {
                Data = static_cast<T*>(AllocType::Alloc(pheapAddr, sizeof(T) * newCapacity, 0, 0));
            }
            Policy_.SetCapacity(newCapacity);
        }
    }

    // resizes the storage; elements past the new size are destroyed, none are made
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;
        if (newSize < oldSize)
        {
            AllocType::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy_.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy_.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    size_t Size;
    Policy Policy_;
};

// src: PDB 1.10.155 (class template, member Data, operator[], PushBack)
template <class T, int StatTag, class Policy>
class ArrayCPP
{
public:
    T& operator[](size_t index) { return Data.Data[index]; }

    // grows by one and builds the element in place
    void PushBack(const T& val)
    {
        Data.ResizeNoConstruct(this, Data.Size + 1);
        AllocatorGH_CPP<T, StatTag>::Construct(Data.Data + Data.Size - 1, val);
    }

    ArrayDataBase<T, AllocatorGH_CPP<T, StatTag>, Policy> Data;
};

namespace GFx
{
class Sprite;

namespace AS3
{
class AvmDisplayObj;
}

// src: PDB 1.10.155 (class, the timeline definition: its virtual table up to GetFrameCount; the slots before are named by their offset)
class TimelineDef
{
public:
    virtual ~TimelineDef();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual unsigned GetFrameCount() const = 0;
};

// src: PDB 1.10.155 (class, the display object base: its virtual table up to slot 0x350, the sprite flag word and the
// offset of the AVM object; the slots and members between are named by their offset)
class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();

    // the sprite flag is 0x400 (a literal, the PDB lacks the enumerator)
    bool IsSprite() const { return (Flags & 0x400) != 0; }

    Sprite* CharToSprite();

    // the AVM object sits a number of words after the display object (the offset counts four-byte words)
    AS3::AvmDisplayObj* GetAvmObjImpl() { return reinterpret_cast<AS3::AvmDisplayObj*>(reinterpret_cast<unsigned*>(this) + AvmObjOffset); }

    unsigned char gap008[0x62];
    unsigned short Flags;
    unsigned char gap06c;
    unsigned char AvmObjOffset;
};

// src: PDB 1.10.155 (class, the interactive object: IsInPlayList and AddToOptimizedPlayList)
class InteractiveObject : public DisplayObjectBase
{
public:
    bool IsInPlayList() const;
    void AddToOptimizedPlayList();
};

// src: PDB 1.10.155 (class, GetFrameCount through pDef, GetCurrentFrame)
class Sprite : public InteractiveObject
{
public:
    virtual unsigned GetCurrentFrame() const;

    unsigned GetFrameCount() const { return pDef->GetFrameCount(); }

    unsigned char gap070[0x110 - 0x70];
    TimelineDef* pDef;
};

inline Sprite* DisplayObjectBase::CharToSprite() { return IsSprite() ? static_cast<Sprite*>(this) : 0; }

namespace AS3
{
// src: PDB 1.10.155 (class, member pDispObj and the flag byte, AS3_AvmDisplayObj_GetHeap)
class AvmDisplayObj
{
public:
    MemoryHeap* AS3_AvmDisplayObj_GetHeap() const;

    unsigned char gap000[0x18];
    InteractiveObject* pDispObj;
    unsigned char gap020[0x68 - 0x20];
    unsigned char Flags;
};

// src: PDB 1.10.155 (class, SetNeedExecuteFrameFlag)
class AvmSprite : public AvmDisplayObj
{
public:
    // the execute-frame flag is bit 1 of the flag byte (a literal, the PDB lacks the enumerator)
    void SetNeedExecuteFrameFlag()
    {
        Flags |= 2;
        if (pDispObj->IsInPlayList())
            pDispObj->AddToOptimizedPlayList();
    }
};

inline AvmSprite* ToAvmSprite(InteractiveObject* po) { return static_cast<AvmSprite*>(po->GetAvmObjImpl()); }

namespace Instances
{
namespace fl_display
{
// src: PDB 1.10.155 (class, the movie clip: the display object pointer, the frame script table and
// CreateStageObject; the slots and members between are named by their offset)
class MovieClip
{
public:
    virtual ~MovieClip();
virtual void unknown008();
virtual void unknown010();
virtual void unknown018();
virtual void unknown020();
virtual void unknown028();
virtual void unknown030();
virtual void unknown038();
virtual void unknown040();
virtual void unknown048();
virtual void unknown050();
virtual void unknown058();
virtual void unknown060();
virtual void unknown068();
virtual void unknown070();
virtual void unknown078();
virtual void unknown080();
virtual void unknown088();
virtual void unknown090();
virtual void unknown098();

    virtual void CreateStageObject();

    struct FrameScript
    {
        // src: PDB 1.10.155 (struct, members Method and Frame, the constructors)
        struct Descr
        {
            Descr(unsigned f, const Value& frMethod) : Method(frMethod), Frame(f) {}
            Descr(const Descr& o) : Method(o.Method), Frame(o.Frame) {}

            Value Method;
            unsigned Frame;
        };

        void Set(MemoryHeap* pheap, unsigned frameCount, unsigned n, const Descr* pdescr);
        const Descr* Get(unsigned frameNum);
    };

    void addFrameScript(Value& result, unsigned argc, const Value* const argv);

    unsigned char gap008[0x58];
    GFx::DisplayObjectBase* pDispObj;
    unsigned char gap068[0x80 - 0x68];
    FrameScript mFrameScript;
};

void MovieClip::addFrameScript(Value& result, unsigned argc, const Value* const argv)
{
    if (!pDispObj)
        CreateStageObject();

    GFx::Sprite* pspr = pDispObj->CharToSprite();
    if (pspr)
    {
        AvmSprite* avmSpr = ToAvmSprite(pspr);
        int n = argc / 2;
        ArrayCPP<FrameScript::Descr, 2, ArrayDefaultPolicy> frames;
        for (int i = 0, k = 0; i < n; ++i)
        {
            long frameNum;
            if (!argv[k++].Convert2Int32(frameNum))
                continue;

            FrameScript::Descr fr(frameNum, argv[k++]);
            frames.PushBack(fr);
        }
        mFrameScript.Set(avmSpr->AS3_AvmDisplayObj_GetHeap(), pspr->GetFrameCount(), n, &frames[0]);

        const FrameScript::Descr* pd = mFrameScript.Get(pspr->GetCurrentFrame());
        if (pd)
        {
            avmSpr->SetNeedExecuteFrameFlag();
        }
    }
}
}
}
}
}
}
}   // namespace f4m_1422568f0

// @f4 0x142256c90
// Scaleform::GFx::AS3::Instances::fl_display::Stage::alignSet   as3_obj_display_stage.cpp:178
namespace f4m_142256ca0 {
// src: PC_PDB_2019 0x142256ca0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and local names, helper names, layouts, base classes, enum values, virtual slots)
namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void ReleaseNode();
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, GetLength, GetCharAt, ToUpperNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            unsigned int GetLength() const;
            unsigned long GetCharAt(unsigned int index) const;
            ASStringNode* ToUpperNode() const;
        };

        // src: PDB 1.10.155 (base, constructor, destructor, ToUpper)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }

            ASString ToUpper() const { return ASString(ToUpperNode()); }
        };

        // src: PDB 1.10.155 (AlignType, slot SetViewAlignment)
        class Movie
        {
        public:
            enum AlignType
            {
                Align_Center = 0,
                Align_TopCenter = 1,
                Align_BottomCenter = 2,
                Align_CenterLeft = 3,
                Align_CenterRight = 4,
                Align_TopLeft = 5,
                Align_TopRight = 6,
                Align_BottomLeft = 7,
                Align_BottomRight = 8
            };

            virtual ~Movie();
            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual void SetViewAlignment(AlignType align) = 0;
        };

        // src: PDB 1.10.155 (base)
        class MovieImpl : public Movie
        {
        };

        // src: PDB 1.10.155 (member)
        class ASMovieRootBase
        {
        public:
            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (base, GetMovieImpl)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieImpl; }
            };

            class VM
            {
            };

            // src: PDB 1.10.155 (base, member, GetMovieImpl)
            class ASVM : public VM
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieRoot->GetMovieImpl(); }

                uint8_t unknown000[0x2d0];
                MovieRoot* pMovieRoot;
            };

            class Value;

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, operator*)
            template <class T>
            class SPtr
            {
            public:
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (bases, alignSet)
                    class Stage : public Object
                    {
                    public:
                        void alignSet(const Value& result, const ASString& value);
                    };

                    void Stage::alignSet(const Value& result, const ASString& value)
                    {
                        ASString alignStr = value.ToUpper();
                        unsigned long first = 0;
                        unsigned long second = 0;
                        int length = alignStr.GetLength();
                        if (length >= 1)
                        {
                            first = alignStr.GetCharAt(0);
                            if (length >= 2)
                            {
                                second = alignStr.GetCharAt(1);
                            }
                        }

                        // two letters name a corner in either order; one letter names an edge's middle
                        Movie::AlignType align;
                        if ((first == 'T' && second == 'L') || (first == 'L' && second == 'T'))
                        {
                            align = Movie::Align_TopLeft;
                        }
                        else if ((first == 'T' && second == 'R') || (first == 'R' && second == 'T'))
                        {
                            align = Movie::Align_TopRight;
                        }
                        else if ((first == 'B' && second == 'L') || (first == 'L' && second == 'B'))
                        {
                            align = Movie::Align_BottomLeft;
                        }
                        else if ((first == 'B' && second == 'R') || (first == 'R' && second == 'B'))
                        {
                            align = Movie::Align_BottomRight;
                        }
                        else if (first == 'T')
                        {
                            align = Movie::Align_TopCenter;
                        }
                        else if (first == 'B')
                        {
                            align = Movie::Align_BottomCenter;
                        }
                        else if (first == 'L')
                        {
                            align = Movie::Align_CenterLeft;
                        }
                        else if (first == 'R')
                        {
                            align = Movie::Align_CenterRight;
                        }
                        else
                        {
                            align = Movie::Align_Center;
                        }

                        static_cast<ASVM&>(GetVM()).GetMovieImpl()->SetViewAlignment(align);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142256ca0

// @f4 0x1422599f0
// Scaleform::GFx::AS3::Instances::fl_display::Graphics::drawPath   as3_obj_display_graphics.cpp:299
namespace f4m_142259a00 {
// src: PC_PDB_2019 0x142259a00 (function name, parameter and local names)
// src: PDB 1.10.155 (class, union, member, method, enumerator and parameter names, layouts, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class Element, int Id, class Sizing>
    class ArrayDH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        const Element& operator[](unsigned __int64 index) const { return Data[index]; }

    private:
        Element* Data;
        unsigned __int64 Size;
    };

    struct ArrayDefaultPolicy;

    namespace GFx
    {
        // src: PDB 1.10.155 (members, Release)
        struct ASStringNode
        {
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member, destructor)
        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class WeakProxy;

            // src: PDB 1.10.155 (class, member, DoNotCheck)
            class CheckResult
            {
            public:
                void DoNotCheck() const {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, members, the kinds and masks, constructor, destructor, Assign for a whole and a
            // floating-point number, SetKind, the conversion to double, Convert2Int32, GetUndefined, Release and the
            // helpers it calls): an ActionScript value
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kInt = 2,
                    kNumber = 4,
                    kClassTraits = 9
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union VU
                {
                    VU() {}
                    VU(long number) : VInt(number) {}
                    VU(double number) : VNumber(number) {}

                    long VInt;
                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                Value() : Flags(kUndefined) {}
                ~Value() { Release(); }

                void Assign(long number)
                {
                    Release();
                    SetKind(kInt);
                    value = number;
                }

                void Assign(double number)
                {
                    Release();
                    SetKind(kNumber);
                    value = number;
                }

                operator double() const { return value.VNumber; }

                CheckResult Convert2Int32(long& converted) const;

                static const Value& GetUndefined();

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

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
                            ReleaseInternal();
                        }
                    }
                }

            private:
                void SetKind(KindType kind) { Flags = (Flags & ~kindMask) | static_cast<unsigned long>(kind); }

                void ReleaseWeakRef();
                void ReleaseInternal();

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (ErrorID value, Error with its members and constructor, ThrowArgumentError)
            class VM
            {
            public:
                enum ErrorID
                {
                    eArgumentError = 0x7df
                };

                class Error
                {
                public:
                    Error(ErrorID code, VM& machine);

                    ErrorID ID;
                    ASString Message;
                };

                void AS3_VM_ThrowArgumentError(const Error& error);   // VM::ThrowArgumentError (src: PDB 1.10.155)
            };

            // src: PDB 1.10.155 (class, member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class): only its size is needed here
            class ArrayBase
            {
            private:
                uint8_t unknown000[0x18];
            };

            // src: PDB 1.10.155 (base, member, GetSize, Get)
            template <class Element>
            class VectorBase : public ArrayBase
            {
            public:
                unsigned long GetSize() const { return static_cast<unsigned long>(ValueA.GetSize()); }

                void Get(unsigned long position, Value& item) const
                {
                    if (position < GetSize())
                        item.Assign(ValueA[position]);
                }

            private:
                ArrayDH<Element, 2, ArrayDefaultPolicy> ValueA;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, member, GetVM): only the traits are used here
                    class Object
                    {
                    public:
                        VM& GetVM() const { return pTraits->GetVM(); }

                    private:
                        uint8_t unknown000[0x28];
                        Traits* pTraits;
                        uint8_t unknown030[0x10];
                    };
                }

                namespace fl_vec
                {
                    // src: PDB 1.10.155 (member, lengthGet in both forms, Get)
                    class Vector_int : public fl::Object
                    {
                    public:
                        void lengthGet(unsigned long& length);
                        unsigned long lengthGet()
                        {
                            unsigned long length;
                            lengthGet(length);
                            return length;
                        }
                        void Get(unsigned long position, Value& item) const { V.Get(position, item); }

                    private:
                        VectorBase<long> V;
                    };

                    // src: PDB 1.10.155 (member, lengthGet in both forms, Get); the out-parameter lengthGet through its
                    // placeholder (the linker folded it with Vector_object's, under whose name the shared map lists the
                    // address)
                    class Vector_double : public fl::Object
                    {
                    public:
                        void fl_vec_Vector_double_lengthGet(unsigned long& length);   // Vector_double::lengthGet (src: PDB 1.10.155)
                        unsigned long lengthGet()
                        {
                            unsigned long length;
                            fl_vec_Vector_double_lengthGet(length);
                            return length;
                        }
                        void Get(unsigned long position, Value& item) const { V.Get(position, item); }

                    private:
                        VectorBase<double> V;
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (moveTo, lineTo and curveTo in both forms and their parameters, drawPath and its
                    // parameters)
                    class Graphics : public fl::Object
                    {
                    public:
                        void curveTo(const Value& result, double controlX, double controlY, double anchorX, double anchorY);
                        void curveTo(double controlX, double controlY, double anchorX, double anchorY);
                        void lineTo(const Value& result, double x, double y);
                        void lineTo(double x, double y);
                        void moveTo(const Value& result, double x, double y);
                        void moveTo(double x, double y) { moveTo(Value::GetUndefined(), x, y); }

                        void drawPath(const Value& result, fl_vec::Vector_int* commands, fl_vec::Vector_double* data,
                                      const ASString& winding);
                    };

                    // ActionScript's Graphics.drawPath: draws the commands (0 none, 1 move, 2 line, 3 curve; 4 and 5 are
                    // the wide move and line, which skip two numbers first), each taking its coordinates from data in
                    // turn. An unknown command or too few numbers throws an ArgumentError.
                    void Graphics::drawPath(const Value& result, fl_vec::Vector_int* commands, fl_vec::Vector_double* data,
                                            const ASString& winding)
                    {
                        unsigned long commandCount = commands->lengthGet();
                        unsigned long dataCount = data->lengthGet();
                        unsigned long dataIndex = 0;
                        for (unsigned long index = 0; index < commandCount; ++index)
                        {
                            Value v;
                            long c;
                            commands->Get(index, v);
                            v.Convert2Int32(c).DoNotCheck();
                            switch (c)
                            {
                            case 0:
                                break;
                            case 4:
                                // a wide move: skip the two extra numbers, then move
                                {
                                    if (dataIndex + 2 > dataCount)
                                        goto invalid_arg;
                                    dataIndex += 2;
                                }
                            case 1:
                                {
                                    if (dataIndex + 2 > dataCount)
                                        goto invalid_arg;
                                    Value x, y;
                                    data->Get(dataIndex++, x);
                                    data->Get(dataIndex++, y);
                                    moveTo(x, y);
                                }
                                break;
                            case 5:
                                // a wide line: skip the two extra numbers, then draw the line
                                {
                                    if (dataIndex + 2 > dataCount)
                                        goto invalid_arg;
                                    dataIndex += 2;
                                }
                            case 2:
                                {
                                    if (dataIndex + 2 > dataCount)
                                        goto invalid_arg;
                                    Value x, y;
                                    data->Get(dataIndex++, x);
                                    data->Get(dataIndex++, y);
                                    lineTo(x, y);
                                }
                                break;
                            case 3:
                                {
                                    if (dataIndex + 4 > dataCount)
                                        goto invalid_arg;
                                    Value controlX, controlY, anchorX, anchorY;
                                    data->Get(dataIndex++, controlX);
                                    data->Get(dataIndex++, controlY);
                                    data->Get(dataIndex++, anchorX);
                                    data->Get(dataIndex++, anchorY);
                                    curveTo(controlX, controlY, anchorX, anchorY);
                                }
                                break;
                            default:
                                GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eArgumentError, GetVM()));
                                return;
                            }
                        }
                        return;
                    invalid_arg:
                        GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eArgumentError, GetVM()));
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142259a00

// @f4 0x14225a040
// Scaleform::GFx::AS3::Instances::fl_display::Graphics::drawRect   as3_obj_display_graphics.cpp:371
namespace f4m_14225a050 {
// src: PC_PDB_2019 0x14225a050 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (PixelsToTwips)
        template <class T>
        inline T PixelsToTwips(T x)
        {
            return T(x * T(20.));
        }
    }

    namespace GFx
    {
        namespace NumberUtil
        {
            // src: PDB 1.10.155 (IsNaN)
            inline bool IsNaN(double v)
            {
                // all exponent bits set and a mantissa that is not zero
                union
                {
                    unsigned __int64 I;
                    double D;
                    uint8_t unknown000[0x8];
                } u;
                u.D = v;
                return (u.I & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL && (u.I & 0xfffffffffffffULL);
            }
        }

        // src: PDB 1.10.155 (MoveTo, LineTo)
        class DrawingContext
        {
        public:
            void MoveTo(float x, float y);
            void LineTo(float x, float y);
        };

        // src: PDB 1.10.155 (InvalidateHitResult)
        class DisplayObjectBase
        {
        public:
            void InvalidateHitResult() const;
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (members)
        struct ASStringNode
        {
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member, destructor)
        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (ErrorID value, Error with its members and constructor, ThrowArgumentError)
            class VM
            {
            public:
                enum ErrorID
                {
                    eInvalidArgumentError = 0x5e4
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void AS3_VM_ThrowArgumentError(const Error& error);   // VM::ThrowArgumentError (src: PDB 1.10.155)
            };

            // src: PDB 1.10.155 (Number)
            class Value
            {
            public:
                typedef double Number;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                Traits* pTraits;
                uint8_t unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, members, drawRect)
                    class Graphics : public fl::Object
                    {
                    public:
                        void drawRect(const Value& result, Value::Number x, Value::Number y, Value::Number width, Value::Number height);

                        Ptr<DrawingContext> pDrawing;
                        DisplayObject* pDispObj;
                    };

                    void Graphics::drawRect(const Value& result, Value::Number x, Value::Number y, Value::Number width, Value::Number height)
                    {
                        if (NumberUtil::IsNaN(width))
                        {
                            GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eInvalidArgumentError, GetVM()));
                            return;
                        }
                        if (NumberUtil::IsNaN(height))
                        {
                            GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eInvalidArgumentError, GetVM()));
                            return;
                        }

                        // the corners in twips, drawn as a closed outline
                        float x0 = (float)Render::PixelsToTwips(x);
                        float y0 = (float)Render::PixelsToTwips(y);
                        float x1 = (float)Render::PixelsToTwips(x + width);
                        float y1 = (float)Render::PixelsToTwips(y + height);
                        pDrawing->MoveTo(x0, y0);
                        pDrawing->LineTo(x1, y0);
                        pDrawing->LineTo(x1, y1);
                        pDrawing->LineTo(x0, y1);
                        pDrawing->LineTo(x0, y0);
                        pDispObj->InvalidateHitResult();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225a050

// @f4 0x14225a700
// Scaleform::GFx::AS3::Instances::fl_display::Graphics::drawRoundRectComplex   as3_obj_display_graphics.cpp:466
namespace f4m_14225a710 {
// src: PC_PDB_2019 0x14225a710 (function name, parameter names and the locals x, y, width, height, topLeftRadius,
// topRightRadius, bottomLeftRadius and bottomRightRadius)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
// src: PDB 1.10.155 (class template)
template <int Tag>
class NewOverrideBase
{
};

template <class Picked>
class Pickable;

// src: PDB 1.10.155 (class template, member pObject, the member access); the library forces the accessor inline
template <class Elem>
class Ptr
{
public:
    __forceinline Elem* operator->() const { return pObject; }

protected:
    Elem* pObject;
};

namespace Render
{
// src: PDB 1.10.155 (function template): twenty twips to a pixel
template <class Num>
Num PixelsToTwips(Num pixels)
{
    return Num((pixels) * Num(20.));
}
}

namespace GFx
{
using Render::PixelsToTwips;

namespace NumberUtil
{
// src: PC_PDB_2019 0x1420b42a0 (function name)
// a NaN has every exponent bit set and a mantissa that is not zero
inline bool IsNaN(double number)
{
    union
    {
        unsigned __int64 bits;
        double real;
    } pun;
    pun.real = number;
    return ((pun.bits & 0x7FF0000000000000ULL) == 0x7FF0000000000000ULL && (pun.bits & 0xFFFFFFFFFFFFFULL));
}
}

// src: PDB 1.10.155 (class, MoveTo, LineTo, CurveTo)
class DrawingContext
{
public:
    void MoveTo(float, float);
    void LineTo(float, float);
    void CurveTo(float, float, float, float);
};

// src: PDB 1.10.155 (class, InvalidateHitResult)
class DisplayObjectBase
{
public:
    void InvalidateHitResult() const;
};

// src: PDB 1.10.155 (class, base)
class DisplayObject : public DisplayObjectBase
{
};

class ASStringManager;

// src: PDB 1.10.155 (struct, members, Release, ReleaseNode)
struct ASStringNode
{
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
    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, base)
class ASConstString : protected ASStringNodeHolder
{
};

// src: PDB 1.10.155 (class, base, the destructor)
class ASString : public ASConstString
{
public:
    ~ASString() { pNode->Release(); }
};

namespace AS3
{
class Value;
class Object;
class Traits;
class VM;
class WeakProxy;
class ASRefCountCollector;
class STPtr;

template <int Id>
class RefCountCollector;

template <class Pointee>
class APtr;

// src: PDB 1.10.155 (class template, member pObject, operator*)
template <class Pointee>
class SPtr
{
public:
    Pointee& operator*() const { return *pObject; }

private:
    mutable Pointee* pObject;
};

// src: PDB 1.10.155 (class template, base, member RefCount, the first slots); the collector links before the count
// are one gap; the access and friend lines are the library's
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
    friend class RefCountCollector<Id>;
    friend class ASRefCountCollector;
    friend class Value;
    friend class STPtr;
    template <class Pointee>
    friend class SPtr;
    template <class Pointee>
    friend class APtr;
    template <class Picked>
    friend class Scaleform::Pickable;

private:
    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;

    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();
};

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

// src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck)
class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}

    void DoNotCheck() const {}

private:
    bool Result;
};

// src: PDB 1.10.155 (class, members Flags, Bonus and value, Convert2Number)
class Value
{
public:
    CheckResult Convert2Number(double& converted) const;

private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        WeakProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
    union V1U
    {
        ASStringNode* VStr;
        Object* VObj;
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
        double VNumber;
        VStruct VS;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before pVM are one gap
class Traits : public GASRefCountBase
{
public:
    VM& GetVM() const { return *pVM; }

private:
    unsigned char unknown028[0x58];
    VM* pVM;
};

// src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetVM); the members after pTraits are one gap
class Object : public GASRefCountBase
{
public:
    const Traits& GetTraits() const { return *pTraits; }

    VM& GetVM() const;

private:
    SPtr<Traits> pTraits;
    unsigned char unknown030[0x10];
};

// the library defines this after the traits class
// src: PDB 1.10.155 (function name)
inline VM& Object::GetVM() const
{
    return GetTraits().GetVM();
}

// src: PDB 1.10.155 (class, base)
class Instance : public Object
{
};

// src: PDB 1.10.155 (class, the ErrorID enumerators, Error with its members and constructor, ThrowArgumentError)
class VM
{
public:
    enum ErrorID
    {
        eWrongArgumentCountError = 1063,
        eInvalidArgumentError = 1508
    };

    class Error
    {
    public:
        Error(ErrorID, VM&);

    private:
        ErrorID ID;
        ASString Message;
    };

    void AS3_VM_ThrowArgumentError(const Error&);   // VM::ThrowArgumentError (src: PDB 1.10.155)
};

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Object : public Instance
{
};
}

namespace fl_display
{
// src: PDB 1.10.155 (class, base, drawRoundRectComplex, members pDrawing and pDispObj)
class Graphics : public fl::Object
{
public:
    void drawRoundRectComplex(Value& result, unsigned int argc, const Value* const argv);

public:
    Ptr<DrawingContext> pDrawing;
    DisplayObject* pDispObj;
};

// src: PC_PDB_2019 0x14225a710
// ActionScript's drawRoundRectComplex(x, y, width, height, topLeftRadius, topRightRadius, bottomLeftRadius,
// bottomRightRadius): a rectangle with its own radius at each corner, each corner two quadratic curves, drawn
// clockwise from the lower right corner in twips. A radius is at most twice the smaller side.
void Graphics::drawRoundRectComplex(Value& result, unsigned int argc, const Value* const argv)
{
    if (argc < 8)
        return GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eWrongArgumentCountError, GetVM()));

    double x, y, width, height, topLeftRadius, topRightRadius, bottomLeftRadius, bottomRightRadius;
    argv[0].Convert2Number(x).DoNotCheck();
    argv[1].Convert2Number(y).DoNotCheck();
    argv[2].Convert2Number(width).DoNotCheck();
    argv[3].Convert2Number(height).DoNotCheck();
    argv[4].Convert2Number(topLeftRadius).DoNotCheck();
    argv[5].Convert2Number(topRightRadius).DoNotCheck();
    argv[6].Convert2Number(bottomLeftRadius).DoNotCheck();
    argv[7].Convert2Number(bottomRightRadius).DoNotCheck();

    // the sizes and radii must be numbers
    if (NumberUtil::IsNaN(width))
        return GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eInvalidArgumentError, GetVM()));
    if (NumberUtil::IsNaN(height))
        return GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eInvalidArgumentError, GetVM()));
    if (NumberUtil::IsNaN(topLeftRadius))
        return GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eInvalidArgumentError, GetVM()));
    if (NumberUtil::IsNaN(topRightRadius))
        return GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eInvalidArgumentError, GetVM()));
    if (NumberUtil::IsNaN(bottomLeftRadius))
        return GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eInvalidArgumentError, GetVM()));
    if (NumberUtil::IsNaN(bottomRightRadius))
        return GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eInvalidArgumentError, GetVM()));

    double right = x + width, bottom = y + height;

    double limit = (width < height) ? width * 2 : height * 2;
    topLeftRadius = (topLeftRadius < limit) ? topLeftRadius : limit;
    topRightRadius = (topRightRadius < limit) ? topRightRadius : limit;
    bottomLeftRadius = (bottomLeftRadius < limit) ? bottomLeftRadius : limit;
    bottomRightRadius = (bottomRightRadius < limit) ? bottomRightRadius : limit;

    // a quarter circle as two quadratic curves: the anchor at 45 degrees, the controls at the tangents' crossing
    const double anchorFactor = 0.2928932188134524;    // one minus the sine of 45 degrees
    const double controlFactor = 0.585786437626905;    // one minus the tangent of 22.5 degrees

    // the lower right corner first
    double anchorInset = bottomRightRadius * anchorFactor;
    double controlInset = bottomRightRadius * controlFactor;

    float rightTwips = (float)PixelsToTwips(right);

    pDrawing->MoveTo(rightTwips, (float)PixelsToTwips(bottom - bottomRightRadius));
    pDrawing->CurveTo(rightTwips,
                      (float)PixelsToTwips(bottom - controlInset),
                      (float)PixelsToTwips(right - anchorInset),
                      (float)PixelsToTwips(bottom - anchorInset));
    pDrawing->CurveTo((float)PixelsToTwips(right - controlInset),
                      (float)PixelsToTwips(bottom),
                      (float)PixelsToTwips(right - bottomRightRadius),
                      (float)PixelsToTwips(bottom));

    // then the lower left one
    anchorInset = bottomLeftRadius * anchorFactor;
    controlInset = bottomLeftRadius * controlFactor;

    pDrawing->LineTo((float)PixelsToTwips(x + bottomLeftRadius), (float)PixelsToTwips(bottom));
    pDrawing->CurveTo((float)PixelsToTwips(x + controlInset),
                      (float)PixelsToTwips(bottom),
                      (float)PixelsToTwips(x + anchorInset),
                      (float)PixelsToTwips(bottom - anchorInset));
    pDrawing->CurveTo((float)PixelsToTwips(x),
                      (float)PixelsToTwips(bottom - controlInset),
                      (float)PixelsToTwips(x),
                      (float)PixelsToTwips(bottom - bottomLeftRadius));

    // the upper left one
    anchorInset = topLeftRadius * anchorFactor;
    controlInset = topLeftRadius * controlFactor;

    pDrawing->LineTo((float)PixelsToTwips(x), (float)PixelsToTwips(y + topLeftRadius));
    pDrawing->CurveTo((float)PixelsToTwips(x),
                      (float)PixelsToTwips(y + controlInset),
                      (float)PixelsToTwips(x + anchorInset),
                      (float)PixelsToTwips(y + anchorInset));
    pDrawing->CurveTo((float)PixelsToTwips(x + controlInset),
                      (float)PixelsToTwips(y),
                      (float)PixelsToTwips(x + topLeftRadius),
                      (float)PixelsToTwips(y));

    // the upper right one, and the right side down to where the path began
    anchorInset = topRightRadius * anchorFactor;
    controlInset = topRightRadius * controlFactor;
    pDrawing->LineTo((float)PixelsToTwips(right - topRightRadius), (float)PixelsToTwips(y));
    pDrawing->CurveTo((float)PixelsToTwips(right - controlInset),
                      (float)PixelsToTwips(y),
                      (float)PixelsToTwips(right - anchorInset),
                      (float)PixelsToTwips(y + anchorInset));
    pDrawing->CurveTo((float)PixelsToTwips(right),
                      (float)PixelsToTwips(y + controlInset),
                      (float)PixelsToTwips(right),
                      (float)PixelsToTwips(y + topRightRadius));
    pDrawing->LineTo((float)PixelsToTwips(right), (float)PixelsToTwips(bottom - bottomRightRadius));

    pDispObj->InvalidateHitResult();
}
}
}
}
}
}
}   // namespace f4m_14225a710

// @f4 0x14225b220
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::filtersGet   as3_obj_display_displayobject.cpp:301
namespace f4m_14225b230 {
namespace Scaleform {
    typedef uint64_t UPInt;

    class MemoryHeap;

    class RefCountVImpl {
    public:
        virtual ~RefCountVImpl();

        void AddRef();
        void Release();

        int RefCount;
    };

    template <class T>
    class Ptr {
    public:
        Ptr() : pObject(NULL) {}
        explicit Ptr(T* p) : pObject(p) {}

        ~Ptr() {
            if (pObject != NULL) {
                pObject->Release();
            }
        }

        Ptr& operator=(T* p) {
            if (p != NULL) {
                p->AddRef();
            }
            if (pObject != NULL) {
                pObject->Release();
            }
            pObject = p;
            return *this;
        }

        T* GetPtr() const { return pObject; }
        T* operator->() const { return pObject; }

        T* pObject;
    };

    template <class T>
    class Pickable {
    public:
        Pickable() : pV(NULL) {}
        explicit Pickable(T* p) : pV(p) {}

        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

        T* pV;
    };

    namespace Render {
        enum FilterType {
            Filter_Blur = 0,
            Filter_Shadow = 1,
            Filter_Glow = 2,
            Filter_Bevel = 3,
            Filter_ColorMatrix = 8,
            Filter_DisplacementMap = 10
        };

        class Filter : public RefCountVImpl {
        public:
            virtual Filter* Clone(MemoryHeap* heap = NULL) const;

            FilterType GetFilterType() const { return Type; }

            FilterType Type;
        };

        class FilterSet;
    }
}

extern "C" {
    unsigned int Render_FilterSet_GetFilterCount(const Scaleform::Render::FilterSet* filterSet);
}

namespace Scaleform {
    namespace Render {
        class FilterSet {
        public:
            const Filter* GetFilter(UPInt index) const;

            unsigned int GetFilterCount() const {
                return Render_FilterSet_GetFilterCount(this);
            }
        };
    }

    namespace GFx {
        struct ASStringNode;

        class DisplayObject {
        public:
            virtual void VFunc00();
            virtual void VFunc01();
            virtual void VFunc02();
            virtual void VFunc03();
            virtual void VFunc04();
            virtual void VFunc05();
            virtual void VFunc06();
            virtual void VFunc07();
            virtual void VFunc08();
            virtual void VFunc09();
            virtual void VFunc10();
            virtual void VFunc11();
            virtual void VFunc12();
            virtual void VFunc13();
            virtual void VFunc14();
            virtual void VFunc15();
            virtual void VFunc16();
            virtual void VFunc17();
            virtual void VFunc18();
            virtual void VFunc19();
            virtual void VFunc20();
            virtual void VFunc21();
            virtual void VFunc22();
            virtual void VFunc23();
            virtual void VFunc24();
            virtual void VFunc25();
            virtual void VFunc26();
            virtual void VFunc27();
            virtual void VFunc28();
            virtual void VFunc29();
            virtual void VFunc30();
            virtual void VFunc31();
            virtual void VFunc32();
            virtual void VFunc33();
            virtual void VFunc34();
            virtual void VFunc35();
            virtual void VFunc36();
            virtual void VFunc37();
            virtual void VFunc38();
            virtual void VFunc39();
            virtual void VFunc40();
            virtual void VFunc41();
            virtual void VFunc42();
            virtual void VFunc43();
            virtual void VFunc44();
            virtual void VFunc45();
            virtual void VFunc46();
            virtual void VFunc47();
            virtual void VFunc48();
            virtual void VFunc49();
            virtual void VFunc50();
            virtual void VFunc51();
            virtual void VFunc52();
            virtual void VFunc53();
            virtual void VFunc54();
            virtual void VFunc55();
            virtual void VFunc56();
            virtual const Render::FilterSet* GetFilters() const;
        };

        namespace AS3 {
            class VM;
            class Object;

            class CheckResult {
            public:
                CheckResult(bool r) : Result(r) {}

                operator bool() const { return Result; }

                bool Result;
            };

            template <int Stat>
            class RefCountBaseGC {
            public:
                void Release() const {
                    if ((RefCount & 0x3FFFFFu) != 0) {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                uint64_t Vtable;
                uint64_t GCNext;
                uint64_t GCPrev;
                uint64_t RCC;
                mutable unsigned int RefCount;
            };

            class GASRefCountBase : public RefCountBaseGC<328> {
            };

            template <class T>
            class SPtr {
            public:
                SPtr() : pObject(NULL) {}

                ~SPtr() {
                    Release();
                }

                void Release() {
                    if (pObject != NULL) {
                        if ((reinterpret_cast<uintptr_t>(pObject) & 1u) != 0) {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1u);
                        } else {
                            pObject->Release();
                        }
                    }
                }

                SPtr& operator=(Pickable<T> v) {
                    if (v.pV != pObject) {
                        Release();
                        pObject = v.pV;
                    }
                    return *this;
                }

                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            class Value {
            public:
                enum Kind {
                    kNumber = 9
                };

                explicit Value(ASStringNode* p);
                static Value GetNull() { return Value(static_cast<ASStringNode*>(NULL)); }

                explicit Value(Object* v) : Flags(0), Bonus(NULL) {
                    AssignUnsafe(v);
                }

                bool IsWeakRef() const {
                    return ((Flags >> 9) & 1u) != 0;
                }

                ~Value() {
                    if (static_cast<int>(Flags & 0x1Fu) > kNumber) {
                        if (IsWeakRef()) {
                            ReleaseWeakRef();
                        } else {
                            ReleaseInternal();
                        }
                    }
                }

                void AssignUnsafe(Object* v);

            private:
                void ReleaseInternal();
                void ReleaseWeakRef();

            public:
                unsigned long Flags;
                void* Bonus;
                uint64_t ValLo;
                uint64_t ValHi;
            };

            class Traits : public GASRefCountBase {
            public:
                uint64_t Slots0;
                uint64_t Slots1;
                uint64_t Slots2;
                uint64_t Slots3;
                uint64_t Slots4;
                uint64_t Slots5;
                uint64_t FirstOwnSlotInd;
                uint64_t FixedValueSlotNumber;
                uint64_t MemSize;
                uint64_t Flags;
                uint64_t TraitsType;
                VM* pVM;
            };

            class Object : public GASRefCountBase {
            public:
                Traits* pTraits;
                uint64_t DynAttrs;
                uint64_t ObjectData;
            };

            namespace Impl {
                class SparseArray {
                public:
                    void PushBack(const Value& v);
                };
            }

            namespace Instances {
                namespace fl {
                    class Array : public Object {
                    public:
                        void PushBack(const Value& v) {
                            SA.PushBack(v);
                        }

                        Impl::SparseArray SA;
                    };
                }

                namespace fl_filters {
                    class BitmapFilter : public Object {
                    public:
                        void SetFilterData(Render::Filter* f) {
                            FilterData = f;
                        }

                        Ptr<Render::Filter> FilterData;
                    };
                }

                namespace fl_events {
                    class EventDispatcher : public Object {
                    public:
                        uint64_t EventData0;
                        uint64_t EventData1;
                        uint64_t EventData2;
                    };
                }

                namespace fl_display {
                    class LoaderInfo;
                }
            }

            class VM {
            public:
                Pickable<Instances::fl::Array> MakeArray() const;

                CheckResult ConstructBuiltinObject(
                    SPtr<Object>& result,
                    const char* name,
                    unsigned int argc = 0,
                    const Value* argv = NULL) {
                    return constructBuiltinObject(result, name, argc, argv);
                }

            private:
                CheckResult constructBuiltinObject(
                    SPtr<Object>& result,
                    const char* name,
                    unsigned int argc,
                    const Value* argv);
            };

            namespace Instances {
                namespace fl_display {
                    class DisplayObject : public fl_events::EventDispatcher {
                    public:
                        VM& GetVM() const {
                            return *pTraits->pVM;
                        }

                        void filtersGet(SPtr<fl::Array>& result);

                        SPtr<LoaderInfo> pLoaderInfo;
                        Ptr<GFx::DisplayObject> pDispObj;
                        void* pReleaseProxy;
                    };
                }
            }
        }
    }
}

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_display;

// src: PC_PDB_2019 0x14225b230
void DisplayObject::filtersGet(SPtr<Instances::fl::Array>& result) {
    Pickable<Instances::fl::Array> array = GetVM().MakeArray();
    const Render::FilterSet* filters = pDispObj->GetFilters();

    if (filters == NULL || filters->GetFilterCount() == 0) {
        result = array;
        return;
    }

    for (unsigned int i = 0; i < filters->GetFilterCount(); ++i) {
        const Render::Filter* filter = filters->GetFilter(i);
        SPtr<Object> as3filter;
        const char* className = NULL;

        switch (filter->GetFilterType()) {
        case Render::Filter_Blur:
            className = "flash.filters.BlurFilter";
            break;
        case Render::Filter_Shadow:
            className = "flash.filters.DropShadowFilter";
            break;
        case Render::Filter_Glow:
            className = "flash.filters.GlowFilter";
            break;
        case Render::Filter_Bevel:
            className = "flash.filters.BevelFilter";
            break;
        case Render::Filter_ColorMatrix:
            className = "flash.filters.ColorMatrixFilter";
            break;
        case Render::Filter_DisplacementMap:
            className = "flash.filters.DisplacementMapFilter";
            break;
        default:
            array->PushBack(Value::GetNull());
            continue;
        }

        if (GetVM().ConstructBuiltinObject(as3filter, className)) {
            Ptr<Render::Filter> f(filter->Clone());
            static_cast<Instances::fl_filters::BitmapFilter*>(as3filter.GetPtr())->SetFilterData(f.GetPtr());
            array->PushBack(Value(as3filter.GetPtr()));
        }
    }

    result = array;
}
}   // namespace f4m_14225b230

// @f4 0x14225b4d0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::filtersSet   as3_obj_display_displayobject.cpp:338
namespace f4m_14225b4e0 {
// src: PC_PDB_2019 0x14225b4e0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, virtual slots)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Alloc, Free)
    class Memory
    {
    public:
        static void* Alloc(unsigned __int64 size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (SFstrcmp)
    inline int SFstrcmp(const char* dest, const char* src)
    {
        return strcmp(dest, src);
    }

    // src: PDB 1.10.155 (slot 0, Release)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        void Scaleform_RefCountImpl_Release();   // RefCountImpl::Release (src: PDB 1.10.155)

        uint8_t unknown008[0x8];
    };

    // src: PDB 1.10.155 (member, constructor, destructor, operator->, conversion)
    template <class T>
    class Ptr
    {
    public:
        // takes over the reference the caller hands in
        Ptr(T& object) : pObject(&object) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Scaleform_RefCountImpl_Release();
            }
        }

        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (base, slots)
        class Filter : public RefCountImpl
        {
        public:
            virtual Filter* Clone(MemoryHeap* heap) const = 0;
        };

        class BlurFilterImpl : public Filter
        {
        };

        class GlowFilter : public BlurFilterImpl
        {
        };

        class BevelFilter : public BlurFilterImpl
        {
        };

        class ShadowFilter : public BlurFilterImpl
        {
        };

        class BlurFilter : public BlurFilterImpl
        {
        };

        class ColorMatrixFilter : public Filter
        {
        };

        class DisplacementMapFilter : public Filter
        {
        };

        // src: PDB 1.10.155 (base, constructor, AddFilter, SetCacheAsBitmap, operator new and delete)
        class FilterSet : public RefCountImpl
        {
        public:
            FilterSet(Filter* filter = 0);

            void AddFilter(Filter* filter);
            void SetCacheAsBitmap(bool cache);

            void* operator new(size_t size) { return Memory::Alloc(size); }
            void operator delete(void* p) { Memory::Free(p); }

            uint8_t unknown010[0x28];
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (slots)
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void SetAcceptAnimMoves(bool accept);
            virtual bool GetCacheAsBitmap() const;
            virtual void unknown1b8();
            virtual void SetFilters(const Render::FilterSet* filters);
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (members, ReleaseNode, Release)
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            const char* pData;
            uint8_t unknown008[0x10];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, destructor, operator==)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }

            bool operator==(const char* str) const { return SFstrcmp(pNode->pData, str) == 0; }
        };

        namespace AS3
        {
            class Object;

            // src: PDB 1.10.155 (members, GetMemoryHeap)
            class VM
            {
            public:
                MemoryHeap* GetMemoryHeap() const { return MHeap; }

                uint8_t unknown000[0x30];
                MemoryHeap* const MHeap;
            };

            // src: PDB 1.10.155 (slots, member, GetVM)
            class Traits
            {
            public:
                virtual void unknown000();
                virtual ~Traits();
                virtual void unknown010();
                virtual void unknown018();
                virtual ASString GetName() const = 0;

                VM& GetVM() const { return *pVM; }

                uint8_t unknown008[0x78];
                VM* pVM;
            };

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            // src: PDB 1.10.155 (members, GetObject)
            class Value
            {
            public:
                Object* GetObject() const { return VObj; }

                unsigned long Flags;
                uint8_t unknown004[0xc];
                Object* VObj;
                uint8_t unknown018[0x8];
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            namespace Impl
            {
                // src: PDB 1.10.155 (member, At, GetSize)
                class SparseArray
                {
                public:
                    const Value& At(unsigned __int64 ind) const;
                    unsigned __int64 GetSize() const { return Length; }

                    unsigned __int64 Length;
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, member, GetSize, At)
                    class Array : public Object
                    {
                    public:
                        unsigned __int64 GetSize() const { return SA.GetSize(); }
                        const Value& At(unsigned __int64 ind) const { return SA.At(ind); }

                        Impl::SparseArray SA;
                    };
                }

                namespace fl_filters
                {
                    // src: PDB 1.10.155 (base, member, GetFilterData)
                    class BitmapFilter : public fl::Object
                    {
                    public:
                        Render::Filter* GetFilterData() const { return FilterData; }

                        Ptr<Render::Filter> FilterData;
                    };

                    class GlowFilter : public BitmapFilter
                    {
                    };

                    class BevelFilter : public BitmapFilter
                    {
                    };

                    class DropShadowFilter : public BitmapFilter
                    {
                    };

                    class BlurFilter : public BitmapFilter
                    {
                    };

                    class ColorMatrixFilter : public BitmapFilter
                    {
                    };

                    class DisplacementMapFilter : public BitmapFilter
                    {
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (members, filtersSet)
                    class DisplayObject : public fl::Object
                    {
                    public:
                        void filtersSet(const Value& result, fl::Array* value);

                        uint8_t unknown040[0x20];
                        Ptr<GFx::DisplayObject> pDispObj;
                    };

                    void DisplayObject::filtersSet(const Value& result, fl::Array* value)
                    {
                        Ptr<Render::FilterSet> filters = *new Render::FilterSet();

                        if (value)
                        {
                            for (unsigned __int64 i = 0; i < value->GetSize(); i++)
                            {
                                const Value& entry = value->At(i);
                                ASString className = entry.GetObject()->GetTraits().GetName();
                                // the filter kinds this player renders
                                if (className == "GlowFilter")
                                {
                                    fl_filters::GlowFilter* filter = static_cast<fl_filters::GlowFilter*>(entry.GetObject());
                                    Ptr<Render::GlowFilter> data = *static_cast<Render::GlowFilter*>(filter->GetFilterData()->Clone(GetVM().GetMemoryHeap()));
                                    filters->AddFilter(data);
                                }
                                else if (className == "BevelFilter")
                                {
                                    fl_filters::BevelFilter* filter = static_cast<fl_filters::BevelFilter*>(entry.GetObject());
                                    Ptr<Render::BevelFilter> data = *static_cast<Render::BevelFilter*>(filter->GetFilterData()->Clone(GetVM().GetMemoryHeap()));
                                    filters->AddFilter(data);
                                }
                                else if (className == "DropShadowFilter")
                                {
                                    fl_filters::DropShadowFilter* filter = static_cast<fl_filters::DropShadowFilter*>(entry.GetObject());
                                    Ptr<Render::ShadowFilter> data = *static_cast<Render::ShadowFilter*>(filter->GetFilterData()->Clone(GetVM().GetMemoryHeap()));
                                    filters->AddFilter(data);
                                }
                                else if (className == "BlurFilter")
                                {
                                    fl_filters::BlurFilter* filter = static_cast<fl_filters::BlurFilter*>(entry.GetObject());
                                    Ptr<Render::BlurFilter> data = *static_cast<Render::BlurFilter*>(filter->GetFilterData()->Clone(GetVM().GetMemoryHeap()));
                                    filters->AddFilter(data);
                                }
                                else if (className == "ColorMatrixFilter")
                                {
                                    fl_filters::ColorMatrixFilter* filter = static_cast<fl_filters::ColorMatrixFilter*>(entry.GetObject());
                                    Ptr<Render::ColorMatrixFilter> data = *static_cast<Render::ColorMatrixFilter*>(filter->GetFilterData()->Clone(GetVM().GetMemoryHeap()));
                                    filters->AddFilter(data);
                                }
                                else if (className == "DisplacementMapFilter")
                                {
                                    fl_filters::DisplacementMapFilter* filter = static_cast<fl_filters::DisplacementMapFilter*>(entry.GetObject());
                                    Ptr<Render::DisplacementMapFilter> data = *static_cast<Render::DisplacementMapFilter*>(filter->GetFilterData()->Clone(GetVM().GetMemoryHeap()));
                                    filters->AddFilter(data);
                                }
                            }
                        }

                        // the cacheAsBitmap state stays as it is
                        filters->SetCacheAsBitmap(pDispObj->GetCacheAsBitmap());

                        pDispObj->SetFilters(filters);
                        pDispObj->SetAcceptAnimMoves(false);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225b4e0

// @f4 0x14225b760
// Scaleform::GFx::AS3::Instances::fl_display::Stage::focusGet   as3_obj_display_stage.cpp:253
namespace f4m_14225b770 {
// src: PC_PDB_2019 0x14225b770 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, base classes, virtual
// slots, the header helpers)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (operator delete)
    template <int Id>
    class NewOverrideBase
    {
    public:
        void operator delete(void* memory) { Memory::Free(memory); }
    };

    // src: PDB 1.10.155 (member, the destructor in slot 0, GetRefCount)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int GetRefCount() const { return RefCount; }

    protected:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, AddRef, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { ++RefCount; }
        void Release() const;
    };

    class WeakPtrProxy;

    // src: PDB 1.10.155 (base, member)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    public:
        WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (base)
    template <class Owner, int Id>
    class RefCountBaseWeakSupport : public RefCountWeakSupportImpl
    {
    };

    // src: PDB 1.10.155 (base, members, IsAlive, GetObject, Release)
    class WeakPtrProxy : public NewOverrideBase<2>
    {
    public:
        bool IsAlive() const { return pObject != 0; }
        RefCountWeakSupportImpl* GetObject() const { return pObject; }

        void Release()
        {
            RefCount--;
            if (RefCount == 0)
                delete this;
        }

    private:
        int RefCount;
        RefCountWeakSupportImpl* pObject;
    };

    // src: PDB 1.10.155 (member, constructors, destructor, Clear, the conversion to a pointer, operator->)
    template <class Pointee>
    class Ptr
    {
    public:
        Ptr(Pointee* object)
        {
            if (object)
                object->AddRef();
            pObject = object;
        }
        Ptr(const Ptr& source)
        {
            if (source.pObject)
                source.pObject->AddRef();
            pObject = source.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        void Clear()
        {
            if (pObject)
                pObject->Release();
            pObject = 0;
        }

        operator Pointee*() const { return pObject; }
        Pointee* operator->() const { return pObject; }

    private:
        Pointee* pObject;
    };

    // src: PDB 1.10.155 (member, the conversion to Ptr, GetObjectThroughProxy)
    template <class Pointee>
    class WeakPtr
    {
    public:
        operator Ptr<Pointee>() const { return Ptr<Pointee>(GetObjectThroughProxy()); }

    private:
        // the object, or none once it has died (then the proxy is let go) or while it is being destroyed
        Pointee* GetObjectThroughProxy() const
        {
            Pointee* object = 0;
            if (pProxy)
            {
                if (pProxy->IsAlive())
                {
                    object = static_cast<Pointee*>(pProxy->GetObject());
                    if (object->GetRefCount() == 0)
                        object = 0;
                }
                else
                {
                    pProxy.Clear();
                }
            }
            return object;
        }

        mutable Ptr<WeakPtrProxy> pProxy;
    };

    namespace GFx
    {
        class AvmInteractiveObjBase;

        // src: PDB 1.10.155 (the destructor in slot 0, slot 1)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
        };

        // src: PDB 1.10.155 (base)
        class AvmInteractiveObjBase : public AvmDisplayObjBase
        {
        };

        // src: PDB 1.10.155 (base, member, GetAvmObjImpl): the Avm object sits AvmObjOffset 32-bit words into the
        // display object
        class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>
        {
        public:
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned long*>(this) + AvmObjOffset);
            }

        private:
            uint8_t unknown018[0x55];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (base)
        class InteractiveObject : public DisplayObject
        {
        };

        // src: PDB 1.10.155 (member)
        struct FocusGroupDescr
        {
            uint8_t unknown000[0x28];
            WeakPtr<InteractiveObject> LastFocused;
            uint8_t unknown030[0x30];
        };

        // src: PDB 1.10.155 (members, GetFocusGroup, GetFocusedCharacter and their parameter)
        class MovieImpl
        {
        public:
            FocusGroupDescr& GetFocusGroup(unsigned int controllerIdx)
            {
                return FocusGroups[FocusGroupIndexes[controllerIdx]];
            }

            Ptr<InteractiveObject> GetFocusedCharacter(unsigned int controllerIdx)
            {
                return Ptr<InteractiveObject>(GetFocusGroup(controllerIdx).LastFocused);
            }

        private:
            uint8_t unknown000[0x2950];
            FocusGroupDescr FocusGroups[16];
            uint8_t unknown2f50[0x4];
            unsigned char FocusGroupIndexes[16];
        };

        // src: PDB 1.10.155 (member, GetMovieImpl); the base class's range is a gap here
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

        private:
            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (enumerators)
            enum BuiltinTraitsType
            {
                Traits_InteractiveObject = 0x12,
                Traits_DisplayObjectContainer = 0x18
            };

            // src: PDB 1.10.155 (IsDisplayObjectContainer, IsInteractiveObject and their parameter)
            inline bool IsDisplayObjectContainer(BuiltinTraitsType tt) { return tt >= Traits_DisplayObjectContainer; }

            inline bool IsInteractiveObject(BuiltinTraitsType tt)
            {
                return tt == Traits_InteractiveObject || IsDisplayObjectContainer(tt);
            }

            // src: PDB 1.10.155 (slots, member, States, Increment, Decrement, IsRefCntZero, SetState, AddRef,
            // Release, ReleaseInternal); the slots this function does not call are named by their vtable offsets, the
            // count's masks (the PDB names none) come from the game's code
            template <int Id> class RefCountBaseGC;

            template <>
            class RefCountBaseGC<328>
            {
            public:
                enum States
                {
                    State_InUse = 0
                };

                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                void Increment() const { ++RefCount; }
                unsigned int Decrement() const { return --RefCount; }
                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }

                // the state in the count's top bits
                void SetState(States state) const
                {
                    RefCount = (RefCount & ~(0x7ul << 28)) | ((static_cast<unsigned long>(state) & 0x7) << 28);
                }

                // in use, and no longer waiting to be finalized
                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000ul;
                }

                void Release() const
                {
                    if (IsRefCntZero())
                        return;
                    Decrement();
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, SetPtr, operator=, operator*, GetPtr, the conversion to a pointer, Release)
            template <class Pointee>
            class SPtr
            {
            public:
                SPtr& operator=(Pointee* object) { return SetPtr(object); }

                SPtr& SetPtr(Pointee* object)
                {
                    if (object != pObject)
                    {
                        if (object)
                            object->AddRef();
                        Release();
                        pObject = object;
                    }
                    return *this;
                }

                Pointee& operator*() const { return *pObject; }
                Pointee* GetPtr() const { return pObject; }
                operator Pointee*() const { return pObject; }

            private:
                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

                mutable Pointee* pObject;
            };

            class VM;

            // src: PDB 1.10.155 (base, members, GetVM, GetTraitsType); the range this function does not touch is a gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }
                BuiltinTraitsType GetTraitsType() const { return TraitsType; }

            private:
                uint8_t unknown028[0x50];
                BuiltinTraitsType TraitsType;
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM, GetTraitsType)
            class Object : public GASRefCountBase
            {
            public:
                const Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                BuiltinTraitsType GetTraitsType() const { return GetTraits().GetTraitsType(); }

            private:
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (class)
            class VM
            {
            };

            // src: PDB 1.10.155 (base)
            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (base, member, GetMovieImpl); the base class's range is a gap here
            class ASVM : public VM
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieRoot->GetMovieImpl(); }

            private:
                uint8_t unknown000[0x2d0];
                MovieRoot* pMovieRoot;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (base)
                    class EventDispatcher : public fl::Object
                    {
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    };

                    // src: PDB 1.10.155 (base)
                    class InteractiveObject : public DisplayObject
                    {
                    };

                    // src: PDB 1.10.155 (base)
                    class DisplayObjectContainer : public InteractiveObject
                    {
                    };

                    // src: PDB 1.10.155 (base, focusGet and its parameter)
                    class Stage : public DisplayObjectContainer
                    {
                    public:
                        void focusGet(SPtr<InteractiveObject>& result);
                    };
                }
            }

            // src: PDB 1.10.155 (base, members, GetAS3Obj); the range this function does not touch is a gap
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                // the raw pointer when there is one, else the counted one, without its not-counted bit
                Instances::fl_display::DisplayObject* GetAS3Obj() const
                {
                    Instances::fl_display::DisplayObject* object = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
                    if (reinterpret_cast<unsigned __int64>(object) & 1)
                        object = reinterpret_cast<Instances::fl_display::DisplayObject*>(
                            reinterpret_cast<unsigned __int64>(object) - 1);
                    return object;
                }

            private:
                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
                uint8_t unknown018[0x20];
            };

            // src: PDB 1.10.155 (bases)
            class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
            {
            };

            // src: PDB 1.10.155 (ToAvmInteractiveObj and its parameter)
            inline AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* po)
            {
                if (!po)
                    return 0;
                return static_cast<AvmInteractiveObj*>(po->GetAvmObjImpl()->ToAvmInteractiveObjBase());
            }

            namespace Instances
            {
                namespace fl_display
                {
                    // ActionScript's Stage.focus getter: the interactive object that has the focus of controller 0,
                    // or none.
                    void Stage::focusGet(SPtr<InteractiveObject>& result)
                    {
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        Ptr<GFx::InteractiveObject> focus = vm.GetMovieImpl()->GetFocusedCharacter(0);
                        if (focus)
                        {
                            DisplayObject* object = ToAvmInteractiveObj(focus)->GetAS3Obj();
                            if (object != 0 && IsInteractiveObject(object->GetTraitsType()))
                            {
                                result = static_cast<InteractiveObject*>(object);
                                return;
                            }
                        }

                        result = 0;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225b770

// @f4 0x14225c830
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::getDrawableImageFromBitmapData   as3_obj_display_bitmapdata.cpp:1246
namespace f4m_14225c840 {
// src: PC_PDB_2019 0x14225c840 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    struct AllocInfo;
    class SysAllocPaged;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (vtable slots, member)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        uint8_t unknown008[0x8];
    };

    // src: PDB 1.10.155 (base, AddRef, Release)
    class RefCountVImpl : public RefCountImplCore
    {
    public:
        virtual void AddRef();
        virtual void Release();
    };

    // src: PDB 1.10.155 (base, operator new)
    template <class Impl, int StatId>
    class RefCountBaseStatImpl : public Impl
    {
    public:
        static void* operator new(unsigned __int64 size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        static void operator delete(void* memory);
    };

    template <class Type, int StatId>
    class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, StatId>
    {
    };

    // src: PDB 1.10.155 (member, GetPtr, operator->, conversion, assignment of a new object); forced inline as the
    // library declares these four
    template <class Type>
    class Ptr
    {
    public:
        __forceinline Type* GetPtr() const { return pObject; }
        __forceinline Type* operator->() const { return pObject; }
        __forceinline operator Type*() const { return pObject; }

        __forceinline const Ptr& operator=(Type& object)
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = &object;
            return *this;
        }

        Type* pObject;
    };

    namespace Render
    {
        class Image;
        class HAL;
        class Renderer2D;
        class MemoryManager;
        class Texture;
        class DepthStencilSurface;
        class DepthStencilBuffer;
        class ImageBase;
        class ThreadCommand;

        // src: PDB 1.10.155 (enum values)
        enum ImageFormat
        {
            Image_None = 0
        };

        // src: PDB 1.10.155 (members, constructors)
        template <class Type>
        class Size
        {
        public:
            Size(Type width, Type height) : Width(width), Height(height) {}
            Size(const Size& other) : Width(other.Width), Height(other.Height) {}

            Type Width;
            Type Height;
        };

        // src: PDB 1.10.155 (member, copy constructor)
        class Color
        {
        public:
            Color(const Color& other) { Raw = other.Raw; }

            union
            {
                unsigned long Raw;
                uint8_t unknown000[0x4];
            };
        };

        // src: PDB 1.10.155 (vtable slots)
        class TextureManager
        {
        public:
            virtual ~TextureManager();
            virtual Texture* CreateTexture(ImageFormat pixelFormat, unsigned int levels, const Size<unsigned long>& extent,
                                           unsigned int usage, ImageBase* sourceImage, MemoryManager* memory) = 0;
            virtual unsigned int GetTextureFormatSupport() const;
            virtual unsigned int GetTextureUseCaps(ImageFormat pixelFormat) = 0;
            virtual bool IsNonPow2Supported(ImageFormat pixelFormat, unsigned short usage);
            virtual DepthStencilSurface* CreateDepthStencilSurface(const Size<unsigned long>& extent,
                                                                   MemoryManager* memory) = 0;
            virtual DepthStencilBuffer* CreateDSBuffer(const Size<unsigned long>& extent, MemoryManager* memory);
            virtual bool CanCreateTextureCurrentThread() const;
            virtual void ProcessQueues();
            virtual void BeginFrame();
            virtual void EndFrame();
            virtual void BeginScene();
            virtual void EndScene();
            virtual ImageFormat GetDrawableImageFormat() const;
        };

        // src: PDB 1.10.155 (members, constructor)
        struct Interfaces
        {
            Interfaces(TextureManager* textureManager = 0, HAL* renderHal = 0, Renderer2D* renderer = 0, void* threadId = 0)
                : pTextureManager(textureManager), pHAL(renderHal), pRenderer2D(renderer), RenderThreadID(threadId)
            {
            }

            TextureManager* pTextureManager;
            HAL* pHAL;
            Renderer2D* pRenderer2D;
            void* RenderThreadID;
        };

        // src: PDB 1.10.155 (vtable slots)
        class ThreadCommandQueue
        {
        public:
            virtual ~ThreadCommandQueue();
            virtual void PushThreadCommand(ThreadCommand* job) = 0;
            virtual void GetRenderInterfaces(Interfaces* interfaces);
        };

        // src: PDB 1.10.155 (member, GetQueue)
        class DrawableImageContext
        {
        public:
            ThreadCommandQueue* GetQueue() const { return pRTCommandQueue; }

            uint8_t unknown000[0x150];
            ThreadCommandQueue* pRTCommandQueue;
        };

        // src: PDB 1.10.155 (base, vtable slot, enum values)
        class ImageBase : public RefCountBaseV<Image, 3>
        {
        public:
            enum ImageType
            {
                Type_DrawableImage = 6
            };

            virtual ImageType GetImageType() const;
        };

        class Image : public ImageBase
        {
        };

        // src: PDB 1.10.155 (base, constructors)
        class DrawableImage : public Image
        {
        public:
            DrawableImage(ImageFormat pixelFormat, Size<unsigned long> dimensions, bool hasAlpha, Color background,
                          DrawableImageContext* imageContext);
            DrawableImage(bool hasAlpha, ImageBase* baseImage, DrawableImageContext* imageContext);

            uint8_t unknown010[0xb8];
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (GetDrawableImageContext)
        class MovieImpl
        {
        public:
            Render::DrawableImageContext* GetDrawableImageContext();
        };

        // src: PDB 1.10.155 (member, GetImage)
        class ImageResource
        {
        public:
            Render::ImageBase* GetImage() { return pImage; }

            uint8_t unknown000[0x18];
            Render::ImageBase* pImage;
        };

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        namespace AS3
        {
            class MovieRoot : public ASMovieRootBase
            {
            };

            template <int> class RefCountCollector;
            template <int> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* collector,
                                             void (*visit)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class VM
            {
            };

            // src: PDB 1.10.155 (member, GetMovieRoot)
            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }

                uint8_t unknown000[0x2d0];
                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, members)
                    class BitmapData : public fl::Object
                    {
                    public:
                        Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* sourceBitmapData);

                        uint8_t unknown030[0x10];
                        Ptr<ImageResource> pImageResource;
                        Ptr<Render::ImageBase> pImage;
                        uint8_t unknown050[0x8];
                        unsigned int Width;
                        unsigned int Height;
                        bool Transparent;
                        Render::Color ClearColor;
                    };

                    Render::DrawableImage* BitmapData::getDrawableImageFromBitmapData(BitmapData* sourceBitmapData)
                    {
                        if (!sourceBitmapData)
                        {
                            return 0;
                        }

                        // build the drawable image on first use
                        if (!sourceBitmapData->pImage ||
                            sourceBitmapData->pImage->GetImageType() != Render::ImageBase::Type_DrawableImage)
                        {
                            MovieRoot* root = static_cast<ASVM&>(GetVM()).GetMovieRoot();
                            Render::DrawableImageContext* context = root->GetMovieImpl()->GetDrawableImageContext();
                            Render::ThreadCommandQueue* commands = context->GetQueue();
                            if (commands)
                            {
                                Render::Interfaces interfaces;
                                commands->GetRenderInterfaces(&interfaces);
                                Render::TextureManager* textures = interfaces.pTextureManager;

                                if (!sourceBitmapData->pImageResource)
                                {
                                    // made in script: the image gets storage of its own
                                    sourceBitmapData->pImage = *new Render::DrawableImage(
                                        textures->GetDrawableImageFormat(),
                                        Render::Size<unsigned long>(sourceBitmapData->Width, sourceBitmapData->Height),
                                        sourceBitmapData->Transparent, sourceBitmapData->ClearColor, context);
                                }
                                else
                                {
                                    // made from a bitmap resource: draw through the resource's image
                                    sourceBitmapData->pImage = *new Render::DrawableImage(
                                        true, sourceBitmapData->pImageResource->GetImage(), context);
                                }
                            }
                        }

                        return static_cast<Render::DrawableImage*>(sourceBitmapData->pImage.GetPtr());
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225c840

// @f4 0x14225d800
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::globalToLocal   as3_obj_display_displayobject.cpp:951
namespace f4m_14225d810 {
// src: PC_PDB_2019 0x14225d810 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, constructors, copy assignment)
        template <class T>
        class Point
        {
        public:
            Point() {}
            Point(T px, T py) : x(px), y(py) {}
            Point(const Point<T>& other) : x(other.x), y(other.y) {}

            const Point<T>& operator=(const Point<T>& other)
            {
                x = other.x;
                y = other.y;
                return *this;
            }

            T x;
            T y;
        };

        // the header's unit conversions: twenty twips to the pixel
        template <class T>
        T PixelsToTwips(T value)
        {
            return T(value * T(20.));
        }

        template <class T>
        T TwipsToPixels(T value);

        template <>
        inline float TwipsToPixels(float value)
        {
            return value * 0.05f;
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (GlobalToLocal)
        class DisplayObjectBase
        {
        public:
            Render::Point<float> GlobalToLocal(const Render::Point<float>& pos) const;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        namespace AS3
        {
            class Object;
            class VM;
            class WeakProxy;

            // src: PDB 1.10.155 (members, constructors, destructor, GetObject, release helpers, enum values)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kClassTraits = 9
                };

                // src: PDB 1.10.155 (one member)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (used member plus a gap at the union's size)
                union V1U
                {
                    Object* VObj;
                    uint64_t unknown000[0x1];
                };

                // src: PDB 1.10.155 (_1; _2 unused, kept as an offset gap)
                struct VStruct
                {
                    V1U _1;
                    uint64_t unknown008[0x1];
                };

                // src: PDB 1.10.155 (used members plus a gap at the union's size)
                union VU
                {
                    VU() {}
                    VU(double number) { VNumber = number; }

                    double VNumber;
                    VStruct VS;
                    uint64_t unknown000[0x2];
                };

                Value() : Flags(kUndefined) {}
                explicit Value(double number) : Flags(kNumber), value(number) {}
                ~Value() { Release(); }

                Object* GetObject() const { return value.VS._1.VObj; }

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
                VU value;

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (member, operator->, operator=, SetPtr)
            template <class T>
            class SPtr
            {
            public:
                SPtr<T>& operator=(T* object) { return SetPtr(object); }
                T* operator->() const { return pObject; }

                SPtr<T>& SetPtr(T* object);

                T* pObject;
            };

            // src: PDB 1.10.155 (slots 0-12; slot 1 the destructor)
            class Class
            {
            public:
                virtual void ForEachChild_GC();
                virtual ~Class();
                virtual void unknown010();
                virtual void unknown018();
                virtual void unknown020();
                virtual void unknown028();
                virtual void unknown030();
                virtual void unknown038();
                virtual void unknown040();
                virtual void unknown048();
                virtual void unknown050();
                virtual void unknown058();
                virtual void Construct(Value& out, unsigned int count, const Value* args, bool external);
            };

            // src: PDB 1.10.155 (member at 0x390)
            class VM
            {
            };

            class ASVM : public VM
            {
            public:
                uint8_t unknown000[0x390];
                SPtr<Class> PointClass;
            };

            // src: PDB 1.10.155 (member at 0x80, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member at 0x28, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits.pObject; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members)
                    class Point : public Object
                    {
                    public:
                        double GetX() const { return x; }
                        double GetY() const { return y; }

                        double x;
                        double y;
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base size, member at 0x60, globalToLocal)
                    class DisplayObject : public Object
                    {
                    public:
                        void globalToLocal(SPtr<fl_geom::Point>& result, fl_geom::Point* point);

                        uint8_t unknown040[0x20];
                        Ptr<GFx::DisplayObject> pDispObj;
                    };

                    // the point is taken from stage pixels to twips, mapped into this object's space, and returned as
                    // a new geometry point in pixels
                    void DisplayObject::globalToLocal(SPtr<fl_geom::Point>& result, fl_geom::Point* point)
                    {
                        Render::Point<float> ptIn((float)Render::PixelsToTwips(point->GetX()),
                                                  (float)Render::PixelsToTwips(point->GetY()));
                        Render::Point<float> local;
                        local = pDispObj->GlobalToLocal(ptIn);
                        Value params[] = {Value((double)Render::TwipsToPixels(local.x)),
                                          Value((double)Render::TwipsToPixels(local.y))};
                        Value r;
                        static_cast<ASVM&>(GetVM()).PointClass->Construct(r, 2, params, true);
                        result = static_cast<fl_geom::Point*>(r.GetObject());
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225d810

// @f4 0x14225dae0
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::gotoAndStop   as3_obj_display_movieclip.cpp:422
namespace f4m_14225daf0 {
// src: PC_PDB_2019 0x14225daf0 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (enum values)
        enum PlayState
        {
            State_Playing = 0,
            State_Stopped = 1
        };

        // src: PDB 1.10.155 (members)
        struct ASStringNode
        {
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member, destructor)
        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (SceneInfo)
        class MovieDataDef
        {
        public:
            struct SceneInfo;
        };

        class Sprite;

        // src: PDB 1.10.155 (virtual slots 107, 110 and 114, CharToSprite_Unsafe)
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();
            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual void unknown2c0();
            virtual void unknown2c8();
            virtual void unknown2d0();
            virtual void unknown2d8();
            virtual void unknown2e0();
            virtual void unknown2e8();
            virtual void unknown2f0();
            virtual void unknown2f8();
            virtual void unknown300();
            virtual void unknown308();
            virtual void unknown310();
            virtual void unknown318();
            virtual void unknown320();
            virtual void unknown328();
            virtual void unknown330();
            virtual void unknown338();
            virtual void unknown340();
            virtual void unknown348();
            virtual void unknown350();
            virtual unsigned int GetCurrentFrame() const;
            virtual void unknown360();
            virtual void unknown368();
            virtual void GotoFrame(unsigned int frame);
            virtual void unknown378();
            virtual void unknown380();
            virtual void unknown388();
            virtual void SetPlayState(PlayState state);

            Sprite* CharToSprite_Unsafe();
        };

        class Sprite : public DisplayObject
        {
        };

        inline Sprite* DisplayObject::CharToSprite_Unsafe()
        {
            return static_cast<Sprite*>(this);
        }

        namespace AS3
        {
            class MovieRoot;

            // src: PDB 1.10.155 (member, operator bool)
            class CheckResult
            {
            public:
                operator bool() const { return Result; }

                bool Result;
            };

            // src: PDB 1.10.155 (member, kString, GetKind, IsString, Convert2UInt32)
            class Value
            {
            public:
                enum KindType
                {
                    kString = 10
                };

                // the low five bits of Flags hold the kind
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
                static bool IsString(const KindType tag) { return tag == kString; }
                bool IsString() const { return IsString(GetKind()); }
                CheckResult Convert2UInt32(unsigned long& result) const;

                unsigned long Flags;
                uint8_t unknown004[0x1c];
            };

            // src: PDB 1.10.155 (ErrorID value, Error with its members and constructor, ThrowArgumentError)
            class VM
            {
            public:
                enum ErrorID
                {
                    eFrameLabelNotFoundInScene = 0x83d
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void AS3_VM_ThrowArgumentError(const Error& error);   // VM::ThrowArgumentError (src: PDB 1.10.155)
            };

            // src: PDB 1.10.155 (base, member, GetMovieRoot)
            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }

                uint8_t unknown000[0x2d0];
                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (ActionLevel values, member, flag helpers, action queue calls)
            class MovieRoot
            {
            public:
                enum ActionLevel
                {
                    AL_Highest = 0,
                    AL_High = 1,
                    AL_Frame = 3
                };

                // bit 0 of Flags: inside a goto frame
                bool IsInsideGotoFrameFlagSet() const { return (Flags & 1) != 0; }
                void SetInsideGotoFrameFlag(bool entering = true)
                {
                    if (entering)
                    {
                        Flags |= 1;
                    }
                    else
                    {
                        Flags &= ~1;
                    }
                }
                void ClearInsideGotoFrameFlag() { SetInsideGotoFrameFlag(false); }

                void RemoveActionQueueEntriesFor(ActionLevel lvl, DisplayObject* obj);
                void QueueFrameActions();
                void ExecuteActionQueue(ActionLevel lvl);

                uint8_t unknown000[0x470];
                unsigned char Flags;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                Traits* pTraits;
                uint8_t unknown030[0x30];
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, member)
                    class DisplayObject : public Object
                    {
                    public:
                        Ptr<GFx::DisplayObject> pDispObj;
                        uint8_t unknown068[0x18];
                    };

                    // src: PDB 1.10.155 (base, gotoAndStop, GetSceneInfo, GetLabeledFrame)
                    class MovieClip : public DisplayObject
                    {
                    public:
                        void gotoAndStop(const Value& result, const Value& frame, const Value& scene);

                    protected:
                        const MovieDataDef::SceneInfo* GetSceneInfo(unsigned int frame) const;
                        bool GetLabeledFrame(Sprite* sprite, const Value& frame, const Value& scene, unsigned int* found);
                    };

                    void MovieClip::gotoAndStop(const Value& result, const Value& frame, const Value& scene)
                    {
                        Sprite* sprite = pDispObj->CharToSprite_Unsafe();

                        unsigned int targetFrame;
                        if (frame.IsString())
                        {
                            if (!GetLabeledFrame(sprite, frame, scene, &targetFrame))
                            {
                                GetSceneInfo(sprite->GetCurrentFrame());
                                GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eFrameLabelNotFoundInScene, GetVM()));
                                return;
                            }
                        }
                        else
                        {
                            unsigned long r;
                            if (!frame.Convert2UInt32(r))
                            {
                                return;
                            }
                            targetFrame = r - 1;
                        }

                        ASVM& machine = static_cast<ASVM&>(GetVM());
                        if (targetFrame != sprite->GetCurrentFrame())
                        {
                            // drop the frame actions already queued for this clip
                            machine.GetMovieRoot()->RemoveActionQueueEntriesFor(MovieRoot::AL_Frame, pDispObj.pObject);
                            sprite->GotoFrame(targetFrame);
                        }
                        sprite->SetPlayState(State_Stopped);

                        machine.GetMovieRoot()->QueueFrameActions();

                        // a nested goto leaves the queued actions to the outer one
                        if (!machine.GetMovieRoot()->IsInsideGotoFrameFlagSet())
                        {
                            machine.GetMovieRoot()->SetInsideGotoFrameFlag();
                            machine.GetMovieRoot()->ExecuteActionQueue(MovieRoot::AL_Highest);
                            machine.GetMovieRoot()->ExecuteActionQueue(MovieRoot::AL_High);
                            machine.GetMovieRoot()->ExecuteActionQueue(MovieRoot::AL_Frame);
                            machine.GetMovieRoot()->ClearInsideGotoFrameFlag();
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225daf0

// @f4 0x14225f7c0
// Scaleform::GFx::AS3::Instances::fl_display::Graphics::lineStyle   as3_obj_display_graphics.cpp:634
namespace f4m_14225f7d0 {
namespace Scaleform { namespace GFx {
class ASStringManager;
struct ASStringNode {
    const char *pData;
    ASStringManager *pManager;
    ASStringNode *pLower;
    unsigned long RefCount, HashFlags, Size;
    void ReleaseNode();
};
class ASString {
public:
    ASStringNode *pNode;
    explicit ASString(ASStringManager* sm)
        : pNode(reinterpret_cast<ASStringNode*>(reinterpret_cast<char*>(sm) + 64))
    {
        ++pNode->RefCount;
    }
    ~ASString()
    {
        ASStringNode *node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
};
struct DrawingContext {
    void ChangeLineStyle(float, unsigned, bool, unsigned, unsigned, unsigned, float);
};
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    operator bool() const { return Result; }
};
class Value {
    unsigned long Flags;
    void *Bonus;
    union { double number; void *object; } value[2];
public:
    CheckResult Convert2Number(double&) const;
    CheckResult Convert2UInt32(unsigned long&) const;
    bool Convert2Boolean() const;
    CheckResult Convert2String(ASString&) const;
};
struct StringManager {
    void *Builtins[65];
    ASStringManager *pStringManager;
};
struct VM {
    void *base[2];
    StringManager& StringManagerRef;
};
struct Traits {
    char objectState[128];
    VM *pVM;
};
namespace Instances { namespace fl_display {
class Graphics {
    char objectState[40];
    Traits *pTraits;
    void *pSlots, *pDynamicAttrs;
    DrawingContext *pDrawing;
public:
    void lineStyle(Value&, unsigned, const Value * const);
};

// src: PC_PDB_2019 0x14225f7d0
void Graphics::lineStyle(Value& result, unsigned argc, const Value * const argv)
{
    unsigned long color = 0;
    double r = 0.0;
    float alpha = 1.0f, miterLimit = 3.0f;
    bool hinting = false;
    unsigned scaling = 0, caps = 0, joins = 0;
    if (!argc || !argv[0].Convert2Number(r))
        return;
    float width = static_cast<float>(r);
    if (argc > 1 && !argv[1].Convert2UInt32(color))
        return;
    if (argc > 2) {
        if (!argv[2].Convert2Number(r))
            return;
        alpha = static_cast<float>(r);
    }
    if (argc > 3)
        hinting = argv[3].Convert2Boolean();
    if (argc > 4) {
        ASString sm(pTraits->pVM->StringManagerRef.pStringManager);
        if (!argv[4].Convert2String(sm))
            return;
        if (!strcmp(sm.pNode->pData, "vertical"))
            scaling = 4;
        else if (!strcmp(sm.pNode->pData, "horizontal"))
            scaling = 2;
        else if (!strcmp(sm.pNode->pData, "none"))
            scaling = 6;
    }
    if (argc > 5) {
        ASString sm(pTraits->pVM->StringManagerRef.pStringManager);
        if (!argv[5].Convert2String(sm))
            return;
        if (!strcmp(sm.pNode->pData, "none"))
            caps = 0x140;
        else if (!strcmp(sm.pNode->pData, "square"))
            caps = 0x280;
    }
    if (argc > 6) {
        ASString sm(pTraits->pVM->StringManagerRef.pStringManager);
        if (!argv[6].Convert2String(sm))
            return;
        if (!strcmp(sm.pNode->pData, "miter"))
            joins = 0x20;
        else if (!strcmp(sm.pNode->pData, "bevel"))
            joins = 0x10;
    }
    if (argc > 7) {
        if (!argv[7].Convert2Number(r))
            return;
        miterLimit = static_cast<float>(r);
    }
    unsigned rgba = (static_cast<unsigned>(alpha * 255.0f) << 24) | (color & 0xffffff);
    pDrawing->ChangeLineStyle(width * 20.0f, rgba, hinting, scaling, caps, joins, miterLimit);
}
} } } } }
}   // namespace f4m_14225f7d0

// @f4 0x14225fcb0
// Scaleform::GFx::AS3::Instances::fl_display::Loader::load   as3_obj_display_loader.cpp:107
namespace f4m_14225fcc0 {
// src: PC_PDB_2019 0x14225fcc0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (SFstrcmp)
    inline int SFstrcmp(const char* dest, const char* src)
    {
        return strcmp(dest, src);
    }

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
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

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, ToCStr, ToUpperNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
            ASStringNode* ToUpperNode() const;
        };

        // src: PDB 1.10.155 (base, constructor, destructor, ToUpper, operator==)
        class ASString : public ASConstString
        {
        public:
            ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }

            ASString ToUpper() const { return ASString(ToUpperNode()); }
            bool operator==(const char* str) const { return SFstrcmp(ToCStr(), str) == 0; }
        };

        // src: PDB 1.10.155 (member, GetEmptyStringNode)
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

            uint8_t unknown000[0x40];
            ASStringNode EmptyStringNode;
        };

        // src: PDB 1.10.155 (enum values)
        class LoadQueueEntry
        {
        public:
            enum LoadMethod
            {
                LM_None = 0,
                LM_Get = 1,
                LM_Post = 2
            };
        };

        namespace AS3
        {
            class Value;
            class MovieRoot;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, AddRef, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffff; }
                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            // src: PDB 1.10.155 (member, constructors, destructor, AddRef, Release, operator->, conversion)
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* p = nullptr) : pObject(p) { AddRef(); }
                SPtr(const SPtr<T>& other) : pObject(other.pObject) { AddRef(); }
                ~SPtr() { Release(); }

                T* operator->() const { return pObject; }
                operator T*() const { return pObject; }

                void AddRef() const
                {
                    if (pObject)
                    {
                        pObject->AddRef();
                    }
                }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            // src: PDB 1.10.155 (members of the builtin string manager base, CreateEmptyString)
            class StringManager
            {
            public:
                ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }

                uint8_t unknown000[0x208];
                ASStringManager* pStringManager;
            };

            // src: PDB 1.10.155 (member, GetStringManager)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
            };

            // src: PDB 1.10.155 (base, member, GetMovieRoot)
            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }

                uint8_t unknown018[0x2b8];
                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM, GetStringManager)
            class Object : public RefCountBaseGC<328>
            {
            public:
                const Traits& GetTraits() const { return *pTraits.pObject; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl_system
                {
                    class ApplicationDomain : public Object
                    {
                    };

                    // src: PDB 1.10.155 (base, member)
                    class LoaderContext : public Object
                    {
                    public:
                        uint8_t unknown030[0x18];
                        SPtr<ApplicationDomain> applicationDomain;
                    };
                }

                namespace fl_net
                {
                    // src: PDB 1.10.155 (base, methodGet)
                    class URLRequest : public Object
                    {
                    public:
                        void methodGet(ASString& result);

                        ASString methodGet()
                        {
                            ASString method(GetStringManager().CreateEmptyString());
                            methodGet(method);
                            return method;
                        }
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (SetAppDomain)
                    class LoaderInfo
                    {
                    public:
                        void SetAppDomain(fl_system::ApplicationDomain* domain);
                    };

                    // src: PDB 1.10.155 (base, member, load)
                    class Loader : public Object
                    {
                    public:
                        void load(const Value& result, fl_net::URLRequest* request, fl_system::LoaderContext* context);

                        uint8_t unknown030[0x48];
                        SPtr<LoaderInfo> pContentLoaderInfo;
                    };
                }
            }

            // src: PDB 1.10.155 (AddNewLoadQueueEntry)
            class MovieRoot
            {
            public:
                void AddNewLoadQueueEntry(Instances::fl_net::URLRequest* request, Instances::fl_display::Loader* loader,
                                          LoadQueueEntry::LoadMethod method);
            };

            namespace Instances
            {
                namespace fl_display
                {
                    void Loader::load(const Value& result, fl_net::URLRequest* request, fl_system::LoaderContext* context)
                    {
                        ASVM& machine = static_cast<ASVM&>(GetVM());
                        MovieRoot* movieRoot = machine.GetMovieRoot();
                        if (pContentLoaderInfo)
                        {
                            pContentLoaderInfo->SetAppDomain(context != nullptr ? context->applicationDomain : nullptr);
                        }

                        LoadQueueEntry::LoadMethod loadMethod = LoadQueueEntry::LM_None;
                        ASString upperMethod = request->methodGet().ToUpper();
                        if (upperMethod == "GET")
                        {
                            loadMethod = LoadQueueEntry::LM_Get;
                        }
                        else if (upperMethod == "POST")
                        {
                            loadMethod = LoadQueueEntry::LM_Post;
                        }

                        movieRoot->AddNewLoadQueueEntry(request, this, loadMethod);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225fcc0

// @f4 0x1422601f0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::local3DToGlobal   as3_obj_display_displayobject.cpp:1074
namespace f4m_142260200 {
// src: PC_PDB_2019 0x142260200 (function name, class names)
// src: PDB 1.10.155 (members, parameter and local names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members)
        template <class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        // src: PDB 1.10.155 (members, constructor)
        template <class T>
        class Point3
        {
        public:
            Point3(T x0, T y0, T z0) : x(x0), y(y0), z(z0) {}

            T x;
            T y;
            T z;
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (Local3DToGlobal)
        class DisplayObjectBase
        {
        public:
            Render::Point<float> Local3DToGlobal(const Render::Point3<float>& ptIn) const;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (TwipsToPixels)
        // src: PDB 1.10.155 (PixelsToTwips)
        inline double PixelsToTwips(double x)
        {
            return x * 20.0;
        }

        // src: PDB 1.10.155 (TwipsToPixels)
        inline float TwipsToPixels(float x)
        {
            return x * 0.05f;
        }

        namespace AS3
        {
            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, AddRef, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffff; }
                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, operator->, operator*, operator=, SetPtr, Release)
            template <class T>
            class SPtr
            {
            public:
                T* operator->() const { return pObject; }
                T& operator*() const { return *pObject; }

                SPtr& operator=(T* p) { return SetPtr(p); }

                SPtr& SetPtr(T* p)
                {
                    if (p != pObject)
                    {
                        if (p)
                        {
                            p->AddRef();
                        }
                        Release();
                        pObject = p;
                    }
                    return *this;
                }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            class Object;
            class WeakProxy;

            // src: PDB 1.10.155 (members, KindType, unions, constructors, destructor, GetObject, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kNumber = 4,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    Object* VObj;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VU() {}
                    VU(double v) { VNumber = v; }

                    double VNumber;
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                Value() : Flags(0) {}
                Value(double v) : Flags(kNumber), value(v) {}
                ~Value() { Release(); }

                Object* GetObject() const { return value.VS._1.VObj; }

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
                VU value;

            private:
                void ReleaseWeakRef();
            };

            class Class;

            class VM
            {
            };

            // src: PDB 1.10.155 (base, member at its offset)
            class ASVM : public VM
            {
            public:
                uint8_t unknown000[0x390];
                SPtr<Class> PointClass;
            };

            // src: PDB 1.10.155 (base, members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (base, slot Construct)
            class Class : public Object
            {
            public:
                virtual void unknownVirtual018();
                virtual void unknownVirtual020();
                virtual void unknownVirtual028();
                virtual void unknownVirtual030();
                virtual void unknownVirtual038();
                virtual void unknownVirtual040();
                virtual void unknownVirtual048();
                virtual void unknownVirtual050();
                virtual void unknownVirtual058();
                virtual void Construct(Value& result, unsigned int argc, const Value* argv, bool extCall);
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base, size)
                    class Object : public AS3::Object
                    {
                    public:
                        uint8_t unknown030[0x10];
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base)
                    class Point : public AS3::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, members, GetX, GetY, GetZ)
                    class Vector3D : public fl::Object
                    {
                    public:
                        double GetX() const { return x; }
                        double GetY() const { return y; }
                        double GetZ() const { return z; }

                        double x;
                        double y;
                        double z;
                        double w;
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, members, local3DToGlobal)
                    class DisplayObject : public AS3::Object
                    {
                    public:
                        void local3DToGlobal(SPtr<fl_geom::Point>& result, fl_geom::Vector3D* point);

                        uint8_t unknown030[0x30];
                        Ptr<GFx::DisplayObject> pDispObj;
                        uint8_t unknown068[0x8];
                    };

                    // a 3D point in this object's space, projected to the stage, as a new Point in pixels
                    void DisplayObject::local3DToGlobal(SPtr<fl_geom::Point>& result, fl_geom::Vector3D* point)
                    {
                        Render::Point3<float> ptIn((float)PixelsToTwips(point->GetX()), (float)PixelsToTwips(point->GetY()),
                                                   (float)PixelsToTwips(point->GetZ()));
                        Render::Point<float> ptOut = pDispObj->Local3DToGlobal(ptIn);
                        Value params[] = {Value(TwipsToPixels(ptOut.x)), Value(TwipsToPixels(ptOut.y))};
                        Value r;
                        static_cast<ASVM&>(GetVM()).PointClass->Construct(r, 2, params, true);
                        result = static_cast<fl_geom::Point*>(r.GetObject());
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142260200

// @f4 0x142260390
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::localToGlobal   as3_obj_display_displayobject.cpp:1061
namespace f4m_1422603a0 {
namespace Scaleform {
namespace Render {

template <class T>
class Point {
public:
    T x;
    T y;

    Point() {}
    Point(T px, T py) : x(px), y(py) {}
};

template <class T>
class Point3 {
public:
    T x;
    T y;
    T z;

    Point3() {}
    Point3(T px, T py, T pz) : x(px), y(py), z(pz) {}
};

} // namespace Render

template <class T>
class Ptr {
public:
    T* pObject;
};

namespace GFx {

class DisplayObjectBase {
public:
    Render::Point<float> Local3DToGlobal(const Render::Point3<float>& pt) const;
    Render::Point<float> LocalToGlobal(const Render::Point<float>& pt) const {
        return Local3DToGlobal(Render::Point3<float>(pt.x, pt.y, 0.0f));
    }
};

class DisplayObject : public DisplayObjectBase {
};

namespace AS3 {

class Object;

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kNumber = 4,
        kThunk = 9
    };

    uint32_t Flags;
    uint32_t Pad04;
    void* Bonus;
    union {
        double VNumber;
        Object* VObject;
    } value;
    void* Pad18;

    Value() : Flags(0), Bonus(0) {}
    Value(double v) : Flags(4), Bonus(0) { value.VNumber = v; }

    ~Value() {
        if ((int)(Flags & 0x1F) > kThunk) {
            if ((uint8_t)(Flags >> 9) & 1) {
                ReleaseWeakRef();
            } else {
                ReleaseInternal();
            }
        }
    }

private:
    void ReleaseWeakRef();
    void ReleaseInternal();
};

template <class T>
class SPtr {
public:
    T* pObject;
    SPtr<T>& SetPtr(T* p);
};

class Class {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc58() = 0;
    virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall = false) = 0;
};

class VM {
public:
    uint8_t pad00[0x390];
    Class* pPointClass;
};

class Traits {
public:
    uint8_t pad00[0x80];
    VM* pVM;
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

namespace fl_events {
class EventDispatcher : public fl::Object {
public:
    uint8_t pad40[0x18];
};
} // namespace fl_events

namespace fl_geom {
class Point : public fl::Object {
public:
    double x;
    double y;
};
} // namespace fl_geom

namespace fl_display {
class LoaderInfo;

class DisplayObject : public fl_events::EventDispatcher {
public:
    SPtr<LoaderInfo> pLoaderInfo;
    Ptr<GFx::DisplayObject> pDispObj;
    void* pReleaseProxy;

    void localToGlobal(SPtr<fl_geom::Point>& result, fl_geom::Point* point);
};
} // namespace fl_display

} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422603a0
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::localToGlobal(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>& result,
    Scaleform::GFx::AS3::Instances::fl_geom::Point* point)
{
    Render::Point<float> r = pDispObj.pObject->LocalToGlobal(
        Render::Point<float>((float)(point->x * 20.0), (float)(point->y * 20.0)));

    Value params[2] = {
        Value((double)(r.x * 0.05f)),
        Value((double)(r.y * 0.05f))
    };

    Value res;
    pTraits->pVM->pPointClass->Construct(res, 2, params, true);
    result.SetPtr((Instances::fl_geom::Point*)res.value.VObject);
}
}   // namespace f4m_1422603a0

// @f4 0x142260ac0
// Scaleform::GFx::AS3::Instances::fl_display::Scene::nameGet   as3_obj_display_scene.cpp:108
namespace f4m_142260ad0 {
namespace Scaleform {

class String {
public:
    void* pData;  // 00
};

// A string that remembers the heap it allocates from.
class StringDH : public String {
public:
    void* pHeap;  // 08
};

namespace GFx {

class ASStringNode {
public:
    void GFx_ASStringNode_ReleaseNode();  // ReleaseNode

    void AddRef() { RefCount++; }
    void Release()
    {
        if (--RefCount == 0)
            GFx_ASStringNode_ReleaseNode();
    }

    const char* pData;          // 00
    void* pManager;             // 08
    ASStringNode* pNextAlloc;   // 10
    unsigned int RefCount;      // 18
};

class ASString {
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    void operator=(const ASString& src)
    {
        src.pNode->AddRef();
        pNode->Release();
        pNode = src.pNode;
    }
    void GFx_ASString_op_assign(const StringDH& str);  // operator=<StringDH>

    ASStringNode* pNode;
};

class ASStringManager {
public:
    ASString CreateEmptyString() { return ASString(&EmptyStringNode); }

    char unk00[0x40];
    ASStringNode EmptyStringNode;  // 40
};

namespace MovieDataDef {
struct SceneInfo {
    StringDH Name;      // 00
    unsigned Offset;    // 10
    unsigned NumFrames; // 14
};
}

namespace AS3 {

class StringManager {
public:
    ASStringManager* GetStringManager() const { return pStringManager; }

    char unk000[0x208];
    ASStringManager* pStringManager;  // 208
};

class VM {
public:
    StringManager& GetStringManager() const { return *pStringManagerRef; }

    char unk00[0x10];
    StringManager* pStringManagerRef;  // 10 (StringManagerRef)
};

class Traits {
public:
    VM& GetVM() const { return *pVM; }

    char unk00[0x80];
    VM* pVM;  // 80
};

namespace Instances {
namespace fl {
class Object {
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    void* pVtable;   // 00
    char unk08[0x28 - 0x08];
    Traits* pTraits; // 28
    char unk30[0x40 - 0x30];
};
}

namespace fl_display {
class Scene : public fl::Object {
public:
    void nameGet(ASString& result);

    const MovieDataDef::SceneInfo* SceneInfo;  // 40
    void* SpriteObj;                           // 48
};

// src: PC_PDB_2019 0x142260ad0
void Scene::nameGet(ASString& result)
{
    VM& vm = GetVM();
    if (SceneInfo)
        result.GFx_ASString_op_assign(SceneInfo->Name);
    else
        result = vm.GetStringManager().GetStringManager()->CreateEmptyString();
}
}
}
}
}
}
}   // namespace f4m_142260ad0

// @f4 0x142261ec0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::removeChild   as3_obj_display_displayobjectcontainer.cpp:311
namespace f4m_142261ed0 {
namespace Scaleform { namespace GFx {
class ASStringNode {
    char StringData[0x18];
    unsigned RefCount;
public:
    void ReleaseNode();
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};
class ASString {
    ASStringNode* Node;
public:
    ~ASString() { Node->Release(); }
};
class AvmDisplayObjContainerBase;
class AvmInteractiveObjBase;
class AvmSpriteBase;
class AvmTextFieldBase;
class AvmButtonBase;
class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
    virtual AvmSpriteBase* ToAvmSpriteBase();
    virtual AvmTextFieldBase* ToAvmTextFieldBase();
    virtual AvmButtonBase* ToAvmButtonBase();
    virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase();
};
class DisplayObjectBase {};
class DisplayObject : public DisplayObjectBase {
    char DisplayState[0x6d];
    unsigned char AvmOffset;
public:
    AvmDisplayObjBase* GetAvmObj() {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<char*>(this) + sizeof(uint32_t) * AvmOffset);
    }
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eNullArgumentError = 2007 };
    class Error {
        ErrorID Id;
        ASString Message;
    public:
        Error(ErrorID id, VM& vm);
    };
    void ThrowUninitializedError(const Error& error);
};
class Traits {
    char TraitState[0x70];
    unsigned char TraitFlags;
    char TraitStateTail[7];
    unsigned Type;
    VM* Vm;
public:
    bool IsInstanceTraits() const { return (static_cast<unsigned char>(~(TraitFlags >> 5)) & 1) != 0; }
    bool IsDisplayObject() const { return Type - 17 < 12 && IsInstanceTraits(); }
    VM& GetVM() const { return *Vm; }
};
class Object {
    char GCState[0x28];
protected:
    Traits* pTraits;
public:
    Traits& GetTraits() const { return *pTraits; }
};
class Value {
    unsigned long Flags;
    uint64_t Bonus;
    union { Object* pObject; uint64_t Data[2]; } value;
public:
    enum Kind : unsigned { kUndefined = 0, kString = 10, kObject = 12, kLastObject = 15 };
    Kind GetKind() const { return static_cast<Kind>(Flags & 0x1f); }
    bool IsObject() const { return GetKind() >= kObject && GetKind() <= kLastObject; }
    bool IsNullOrUndefined() const {
        const Kind kind = GetKind();
        return kind == kUndefined || (((kind >= kObject && kind <= kLastObject) || kind == kString) && !value.pObject);
    }
    Object* GetObject() const { return value.pObject; }
    void Assign(Object* object);
    void SetUndefined();
};
class AvmDisplayObjContainer {
public:
    static AvmDisplayObjContainer* FromBase(AvmDisplayObjContainerBase* base) {
        return base ? reinterpret_cast<AvmDisplayObjContainer*>(reinterpret_cast<char*>(base) - 0x48) : nullptr;
    }
    DisplayObjectBase* RemoveChild(DisplayObjectBase* child);
};
namespace Instances { namespace fl_display {
class DisplayObject : public AS3::Object {
    char InstanceState[0x30];
public:
    GFx::DisplayObject* pDispObj;
private:
    void* pReleaseProxy;
};
class InteractiveObject : public DisplayObject {
    void* InteractiveState;
};
class DisplayObjectContainer : public InteractiveObject {
public:
    void removeChild(Value& result, unsigned argc, const Value* const argv);
};

// src: PC_PDB_2019 0x142261ed0
void DisplayObjectContainer::removeChild(Value& result, unsigned argc, const Value* const argv)
{
    if (argc < 1 || argv[0].IsNullOrUndefined() || !argv[0].IsObject()) {
        VM& vm = GetTraits().GetVM();
        vm.ThrowUninitializedError(VM::Error(VM::eNullArgumentError, vm));
        return;
    }
    Object* object = argv[0].GetObject();
    if (object && object->GetTraits().IsDisplayObject()) {
        DisplayObject* child = static_cast<DisplayObject*>(object);
        GFx::DisplayObject* display = pDispObj;
        if (child->pDispObj) {
            AvmDisplayObjContainer* container = display
                ? AvmDisplayObjContainer::FromBase(display->GetAvmObj()->ToAvmDispContainerBase()) : nullptr;
            container->RemoveChild(child->pDispObj);
        }
        return result.Assign(child);
    } else {
        return result.SetUndefined();
    }
}
}}}}}
}   // namespace f4m_142261ed0

// @f4 0x142261ff0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::removeChildAt   as3_obj_display_displayobjectcontainer.cpp:340
namespace f4m_142262000 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {
class DisplayObject;
}
}
}

struct ASStringNode {
    const char* text;
    class ASStringManager* manager;
    ASStringNode* lowerCase;
    unsigned int refCount;

    void ReleaseNode();
    void Release() {
        if (--refCount == 0) {
            ReleaseNode();
        }
    }
};

class ASString {
    ASStringNode* node;

public:
    ~ASString() { node->Release(); }
};

class AvmDisplayObjContainerBase;
class AvmInteractiveObjBase;
class AvmSpriteBase;
class AvmTextFieldBase;
class AvmButtonBase;

class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
    virtual AvmSpriteBase* ToAvmSpriteBase();
    virtual AvmTextFieldBase* ToAvmTextFieldBase();
    virtual AvmButtonBase* ToAvmButtonBase();
    virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase();

    AS3::Instances::fl_display::DisplayObject* GetAS3DisplayObject() const {
        auto object = reinterpret_cast<uintptr_t>(as3Strong ? as3Strong : as3Raw);
        if (object & 1) {
            --object;
        }
        return reinterpret_cast<AS3::Instances::fl_display::DisplayObject*>(object);
    }

private:
    AS3::Instances::fl_display::DisplayObject* as3Raw;
    AS3::Instances::fl_display::DisplayObject* as3Strong;
};

class DisplayObjectBase {
public:
    AvmDisplayObjBase* GetAvmObj() {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<char*>(this) + sizeof(uint32_t) * avmOffset);
    }

private:
    unsigned char displayState[0x6D];
    unsigned char avmOffset;
};

class DisplayObjContainer : public DisplayObjectBase {
public:
    DisplayObjectBase* GetChildAt(unsigned int index) const;
};

class AvmDisplayObjContainerBase {
public:
    virtual ~AvmDisplayObjContainerBase();
};

namespace AS3 {
class VM {
public:
    enum ErrorID { eIndexOutOfRangeError = 2006 };

    class Error {
        ErrorID id;
        ASString message;

    public:
        Error(ErrorID id, VM& vm);
    };

    void ThrowSecurityError(const Error& error);
};

class Traits {
    unsigned char traitsState[0x80];
    VM* vm;

public:
    VM& GetVM() const { return *vm; }
};

template <int Stat>
class RefCountBaseGC {
    unsigned char gcState[0x20];
    mutable unsigned long refCount;

    void ReleaseInternal() const;

public:
    void Release() const {
        if (refCount & 0x3FFFFF) {
            --refCount;
            ReleaseInternal();
        }
    }
};

class Object : public RefCountBaseGC<328> {
    Traits* traits;

protected:
    VM& GetVM() const { return traits->GetVM(); }
};

template <class T>
class SPtr {
    T* pointer;

public:
    SPtr<T>& SetPtr(T* next);

    void Clear() {
        if (pointer) {
            if (reinterpret_cast<uintptr_t>(pointer) & 1) {
                pointer = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pointer) - 1);
            } else {
                pointer->Release();
            }
            pointer = nullptr;
        }
    }
};

class AvmInteractiveObj {
    unsigned char avatarState[0x40];

public:
    virtual ~AvmInteractiveObj();
};

class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase {
public:
    DisplayObjectBase* RemoveChildAt(unsigned int index);
};

namespace Instances {
namespace fl_display {
class DisplayObject : public Object {
    unsigned char instanceState[0x30];

protected:
    GFx::DisplayObjectBase* pDispObj;
};

class DisplayObjectContainer : public DisplayObject {
public:
    void removeChildAt(SPtr<DisplayObject>& result, long index);
};

// src: PC_PDB_2019 0x142262000
void DisplayObjectContainer::removeChildAt(SPtr<DisplayObject>& result, long index) {
    auto* container = static_cast<GFx::DisplayObjContainer*>(pDispObj);
    result.Clear();
    auto* avatar = container ? static_cast<AvmDisplayObjContainer*>(container->GetAvmObj()->ToAvmDispContainerBase())
                             : nullptr;
    GFx::DisplayObjectBase* child = container->GetChildAt(index);
    if (child) {
        if (child->GetAvmObj()->GetAS3DisplayObject()) {
            result.SetPtr(child->GetAvmObj()->GetAS3DisplayObject());
        }
        avatar->RemoveChildAt(index);
    } else {
        VM& vm = GetVM();
        vm.ThrowSecurityError(VM::Error(VM::eIndexOutOfRangeError, vm));
    }
}
}
}
}
}
}
}   // namespace f4m_142262000

// @f4 0x1422629b0
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::scenesGet   as3_obj_display_movieclip.cpp:250
namespace f4m_1422629c0 {
extern void AS3_RefCountBaseGC_ReleaseInternal(void *), AS3_Value_ReleaseInternal(void *), AS3_Value_ReleaseWeakRef(void *),
    Scaleform_RefCountNTSImpl_Release(void *);
extern void AS3_Value_AssignUnsafe(void *, void *), Impl_SparseArray_PushBack(void *, const void *);
extern void *MovieDataDef_LoadTaskData_GetScenes(void *, size_t *),
    *AS3_VM_GetClass(void *, const void *, void *);
extern bool AS3_ASVM_constructInstance(void *, void *, void *, unsigned, const void *);
namespace Scaleform {
template <class T> class Pickable {
public:
  T *p;
  Pickable(T *v) : p(v) {}
};
namespace GFx {
struct SceneInfo {
  char data[56];
};
struct MovieDataDef {
  char movieState[64];
  void *pData;
};
struct BindTaskData {
  char bindState[24];
  MovieDataDef *pDataDef;
};
struct MovieDef {
  char prefix[56];
  BindTaskData *pBindData;
};
struct Timeline {
  struct Methods {
    void *prefix[4];
    unsigned (*GetType)(Timeline *);
  } *methods;
};
struct DisplaySprite {
  struct Methods {
    void *prefix[66];
    MovieDef *(*GetMovieDef)(DisplaySprite *);
  } *methods;
  unsigned RefCount;
  char state[260];
  Timeline *pDef;
};
namespace AS3 {
class Object {
public:
  char header[32];
  unsigned RefCount;
  void Release() {
    if (RefCount & 0x3fffff) {
      --RefCount;
      AS3_RefCountBaseGC_ReleaseInternal(this);
    }
  }
};
template <class T> class SPtr {
public:
  T *p;
  SPtr() : p(0) {}
  ~SPtr() { release(); }
  void release() {
    if (p) {
      size_t a = reinterpret_cast<size_t>(p);
      if (a & 1)
        p = reinterpret_cast<T *>(a - 1);
      else
        p->Release();
    }
  }
  void pick(T *q) {
    if (q != p) {
      release();
      p = q;
    }
  }
};
class Value {
public:
  unsigned Flags;
  void *Bonus, *v1, *v2;
  Value() : Flags(0), Bonus(0) {}
  ~Value() {
    if (static_cast<int>(Flags & 31) > 9) {
      if (static_cast<unsigned char>(Flags >> 9) & 1)
        AS3_Value_ReleaseWeakRef(this);
      else
        AS3_Value_ReleaseInternal(this);
    }
  }
};
namespace Instances {
namespace fl {
class Array : public Object {
public:
  char state[28];
  char sparseArray;
};
} // namespace fl
} // namespace Instances
struct VM {
  char vmState[416];
  void *domain;
  Pickable<Instances::fl::Array> MakeArray() const;
};
struct Traits {
  char fields[128];
  VM *pVM;
};
namespace Instances {
namespace fl_display {
class Scene : public Object {
public:
  char state[28];
  SceneInfo *pScene;
  DisplaySprite *pSprite;
};
class MovieClip {
  char header[40];
  Traits *pTraits;
  char displayState[48];
  DisplaySprite *pDispObj;
  struct StringData {
    const char *text;
    size_t length;
    template <size_t N>
    StringData(const char (&t)[N]) : text(t), length(N - 1) {}
  };
  void *lookup(const StringData &name) {
    VM *vm = pTraits->pVM;
    return AS3_VM_GetClass(vm, &name, vm->domain);
  }

public:
  void scenesGet(SPtr<fl::Array> &);
};
// src: PC_PDB_2019 0x1422629c0
void MovieClip::scenesGet(SPtr<fl::Array> &result) {
  VM *vm = pTraits->pVM;
  DisplaySprite *sprite = pDispObj;
  result.pick(vm->MakeArray().p);
  if (sprite->pDef->methods->GetType(sprite->pDef) == 2) {
    size_t cnt = 0;
    MovieDataDef *definition =
        sprite->methods->GetMovieDef(sprite)->pBindData->pDataDef;
    void *loadData = definition->pData;
    SceneInfo *scenes = static_cast<SceneInfo *>(MovieDataDef_LoadTaskData_GetScenes(loadData, &cnt));
    void *cls = lookup(StringData("flash.display.Scene"));
    for (size_t i = 0; i < cnt; ++i) {
      SPtr<Scene> scene;
      AS3_ASVM_constructInstance(vm, &scene, cls, 0, 0);
      scene.p->pScene = &scenes[i];
      Value v;
      AS3_Value_AssignUnsafe(&v, scene.p);
      Impl_SparseArray_PushBack(&result.p->sparseArray, &v);
    }
  } else {
    VM *asvm = pTraits->pVM;
    void *cls = lookup(StringData("flash.display.Scene"));
    SPtr<Scene> scene;
    AS3_ASVM_constructInstance(asvm, &scene, cls, 0, 0);
    Scene *target = scene.p;
    DisplaySprite *p = pDispObj;
    if (p)
      ++p->RefCount;
    if (target->pSprite)
      Scaleform_RefCountNTSImpl_Release(target->pSprite);
    target->pSprite = p;
    Value v;
    AS3_Value_AssignUnsafe(&v, scene.p);
    Impl_SparseArray_PushBack(&result.p->sparseArray, &v);
  }
}
} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422629c0

// @f4 0x142264090
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::textSnapshotGet   as3_obj_display_displayobjectcontainer.cpp:148
namespace f4m_1422640a0 {
// src: PC_PDB_2019 0x1422640a0 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, constructor)
    class StringDataPtr
    {
    public:
        StringDataPtr(const char* str) : pStr(str), Size(str ? strlen(str) : 0) {}

        const char* pStr;
        unsigned __int64 Size;
    };

    // src: PDB 1.10.155 (member, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        class Sprite;
        class StaticTextSnapshotData;

        // src: PDB 1.10.155 (CharToSprite_Unsafe)
        class DisplayObjectBase
        {
        public:
            inline Sprite* CharToSprite_Unsafe();
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        class DisplayObjContainer : public DisplayObject
        {
        };

        // src: PDB 1.10.155 (base, GetTextSnapshot)
        class Sprite : public DisplayObjContainer
        {
        public:
            void GetTextSnapshot(StaticTextSnapshotData* data) const;
        };

        Sprite* DisplayObjectBase::CharToSprite_Unsafe()
        {
            // the caller knows this object is a sprite
            return static_cast<Sprite*>(this);
        }

        // src: PDB 1.10.155 (layout)
        class StaticTextSnapshotData
        {
            uint8_t unknown000[0x28];
        };

        namespace AS3
        {
            class Value;
            class VMAppDomain;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, AddRef, Release and their helpers)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknownVirtual000();
                virtual ~RefCountBaseGC();
                virtual void unknownVirtual010();

                void Increment() const { ++RefCount; }
                unsigned int Decrement() const { return --RefCount; }
                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }

                // a new reference marks the object in use and clears its pending-release bit
                void AddRef() const
                {
                    Increment();
                    RefCount &= ~((0x7 << 28) | 0x400000);
                }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, constructors, destructor, assignment, operators, AddRef, Release)
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                SPtr(T* object) : pObject(object) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        other.AddRef();
                        Release();
                        pObject = other.pObject;
                    }
                    return *this;
                }

                T& operator*() const { return *pObject; }
                T* operator->() const { return pObject; }
                operator T*() const { return pObject; }

                void AddRef() const
                {
                    if (pObject)
                    {
                        pObject->AddRef();
                    }
                }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            class VM;

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (member, GetClass, GetCurrentAppDomain)
            class VM
            {
            public:
                Class* GetClass(const StringDataPtr& gname, VMAppDomain& appDomain);

                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

                uint8_t unknown000[0x1a0];
                SPtr<VMAppDomain> CurrentDomain;
            };

            // src: PDB 1.10.155 (base, ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc = 0, const Value* argv = 0)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_text
                {
                    // src: PDB 1.10.155 (base, member, ProcessSnapshot)
                    class TextSnapshot : public fl::Object
                    {
                    public:
                        void ProcessSnapshot(Sprite* sprite) { sprite->GetTextSnapshot(&SnapshotData); }

                        uint8_t unknown030[0x10];
                        StaticTextSnapshotData SnapshotData;
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, members)
                    class DisplayObject : public fl::Object
                    {
                    public:
                        uint8_t unknown030[0x30];
                        Ptr<GFx::DisplayObject> pDispObj;
                    };

                    class InteractiveObject : public DisplayObject
                    {
                    };

                    // src: PDB 1.10.155 (base, textSnapshotGet)
                    class DisplayObjectContainer : public InteractiveObject
                    {
                    public:
                        void textSnapshotGet(SPtr<fl_text::TextSnapshot>& result);
                    };

                    void DisplayObjectContainer::textSnapshotGet(SPtr<fl_text::TextSnapshot>& result)
                    {
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        SPtr<fl_text::TextSnapshot> ts;

                        // build a fresh snapshot object and fill it from this container's sprite
                        SPtr<AS3::Object> snapshotClass = vm.GetClass("flash.text.TextSnapshot", vm.GetCurrentAppDomain());
                        vm.ConstructInstance(ts, snapshotClass);

                        Sprite* sprite = pDispObj->CharToSprite_Unsafe();
                        ts->ProcessSnapshot(sprite);
                        result = ts;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422640a0

// @f4 0x1422646c0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::transformGet   as3_obj_display_displayobject.cpp:773
namespace f4m_1422646d0 {
namespace Scaleform {
namespace GFx {
class DisplayObject;

namespace AS3 {
template <int Stat> class RefCountBaseGC {
    void* vtable;
    uintptr_t collectorAndGeneration;
    RefCountBaseGC* next;
    RefCountBaseGC* previous;
    mutable unsigned countFlags;
    void ReleaseInternal() const;

public:
    void AddRef_Unsafe() const
    {
        ++countFlags;
        countFlags &= 0x8fbfffff;
    }
    void Release() const
    {
        if (countFlags & 0x3fffff) {
            --countFlags;
            ReleaseInternal();
        }
    }
};

class ASVM;
class Value;

namespace InstanceTraits {
class Traits {
    unsigned char traitsState[0x80];

public:
    ASVM* pVM;
};
}

class Object : public RefCountBaseGC<328> {
protected:
    InstanceTraits::Traits* pTraits;
    unsigned char objectState[0x10];
};

template <class T> class SPtr {
    T* pObject;

    void Release()
    {
        if (pObject) {
            uintptr_t address = reinterpret_cast<uintptr_t>(pObject);
            if (address & 1)
                pObject = reinterpret_cast<T*>(address - 1);
            else
                pObject->Release();
        }
    }

public:
    SPtr() : pObject(nullptr) {}
    ~SPtr() { Release(); }
    T* operator->() const { return pObject; }
    SPtr& operator=(const SPtr& other)
    {
        if (&other != this) {
            if (other.pObject)
                other.pObject->AddRef_Unsafe();
            Release();
            pObject = other.pObject;
        }
        return *this;
    }
};

class ASVM {
    unsigned char builtinClasses[0x2e0];
    Object* TransformClass;

    bool _constructInstance(SPtr<Object>& result, Object* klass, unsigned argc, const Value* argv);

public:
    template <class T> bool ConstructTransform(SPtr<T>& result)
    {
        return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), TransformClass, 0, nullptr);
    }
};

namespace Instances {
namespace fl_geom {
class Transform : public Object {
public:
    GFx::DisplayObject* pDispObj;
};
}

namespace fl_display {
class DisplayObject : public Object {
    unsigned char eventDispatcherState[0x20];
    GFx::DisplayObject* pDispObj;

public:
    void transformGet(SPtr<fl_geom::Transform>& result);
};

// src: PC_PDB_2019 0x1422646d0
void DisplayObject::transformGet(SPtr<fl_geom::Transform>& result)
{
    ASVM* vm = pTraits->pVM;
    SPtr<fl_geom::Transform> transform;
    if (vm->ConstructTransform(transform))
        transform->pDispObj = pDispObj;
    result = transform;
}
}
}
}
}
}
}   // namespace f4m_1422646d0
