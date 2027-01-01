#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include <stdint.h>
#include <stddef.h>

// @f4 0x14229c310
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,19,Scaleform::GFx::ASString,unsigned long,Scaleform::GFx::ASString const &>::Func   as3_marshalling.h:2653
namespace f4m_14229c320 {
struct ASStringNode_14229c320;
struct ASString_14229c320;
struct Value_14229c320;
struct CheckResult_14229c320 { bool result; };

extern void GFx_ASStringNode_ReleaseNode(ASStringNode_14229c320* node);
extern CheckResult_14229c320* AS3_Value_Convert2UInt32(const Value_14229c320* val, CheckResult_14229c320* cr, uint32_t& out);
extern CheckResult_14229c320* AS3_Value_Convert2String(const Value_14229c320* val, CheckResult_14229c320* cr, ASString_14229c320& out);
extern void AS3_Value_AssignUnsafe(Value_14229c320* val, const ASString_14229c320& s);

struct ASStringManager_14229c320;
struct ASStringNode_14229c320 {
    uint64_t unk00;
    ASStringManager_14229c320* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_14229c320 {
    uint8_t unk00[0x40];
    ASStringNode_14229c320 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_14229c320 nullNode;
};

struct ASString_14229c320 {
    ASStringNode_14229c320* pNode;

    __forceinline ASString_14229c320(ASStringNode_14229c320* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    __forceinline ASString_14229c320(ASStringNode_14229c320* n, int) : pNode(n) {
        ++pNode->refCount;
    }
    __forceinline ASString_14229c320(const ASString_14229c320& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_14229c320() {
        ASStringNode_14229c320* n = pNode;
        if (--n->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_14229c320* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_14229c320* old = pNode;
        if (--old->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(old);
        }
        pNode = nn;
    }
};

struct VU_14229c320 {
    union {
        void* p1;
        struct { void* a; void* b; } vptr;
    };
};

struct Value_14229c320 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_14229c320 value;
};

struct StringMgrHolder_14229c320 {
    uint8_t unk00[0x208];
    ASStringManager_14229c320* stringMgr;
};

struct VM_14229c320 {
    uint8_t unk00[0x10];
    StringMgrHolder_14229c320* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};

struct BaseA_14229c320 { uint64_t a; };
struct BaseB_14229c320 { uint64_t b; };
struct Target_14229c320 : BaseA_14229c320, BaseB_14229c320 {};

typedef void (Target_14229c320::*MethodPtr_14229c320)(ASString_14229c320&, uint32_t, const ASString_14229c320&);
extern MethodPtr_14229c320 AS3_ThunkFunc2_Method;

struct UnboxBase_14229c320 {
    VM_14229c320* vm;
    Value_14229c320* result;
    ASString_14229c320 r;

    __forceinline UnboxBase_14229c320(VM_14229c320& v, Value_14229c320& res)
        : vm(&v), result(&res), r(&vm->strHolder->stringMgr->emptyNode, 0) {}
    __forceinline ~UnboxBase_14229c320() {
        if (!vm->handleException) {
            AS3_Value_AssignUnsafe(result, r);
        }
    }
};

struct UnboxArgV1_14229c320 : UnboxBase_14229c320 {
    uint32_t a1;

    __forceinline UnboxArgV1_14229c320(VM_14229c320& v, Value_14229c320& res, uint32_t argc, const Value_14229c320* argv, uint32_t d1)
        : UnboxBase_14229c320(v, res), a1(d1) {
        if (argc > 0) {
            CheckResult_14229c320 cr;
            AS3_Value_Convert2UInt32(&argv[0], &cr, a1);
        }
    }
};

struct UnboxArgV2_14229c320 : UnboxArgV1_14229c320 {
    ASString_14229c320 a2;

    __forceinline UnboxArgV2_14229c320(VM_14229c320& v, Value_14229c320& res, uint32_t argc, const Value_14229c320* argv, uint32_t d1, const ASString_14229c320& d2)
        : UnboxArgV1_14229c320(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            uint32_t kind = argv[1].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[1].value.p1 == 0) {
                a2.SetNull();
            } else {
                CheckResult_14229c320 cr;
                AS3_Value_Convert2String(&argv[1], &cr, a2);
            }
        }
    }
};

struct ThunkInfo_14229c320 {};
struct ThunkFunc2_14229c320 {
    static void Func(const ThunkInfo_14229c320& ti, VM_14229c320& vm, const Value_14229c320& _this, Value_14229c320& result, uint32_t argc, const Value_14229c320* argv);
};

// src: PC_PDB_2019 0x14229c320
void ThunkFunc2_14229c320::Func(const ThunkInfo_14229c320& ti, VM_14229c320& vm, const Value_14229c320& _this, Value_14229c320& result, uint32_t argc, const Value_14229c320* argv) {
    Target_14229c320* obj = (Target_14229c320*)_this.value.p1;
    ASString_14229c320 def2(&vm.strHolder->stringMgr->emptyNode);
    UnboxArgV2_14229c320 args(vm, result, argc, argv, 0u, def2);
    if (!vm.handleException) {
        (obj->*AS3_ThunkFunc2_Method)(args.r, args.a1, args.a2);
    }
}
}   // namespace f4m_14229c320

// @f4 0x14229c920
// Scaleform::GFx::AS3::ClassTraits::fl_utils::Timer::MakeClassTraits   as3_obj_utils_timer.cpp:262
namespace f4m_14229c930 {
// Memory heap: allocation is the eleventh virtual function.
struct Heap_14229c930
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(size_t size, const void* info);
};

struct Machine_14229c930
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_14229c930* heap;
};

struct ClassTraits_14229c930;
struct InstanceTraits_14229c930;
struct Class_14229c930;

extern const char AS3_fl_utils_TimerCI;
extern const char DAT_142ee2960;
extern const char DAT_142ee28e0;

void fl_events_EventDispatcher_ctor(ClassTraits_14229c930* self, Machine_14229c930* machine, const void* classInfo);
void fl_events_EventDispatcher_ctor_2(InstanceTraits_14229c930* self, Machine_14229c930* machine, const void* classInfo);
void AS3_Class_ctor(Class_14229c930* self, ClassTraits_14229c930* classTraits);
void ClassTraits_Traits_SetInstanceTraits(ClassTraits_14229c930* self, InstanceTraits_14229c930* instanceTraits);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_14229c930
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_14229c930(Machine_14229c930* machine)
    {
        fl_events_EventDispatcher_ctor(this, machine, &AS3_fl_utils_TimerCI);
        vtable = &DAT_142ee2960;
    }

    static void* operator new(size_t size, Heap_14229c930* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14229c930*) {}
};

// Instance traits of this class.
struct InstanceTraits_14229c930
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_14229c930(Machine_14229c930* machine)
    {
        fl_events_EventDispatcher_ctor_2(this, machine, &AS3_fl_utils_TimerCI);
        vtable = &DAT_142ee28e0;
    }

    static void* operator new(size_t size, Heap_14229c930* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14229c930*) {}
};

// The class object itself, built by its out-of-line constructor.
struct Class_14229c930
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_14229c930(ClassTraits_14229c930* classTraits) { AS3_Class_ctor(this, classTraits); }

    static void* operator new(size_t size, Heap_14229c930* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14229c930*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_14229c930
{
    ClassTraits_14229c930* pointer;

    explicit TraitsPointer_14229c930(ClassTraits_14229c930* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_14229c930 fl_utils_Timer_MakeClassTraits(Machine_14229c930* machine)
{
    Heap_14229c930* heap = machine->heap;

    TraitsPointer_14229c930 classTraits(new (heap) ClassTraits_14229c930(machine));

    InstanceTraits_14229c930* instanceTraits = new (heap) InstanceTraits_14229c930(machine);
    ClassTraits_Traits_SetInstanceTraits(classTraits.pointer, instanceTraits);

    new (heap) Class_14229c930(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_14229c930

// @f4 0x14229d340
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_utils::ByteArray,2,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray>,Scaleform::GFx::ASString const &>::Fu   as3_marshalling.h:2636
namespace f4m_14229d350 {
struct ASStringNode_14229d350;
extern void GFx_ASStringNode_ReleaseNode(ASStringNode_14229d350* node);
struct CheckResult_14229d350 { bool result; };
struct Value_14229d350;
struct ASString_14229d350;
extern CheckResult_14229d350* AS3_Value_Convert2String(const Value_14229d350* val, CheckResult_14229d350* cr, ASString_14229d350& out);
extern void AS3_UnboxArgV1_dtor(void* unbox);

struct ASStringManager_14229d350;
struct ASStringNode_14229d350 {
    uint64_t unk00;
    ASStringManager_14229d350* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_14229d350 {
    uint8_t unk00[0x40];
    ASStringNode_14229d350 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_14229d350 nullNode;
};

struct ASString_14229d350 {
    ASStringNode_14229d350* pNode;

    __forceinline ASString_14229d350(ASStringNode_14229d350* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    __forceinline ASString_14229d350(const ASString_14229d350& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_14229d350() {
        ASStringNode_14229d350* n = pNode;
        if (--n->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_14229d350* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_14229d350* old = pNode;
        if (--old->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(old);
        }
        pNode = nn;
    }
};

struct RefObj_14229d350 {
    uint8_t unk00[0x20];
    uint32_t refCount;
};

struct SPtr_14229d350 {
    RefObj_14229d350* pObject;

    __forceinline SPtr_14229d350(RefObj_14229d350* p = 0) : pObject(p) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline SPtr_14229d350(const SPtr_14229d350& o) : pObject(o.pObject) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline ~SPtr_14229d350() {
        if (pObject && !(((uintptr_t)pObject) & 1u)) {
            RefObj_14229d350* p = pObject;
            uint32_t rc = p->refCount;
            if (rc & 0x3FFFFFu) {
                p->refCount = rc - 1;
                
            }
        }
    }
};

struct VU_14229d350 {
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
    
};

struct Value_14229d350 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_14229d350 value;

};

struct StringMgrHolder_14229d350 {
    uint8_t unk00[0x208];
    ASStringManager_14229d350* stringMgr;
};
struct VM_14229d350 {
    uint8_t unk00[0x10];
    struct StringMgrHolder_14229d350* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};

struct BaseA_14229d350 { uint64_t a; };
struct BaseB_14229d350 { uint64_t b; };
struct Target_14229d350 : BaseA_14229d350, BaseB_14229d350 {};

typedef void (Target_14229d350::*MethodPtr_14229d350)(SPtr_14229d350&, const ASString_14229d350&);
extern MethodPtr_14229d350 AS3_ThunkFunc1_Method_3;

struct UnboxBase_14229d350 {
    VM_14229d350* vm;
    Value_14229d350* result;
    void* r;

    __forceinline UnboxBase_14229d350(VM_14229d350& v, Value_14229d350& res)
        : vm(&v), result(&res), r(0) {}
};
struct UnboxArgV1_14229d350 : UnboxBase_14229d350 {
    ASStringNode_14229d350* a1Node;

    __forceinline UnboxArgV1_14229d350(VM_14229d350& v, Value_14229d350& res, uint32_t argc, const Value_14229d350* argv, const ASString_14229d350& d1)
        : UnboxBase_14229d350(v, res), a1Node(d1.pNode) {
        ++a1Node->refCount;
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                ASStringNode_14229d350* nn = &a1Node->pManager->nullNode;
                ++nn->refCount;
                ASStringNode_14229d350* old = a1Node;
                if (--old->refCount == 0) {
                    GFx_ASStringNode_ReleaseNode(old);
                }
                a1Node = nn;
            } else {
                CheckResult_14229d350 cr;
                AS3_Value_Convert2String(&argv[0], &cr, *(ASString_14229d350*)&a1Node);
            }
        }
    }
    __forceinline ~UnboxArgV1_14229d350() {
        AS3_UnboxArgV1_dtor(this);
    }
};

struct ThunkInfo_14229d350 {};

struct ThunkFunc1_14229d350 {
    static void Func(const ThunkInfo_14229d350& ti, VM_14229d350& vm, const Value_14229d350& _this, Value_14229d350& result, uint32_t argc, const Value_14229d350* argv);
};

// src: PC_PDB_2019 0x14229d350
void ThunkFunc1_14229d350::Func(const ThunkInfo_14229d350& ti, VM_14229d350& vm, const Value_14229d350& _this, Value_14229d350& result, uint32_t argc, const Value_14229d350* argv) {
    Target_14229d350* obj = (Target_14229d350*)_this.value.vptr.p1;
    ASString_14229d350 def1(&vm.strHolder->stringMgr->emptyNode);
    UnboxArgV1_14229d350 args(vm, result, argc, argv, def1);
    if (!vm.handleException) {
        (obj->*AS3_ThunkFunc1_Method_3)(*(SPtr_14229d350*)&args.r, *(const ASString_14229d350*)&args.a1Node);
    }
}
}   // namespace f4m_14229d350

// @f4 0x14229d550
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray,35,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &>::Func   as3_marshalling.h:2653
namespace f4m_14229d560 {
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

                ASString _0;
            };

            template <typename R, typename T0, typename T1>
            struct UnboxArgV2 : public UnboxArgV1<R, T0>
            {
                UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da);

                ASString _1;
            };

            // the AS3 argument unboxing (out of line at 0x1421c1f90)
            template <typename R, typename T0, typename T1>
            UnboxArgV2<R, T0, T1>::UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da)
                : UnboxArgV1<R, T0>(vm, result, argc, argv, da)
                , _1(da._1)
            {
                if (!vm.IsException() && argc > 1)
                    ReadArg(vm, argv[1], _1);
            }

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

                namespace fl_utils
                {
                    // stand-in for the second base (the data input/output interface)
                    class DataIOBase
                    {
                    public:
                        void* unk00;
                    };

                    class ByteArray : public fl_events::EventDispatcher, public DataIOBase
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

// ByteArray's method 35 (bound by the thunk table)
extern "C" const Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray, 35, const Scaleform::GFx::AS3::Value, const Scaleform::GFx::ASString&, const Scaleform::GFx::ASString&>::TMethod AS3_ThunkFunc2_Method_2;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <>
            inline const ThunkFunc2<Instances::fl_utils::ByteArray, 35, const Value, const ASString&, const ASString&>::TMethod& ThunkFunc2<Instances::fl_utils::ByteArray, 35, const Value, const ASString&, const ASString&>::GetMethod()
            {
                return AS3_ThunkFunc2_Method_2;
            }

            // src: PC_PDB_2019 0x14229d560
            template <typename T, int N, typename R, typename A0, typename A1>
            void ThunkFunc2<T, N, R, A0, A1>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
            {
                T* obj = static_cast<T*>(_this.GetObject());
                StringManager& sm = vm.GetStringManager();
                DefArgs2<A0, A1> da(sm.CreateEmptyString(), sm.CreateEmptyString());
                UnboxArgV2<R, A0, A1> args(vm, result, argc, argv, da);
                if (!vm.IsException())
                    (obj->*GetMethod())(args.Result, args._0, args._1);
            }

            template void ThunkFunc2<Instances::fl_utils::ByteArray, 35, const Value, const ASString&, const ASString&>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
        }
    }
}
}   // namespace f4m_14229d560

// @f4 0x14229f840
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray>,Scaleform::GFx::ASString const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::
namespace f4m_14229f850 {
// src: PC_PDB_2019 0x14229f850
// Scaleform AS3 UnboxArgV1<SPtr<ByteArray>, const ASString&>'s destructor: drops the unboxed string argument,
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
namespace fl_utils
{
class ByteArray : public Object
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
    void AS3_Value_AssignUnsafe_2(Object* apObject);   // stores the object into the value
};

template <class T>
inline void BoxArgV(Value& arResult, const SPtr<T>& arValue)
{
    Value& rResult = arResult;
    SPtr<Object> value(arValue);
    rResult.AS3_Value_AssignUnsafe_2(value.pObject);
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
UnboxArgV1<SPtr<Instances::fl_utils::ByteArray>, const ASString&>::~UnboxArgV1()
{
}
}
}
}
}   // namespace f4m_14229f850

// @f4 0x1422a0d70
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::DeleteProperty   as3_obj_utils_proxy.cpp:264
namespace f4m_1422a0d80 {
extern void AS3_Value_ReleaseWeakRef(void *), AS3_Value_ReleaseInternal(void *);
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
  bool Result;

public:
  CheckResult(bool b) : Result(b) {}
  operator bool() const { return Result; }
};
class Object;

class Value {
public:
  unsigned long Flags;
  void *Bonus;
  union {
    Object *object;
    void *words[2];
  } value;
  Value() : Flags(0), Bonus(0) {}

  bool Convert2Boolean() const;
  void Swap(Value &);
  ~Value() {
    if (static_cast<int>(Flags & 31) > 9) {
      if (static_cast<unsigned char>(Flags >> 9) & 1)
        AS3_Value_ReleaseWeakRef(this);
      else
        AS3_Value_ReleaseInternal(this);
    }
  }
};
extern Value AS3_Value_ctor(Object *);
class AbsoluteIndex {
public:
  __int64 index;
  AbsoluteIndex(long i) : index(i) {}
};
class VTable {
public:
  Value GetValue(AbsoluteIndex) const;
};
class VM {
public:
  char state[168];
  bool Exception;

private:
  void ExecuteInternalUnsafe(const Value &, const Value &, Value &, unsigned,
                             const Value *, bool);

public:
  void Execute(const Value &func, const Value &obj, Value &result,
               unsigned count, const Value *args) {
    Value temp;
    ExecuteInternalUnsafe(func, obj, temp, count, args, false);
    temp.Swap(result);
  }
};
class Traits {
public:
  char traitsData[128];
  VM *pVM;
  VTable &GetVT() const;
};
class Multiname;
class Object {
public:
  virtual ~Object();
  char objectData[32];
  Traits *pTraits;
  char slotData[16];
  CheckResult DeleteDynamicSlotValuePair(const Multiname &);
};
namespace Instances {
namespace fl_utils {
class Proxy : public Object {
public:
  long callPropertyInd, deletePropertyInd;

protected:
  long GetMethodInd(const char *) const;
  CheckResult MakeName(const Multiname &, Value &) const;

protected:
  virtual CheckResult DeleteProperty(const Multiname &);
};
// src: PC_PDB_2019 0x1422a0d80
CheckResult Proxy::DeleteProperty(const Multiname &prop_name) {
  bool success = true;
  if (!DeleteDynamicSlotValuePair(prop_name)) {
    VM &vm = *pTraits->pVM;
    if (deletePropertyInd < 0)
      deletePropertyInd = GetMethodInd("deleteProperty");
    Value funct = pTraits->GetVT().GetValue(deletePropertyInd), result, name;
    if (!MakeName(prop_name, name))
      return false;
    vm.Execute(funct, AS3_Value_ctor(this), result, 1, &name);
    if (vm.Exception)
      return false;
    success = result.Convert2Boolean();
  }
  return success;
}
} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422a0d80

// @f4 0x1422a10c0
// Scaleform::GFx::AS3::Instances::fl_utils::Timer::ExecuteEvent   as3_obj_utils_timer.cpp:168
namespace f4m_1422a10d0 {
namespace Scaleform {
namespace GFx {

class ASString { public: void* pNode; };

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

class VM;

namespace Instances {

namespace fl {
class Object;
}
}

template <class T>
class SPtr
{
public:
    ~SPtr() throw()
    {
        T* p = pObject;
        if (p)
        {
            if ((uintptr_t)p & 1)
                pObject = (T*)((uintptr_t)p - 1);
            else if (p->RefCount & 0x3FFFFF)
            {
                p->RefCount = p->RefCount - 1;
                p->ReleaseInternal();
            }
        }
    }
    SPtr& SetPtr(T* p) throw();
    T* pObject;
};

struct Builtins { char pad[0x288]; ASString timer; ASString timerComplete; };
class VM { public: char pad[0x2d0]; Builtins* pBuiltins; };
struct Traits { char pad[0x80]; VM* pVM; };

namespace Instances {

namespace fl {
class Object : public RefCountBaseGC<328>
{
public:
    char pad2[4];
    Traits* pTraits;
};
}

namespace fl_events {

class Event : public fl::Object { public: char pad3[0x50 - 0x30]; };

class TimerEvent : public Event
{
public:
    SPtr<fl::Object> Target;
};

class EventDispatcher : public fl::Object
{
public:
    char pad4[0x58 - 0x30];
protected:
    bool DispatchSingleEvent(Event* e, bool capture);
};

}

namespace fl_utils {

struct IntervalTimer { char pad[0x50]; int CurrentCount; };

class Timer : public fl_events::EventDispatcher
{
public:
    int RepeatCount;
    int CurrentCount;
    double Delay;
    IntervalTimer* pCoreTimer;
    void ExecuteEvent();
protected:
    SPtr<fl_events::TimerEvent> CreateTimerEventObject(const ASString& type);
};

// src: PC_PDB_2019 0x1422a10d0
void Timer::ExecuteEvent()
{
    CurrentCount = pCoreTimer->CurrentCount;
    VM* vm = pTraits->pVM;
    SPtr<fl_events::TimerEvent> efe = CreateTimerEventObject(vm->pBuiltins->timer);
    efe.pObject->Target.SetPtr(this);
    DispatchSingleEvent(efe.pObject, false);
    if (CurrentCount >= RepeatCount)
    {
        SPtr<fl_events::TimerEvent> efe2 = CreateTimerEventObject(vm->pBuiltins->timerComplete);
        efe2.pObject->Target.SetPtr(this);
        DispatchSingleEvent(efe2.pObject, false);
    }
}

}
}
}
}
}
}   // namespace f4m_1422a10d0

// @f4 0x1422a11b0
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::ExecutePropertyUnsafe   as3_obj_utils_proxy.cpp:300
namespace f4m_1422a11c0 {
namespace Scaleform {

typedef uint64_t UPInt;
typedef int64_t SPInt;

template <typename T>
class Pickable {
public:
    explicit Pickable(T* p) : pV(p) {}

    T* GetPtr() const { return pV; }
    T* operator->() const { return pV; }

private:
    T* pV;
};

namespace GFx {

struct ASStringNode {
    void ReleaseNode();

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    uint32_t RefCount;
    uint32_t Size;
    uint32_t HashFlags;
};

class ASString {
public:
    ~ASString() {
        pNode->Release();
    }

    ASStringNode* pNode;
};

namespace AS3 {

class VM;
class Traits;
class VTable;
class Object;
class Multiname;
class SlotInfo;
class Value;

namespace Instances {
namespace fl {
class Array;
}
namespace fl_utils {
class Proxy;
}
}



class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}

    operator bool() const { return Result; }

private:
    bool Result;
};

class AbsoluteIndex {
public:
    explicit AbsoluteIndex(SPInt ind) : Index(ind) {}

    SPInt Index;
};

extern "C" {
void AS3_Value_ctor(Value* self, Object* v);
void AS3_Value_PickUnsafe(Value* self, void* v);
}

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kThunk = 5,
        kThunkFunction = 6,
        kThunkClosure = 7,
        kVTableInd = 8,
        kVTableIndClosure = 9,
        kString = 10,
        kFunction = 11,
        kObject = 12,
        kClass = 13,
        kNamespace = 14,
        kMethodClosure = 15
    };

    union Extra {
        void* pWeakProxy;
    };

    union VU {
        void* VPtr;
        Object* VObj;
        ASStringNode* VStr;
        uint64_t Raw0;
    };

    Value() : Flags(kUndefined) {
        Bonus.pWeakProxy = NULL;
    }

    Value(Object* v) {
        AS3_Value_ctor(this, v);
    }

    ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                ReleaseInternal();
            }
        }
    }

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1Fu);
    }

    bool IsWeakRef() const {
        return (Flags & 0x200u) != 0;
    }

    bool IsNull() const {
        const KindType k = GetKind();
        return ((k >= kObject && k <= kMethodClosure) || k == kString) && value.VObj == NULL;
    }

    bool IsUndefined() const {
        return GetKind() == kUndefined;
    }

    bool IsNullOrUndefined() const {
        return IsUndefined() || IsNull();
    }

    template <typename T>
    void PickUnsafe(Pickable<T> v) {
        AS3_Value_PickUnsafe(this, v.GetPtr());
    }

    void Swap(Value& other);

private:
    void ReleaseWeakRef();
    void ReleaseInternal();

    unsigned long Flags;
    Extra Bonus;
    VU value;
    uint64_t AuxValue;
};

namespace Impl {

class SparseArray {
public:
    void Append(unsigned int argc, const Value* argv);
};

}  // namespace Impl

class SlotInfo {
public:
    CheckResult GetSlotValueUnsafe(Value& value, Object* obj) const;
};

class VTable {
public:
    Value GetValue(AbsoluteIndex ind) const;
};

class Traits {
public:
    VM& GetVM() const { return *pVM; }
    VTable& GetVT() const;

    uint64_t BaseField0;
    uint64_t BaseField1;
    uint64_t BaseField2;
    uint64_t BaseField3;
    uint64_t BaseField4;
    uint64_t BaseField5;
    uint64_t BaseField6;
    uint64_t BaseField7;
    uint64_t BaseField8;
    uint64_t BaseField9;
    uint64_t BaseField10;
    uint64_t BaseField11;
    uint64_t BaseField12;
    uint64_t BaseField13;
    uint64_t BaseField14;
    uint64_t BaseField15;
    VM* pVM;
};

class VM {
public:
    enum ErrorID {
        eCallOfNonFunctionError = 1006
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID ID;
        ASString Message;
    };

    bool IsException() const { return HandleException; }

    void ThrowUninitializedError(const Error& e);
    Pickable<Instances::fl::Array> MakeArray() const;

private:
    friend class Instances::fl_utils::Proxy;

    void ExecuteInternalUnsafe(
        const Value& funct,
        const Value& _this,
        Value& result,
        unsigned int argc,
        const Value* argv,
        bool discard_result);

    uint64_t VMField0;
    uint64_t VMField1;
    uint64_t VMField2;
    uint64_t VMField3;
    uint64_t VMField4;
    uint64_t VMField5;
    uint64_t VMField6;
    uint64_t VMField7;
    uint64_t VMField8;
    uint64_t VMField9;
    uint64_t VMField10;
    uint64_t VMField11;
    uint64_t VMField12;
    uint64_t VMField13;
    uint64_t VMField14;
    uint64_t VMField15;
    uint64_t VMField16;
    uint64_t VMField17;
    uint64_t VMField18;
    uint64_t VMField19;
    uint64_t VMField20;
    bool HandleException;
};

const SlotInfo* FindFixedSlot(
    VM& vm,
    const Traits& t,
    const Multiname& mn,
    UPInt& index,
    Object* obj);

class GASRefCountBase {
public:
    virtual ~GASRefCountBase();

    uint64_t RefCountAndFlags;
    void* pRCC;
    uint64_t AllocNode;
    uint64_t AllocNode2;
};

class Object : public GASRefCountBase {
public:
    Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return GetTraits().GetVM(); }

    Traits* pTraits;
    uint64_t DynAttrs0;
    uint64_t DynAttrs1;
};

namespace Instances {

namespace fl {

class Object : public AS3::Object {
public:
};

class Array : public fl::Object {
public:
    void Append(unsigned int argc, const Value* argv) {
        SA.Append(argc, argv);
    }

    Impl::SparseArray SA;
};

}  // namespace fl

namespace fl_utils {

class Proxy : public Instances::fl::Object {
protected:
    virtual CheckResult ExecutePropertyUnsafe(
        const Multiname& prop_name,
        Value& result,
        unsigned int argc,
        const Value* argv);

    long GetMethodInd(const char* name) const;
    CheckResult MakeName(const Multiname& prop_name, Value& value) const;

    long callPropertyInd;
    long deletePropertyInd;
    long getDescendantsInd;
    long getPropertyInd;
    long hasPropertyInd;
    long isAttributeInd;
    long nextNameInd;
    long nextNameIndexInd;
    long nextValueInd;
    long setPropertyInd;
};

}  // namespace fl_utils
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x1422a11c0
Scaleform::GFx::AS3::CheckResult
Scaleform::GFx::AS3::Instances::fl_utils::Proxy::ExecutePropertyUnsafe(
    const Multiname& prop_name,
    Value& result,
    unsigned int argc,
    const Value* argv) {
    VM& vm = GetVM();
    Value _this(this);
    UPInt index;

    const SlotInfo* si = FindFixedSlot(GetVM(), GetTraits(), prop_name, index, this);
    if (si != NULL) {
        Value funct;
        if (si->GetSlotValueUnsafe(funct, this)) {
            if (funct.IsNullOrUndefined()) {
                vm.ThrowUninitializedError(VM::Error(VM::eCallOfNonFunctionError, vm));
            } else {
                vm.ExecuteInternalUnsafe(funct, _this, result, argc, argv, false);
            }
        }
    } else {
        if (callPropertyInd < 0) {
            callPropertyInd = GetMethodInd("callProperty");
        }

        const Value funct = GetTraits().GetVT().GetValue(AbsoluteIndex(callPropertyInd));
        Pickable<Instances::fl::Array> array = vm.MakeArray();
        array->Append(argc, argv);

        Value args[2];
        args[1].PickUnsafe(array);

        if (!MakeName(prop_name, args[0])) {
            return false;
        }

        Value tmp;
        vm.ExecuteInternalUnsafe(funct, _this, tmp, 2, args, false);
        tmp.Swap(result);
    }

    return !vm.IsException();
}
}   // namespace f4m_1422a11c0

// @f4 0x1422a1670
// Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::FindKey   as3_obj_utils_dictionary.cpp:165
namespace f4m_1422a1680 {
namespace Scaleform {
namespace GFx {
struct ASStringNode;
namespace AS3 {
class CheckResult {
public:
  bool Result;
  CheckResult(const CheckResult &other) : Result(other.Result) {}
  operator bool() const { return Result; }
};
CheckResult GetStrNumber(ASStringNode *, double &);
class Value {
public:
  unsigned long Flags;
  void *Bonus;
  union {
    double number;
    ASStringNode *string;
    void *object;
  } V;
  void *extra;
  enum Kind { kInt = 2, kUInt = 3, kNumber = 4, kString = 10 };
  int kind() const { return Flags & 31; }
  Value(double value) : Flags(kNumber), Bonus(0) { V.number = value; }

private:
  void ReleaseWeakRef();

public:
  ~Value();
  CheckResult Convert2Number(double &) const;
  struct HashFunctor {
    size_t operator()(const Value &) const;
  };
};
extern void AS3_Value_ReleaseInternal(Value *);
inline Value::~Value() {
  const unsigned long flags = Flags;
  if (static_cast<int>(flags & 31) > 9) {
    if (static_cast<unsigned char>(flags >> 9) & 1)
      ReleaseWeakRef();
    else
      AS3_Value_ReleaseInternal(this);
  }
}
extern size_t Value_HashFunctor_op_call(const void *, const Value &);
inline size_t Value::HashFunctor::operator()(const Value &v) const {
  return Value_HashFunctor_op_call(this, v);
}
bool StrictEqual(const Value &, const Value &);
class Multiname {
public:
  unsigned long Kind;
  void *Obj;
  Value Name;
};
} // namespace AS3
} // namespace GFx
template <class K, class V, class H> struct HashNode {
  K First;
  V Second;
  struct NodeHashF {};
  struct NodeAltHashF {};
};
template <class T, int Id> struct AllocatorLH {};
template <class C, class H> class HashsetCachedNodeEntry {
public:
  __int64 NextInChain;
  size_t HashValue;
  C Data;
};
template <class C, class H, class A, class Alloc, class Entry>
class HashSetBase {
  struct Table {
    size_t EntryCount, SizeMask;
    Entry entries[1];
  };
  Table *pTable;

public:
  struct Iterator {
    const HashSetBase *pTable;
    __int64 Index;
    Iterator() : pTable(0), Index(0) {}
    Iterator(const HashSetBase *table, __int64 i) : pTable(table), Index(i) {}
  };
  typedef GFx::AS3::Value Value;

private:
  template <class K> __int64 findIndexCore(const K &key, size_t hash) const {
    __int64 index = hash;
    const Entry *e = &pTable->entries[index];
    if (e->NextInChain == -2 || e->HashValue != hash)
      return -1;
    for (;;) {
      if (e->HashValue == hash && GFx::AS3::StrictEqual(e->Data.First, key))
        return index;
      index = e->NextInChain;
      if (index == -1)
        return -1;
      e = &pTable->entries[index];
    }
  }

public:
  Iterator Find(const Value &key) const {
    if (pTable) {
      size_t hash = Value::HashFunctor()(key) & pTable->SizeMask;
      __int64 index = findIndexCore(key, hash);
      if (index >= 0)
        return Iterator(this, index);
    }
    return Iterator();
  }
};
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_utils {
typedef HashNode<Value, Value, Value::HashFunctor> Node;
typedef HashSetBase<Node, Node::NodeHashF, Node::NodeAltHashF,
                    AllocatorLH<Value, 2>,
                    HashsetCachedNodeEntry<Node, Node::NodeHashF>>
    ValueHash;
class Dictionary {
  char objectState[64];
  bool WeakKeys;
  ValueHash ValueH;

protected:
  ValueHash::Iterator FindKey(const Multiname &) const;
};
// src: PC_PDB_2019 0x1422a1680
ValueHash::Iterator Dictionary::FindKey(const Multiname &prop_name) const {
  ValueHash::Iterator result;
  const Value &name = prop_name.Name;
  double num;
  switch (name.kind()) {
  case Value::kInt:
  case Value::kUInt:
    if (name.Convert2Number(num)) {
      result = ValueH.Find(Value(num));
    }
    break;
  case Value::kString:
    if (GetStrNumber(name.V.string, num)) {
      result = ValueH.Find(Value(num));
      break;
    }
  default:
    result = ValueH.Find(name);
  }
  return result;
}
} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422a1680

// @f4 0x1422a35f0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::GetProperty   as3_obj_utils_bytearray.cpp:1009
namespace f4m_1422a3600 {
// src: PC_PDB_2019 0x1422a3600 (declaration types; members are read and written at byte offsets)
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::GetProperty(const Multiname& prop_name, Value& value) (symbols file)

struct Multiname1422a3600;

// Scaleform::GFx::AS3::CheckResult
class CheckResult1422a3600
{
public:
    CheckResult1422a3600(bool result) : Result(result) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

// Scaleform::GFx::AS3::Value
struct Value1422a3600
{
    uint8_t pad00[0x20];

    // Value::SetUInt32
    void AS3_Value_SetUInt32(uint32_t v);
};

// Scaleform::GFx::AS3::GetArrayInd
CheckResult1422a3600 GFx_AS3_GetArrayInd(const Multiname1422a3600& prop_name, uint32_t& ind);

class VM1422a3600;

// Scaleform::GFx::AS3::VM::Error
class Error1422a3600
{
public:
    Error1422a3600(int id, VM1422a3600& vm);
    ~Error1422a3600();

    int ID;
    void* Message;
};

// Scaleform::GFx::AS3::VM
class VM1422a3600
{
public:
    enum { eParamRangeError = 1508 };

    // VM::ThrowRangeError
    void AS3_VM_ThrowArgumentError(const Error1422a3600& e);
};

struct Traits1422a3600
{
    uint8_t pad00[0x80];
    VM1422a3600* pVM;
    VM1422a3600& GetVM() const { return *pVM; }
};

// Scaleform::GFx::AS3::Instances::fl::Object
class Object1422a3600
{
public:
    Traits1422a3600& GetTraits() const { return *pTraits; }
    VM1422a3600& GetVM() const { return GetTraits().GetVM(); }

    // Object::GetProperty
    CheckResult1422a3600 AS3_Object_GetProperty(const Multiname1422a3600& prop_name, Value1422a3600& value);

    uint8_t pad00[0x28];
    Traits1422a3600* pTraits;
    uint8_t pad30[0x18];
};

// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray
class ByteArray1422a3600 : public Object1422a3600
{
public:
    CheckResult1422a3600 fl_utils_ByteArray_GetProperty(const Multiname1422a3600& prop_name, Value1422a3600& value);

    uint32_t GetLength() const { return Length; }

    uint8_t Get(uint32_t ind) const
    {
        if (ind < GetLength())
            return Data[ind];
        VM1422a3600& vm = GetVM();
        vm.AS3_VM_ThrowArgumentError(Error1422a3600(VM1422a3600::eParamRangeError, vm));
        return 0;
    }

    uint32_t Length;        // 0x48
    uint8_t* Data;          // 0x50
};

CheckResult1422a3600 ByteArray1422a3600::fl_utils_ByteArray_GetProperty(const Multiname1422a3600& prop_name, Value1422a3600& value)
{
    uint32_t ind;
    if (GFx_AS3_GetArrayInd(prop_name, ind))
    {
        if (ind < GetLength())
        {
            value.AS3_Value_SetUInt32(Get(ind));
            return true;
        }
        return false;
    }
    return Object1422a3600::AS3_Object_GetProperty(prop_name, value);
}
}   // namespace f4m_1422a3600

// @f4 0x1422a3770
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::GetProperty   as3_obj_utils_proxy.cpp:227
namespace f4m_1422a3780 {
namespace Scaleform {

typedef uint64_t UPInt;
typedef int64_t SPInt;

namespace GFx {

struct ASStringNode;

namespace AS3 {

class VM;
class Traits;
class VTable;
class Object;
class Multiname;
class SlotInfo;
class Value;

namespace Instances {
namespace fl_utils {
class Proxy;
}
}

class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}

    operator bool() const { return Result; }

private:
    bool Result;
};

class AbsoluteIndex {
public:
    explicit AbsoluteIndex(SPInt ind) : Index(ind) {}

    SPInt Index;
};

extern "C" {
Value* AS3_Value_ctor(Value* self, Object* v);
}

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kThunk = 5,
        kThunkFunction = 6,
        kThunkClosure = 7,
        kVTableInd = 8,
        kVTableIndClosure = 9,
        kString = 10,
        kFunction = 11,
        kObject = 12,
        kClass = 13,
        kNamespace = 14,
        kMethodClosure = 15
    };

    union Extra {
        void* pWeakProxy;
    };

    union VU {
        void* VPtr;
        Object* VObj;
        ASStringNode* VStr;
        uint64_t Raw0;
    };

    enum NoInitTag { kNoInit };

    Value() : Flags(kUndefined) {
        Bonus.pWeakProxy = NULL;
    }

    explicit Value(NoInitTag) {}

    ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                ReleaseInternal();
            }
        }
    }

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1Fu);
    }

    bool IsWeakRef() const {
        return (Flags & 0x200u) != 0;
    }

    void Swap(Value& other);

private:
    void ReleaseWeakRef();
    void ReleaseInternal();

    unsigned long Flags;
    Extra Bonus;
    VU value;
    uint64_t AuxValue;
};

class SlotInfo {
public:
    CheckResult GetSlotValueUnsafe(Value& value, Object* obj) const;
};

class VTable {
public:
    Value GetValue(AbsoluteIndex ind) const;
};

class Traits {
public:
    VM& GetVM() const { return *pVM; }
    VTable& GetVT() const;

    uint64_t BaseField0;
    uint64_t BaseField1;
    uint64_t BaseField2;
    uint64_t BaseField3;
    uint64_t BaseField4;
    uint64_t BaseField5;
    uint64_t BaseField6;
    uint64_t BaseField7;
    uint64_t BaseField8;
    uint64_t BaseField9;
    uint64_t BaseField10;
    uint64_t BaseField11;
    uint64_t BaseField12;
    uint64_t BaseField13;
    uint64_t BaseField14;
    uint64_t BaseField15;
    VM* pVM;
};

class VM {
public:
    bool IsException() const { return HandleException; }

private:
    friend class Instances::fl_utils::Proxy;

    void ExecuteInternalUnsafe(
        const Value& funct,
        const Value& _this,
        Value& result,
        unsigned int argc,
        const Value* argv,
        bool discard_result);

    uint64_t VMField0;
    uint64_t VMField1;
    uint64_t VMField2;
    uint64_t VMField3;
    uint64_t VMField4;
    uint64_t VMField5;
    uint64_t VMField6;
    uint64_t VMField7;
    uint64_t VMField8;
    uint64_t VMField9;
    uint64_t VMField10;
    uint64_t VMField11;
    uint64_t VMField12;
    uint64_t VMField13;
    uint64_t VMField14;
    uint64_t VMField15;
    uint64_t VMField16;
    uint64_t VMField17;
    uint64_t VMField18;
    uint64_t VMField19;
    uint64_t VMField20;
    bool HandleException;
};

const SlotInfo* FindFixedSlot(
    VM& vm,
    const Traits& t,
    const Multiname& mn,
    UPInt& index,
    Object* obj);

class GASRefCountBase {
public:
    virtual ~GASRefCountBase();

    uint64_t RefCountAndFlags;
    void* pRCC;
    uint64_t AllocNode;
    uint64_t AllocNode2;
};

class Object : public GASRefCountBase {
public:
    Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return GetTraits().GetVM(); }

    Traits* pTraits;
    uint64_t DynAttrs0;
    uint64_t DynAttrs1;
};

namespace Instances {

namespace fl {

class Object : public AS3::Object {
public:
};

}  // namespace fl

namespace fl_utils {

class Proxy : public Instances::fl::Object {
protected:
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);

    long GetMethodInd(const char* name) const;
    CheckResult MakeName(const Multiname& prop_name, Value& value) const;

    long callPropertyInd;
    long deletePropertyInd;
    long getDescendantsInd;
    long getPropertyInd;
    long hasPropertyInd;
    long isAttributeInd;
    long nextNameInd;
    long nextNameIndexInd;
    long nextValueInd;
    long setPropertyInd;
};

}  // namespace fl_utils
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x1422a3780
Scaleform::GFx::AS3::CheckResult
Scaleform::GFx::AS3::Instances::fl_utils::Proxy::GetProperty(
    const Multiname& prop_name,
    Value& value) {
    VM& vm = GetVM();
    UPInt index;
    const SlotInfo* si = FindFixedSlot(vm, GetTraits(), prop_name, index, this);
    if (si != NULL) {
        Value v;
        if (si->GetSlotValueUnsafe(v, this)) {
            v.Swap(value);
            return true;
        }
    }

    if (getPropertyInd < 0) {
        getPropertyInd = GetMethodInd("getProperty");
    }

    Value funct = GetTraits().GetVT().GetValue(AbsoluteIndex(getPropertyInd));
    Value name;
    if (!MakeName(prop_name, name)) {
        return false;
    }

    {
        Value _this(Value::kNoInit);
        Value* pThis = AS3_Value_ctor(&_this, this);
        Value result;
        vm.ExecuteInternalUnsafe(funct, *pThis, result, 1, &name, false);
        result.Swap(value);
    }

    return !vm.IsException();
}
}   // namespace f4m_1422a3780

// @f4 0x1422a3d30
// Scaleform::GFx::AS3::InstanceTraits::fl_utils::ByteArray::MakeInstance   as3_obj_utils_bytearray.h:523
namespace f4m_1422a3d40 {
// src: PC_PDB_2019 0x1422a3d40
// Allocates and constructs an AS3 ByteArray instance from its InstanceTraits.

extern void* DAT_142ee1ef0;

struct ByteArrayClassObj
{
    uint8_t pad00[0x50];
    uint32_t DefaultEncoding;
};

extern ByteArrayClassObj* AS3_Traits_GetConstructor(const void* pTraits);

namespace Scaleform
{
    template <typename T>
    class Pickable
    {
    public:
        T* pV;
        explicit Pickable(T* p) : pV(p) {}
    };

    namespace GFx
    {
        namespace AS3
        {
            class Traits
            {
            public:
                void* Alloc() const;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };

                namespace fl_utils
                {
                    class ByteArray;
                }
            }

            namespace Instances
            {
                namespace fl
                {
                    class Object
                    {
                        friend class Scaleform::GFx::AS3::InstanceTraits::fl_utils::ByteArray;
                    protected:
                        void* vtable;
                        uint8_t pad08[0x38];
                        Object(InstanceTraits::Traits& t);
                    };
                }

                namespace fl_utils
                {
                    struct ByteArrayData
                    {
                        uint8_t* Data;
                        size_t Size;
                        size_t Capacity;
                        void Init() { Data = 0; Size = 0; Capacity = 0; }
                    };

                    class ByteArray : public fl::Object
                    {
                    public:
                        uint32_t Encoding : 3;
                        uint32_t Cached : 1;
                        uint32_t Flag4 : 1;
                        uint32_t Position;
                        uint32_t Length;
                        uint32_t pad4c;
                        ByteArrayData Arr;
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_utils
                {
                    class ByteArray : public Traits
                    {
                    public:
                        static Pickable<Instances::fl_utils::ByteArray> MakeInstance(ByteArray& t);
                    };
                }
            }
        }
    }
}

Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray>
Scaleform::GFx::AS3::InstanceTraits::fl_utils::ByteArray::MakeInstance(ByteArray& t)
{
    Instances::fl_utils::ByteArray* ba = static_cast<Instances::fl_utils::ByteArray*>(t.Alloc());
    if (ba)
    {
        new (ba) Instances::fl::Object(t);
        ba->vtable = &DAT_142ee1ef0;
        ba->Encoding = AS3_Traits_GetConstructor(&t)->DefaultEncoding;
        ba->Cached = 0;
        ba->Flag4 = 0;
        ba->Position = 0;
        ba->Length = 0;
        ba->Arr.Init();
        return Pickable<Instances::fl_utils::ByteArray>(ba);
    }
    return Pickable<Instances::fl_utils::ByteArray>(0);
}
}   // namespace f4m_1422a3d40

// @f4 0x1422a3ef0
// Scaleform::GFx::AS3::InstanceTraits::fl_utils::Timer::MakeInstance   as3_obj_utils_timer.h:196
namespace f4m_1422a3f00 {
// src: PC_PDB_2019 0x1422a3f00

extern const void* DAT_142ee2840;   // Instances::fl_utils::Timer vtable

namespace Scaleform {

template<class T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}

    T* pV;
};

namespace GFx { namespace AS3 {

class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits {

class Traits : public AS3::Traits
{
};

namespace fl_events {
class EventDispatcher : public InstanceTraits::Traits
{
};
}

namespace fl_utils {
class Timer;
}

}

namespace Instances {

namespace fl_events {

class EventDispatcher
{
public:
    const void* vtable;
    uint64_t unk08[0x0a];

protected:
    EventDispatcher(InstanceTraits::Traits& t);
};

}

namespace fl_utils {

class Timer : public fl_events::EventDispatcher
{
public:
    Timer(InstanceTraits::Traits& t)
        : fl_events::EventDispatcher(t)
    {
        vtable = &DAT_142ee2840;
        pIntervalTimer = 0;
        DelayTime = 0;
        RepeatCount = 0;
    }

    void* pIntervalTimer;   // +0x58
    uint64_t DelayTime;     // +0x60
    uint64_t RepeatCount;   // +0x68
};

}

}

namespace InstanceTraits { namespace fl_utils {

class Timer : public fl_events::EventDispatcher
{
public:
    static Pickable<Instances::fl_utils::Timer> MakeInstance(Timer& t);
};

Pickable<Instances::fl_utils::Timer> Timer::MakeInstance(Timer& t)
{
    return Pickable<Instances::fl_utils::Timer>(new (t.Alloc()) Instances::fl_utils::Timer(t));
}

} }

} } }
}   // namespace f4m_1422a3f00

// @f4 0x1422a3f70
// Scaleform::GFx::AS3::Instances::fl_utils::Proxy::MakeName   as3_obj_utils_proxy.cpp:161
namespace f4m_1422a3f80 {
// src: PC_PDB_2019 0x1422a3f80 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, constructor, GetPtr)
    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* object) : pV(object) {}

        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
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

            uint8_t unknown000[0x18];
            unsigned long RefCount;
            uint8_t unknown01c[0x8];
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base)
        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, constructor, destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (member, GetEmptyStringNode)
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

            uint8_t unknown000[0x40];
            ASStringNode EmptyStringNode;
        };

        // src: PDB 1.10.155 (members, CreateEmptyString)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            namespace Abc
            {
                // src: PDB 1.10.155 (enum values)
                enum MultinameKind
                {
                    MN_QName = 0
                };

                // src: PDB 1.10.155 (enum values)
                enum MultinameKindBits
                {
                    MN_NS_Mask = 3,
                    MN_NS_Qualified = 0,
                    MN_NS_Runtime = 1
                };
            }

            // src: PDB 1.10.155 (member, constructor, destructor, conversion)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }

                bool Result;
            };

            class Object;

            // src: PDB 1.10.155 (Convert2String, Assign, Pick, operator=, layout)
            class Value
            {
            public:
                CheckResult Convert2String(ASString& result) const;

                void Assign(const Value& other);
                void Pick(Object* object);

                template <class T>
                void Pick(Pickable<T> object)
                {
                    Pick(object.GetPtr());
                }

                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                template <class T>
                Value& operator=(Pickable<T> object)
                {
                    Pick(object);
                    return *this;
                }

                uint8_t unknown000[0x20];
            };

            class VM;

            // src: PDB 1.10.155 (member, GetVM, Alloc)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }
                void* Alloc() const;

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (base)
                class Traits : public AS3::Traits
                {
                };
            }

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator*)
            template <class T>
            class SPtr
            {
            public:
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (base, member, GetInstanceTraits)
                class Traits : public AS3::Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    uint8_t unknown088[0x40];
                    SPtr<InstanceTraits::Traits> ITraits;
                };

                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class QName : public ClassTraits::Traits
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (members, GetStringManager, GetClassTraitsQName, IsException)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                const ClassTraits::fl::QName& GetClassTraitsQName() const { return *TraitsQName; }
                bool IsException() const { return HandleException; }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
                uint8_t unknown018[0x90];
                bool HandleException;
                uint8_t unknown0a9[0x177];
                SPtr<ClassTraits::fl::QName> TraitsQName;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM, GetStringManager)
            class Object
            {
            public:
                AS3::Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

                uint8_t unknown000[0x28];
                SPtr<AS3::Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            namespace InstanceTraits
            {
                namespace fl
                {
                    class QName;
                }
            }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class Object : public AS3::Object
                    {
                    };

                    class Namespace;

                    // src: PDB 1.10.155 (base, constructor)
                    class QName : public Instances::fl::Object
                    {
                        friend class InstanceTraits::fl::QName;

                    protected:
                        QName(InstanceTraits::Traits& traits, const ASString& localName, Namespace* space);
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base, MakeInstance)
                    class QName : public InstanceTraits::Traits
                    {
                    public:
                        Pickable<Instances::fl::QName> MakeInstance(InstanceTraits::Traits& traits, const ASString& localName,
                                                                    Instances::fl::Namespace* space)
                        {
                            return Pickable<Instances::fl::QName>(new (traits.Alloc()) Instances::fl::QName(traits, localName, space));
                        }
                    };
                }
            }

            // src: PDB 1.10.155 (members, kind tests, GetName, GetNamespace)
            class Multiname
            {
            public:
                Abc::MultinameKind GetKind() const { return Kind; }
                Abc::MultinameKindBits getNamespaceBits() const
                {
                    return static_cast<Abc::MultinameKindBits>(static_cast<unsigned int>(Kind) &
                                                               static_cast<unsigned int>(Abc::MN_NS_Mask));
                }
                bool IsQName() const
                {
                    const Abc::MultinameKindBits bits = getNamespaceBits();
                    return bits == Abc::MN_NS_Qualified || bits == Abc::MN_NS_Runtime;
                }

                const Value& GetName() const { return Name; }
                Instances::fl::Namespace& AS3_Multiname_GetNamespace() const;   // Multiname::GetNamespace (src: PDB 1.10.155)

                Abc::MultinameKind Kind;
                uint8_t unknown004[0xc];
                Value Name;
            };

            namespace Instances
            {
                namespace fl_utils
                {
                    // src: PDB 1.10.155 (base, members, MakeName)
                    class Proxy : public Instances::fl::Object
                    {
                    protected:
                        CheckResult MakeName(const Multiname& prop_name, Value& name) const;

                    public:
                        long callPropertyInd;
                        long deletePropertyInd;
                        long getDescendantsInd;
                        long getPropertyInd;
                        long hasPropertyInd;
                        long isAttributeInd;
                        long nextNameInd;
                        long nextNameIndexInd;
                        long nextValueInd;
                        long setPropertyInd;
                    };

                    CheckResult Proxy::MakeName(const Multiname& prop_name, Value& name) const
                    {
                        VM& machine = GetVM();

                        if (prop_name.IsQName())
                        {
                            // a qualified name becomes a new QName object built from its string form
                            StringManager& strings = GetStringManager();
                            const Value& nameValue = prop_name.GetName();
                            ASString str_name = strings.CreateEmptyString();

                            if (!nameValue.Convert2String(str_name))
                            {
                                return false;
                            }

                            InstanceTraits::fl::QName& qnameTraits =
                                static_cast<InstanceTraits::fl::QName&>(machine.GetClassTraitsQName().GetInstanceTraits());
                            name = qnameTraits.MakeInstance(qnameTraits, str_name, &prop_name.AS3_Multiname_GetNamespace());
                        }
                        else
                        {
                            // any other kind of name is handed over as it is
                            name = prop_name.GetName();
                        }

                        return !machine.IsException();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422a3f80

// @f4 0x1422a43f0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::ReadUTFBytes   as3_obj_utils_bytearray.cpp:938
namespace f4m_1422a4400 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }   // 0x1420c65c0 where not inlined

    const char*      pData;      // guessed names: Scaleform ASStringNode
    class ASStringManager* pManager;
    ASStringNode*    pLower;
    int              RefCount;   // at 0x18
};

class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* pstr, unsigned __int64 length);
    ASStringNode* CreateStringNode(const wchar_t* pwstr, __int64 length);
};

class ASConstString
{
public:
    explicit ASConstString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ~ASConstString() { pNode->Release(); }

    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode) : ASConstString(pnode) {}

    // 0x142071a30 where not inlined.
    void operator=(const ASString& src)
    {
        ASStringNode* pnode = src.pNode;
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }
};

namespace AS3 {

class CheckResult
{
public:
    bool Result;
};

// Guessed: the AS3 string manager holds the built-in string nodes, then the GFx string manager.
class StringManager
{
public:
    ASStringManager& GetStringManager() const { return *pStringManager; }

    ASStringNode*    Builtins[65];
    ASStringManager* pStringManager;   // at 0x208
};

// Reduced layouts: only the fields this function reads.
class VM
{
public:
    StringManager& GetStringManager() const { return *pStringManagerRef; }

    unsigned __int64 uiUnknown00;   // meaning unknown
    unsigned __int64 uiUnknown08;   // meaning unknown
    StringManager*   pStringManagerRef;   // guessed name, at 0x10
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    unsigned __int64 uiUnknown00;   // meaning unknown
    unsigned __int64 uiUnknown08;
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    unsigned __int64 uiUnknown28;
    unsigned __int64 uiUnknown30;
    unsigned __int64 uiUnknown38;
    unsigned __int64 uiUnknown40;
    unsigned __int64 uiUnknown48;
    unsigned __int64 uiUnknown50;
    unsigned __int64 uiUnknown58;
    unsigned __int64 uiUnknown60;
    unsigned __int64 uiUnknown68;
    unsigned __int64 uiUnknown70;
    unsigned __int64 uiUnknown78;
    VM*              pVM;   // guessed name, at 0x80
};

namespace Instances {
namespace fl {

class Object
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    unsigned __int64 uiUnknown00;   // meaning unknown (vtable, GC links)
    unsigned __int64 uiUnknown08;
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    Traits*          pTraits;   // guessed name, at 0x28
    unsigned __int64 uiUnknown30;
    unsigned __int64 uiUnknown38;
};

}

namespace fl_utils {

template <class T>
class ArrayLH_POD
{
public:
    T*               Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

class ByteArray : public fl::Object
{
public:
protected:
    CheckResult ReadUTFBytes(ASString& result, unsigned long len);
    void ThrowEOFError();
public:

    unsigned int  Encoding : 3;
    unsigned int  Endian : 2;
    unsigned long Position;
    unsigned long Length;
    ArrayLH_POD<unsigned char> Data;   // at 0x50
};

}
}
}
}
}

// src: PC_PDB_2019 0x1422a4400
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::ReadUTFBytes(Scaleform::GFx::ASString& result, unsigned long len)
{
    CheckResult kResult;
    if (Position + len > Data.Size)
    {
        ThrowEOFError();
        kResult.Result = false;
        return kResult;
    }

    if (len > 2)
    {
        const unsigned char* pdata = Data.Data + Position;
        // UTF-8 byte order mark.
        if (pdata[0] == 0xEF && pdata[1] == 0xBB && pdata[2] == 0xBF)
        {
            Position += 3;
            len -= 3;
        }
    }
    result = ASString(GetVM().GetStringManager().GetStringManager().CreateStringNode(
        reinterpret_cast<const char*>(Data.Data + Position), len));
    Position += len;
    kResult.Result = true;
    return kResult;
}
}   // namespace f4m_1422a4400

// @f4 0x1422a5ba0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readMultiByte   as3_obj_utils_bytearray.cpp:396
namespace f4m_1422a5bb0 {
extern const char *fl_utils_ByteArray_ASCII_Names[], *fl_utils_ByteArray_UTF8_Names[], *fl_utils_ByteArray_UTF16_Names[];
namespace Scaleform {
namespace GFx {
class ASStringManager;
struct ASStringNode {
  const char *pData;
  ASStringManager *pManager;
  ASStringNode *pLower;
  unsigned long RefCount, HashFlags, Size;
  void ReleaseNode();
  void release() {
    if (!--RefCount)
      ReleaseNode();
  }
};
class ASString {
public:
  ASStringNode *pNode;
  explicit ASString(ASStringNode *node) : pNode(node) { ++pNode->RefCount; }
  ~ASString() { pNode->release(); }
  ASString &operator=(const ASString &other) {
    ASStringNode *next = other.pNode;
    ++next->RefCount;
    pNode->release();
    pNode = next;
    return *this;
  }
};
class ASStringManager {
public:
  ASStringNode *CreateStringNode(const char *, unsigned __int64);
  ASStringNode *CreateStringNode(const wchar_t *, __int64);
};
namespace AS3 {
struct StringManager {
  void *Builtins[65];
  ASStringManager *pStringManager;
};
class VM {
public:
  enum ErrorID { UnknownCharset = 1508 };
  class Error {
    int ID;
    ASString Message;

  public:
    Error(ErrorID id, VM &vm);
  };
  void *base[2];
  StringManager &StringManagerRef;
  void ThrowUninitializedError(const Error &);
};
struct Traits {
  char objectState[128];
  VM *pVM;
};
namespace Instances {
namespace fl_utils {
class ByteArray {
  char objectState[40];
  Traits *pTraits;
  void *pSlots, *pDynamicAttrs;
  unsigned EncodingAndEndian;
  unsigned long Position, Length;
  struct {
    unsigned char *data;
    size_t size;
    size_t capacity;
  } Data;
  ASStringManager *strings() {
    return pTraits->pVM->StringManagerRef.pStringManager;
  }

protected:
  void ThrowEOFError();

private:
  static bool hasCharset(const ASString &charSet, const char *const *aliases) {
    for (unsigned i = 0; aliases[i]; ++i)
      if (strcmp(charSet.pNode->pData, aliases[i]) == 0)
        return true;
    return false;
  }

public:
  void readMultiByte(ASString &, unsigned long, const ASString &);
};

// src: PC_PDB_2019 0x1422a5bb0
void ByteArray::readMultiByte(ASString &result, unsigned long length,
                              const ASString &charSet) {
  if (hasCharset(charSet, fl_utils_ByteArray_ASCII_Names)) {
    unsigned long count = length < Length ? length : Length;
    result = ASString(strings()->CreateStringNode(
        reinterpret_cast<const char *>(Data.data + Position), count));
    Position += count;
    return;
  }
  if (hasCharset(charSet, fl_utils_ByteArray_UTF8_Names)) {
    if (Position + length > Data.size) {
      ThrowEOFError();
      return;
    }
    if (length > 2) {
      const unsigned char *bytes = Data.data + Position;
      if (bytes[0] == 0xef && bytes[1] == 0xbb && bytes[2] == 0xbf) {
        Position += 3;
        length -= 3;
      }
    }
    result = ASString(strings()->CreateStringNode(
        reinterpret_cast<const char *>(Data.data + Position), length));
    Position += length;
    return;
  }
  if (hasCharset(charSet, fl_utils_ByteArray_UTF16_Names)) {
    unsigned long count = length < Length ? length : Length;
    result = ASString(strings()->CreateStringNode(
        reinterpret_cast<const wchar_t *>(Data.data + Position), count));
    Position += count;
    return;
  }
  {
    VM &vm = *pTraits->pVM;
    vm.ThrowUninitializedError(VM::Error(VM::UnknownCharset, vm));
  }
}
} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422a5bb0

// @f4 0x1422a6460
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::toString   as3_obj_utils_bytearray.cpp:501
namespace f4m_1422a6470 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }   // 0x1420c65c0 where not inlined

    const char*      pData;      // guessed names: Scaleform ASStringNode
    class ASStringManager* pManager;
    ASStringNode*    pLower;
    int              RefCount;   // at 0x18
};

class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* pstr, unsigned __int64 length);
    ASStringNode* CreateStringNode(const wchar_t* pwstr, __int64 length);
};

class ASConstString
{
public:
    explicit ASConstString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ~ASConstString() { pNode->Release(); }

    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode) : ASConstString(pnode) {}

    // 0x142071a30 where not inlined.
    void operator=(const ASString& src)
    {
        ASStringNode* pnode = src.pNode;
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }
};

namespace AS3 {

// Guessed: the AS3 string manager holds the built-in string nodes, then the GFx string manager.
class StringManager
{
public:
    ASStringManager& GetStringManager() const { return *pStringManager; }

    ASStringNode*    Builtins[65];
    ASStringManager* pStringManager;   // at 0x208
};

// Reduced layouts: only the fields this function reads.
class VM
{
public:
    StringManager& GetStringManager() const { return *pStringManagerRef; }

    unsigned __int64 uiUnknown00;   // meaning unknown
    unsigned __int64 uiUnknown08;   // meaning unknown
    StringManager*   pStringManagerRef;   // guessed name, at 0x10
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    unsigned __int64 uiUnknown00;   // meaning unknown
    unsigned __int64 uiUnknown08;
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    unsigned __int64 uiUnknown28;
    unsigned __int64 uiUnknown30;
    unsigned __int64 uiUnknown38;
    unsigned __int64 uiUnknown40;
    unsigned __int64 uiUnknown48;
    unsigned __int64 uiUnknown50;
    unsigned __int64 uiUnknown58;
    unsigned __int64 uiUnknown60;
    unsigned __int64 uiUnknown68;
    unsigned __int64 uiUnknown70;
    unsigned __int64 uiUnknown78;
    VM*              pVM;   // guessed name, at 0x80
};

namespace Instances {
namespace fl {

class Object
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    unsigned __int64 uiUnknown00;   // meaning unknown (vtable, GC links)
    unsigned __int64 uiUnknown08;
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    Traits*          pTraits;   // guessed name, at 0x28
    unsigned __int64 uiUnknown30;
    unsigned __int64 uiUnknown38;
};

}

namespace fl_utils {

template <class T>
class ArrayLH_POD
{
public:
    T*               Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

class ByteArray : public fl::Object
{
public:
    void toString(ASString& result);

    unsigned int  Encoding : 3;
    unsigned int  Endian : 2;
    unsigned long Position;
    unsigned long Length;
    ArrayLH_POD<unsigned char> Data;   // at 0x50
};

}
}
}
}
}

// src: PC_PDB_2019 0x1422a6470
void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::toString(Scaleform::GFx::ASString& result)
{
    const unsigned char* pdata = Data.Data;
    unsigned __int64 size = Data.Size;

    if (size > 1)
    {
        // UTF-16 byte order mark, big endian.
        if (pdata[0] == 0xFE && pdata[1] == 0xFF)
        {
            result = ASString(GetVM().GetStringManager().GetStringManager().CreateStringNode(
                reinterpret_cast<const wchar_t*>(pdata + 2), static_cast<__int64>((size - 2) / 2)));
            return;
        }
        // UTF-16 byte order mark, little endian.
        if (pdata[0] == 0xFF && pdata[1] == 0xFE)
        {
            result = ASString(GetVM().GetStringManager().GetStringManager().CreateStringNode(
                reinterpret_cast<const wchar_t*>(pdata + 2), static_cast<__int64>((size - 2) / 2)));
            return;
        }
        // UTF-8 byte order mark.
        if (size > 2 && pdata[0] == 0xEF && pdata[1] == 0xBB && pdata[2] == 0xBF)
        {
            result = ASString(GetVM().GetStringManager().GetStringManager().CreateStringNode(
                reinterpret_cast<const char*>(pdata + 3), size - 3));
            return;
        }
    }
    result = ASString(GetVM().GetStringManager().GetStringManager().CreateStringNode(
        reinterpret_cast<const char*>(pdata), size));
}
}   // namespace f4m_1422a6470

// @f4 0x1422a66d0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::writeBytes   as3_obj_utils_bytearray.cpp:596
namespace f4m_1422a66e0 {
// src: PC_PDB_2019 0x1422a66e0

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    unsigned long m_pad[6];   // 24 bytes -> refcount at +0x18
    unsigned long m_refcount;
    void ReleaseNode();
    void Release()
    {
        if (--m_refcount == 0)
            ReleaseNode();
    }
};

namespace AS3
{
class VM
{
public:
    enum ErrorID { E_SecurityError = 0x7d6 };
    class Error
    {
    public:
        void* m_vfptr;
        ASStringNode* m_node;
        Error(ErrorID id, VM& vm);
        ~Error() throw() { m_node->Release(); }
    };
    void ThrowSecurityError(Error const& error);
};

class Value
{
public:
    unsigned long Flags;
    unsigned long Bonus;
    unsigned long long value;
};

namespace Instances
{
namespace fl_utils
{
class ByteArray
{
    char m_pad0[0x28];
    void* m_pVMHolder;
    char m_pad1[0x14];
public:
    unsigned long Position;
    unsigned long Length;
    unsigned char* Data;   // +0x50

    void writeBytes(Value const& result, ByteArray* bytes, unsigned long offset, unsigned long length);
protected:
    void Write(void const* src, unsigned long len);
};
}
}
}
}
}

using namespace Scaleform::GFx::AS3;
using Scaleform::GFx::AS3::Instances::fl_utils::ByteArray;

void ByteArray::writeBytes(Value const& result, ByteArray* bytes,
                           unsigned long offset, unsigned long length)
{
    if (!bytes)
        return;
    unsigned long len = bytes->Length;
    unsigned long pos = offset;
    if (len < pos)
        pos = len;
    unsigned long count = length;
    if (count == 0)
        count = len - pos;
    unsigned long remaining = len - pos;
    if (count > remaining)
    {
        void** holder = &m_pVMHolder;
        VM* vm = *(VM**)((char*)*holder + 0x80);
        vm->ThrowSecurityError(VM::Error(VM::E_SecurityError, *vm));
        return;
    }
    if (count == 0)
        return;
    Write(bytes->Data + pos, count);
}
}   // namespace f4m_1422a66e0

// @f4 0x1422a67a0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::writeFile   as3_obj_utils_bytearray.cpp:739
namespace f4m_1422a67b0 {
struct Child_1422a6320;
struct FindResult_1422a5590;
struct RefObject_1422a5590;

struct Resource_1422a67b0;
struct RefObj_1422a67b0;
struct TaggedObject_1422a67b0;
struct Provider_1422a67b0;
struct DispatchOwner_1422a67b0;
struct Arena_1422a67b0;
struct SimpleGuard_1422a67b0;
struct TaggedPtrHolder_1422a67b0;
void GFx_ASStringNode_ReleaseNode(RefObject_1422a5590*);
void Scaleform_RefCountImpl_Release(Child_1422a6320*);
void Scaleform_RefCountImplCore_dtor(Arena_1422a67b0* arena);
void Scaleform_SysFile_ctor(Arena_1422a67b0* arena);
void* VM_Error_ctor(FindResult_1422a5590*,uint32_t,void*);
void AS3_VM_ThrowTypeError(Resource_1422a67b0* resource, void* result);
void AS3_VM_ThrowError(void*,void*);
void* Scaleform_String_ctor(TaggedPtrHolder_1422a67b0* out, void* base, uint32_t count);
bool Scaleform_SysFile_Open(Arena_1422a67b0* arena, void* result, uint32_t first, uint32_t second);

extern void* Scaleform_Memory_pGlobalHeap;

struct RefObj_1422a67b0
{
    uint32_t unk00;                 
    uint32_t unk04;                 
    uint32_t unk08;                 
    uint32_t unk0c;                 
    uint32_t unk10;                 
    uint32_t unk14;                 
    uint32_t refCount;              
};

struct SimpleGuard_1422a67b0
{
    void* unk00;                    
    RefObj_1422a67b0* unk08;        

    ~SimpleGuard_1422a67b0()
    {
        RefObj_1422a67b0* obj = unk08;
        if (--obj->refCount == 0)
            GFx_ASStringNode_ReleaseNode((RefObject_1422a5590*)obj);
    }
};

struct TaggedObject_1422a67b0
{
    void* unk00;                    
    long refCount;                  
};

struct DispatchTable_1422a67b0
{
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
    void (*unk60)(DispatchOwner_1422a67b0* self, TaggedObject_1422a67b0* obj); 
};

struct DispatchOwner_1422a67b0
{
    DispatchTable_1422a67b0* unk00; 
};

struct ProviderTable_1422a67b0
{
    void* unk00;                    
    void* unk08;                    
    void* unk10;                    
    void* unk18;                    
    void* unk20;                    
    void* unk28;                    
    void* unk30;                    
    void* unk38;                    
    void* unk40;                    
    uint32_t (*unk48)(Provider_1422a67b0* self, void* arg, uint32_t value); 
};

struct Provider_1422a67b0
{
    ProviderTable_1422a67b0* unk00; 
};

struct Arena_1422a67b0
{
    void* unk00;                    
    void* unk08;                    
    Provider_1422a67b0* unk10;      

    ~Arena_1422a67b0()
    {
        Provider_1422a67b0* provider = unk10;
        if (provider)
            Scaleform_RefCountImpl_Release((Child_1422a6320*)provider);
        Scaleform_RefCountImplCore_dtor(this);
    }
};

struct TaggedPtrHolder_1422a67b0
{
    uintptr_t unk00;                
};

struct Holder_1422a67b0
{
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
    Resource_1422a67b0* unk80;      
};

struct ContextContent_1422a67b0
{
    void* unk00;                    
    uint8_t* unk08;                 
    void* unk10;                    
    void* unk18;                    
    uint32_t unk20;                 
};

struct Self_1422a67b0
{
    void* unk00;                    
    void* unk08;                    
    void* unk10;                    
    void* unk18;                    
    void* unk20;                    
    Holder_1422a67b0* unk28;        
    void* unk30;                    
    void* unk38;                    
    void* unk40;                    
    uint32_t unk48;                 
    uint32_t unk4c;                 
    void* unk50;                    
};

void fl_utils_ByteArray_writeFile(Self_1422a67b0* self, void* unused, ContextContent_1422a67b0** context)
{
    Holder_1422a67b0* holder = self->unk28;
    ContextContent_1422a67b0* content = *context;
    Resource_1422a67b0* resource = holder->unk80;
    uint8_t* tail = content->unk08;

    if ((uint8_t*)content == tail + 0x68)
    {
        SimpleGuard_1422a67b0 guard;
        void* result = VM_Error_ctor((FindResult_1422a5590*)&guard, 0x5e3, (void*)resource);
        AS3_VM_ThrowTypeError(resource, result);
    }
    else
    {
        Arena_1422a67b0 arena;
        Scaleform_SysFile_ctor(&arena);

        ContextContent_1422a67b0* current = *context;
        uint32_t count = current->unk20;
        void* base = current->unk00;
        TaggedPtrHolder_1422a67b0 tag;
        void* result = Scaleform_String_ctor(&tag, base, count);
        bool ok = Scaleform_SysFile_Open(&arena, result, 0xb, 0x1b6);

        TaggedObject_1422a67b0* released = (TaggedObject_1422a67b0*)(tag.unk00 & ~(uintptr_t)3);
        if (_InterlockedDecrement(&released->refCount) == 0)
        {
            DispatchOwner_1422a67b0* owner = (*reinterpret_cast<DispatchOwner_1422a67b0**>(&Scaleform_Memory_pGlobalHeap));
            owner->unk00->unk60(owner, released);
        }

        if (!ok || arena.unk10->unk00->unk48(arena.unk10, self->unk50, self->unk48) != self->unk48)
        {
            SimpleGuard_1422a67b0 guard;
            void* errorResult = VM_Error_ctor((FindResult_1422a5590*)&guard, 0x5dd, (void*)resource);
            AS3_VM_ThrowError((void*)resource, errorResult);
        }
    }
}
}   // namespace f4m_1422a67b0

// @f4 0x1422a6bb0
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::writeObject   as3_obj_utils_bytearray.cpp:684
namespace f4m_1422a6bc0 {
namespace Scaleform { namespace GFx {
class ASStringNode { public: void Release() { if (--RefCount == 0) ReleaseNode(); } void ReleaseNode(); uint8_t pad[0x18]; int RefCount; };
class ASString {
public:
    ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};
namespace AS3 {
class Value;
class VM {
public:
    enum ErrorID { eNotImplementedYet = 1001 };
    class Error {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void AS3_VM_ThrowError(const Error& e);   // ThrowError
};
class Traits { public: uint8_t pad[0x80]; VM* pVM; };
namespace Instances { namespace fl_utils {
class ByteArray {
public:
    virtual ~ByteArray();
    VM& GetVM() const { return *pTraits->pVM; }
    void writeObject(const Value& result, const Value& value);
    uint64_t unk08, unk10, unk18, unk20;
    Traits* pTraits;   // 28
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422a6bc0
void Instances::fl_utils::ByteArray::writeObject(const Value&, const Value&) {
    VM& vm = GetVM();
    vm.AS3_VM_ThrowError(VM::Error(VM::eNotImplementedYet, vm));
}
}   // namespace f4m_1422a6bc0

// @f4 0x1422a6d70
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::writeUTFBytes   as3_obj_utils_bytearray.cpp:723
namespace f4m_1422a6d80 {
// src: PC_PDB_2019 0x1422a6d80
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    const char* pData;        // +0x00
    void* pManager;           // +0x08
    ASStringNode* pNextAlloc; // +0x10
    int RefCount;             // +0x18
    unsigned int HashFlags;   // +0x1c
    unsigned int Size;        // +0x20
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    const char* ToCStr() const { return pNode->pData; }
    unsigned int GetSize() const { return pNode->Size; }
    ASStringNode* pNode;
};

class ASStringManager
{
public:
    char pad[0x40];
    ASStringNode EmptyStringNode; // +0x40
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};

class Value
{
public:
    enum KindType { kUndefined = 0, kClass = 10, kObject = 12, kVTableInd = 15 };
    KindType GetKind() const { return (KindType)(Flags & 0x1f); }
    bool IsNullOrUndefined() const
    {
        KindType k = GetKind();
        if (k == kUndefined)
            return true;
        return ((k >= kObject && k <= kVTableInd) || k == kClass) && pObject == 0;
    }
    CheckResult Convert2String(ASString& result) const;
    unsigned long Flags;      // +0x00
    void* Bonus;              // +0x08
    void* pObject;            // +0x10
    void* pad18;
};

class StringManager
{
public:
    __forceinline ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }
    char pad[0x208];
    ASStringManager* pStringManager; // +0x208
};

class VM
{
public:
    enum ErrorID { eNullArgumentError = 1507 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e);
    StringManager& GetStringManager() const { return *pStringManager; }
    char pad[0x10];
    StringManager* pStringManager; // +0x10
};

class Traits
{
public:
    char pad[0x80];
    VM* pVM; // +0x80
};

namespace Instances { namespace fl_utils {

class ByteArray
{
public:
    void writeUTFBytes(const Value& result, const Value& value);
protected:
    void Write(const void* src, unsigned long size);
public:
    VM& GetVM() const { return *pTraits->pVM; }
    char pad[0x28];
    Traits* pTraits; // +0x28
};

void ByteArray::writeUTFBytes(const Value& result, const Value& value)
{
    if (value.IsNullOrUndefined())
    {
        VM& vm = GetVM();
        vm.ThrowUninitializedError(VM::Error(VM::eNullArgumentError, vm));
        return;
    }
    ASString str = GetVM().GetStringManager().CreateEmptyString();
    if (value.Convert2String(str))
        Write(str.ToCStr(), str.GetSize());
}

} }

} } }
}   // namespace f4m_1422a6d80
