#include "f4_common.h"
#include <new>

// @f4 0x142400930
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_external::ExtensionContext,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>,Scaleform::GFx::A   as3_marshalling.h:2653
namespace f4m_142400940 {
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

            template <typename T0, typename T1>
            struct DefArgs2
            {
                DefArgs2(T0 a0, T1 a1) : _0(a0), _1(a1) {}

                ASString _0;
                ASString _1;
            };

            __forceinline void ReadArg(VM& vm, const Value& v, ASString& to)
            {
                if (v.IsNull())
                    to.SetNull();
                else
                    v.Convert2String(to);
            }

            template <typename R>
            struct UnboxArgV0
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result), r() {}
                ~UnboxArgV0();

                VM& vm;
                Value& Result;
                R r;
            };

            template <>
            struct UnboxArgV0<const Value>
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
                ~UnboxArgV1();

                ASString _0;
            };

            template <typename R, typename T0, typename T1>
            struct UnboxArgV2 : public UnboxArgV1<R, T0>
            {
                UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da);

                ASString _1;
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

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}

                T* pObject;
            };

            struct ThunkInfo;

            namespace Instances
            {
                namespace fl_events
                {
                    // stand-in for the dispatcher base
                    class EventDispatcher
                    {
                    public:
                        void* unk00;
                    };
                }

                namespace fl_external
                {
                    class ExtensionContext;
                }
            }

            // stand-in for the class object base
            class Class
            {
            public:
                void* unk00;
            };

            namespace Classes
            {
                namespace fl_external
                {
                    // stand-in for the second base
                    class ExtensionContextBase2
                    {
                    public:
                        void* unk00;
                    };

                    class ExtensionContext : public Class, public ExtensionContextBase2
                    {
                    };
                }
            }

            template <typename T, int N, typename R, typename A0, typename A1>
            struct ThunkFunc2
            {
                typedef void (T::*TMethod)(R&, A0, A1);

                static const TMethod& GetMethod();
                static void Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
            };

        }
    }
}

// ExtensionContext class method 0 (bound by the thunk table)
extern "C" const Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_external::ExtensionContext, 0, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>, const Scaleform::GFx::ASString&, const Scaleform::GFx::ASString&>::TMethod AS3_ThunkFunc2_Method;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <>
            inline const ThunkFunc2<Classes::fl_external::ExtensionContext, 0, SPtr<Instances::fl_external::ExtensionContext>, const ASString&, const ASString&>::TMethod& ThunkFunc2<Classes::fl_external::ExtensionContext, 0, SPtr<Instances::fl_external::ExtensionContext>, const ASString&, const ASString&>::GetMethod()
            {
                return AS3_ThunkFunc2_Method;
            }

            // src: PC_PDB_2019 0x142400940
            template <typename T, int N, typename R, typename A0, typename A1>
            void ThunkFunc2<T, N, R, A0, A1>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
            {
                T* obj = static_cast<T*>(_this.GetObject());
                StringManager& sm = vm.GetStringManager();
                DefArgs2<A0, A1> da(sm.CreateEmptyString(), sm.CreateEmptyString());
                UnboxArgV2<R, A0, A1> args(vm, result, argc, argv, da);
                if (!vm.IsException())
                    (obj->*GetMethod())(args.r, args._0, args._1);
            }

            template void ThunkFunc2<Classes::fl_external::ExtensionContext, 0, SPtr<Instances::fl_external::ExtensionContext>, const ASString&, const ASString&>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
        }
    }
}
}   // namespace f4m_142400940

// @f4 0x142400e40
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface,4,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &>::F   as3_marshalling.h:2653
namespace f4m_142400e50 {
struct ASStringNode_142400e50;
extern void GFx_ASStringNode_ReleaseNode(ASStringNode_142400e50* node);
struct CheckResult_142400e50 { bool result; };
struct Value_142400e50;
struct VM_142400e50;
struct ASString_142400e50;
extern CheckResult_142400e50* AS3_Value_Convert2String(const Value_142400e50* val, CheckResult_142400e50* cr, ASString_142400e50& out);
extern const Value_142400e50& AS3_Value_GetUndefined();
extern void AS3_Value_AddRefWeakRef(const Value_142400e50* v);
extern void AS3_Value_AddRefInternal(const Value_142400e50* v);
extern void AS3_Value_ReleaseWeakRef(Value_142400e50* val);
extern void AS3_Value_ReleaseInternal(Value_142400e50* val);

struct ASStringManager_142400e50;
struct ASStringNode_142400e50 {
    uint64_t unk00;
    ASStringManager_142400e50* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_142400e50 {
    uint8_t unk00[0x40];
    ASStringNode_142400e50 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_142400e50 nullNode;
};

struct ASString_142400e50 {
    ASStringNode_142400e50* pNode;

    __forceinline ASString_142400e50(ASStringNode_142400e50* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    __forceinline ASString_142400e50(ASStringNode_142400e50* n, int) : pNode(n) {
        ++pNode->refCount;
    }
    __forceinline ASString_142400e50(const ASString_142400e50& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_142400e50() {
        ASStringNode_142400e50* n = pNode;
        if (--n->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_142400e50* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_142400e50* old = pNode;
        if (--old->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(old);
        }
        pNode = nn;
    }
};

struct VU_142400e50 {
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
    __forceinline VU_142400e50() {}
};

struct Value_142400e50 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_142400e50 value;
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline Value_142400e50(const Value_142400e50& o)
        : flags(o.flags), bonus(o.bonus), value(o.value) {
        if ((int)(o.flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                AS3_Value_AddRefWeakRef(&o);
            } else {
                AS3_Value_AddRefInternal(&o);
            }
        }
    }
    __forceinline ~Value_142400e50() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                AS3_Value_ReleaseWeakRef(this);
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

struct StringMgrHolder_142400e50 {
    uint8_t unk00[0x208];
    ASStringManager_142400e50* stringMgr;
};
struct VM_142400e50 {
    uint8_t unk00[0x10];
    StringMgrHolder_142400e50* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};
struct DefArgs_142400e50 {
    ASString_142400e50 d1;
    Value_142400e50 d2;
    __forceinline DefArgs_142400e50(const ASString_142400e50& p1, const Value_142400e50& p2) : d1(p1), d2(p2) {}
};

struct BaseA_142400e50 { uint64_t a; };
struct BaseB_142400e50 { uint64_t b; };
struct Target_142400e50 : BaseA_142400e50, BaseB_142400e50 {};

typedef void (Target_142400e50::*MethodPtr_142400e50)(Value_142400e50&, const ASString_142400e50&, const Value_142400e50&);
extern MethodPtr_142400e50 AS3_ThunkFunc2_Method_2;

struct UnboxBase_142400e50 {
    VM_142400e50* vm;
    Value_142400e50* result;
    __forceinline UnboxBase_142400e50(VM_142400e50& v, Value_142400e50& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1_142400e50 : UnboxBase_142400e50 {
    ASString_142400e50 a1;

    __forceinline UnboxArgV1_142400e50(VM_142400e50& v, Value_142400e50& res, uint32_t argc, const Value_142400e50* argv, const DefArgs_142400e50& defs)
        : UnboxBase_142400e50(v, res), a1(defs.d1) {
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                a1.SetNull();
            } else {
                CheckResult_142400e50 cr;
                AS3_Value_Convert2String(&argv[0], &cr, a1);
            }
        }
    }
};
struct UnboxArgV2_142400e50 : UnboxArgV1_142400e50 {
    const Value_142400e50* a2;

    __forceinline UnboxArgV2_142400e50(VM_142400e50& v, Value_142400e50& res, uint32_t argc, const Value_142400e50* argv, const DefArgs_142400e50& defs)
        : UnboxArgV1_142400e50(v, res, argc, argv, defs), a2(argc > 1 ? &argv[1] : &defs.d2) {
    }
};

struct ThunkInfo_142400e50 {};

struct ThunkFunc2_142400e50 {
    static void Func(const ThunkInfo_142400e50& ti, VM_142400e50& vm, const Value_142400e50& _this, Value_142400e50& result, uint32_t argc, const Value_142400e50* argv);
};

// src: PC_PDB_2019 0x142400e50
void ThunkFunc2_142400e50::Func(const ThunkInfo_142400e50& ti, VM_142400e50& vm, const Value_142400e50& _this, Value_142400e50& result, uint32_t argc, const Value_142400e50* argv) {
    Target_142400e50* obj = (Target_142400e50*)_this.value.vptr.p1;
    StringMgrHolder_142400e50& sm = *vm.strHolder;
    DefArgs_142400e50 defs(ASString_142400e50(&sm.stringMgr->emptyNode, 0), Value_142400e50(AS3_Value_GetUndefined()));
    UnboxArgV2_142400e50 args(vm, result, argc, argv, defs);
    if (!vm.handleException) {
        (obj->*AS3_ThunkFunc2_Method_2)(*args.result, args.a1, *args.a2);
    }
}
}   // namespace f4m_142400e50

// @f4 0x142401c90
// Scaleform::GFx::AS3::InstanceTraits::fl_external::ExtensionContext::MakeObject   as3_obj_external_extensioncontext.cpp:217
namespace f4m_142401ca0 {
// fl_external_ExtensionContext_MakeObject: allocate an ExtensionContext, build it, and hand it to an AS3 value.

extern void* DAT_142f100e0;

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Object;

// A reference-counted AS3 object header.
class RefCounted {
public:
    uint8_t unk_00[0x18];
    int32_t refCount;  // 0x18
};

// The root table reached from the AS3 virtual machine.
class Global {
public:
    RefCounted* pObjects;  // 0x00
};

class VM {
public:
    uint8_t unk_00[0x10];
    Global* pGlobal;  // 0x10
};

class Traits {
public:
    void* Alloc() const;

    uint8_t unk_00[0x80];
    VM* pVM;  // 0x80
};

namespace InstanceTraits {

class Traits : public Scaleform::GFx::AS3::Traits {};

}  // namespace InstanceTraits

class Value {
public:
    void Pick(Object* object);
};

namespace Instances {
namespace fl_events {

class EventDispatcher {
protected:
    EventDispatcher(Scaleform::GFx::AS3::InstanceTraits::Traits& traits);
};

}  // namespace fl_events
}  // namespace Instances

namespace InstanceTraits {
namespace fl_external {

// The extension context of flash.external; its base is the AS3 EventDispatcher.
class ExtensionContext : public Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher {
public:
    void* vtable;                          // 0x00
    uint8_t unk_08[0x20];
    Scaleform::GFx::AS3::Traits* pTraits;  // 0x28
    uint8_t unk_30[0x28];
    Scaleform::GFx::AS3::RefCounted* pProto;  // 0x58
    Scaleform::GFx::AS3::RefCounted* pCtor;   // 0x60

    ExtensionContext(Scaleform::GFx::AS3::InstanceTraits::Traits& traits)
        : EventDispatcher(traits)
    {
        vtable = &DAT_142f100e0;
        Scaleform::GFx::AS3::RefCounted* proto = pTraits->pVM->pGlobal->pObjects;
        pProto = proto;
        proto->refCount++;
        Scaleform::GFx::AS3::RefCounted* ctor = pTraits->pVM->pGlobal->pObjects;
        pCtor = ctor;
        ctor->refCount++;
    }
};

}  // namespace fl_external
}  // namespace InstanceTraits
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

void fl_external_ExtensionContext_MakeObject(void* self,
                   Scaleform::GFx::AS3::Value* result,
                   Scaleform::GFx::AS3::InstanceTraits::Traits* traits)
{
    Scaleform::GFx::AS3::InstanceTraits::fl_external::ExtensionContext* context =
        new (traits->Alloc()) Scaleform::GFx::AS3::InstanceTraits::fl_external::ExtensionContext(*traits);
    result->Pick((Scaleform::GFx::AS3::Object*)context);
}
}   // namespace f4m_142401ca0

