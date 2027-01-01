#include "f4_common.h"
#include <new>
#include <string.h>
#include <stdint.h>

// @f4 0x14220c690
// Scaleform::GFx::AS3::ThunkFunc5<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher,0,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool,   as3_marshalling.h:2710
namespace f4m_14220c6a0 {
struct ASStringNode_14220c6a0;
extern void GFx_ASStringNode_ReleaseNode(ASStringNode_14220c6a0* node);
struct CheckResult_14220c6a0 { bool result; };
struct Value_14220c6a0;
struct VM_14220c6a0;
struct ASString_14220c6a0;
extern CheckResult_14220c6a0* AS3_Value_Convert2Int32(const Value_14220c6a0* val, CheckResult_14220c6a0* cr, int32_t& out);
extern bool AS3_Value_Convert2Boolean(const Value_14220c6a0* val);
extern CheckResult_14220c6a0* AS3_Value_Convert2String(const Value_14220c6a0* val, CheckResult_14220c6a0* cr, ASString_14220c6a0& out);
extern const Value_14220c6a0& AS3_Value_GetUndefined();
extern void AS3_Value_AddRefWeakRef(const Value_14220c6a0* v);
extern void AS3_Value_AddRefInternal(const Value_14220c6a0* v);
extern void AS3_Value_ReleaseWeakRef(Value_14220c6a0* val);
extern void AS3_Value_ReleaseInternal(Value_14220c6a0* val);

struct ASStringManager_14220c6a0;
struct ASStringNode_14220c6a0 {
    uint64_t unk00;
    ASStringManager_14220c6a0* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_14220c6a0 {
    uint8_t unk00[0x40];
    ASStringNode_14220c6a0 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_14220c6a0 nullNode;
};

struct ASString_14220c6a0 {
    ASStringNode_14220c6a0* pNode;

    __forceinline ASString_14220c6a0(ASStringNode_14220c6a0* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    __forceinline ASString_14220c6a0(ASStringNode_14220c6a0* n, int) : pNode(n) {
        ++pNode->refCount;
    }
    __forceinline ASString_14220c6a0(const ASString_14220c6a0& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_14220c6a0() {
        ASStringNode_14220c6a0* n = pNode;
        if (--n->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_14220c6a0* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_14220c6a0* old = pNode;
        if (--old->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(old);
        }
        pNode = nn;
    }
};

struct VU_14220c6a0 {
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
    __forceinline VU_14220c6a0() {}
};

struct Value_14220c6a0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_14220c6a0 value;
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline Value_14220c6a0(const Value_14220c6a0& o)
        : flags(o.flags), bonus(o.bonus), value(o.value) {
        if ((int)(o.flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                AS3_Value_AddRefWeakRef(&o);
            } else {
                AS3_Value_AddRefInternal(&o);
            }
        }
    }
    __forceinline ~Value_14220c6a0() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                AS3_Value_ReleaseWeakRef(this);
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

struct StringMgrHolder_14220c6a0 {
    uint8_t unk00[0x208];
    ASStringManager_14220c6a0* stringMgr;
};
struct VM_14220c6a0 {
    uint8_t unk00[0x10];
    StringMgrHolder_14220c6a0* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};
struct DefArgs1_14220c6a0 {
    ASString_14220c6a0 d1;
    __forceinline DefArgs1_14220c6a0(const ASString_14220c6a0& p1) : d1(p1) {}
};
struct DefArgs2_14220c6a0 : DefArgs1_14220c6a0 {
    Value_14220c6a0 d2;
    __forceinline DefArgs2_14220c6a0(const ASString_14220c6a0& p1, const Value_14220c6a0& p2) : DefArgs1_14220c6a0(p1), d2(p2) {}
};
struct DefArgs3_14220c6a0 : DefArgs2_14220c6a0 {
    bool d3;
    __forceinline DefArgs3_14220c6a0(const ASString_14220c6a0& p1, const Value_14220c6a0& p2, bool p3) : DefArgs2_14220c6a0(p1, p2), d3(p3) {}
};
struct DefArgs4_14220c6a0 : DefArgs3_14220c6a0 {
    int32_t d4;
    __forceinline DefArgs4_14220c6a0(const ASString_14220c6a0& p1, const Value_14220c6a0& p2, bool p3, int32_t p4) : DefArgs3_14220c6a0(p1, p2, p3), d4(p4) {}
};
struct DefArgs5_14220c6a0 : DefArgs4_14220c6a0 {
    bool d5;
    __forceinline DefArgs5_14220c6a0(const ASString_14220c6a0& p1, const Value_14220c6a0& p2, bool p3, int32_t p4, bool p5) : DefArgs4_14220c6a0(p1, p2, p3, p4), d5(p5) {}
};
typedef DefArgs5_14220c6a0 DefArgs_14220c6a0;

struct BaseA_14220c6a0 { uint64_t a; };
struct BaseB_14220c6a0 { uint64_t b; };
struct Target_14220c6a0 : BaseA_14220c6a0, BaseB_14220c6a0 {};

typedef void (Target_14220c6a0::*MethodPtr_14220c6a0)(Value_14220c6a0&, const ASString_14220c6a0&, const Value_14220c6a0&, bool, int32_t, bool);
extern MethodPtr_14220c6a0 AS3_ThunkFunc5_Method;

struct UnboxBase_14220c6a0 {
    VM_14220c6a0* vm;
    Value_14220c6a0* result;
    __forceinline UnboxBase_14220c6a0(VM_14220c6a0& v, Value_14220c6a0& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1_14220c6a0 : UnboxBase_14220c6a0 {
    ASString_14220c6a0 a1;

    __forceinline UnboxArgV1_14220c6a0(VM_14220c6a0& v, Value_14220c6a0& res, uint32_t argc, const Value_14220c6a0* argv, const DefArgs_14220c6a0& defs)
        : UnboxBase_14220c6a0(v, res), a1(defs.d1) {
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                a1.SetNull();
            } else {
                CheckResult_14220c6a0 cr;
                AS3_Value_Convert2String(&argv[0], &cr, a1);
            }
        }
    }
};
struct UnboxArgV2_14220c6a0 : UnboxArgV1_14220c6a0 {
    const Value_14220c6a0* a2;

    __forceinline UnboxArgV2_14220c6a0(VM_14220c6a0& v, Value_14220c6a0& res, uint32_t argc, const Value_14220c6a0* argv, const DefArgs_14220c6a0& defs)
        : UnboxArgV1_14220c6a0(v, res, argc, argv, defs), a2(argc > 1 ? &argv[1] : &defs.d2) {
    }
};
struct UnboxArgV3_14220c6a0 : UnboxArgV2_14220c6a0 {
    bool a3;

    __forceinline UnboxArgV3_14220c6a0(VM_14220c6a0& v, Value_14220c6a0& res, uint32_t argc, const Value_14220c6a0* argv, const DefArgs_14220c6a0& defs)
        : UnboxArgV2_14220c6a0(v, res, argc, argv, defs), a3(defs.d3) {
        if (!v.handleException && argc > 2) {
            a3 = AS3_Value_Convert2Boolean(&argv[2]);
        }
    }
};
struct UnboxArgV4_14220c6a0 : UnboxArgV3_14220c6a0 {
    int32_t a4;

    __forceinline UnboxArgV4_14220c6a0(VM_14220c6a0& v, Value_14220c6a0& res, uint32_t argc, const Value_14220c6a0* argv, const DefArgs_14220c6a0& defs)
        : UnboxArgV3_14220c6a0(v, res, argc, argv, defs), a4(defs.d4) {
        if (!v.handleException && argc > 3) {
            CheckResult_14220c6a0 cr; AS3_Value_Convert2Int32(&argv[3], &cr, a4);
        }
    }
};
struct UnboxArgV5_14220c6a0 : UnboxArgV4_14220c6a0 {
    bool a5;

    __forceinline UnboxArgV5_14220c6a0(VM_14220c6a0& v, Value_14220c6a0& res, uint32_t argc, const Value_14220c6a0* argv, const DefArgs_14220c6a0& defs)
        : UnboxArgV4_14220c6a0(v, res, argc, argv, defs), a5(defs.d5) {
        if (!v.handleException && argc > 4) {
            a5 = AS3_Value_Convert2Boolean(&argv[4]);
        }
    }
};

struct ThunkInfo_14220c6a0 {};

struct ThunkFunc5_14220c6a0 {
    static void Func(const ThunkInfo_14220c6a0& ti, VM_14220c6a0& vm, const Value_14220c6a0& _this, Value_14220c6a0& result, uint32_t argc, const Value_14220c6a0* argv);
};

// src: PC_PDB_2019 0x14220c6a0
void ThunkFunc5_14220c6a0::Func(const ThunkInfo_14220c6a0& ti, VM_14220c6a0& vm, const Value_14220c6a0& _this, Value_14220c6a0& result, uint32_t argc, const Value_14220c6a0* argv) {
    Target_14220c6a0* obj = (Target_14220c6a0*)_this.value.vptr.p1;
    StringMgrHolder_14220c6a0& sm = *vm.strHolder;
    DefArgs_14220c6a0 defs(ASString_14220c6a0(&sm.stringMgr->emptyNode, 0), Value_14220c6a0(AS3_Value_GetUndefined()), false, 0, false);
    UnboxArgV5_14220c6a0 args(vm, result, argc, argv, defs);
    if (!vm.handleException) {
        (obj->*AS3_ThunkFunc5_Method)(*args.result, args.a1, *args.a2, args.a3, args.a4, args.a5);
    }
}
}   // namespace f4m_14220c6a0

// @f4 0x14220d8e0
// Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher,3,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool>   as3_marshalling.h:2671
namespace f4m_14220d8f0 {
struct ASStringNode_14220d8f0;
extern void GFx_ASStringNode_ReleaseNode(ASStringNode_14220d8f0* node);
struct CheckResult_14220d8f0 { bool result; };
struct Value_14220d8f0;
struct VM_14220d8f0;
struct ASString_14220d8f0;
extern bool AS3_Value_Convert2Boolean(const Value_14220d8f0* val);
extern CheckResult_14220d8f0* AS3_Value_Convert2String(const Value_14220d8f0* val, CheckResult_14220d8f0* cr, ASString_14220d8f0& out);
extern const Value_14220d8f0& AS3_Value_GetUndefined();
extern void AS3_Value_AddRefWeakRef(const Value_14220d8f0* v);
extern void AS3_Value_AddRefInternal(const Value_14220d8f0* v);
extern void AS3_Value_ReleaseWeakRef(Value_14220d8f0* val);
extern void AS3_Value_ReleaseInternal(Value_14220d8f0* val);

struct ASStringManager_14220d8f0;
struct ASStringNode_14220d8f0 {
    uint64_t unk00;
    ASStringManager_14220d8f0* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_14220d8f0 {
    uint8_t unk00[0x40];
    ASStringNode_14220d8f0 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_14220d8f0 nullNode;
};

struct ASString_14220d8f0 {
    ASStringNode_14220d8f0* pNode;

    __forceinline ASString_14220d8f0(ASStringNode_14220d8f0* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    __forceinline ASString_14220d8f0(ASStringNode_14220d8f0* n, int) : pNode(n) {
        ++pNode->refCount;
    }
    __forceinline ASString_14220d8f0(const ASString_14220d8f0& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_14220d8f0() {
        ASStringNode_14220d8f0* n = pNode;
        if (--n->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_14220d8f0* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_14220d8f0* old = pNode;
        if (--old->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(old);
        }
        pNode = nn;
    }
};

struct VU_14220d8f0 {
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
    __forceinline VU_14220d8f0() {}
};

struct Value_14220d8f0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_14220d8f0 value;
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline Value_14220d8f0(const Value_14220d8f0& o)
        : flags(o.flags), bonus(o.bonus), value(o.value) {
        if ((int)(o.flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                AS3_Value_AddRefWeakRef(&o);
            } else {
                AS3_Value_AddRefInternal(&o);
            }
        }
    }
    __forceinline ~Value_14220d8f0() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                AS3_Value_ReleaseWeakRef(this);
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

struct StringMgrHolder_14220d8f0 {
    uint8_t unk00[0x208];
    ASStringManager_14220d8f0* stringMgr;
};
struct VM_14220d8f0 {
    uint8_t unk00[0x10];
    StringMgrHolder_14220d8f0* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};
struct DefArgs_14220d8f0 {
    ASString_14220d8f0 d1;
    Value_14220d8f0 d2;
    bool d3;
    __forceinline DefArgs_14220d8f0(const ASString_14220d8f0& p1, const Value_14220d8f0& p2, bool p3) : d1(p1), d2(p2), d3(p3) {}
};

struct BaseA_14220d8f0 { uint64_t a; };
struct BaseB_14220d8f0 { uint64_t b; };
struct Target_14220d8f0 : BaseA_14220d8f0, BaseB_14220d8f0 {};

typedef void (Target_14220d8f0::*MethodPtr_14220d8f0)(Value_14220d8f0&, const ASString_14220d8f0&, const Value_14220d8f0&, bool);
extern MethodPtr_14220d8f0 AS3_ThunkFunc3_Method;

struct UnboxBase_14220d8f0 {
    VM_14220d8f0* vm;
    Value_14220d8f0* result;
    __forceinline UnboxBase_14220d8f0(VM_14220d8f0& v, Value_14220d8f0& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1_14220d8f0 : UnboxBase_14220d8f0 {
    ASString_14220d8f0 a1;

    __forceinline UnboxArgV1_14220d8f0(VM_14220d8f0& v, Value_14220d8f0& res, uint32_t argc, const Value_14220d8f0* argv, const DefArgs_14220d8f0& defs)
        : UnboxBase_14220d8f0(v, res), a1(defs.d1) {
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                a1.SetNull();
            } else {
                CheckResult_14220d8f0 cr;
                AS3_Value_Convert2String(&argv[0], &cr, a1);
            }
        }
    }
};
struct UnboxArgV2_14220d8f0 : UnboxArgV1_14220d8f0 {
    const Value_14220d8f0* a2;

    __forceinline UnboxArgV2_14220d8f0(VM_14220d8f0& v, Value_14220d8f0& res, uint32_t argc, const Value_14220d8f0* argv, const DefArgs_14220d8f0& defs)
        : UnboxArgV1_14220d8f0(v, res, argc, argv, defs), a2(argc > 1 ? &argv[1] : &defs.d2) {
    }
};
struct UnboxArgV3_14220d8f0 : UnboxArgV2_14220d8f0 {
    bool a3;

    __forceinline UnboxArgV3_14220d8f0(VM_14220d8f0& v, Value_14220d8f0& res, uint32_t argc, const Value_14220d8f0* argv, const DefArgs_14220d8f0& defs)
        : UnboxArgV2_14220d8f0(v, res, argc, argv, defs), a3(defs.d3) {
        if (!v.handleException && argc > 2) {
            a3 = AS3_Value_Convert2Boolean(&argv[2]);
        }
    }
};

struct ThunkInfo_14220d8f0 {};

struct ThunkFunc3_14220d8f0 {
    static void Func(const ThunkInfo_14220d8f0& ti, VM_14220d8f0& vm, const Value_14220d8f0& _this, Value_14220d8f0& result, uint32_t argc, const Value_14220d8f0* argv);
};

// src: PC_PDB_2019 0x14220d8f0
void ThunkFunc3_14220d8f0::Func(const ThunkInfo_14220d8f0& ti, VM_14220d8f0& vm, const Value_14220d8f0& _this, Value_14220d8f0& result, uint32_t argc, const Value_14220d8f0* argv) {
    Target_14220d8f0* obj = (Target_14220d8f0*)_this.value.vptr.p1;
    StringMgrHolder_14220d8f0& sm = *vm.strHolder;
    DefArgs_14220d8f0 defs(ASString_14220d8f0(&sm.stringMgr->emptyNode, 0), Value_14220d8f0(AS3_Value_GetUndefined()), false);
    UnboxArgV3_14220d8f0 args(vm, result, argc, argv, defs);
    if (!vm.handleException) {
        (obj->*AS3_ThunkFunc3_Method)(*args.result, args.a1, *args.a2, args.a3);
    }
}
}   // namespace f4m_14220d8f0

// @f4 0x14220db70
// Scaleform::GFx::AS3::ClassTraits::fl_events::TouchEvent::MakeClassTraits   as3_obj_events_touchevent.cpp:682
namespace f4m_14220db80 {
// src: PC_PDB_2019 0x14220db80
// Creates TouchEvent AS3 ClassTraits, InstanceTraits, and Classes::fl_events::TouchEvent.

extern uint8_t AS3_fl_events_TouchEventCI;
extern void* DAT_142ed1ef0;
extern void* DAT_142ed1e70;

namespace Scaleform
{
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void vfn08();
        virtual void vfn10();
        virtual void vfn18();
        virtual void vfn20();
        virtual void vfn28();
        virtual void vfn30();
        virtual void vfn38();
        virtual void vfn40();
        virtual void vfn48();
        virtual void* Alloc(size_t size, const void* info = 0);
    };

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
            class VM
            {
            public:
                uint8_t pad00[0x30];
                MemoryHeap* MHeap;
            };

            namespace InstanceTraits
            {
                class Traits
                {
                public:
                    void* vtable;
                };
            }

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    void* vtable;
                    void SetInstanceTraits(Pickable<InstanceTraits::Traits> t);
                };

                namespace fl_events
                {
                    class TouchEvent : public Traits
                    {
                    public:
                        static Pickable<Traits> MakeClassTraits(VM& vm);
                    };
                }
            }

            namespace Classes
            {
                namespace fl_events
                {
                    class TouchEvent
                    {
                        friend class Scaleform::GFx::AS3::ClassTraits::fl_events::TouchEvent;
                        TouchEvent(ClassTraits::Traits& t);
                    };
                }
            }
        }
    }
}

extern void fl_Object_ctor(void* pMem, Scaleform::GFx::AS3::VM& vm, const void* ci);
extern void fl_Object_ctor_2(void* pMem, Scaleform::GFx::AS3::VM& vm, const void* ci);

Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits>
Scaleform::GFx::AS3::ClassTraits::fl_events::TouchEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.MHeap;

    Traits* ct = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    if (ct)
    {
        fl_Object_ctor(ct, vm, &AS3_fl_events_TouchEventCI);
        ct->vtable = &DAT_142ed1ef0;
    }
    else
    {
        ct = 0;
    }
    Pickable<Traits> result(ct);

    InstanceTraits::Traits* it = static_cast<InstanceTraits::Traits*>(heap->Alloc(0xf0, 0));
    if (it)
    {
        fl_Object_ctor_2(it, vm, &AS3_fl_events_TouchEventCI);
        it->vtable = &DAT_142ed1e70;
    }
    else
    {
        it = 0;
    }
    result.pV->SetInstanceTraits(Pickable<InstanceTraits::Traits>(it));

    void* clsMem = heap->Alloc(0x90, 0);
    if (clsMem)
    {
        new (clsMem) Classes::fl_events::TouchEvent(*result.pV);
    }

    return result;
}
}   // namespace f4m_14220db80

// @f4 0x14220e250
// Scaleform::GFx::AS3::ClassTraits::fl_events::TimerEvent::MakeClassTraits   as3_obj_events_timerevent.cpp:156
namespace f4m_14220e260 {
// Memory heap: allocation is the eleventh virtual function.
struct Heap_14220e260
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

struct Machine_14220e260
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_14220e260* heap;
};

struct ClassTraits_14220e260;
struct InstanceTraits_14220e260;
struct Class_14220e260;

extern const char AS3_fl_events_TimerEventCI;
extern const char DAT_142ed4540;
extern const char DAT_142ed44c0;
extern const char DAT_142ed45a0;

void fl_Object_ctor(ClassTraits_14220e260* self, Machine_14220e260* machine, const void* classInfo);
void fl_Object_ctor_2(InstanceTraits_14220e260* self, Machine_14220e260* machine, const void* classInfo);
void AS3_Class_ctor(Class_14220e260* self, ClassTraits_14220e260* classTraits);
void ClassTraits_Traits_SetInstanceTraits(ClassTraits_14220e260* self, InstanceTraits_14220e260* instanceTraits);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_14220e260
{
    const void* vtable;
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;

    ClassTraits_14220e260(Machine_14220e260* machine)
    {
        fl_Object_ctor(this, machine, &AS3_fl_events_TimerEventCI);
        vtable = &DAT_142ed4540;
    }

    static void* operator new(size_t size, Heap_14220e260* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14220e260*) {}
};

// Instance traits of this class.
struct InstanceTraits_14220e260
{
    const void* vtable;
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;

    InstanceTraits_14220e260(Machine_14220e260* machine)
    {
        fl_Object_ctor_2(this, machine, &AS3_fl_events_TimerEventCI);
        vtable = &DAT_142ed44c0;
    }

    static void* operator new(size_t size, Heap_14220e260* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14220e260*) {}
};

// The class object: the base class plus the names of its two event types.
struct Class_14220e260
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    const char* timerName;
    const char* timerCompleteName;

    Class_14220e260(ClassTraits_14220e260* classTraits)
    {
        AS3_Class_ctor(this, classTraits);
        vtable = &DAT_142ed45a0;
        timerName = "timer";
        timerCompleteName = "timerComplete";
    }

    static void* operator new(size_t size, Heap_14220e260* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14220e260*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_14220e260
{
    ClassTraits_14220e260* pointer;

    explicit TraitsPointer_14220e260(ClassTraits_14220e260* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_14220e260 fl_events_TimerEvent_MakeClassTraits(Machine_14220e260* machine)
{
    Heap_14220e260* heap = machine->heap;

    TraitsPointer_14220e260 classTraits(new (heap) ClassTraits_14220e260(machine));

    InstanceTraits_14220e260* instanceTraits = new (heap) InstanceTraits_14220e260(machine);
    ClassTraits_Traits_SetInstanceTraits(classTraits.pointer, instanceTraits);

    new (heap) Class_14220e260(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_14220e260

// @f4 0x1422136d0
// Scaleform::GFx::AS3::ClassTraits::fl_events::FocusEvent::MakeClassTraits   as3_obj_events_focusevent.cpp:298
namespace f4m_1422136e0 {
extern char AS3_fl_events_FocusEventCI;
extern void* DAT_142ed2d90;
extern void* DAT_142ed2d10;
extern void* DAT_142ed2df0;

namespace Scaleform {

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void* Alloc(size_t size, void* allocInfo = 0);
};

template <class T>
class Pickable {
public:
    Pickable() : pV(0) {}
    explicit Pickable(T* p) : pV(p) {}

    T* pV;
};

namespace GFx {
namespace AS3 {

class VM {
public:
    virtual ~VM();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    MemoryHeap* MHeap;
};

namespace InstanceTraits {

class Traits {
public:
    void* vtable;
};

namespace fl_events {

class FocusEvent : public Traits {
public:
    FocusEvent(VM& vm, const void* ci);

    uint64_t f08, f10, f18, f20, f28, f30, f38;
    uint64_t f40, f48, f50, f58, f60, f68, f70, f78;
    uint64_t f80, f88, f90, f98, fA0, fA8, fB0, fB8;
    uint64_t fC0, fC8, fD0, fD8, fE0, fE8;
};

}  // namespace fl_events
}  // namespace InstanceTraits

namespace ClassTraits {

class Traits {
public:
    void SetInstanceTraits(Pickable<InstanceTraits::Traits> itr);

    void* vtable;
};

namespace fl_events {

class FocusEvent : public Traits {
public:
    FocusEvent(VM& vm, const void* ci);
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint64_t f08, f10, f18, f20, f28, f30, f38;
    uint64_t f40, f48, f50, f58, f60, f68, f70, f78;
    uint64_t f80, f88, f90, f98, fA0, fA8, fB0, fB8;
    uint64_t fC0, fC8;
};

}  // namespace fl_events
}  // namespace ClassTraits

class Class {
public:
    explicit Class(ClassTraits::Traits& t);

    void* vtable;
    uint64_t f08, f10, f18, f20, f28, f30, f38;
    uint64_t f40, f48;
};

namespace Classes {
namespace fl_events {

class FocusEvent : public Class {
public:
    explicit FocusEvent(ClassTraits::Traits& t)
        : Class(t) {
        vtable = &DAT_142ed2df0;
        FOCUS_IN = "focusIn";
        FOCUS_OUT = "focusOut";
        KEY_FOCUS_CHANGE = "keyFocusChange";
        MOUSE_FOCUS_CHANGE = "mouseFocusChange";
    }

    const char* FOCUS_IN;
    const char* FOCUS_OUT;
    const char* KEY_FOCUS_CHANGE;
    const char* MOUSE_FOCUS_CHANGE;
};

}  // namespace fl_events
}  // namespace Classes

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

void fl_Object_ctor(void* self, Scaleform::GFx::AS3::VM* vm, const void* ci);
void fl_Object_ctor_2(void* self, Scaleform::GFx::AS3::VM* vm, const void* ci);

namespace Scaleform {
namespace GFx {
namespace AS3 {

inline ClassTraits::fl_events::FocusEvent::FocusEvent(VM& vm, const void* ci) {
    fl_Object_ctor(this, &vm, ci);
    vtable = &DAT_142ed2d90;
}

inline InstanceTraits::fl_events::FocusEvent::FocusEvent(VM& vm, const void* ci) {
    fl_Object_ctor_2(this, &vm, ci);
    vtable = &DAT_142ed2d10;
}

namespace ClassTraits {
namespace fl_events {

// src: PC_PDB_2019 0x1422136e0
Pickable<Traits> FocusEvent::MakeClassTraits(VM& vm) {
    MemoryHeap* m = vm.MHeap;
    Pickable<Traits> result(
        ::new (m->Alloc(sizeof(FocusEvent), 0)) FocusEvent(vm, &AS3_fl_events_FocusEventCI));
    Pickable<InstanceTraits::Traits> it(
        ::new (m->Alloc(sizeof(InstanceTraits::fl_events::FocusEvent), 0))
            InstanceTraits::fl_events::FocusEvent(vm, &AS3_fl_events_FocusEventCI));
    result.pV->SetInstanceTraits(it);
    ::new (m->Alloc(sizeof(Classes::fl_events::FocusEvent), 0))
        Classes::fl_events::FocusEvent(*result.pV);
    return result;
}

}  // namespace fl_events
}  // namespace ClassTraits
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422136e0

// @f4 0x142216760
// Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent::AppLifecycleEvent   as3_obj_events_applifecycleevent.cpp:45
namespace f4m_142216770 {
// AS3::Instances::fl_events::Event vftable
extern const void* const DAT_142ed0780[];
// AS3::Instances::fl_events::AppLifecycleEvent vftable
extern const void* const DAT_142ed4970[];

namespace Scaleform
{
    typedef size_t UPInt;
    class MemoryHeap;

    inline double PixelsToTwips(double x) { return x * 20.0; }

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
            ~ASString() { pNode->Release(); }

            const char* ToCStr() const { return pNode->pData; }
            bool IsNull() const;
            bool operator==(const char* str) const { return strcmp(ToCStr(), str) == 0; }

            ASStringNode* pNode;
        };

        class RefCountImplCore
        {
        public:
            virtual ~RefCountImplCore();

            int RefCount;
        };

        template <class C, int Stat>
        class RefCountBase : public RefCountImplCore
        {
        };

        class ASStringManager : public RefCountBase<ASStringManager, 324>
        {
        public:
            struct StringSetTableType;
            struct StringNodePage;
            struct TextPage;
            struct TextPageEntry;

            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

            StringSetTableType* pStringSetTable;
            MemoryHeap* pHeap;
            ASStringNode* pFreeStringNodes;
            StringNodePage* pStringNodePages;
            TextPageEntry* pFreeTextBuffers;
            TextPage* pTextBufferPages;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };

        inline bool ASString::IsNull() const { return pNode == &pNode->pManager->NullStringNode; }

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

            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                virtual void ForEachChild_GC(RefCountCollector<Stat>* prcc, void (*op)(RefCountCollector<Stat>*, const RefCountBaseGC<Stat>**)) const;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            typedef RefCountBaseGC<328> GASRefCountBase;

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(NULL) {}
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.pObject;
                    }
                    return *this;
                }
                SPtr& operator=(T* p) { return SetPtr(p); }
                SPtr& SetPtr(T* p);

                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            class Object;

            namespace Instances
            {
                namespace fl
                {
                    class Object;

                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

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
                    kThunk,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure
                };

                typedef double Number;

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                Value() : Flags(kUndefined), Bonus() {}
                Value(const ASString& v);
                Value(bool v) : Flags(kBoolean), Bonus() { value.VBool = v; }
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

                void Assign(const Value& other);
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
                void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }
                void SetNull()
                {
                    Release();
                    SetKind(kObject);
                    VUType v;
                    v.VObj = NULL;
                    value = v;
                }
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
                bool IsObject() const { KindType k = GetKind(); return k == kObject || k == kClass || k == kFunction || k == kThunkFunction; }
                Instances::fl::Object* GetObject() const { return value.VObj; }
                unsigned int AsUInt() const { return value.VUInt; }

                CheckResult ToUInt32Value();
                ASString AsString() const { return ASString(value.VStr); }
                CheckResult Convert2Number(Number& result) const;
                bool Convert2Boolean() const;

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned int Flags;
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    void* pWeakProxy;
                    void* pPtr;
                } Bonus;
                union VUType
                {
                    bool VBool;
                    unsigned int VUInt;
                    Instances::fl::Object* VObj;
                    ASStringNode* VStr;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                unsigned int Kind;
                SPtr<Instances::fl::Namespace> Obj;
                Value Name;
            };

            class Traits;
            class VMAbcFile;
            class VMAppDomain;
            class XMLSupport;
            class FlashUI;
            class SlotInfo;
            class PropRef;

            class AbsoluteIndex
            {
            public:
                __int64 Index;
            };

            class GlobalSlotIndex
            {
            public:
                UPInt Index;
            };

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                    class GlobalObject;
                }
            }

            namespace Abc
            {
                class MbiInd
                {
                public:
                    long Ind;
                };
            }

            struct ArrayDefaultPolicy
            {
                UPInt Capacity;
            };

            // Scaleform::ArrayLH<T,SID>: ArrayBase<ArrayData<T, AllocatorLH<T,SID> > > (Data, Size, Policy).
            template <class T, int SID>
            class ArrayLH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
            };

            // Scaleform::ArrayDH<T,SID>: ArrayBase<ArrayDataDH<T, AllocatorDH<T,SID> > > (Data, Size, Policy, pHeap).
            template <class T, int SID>
            class ArrayDH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
                MemoryHeap* pHeap;
            };

            template <class T, int SID>
            struct AllocatorPagedCC
            {
            };

            // Scaleform::ArrayPagedCC<T,PageSh,PtrPoolInc,SID> = ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T,SID> >:
            // Size @8, NumPages @0x10, MaxPages @0x18, Pages @0x20 (read by its ClearAndRelease 0x142084d90), then DefaultValue.
            template <class T, int PageSh, int PtrPoolInc, int SID>
            class ArrayPagedCC
            {
            public:
                AllocatorPagedCC<T, SID> Allocator;
                UPInt Size;
                UPInt NumPages;
                UPInt MaxPages;
                T** Pages;
                T DefaultValue;
            };

            class VSBase
            {
            public:
                Value* pCurrent;
                Value* pStack;
            };

            class ValueStack : public VSBase
            {
            public:
                struct Page;

                Page* pCurrentPage;
                Page* pReserved;
            };

            class VRFBase
            {
            public:
                Value* pRF;
                UPInt ReservedNum;
            };

            class ValueRegisterFile : public VRFBase
            {
            public:
                struct Page;

                unsigned short MaxReservedPageSize;
                unsigned short MaxAllocatedPageSize;
                Page* pCurrentPage;
                Page* pReserved;
            };

            class CallFrame
            {
            public:
                bool DiscardResult;
                bool ACopy;
                unsigned __int64 ScopeStackBaseInd;
                const unsigned __int64* CP;
                ValueRegisterFile* pRegisterFile;
                MemoryHeap* pHeap;
                VMAbcFile* pFile;
                Abc::MbiInd MBIIndex;
                const ArrayDH<Value, 2>* pSavedScope;
                const Traits* OriginationTraits;
                ArrayDH<Value, 2>* pScopeStack;
                Value* PrevInitialStackPos;
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
                Value* PrevFirstStackPos;
                Value Invoker;
            };

            enum BuiltinType
            {
                NumBuiltins = 65
            };

            template <class T, int Count>
            class ASStringBuiltinManagerT
            {
            public:
                ASStringNode* Builtins[Count];
                ASStringManager* pStringManager;
            };

            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateEmptyString() const { return pStringManager->CreateEmptyString(); }
                ASStringNode* GetEmptyStringNode() const { return pStringManager->GetEmptyStringNode(); }
            };

            class VM
            {
            public:
                class GCGuard
                {
                public:
                    RefCountCollector<328>* pRCC;
                };

                virtual ~VM();

                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.GetPtr(); }

                bool Initialized;
                bool InDestructor;
                bool LoadingAbcFile;
                StringManager& StringManagerRef;
                GCGuard GC;
                FlashUI& UI;
                int InInitializer;
                MemoryHeap* MHeap;
                SPtr<XMLSupport> XMLSupport_;
                ValueStack OpStack;
                ValueRegisterFile RegisterFile;
                ArrayDH<Value, 2> ScopeStack;
                bool HandleException;
                Value ExceptionObj;
                ArrayLH<Instances::fl::GlobalObject*, 2> GlobalObjects;
                ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
                SPtr<VMAppDomain> SystemDomain;
                SPtr<VMAppDomain> CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& result, Object* _class, unsigned argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), _class, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& result, Object* _class, unsigned argc, const Value* argv);
            };

            class Slots
            {
            public:
                struct Pair;
                struct SetTableType;

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332> VArray;
                SetTableType* pSetTable;
            };

            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }
                bool IsUserDefined() const { return (((unsigned __int64)Flags >> 4) & 1) != 0; }

                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;
                unsigned int MemSize;
                __int64 Flags;
                int TraitsType;
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                public:
                    SPtr<Instances::fl::Namespace> Ns;
                };
            }

            class Object : public GASRefCountBase
            {
            public:
                enum SlotAttribute
                {
                    aDontEnum = 1
                };
                struct DynAttrsTableType;
                class UserDataHolder;

                virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
                virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
                virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
                virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
                virtual CheckResult DeleteProperty(const Multiname& prop_name);
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
                virtual void AS3Constructor(unsigned argc, const Value* argv);
                virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall);
                virtual void InitInstance(bool extCall);
                virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotAttribute a);
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
                virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
                virtual PropRef FindDynamicSlot(const Multiname& mn);
                virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Instances::fl::Namespace& ns, UPInt& index);

                Traits& GetTraits() const { return *pTraits.GetPtr(); }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                DynAttrsTableType* pDynAttrsTable;
                UserDataHolder* pUserDataHolder;
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    protected:
                        Object(InstanceTraits::Traits& t);
                    };
                }

                namespace fl_events
                {
                    // The game's Event vftable (DAT_142ed0780) has no symbol-map name, so the ctor stores it by hand.
                    class __declspec(novtable) Event : public fl::Object
                    {
                    public:
                        Event(InstanceTraits::Traits& t)
                        : fl::Object(t)
                        , Type((*reinterpret_cast<const void* const**>(this) = DAT_142ed0780, GetVM().GetStringManager().GetEmptyStringNode()))
                        , Phase(2)
                        , Bubbles(false)
                        , Cancelable(false)
                        , DefaultPrevented(false)
                        , PropagationStopped(false)
                        , ImmPropagationStopped(false)
                        , WasDispatched(false)
                        {
                        }
                        // used by derived events: their vftable (also unnamed) is stored once the event fields are set
                        Event(InstanceTraits::Traits& t, const void* const* vt)
                        : fl::Object(t)
                        , Type((*reinterpret_cast<const void* const**>(this) = DAT_142ed0780, GetVM().GetStringManager().GetEmptyStringNode()))
                        , Phase(2)
                        , Bubbles(false)
                        , Cancelable(false)
                        , DefaultPrevented(false)
                        , PropagationStopped(false)
                        , ImmPropagationStopped(false)
                        , WasDispatched(false)
                        {
                            *reinterpret_cast<const void* const**>(this) = vt;
                        }

                        virtual const char* GetEventClassName() const;

                    protected:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);
                        virtual AS3::Object* GetEventClass() const;

                    public:
                        virtual SPtr<Event> Clone() const;


                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                        bool DefaultPrevented : 1;
                        bool PropagationStopped : 1;
                        bool ImmPropagationStopped : 1;
                        bool WasDispatched : 1;
                    };

                    // The game's AppLifecycleEvent vftable (DAT_142ed4970) has no symbol-map name, so the ctor stores it by hand.
                    class __declspec(novtable) AppLifecycleEvent : public Event
                    {
                    protected:
                        AppLifecycleEvent(InstanceTraits::Traits& t);

                    public:
                        Value Status;
                    };

                    // src: PC_PDB_2019 0x142216770
                    AppLifecycleEvent::AppLifecycleEvent(InstanceTraits::Traits& t)
                    : Event(t, DAT_142ed4970)
                    {
                        Status.SetNull();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142216770

// @f4 0x142217e00
// Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent::StageOrientationEvent   as3_obj_events_stageorientationevent.cpp:47
namespace f4m_142217e10 {
// AS3::Instances::fl_events::Event vftable
extern const void* const DAT_142ed0780[];
// AS3::Instances::fl_events::AppLifecycleEvent vftable
extern const void* const DAT_142ed4bf0[];

namespace Scaleform
{
    typedef size_t UPInt;
    class MemoryHeap;

    inline double PixelsToTwips(double x) { return x * 20.0; }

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
            ~ASString() { pNode->Release(); }

            const char* ToCStr() const { return pNode->pData; }
            bool IsNull() const;
            bool operator==(const char* str) const { return strcmp(ToCStr(), str) == 0; }

            ASStringNode* pNode;
        };

        class RefCountImplCore
        {
        public:
            virtual ~RefCountImplCore();

            int RefCount;
        };

        template <class C, int Stat>
        class RefCountBase : public RefCountImplCore
        {
        };

        class ASStringManager : public RefCountBase<ASStringManager, 324>
        {
        public:
            struct StringSetTableType;
            struct StringNodePage;
            struct TextPage;
            struct TextPageEntry;

            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

            StringSetTableType* pStringSetTable;
            MemoryHeap* pHeap;
            ASStringNode* pFreeStringNodes;
            StringNodePage* pStringNodePages;
            TextPageEntry* pFreeTextBuffers;
            TextPage* pTextBufferPages;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };

        inline bool ASString::IsNull() const { return pNode == &pNode->pManager->NullStringNode; }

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

            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                virtual void ForEachChild_GC(RefCountCollector<Stat>* prcc, void (*op)(RefCountCollector<Stat>*, const RefCountBaseGC<Stat>**)) const;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            typedef RefCountBaseGC<328> GASRefCountBase;

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(NULL) {}
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.pObject;
                    }
                    return *this;
                }
                SPtr& operator=(T* p) { return SetPtr(p); }
                SPtr& SetPtr(T* p);

                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            class Object;

            namespace Instances
            {
                namespace fl
                {
                    class Object;

                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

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
                    kThunk,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure
                };

                typedef double Number;

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                Value() : Flags(kUndefined), Bonus() {}
                Value(const ASString& v);
                Value(bool v) : Flags(kBoolean), Bonus() { value.VBool = v; }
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

                void Assign(const Value& other);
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
                void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }
                void SetNull()
                {
                    Release();
                    SetKind(kObject);
                    VUType v;
                    v.VObj = NULL;
                    value = v;
                }
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
                bool IsObject() const { KindType k = GetKind(); return k == kObject || k == kClass || k == kFunction || k == kThunkFunction; }
                Instances::fl::Object* GetObject() const { return value.VObj; }
                unsigned int AsUInt() const { return value.VUInt; }

                CheckResult ToUInt32Value();
                ASString AsString() const { return ASString(value.VStr); }
                CheckResult Convert2Number(Number& result) const;
                bool Convert2Boolean() const;

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned int Flags;
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    void* pWeakProxy;
                    void* pPtr;
                } Bonus;
                union VUType
                {
                    bool VBool;
                    unsigned int VUInt;
                    Instances::fl::Object* VObj;
                    ASStringNode* VStr;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                unsigned int Kind;
                SPtr<Instances::fl::Namespace> Obj;
                Value Name;
            };

            class Traits;
            class VMAbcFile;
            class VMAppDomain;
            class XMLSupport;
            class FlashUI;
            class SlotInfo;
            class PropRef;

            class AbsoluteIndex
            {
            public:
                __int64 Index;
            };

            class GlobalSlotIndex
            {
            public:
                UPInt Index;
            };

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                    class GlobalObject;
                }
            }

            namespace Abc
            {
                class MbiInd
                {
                public:
                    long Ind;
                };
            }

            struct ArrayDefaultPolicy
            {
                UPInt Capacity;
            };

            // Scaleform::ArrayLH<T,SID>: ArrayBase<ArrayData<T, AllocatorLH<T,SID> > > (Data, Size, Policy).
            template <class T, int SID>
            class ArrayLH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
            };

            // Scaleform::ArrayDH<T,SID>: ArrayBase<ArrayDataDH<T, AllocatorDH<T,SID> > > (Data, Size, Policy, pHeap).
            template <class T, int SID>
            class ArrayDH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
                MemoryHeap* pHeap;
            };

            template <class T, int SID>
            struct AllocatorPagedCC
            {
            };

            // Scaleform::ArrayPagedCC<T,PageSh,PtrPoolInc,SID> = ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T,SID> >:
            // Size @8, NumPages @0x10, MaxPages @0x18, Pages @0x20 (read by its ClearAndRelease 0x142084d90), then DefaultValue.
            template <class T, int PageSh, int PtrPoolInc, int SID>
            class ArrayPagedCC
            {
            public:
                AllocatorPagedCC<T, SID> Allocator;
                UPInt Size;
                UPInt NumPages;
                UPInt MaxPages;
                T** Pages;
                T DefaultValue;
            };

            class VSBase
            {
            public:
                Value* pCurrent;
                Value* pStack;
            };

            class ValueStack : public VSBase
            {
            public:
                struct Page;

                Page* pCurrentPage;
                Page* pReserved;
            };

            class VRFBase
            {
            public:
                Value* pRF;
                UPInt ReservedNum;
            };

            class ValueRegisterFile : public VRFBase
            {
            public:
                struct Page;

                unsigned short MaxReservedPageSize;
                unsigned short MaxAllocatedPageSize;
                Page* pCurrentPage;
                Page* pReserved;
            };

            class CallFrame
            {
            public:
                bool DiscardResult;
                bool ACopy;
                unsigned __int64 ScopeStackBaseInd;
                const unsigned __int64* CP;
                ValueRegisterFile* pRegisterFile;
                MemoryHeap* pHeap;
                VMAbcFile* pFile;
                Abc::MbiInd MBIIndex;
                const ArrayDH<Value, 2>* pSavedScope;
                const Traits* OriginationTraits;
                ArrayDH<Value, 2>* pScopeStack;
                Value* PrevInitialStackPos;
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
                Value* PrevFirstStackPos;
                Value Invoker;
            };

            enum BuiltinType
            {
                NumBuiltins = 65
            };

            template <class T, int Count>
            class ASStringBuiltinManagerT
            {
            public:
                ASStringNode* Builtins[Count];
                ASStringManager* pStringManager;
            };

            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateEmptyString() const { return pStringManager->CreateEmptyString(); }
                ASStringNode* GetEmptyStringNode() const { return pStringManager->GetEmptyStringNode(); }
            };

            class VM
            {
            public:
                class GCGuard
                {
                public:
                    RefCountCollector<328>* pRCC;
                };

                virtual ~VM();

                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.GetPtr(); }

                bool Initialized;
                bool InDestructor;
                bool LoadingAbcFile;
                StringManager& StringManagerRef;
                GCGuard GC;
                FlashUI& UI;
                int InInitializer;
                MemoryHeap* MHeap;
                SPtr<XMLSupport> XMLSupport_;
                ValueStack OpStack;
                ValueRegisterFile RegisterFile;
                ArrayDH<Value, 2> ScopeStack;
                bool HandleException;
                Value ExceptionObj;
                ArrayLH<Instances::fl::GlobalObject*, 2> GlobalObjects;
                ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
                SPtr<VMAppDomain> SystemDomain;
                SPtr<VMAppDomain> CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& result, Object* _class, unsigned argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), _class, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& result, Object* _class, unsigned argc, const Value* argv);
            };

            class Slots
            {
            public:
                struct Pair;
                struct SetTableType;

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332> VArray;
                SetTableType* pSetTable;
            };

            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }
                bool IsUserDefined() const { return (((unsigned __int64)Flags >> 4) & 1) != 0; }

                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;
                unsigned int MemSize;
                __int64 Flags;
                int TraitsType;
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                public:
                    SPtr<Instances::fl::Namespace> Ns;
                };
            }

            class Object : public GASRefCountBase
            {
            public:
                enum SlotAttribute
                {
                    aDontEnum = 1
                };
                struct DynAttrsTableType;
                class UserDataHolder;

                virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
                virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
                virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
                virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
                virtual CheckResult DeleteProperty(const Multiname& prop_name);
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
                virtual void AS3Constructor(unsigned argc, const Value* argv);
                virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall);
                virtual void InitInstance(bool extCall);
                virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotAttribute a);
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
                virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
                virtual PropRef FindDynamicSlot(const Multiname& mn);
                virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Instances::fl::Namespace& ns, UPInt& index);

                Traits& GetTraits() const { return *pTraits.GetPtr(); }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                DynAttrsTableType* pDynAttrsTable;
                UserDataHolder* pUserDataHolder;
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    protected:
                        Object(InstanceTraits::Traits& t);
                    };
                }

                namespace fl_events
                {
                    // The game's Event vftable (DAT_142ed0780) has no symbol-map name, so the ctor stores it by hand.
                    class __declspec(novtable) Event : public fl::Object
                    {
                    public:
                        Event(InstanceTraits::Traits& t)
                        : fl::Object(t)
                        , Type((*reinterpret_cast<const void* const**>(this) = DAT_142ed0780, GetVM().GetStringManager().GetEmptyStringNode()))
                        , Phase(2)
                        , Bubbles(false)
                        , Cancelable(false)
                        , DefaultPrevented(false)
                        , PropagationStopped(false)
                        , ImmPropagationStopped(false)
                        , WasDispatched(false)
                        {
                        }
                        // used by derived events: their vftable (also unnamed) is stored once the event fields are set
                        Event(InstanceTraits::Traits& t, const void* const* vt)
                        : fl::Object(t)
                        , Type((*reinterpret_cast<const void* const**>(this) = DAT_142ed0780, GetVM().GetStringManager().GetEmptyStringNode()))
                        , Phase(2)
                        , Bubbles(false)
                        , Cancelable(false)
                        , DefaultPrevented(false)
                        , PropagationStopped(false)
                        , ImmPropagationStopped(false)
                        , WasDispatched(false)
                        {
                            *reinterpret_cast<const void* const**>(this) = vt;
                        }

                        virtual const char* GetEventClassName() const;

                    protected:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);
                        virtual AS3::Object* GetEventClass() const;

                    public:
                        virtual SPtr<Event> Clone() const;


                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                        bool DefaultPrevented : 1;
                        bool PropagationStopped : 1;
                        bool ImmPropagationStopped : 1;
                        bool WasDispatched : 1;
                    };

                    // The game's StageOrientationEvent vftable (DAT_142ed4bf0) has no symbol-map name, so the ctor stores it by hand.
                    class __declspec(novtable) StageOrientationEvent : public Event
                    {
                    protected:
                        StageOrientationEvent(InstanceTraits::Traits& t);

                    public:
                        Value BeforeOrientation;
                        Value AfterOrientation;
                    };

                    // src: PC_PDB_2019 0x142217e10
                    StageOrientationEvent::StageOrientationEvent(InstanceTraits::Traits& t)
                    : Event(t, DAT_142ed4bf0)
                    {
                        BeforeOrientation.SetNull();
                        AfterOrientation.SetNull();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142217e10

// @f4 0x142218f10
// Scaleform::GFx::AS3::ClassTraits::fl_events::ErrorEvent::~ErrorEvent
namespace f4m_142218f20 {
// src: PC_PDB_2019 0x142218f20

namespace Scaleform { namespace GFx { namespace AS3 {

template <unsigned Size>
class RefCountBaseGC;

namespace ClassTraits { namespace fl_events { class ErrorEvent; } }

// Reference-counted base of every ActionScript object. The low 22 bits of RefCount hold the count,
// the upper bits the collector state.
template <unsigned Size>
class RefCountBaseGC
{
public:
    const void* vfptr;      // 0x00
    void*       unk08;      // 0x08
    void*       unk10;      // 0x10
    void*       unk18;      // 0x18
    unsigned    RefCount;   // 0x20
    unsigned    unk24;      // 0x24

private:
    void ReleaseInternal() const;
    friend class ClassTraits::fl_events::ErrorEvent;
};

class Global;

// Common base of the class-traits and instance-traits objects.
class Traits
{
public:
    virtual ~Traits();

    void*     unk08;
    void*     unk10;
    void*     unk18;
    void*     unk20;
    void*     unk28;
    void*     unk30;
    void*     unk38;
    void*     unk40;
    void*     unk48;
    void*     unk50;
    void*     unk58;
    void*     unk60;
    void*     unk68;
    void*     unk70;
    void*     unk78;
    Global*   pGlobal;      // 0x80
};

namespace ClassTraits { namespace fl
{
class Object : public Scaleform::GFx::AS3::Traits
{
};

class Event : public Object
{
};
}}

namespace ClassTraits { namespace fl_events
{
class TextEvent : public ClassTraits::fl::Event
{
};

// The class-traits object of a class is destroyed by its type's own destructor; its vfptr is set by
// the constructor that lives in its type's unit, so this unit never writes it.
class __declspec(novtable) ErrorEvent : public TextEvent
{
public:
    virtual ~ErrorEvent();

    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    RefCountBaseGC<328>* pInstanceTraits;   // 0xC8
};

// A static instance-traits reference is stored with its low bit set, so dropping it only takes the bit
// off the pointer. A counted reference decrements the count and releases the object at zero.
ErrorEvent::~ErrorEvent()
{
    RefCountBaseGC<328>* pobj = pInstanceTraits;
    if (pobj)
    {
        if ((uintptr_t)pobj & 1)
            pInstanceTraits = (RefCountBaseGC<328>*)((uintptr_t)pobj - 1);
        else if (pobj->RefCount & 0x3fffff)
        {
            pobj->RefCount = pobj->RefCount - 1;
            pobj->ReleaseInternal();
        }
    }
}

}}

} } }
}   // namespace f4m_142218f20

// @f4 0x14221b7e0
// Scaleform::GFx::AS3::ClassTraits::fl_events::IMEEvent::`scalar deleting destructor'
namespace f4m_14221b7f0 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void Free(void* ptr);
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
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
class Object : public RefCountBaseGC<328> {};
template <class T>
class SPtr {
public:
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    T* pObject;
};
class Traits {
public:
    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    virtual ~Traits();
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
namespace ClassTraits { namespace fl_events {
class __declspec(novtable) IMEEvent : public Traits {
public:
    void* fl_events_IMEEvent_scalar_deleting_destructor(unsigned int flags);
    SPtr<Object> spClass;   // c8
};
}}
}}}

using Scaleform::GFx::AS3::ClassTraits::fl_events::IMEEvent;

// src: PC_PDB_2019 0x14221b7f0 (IMEEvent::`scalar deleting destructor')
void* IMEEvent::fl_events_IMEEvent_scalar_deleting_destructor(unsigned int flags) {
    this->IMEEvent::~IMEEvent();
    if (flags & 1)
        IMEEvent::operator delete(this);
    return this;
}
}   // namespace f4m_14221b7f0

// @f4 0x14221c900
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::`scalar deleting destructor'
namespace f4m_14221c910 {
namespace Scaleform {

// The engine's global heap; Free is the thirteenth virtual function.
class MemoryHeap {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc01() = 0;
    virtual void VFunc02() = 0;
    virtual void VFunc03() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc05() = 0;
    virtual void VFunc06() = 0;
    virtual void VFunc07() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc09() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc11() = 0;
    virtual void Free(void* p) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace GFx { namespace AS3 {

// The garbage-collected reference count of AS3 objects.
template <int Stat>
class RefCountBaseGC {
public:
    enum { Mask_RefCount = 0x3fffff };

    void Release() const
    {
        if ((RefCount & Mask_RefCount) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

    char unk000[0x20];
    mutable uint32_t RefCount;   // 0x20

private:
    void ReleaseInternal() const;
};

// A strong reference to a collected object; a set low bit marks a pointer that holds no reference.
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}
    ~SPtr()
    {
        if (pObject) {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

namespace Instances {

namespace fl_display {
class InteractiveObject : public RefCountBaseGC<328> {};
}

namespace fl_events {

// src: PC_PDB_2019 (Event: 0x60 bytes with its vtable)
class Event {
public:
    Event();
    virtual ~Event();

    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }

    char unk008[0x58];
};

// src: PC_PDB_2019 0x14221c910
class TouchEvent : public Event {
public:
    bool AltKey;              // 0x60
    bool CtrlKey;             // 0x61
    bool ShiftKey;            // 0x62
    bool CommandKey;          // 0x63
    bool ControlKey;          // 0x64
    SPtr<fl_display::InteractiveObject> RelatedObj;   // 0x68
    double LocalX;            // 0x70
    double LocalY;            // 0x78
    double SizeX;             // 0x80
    double SizeY;             // 0x88
    double StageX;            // 0x90
    double StageY;            // 0x98
    double Pressure;          // 0xa0
    long TouchPointID;        // 0xa8
    bool PrimaryPoint;        // 0xac
    bool LocalInitialized;    // 0xad
};

} }   // namespace Instances::fl_events

template <class T> T* Create() { return new T; }
template Instances::fl_events::TouchEvent* Create<Instances::fl_events::TouchEvent>();

} }   // namespace GFx::AS3
}   // namespace Scaleform
}   // namespace f4m_14221c910

// @f4 0x14221cd30
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::AS3Constructor   as3_obj_events_gestureevent.cpp:289
namespace f4m_14221cd40 {
namespace Scaleform
{
    typedef size_t UPInt;
    class MemoryHeap;

    inline double PixelsToTwips(double x) { return x * 20.0; }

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
            ~ASString() { pNode->Release(); }

            const char* ToCStr() const { return pNode->pData; }
            bool IsNull() const;
            bool operator==(const char* str) const { return strcmp(ToCStr(), str) == 0; }

            ASStringNode* pNode;
        };

        class RefCountImplCore
        {
        public:
            virtual ~RefCountImplCore();

            int RefCount;
        };

        template <class C, int Stat>
        class RefCountBase : public RefCountImplCore
        {
        };

        class ASStringManager : public RefCountBase<ASStringManager, 324>
        {
        public:
            struct StringSetTableType;
            struct StringNodePage;
            struct TextPage;
            struct TextPageEntry;

            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }

            StringSetTableType* pStringSetTable;
            MemoryHeap* pHeap;
            ASStringNode* pFreeStringNodes;
            StringNodePage* pStringNodePages;
            TextPageEntry* pFreeTextBuffers;
            TextPage* pTextBufferPages;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };

        inline bool ASString::IsNull() const { return pNode == &pNode->pManager->NullStringNode; }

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

            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                virtual void ForEachChild_GC(RefCountCollector<Stat>* prcc, void (*op)(RefCountCollector<Stat>*, const RefCountBaseGC<Stat>**)) const;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            typedef RefCountBaseGC<328> GASRefCountBase;

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(NULL) {}
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.pObject;
                    }
                    return *this;
                }
                SPtr& operator=(T* p) { return SetPtr(p); }
                SPtr& SetPtr(T* p);

                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            class Object;

            namespace Instances
            {
                namespace fl
                {
                    class Object;

                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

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
                    kThunk,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure
                };

                typedef double Number;

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                Value() : Flags(kUndefined), Bonus(NULL) {}
                Value(const ASString& v);
                Value(bool v) : Flags(kBoolean), Bonus(NULL) { value.VBool = v; }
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

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
                bool IsObject() const { KindType k = GetKind(); return k == kObject || k == kClass || k == kFunction || k == kThunkFunction; }
                Instances::fl::Object* GetObject() const { return value.VObj; }
                unsigned int AsUInt() const { return value.VUInt; }

                CheckResult ToUInt32Value();
                ASString AsString() const { return ASString(value.VStr); }
                CheckResult Convert2Number(Number& result) const;
                bool Convert2Boolean() const;

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned int Flags;
                void* Bonus;
                union
                {
                    bool VBool;
                    unsigned int VUInt;
                    Instances::fl::Object* VObj;
                    ASStringNode* VStr;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                unsigned int Kind;
                SPtr<Instances::fl::Namespace> Obj;
                Value Name;
            };

            class Traits;
            class VMAbcFile;
            class VMAppDomain;
            class XMLSupport;
            class FlashUI;
            class SlotInfo;
            class PropRef;

            class AbsoluteIndex
            {
            public:
                __int64 Index;
            };

            class GlobalSlotIndex
            {
            public:
                UPInt Index;
            };

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                    class GlobalObject;
                }
            }

            namespace Abc
            {
                class MbiInd
                {
                public:
                    long Ind;
                };
            }

            struct ArrayDefaultPolicy
            {
                UPInt Capacity;
            };

            // Scaleform::ArrayLH<T,SID>: ArrayBase<ArrayData<T, AllocatorLH<T,SID> > > (Data, Size, Policy).
            template <class T, int SID>
            class ArrayLH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
            };

            // Scaleform::ArrayDH<T,SID>: ArrayBase<ArrayDataDH<T, AllocatorDH<T,SID> > > (Data, Size, Policy, pHeap).
            template <class T, int SID>
            class ArrayDH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
                MemoryHeap* pHeap;
            };

            template <class T, int SID>
            struct AllocatorPagedCC
            {
            };

            // Scaleform::ArrayPagedCC<T,PageSh,PtrPoolInc,SID> = ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T,SID> >:
            // Size @8, NumPages @0x10, MaxPages @0x18, Pages @0x20 (read by its ClearAndRelease 0x142084d90), then DefaultValue.
            template <class T, int PageSh, int PtrPoolInc, int SID>
            class ArrayPagedCC
            {
            public:
                AllocatorPagedCC<T, SID> Allocator;
                UPInt Size;
                UPInt NumPages;
                UPInt MaxPages;
                T** Pages;
                T DefaultValue;
            };

            class VSBase
            {
            public:
                Value* pCurrent;
                Value* pStack;
            };

            class ValueStack : public VSBase
            {
            public:
                struct Page;

                Page* pCurrentPage;
                Page* pReserved;
            };

            class VRFBase
            {
            public:
                Value* pRF;
                UPInt ReservedNum;
            };

            class ValueRegisterFile : public VRFBase
            {
            public:
                struct Page;

                unsigned short MaxReservedPageSize;
                unsigned short MaxAllocatedPageSize;
                Page* pCurrentPage;
                Page* pReserved;
            };

            class CallFrame
            {
            public:
                bool DiscardResult;
                bool ACopy;
                unsigned __int64 ScopeStackBaseInd;
                const unsigned __int64* CP;
                ValueRegisterFile* pRegisterFile;
                MemoryHeap* pHeap;
                VMAbcFile* pFile;
                Abc::MbiInd MBIIndex;
                const ArrayDH<Value, 2>* pSavedScope;
                const Traits* OriginationTraits;
                ArrayDH<Value, 2>* pScopeStack;
                Value* PrevInitialStackPos;
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
                Value* PrevFirstStackPos;
                Value Invoker;
            };

            enum BuiltinType
            {
                NumBuiltins = 65
            };

            template <class T, int Count>
            class ASStringBuiltinManagerT
            {
            public:
                ASStringNode* Builtins[Count];
                ASStringManager* pStringManager;
            };

            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
            };

            class VM
            {
            public:
                class GCGuard
                {
                public:
                    RefCountCollector<328>* pRCC;
                };

                virtual ~VM();

                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.GetPtr(); }

                bool Initialized;
                bool InDestructor;
                bool LoadingAbcFile;
                StringManager& StringManagerRef;
                GCGuard GC;
                FlashUI& UI;
                int InInitializer;
                MemoryHeap* MHeap;
                SPtr<XMLSupport> XMLSupport_;
                ValueStack OpStack;
                ValueRegisterFile RegisterFile;
                ArrayDH<Value, 2> ScopeStack;
                bool HandleException;
                Value ExceptionObj;
                ArrayLH<Instances::fl::GlobalObject*, 2> GlobalObjects;
                ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
                SPtr<VMAppDomain> SystemDomain;
                SPtr<VMAppDomain> CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& result, Object* _class, unsigned argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), _class, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& result, Object* _class, unsigned argc, const Value* argv);
            };

            class Slots
            {
            public:
                struct Pair;
                struct SetTableType;

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332> VArray;
                SetTableType* pSetTable;
            };

            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }
                bool IsUserDefined() const { return (((unsigned __int64)Flags >> 4) & 1) != 0; }

                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;
                unsigned int MemSize;
                __int64 Flags;
                int TraitsType;
                VM* pVM;
            };

            class Object : public GASRefCountBase
            {
            public:
                enum SlotAttribute
                {
                    aDontEnum = 1
                };
                struct DynAttrsTableType;
                class UserDataHolder;

                virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
                virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
                virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
                virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
                virtual CheckResult DeleteProperty(const Multiname& prop_name);
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
                virtual void AS3Constructor(unsigned argc, const Value* argv);
                virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall);
                virtual void InitInstance(bool extCall);
                virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotAttribute a);
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
                virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
                virtual PropRef FindDynamicSlot(const Multiname& mn);
                virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Instances::fl::Namespace& ns, UPInt& index);

                Traits& GetTraits() const { return *pTraits.GetPtr(); }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                DynAttrsTableType* pDynAttrsTable;
                UserDataHolder* pUserDataHolder;
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    };
                }

                namespace fl_events
                {
                    class Event : public fl::Object
                    {
                    public:
                        virtual const char* GetEventClassName() const;

                    protected:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);
                        virtual AS3::Object* GetEventClass() const;

                    public:
                        virtual SPtr<Event> Clone() const;


                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                        bool DefaultPrevented : 1;
                        bool PropagationStopped : 1;
                        bool ImmPropagationStopped : 1;
                        bool WasDispatched : 1;
                    };

                    class GestureEvent : public Event
                    {
                    public:
                        enum PhaseType
                        {
                            PhaseNone,
                            PhaseAll,
                            PhaseBegin,
                            PhaseEnd,
                            PhaseUpdate
                        };

                        virtual void AS3Constructor(unsigned argc, const Value* argv);

                        void phaseSet(const Value& result, const ASString& value)
                        {
                            if (value.IsNull())
                                Phase = PhaseNone;
                            else if (value == "all")
                                Phase = PhaseAll;
                            else if (value == "begin")
                                Phase = PhaseBegin;
                            else if (value == "end")
                                Phase = PhaseEnd;
                            else if (value == "update")
                                Phase = PhaseUpdate;
                            else
                                Phase = PhaseNone;
                        }
                        void localXSet(const Value& result, Value::Number value)
                        {
                            LocalInitialized = true;
                            LocalX = PixelsToTwips(value);
                        }
                        void localYSet(const Value& result, Value::Number value)
                        {
                            LocalInitialized = true;
                            LocalY = PixelsToTwips(value);
                        }

                        bool AltKey;
                        bool CtrlKey;
                        bool ShiftKey;
                        bool CommandKey;
                        bool ControlKey;
                        double LocalX;
                        double LocalY;
                        double StageX;
                        double StageY;
                        PhaseType Phase;
                        bool LocalInitialized;
                    };

                    // src: PC_PDB_2019 0x14221cd40
                    void GestureEvent::AS3Constructor(unsigned argc, const Value* argv)
                    {
                        Event::AS3Constructor(argc, argv);

                        if (argc >= 4)
                        {
                            Value r;
                            phaseSet(r, argv[3].AsString());
                        }
                        if (argc >= 5)
                        {
                            Value::Number v;
                            argv[4].Convert2Number(v);
                            LocalInitialized = true;
                            LocalX = PixelsToTwips(v);
                        }
                        if (argc >= 6)
                        {
                            Value::Number v;
                            argv[5].Convert2Number(v);
                            LocalInitialized = true;
                            LocalY = PixelsToTwips(v);
                        }
                        if (argc >= 7)
                            CtrlKey = argv[6].Convert2Boolean();
                        if (argc >= 8)
                            AltKey = argv[7].Convert2Boolean();
                        if (argc >= 9)
                            ShiftKey = argv[8].Convert2Boolean();
                        if (argc >= 10)
                            CommandKey = argv[9].Convert2Boolean();
                        if (argc >= 11)
                            ControlKey = argv[10].Convert2Boolean();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14221cd40

// @f4 0x14221d0f0
// Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent::AS3Constructor   as3_obj_events_pressandtapgestureevent.cpp:155
namespace f4m_14221d100 {
namespace Scaleform
{
    typedef size_t UPInt;
    class MemoryHeap;

    inline double PixelsToTwips(double x) { return x * 20.0; }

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
            ~ASString() { pNode->Release(); }

            const char* ToCStr() const { return pNode->pData; }
            bool IsNull() const;
            bool operator==(const char* str) const { return strcmp(ToCStr(), str) == 0; }

            ASStringNode* pNode;
        };

        class RefCountImplCore
        {
        public:
            virtual ~RefCountImplCore();

            int RefCount;
        };

        template <class C, int Stat>
        class RefCountBase : public RefCountImplCore
        {
        };

        class ASStringManager : public RefCountBase<ASStringManager, 324>
        {
        public:
            struct StringSetTableType;
            struct StringNodePage;
            struct TextPage;
            struct TextPageEntry;

            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }

            StringSetTableType* pStringSetTable;
            MemoryHeap* pHeap;
            ASStringNode* pFreeStringNodes;
            StringNodePage* pStringNodePages;
            TextPageEntry* pFreeTextBuffers;
            TextPage* pTextBufferPages;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };

        inline bool ASString::IsNull() const { return pNode == &pNode->pManager->NullStringNode; }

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

            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                virtual void ForEachChild_GC(RefCountCollector<Stat>* prcc, void (*op)(RefCountCollector<Stat>*, const RefCountBaseGC<Stat>**)) const;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            typedef RefCountBaseGC<328> GASRefCountBase;

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(NULL) {}
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.pObject;
                    }
                    return *this;
                }
                SPtr& operator=(T* p) { return SetPtr(p); }
                SPtr& SetPtr(T* p);

                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            class Object;

            namespace Instances
            {
                namespace fl
                {
                    class Object;

                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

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
                    kThunk,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure
                };

                typedef double Number;

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                Value() : Flags(kUndefined), Bonus(NULL) {}
                Value(const ASString& v);
                Value(bool v) : Flags(kBoolean), Bonus(NULL) { value.VBool = v; }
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

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
                bool IsObject() const { KindType k = GetKind(); return k == kObject || k == kClass || k == kFunction || k == kThunkFunction; }
                Instances::fl::Object* GetObject() const { return value.VObj; }
                unsigned int AsUInt() const { return value.VUInt; }

                CheckResult ToUInt32Value();
                ASString AsString() const { return ASString(value.VStr); }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2Number(Number& result) const;
                bool Convert2Boolean() const;

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned int Flags;
                void* Bonus;
                union
                {
                    bool VBool;
                    unsigned int VUInt;
                    Instances::fl::Object* VObj;
                    ASStringNode* VStr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                unsigned int Kind;
                SPtr<Instances::fl::Namespace> Obj;
                Value Name;
            };

            class Traits;
            class VMAbcFile;
            class VMAppDomain;
            class XMLSupport;
            class FlashUI;
            class SlotInfo;
            class PropRef;

            class AbsoluteIndex
            {
            public:
                __int64 Index;
            };

            class GlobalSlotIndex
            {
            public:
                UPInt Index;
            };

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                    class GlobalObject;
                }
            }

            namespace Abc
            {
                class MbiInd
                {
                public:
                    long Ind;
                };
            }

            struct ArrayDefaultPolicy
            {
                UPInt Capacity;
            };

            // Scaleform::ArrayLH<T,SID>: ArrayBase<ArrayData<T, AllocatorLH<T,SID> > > (Data, Size, Policy).
            template <class T, int SID>
            class ArrayLH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
            };

            // Scaleform::ArrayDH<T,SID>: ArrayBase<ArrayDataDH<T, AllocatorDH<T,SID> > > (Data, Size, Policy, pHeap).
            template <class T, int SID>
            class ArrayDH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
                MemoryHeap* pHeap;
            };

            template <class T, int SID>
            struct AllocatorPagedCC
            {
            };

            // Scaleform::ArrayPagedCC<T,PageSh,PtrPoolInc,SID> = ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T,SID> >:
            // Size @8, NumPages @0x10, MaxPages @0x18, Pages @0x20 (read by its ClearAndRelease 0x142084d90), then DefaultValue.
            template <class T, int PageSh, int PtrPoolInc, int SID>
            class ArrayPagedCC
            {
            public:
                AllocatorPagedCC<T, SID> Allocator;
                UPInt Size;
                UPInt NumPages;
                UPInt MaxPages;
                T** Pages;
                T DefaultValue;
            };

            class VSBase
            {
            public:
                Value* pCurrent;
                Value* pStack;
            };

            class ValueStack : public VSBase
            {
            public:
                struct Page;

                Page* pCurrentPage;
                Page* pReserved;
            };

            class VRFBase
            {
            public:
                Value* pRF;
                UPInt ReservedNum;
            };

            class ValueRegisterFile : public VRFBase
            {
            public:
                struct Page;

                unsigned short MaxReservedPageSize;
                unsigned short MaxAllocatedPageSize;
                Page* pCurrentPage;
                Page* pReserved;
            };

            class CallFrame
            {
            public:
                bool DiscardResult;
                bool ACopy;
                unsigned __int64 ScopeStackBaseInd;
                const unsigned __int64* CP;
                ValueRegisterFile* pRegisterFile;
                MemoryHeap* pHeap;
                VMAbcFile* pFile;
                Abc::MbiInd MBIIndex;
                const ArrayDH<Value, 2>* pSavedScope;
                const Traits* OriginationTraits;
                ArrayDH<Value, 2>* pScopeStack;
                Value* PrevInitialStackPos;
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
                Value* PrevFirstStackPos;
                Value Invoker;
            };

            enum BuiltinType
            {
                NumBuiltins = 65
            };

            template <class T, int Count>
            class ASStringBuiltinManagerT
            {
            public:
                ASStringNode* Builtins[Count];
                ASStringManager* pStringManager;
            };

            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
            };

            class VM
            {
            public:
                class GCGuard
                {
                public:
                    RefCountCollector<328>* pRCC;
                };

                virtual ~VM();

                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.GetPtr(); }

                bool Initialized;
                bool InDestructor;
                bool LoadingAbcFile;
                StringManager& StringManagerRef;
                GCGuard GC;
                FlashUI& UI;
                int InInitializer;
                MemoryHeap* MHeap;
                SPtr<XMLSupport> XMLSupport_;
                ValueStack OpStack;
                ValueRegisterFile RegisterFile;
                ArrayDH<Value, 2> ScopeStack;
                bool HandleException;
                Value ExceptionObj;
                ArrayLH<Instances::fl::GlobalObject*, 2> GlobalObjects;
                ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
                SPtr<VMAppDomain> SystemDomain;
                SPtr<VMAppDomain> CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& result, Object* _class, unsigned argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), _class, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& result, Object* _class, unsigned argc, const Value* argv);
            };

            class Slots
            {
            public:
                struct Pair;
                struct SetTableType;

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332> VArray;
                SetTableType* pSetTable;
            };

            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }
                bool IsUserDefined() const { return (((unsigned __int64)Flags >> 4) & 1) != 0; }

                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;
                unsigned int MemSize;
                __int64 Flags;
                int TraitsType;
                VM* pVM;
            };

            class Object : public GASRefCountBase
            {
            public:
                enum SlotAttribute
                {
                    aDontEnum = 1
                };
                struct DynAttrsTableType;
                class UserDataHolder;

                virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
                virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
                virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
                virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
                virtual CheckResult DeleteProperty(const Multiname& prop_name);
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
                virtual void AS3Constructor(unsigned argc, const Value* argv);
                virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall);
                virtual void InitInstance(bool extCall);
                virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotAttribute a);
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
                virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
                virtual PropRef FindDynamicSlot(const Multiname& mn);
                virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Instances::fl::Namespace& ns, UPInt& index);

                Traits& GetTraits() const { return *pTraits.GetPtr(); }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                DynAttrsTableType* pDynAttrsTable;
                UserDataHolder* pUserDataHolder;
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    };
                }

                namespace fl_events
                {
                    class Event : public fl::Object
                    {
                    public:
                        virtual const char* GetEventClassName() const;

                    protected:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);
                        virtual AS3::Object* GetEventClass() const;

                    public:
                        virtual SPtr<Event> Clone() const;


                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                        bool DefaultPrevented : 1;
                        bool PropagationStopped : 1;
                        bool ImmPropagationStopped : 1;
                        bool WasDispatched : 1;
                    };

                    class GestureEvent : public Event
                    {
                    public:
                        enum PhaseType
                        {
                            PhaseNone,
                            PhaseAll,
                            PhaseBegin,
                            PhaseEnd,
                            PhaseUpdate
                        };

                        virtual void AS3Constructor(unsigned argc, const Value* argv);

                        void phaseSet(const Value& result, const ASString& value)
                        {
                            if (value.IsNull())
                                Phase = PhaseNone;
                            else if (value == "all")
                                Phase = PhaseAll;
                            else if (value == "begin")
                                Phase = PhaseBegin;
                            else if (value == "end")
                                Phase = PhaseEnd;
                            else if (value == "update")
                                Phase = PhaseUpdate;
                            else
                                Phase = PhaseNone;
                        }
                        void InitLocalCoords();
                        void localXSet(const Value& result, Value::Number value)
                        {
                            InitLocalCoords();
                            LocalX = PixelsToTwips(value);
                        }
                        void localYSet(const Value& result, Value::Number value)
                        {
                            InitLocalCoords();
                            LocalY = PixelsToTwips(value);
                        }

                        bool AltKey;
                        bool CtrlKey;
                        bool ShiftKey;
                        bool CommandKey;
                        bool ControlKey;
                        double LocalX;
                        double LocalY;
                        double StageX;
                        double StageY;
                        PhaseType Phase;
                        bool LocalInitialized;
                    };

                    class PressAndTapGestureEvent : public GestureEvent
                    {
                    protected:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);

                        void InitLocalCoords();

                    public:
                        void tapLocalXSet(const Value& result, Value::Number value)
                        {
                            InitLocalCoords();
                            TapLocalX = PixelsToTwips(value);
                        }
                        void tapLocalYSet(const Value& result, Value::Number value)
                        {
                            InitLocalCoords();
                            TapLocalY = PixelsToTwips(value);
                        }

                        double TapLocalX;
                        double TapLocalY;
                        double TapStageX;
                        double TapStageY;
                        bool LocalInitialized;
                        bool TapStageSet;
                    };

                    // src: PC_PDB_2019 0x14221d100
                    void PressAndTapGestureEvent::AS3Constructor(unsigned argc, const Value* argv)
                    {
                        Event::AS3Constructor(argc, argv);

                        if (argc >= 4)
                        {
                            Value r;
                            phaseSet(r, argv[3].AsString());
                        }
                        if (argc >= 5)
                        {
                            Value r;
                            localXSet(r, argv[4].AsNumber());
                        }
                        if (argc >= 6)
                        {
                            Value r;
                            localYSet(r, argv[5].AsNumber());
                        }
                        if (argc >= 7)
                        {
                            Value r;
                            tapLocalXSet(r, argv[6].AsNumber());
                        }
                        if (argc >= 8)
                        {
                            Value r;
                            tapLocalYSet(r, argv[7].AsNumber());
                        }
                        if (argc >= 9)
                            CtrlKey = argv[8].Convert2Boolean();
                        if (argc >= 10)
                            AltKey = argv[9].Convert2Boolean();
                        if (argc >= 11)
                            ShiftKey = argv[10].Convert2Boolean();
                        if (argc >= 12)
                            CommandKey = argv[11].Convert2Boolean();
                        if (argc >= 13)
                            ControlKey = argv[12].Convert2Boolean();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14221d100

// @f4 0x14221d670
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::AS3Constructor   as3_obj_events_transformgestureevent.cpp:196
namespace f4m_14221d680 {
namespace Scaleform
{
    typedef size_t UPInt;
    class MemoryHeap;

    inline double PixelsToTwips(double x) { return x * 20.0; }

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
            ~ASString() { pNode->Release(); }

            const char* ToCStr() const { return pNode->pData; }
            bool IsNull() const;
            bool operator==(const char* str) const { return strcmp(ToCStr(), str) == 0; }

            ASStringNode* pNode;
        };

        class RefCountImplCore
        {
        public:
            virtual ~RefCountImplCore();

            int RefCount;
        };

        template <class C, int Stat>
        class RefCountBase : public RefCountImplCore
        {
        };

        class ASStringManager : public RefCountBase<ASStringManager, 324>
        {
        public:
            struct StringSetTableType;
            struct StringNodePage;
            struct TextPage;
            struct TextPageEntry;

            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }

            StringSetTableType* pStringSetTable;
            MemoryHeap* pHeap;
            ASStringNode* pFreeStringNodes;
            StringNodePage* pStringNodePages;
            TextPageEntry* pFreeTextBuffers;
            TextPage* pTextBufferPages;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };

        inline bool ASString::IsNull() const { return pNode == &pNode->pManager->NullStringNode; }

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

            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                virtual void ForEachChild_GC(RefCountCollector<Stat>* prcc, void (*op)(RefCountCollector<Stat>*, const RefCountBaseGC<Stat>**)) const;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            typedef RefCountBaseGC<328> GASRefCountBase;

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(NULL) {}
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.pObject;
                    }
                    return *this;
                }
                SPtr& operator=(T* p) { return SetPtr(p); }
                SPtr& SetPtr(T* p);

                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            class Object;

            namespace Instances
            {
                namespace fl
                {
                    class Object;

                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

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
                    kThunk,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure
                };

                typedef double Number;

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                Value() : Flags(kUndefined), Bonus(NULL) {}
                Value(const ASString& v);
                Value(bool v) : Flags(kBoolean), Bonus(NULL) { value.VBool = v; }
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

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
                bool IsObject() const { KindType k = GetKind(); return k == kObject || k == kClass || k == kFunction || k == kThunkFunction; }
                Instances::fl::Object* GetObject() const { return value.VObj; }
                unsigned int AsUInt() const { return value.VUInt; }

                CheckResult ToUInt32Value();
                ASString AsString() const { return ASString(value.VStr); }
                CheckResult Convert2Number(Number& result) const;
                bool Convert2Boolean() const;

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned int Flags;
                void* Bonus;
                union
                {
                    bool VBool;
                    unsigned int VUInt;
                    Instances::fl::Object* VObj;
                    ASStringNode* VStr;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                unsigned int Kind;
                SPtr<Instances::fl::Namespace> Obj;
                Value Name;
            };

            class Traits;
            class VMAbcFile;
            class VMAppDomain;
            class XMLSupport;
            class FlashUI;
            class SlotInfo;
            class PropRef;

            class AbsoluteIndex
            {
            public:
                __int64 Index;
            };

            class GlobalSlotIndex
            {
            public:
                UPInt Index;
            };

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                    class GlobalObject;
                }
            }

            namespace Abc
            {
                class MbiInd
                {
                public:
                    long Ind;
                };
            }

            struct ArrayDefaultPolicy
            {
                UPInt Capacity;
            };

            // Scaleform::ArrayLH<T,SID>: ArrayBase<ArrayData<T, AllocatorLH<T,SID> > > (Data, Size, Policy).
            template <class T, int SID>
            class ArrayLH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
            };

            // Scaleform::ArrayDH<T,SID>: ArrayBase<ArrayDataDH<T, AllocatorDH<T,SID> > > (Data, Size, Policy, pHeap).
            template <class T, int SID>
            class ArrayDH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
                MemoryHeap* pHeap;
            };

            template <class T, int SID>
            struct AllocatorPagedCC
            {
            };

            // Scaleform::ArrayPagedCC<T,PageSh,PtrPoolInc,SID> = ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T,SID> >:
            // Size @8, NumPages @0x10, MaxPages @0x18, Pages @0x20 (read by its ClearAndRelease 0x142084d90), then DefaultValue.
            template <class T, int PageSh, int PtrPoolInc, int SID>
            class ArrayPagedCC
            {
            public:
                AllocatorPagedCC<T, SID> Allocator;
                UPInt Size;
                UPInt NumPages;
                UPInt MaxPages;
                T** Pages;
                T DefaultValue;
            };

            class VSBase
            {
            public:
                Value* pCurrent;
                Value* pStack;
            };

            class ValueStack : public VSBase
            {
            public:
                struct Page;

                Page* pCurrentPage;
                Page* pReserved;
            };

            class VRFBase
            {
            public:
                Value* pRF;
                UPInt ReservedNum;
            };

            class ValueRegisterFile : public VRFBase
            {
            public:
                struct Page;

                unsigned short MaxReservedPageSize;
                unsigned short MaxAllocatedPageSize;
                Page* pCurrentPage;
                Page* pReserved;
            };

            class CallFrame
            {
            public:
                bool DiscardResult;
                bool ACopy;
                unsigned __int64 ScopeStackBaseInd;
                const unsigned __int64* CP;
                ValueRegisterFile* pRegisterFile;
                MemoryHeap* pHeap;
                VMAbcFile* pFile;
                Abc::MbiInd MBIIndex;
                const ArrayDH<Value, 2>* pSavedScope;
                const Traits* OriginationTraits;
                ArrayDH<Value, 2>* pScopeStack;
                Value* PrevInitialStackPos;
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
                Value* PrevFirstStackPos;
                Value Invoker;
            };

            enum BuiltinType
            {
                NumBuiltins = 65
            };

            template <class T, int Count>
            class ASStringBuiltinManagerT
            {
            public:
                ASStringNode* Builtins[Count];
                ASStringManager* pStringManager;
            };

            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
            };

            class VM
            {
            public:
                class GCGuard
                {
                public:
                    RefCountCollector<328>* pRCC;
                };

                virtual ~VM();

                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.GetPtr(); }

                bool Initialized;
                bool InDestructor;
                bool LoadingAbcFile;
                StringManager& StringManagerRef;
                GCGuard GC;
                FlashUI& UI;
                int InInitializer;
                MemoryHeap* MHeap;
                SPtr<XMLSupport> XMLSupport_;
                ValueStack OpStack;
                ValueRegisterFile RegisterFile;
                ArrayDH<Value, 2> ScopeStack;
                bool HandleException;
                Value ExceptionObj;
                ArrayLH<Instances::fl::GlobalObject*, 2> GlobalObjects;
                ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
                SPtr<VMAppDomain> SystemDomain;
                SPtr<VMAppDomain> CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& result, Object* _class, unsigned argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), _class, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& result, Object* _class, unsigned argc, const Value* argv);
            };

            class Slots
            {
            public:
                struct Pair;
                struct SetTableType;

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332> VArray;
                SetTableType* pSetTable;
            };

            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }
                bool IsUserDefined() const { return (((unsigned __int64)Flags >> 4) & 1) != 0; }

                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;
                unsigned int MemSize;
                __int64 Flags;
                int TraitsType;
                VM* pVM;
            };

            class Object : public GASRefCountBase
            {
            public:
                enum SlotAttribute
                {
                    aDontEnum = 1
                };
                struct DynAttrsTableType;
                class UserDataHolder;

                virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
                virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
                virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
                virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
                virtual CheckResult DeleteProperty(const Multiname& prop_name);
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
                virtual void AS3Constructor(unsigned argc, const Value* argv);
                virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall);
                virtual void InitInstance(bool extCall);
                virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotAttribute a);
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
                virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
                virtual PropRef FindDynamicSlot(const Multiname& mn);
                virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Instances::fl::Namespace& ns, UPInt& index);

                Traits& GetTraits() const { return *pTraits.GetPtr(); }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                DynAttrsTableType* pDynAttrsTable;
                UserDataHolder* pUserDataHolder;
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    };
                }

                namespace fl_events
                {
                    class Event : public fl::Object
                    {
                    public:
                        virtual const char* GetEventClassName() const;

                    protected:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);
                        virtual AS3::Object* GetEventClass() const;

                    public:
                        virtual SPtr<Event> Clone() const;


                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                        bool DefaultPrevented : 1;
                        bool PropagationStopped : 1;
                        bool ImmPropagationStopped : 1;
                        bool WasDispatched : 1;
                    };

                    class GestureEvent : public Event
                    {
                    public:
                        enum PhaseType
                        {
                            PhaseNone,
                            PhaseAll,
                            PhaseBegin,
                            PhaseEnd,
                            PhaseUpdate
                        };

                        virtual void AS3Constructor(unsigned argc, const Value* argv);

                        void phaseSet(const Value& result, const ASString& value)
                        {
                            if (value.IsNull())
                                Phase = PhaseNone;
                            else if (value == "all")
                                Phase = PhaseAll;
                            else if (value == "begin")
                                Phase = PhaseBegin;
                            else if (value == "end")
                                Phase = PhaseEnd;
                            else if (value == "update")
                                Phase = PhaseUpdate;
                            else
                                Phase = PhaseNone;
                        }
                        void localXSet(const Value& result, Value::Number value)
                        {
                            LocalInitialized = true;
                            LocalX = PixelsToTwips(value);
                        }
                        void localYSet(const Value& result, Value::Number value)
                        {
                            LocalInitialized = true;
                            LocalY = PixelsToTwips(value);
                        }

                        bool AltKey;
                        bool CtrlKey;
                        bool ShiftKey;
                        bool CommandKey;
                        bool ControlKey;
                        double LocalX;
                        double LocalY;
                        double StageX;
                        double StageY;
                        PhaseType Phase;
                        bool LocalInitialized;
                    };

                    class TransformGestureEvent : public GestureEvent
                    {
                    protected:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);

                    public:
                        double OffsetX;
                        double OffsetY;
                        double LocalOffsetX;
                        double LocalOffsetY;
                        double ScaleX;
                        double ScaleY;
                        double Rotation;
                        bool LocalInitialized;
                    };

                    // src: PC_PDB_2019 0x14221d680
                    void TransformGestureEvent::AS3Constructor(unsigned argc, const Value* argv)
                    {
                        GestureEvent::AS3Constructor(argc, argv);

                        if (argc >= 4)
                        {
                            Value r;
                            phaseSet(r, argv[3].AsString());
                        }
                        if (argc >= 5)
                        {
                            Value::Number v;
                            argv[4].Convert2Number(v);
                            LocalInitialized = true;
                            LocalX = PixelsToTwips(v);
                        }
                        if (argc >= 6)
                        {
                            Value::Number v;
                            argv[5].Convert2Number(v);
                            LocalInitialized = true;
                            LocalY = PixelsToTwips(v);
                        }
                        if (argc >= 7)
                        {
                            Value::Number v;
                            argv[6].Convert2Number(v);
                            ScaleX = v;
                        }
                        if (argc >= 8)
                        {
                            Value::Number v;
                            argv[7].Convert2Number(v);
                            ScaleY = v;
                        }
                        if (argc >= 9)
                        {
                            Value::Number v;
                            argv[8].Convert2Number(v);
                            Rotation = v;
                        }
                        if (argc >= 10)
                        {
                            Value::Number v;
                            argv[9].Convert2Number(v);
                            OffsetX = PixelsToTwips(v);
                        }
                        if (argc >= 11)
                        {
                            Value::Number v;
                            argv[10].Convert2Number(v);
                            OffsetY = PixelsToTwips(v);
                        }
                        if (argc >= 12)
                            CtrlKey = argv[11].Convert2Boolean();
                        if (argc >= 13)
                            AltKey = argv[12].Convert2Boolean();
                        if (argc >= 14)
                            ShiftKey = argv[13].Convert2Boolean();
                        if (argc >= 15)
                            CommandKey = argv[14].Convert2Boolean();
                        if (argc >= 16)
                            ControlKey = argv[15].Convert2Boolean();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14221d680

// @f4 0x14221dbd0
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::CaptureEventFlow   as3_obj_events_eventdispatcher.cpp:811
namespace f4m_14221dbe0 {
// src: PC_PDB_2019 0x14221dbe0 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and template argument names, layouts and virtual slots of the stand-in types; gaps
// are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class template)
    template <int Tag>
    class NewOverrideBase
    {
    };

    template <class Picked>
    class Pickable;

    // src: PDB 1.10.155 (struct, the allocation request's statistics id)
    struct AllocInfo
    {
        explicit AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: PDB 1.10.155 (class and its virtual slots; the slots before Alloc are named by their offset)
    class MemoryHeap
    {
    public:
        virtual void unknown000();
        virtual void unknown008();
        virtual void unknown010();
        virtual void unknown018();
        virtual void unknown020();
        virtual void unknown028();
        virtual void unknown030();
        virtual void unknown038();
        virtual void unknown040();
        virtual void unknown048();
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Realloc(void* oldPtr, size_t newSize) = 0;
        virtual void Free(void* ptr) = 0;
        // the compiler lays overloaded virtuals out in reverse declaration order: the three-argument form comes first so
        // that it takes the later slot
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap; // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class, the allocation entry points)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* thisPtr, size_t size) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, 0); }
        static void* Realloc(void* oldPtr, size_t newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(oldPtr, newSize); }
    };

    // src: PDB 1.10.155 (function template ConstructArray), reduced to the one form PushBack uses
    template <class Elem>
    inline void ConstructArray(Elem* first, size_t count, const Elem& proto)
    {
        for (size_t n = 0; n < count; ++n)
        {
            new (first + n) Elem(proto);
        }
    }

    // src: PDB 1.10.155 (class template, members pHeap, Size, Reserved, Static and Data, PushBack)
    template <class Elem, int Count, int Tag>
    class ArrayStaticBuff
    {
    public:
        typedef Elem ValueType;

        // appends to the fixed buffer while it has room; when it is full the storage moves to the heap at twice the
        // size (the references are moved by a block copy and the rest filled with null pointers), and a full heap
        // array doubles through a realloc; then the value is stored at the end
        void PushBack(const Elem& val)
        {
            if (Size < Count)
            {
                Static[Size++] = val;
                return;
            }
            if (Size == Count)
            {
                Reserved *= 2;
                Data = static_cast<Elem*>(pHeap ? pHeap->Alloc(Reserved * sizeof(Elem), 0)
                                                : Memory::AllocAutoHeap(this, Reserved * sizeof(Elem)));
                memcpy(Data, Static, sizeof(Static));
                ConstructArray(Data + Size, Reserved - Size, Elem());
            }
            else if (Size >= Reserved)
            {
                Reserved *= 2;
                Data = static_cast<Elem*>(Memory::Realloc(Data, Reserved * sizeof(Elem)));
                ConstructArray(Data + Size, Reserved - Size, Elem());
            }
            Data[Size++] = val;
        }

        MemoryHeap* pHeap;
        size_t Size;
        size_t Reserved;
        Elem Static[Count];
        Elem* Data;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class and its virtual destructor)
        class AvmInteractiveObjBase
        {
        public:
            virtual ~AvmInteractiveObjBase();
        };

        // src: PDB 1.10.155 (slots up to ToAvmInteractiveObjBase)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
        };

        class InteractiveObject;

        // src: PDB 1.10.155 (members pParent and AvmObjOffset, GetParent, GetAvmObjImpl)
        class DisplayObjectBase
        {
        public:
            InteractiveObject* GetParent() const { return pParent; }

            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
            }

            uint8_t unknown000[0x38];
            InteractiveObject* pParent;
            uint8_t unknown040[0x2d];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            uint8_t unknown070[0x20];
        };

        // src: PDB 1.10.155 (base)
        class InteractiveObject : public DisplayObject
        {
        public:
            uint8_t unknown090[0x48];
        };

        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            class ASRefCountCollector;
            class STPtr;
            class Value;

            template <class Pointee>
            class SPtr;

            template <class Pointee>
            class APtr;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef, Release, ReleaseInternal,
            // the States enumerators); the reference count is the low 22 bits, the state bits are 28 to 30 and the
            // to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it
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
                enum States
                {
                    State_InUse,
                    State_InCycle,
                    State_Garbage,
                    State_Root,
                    State_Removed,
                    State_TempInUse
                };

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;

                void Increment() const { ++RefCount; }
                unsigned Decrement() const { return --RefCount & 0x3fffffu; }

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void SetState(States newState) const { RefCount = (RefCount & ~(7u << 28)) | ((newState & 7u) << 28); }
                void ReleaseInternal() const;

            protected:
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const;
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy); defined after its class, as the library's header does
            template <int Id>
            inline void RefCountBaseGC<Id>::Release() const
            {
                if (IsRefCntZero())
                {
                    return;
                }

                Decrement();
                ReleaseInternal();
            }

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, operator=, Set, GetPtr,
            // AddRef, Release); a pointer with its lowest bit set is not counted
            template <class Pointee>
            class SPtr
            {
            public:
                SPtr(Pointee* ptr = 0) : pObject(ptr) { AddRef(); }
                SPtr(const SPtr& other) : pObject(other.pObject) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& operator=(const SPtr& other) { return Set(other); }

                SPtr& Set(const SPtr& other)
                {
                    if (&other != this)
                    {
                        other.AddRef();
                        Release();
                        pObject = other.pObject;
                    }
                    return *this;
                }

                Pointee* GetPtr() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                    {
                        pObject->AddRef();
                    }
                }

                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                mutable Pointee* pObject;
            };

            // src: PDB 1.10.155 (class, base, the gap after RefCount)
            class Object : public GASRefCountBase
            {
            public:
                uint8_t unknown028[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    public:
                        uint8_t unknown038[0x8];
                    };
                }

                namespace fl_display
                {
                    class DisplayObject;
                }
            }

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, CaptureEventFlow)
                    class EventDispatcher : public fl::Object
                    {
                    protected:
                        void CaptureEventFlow(GFx::DisplayObject* dispObject,
                                              ArrayStaticBuff<SPtr<fl_display::DisplayObject>, 32, 2>& evtFlowArray);

                    public:
                        uint8_t unknown040[0x8];
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (members, GetAS3Obj)
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                Instances::fl_display::DisplayObject* GetAS3Obj() const
                {
                    union
                    {
                        unsigned __int64 v;
                        Instances::fl_display::DisplayObject* p;
                    } u;
                    u.p = (pAS3RawPtr) ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
                    if (u.v & 1)
                    {
                        u.v -= 1;
                    }
                    return u.p;
                }

                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
                DisplayObject* pDispObj;
                const char* pClassName;
                void* AppDomain;
                unsigned char Flags;
            };

            // src: PDB 1.10.155 (bases)
            class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
            {
            public:
                unsigned char MouseOverCnt;
                unsigned char Flags;
            };

            // src: PDB 1.10.155 (ToAvmInteractiveObj)
            inline AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* po)
            {
                if (!po)
                {
                    return 0;
                }
                return static_cast<AvmInteractiveObj*>(po->GetAvmObjImpl()->ToAvmInteractiveObjBase());
            }

            namespace Instances
            {
                namespace fl_events
                {
                    void EventDispatcher::CaptureEventFlow(GFx::DisplayObject* dispObject,
                                                           ArrayStaticBuff<SPtr<fl_display::DisplayObject>, 32, 2>& evtFlowArray)
                    {
                        // the display objects taking part in the event flow; the last element is the topmost parent
                        for (InteractiveObject* ancestor = dispObject->GetParent(); ancestor; ancestor = ancestor->GetParent())
                        {
                            fl_display::DisplayObject* flowTarget = ToAvmInteractiveObj(ancestor)->GetAS3Obj();
                            if (flowTarget)
                            {
                                evtFlowArray.PushBack(flowTarget);
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14221dbe0

// @f4 0x14221f4c0
// Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher::CreateGeolocationEventObject   as3_obj_events_eventdispatcher.cpp:1381
namespace f4m_14221f4d0 {
// src: PC_PDB_2019 0x14221f4d0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace GFx
    {
        struct ASStringNode;

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base)
        class ASString : public ASConstString
        {
        };

        // src: PDB 1.10.155 (layout)
        class EventId
        {
        public:
            uint8_t unknown000[0x14];
        };

        // src: PDB 1.10.155 (base, members)
        class GeolocationEventId : public EventId
        {
        public:
            int IdGeo;
            double Latitude;
            double Longitude;
            double Altitude;
            double HAccuracy;
            double VAccuracy;
            double Speed;
            double Heading;
            double Timestamp;
        };

        namespace AS3
        {
            class VM;
            class WeakProxy;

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

            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (members, KindType, constructor, destructor, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                explicit Value(const ASString& v);
                ~Value() { Release(); }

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

            // src: PDB 1.10.155 (layout)
            class VM
            {
            public:
                uint8_t unknown000[0x2d0];
            };

            // src: PDB 1.10.155 (member, conversion)
            template <>
            class SPtr<Class>
            {
            public:
                operator Class*() const { return pObject; }

                Class* pObject;
            };

            // src: PDB 1.10.155 (base, member, ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

                uint8_t unknown2d0[0xb8];
                SPtr<Class> GeolocationEventClass;
                uint8_t unknown390[0x38];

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
            }

            // src: PDB 1.10.155 (member, operator=, SetPtr)
            template <>
            class SPtr<Instances::fl::Object>
            {
            public:
                SPtr& operator=(Instances::fl::Object* p) { return SetPtr(p); }
                SPtr& SetPtr(Instances::fl::Object* p);

                Instances::fl::Object* pObject;
            };

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, members)
                    class Event : public fl::Object
                    {
                    public:
                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                    };

                    // src: PDB 1.10.155 (base, members)
                    class GeolocationEvent : public Event
                    {
                    public:
                        double latitude;
                        double longitude;
                        double altitude;
                        double hAccuracy;
                        double vAccuracy;
                        double speed;
                        double heading;
                        double timestamp;
                    };
                }
            }

            // src: PDB 1.10.155 (member, constructor, operator->)
            template <>
            class SPtr<Instances::fl_events::GeolocationEvent>
            {
            public:
                SPtr() : pObject(0) {}

                Instances::fl_events::GeolocationEvent* operator->() const { return pObject; }

                Instances::fl_events::GeolocationEvent* pObject;
            };

            namespace Classes
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, CreateGeolocationEventObject)
                    class EventDispatcher : public Class
                    {
                    public:
                        SPtr<Instances::fl_events::GeolocationEvent> CreateGeolocationEventObject(
                            const EventId& evtId, const ASString& type, Instances::fl::Object* target);
                    };

                    // a geolocation event of the given type aimed at the target, with the reading copied from the id
                    SPtr<Instances::fl_events::GeolocationEvent> EventDispatcher::CreateGeolocationEventObject(
                        const EventId& evtId, const ASString& type, Instances::fl::Object* target)
                    {
                        SPtr<Instances::fl_events::GeolocationEvent> result;
                        const GeolocationEventId& reading = static_cast<const GeolocationEventId&>(evtId);
                        Value v(type);
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        vm.ConstructInstance(result, vm.GeolocationEventClass, 1, &v);
                        result->Target = target;
                        result->Bubbles = true;
                        result->Cancelable = false;
                        result->latitude = reading.Latitude;
                        result->longitude = reading.Longitude;
                        result->altitude = reading.Altitude;
                        result->hAccuracy = reading.HAccuracy;
                        result->vAccuracy = reading.VAccuracy;
                        result->speed = reading.Speed;
                        result->heading = reading.Heading;
                        result->timestamp = reading.Timestamp;
                        return result;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14221f4d0

// @f4 0x14221fac0
// Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher::CreateMouseEventObject   as3_obj_events_eventdispatcher.cpp:1246
namespace f4m_14221fad0 {
// src: PC_PDB_2019 0x14221fad0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, IsShiftPressed, IsCtrlPressed, IsAltPressed)
    class KeyModifiers
    {
    public:
        // one bit each: shift, control, alt
        bool IsShiftPressed() const { return (States & 0x1) != 0; }
        bool IsCtrlPressed() const { return (States & 0x2) != 0; }
        bool IsAltPressed() const { return (States & 0x4) != 0; }

        unsigned char States;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, copy constructor)
        template <class T>
        class Point
        {
        public:
            Point(const Point& p) : x(p.x), y(p.y) {}

            T x;
            T y;
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, IdCode values)
        class EventId
        {
        public:
            enum IdCode
            {
                Event_RollOver = 0x2000,
                Event_RollOut = 0x4000,
                Event_MouseOver = 0x100000a,
                Event_MouseOut = 0x100000b
            };

            unsigned long Id;
            uint8_t unknown004[0x8];
            unsigned char ButtonId;
            uint8_t unknown00d[0x3];
            unsigned char RollOverCnt;
            char MouseIndex;
            KeyModifiers KeysState;
            char MouseWheelDelta;
        };

        // src: PDB 1.10.155 (members, GetLastPosition, GetButtonsState, GetPrevButtonsState)
        class MouseState
        {
        public:
            Render::Point<float> GetLastPosition() const { return LastPosition; }
            unsigned int GetButtonsState() const { return CurButtonsState; }
            unsigned int GetPrevButtonsState() const { return PrevButtonsState; }

            uint8_t unknown000[0x30];
            unsigned int CurButtonsState;
            unsigned int PrevButtonsState;
            Render::Point<float> LastPosition;
            uint8_t unknown040[0x10];
        };

        // src: PDB 1.10.155 (member, GetMouseState)
        class MovieImpl
        {
        public:
            const MouseState* GetMouseState(unsigned int mouseIndex) const
            {
                // only one mouse is supported
                if (mouseIndex >= 1)
                {
                    return 0;
                }
                return &mMouseState[mouseIndex];
            }

            uint8_t unknown000[0x21d0];
            MouseState mMouseState[1];
        };

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
            uint8_t unknown018[0x10];
        };

        // src: PDB 1.10.155 (members, ReleaseNode, Release)
        struct ASStringNode
        {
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

        class ASString : public ASConstString
        {
        };

        namespace AS3
        {
            class VM;
            class WeakProxy;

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

            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (member, conversion)
            template <>
            class SPtr<Class>
            {
            public:
                operator Class*() const { return pObject; }

                Class* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, constructor, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kClassTraits = 9
                };

                union Extra
                {
                    WeakProxy* pWeakProxy;
                    uint8_t unknown000[0x8];
                };

                explicit Value(const ASString& v);
                ~Value() { Release(); }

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

            class VM
            {
                uint8_t unknown000[0x2d0];
            };

            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (base, members, GetMovieRoot, GetMovieImpl, ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }
                MovieImpl* GetMovieImpl() const { return GetMovieRoot()->GetMovieImpl(); }

                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

                MovieRoot* pMovieRoot;
                uint8_t unknown2d8[0x38];
                SPtr<Class> MouseEventClass;
                SPtr<Class> MouseEventExClass;
                uint8_t unknown320[0xa0];
                bool ExtensionsEnabled;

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
            }

            // src: PDB 1.10.155 (member, operator=, SetPtr)
            template <>
            class SPtr<Instances::fl::Object>
            {
            public:
                SPtr& operator=(Instances::fl::Object* object) { return SetPtr(object); }

                SPtr& SetPtr(Instances::fl::Object* object);

                Instances::fl::Object* pObject;
            };

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, members)
                    class Event : public fl::Object
                    {
                    public:
                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                    };

                    // src: PDB 1.10.155 (base, members, SetStageCoords)
                    class MouseEvent : public Event
                    {
                    public:
                        void SetStageCoords(const Render::Point<float>& p);

                        int Delta;
                        uint8_t unknown064[0x1c];
                        unsigned int ButtonsMask;
                        bool AltKey;
                        bool CtrlKey;
                        bool ShiftKey;
                    };
                }

                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (base, members, SetMouseIdx, SetButtonIdx, SetNestingIdx)
                    class MouseEventEx : public fl_events::MouseEvent
                    {
                    public:
                        void SetMouseIdx(unsigned int index) { mouseIdx = index; }
                        void SetButtonIdx(unsigned int index) { buttonIdx = index; }
                        void SetNestingIdx(unsigned int index) { nestingIdx = index; }

                        unsigned long mouseIdx;
                        unsigned long buttonIdx;
                        unsigned long nestingIdx;
                    };
                }
            }

            // src: PDB 1.10.155 (member, constructor, operator->, GetPtr)
            template <>
            class SPtr<Instances::fl_events::MouseEvent>
            {
            public:
                SPtr(Instances::fl_events::MouseEvent* object = 0) : pObject(object) {}

                Instances::fl_events::MouseEvent* operator->() const { return pObject; }
                Instances::fl_events::MouseEvent* GetPtr() const { return pObject; }

                Instances::fl_events::MouseEvent* pObject;
            };

            namespace Classes
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, CreateMouseEventObject)
                    class EventDispatcher : public Class
                    {
                    public:
                        SPtr<Instances::fl_events::MouseEvent> CreateMouseEventObject(const EventId& evtId, const ASString& type,
                                                                                      Instances::fl::Object* target);
                    };

                    SPtr<Instances::fl_events::MouseEvent> EventDispatcher::CreateMouseEventObject(const EventId& evtId,
                                                                                                   const ASString& type,
                                                                                                   Instances::fl::Object* target)
                    {
                        SPtr<Instances::fl_events::MouseEvent> mouseEvent;
                        Value v(type);
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        vm.ConstructInstance(mouseEvent, vm.ExtensionsEnabled ? vm.MouseEventExClass : vm.MouseEventClass, 1, &v);

                        mouseEvent->Target = target;
                        // roll-over and roll-out do not bubble
                        if (evtId.Id == EventId::Event_RollOver || evtId.Id == EventId::Event_RollOut)
                        {
                            mouseEvent->Bubbles = false;
                        }
                        else
                        {
                            mouseEvent->Bubbles = true;
                        }
                        mouseEvent->Cancelable = false;
                        mouseEvent->AltKey = evtId.KeysState.IsAltPressed();
                        mouseEvent->CtrlKey = evtId.KeysState.IsCtrlPressed();
                        mouseEvent->ShiftKey = evtId.KeysState.IsShiftPressed();
                        mouseEvent->Delta = evtId.MouseWheelDelta;

                        if (vm.ExtensionsEnabled)
                        {
                            Instances::fl_gfx::MouseEventEx* extended = static_cast<Instances::fl_gfx::MouseEventEx*>(mouseEvent.GetPtr());
                            extended->SetMouseIdx(evtId.MouseIndex);
                            extended->SetNestingIdx(evtId.RollOverCnt);
                            extended->SetButtonIdx(evtId.ButtonId);
                        }

                        const MouseState* state = static_cast<ASVM&>(GetVM()).GetMovieImpl()->GetMouseState(evtId.MouseIndex);
                        mouseEvent->SetStageCoords(state->GetLastPosition());

                        // entering or leaving an object reports the buttons as they were before this event
                        if (evtId.Id == EventId::Event_RollOver || evtId.Id == EventId::Event_RollOut ||
                            evtId.Id == EventId::Event_MouseOver || evtId.Id == EventId::Event_MouseOut)
                        {
                            mouseEvent->ButtonsMask = state->GetPrevButtonsState();
                        }
                        else
                        {
                            mouseEvent->ButtonsMask = state->GetButtonsState();
                        }

                        return mouseEvent;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14221fad0

// @f4 0x142220120
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Dispatch   as3_obj_events_eventdispatcher.cpp:514
namespace f4m_142220130 {
// src: PC_PDB_2019 0x142220130 (function name, parameter names, local names efe and me)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class template, member pObject, the conversion to the pointer)
    template <class Pointee>
    class Ptr
    {
    public:
        // the library's own force-inline marker
        __forceinline operator Pointee*() const { return pObject; }

    private:
        Pointee* pObject;
    };

    template <class Picked>
    class Pickable;

    // src: PDB 1.10.155 (class, member States)
    class KeyModifiers
    {
    public:
        unsigned char States;
    };

    namespace GFx
    {
        class ASStringManager;
        struct ASStringNode;

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base)
        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (class, base)
        class ASString : public ASConstString
        {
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
                return (const ASString&)GetBuiltinNodeHolder(type);
            }

        private:
            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        // src: PDB 1.10.155 (class, the IdCode enumerators of the events dispatched below, members Id, WcharCode,
        // KeyCode, AsciiCode, ButtonId, TouchID, RollOverCnt, ControllerIndex, MouseIndex, KeyboardIndex, KeysState and
        // MouseWheelDelta)
        class EventId
        {
        public:
            enum IdCode
            {
                Event_EnterFrame = 0x2,
                Event_MouseMove = 0x8,
                Event_MouseDown = 0x10,
                Event_MouseUp = 0x20,
                Event_KeyDown = 0x40,
                Event_KeyUp = 0x80,
                Event_RollOver = 0x2000,
                Event_RollOut = 0x4000,
                Event_MouseOver = 0x100000a,
                Event_MouseOut = 0x100000b,
                Event_Click = 0x100000c,
                Event_DoubleClick = 0x100000d,
                Event_MouseWheel = 0x100000e,
                Event_Activate = 0x1000011,
                Event_Deactivate = 0x1000012,
                Event_Render = 0x1000013,
                Event_Resize = 0x1000014,
                Event_GamePadAnalogChange = 0x1000023,
                Event_AccelerometerUpdate = 0x1000024,
                Event_GeolocationUpdate = 0x1000025,
                Event_Status = 0x1000026
            };

            unsigned long Id;
            unsigned long WcharCode;
            unsigned long KeyCode;
            union
            {
                unsigned char AsciiCode;
                unsigned char ButtonId;
                unsigned int TouchID;
            };
            unsigned char RollOverCnt;
            union
            {
                char ControllerIndex;
                char MouseIndex;
                char KeyboardIndex;
            };
            KeyModifiers KeysState;
            char MouseWheelDelta;
        };

        class AvmDisplayObjBase;

        // src: PDB 1.10.155 (class, member AvmObjOffset, GetAvmObjImpl); the members before it are one gap
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();

            AvmDisplayObjBase* GetAvmObjImpl();

        private:
            unsigned char unknown008[0x65];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (function name)
        // the AS-side object sits AvmObjOffset four-byte words into the display object (the library's own
        // force-inline marker)
        __forceinline AvmDisplayObjBase* DisplayObjectBase::GetAvmObjImpl()
        {
            return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
        }

        // src: PDB 1.10.155 (class, base, member Flags, SetExecutionAborted); the execution-aborted flag is 0x20 (a
        // literal, the PDB lacks the enumerator); the members before Flags are one gap
        class DisplayObject : public DisplayObjectBase
        {
        public:
            void SetExecutionAborted() { Flags |= 0x20; }

        private:
            unsigned char unknown070[0x18];
            unsigned short Flags;
        };

        // src: PDB 1.10.155 (class, base)
        class InteractiveObject : public DisplayObject
        {
        };

        // src: PDB 1.10.155 (class, first slot)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
        };

        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            class ASRefCountCollector;
            class STPtr;
            class Value;

            // src: PDB 1.10.155 (class template, member RefCount, the States enumeration, the first three virtual slots,
            // Increment, Decrement, IsRefCntZero, SetState, AddRef, Release, ReleaseInternal); the reference count is the
            // low 22 bits, the state the three bits from bit 28 and the to-be-finalized flag 0x400000 (literals, the PDB
            // lacks those enumerators); the collector links before the count are one gap; the strong pointer is a
            // friend, as in the library
            template <int Id>
            class RefCountBaseGC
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

            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                enum States
                {
                    State_InUse = 0,
                    State_InCycle = 1,
                    State_Garbage = 2,
                    State_Root = 3,
                    State_Removed = 4,
                    State_TempInUse = 5
                };

                void Increment() const { ++RefCount; }
                unsigned Decrement() const { return (--RefCount) & 0x3fffffu; }

                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }

                void SetState(States state) const
                {
                    RefCount = (RefCount & ~(0x7u << 28)) | ((static_cast<unsigned long>(state) & 0x7u) << 28);
                }

                void ReleaseInternal() const;

                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy)
            // the library defines Release after the class (a private member, as in the library)
            template <int Id>
            inline void RefCountBaseGC<Id>::Release() const
            {
                if (IsRefCntZero())
                    return;

                Decrement();
                ReleaseInternal();
            }

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the copy constructor,
            // the destructor, operator= from a pointer, SetPtr, operator->, operator*, GetPtr, the conversion to the
            // pointer, AddRef, Release); a pointer with its low bit set holds no reference
            template <class Pointee>
            class SPtr
            {
            public:
                SPtr(Pointee* object = 0) : pObject(object)
                {
                    AddRef();
                }
                SPtr(const SPtr<Pointee>& source) : pObject(source.pObject)
                {
                    AddRef();
                }
                ~SPtr()
                {
                    Release();
                }

                SPtr<Pointee>& operator=(Pointee* object)
                {
                    return SetPtr(object);
                }

                SPtr<Pointee>& SetPtr(Pointee* object)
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

                Pointee* operator->() const { return pObject; }
                Pointee& operator*() const { return *pObject; }
                Pointee* GetPtr() const { return pObject; }
                operator Pointee*() const { return pObject; }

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
                            pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

                mutable Pointee* pObject;
            };

            class Class;
            class VM;

            // src: PDB 1.10.155 (class, base, member pVM, GetVM, GetConstructor); the members before pVM are one gap
            class Traits : public GASRefCountBase
            {
            public:
                // Traits::GetConstructor (src: PDB 1.10.155); the shared map has no name for it
                Class& AS3_Traits_GetConstructor();

                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetVM, GetClass); the members after pTraits
            // are one gap
            class Object : public GASRefCountBase
            {
            public:
                const Traits& GetTraits() const { return *pTraits; }
                Traits& GetTraits() { return *pTraits; }

                VM& GetVM() const;
                Class& GetClass();

            private:
                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (function name)
            // the library defines both after the traits class
            inline Class& Object::GetClass()
            {
                // Traits::GetConstructor (src: PDB 1.10.155)
                return GetTraits().AS3_Traits_GetConstructor();
            }

            // src: PDB 1.10.155 (function name)
            inline VM& Object::GetVM() const
            {
                return GetTraits().GetVM();
            }

            // src: PDB 1.10.155 (class, base)
            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (enumeration, the built-in names of the events dispatched below)
            enum BuiltinType
            {
                AS3Builtin_activate = 0x1c,
                AS3Builtin_deactivate = 0x21,
                AS3Builtin_enterFrame = 0x22,
                AS3Builtin_render = 0x2c,
                AS3Builtin_resize = 0x2d,
                AS3Builtin_click = 0x2f,
                AS3Builtin_doubleClick = 0x30,
                AS3Builtin_mouseDown = 0x31,
                AS3Builtin_mouseMove = 0x32,
                AS3Builtin_mouseOut = 0x33,
                AS3Builtin_mouseOver = 0x34,
                AS3Builtin_mouseUp = 0x35,
                AS3Builtin_mouseWheel = 0x36,
                AS3Builtin_rollOut = 0x37,
                AS3Builtin_rollOver = 0x38,
                AS3Builtin_keyDown = 0x39,
                AS3Builtin_keyUp = 0x3a,
                AS3Builtin_gamePadAnalogChange = 0x3b,
                AS3Builtin_update = 0x3c,
                AS3Builtin_status = 0x3d
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, members BuiltinsMgr and mMouseState, the nested MouseState with its member
            // LastMouseOverObj, GetBuiltinsMgr, GetAS3MouseState); the gaps are named by offset
            class MovieRoot
            {
            public:
                struct MouseState
                {
                    unsigned char unknown000[0x18];
                    Ptr<InteractiveObject> LastMouseOverObj;
                    unsigned char unknown020[0xc0];
                };

                const StringManager& GetBuiltinsMgr() const { return BuiltinsMgr; }

                // one mouse is supported: the length of the state array (a literal, the PDB lacks the constant)
                const MouseState* GetAS3MouseState(unsigned mouseIndex) const
                {
                    if (mouseIndex >= 1)
                        return 0;
                    return &mMouseState[mouseIndex];
                }

            protected:
                unsigned char unknown000[0x160];
                StringManager BuiltinsMgr;
                unsigned char unknown378[0x8];
                MouseState mMouseState[1];
            };

            // src: PDB 1.10.155 (class); its members are one gap
            class VM
            {
            private:
                unsigned char unknown000[0x2d0];
            };

            // src: PDB 1.10.155 (class, base, member pMovieRoot, GetMovieRoot, GetBuiltin)
            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }
                inline const ASString& GetBuiltin(BuiltinType type) const;

            protected:
                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (function name)
            // the library defines it after the movie root
            inline const ASString& ASVM::GetBuiltin(BuiltinType type) const
            {
                return GetMovieRoot()->GetBuiltinsMgr().GetBuiltin(type);
            }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_events
                {
                    class Event;

                    // src: PDB 1.10.155 (class, base, Dispatch, DoDispatchEvent, DispatchSingleEvent); its members are
                    // left out
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        bool Dispatch(const EventId& evtId, DisplayObject* dispObject);

                    protected:
                        void DoDispatchEvent(Event*, DisplayObject*);
                        bool DispatchSingleEvent(Event*, bool);
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base); its members are left out
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    };

                    // src: PDB 1.10.155 (class, base); its members are left out
                    class InteractiveObject : public DisplayObject
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, members Type, CurrentTarget, Target, Phase and the six flag bits,
                    // IsDefaultPrevented)
                    class Event : public fl::Object
                    {
                    public:
                        bool IsDefaultPrevented() const { return DefaultPrevented; }

                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                        bool DefaultPrevented : 1;
                        bool PropagationStopped : 1;
                        bool ImmPropagationStopped : 1;
                        bool WasDispatched : 1;
                    };

                    // src: PDB 1.10.155 (class, base, members Delta and RelatedObj); the members after them are left out
                    class MouseEvent : public Event
                    {
                    public:
                        int Delta;
                        SPtr<fl_display::InteractiveObject> RelatedObj;
                    };

                    // src: PDB 1.10.155 (class, base); its members are left out
                    class KeyboardEvent : public Event
                    {
                    };

                    // src: PDB 1.10.155 (class, base); its members are left out
                    class AccelerometerEvent : public Event
                    {
                    };

                    // src: PDB 1.10.155 (class, base); its members are left out
                    class GeolocationEvent : public Event
                    {
                    };

                    // src: PDB 1.10.155 (class, base); its members are left out
                    class StatusEvent : public Event
                    {
                    };
                }

                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (class, base); its members are left out
                    class GamePadAnalogEvent : public fl_events::Event
                    {
                    };
                }
            }

            namespace Classes
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, the event factories called below); its members are left out
                    class EventDispatcher : public Class
                    {
                    public:
                        SPtr<Instances::fl_events::Event> CreateEventObject(const ASString& type, bool bubbles = false, bool cancelable = false);
                        SPtr<Instances::fl_events::MouseEvent> CreateMouseEventObject(const EventId& evtId, const ASString& type, Instances::fl::Object* target);
                        SPtr<Instances::fl_events::KeyboardEvent> CreateKeyboardEventObject(const EventId& evtId, const ASString& type, Instances::fl::Object* target);
                        SPtr<Instances::fl_gfx::GamePadAnalogEvent> CreateGamePadAnalogEventObject(const EventId& evtId, const ASString& type, Instances::fl::Object* target);
                        SPtr<Instances::fl_events::StatusEvent> CreateStatusEventObject(const EventId& evtId, const ASString& type, Instances::fl::Object* target);
                        SPtr<Instances::fl_events::AccelerometerEvent> CreateAccelerometerEventObject(const EventId& evtId, const ASString& type, Instances::fl::Object* target);
                        SPtr<Instances::fl_events::GeolocationEvent> CreateGeolocationEventObject(const EventId& evtId, const ASString& type, Instances::fl::Object* target);
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, members pAS3CollectiblePtr and pAS3RawPtr, GetAS3Obj)
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                inline Instances::fl_display::DisplayObject* GetAS3Obj() const;

            private:
                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
            };

            // src: PC_PDB_2019 0x1420d89e0 (function name; kept copy)
            // the AS-side display object of a display object (the library's own force-inline marker)
            __forceinline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* display)
            {
                if (!display)
                    return 0;
                return static_cast<AvmDisplayObj*>(display->GetAvmObjImpl());
            }

            // src: PDB 1.10.155 (function name)
            // the script object: the raw pointer, else the collectible one, without the low marker bit (the library's
            // own force-inline marker)
            __forceinline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
            {
                union
                {
                    unsigned __int64 bits;
                    Instances::fl_display::DisplayObject* object;
                } held;
                held.object = (pAS3RawPtr) ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
                if (held.bits & 1)
                    held.bits -= 1;
                return held.object;
            }

            namespace Instances
            {
                namespace fl_events
                {
                    // Written after the Scaleform GFx 4.3 source: builds the event object for a player event and sends it
                    // to this object. The four plain events are sent at once to this object alone (a failed delivery
                    // marks the display object's script execution as aborted); the keyboard, mouse, game pad and device
                    // events go through the full dispatch. The result is false when a listener prevented the default.
                    bool EventDispatcher::Dispatch(const EventId& evtId, GFx::DisplayObject* dispObject)
                    {
                        ASVM& machine = static_cast<ASVM&>(GetVM());
                        Classes::fl_events::EventDispatcher& factory = static_cast<Classes::fl_events::EventDispatcher&>(GetClass());

                        SPtr<Event> created;
                        switch (evtId.Id)
                        {
                        case EventId::Event_Activate:
                        case EventId::Event_Deactivate:
                            {
                                SPtr<Event> efe = factory.CreateEventObject(
                                    (evtId.Id == EventId::Event_Activate) ? machine.GetBuiltin(AS3Builtin_activate) : machine.GetBuiltin(AS3Builtin_deactivate), false, false);
                                efe->Target = this;
                                if (!DispatchSingleEvent(efe, false) && dispObject)
                                    dispObject->SetExecutionAborted();
                                return !efe->IsDefaultPrevented();
                            }
                        case EventId::Event_EnterFrame:
                            {
                                SPtr<Event> efe = factory.CreateEventObject(machine.GetBuiltin(AS3Builtin_enterFrame));
                                efe->Target = this;
                                if (!DispatchSingleEvent(efe, false) && dispObject)
                                    dispObject->SetExecutionAborted();
                                return !efe->IsDefaultPrevented();
                            }
                        case EventId::Event_Render:
                            {
                                SPtr<Event> efe = factory.CreateEventObject(machine.GetBuiltin(AS3Builtin_render));
                                efe->Target = this;
                                if (!DispatchSingleEvent(efe, false) && dispObject)
                                    dispObject->SetExecutionAborted();
                                return !efe->IsDefaultPrevented();
                            }
                        case EventId::Event_Resize:
                            {
                                SPtr<Event> efe = factory.CreateEventObject(machine.GetBuiltin(AS3Builtin_resize));
                                efe->Target = this;
                                if (!DispatchSingleEvent(efe, false) && dispObject)
                                    dispObject->SetExecutionAborted();
                                return !efe->IsDefaultPrevented();
                            }
                        case EventId::Event_KeyDown:
                            {
                                created = factory.CreateKeyboardEventObject(evtId, machine.GetBuiltin(AS3Builtin_keyDown), this).GetPtr();
                                break;
                            }
                        case EventId::Event_KeyUp:
                            {
                                created = factory.CreateKeyboardEventObject(evtId, machine.GetBuiltin(AS3Builtin_keyUp), this).GetPtr();
                                break;
                            }
                        case EventId::Event_MouseOver:
                            {
                                SPtr<MouseEvent> me = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_mouseOver), this);
                                created = me.GetPtr();
                                const MovieRoot::MouseState* mouse = machine.GetMovieRoot()->GetAS3MouseState(evtId.MouseIndex);
                                if (mouse && mouse->LastMouseOverObj)
                                    me->RelatedObj = static_cast<fl_display::InteractiveObject*>(ToAvmDisplayObj(mouse->LastMouseOverObj)->GetAS3Obj());
                                else
                                    me->RelatedObj = 0;
                                break;
                            }
                        case EventId::Event_MouseOut:
                            {
                                SPtr<MouseEvent> me = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_mouseOut), this).GetPtr();
                                created = me.GetPtr();
                                const MovieRoot::MouseState* mouse = machine.GetMovieRoot()->GetAS3MouseState(evtId.MouseIndex);
                                if (mouse && mouse->LastMouseOverObj)
                                    me->RelatedObj = static_cast<fl_display::InteractiveObject*>(ToAvmDisplayObj(mouse->LastMouseOverObj)->GetAS3Obj());
                                else
                                    me->RelatedObj = 0;
                                // the object left is this one itself: no related object
                                if (me->RelatedObj == this)
                                    me->RelatedObj = 0;
                                break;
                            }
                        case EventId::Event_RollOver:
                            {
                                created = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_rollOver), this).GetPtr();
                                // a roll-over event does not bubble
                                created->Bubbles = false;
                                break;
                            }
                        case EventId::Event_RollOut:
                            {
                                created = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_rollOut), this).GetPtr();
                                // a roll-out event does not bubble
                                created->Bubbles = false;
                                break;
                            }
                        case EventId::Event_MouseMove:
                            {
                                created = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_mouseMove), this).GetPtr();
                                break;
                            }
                        case EventId::Event_MouseDown:
                            {
                                created = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_mouseDown), this).GetPtr();
                                break;
                            }
                        case EventId::Event_MouseUp:
                            {
                                created = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_mouseUp), this).GetPtr();
                                break;
                            }
                        case EventId::Event_Click:
                            {
                                created = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_click), this).GetPtr();
                                break;
                            }
                        case EventId::Event_DoubleClick:
                            {
                                created = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_doubleClick), this).GetPtr();
                                break;
                            }
                        case EventId::Event_MouseWheel:
                            {
                                created = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_mouseWheel), this).GetPtr();
                                break;
                            }
                        case EventId::Event_GamePadAnalogChange:
                            {
                                created = factory.CreateGamePadAnalogEventObject(evtId, machine.GetBuiltin(AS3Builtin_gamePadAnalogChange), this).GetPtr();
                                break;
                            }
                        case EventId::Event_AccelerometerUpdate:
                            {
                                created = factory.CreateAccelerometerEventObject(evtId, machine.GetBuiltin(AS3Builtin_update), this).GetPtr();
                                break;
                            }
                        case EventId::Event_GeolocationUpdate:
                            {
                                created = factory.CreateGeolocationEventObject(evtId, machine.GetBuiltin(AS3Builtin_update), this).GetPtr();
                                break;
                            }
                        case EventId::Event_Status:
                            {
                                created = factory.CreateStatusEventObject(evtId, machine.GetBuiltin(AS3Builtin_status), this).GetPtr();
                                break;
                            }
                        default:
                            return true;
                        }
                        DoDispatchEvent(created, dispObject);
                        return !created->IsDefaultPrevented();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142220130

// @f4 0x142221240
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::DispatchToTarget   as3_obj_events_eventdispatcher.cpp:929
namespace f4m_142221250 {
// src: PC_PDB_2019 0x142221250 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (Release)
    class RefCountImpl
    {
    public:
        void Scaleform_RefCountImpl_Release();   // RefCountImpl::Release (src: PDB 1.10.155)
    };

    template <class T> class Ptr;

    namespace GFx
    {
        // src: PDB 1.10.155 (member, ToCStr)
        struct ASStringNode
        {
            const char* pData;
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

        class ASString : public ASConstString
        {
        };

        class LogState;

        template <class Owner>
        class LogBase;

        // src: PDB 1.10.155 (base)
        class State : public RefCountImpl
        {
        public:
            uint8_t unknown000[0x18];
        };

        // src: PDB 1.10.155 (LogScriptError)
        template <>
        class LogBase<LogState>
        {
        public:
            void LogScriptError(const char* format, ...) const;

            uint8_t unknown000[0x10];
        };

        // src: PDB 1.10.155 (bases)
        class LogState : public State, public LogBase<LogState>
        {
        };
    }

    // src: PDB 1.10.155 (member, destructor, conversion)
    template <>
    class Ptr<GFx::LogState>
    {
    public:
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Scaleform_RefCountImpl_Release();
            }
        }

        operator GFx::LogState*() const { return pObject; }

        GFx::LogState* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (GetLogState)
        class StateBag
        {
        public:
            Ptr<LogState> GetLogState() const;

            uint8_t unknown000[0x10];
        };

        class Movie;

        template <class Owner, int HeapId>
        class RefCountBase;

        // src: PDB 1.10.155 (base)
        template <>
        class RefCountBase<Movie, 327> : public RefCountImpl
        {
        public:
            uint8_t unknown000[0x10];
        };

        // src: PDB 1.10.155 (bases)
        class Movie : public RefCountBase<Movie, 327>, public StateBag
        {
        };

        // src: PDB 1.10.155 (base)
        class MovieImpl : public Movie
        {
        };

        // src: PDB 1.10.155 (member, Flags, SetExecutionAborted)
        class DisplayObject
        {
        public:
            // 0x20: execution stopped by a script exception
            void SetExecutionAborted() { Flags |= 0x20; }

            uint8_t unknown000[0x88];
            unsigned short Flags;
        };

        namespace AS3
        {
            class Class;

            // src: PDB 1.10.155 (member, IsException)
            class VM
            {
            public:
                bool IsException() const { return HandleException; }

                uint8_t unknown000[0xa8];
                bool HandleException;
                uint8_t unknown0a9[0x227];
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }
                Class& AS3_Traits_GetConstructor();   // Traits::GetConstructor (src: PDB 1.10.155)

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

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM, GetClass)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                Class& GetClass() const { return GetTraits().AS3_Traits_GetConstructor(); }

                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (member, GetMovieImpl, GetLogState)
            class MovieRoot
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieImpl; }
                LogState* GetLogState() const { return GetMovieImpl()->GetLogState(); }

                uint8_t unknown000[0x10];
                MovieImpl* pMovieImpl;
            };

            // src: PDB 1.10.155 (base, member, GetLogState)
            class ASVM : public VM
            {
            public:
                LogState* GetLogState() const { return pMovieRoot->GetLogState(); }

                MovieRoot* pMovieRoot;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator=, SetPtr)
            template <>
            class SPtr<Instances::fl::Object>
            {
            public:
                SPtr& operator=(Instances::fl::Object* p) { return SetPtr(p); }
                SPtr& SetPtr(Instances::fl::Object* p);

                Instances::fl::Object* pObject;
            };

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, members, IsDefaultPrevented)
                    class Event : public fl::Object
                    {
                    public:
                        bool IsDefaultPrevented() const { return DefaultPrevented; }

                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                        bool DefaultPrevented : 1;
                        bool PropagationStopped : 1;
                        bool ImmPropagationStopped : 1;
                        bool WasDispatched : 1;
                    };
                }
            }

            // src: PDB 1.10.155 (member, destructor, operator->, conversion)
            template <>
            class SPtr<Instances::fl_events::Event>
            {
            public:
                // a pointer with its lowest bit set is not counted
                ~SPtr()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<Instances::fl_events::Event*>(
                                reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                Instances::fl_events::Event* operator->() const { return pObject; }
                operator Instances::fl_events::Event*() const { return pObject; }

                Instances::fl_events::Event* pObject;
            };

            namespace Classes
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, CreateEventObject)
                    class EventDispatcher : public Class
                    {
                    public:
                        SPtr<Instances::fl_events::Event> CreateEventObject(const ASString& type, bool bubbles,
                                                                           bool cancelable);
                    };
                }
            }

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, members, DispatchSingleEvent, DispatchToTarget)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        bool DispatchToTarget(const ASString& type, fl::Object* target, bool useCapture,
                                              DisplayObject* dispObject);

                        VM& VMRef;
                        void* pImpl;

                    protected:
                        bool DispatchSingleEvent(Event* evtObj, bool useCapture);
                    };

                    bool EventDispatcher::DispatchToTarget(const ASString& type, fl::Object* target, bool useCapture,
                                                           DisplayObject* dispObject)
                    {
                        // nobody listens yet
                        if (!pImpl)
                        {
                            return true;
                        }

                        // a pending exception blocks dispatching; say so in the log
                        if (GetVM().IsException())
                        {
                            ASVM& machine = static_cast<ASVM&>(GetVM());
                            if (machine.GetLogState())
                            {
                                machine.GetLogState()->LogScriptError("Can't dispatch '%s' - exception is not cleared",
                                                                 type.ToCStr());
                            }
                            return true;
                        }

                        Classes::fl_events::EventDispatcher& dispatcherClass =
                            static_cast<Classes::fl_events::EventDispatcher&>(GetClass());
                        SPtr<Event> evtObj = dispatcherClass.CreateEventObject(type, false, false);
                        evtObj->Target = target;
                        evtObj->CurrentTarget = target;
                        if (!DispatchSingleEvent(evtObj, useCapture) && dispObject)
                        {
                            dispObject->SetExecutionAborted();
                        }
                        return !evtObj->IsDefaultPrevented();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142221250

// @f4 0x142224320
// Scaleform::GFx::AS3::InstanceTraits::fl_events::TouchEvent::MakeObject   as3_obj_events_touchevent.cpp:628
namespace f4m_142224330 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Object {};

class Value {
public:
    void Pick(Object* v);
};

class Traits {
public:
    virtual ~Traits();
    void* Alloc() const;
};

namespace InstanceTraits {

class Traits : public AS3::Traits {
public:
    virtual void fl_events_TouchEvent_MakeObject(Value& result, Traits& t) = 0;
};

namespace fl_events {

class GestureEvent : public Traits {
};

class TransformGestureEvent : public GestureEvent {
public:
    virtual void fl_events_TouchEvent_MakeObject(Value& result, Traits& t);
};

} // namespace fl_events
} // namespace InstanceTraits

namespace Instances {
namespace fl_events {

class TouchEvent : public Object {
    friend class Scaleform::GFx::AS3::InstanceTraits::fl_events::TransformGestureEvent;
protected:
    TouchEvent(InstanceTraits::Traits& t);
};

} // namespace fl_events
} // namespace Instances

namespace InstanceTraits {
namespace fl_events {

// src: PC_PDB_2019 0x142224330
void TransformGestureEvent::fl_events_TouchEvent_MakeObject(Value& result, Traits& t) {
    void* mem = t.Alloc();
    Instances::fl_events::TouchEvent* obj = mem ? new (mem) Instances::fl_events::TouchEvent(t) : 0;
    result.Pick(obj);
}

} // namespace fl_events
} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142224330

// @f4 0x142224360
// Scaleform::GFx::AS3::InstanceTraits::fl_events::TransformGestureEvent::MakeObject   as3_obj_events_transformgestureevent.cpp:363
namespace f4m_142224370 {
namespace Scaleform { namespace GFx { namespace AS3 {
class Object { public: virtual ~Object(); };
class Traits {
public:
    void* Alloc() const;
};
namespace InstanceTraits { class Traits : public AS3::Traits {}; }
class Value {
public:
    void Pick(Object* v);
};
namespace InstanceTraits { namespace fl_events { class TransformGestureEvent; } }
namespace Instances { namespace fl_events {
class TransformGestureEvent : public Object {
    friend class InstanceTraits::fl_events::TransformGestureEvent;
protected:
    TransformGestureEvent(InstanceTraits::Traits& t);
};
}}
namespace InstanceTraits { namespace fl_events {
class GestureEvent : public InstanceTraits::Traits {
public:
    virtual ~GestureEvent();
    virtual void MakeObject(Value& result, InstanceTraits::Traits& t);
};
class TransformGestureEvent : public GestureEvent {
public:
    virtual void MakeObject(Value& result, InstanceTraits::Traits& t);
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142224370
void InstanceTraits::fl_events::TransformGestureEvent::MakeObject(Value& result, InstanceTraits::Traits& t) {
    result.Pick(new (t.Alloc()) Instances::fl_events::TransformGestureEvent(t));
}
}   // namespace f4m_142224370

// @f4 0x142224460
// Scaleform::GFx::AS3::Instances::fl_events::Event::NeedsCloning   as3_obj_events_event.cpp:313
namespace f4m_142224470 {
namespace Scaleform
{
    typedef size_t UPInt;
    class MemoryHeap;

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
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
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

            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                virtual void ForEachChild_GC(RefCountCollector<Stat>* prcc, void (*op)(RefCountCollector<Stat>*, const RefCountBaseGC<Stat>**)) const;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            typedef RefCountBaseGC<328> GASRefCountBase;

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(NULL) {}
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.pObject;
                    }
                    return *this;
                }
                SPtr& operator=(T* p) { return SetPtr(p); }
                SPtr& SetPtr(T* p);

                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            class Object;

            namespace Instances
            {
                namespace fl
                {
                    class Object;

                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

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
                    kThunk,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure
                };

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                Value() : Flags(kUndefined), Bonus(NULL) {}
                Value(const ASString& v);
                Value(bool v) : Flags(kBoolean), Bonus(NULL) { value.VBool = v; }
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

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
                bool IsObject() const { KindType k = GetKind(); return k == kObject || k == kClass || k == kFunction || k == kThunkFunction; }
                Instances::fl::Object* GetObject() const { return value.VObj; }
                unsigned int AsUInt() const { return value.VUInt; }

                CheckResult ToUInt32Value();

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned int Flags;
                void* Bonus;
                union
                {
                    bool VBool;
                    unsigned int VUInt;
                    Instances::fl::Object* VObj;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                unsigned int Kind;
                SPtr<Instances::fl::Namespace> Obj;
                Value Name;
            };

            class Traits;
            class VMAbcFile;
            class VMAppDomain;
            class XMLSupport;
            class FlashUI;
            class SlotInfo;
            class PropRef;

            class AbsoluteIndex
            {
            public:
                __int64 Index;
            };

            class GlobalSlotIndex
            {
            public:
                UPInt Index;
            };

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                    class GlobalObject;
                }
            }

            namespace Abc
            {
                class MbiInd
                {
                public:
                    long Ind;
                };
            }

            struct ArrayDefaultPolicy
            {
                UPInt Capacity;
            };

            // Scaleform::ArrayLH<T,SID>: ArrayBase<ArrayData<T, AllocatorLH<T,SID> > > (Data, Size, Policy).
            template <class T, int SID>
            class ArrayLH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
            };

            // Scaleform::ArrayDH<T,SID>: ArrayBase<ArrayDataDH<T, AllocatorDH<T,SID> > > (Data, Size, Policy, pHeap).
            template <class T, int SID>
            class ArrayDH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
                MemoryHeap* pHeap;
            };

            template <class T, int SID>
            struct AllocatorPagedCC
            {
            };

            // Scaleform::ArrayPagedCC<T,PageSh,PtrPoolInc,SID> = ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T,SID> >:
            // Size @8, NumPages @0x10, MaxPages @0x18, Pages @0x20 (read by its ClearAndRelease 0x142084d90), then DefaultValue.
            template <class T, int PageSh, int PtrPoolInc, int SID>
            class ArrayPagedCC
            {
            public:
                AllocatorPagedCC<T, SID> Allocator;
                UPInt Size;
                UPInt NumPages;
                UPInt MaxPages;
                T** Pages;
                T DefaultValue;
            };

            class VSBase
            {
            public:
                Value* pCurrent;
                Value* pStack;
            };

            class ValueStack : public VSBase
            {
            public:
                struct Page;

                Page* pCurrentPage;
                Page* pReserved;
            };

            class VRFBase
            {
            public:
                Value* pRF;
                UPInt ReservedNum;
            };

            class ValueRegisterFile : public VRFBase
            {
            public:
                struct Page;

                unsigned short MaxReservedPageSize;
                unsigned short MaxAllocatedPageSize;
                Page* pCurrentPage;
                Page* pReserved;
            };

            class CallFrame
            {
            public:
                bool DiscardResult;
                bool ACopy;
                unsigned __int64 ScopeStackBaseInd;
                const unsigned __int64* CP;
                ValueRegisterFile* pRegisterFile;
                MemoryHeap* pHeap;
                VMAbcFile* pFile;
                Abc::MbiInd MBIIndex;
                const ArrayDH<Value, 2>* pSavedScope;
                const Traits* OriginationTraits;
                ArrayDH<Value, 2>* pScopeStack;
                Value* PrevInitialStackPos;
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
                Value* PrevFirstStackPos;
                Value Invoker;
            };

            enum BuiltinType
            {
                NumBuiltins = 65
            };

            template <class T, int Count>
            class ASStringBuiltinManagerT
            {
            public:
                ASStringNode* Builtins[Count];
                ASStringManager* pStringManager;
            };

            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
            };

            class VM
            {
            public:
                class GCGuard
                {
                public:
                    RefCountCollector<328>* pRCC;
                };

                virtual ~VM();

                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.GetPtr(); }

                bool Initialized;
                bool InDestructor;
                bool LoadingAbcFile;
                StringManager& StringManagerRef;
                GCGuard GC;
                FlashUI& UI;
                int InInitializer;
                MemoryHeap* MHeap;
                SPtr<XMLSupport> XMLSupport_;
                ValueStack OpStack;
                ValueRegisterFile RegisterFile;
                ArrayDH<Value, 2> ScopeStack;
                bool HandleException;
                Value ExceptionObj;
                ArrayLH<Instances::fl::GlobalObject*, 2> GlobalObjects;
                ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
                SPtr<VMAppDomain> SystemDomain;
                SPtr<VMAppDomain> CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& result, Object* _class, unsigned argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), _class, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& result, Object* _class, unsigned argc, const Value* argv);
            };

            class Slots
            {
            public:
                struct Pair;
                struct SetTableType;

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332> VArray;
                SetTableType* pSetTable;
            };

            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }
                bool IsUserDefined() const { return (((unsigned __int64)Flags >> 4) & 1) != 0; }

                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;
                unsigned int MemSize;
                __int64 Flags;
                int TraitsType;
                VM* pVM;
            };

            class Object : public GASRefCountBase
            {
            public:
                enum SlotAttribute
                {
                    aDontEnum = 1
                };
                struct DynAttrsTableType;
                class UserDataHolder;

                virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
                virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
                virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
                virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
                virtual CheckResult DeleteProperty(const Multiname& prop_name);
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
                virtual void AS3Constructor(unsigned argc, const Value* argv);
                virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall);
                virtual void InitInstance(bool extCall);
                virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotAttribute a);
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
                virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
                virtual PropRef FindDynamicSlot(const Multiname& mn);
                virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Instances::fl::Namespace& ns, UPInt& index);

                Traits& GetTraits() const { return *pTraits.GetPtr(); }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                DynAttrsTableType* pDynAttrsTable;
                UserDataHolder* pUserDataHolder;
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    };
                }

                namespace fl_events
                {
                    class Event : public fl::Object
                    {
                    public:
                        bool NeedsCloning() const;
                        virtual const char* GetEventClassName() const;

                    protected:
                        virtual AS3::Object* GetEventClass() const;

                    public:
                        virtual SPtr<Event> Clone() const;


                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                        bool DefaultPrevented : 1;
                        bool PropagationStopped : 1;
                        bool ImmPropagationStopped : 1;
                        bool WasDispatched : 1;
                    };

                    // src: PC_PDB_2019 0x142224470
                    bool Event::NeedsCloning() const
                    {
                        if (WasDispatched)
                            return true;

                        if (GetTraits().IsUserDefined())
                        {
                            Multiname targetPropName(GetVM().GetPublicNamespace(), GetVM().GetStringManager().CreateConstString("target"));
                            Value targetProp;
                            if (const_cast<Event*>(this)->GetProperty(targetPropName, targetProp) && targetProp.IsObject())
                                return Target.GetPtr() != targetProp.GetObject();
                        }
                        return false;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142224470

// @f4 0x1422251a0
// Scaleform::GFx::AS3::Instances::fl_events::StatusEvent::SetCode   as3_obj_events_statusevent.cpp:137
namespace f4m_1422251b0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
    void ReleaseNode();

    const char* pData;        // +0x00
    void* pManager;           // +0x08
    ASStringNode* pLower;     // +0x10
    uint32_t RefCount;        // +0x18
};

class ASStringManager {
public:
    ASStringNode* CreateStringNode(const wchar_t* pstr, __int64 length);
};

class ASString {
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    ASString& operator=(const ASString& other) {
        AssignNode(other.pNode);
        return *this;
    }
    void AssignNode(ASStringNode* node) {
        node->AddRef();
        pNode->Release();
        pNode = node;
    }

    ASStringNode* pNode;
};

namespace AS3 {

class StringManager {
public:
    // The engine's string manager sits behind the builtin string table.
    ASStringManager* GetStringManager() const {
        return *reinterpret_cast<ASStringManager* const*>(reinterpret_cast<const char*>(this) + 0x208);
    }
    ASString CreateString(const wchar_t* pstr, size_t length) const {
        return ASString(GetStringManager()->CreateStringNode(pstr, static_cast<__int64>(length)));
    }
};

class VM {
public:
    StringManager& GetStringManager() const { return *StringManagerRef; }

    const void* const* vtable;       // +0x00
    bool Initialized;                // +0x08
    bool InDestructor;               // +0x09
    bool LoadingAbcFile;             // +0x0A
    StringManager* StringManagerRef; // +0x10
};

class Traits {
public:
    VM& GetVM() const { return *pVM; }

    const void* const* vtable; // +0x00
    void* unk08;               // +0x08
    void* unk10;               // +0x10
    void* unk18;               // +0x18
    uint32_t RefCount;         // +0x20
    void* unk28;               // +0x28
    void* unk30;               // +0x30
    void* unk38;               // +0x38
    void* unk40;               // +0x40
    void* unk48;               // +0x48
    void* unk50;               // +0x50
    void* unk58;               // +0x58
    void* unk60;               // +0x60
    void* unk68;               // +0x68
    void* unk70;               // +0x70
    void* unk78;               // +0x78
    VM* pVM;                   // +0x80
};

class Object {
public:
    VM& GetVM() const { return pTraits->GetVM(); }
    StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

    const void* const* vtable; // +0x00
    void* unk08;               // +0x08
    void* unk10;               // +0x10
    void* unk18;               // +0x18
    uint32_t RefCount;         // +0x20
    Traits* pTraits;           // +0x28
};

namespace Instances {
namespace fl_events {

class Event : public Object {
public:
    void* unk30; // +0x30
    void* unk38; // +0x38
    void* unk40; // +0x40
    void* unk48; // +0x48
    void* unk50; // +0x50
    void* unk58; // +0x58
};

class StatusEvent : public Event {
public:
    void SetCode(wchar_t ch);

    ASString Code;  // +0x60
    ASString Level; // +0x68
};

// Sets the status code to the one-character string ch.
void StatusEvent::SetCode(wchar_t ch) // src: PC_PDB_2019 0x1422251b0
{
    Code = GetStringManager().CreateString(&ch, 1);
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422251b0

// @f4 0x1422252d0
// Scaleform::GFx::AS3::Instances::fl_events::StatusEvent::SetLevel   as3_obj_events_statusevent.cpp:150
namespace f4m_1422252e0 {
namespace Scaleform { namespace GFx {
struct ASStringNode {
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
    ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    void AssignNode(ASStringNode* pnode) {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }
    ASString& operator=(const ASString& src) { AssignNode(src.pNode); return *this; }
    ASStringNode* pNode;
};
class ASStringManager {
public:
    ASStringNode* CreateStringNode(const wchar_t* pwstr, int64_t len);
    ASString CreateString(const wchar_t* pwstr, int64_t len = -1) { return ASString(CreateStringNode(pwstr, len)); }
};
namespace AS3 {
enum BuiltinType { AS3Builtin_comma = 14 };
class StringManager {
public:
    const ASString& GetBuiltin(BuiltinType btype) const { return Builtins[btype]; }
    ASString CreateString(const wchar_t* pwstr) const { return pStringManager->CreateString(pwstr); }
    ASString Builtins[15];   // 00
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
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    ASStringManager* pStringManager;   // 208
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
namespace Instances { namespace fl_events {
class StatusEvent : public Object {
public:
    void SetLevel(const wchar_t* pwstr);
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    ASString Level;   // 68
};
}}
}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3::Instances::fl_events;

// src: PC_PDB_2019 0x1422252e0
void StatusEvent::SetLevel(const wchar_t* pwstr) {
    Level = GetStringManager().CreateString(pwstr);
}
}   // namespace f4m_1422252e0

// @f4 0x142225850
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::addEventListener   as3_obj_events_eventdispatcher.cpp:84
namespace f4m_142225860 {
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Events/AS3_Obj_Events_EventDispatcher.cpp:83 (EventDispatcher::addEventListener), preprocessed text reduced by tools/sfreduce (library text, Shipping x64)
// config: game build has GFX_MAX_KEYBOARD_SUPPORTED 1 and GFX_MAX_MICE_SUPPORTED 1 (KeyboardStates[1] below); layouts: ready/sflayout/shadow_kept patches
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Events/AS3_Obj_Events_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
// this one function needs)
// src: PC_PDB_2019 0x142225860
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t UPInt;
typedef ptrdiff_t SPInt; }
namespace Scaleform {
typedef unsigned char UInt8;
typedef UInt8 UByte;
typedef unsigned short UInt16;
typedef long SInt32;
typedef unsigned long UInt32;
typedef unsigned __int64 UInt64; }
namespace Scaleform {
typedef double Double; }
namespace Scaleform {
enum StatBasicValues {
StatGroup_Default = 0,
StatGroup_Core = 16,
Stat_Mem = StatGroup_Default + 1,
Stat_Default_Mem = Stat_Mem + 1,
StatHeap_Start = StatGroup_Core,
Stat_MaxId = 64 << 6,
Stat_EntryCount = 512, HeapId_Default = 1 }; enum StatGroup {
StatGroup_Renderer = 1 << 6,
StatGroup_RenderGen = 2 << 6,
StatGroup_GFxFontCache = 3 << 6,
StatGroup_GFxMovieData = 4 << 6,
StatGroup_GFxMovieView = 5 << 6,
StatGroup_GFxRenderCache = 6 << 6,
StatGroup_GFxPlayer = 7 << 6,
StatGroup_GFxIME = 8 << 6,
StatGroup_GFxAmp = 9 << 6,
Stat_Image_Mem = Stat_Default_Mem + 1, Stat_String_Mem, Stat_Debug_Mem, Stat_DebugHUD_Mem,
Stat_DebugTracker_Mem, Stat_StatBag_Mem, }; }
namespace Scaleform { template<class T> struct ListNode { union { T* pPrev; void* pVoidPrev; }; union { T* pNext; void* pVoidNext; }; };
template<class T, class B = T> class List { private: ListNode<B> Root; }; }
namespace Scaleform { class SysAllocBase { };
class SysAllocPaged : public SysAllocBase { }; }
namespace Scaleform { struct AllocInfo { }; }
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap> { public: struct HeapDesc { }; struct LimitHandler { }; protected:
virtual ~MemoryHeap() ; public:
virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
virtual void DestroyArena(UPInt arena) = 0;
virtual bool ArenaIsEmpty(UPInt arena) = 0;
virtual MemoryHeap* CreateHeap(const char* name,
const HeapDesc& desc) = 0;
virtual void SetLimitHandler(LimitHandler* handler) = 0;
virtual void SetLimit(UPInt newLimit) = 0;
virtual void AddRef() = 0;
virtual void Release() = 0;
virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0; }; }
namespace Scaleform { class Memory { public:
static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size) { return heap->Alloc(size); } };
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr; template<int Stat>
class NewOverrideBase { public:
void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; } void operator delete(void *p, Scaleform::MemoryHeap*) ;
}; }
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH { };
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH { };
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH { }; template<class T>
class ConstructorPOD { }; template<class T>
class ConstructorMov { };
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH : AllocatorBaseDH<SID>, ConstructorMov<T> {}; }
namespace Scaleform {
struct ArrayDefaultPolicy {
ArrayDefaultPolicy() : Capacity(0) {} private: UPInt Capacity; };
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase {
typedef T ValueType; ArrayDataBase()
: Data(0), Size(0), Policy() {} ValueType* Data; UPInt Size; SizePolicy Policy; };
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy> { };
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy> {
const MemoryHeap* pHeap; };
template<class T, class Allocator, class SizePolicy> struct ArrayDataCC :
ArrayDataBase<T, Allocator, SizePolicy> { };
template<class ArrayData> class ArrayBase { public:
typedef typename ArrayData::ValueType ValueType;
void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; } void operator delete(void *p, Scaleform::MemoryHeap*) ;
UPInt GetSize() const { return Data.Size; }
ValueType& operator [] (UPInt index) {
return Data.Data[index]; }
void InsertAt(UPInt index, const ValueType& val = ValueType()); protected: ArrayData Data; };
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> > { };
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> > { };
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > { }; }
namespace Scaleform { template<class T>
class ConstructorPagedPOD : public ConstructorPOD<T> { };
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T> { };
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator { public:
typedef T ValueType; private: UPInt Size; UPInt NumPages; UPInt MaxPages; T** Pages; };
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> > { private:
ValueType DefaultValue; }; }
namespace Scaleform { template<class C> class IdentityHash { };
template<class C, class HashF = FixedSizeHash<C>,
class AltHashF = HashF,
class Allocator = AllocatorGH<C>,
class Entry = HashsetCachedEntry<C, HashF> > class HashSetBase { public:
HashSetBase() : pTable(0) { }
template<class CRef>
inline void Add(void* pmemAddr, const CRef& key) {
UPInt hashValue = HashF()(key);
add(pmemAddr, key, hashValue); } template<class K>
C* GetAlt(const K& key) {
SPInt index = findIndexAlt(key); if (index >= 0)
return &E(index).Value; return 0; } private: template<class K>
SPInt findIndexAlt(const K& key) const { if (pTable == 0) return -1;
UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
return findIndexCore(key, hashValue); } template<class K>
SPInt findIndexCore(const K& key, UPInt hashValue) const {
UPInt index = hashValue;
const Entry* e = &E(index);
if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index)) return -1; while(1) {
if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key) { return index; }
index = e->NextInChain;
if (index == (UPInt)-1) break; e = &E(index); } return -1; }
template<class CRef>
void add(void* pmemAddr, const CRef& key, UPInt hashValue);
Entry& E(UPInt index) {
return *(((Entry*) (pTable + 1)) + index); }
const Entry& E(UPInt index) const {
return *(((Entry*) (pTable + 1)) + index); } struct TableType { UPInt EntryCount; UPInt SizeMask; }; TableType* pTable; };
template<class C, class HashF = FixedSizeHash<C>,
class AltHashF = HashF,
class Allocator = AllocatorGH<C>,
class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> { public:
typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
template<class CRef>
inline void Add(const CRef& key) {
BaseType::Add(this, key); } };
template<class C, class HashF = FixedSizeHash<C>,
class AltHashF = HashF,
int SID = Stat_Default_Mem,
class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry> { };
template<class C, class U, class HashF> struct HashNode { C First; U Second; struct NodeRef { const C* pFirst; const U* pSecond;
NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
inline UPInt GetHash() const { return HashF()(*pFirst); } }; template<class K>
bool operator == (const K& src) const { return (First == src); } template<class K>
static UPInt CalcHash(const K& data) { return HashF()(data); }
inline UPInt GetHash() const { return HashF()(First); } struct NodeHashF { template<class K>
UPInt operator()(const K& data) const { return data.GetHash(); } }; struct NodeAltHashF { template<class K>
UPInt operator()(const K& data) const { return HashNode<C,U,HashF>::CalcHash(data); } }; };
template<class C, class HashF>
class HashsetNodeEntry { public: SPInt NextInChain; C Value;
bool IsEmpty() const { return NextInChain == -2; }
UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; } };
template<class C, class HashF>
class HashsetCachedNodeEntry { };
template<class C, class U,
class HashF = FixedSizeHash<C>,
class Allocator = AllocatorGH<C>,
class HashNode = Scaleform::HashNode<C,U,HashF>,
class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
class Container = HashSet<HashNode, typename HashNode::NodeHashF,
typename HashNode::NodeAltHashF, Allocator, Entry> > class Hash { public: Container mHash; public:
inline void Add(const C& key, const U& value) {
typename HashNode::NodeRef e(key, value); mHash.Add(e); }
inline U* Get(const C& key) {
HashNode* p = mHash.GetAlt(key);
return p ? &p->Second : 0; } };
template<class C, class U,
class HashF = FixedSizeHash<C>,
int SID = Stat_Default_Mem,
class HashNode = Scaleform::HashNode<C,U,HashF>,
class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> > class HashLH
: public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry> { };
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
: public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> > { };
template<class C, class U, int SID = Stat_Default_Mem, class HashF = IdentityHash<C> >
class HashIdentityLH
: public HashUncachedLH<C, U, HashF, SID> { }; }
namespace Scaleform { class WeakPtrProxy;
class RefCountImplCore { protected: int RefCount; public:
virtual ~RefCountImplCore(); };
class RefCountNTSImplCore { };
class RefCountImpl : public RefCountImplCore { };
class RefCountVImpl : public RefCountImplCore { };
class RefCountNTSImpl : public RefCountNTSImplCore { };
class RefCountWeakSupportImpl : public RefCountNTSImpl { };
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base { };
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> { };
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat> { };
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat> { }; template<class C> class Ptr { protected: C *pObject; public:
inline operator C* () const { return pObject; } }; template<class C> class WeakPtr { private:
mutable Ptr<WeakPtrProxy> pProxy; }; }
namespace Scaleform { namespace GFx { enum StatMovieView {
StatMV_Default = StatGroup_GFxMovieView, StatMV_Mem,
StatMV_MovieClip_Mem,
StatMV_ActionScript_Mem,
StatMV_ASString_Mem, StatMV_Text_Mem, StatMV_XML_Mem, StatMV_Other_Mem, StatMV_VM, StatMV_VM_VM_Mem,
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
StatMV_VM_Tracer_Mem, StatMV_Tks, StatMV_Advance_Tks, StatMV_Action_Tks, StatMV_Seek_Tks,
StatMV_Timeline_Tks, StatMV_Input_Tks, StatMV_Mouse_Tks,
StatMV_ScriptCommunication_Tks,
StatMV_GetVariable_Tks,
StatMV_SetVariable_Tks, StatMV_Invoke_Tks,
StatMV_InvokeAction_Tks, StatMV_Display_Tks,
StatMV_FontThrash_Tks,
StatMV_GradientGen_Tks,
StatMV_FontMiss_Tks, StatMV_Counters, StatMV_Invoke_Cnt,
StatMV_MCAdvance_Cnt,
StatMV_Tessellate_Cnt }; }}
namespace Scaleform { namespace GFx { class ASString;
class ASStringManager; struct ASStringNode { const char* pData;
ASStringManager* pManager; union {
ASStringNode* pLower;
ASStringNode* pNextAlloc; }; UInt32 RefCount; UInt32 HashFlags; void AddRef() { RefCount++; } void Release() {
if (--RefCount == 0) ReleaseNode(); } void ReleaseNode(); };
struct ASStringNodeHolder {
ASStringNodeHolder(ASStringNode* pnode = 0): pNode(pnode) {}
ASStringNode* pNode; };
class ASConstString : protected ASStringNodeHolder { public:
explicit ASConstString(const ASString& other); public:
unsigned GetHashFlags() const { return pNode->HashFlags; }
ASStringNode* GetNode() const { return pNode; } };
class ASString : public ASConstString { public:
ASString(const ASString& src)
: ASConstString(src) { pNode->AddRef(); } ~ASString() { pNode->Release(); }
bool operator == (const ASString& str) const {
return pNode == str.pNode; } }; inline
ASConstString::ASConstString(const ASString& other)
: ASStringNodeHolder(other.GetNode()) { }
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT {
ASStringNodeHolder Builtins[Builtin_Count]; public:
const ASStringNodeHolder& GetBuiltinNodeHolder(Builtin_Type btype) const { return Builtins[btype]; }
const ASString& GetBuiltin(Builtin_Type btype) const { return (const ASString&)GetBuiltinNodeHolder(btype); } };
struct ASStringHashFunctor {
inline UPInt operator() (const ASString& str) const {
return str.GetHashFlags(); } };
template<class U, class BaseType>
class ASStringHashBase : public BaseType { }; template <class U>
class ASStringHash : public ASStringHashBase<U, HashUncachedLH<ASString, U, ASStringHashFunctor, StatMV_ASString_Mem> > { }; }}
namespace Scaleform { namespace GFx { namespace AS3 { enum BuiltinType { AS3Builtin_empty_,
AS3Builtin_undefined, AS3Builtin_null, AS3Builtin_void, AS3Builtin_true, AS3Builtin_false, AS3Builtin_boolean, AS3Builtin_number, AS3Builtin_string,
AS3Builtin_function, AS3Builtin_object, AS3Builtin_xml, AS3Builtin_unknown, AS3Builtin_hitArea, AS3Builtin_comma, AS3Builtin_zero, AS3Builtin_NaN,
AS3Builtin_Infinity,
AS3Builtin_minusInfinity_,
AS3Builtin_objPrefix,
AS3Builtin_squareBracketClose,
AS3Builtin_namespace, AS3Builtin_global, AS3Builtin_length,
AS3Builtin_toString, AS3Builtin_valueOf, AS3Builtin_Class, AS3Builtin_Date,
AS3Builtin_activate, AS3Builtin_added,
AS3Builtin_addedToStage, AS3Builtin_removed,
AS3Builtin_removedFromStage,
AS3Builtin_deactivate,
AS3Builtin_enterFrame,
AS3Builtin_frameConstructed,
AS3Builtin_exitFrame, AS3Builtin_timer,
AS3Builtin_timerComplete,
AS3Builtin_complete,
AS3Builtin_progress,
AS3Builtin_socketData, AS3Builtin_open, AS3Builtin_init, AS3Builtin_render, AS3Builtin_resize,
AS3Builtin_mouseCursorChange, AS3Builtin_click,
AS3Builtin_doubleClick,
AS3Builtin_mouseDown,
AS3Builtin_mouseMove,
AS3Builtin_mouseOut,
AS3Builtin_mouseOver, AS3Builtin_mouseUp,
AS3Builtin_mouseWheel, AS3Builtin_rollOut,
AS3Builtin_rollOver, AS3Builtin_keyDown, AS3Builtin_keyUp,
AS3Builtin_gamePadAnalogChange, AS3Builtin_update, AS3Builtin_status,
AS3Builtin_textInput, AS3Builtin_change, AS3Builtin_scroll,
AS3BuiltinConst_Count_ }; class StringManager
: public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_> { }; }}} namespace Scaleform {
enum { Mem_Stat = GFx::StatMV_VM }; }
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class Class; class VM; class VMAppDomain;
template <typename T> class SPtr { public: typedef T ObjType; public:
operator ObjType*() const { return pObject; } private:
mutable ObjType* pObject; };
namespace ClassTraits { class Traits; } namespace Abc { class MbiInd { }; } }}}
namespace Scaleform { class Key { public: enum Code { None = 0, A = 65, B, C, D, E, F, G, H, I, J, K, L, M, N, O, P, Q, R, S, T, U, V, W, X, Y, Z, Num0 = 48,
Num1, Num2, Num3, Num4, Num5, Num6, Num7, Num8, Num9, KP_0 = 96, KP_1, KP_2, KP_3, KP_4, KP_5, KP_6, KP_7, KP_8, KP_9, KP_Multiply, KP_Add, KP_Enter,
KP_Subtract, KP_Decimal, KP_Divide, F1 = 112, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12, F13, F14, F15, Backspace = 8, Tab, Clear = 12, Return, Shift = 16,
Control, Alt, Pause, CapsLock = 20, Escape = 27, Space = 32, PageUp, PageDown, End = 35, Home, Left, Up, Right, Down, PrintScreen = 44, Insert = 45, Delete,
Help, NumLock = 144, ScrollLock = 145, LeftShift = 160, RightShift, LeftControl, RightControl, LeftAlt, RightAlt, Semicolon = 186, Equal = 187, Comma = 188,
Minus = 189, Period = 190, Slash = 191, Bar = 192, BracketLeft = 219, Backslash = 220, BracketRight = 221, Quote = 222, OEM_AX = 0xE1, OEM_102 = 0xE2,
ICO_HELP = 0xE3, ICO_00 = 0xE4, KeyCount }; }; }
namespace Scaleform { namespace GFx {
class Event : public NewOverrideBase<Stat_Default_Mem> { public: enum EventType { Unknown, MouseMove, MouseDown, MouseUp, MouseWheel, KeyDown, KeyUp,
SceneResize, SetFocus, KillFocus, TouchBegin, TouchEnd, TouchMove, TouchTap, GestureBegin, Gesture, GestureEnd, GestureSimple, GamePadAnalog,
OrientationChanged, AppLifecycle, DoShowMouse, DoHideMouse, DoSetMouseCursor, EnableClipping, DisableClipping, Accelerometer, Geolocation, Status, Char, IME };
};
class KeyboardState : public RefCountBase<KeyboardState, Stat_Default_Mem> { public: class IListener { public:
virtual ~IListener() ; }; protected:
IListener* pListener; class KeyQueue { private:
enum { KeyQueueSize = 100 }; struct KeyRecord { UInt32 wcharCode; short code;
Event::EventType event; UByte ascii;
} Buffer[KeyQueueSize]; unsigned PutIdx; unsigned GetIdx; unsigned Count; public: } KeyQueue;
UByte Keymap[Key::KeyCount / 8 + 1]; }; }}
namespace Scaleform { namespace Render { template <class T> class Point { public: T x; T y; }; template <class T> class RectData { }; template <class T>
class Rect : public RectData<T> { };
typedef Point<float> PointF;
typedef Rect<float> RectF; template<>
class RectData<float> { public:
__declspec(align(16)) float x1; }; }}
namespace Scaleform { namespace Render { class Color { }; }}
namespace Scaleform { namespace Render {
template <typename T> class Matrix2x4Data { public:
static const unsigned Rows = 2; T M[Rows][4]; };
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T> { };
typedef Matrix2x4<float> Matrix2F; }}
namespace Scaleform { enum GStatRenderer {
StatRender_Default = StatGroup_Renderer, StatRender_Mem,
StatRender_MeshStaging_Mem,
StatRender_RenderPipeline_Mem,
StatRender_MeshCacheMgmt_Mem,
StatRender_Context_Mem,
StatRender_NodeData_Mem,
StatRender_TreeCache_Mem,
StatRender_TextureManager_Mem,
StatRender_MatrixPool_Mem,
StatRender_Text_Mem, StatRender_Font_Mem }; }
namespace Scaleform { namespace Render {
template <typename T> class Matrix3x4Data { public:
static const unsigned Rows = 3; T M[Rows][4]; };
template <typename T>
class Matrix3x4 : public Matrix3x4Data<T> { };
typedef Matrix3x4<float> Matrix3F; }}
namespace Scaleform { namespace Render {
template <typename T> class Matrix4x4Data { public:
static const unsigned Rows = 4; T M[Rows][4]; };
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T> { };
typedef Matrix4x4<float> Matrix4F; }}
namespace Scaleform { namespace GFx {
using Render::Color;
using Render::RectF;
using Render::PointF;
using Render::Matrix2F;
template <UInt32 mask>
inline void G_SetFlag(UInt32& pvalue, bool state) {
(state) ? (pvalue |= mask) : (pvalue &= (~mask)); } }}
namespace Scaleform { namespace GFx { namespace AS3 { class Traits; class WeakProxy; namespace Instances { class Function;
class ThunkFunction; }
namespace Instances { namespace fl { class GlobalObject; class Namespace; } }
namespace InstanceTraits { class Traits; } struct ThunkInfo { }; class Value { public:
typedef Double Number; enum KindType { kUndefined = 0, kBoolean, kInt, kUInt, kNumber, kThunk, kMethodInd, kVTableInd, kInstanceTraits, kClassTraits, kString,
kNamespace, kObject, kClass, kFunction, kThunkFunction, kThunkClosure, kVTableIndClosure, }; public: inline
Value(const Value& other)
: Flags(other.Flags)
, Bonus(other.Bonus)
, value(other.value) { other.AddRef(); } ~Value() { Release(); } public:
bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
bool IsValidWeakRef() const; bool MakeWeakRef(); public:
enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 }; inline
KindType GetKind() const {
return static_cast<KindType>(Flags & kindMask); } public:
static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
bool IsRefCounted() const { return IsRefCounted(GetKind()); } private:
void AddRefInternal() const;
void ReleaseInternal();
void AddRefWeakRef() const;
void ReleaseWeakRef(); inline void AddRef() const { if (IsRefCounted()) { if (IsWeakRef()) AddRefWeakRef(); else AddRefInternal(); } } inline void Release() {
if (IsRefCounted()) { if (IsWeakRef()) ReleaseWeakRef(); else ReleaseInternal(); } } private: union Extra {
Extra() : pWeakProxy(0) {}
Extra(WeakProxy* v) : pWeakProxy(v) {}
WeakProxy* pWeakProxy; }; union V1U { bool VBool; SInt32 VInt; UInt32 VUInt; ASStringNode* VStr; Object* VObj; Class* VClass;
Instances::Function* VFunct;
const ThunkInfo* VThunk;
Instances::ThunkFunction* VThunkFunct;
Instances::fl::Namespace* VNs;
InstanceTraits::Traits* ITr;
ClassTraits::Traits* CTr; }; union V2U { Object* VObj;
const Traits* pTraits; }; struct VStruct { V1U _1; V2U _2; }; union VU { public: VU() {}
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
VU(Object* p, const ThunkInfo& f) { VS._2.VObj = p; VS._1.VThunk = &f; }
VU(Object* p, SInt32 v) { VS._2.VObj = p; VS._1.VInt = v; }
VU(SInt32 v, const Traits& tr) {
VS._2.pTraits = &tr; VS._1.VInt = v; } public:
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
const Traits& GetTraits() const { return *VS._2.pTraits; } public: double VNumber; VStruct VS; }; private: UInt32 Flags; Extra Bonus; VU value; };
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value> ValueArrayDH;
typedef ValueArrayDH ScopeStackType;
typedef ArrayLH<Instances::fl::GlobalObject*> TGlobalObjects;
bool StrictEqual(const Value& x, const Value& y); }}}
namespace Scaleform { namespace GFx { namespace AS3 { class AbsoluteIndex { }; }}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem> { }; }
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat> { public:
typedef class RefCountCollector<Stat> Collector; private: union {
mutable Collector* _pRCC;
mutable UPInt pRCCRaw; }; union {
mutable const RefCountBaseGC* pNext;
mutable const RefCountBaseGC* pNextRoot; }; union {
mutable const RefCountBaseGC* pPrev;
mutable const RefCountBaseGC* pPrevRoot; };
mutable UInt32 RefCount; };
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat> { };
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType { }; }}}
namespace Scaleform { namespace GFx { namespace AS3 { class VMAbcFile; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
typedef ArrayLH_POD<UPInt, StatMV_VM_AbcFile_Mem> TOpCode;
typedef const TOpCode::ValueType* TOpCodeVTP;
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem> { }; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { class SlotInfo { }; }}}
namespace Scaleform {
template<class T> class AutoPtr { public:
AutoPtr<T>& operator=(T* p);
T* operator->() const { return pObject; }
operator bool(void) const { return pObject != 0; } private: T* pObject; bool Owner; }; }
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinTraitsType { Traits_Unknown, Traits_Boolean, Traits_SInt, Traits_UInt, Traits_Number, Traits_String, Traits_Namespace, Traits_Array, Traits_Date,
Traits_Function, Traits_Dictionary,
Traits_Vector_object, Traits_QName, Traits_XML, Traits_XMLList, Traits_Activation, Traits_Catch,
Traits_DisplayObject_Begin,
Traits_DisplayObject = Traits_DisplayObject_Begin,
Traits_InteractiveObject, Traits_Shape, Traits_MorphShape, Traits_AVM1Movie, Traits_Bitmap,
Traits_SimpleButton,
Traits_DisplayObjectContainer, Traits_Sprite, Traits_MovieClip, Traits_Stage, Traits_Loader,
Traits_DisplayObject_End, Traits_ByteArray, Traits_Vector_int, Traits_Vector_uint, Traits_Vector_double, Traits_Vector_String }; namespace Instances {
namespace fl {
class GlobalObjectCPP; } }
class Object : public GASRefCountBase { public: struct DynAttrsKey { struct HashFunctor { }; };
typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType; public: virtual ~Object(); public:
const Traits& GetTraits() const { return *pTraits; } VM& GetVM() const;
BuiltinTraitsType GetTraitsType() const; protected:
struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem> { }; private:
SPtr<Traits> pTraits;
DynAttrsType DynAttrs;
UserDataHolder* pUserDataHolder; }; }}}
namespace Scaleform { namespace GFx { namespace AS3 {
class ASStringNodePtrHashFunc { }; class Slots { public:
typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType; private: struct Pair { };
typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
UPInt FirstOwnSlotNum;
const Slots* Parent; VArrayType VArray; SetType Set; };
namespace ClassTraits { class ClassClass; class Function; }
class Traits : public GASRefCountBase, public Slots { public:
BuiltinTraitsType GetTraitsType() const { return TraitsType; }
virtual ASString GetName() const = 0; public:
bool IsInstanceTraits() const { return (Flags & IsClassMask) == 0; } public: VM& GetVM() const { return *pVM; } protected:
AbsoluteIndex FirstOwnSlotInd;
UPInt FixedValueSlotNumber; private: enum {
ArrayLikeOffset = 0,
ObjectTypeOffset = 1,
IsInterfaceOffset = 2, HasTailOffset = 3,
IsAbcObjectOffset = 4, IsClassOffset = 5, IsFinalOffset = 6, TmpBitOffset = 7, }; enum {
ArrayLikeMask = 1 << ArrayLikeOffset,
ObjectTypeMask = 1 << ObjectTypeOffset,
IsInterfaceMask = 1 << IsInterfaceOffset,
HasTailMask = 1 << HasTailOffset,
IsAbcObjectMask = 1 << IsAbcObjectOffset,
IsClassMask = 1 << IsClassOffset,
IsFinalMask = 1 << IsFinalOffset,
TmpBitMask = 1 << TmpBitOffset, }; unsigned MemSize;
mutable SPInt Flags;
BuiltinTraitsType TraitsType; VM* pVM; };
namespace ClassTraits {
class Traits : public AS3::Traits { }; } inline
BuiltinTraitsType Object::GetTraitsType() const {
return GetTraits().GetTraitsType(); } inline
VM& Object::GetVM() const {
return GetTraits().GetVM(); } }}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits {
class Traits : public AS3::Traits { };
class CTraits : public Traits { }; }
class Instance : public AS3::Object { }; }}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
class Object : public Instance { }; }}
namespace ClassTraits { namespace fl {
class Object : public Traits { }; }} }}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits { class Function; } }}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl {
class Namespace : public fl::Object { }; }} }}}
namespace Scaleform { namespace GFx { namespace AS3 { class FlashUI { public:
enum StateType {sError, sBreakpoint, sPreStep, sStep}; public:
virtual ~FlashUI() ; protected: StateType State; }; }}}
namespace Scaleform { namespace GFx { namespace AS3 { class VSBase { public:
typedef Value ValueType; protected:
ValueType* pCurrent; ValueType* pStack; };
class ValueStack : public VSBase { public: struct Page { }; private: Page* pCurrentPage; Page* pReserved; }; class VRFBase { public:
typedef Value ValueType; protected: UInt16 ReservedNum; ValueType* pRF; };
class ValueRegisterFile : public VRFBase { public: struct Page { }; private:
UInt16 MaxAllocatedPageSize; Page* pCurrentPage; Page* pReserved; }; }}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl { class Boolean; class Number; class int_; class uint; class String; class Array; class Catch; class QName; class Domain; }
namespace fl_vec { class Vector; class Vector_int; class Vector_uint;
class Vector_double;
class Vector_String; } namespace fl_system {
class ApplicationDomain; } }
typedef ValueRegisterFile RegistersType;
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem> { private: bool DiscardResult;
UPInt ScopeStackBaseInd;
mutable Abc::TOpCodeVTP CP;
RegistersType* pRegisterFile; MemoryHeap* pHeap; VMAbcFile* pFile;
Abc::MbiInd MBIIndex;
const ScopeStackType* pSavedScope;
const Traits* OriginationTraits;
ScopeStackType* pScopeStack;
Value* PrevInitialStackPos;
SPtr<Instances::fl::Namespace> DefXMLNamespace;
Value* PrevFirstStackPos; Value Invoker; };
class XMLSupport : public GASRefCountBase { };
namespace InstanceTraits { namespace fl { class GlobalObject; } }
class VM : public NewOverrideBase<StatMV_VM_VM_Mem> {
friend class MovieRoot; public: virtual ~VM(); public:
typedef ValueStack OpStackType;
typedef ArrayPagedCC<CallFrame, 6, 64, StatMV_VM_VM_Mem> CallStackType; public:
StringManager& GetStringManager() const {
return StringManagerRef; } public:
MemoryHeap* GetMemoryHeap() const { return MHeap; } private: class GCGuard { }; private: bool InDestructor;
AS3::StringManager& StringManagerRef; GCGuard GC; FlashUI& UI; int InInitializer;
MemoryHeap* const MHeap;
SPtr<XMLSupport> XMLSupport_;
OpStackType OpStack;
RegistersType RegisterFile;
ScopeStackType ScopeStack;
bool HandleException; Value ExceptionObj;
TGlobalObjects GlobalObjects;
CallStackType CallStack;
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
SPtr<ClassTraits::fl::QName> TraitsQName;
SPtr<ClassTraits::fl::Catch> TraitsCatch;
SPtr<ClassTraits::fl_vec::Vector> TraitsVector;
SPtr<ClassTraits::fl_vec::Vector_int> TraitsVector_int;
SPtr<ClassTraits::fl_vec::Vector_uint> TraitsVector_uint;
SPtr<ClassTraits::fl_vec::Vector_double> TraitsVector_Number;
SPtr<ClassTraits::fl_vec::Vector_String> TraitsVector_String;
SPtr<ClassTraits::fl_system::ApplicationDomain> TraitsApplicationDomain;
SPtr<ClassTraits::fl::Domain> TraitsDomain;
SPtr<InstanceTraits::Traits> TraitsNull;
SPtr<InstanceTraits::Traits> TraitsVoid;
SPtr<InstanceTraits::Function> NoFunctionTraits;
SPtr<Instances::fl::Namespace> DefXMLNamespace;
SPtr<InstanceTraits::fl::GlobalObject> TraitaGlobalObject;
SPtr<Instances::fl::GlobalObjectCPP> GlobalObject;
Value GlobalObjectValue;
ArrayLH_POD<VMAbcFile*, StatMV_VM_VM_Mem> VMAbcFilesWeak; }; }}}
namespace Scaleform { namespace GFx {
class FileTypeConstants { }; }}
namespace Scaleform { namespace GFx { class MovieDefImpl; }}
namespace Scaleform { namespace GFx {
class State : public RefCountBase<State, Stat_Default_Mem> { };
class UserEventHandler : public State { };
class FSCommandHandler : public State { };
class ASSupport : public State { };
class StateBag : public FileTypeConstants { protected:
virtual StateBag* GetStateBagImpl() const ; }; }}
namespace Scaleform { namespace GFx {
template<class Derived> class LogBase { }; }}
namespace Scaleform { namespace Render {
namespace ContextImpl { class Context;
template <class C, class B> class ContextData_ImplMixin;
template <class C> class DisplayHandle; }
using ContextImpl::Context;
using ContextImpl::DisplayHandle; }}
namespace Scaleform { namespace Render { namespace ContextImpl { class RTHandle { }; template<class C>
class DisplayHandle : public RTHandle { }; class Entry { }; class Context { public:
typedef ContextImpl::Entry Entry; }; }}}
namespace Scaleform { namespace Render { class Viewport { public:
int BufferWidth, BufferHeight; int Left, Top; int Width, Height;
int ScissorLeft, ScissorTop;
int ScissorWidth, ScissorHeight; unsigned Flags; }; }}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry { };
class TreeContainer : public TreeNode { };
class TreeRoot : public TreeContainer { }; }}
namespace Scaleform { namespace GFx {
class ASMovieRootBase;
class Viewport : public Render::Viewport { public: float Scale; float AspectRatio; };
class MemoryContext : public RefCountBase<MemoryContext, Stat_Default_Mem> { };
class Value : public ListNode<Value> {
friend class MovieImpl; protected:
class ObjectInterface : public NewOverrideBase<StatMV_Other_Mem> { }; };
class ExternalInterface : public State { };
typedef Render::DisplayHandle<Render::TreeRoot> MovieDisplayHandle;
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag { public:
Ptr<ASMovieRootBase> pASMovieRoot; enum ScaleModeType { SM_NoScale, SM_ShowAll, SM_ExactFit, SM_NoBorder }; };
class ExternalLibPtr { }; }}
namespace Scaleform { namespace GFx {
class LoadQueueEntry;
class MovieDefRootNode;
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem> { protected:
MovieImpl* pMovieImpl;
Ptr<ASSupport> pASSupport; UByte AVMVersion; public:
inline MovieImpl* GetMovieImpl() const { return pMovieImpl; } }; }}
namespace Scaleform { namespace GFx {
class AvmDisplayObjBase { };
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
public LogBase<DisplayObjectBase> { };
class CharacterHandle : public NewOverrideBase<StatMV_MovieClip_Mem> { };
class DisplayObject : public DisplayObjectBase { }; }}
namespace Scaleform { namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>, public StateBag,
public LogBase<StateBagImpl> { }; }}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject { };
class AvmInteractiveObjBase : public AvmDisplayObjBase { }; }}
namespace Scaleform { namespace GFx {
class DisplayObjContainer : public InteractiveObject { }; }}
namespace Scaleform { namespace GFx {
class FontManagerStates : public RefCountBaseNTS<FontManagerStates, StatMV_Other_Mem>, public StateBag { }; }}
namespace Scaleform { namespace GFx {
class InputEventsQueueEntry { public: enum QueueEntryType { QE_Mouse, QE_Key, QE_Touch, QE_Gesture, QE_AnalogGamePad, QE_Accelerometer, QE_Geolocation,
QE_Status } t; struct MouseEntry { }; struct KeyEntry { };
struct GamePadAnalogEntry { }; struct TouchEntry { }; struct GestureEntry { };
struct AccelerometerEntry { };
struct GeolocationEntry { int IdGeo;
double Latitude, Longitude, Altitude;
double HAccuracy, VAccuracy, Speed, Heading, Timestamp; }; struct StatusEntry { }; union Entry {
MouseEntry mouseEntry; KeyEntry keyEntry;
TouchEntry touchEntry;
GestureEntry gestureEntry;
GamePadAnalogEntry gamepadAnalogEntry;
AccelerometerEntry accelerometerEntry;
GeolocationEntry geolocationEntry;
StatusEntry statusEntry; } u; };
class InputEventsQueue { public:
typedef InputEventsQueueEntry QueueEntry; protected: enum { Queue_Length = 100 };
QueueEntry Queue[Queue_Length]; UPInt StartPos; UPInt UsedEntries;
PointF LastMousePos[1];
UInt32 LastMousePosMask; }; class MouseState { protected:
mutable WeakPtr<InteractiveObject> TopmostEntity;
mutable WeakPtr<InteractiveObject> PrevTopmostEntity;
mutable WeakPtr<InteractiveObject> ActiveEntity;
mutable ArrayLH<WeakPtr<InteractiveObject> > MouseButtonDownEntities;
unsigned CurButtonsState;
unsigned PrevButtonsState;
PointF LastPosition;
unsigned mPresetCursorType; int WheelDelta; bool MouseMoved :1; }; class EventId { public: enum IdCode { Event_Invalid,
Event_Load = 0x000001,
Event_EnterFrame = 0x000002,
Event_Unload = 0x000004,
Event_MouseMove = 0x000008,
Event_MouseDown = 0x000010,
Event_MouseUp = 0x000020,
Event_KeyDown = 0x000040,
Event_KeyUp = 0x000080,
Event_Data = 0x000100,
Event_Initialize = 0x000200,
Event_Press = 0x000400,
Event_Release = 0x000800,
Event_ReleaseOutside = 0x001000,
Event_RollOver = 0x002000,
Event_RollOut = 0x004000,
Event_DragOver = 0x008000,
Event_DragOut = 0x010000,
Event_KeyPress = 0x020000,
Event_Construct = 0x040000,
Event_PressAux = 0x080000,
Event_ReleaseAux = 0x100000,
Event_ReleaseOutsideAux = 0x200000,
Event_DragOverAux = 0x400000,
Event_DragOutAux = 0x800000,
Event_AuxEventMask = 0xF80000,
Event_ButtonEventsMask = 0xFBFC00,
Event_LastCombined = Event_DragOutAux,
Event_NextAfterCombined = (Event_LastCombined << 1),
Event_LoadStart = Event_NextAfterCombined, Event_LoadError, Event_LoadProgress, Event_LoadInit, Event_SockClose, Event_SockConnect, Event_SockData,
Event_SockXML, Event_XMLLoad, Event_XMLData, Event_MouseOver, Event_MouseOut, Event_Click, Event_DoubleClick, Event_MouseWheel, Event_Added, Event_Removed,
Event_Activate, Event_Deactivate, Event_Render, Event_Resize,
Event_FrameConstructed, Event_ExitFrame, Event_TouchBegin, Event_TouchEnd, Event_TouchMove, Event_TouchTap, Event_TouchOver, Event_TouchOut,
Event_TouchRollOver, Event_TouchRollOut, Event_GestureBegin, Event_GestureEnd,
Event_GestureUpdate, Event_GestureAll,
Event_GamePadAnalogChange,
Event_AccelerometerUpdate,
Event_GeolocationUpdate, Event_Status, Event_End,
Event_COUNT = 20 + (Event_End - Event_NextAfterCombined) + 5 }; }; }}
namespace Scaleform { namespace Render { class ScreenToWorld { private: float Sx, Sy; float LastX, LastY; Matrix4F MatProj; Matrix3F MatView; Matrix3F MatWorld;
Matrix4F MatInvProj; }; }}
namespace Scaleform { namespace GFx {
class ASIntervalTimerIntf : public RefCountBase<ASIntervalTimerIntf, StatMV_ActionScript_Mem> { };
struct FocusGroupDescr {
ArrayDH<Ptr<InteractiveObject>, StatMV_Other_Mem> TabableArray;
mutable WeakPtr<InteractiveObject> LastFocused;
Ptr<CharacterHandle> ModalClip;
UInt32 LastFocusKeyCode;
RectF LastFocusedRect;
bool FocusRectShown; };
class MovieImpl : public Movie { public:
typedef Matrix2F Matrix; struct LevelInfo { };
struct ReturnValueHolder : public NewOverrideBase<StatMV_ActionScript_Mem> { }; class DragState { public:
InteractiveObject* pCharacter;
InteractiveObject* pTopmostEntity; bool LockCenter; PointF BoundLT; PointF BoundRB; PointF CenterDelta; };
struct StickyVarNode : public NewOverrideBase<StatMV_ActionScript_Mem> { }; enum FlagsType {
Flag_ViewportSet = 0x0001,
Flag_CachedLogFlag = 0x0002,
Flag_VerboseAction = 0x0004,
Flag_LogRootFilenames = 0x0008,
Flag_LogChildFilenames = 0x0010,
Flag_LogLongFilenames = 0x0020,
Flag_SuppressActionErrors = 0x0040,
Flag_NeedMouseUpdate = 0x0080,
Flag_LevelClipsChanged = 0x0100,
Flag_AdvanceCalled = 0x0200,
Flag_HasChanges = 0x0400,
Flag_NoInvisibleAdvanceFlag = 0x0800,
Flag_SetCursorTypeFuncOverloaded = 0x1000,
Flag_ContinueAnimation = 0x2000,
Flag_StageAutoOrients = 0x4000,
Flag_OnEventLoadProgressCalled = 0x8000,
Flag_DisableFocusAutoRelByClick = 0x010000,
Flag_BackgroundSetByTag = 0x020000,
Flag_MovieIsFocused = 0x040000,
Flag_OptimizedAdvanceListInvalid = 0x080000,
Flag_Paused = 0x100000,
Flag_ExitRequested = 0x200000,
Shift_DisableFocusAutoRelease = 22,
Shift_AlwaysEnableFocusArrowKeys = 24,
Shift_AlwaysEnableKeyboardPress = 26,
Shift_DisableFocusRolloverEvent = 28,
Shift_DisableFocusKeys = 30 };
LoadQueueEntry* pLoadQueueHead;
UInt32 LastLoadQueueEntryCnt;
void InvalidateOptAdvanceList() { G_SetFlag<Flag_OptimizedAdvanceListInvalid>(Flags, true); } public:
Value::ObjectInterface* pObjectInterface; MemoryHeap* pHeap;
Ptr<MovieDefImpl> pMainMovieDef;
InteractiveObject* pMainMovie;
ArrayLH<LevelInfo, StatMV_Other_Mem> MovieLevels;
List<MovieDefRootNode> RootMovieDefNodes;
Ptr<StateBagImpl> pStateBag;
Ptr<Render::TreeRoot> pRenderRoot;
MovieDisplayHandle hDisplayRoot;
Ptr<Render::TreeContainer> pTopMostRoot;
GFx::Viewport mViewport; float PixelScale;
float ViewScaleX, ViewScaleY;
float ViewOffsetX, ViewOffsetY;
ScaleModeType ViewScaleMode;
RectF VisibleFrameRect; RectF SafeRect;
Matrix ViewportMatrix;
Render::ScreenToWorld ScreenToWorld;
mutable Ptr<Log> pCachedLog;
Ptr<UserEventHandler> pUserEventHandler;
Ptr<FSCommandHandler> pFSCommandHandler;
Ptr<ExternalInterface> pExtIntfHandler;
Ptr<FontManagerStates> pFontManagerStates;
ExternalLibPtr* pXMLObjectManager; UInt64 TimeElapsed;
float TimeRemainder; float FrameTime;
unsigned ForceFrameCatchUp;
GFx::InputEventsQueue			InputEventsQueue;
Color BackgroundColor;
MouseState mMouseState[1];
unsigned MouseCursorCount; void* UserData;
KeyboardState KeyboardStates[1]; protected:
ReturnValueHolder* pRetValHolder; public:
UInt32 InstanceNameCount;
DragState CurrentDragStates[1];
ASStringHash<StickyVarNode*> StickyVariables;
ArrayLH<Ptr<InteractiveObject>, StatMV_Other_Mem> TopmostLevelCharacters;
UInt64 StartTickMs, PauseTickMs;
ArrayLH<Ptr<ASIntervalTimerIntf> ,StatMV_Other_Mem> IntervalTimers;
int LastIntervalTimerId;
Ptr<Render::TreeContainer> FocusRectContainerNode;
FocusGroupDescr FocusGroups[16];
unsigned FocusGroupsCnt;
UInt8 FocusGroupIndexes[16];
InteractiveObject* pPlayListHead;
InteractiveObject* pPlayListOptHead;
InteractiveObject* pUnloadListHead; UInt32 Flags; }; }}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl_events {
class EventDispatcher : public Instances::fl::Object { public: struct Listener { unsigned Priority; Value mFunction;
Listener(unsigned p, const Value& v):Priority(p), mFunction(v) {} };
typedef ArrayLH<Listener> ListenersArray;
struct ListenersHash : ASStringHash<ListenersArray*> { };
struct EventDispatcherImpl : public NewOverrideBase<StatMV_ActionScript_Mem> {
ListenersHash CaptureListeners;
ListenersHash Listeners; enum {
Flag_EnterFrame = 0x1,
Flag_Activate = 0x2,
Flag_Deactivate = 0x4, Flag_Render = 0x8,
Flag_Resize				= 0x10,
Flag_FrameConstructed = 0x20,
Flag_ExitFrame = 0x40 }; UInt16 Flags;
UInt8 CaptureButtonHandlersCnt;
UInt8 ButtonHandlersCnt;
EventDispatcherImpl() : Flags(0),
CaptureButtonHandlersCnt(0), ButtonHandlersCnt(0) {} }; public:
void addEventListener(const Value& result, const ASString& type, const Value& listener, bool useCapture, SInt32 priority, bool useWeakReference);
AS3::VM& VMRef;
AutoPtr<EventDispatcherImpl> pImpl; }; }} }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances {
namespace fl_display { class LoaderInfo; } }
namespace Instances { namespace fl_display {
class DisplayObject : public Instances::fl_events::EventDispatcher { public:
SPtr<LoaderInfo> pLoaderInfo;
Ptr<GFx::DisplayObject> pDispObj; }; }} }}}
namespace Scaleform { namespace GFx { namespace AS3 {
class MemoryContextImpl : public MemoryContext { };
class ASVM : public VM { protected:
MovieRoot* pMovieRoot; public:
MovieRoot* GetMovieRoot() const { return pMovieRoot; }
inline GFx::MovieImpl* GetMovieImpl() const; }; class EventChains { public:
typedef ArrayLH<WeakPtr<DisplayObject> > Chain; public:
void AddToChain(EventId::IdCode evtId, DisplayObject* obj); };
class MovieRoot : public ASMovieRootBase, public FlashUI,
public KeyboardState::IListener { protected:
struct MemContextPtr : public Ptr<MemoryContextImpl> { };
MemContextPtr MemContext; AutoPtr<ASVM> pAVM; public: enum ActionLevel { AL_Highest = 0, AL_High, AL_EnterFrame, AL_Frame,
AL_ControllerEvents, AL_Render, AL_Count_,
AL_Lowest = AL_Count_ - 1,
AL_Manual = AL_Count_, AL_Total };
Value ExternalIntfRetVal; protected:
unsigned NumAdvancesSinceCollection;
ASStringHash<Value>* pInvokeAliases; public:
struct ActionEntry : public NewOverrideBase<StatMV_ActionScript_Mem> { }; protected:
struct ActionQueueEntry {
ActionEntry* pActionRoot;
ActionEntry* pInsertEntry;
ActionEntry* pLastEntry; };
struct ActionQueueType {
ActionQueueEntry Entries[AL_Total]; int ModId;
ActionEntry* pFreeEntry;
unsigned FreeEntriesCount; MemoryHeap* pHeap; };
ActionQueueType ActionQueue;
EventChains mEventChains; public:
void AddToEventChain(EventId::IdCode evtId, DisplayObject* obj) {
mEventChains.AddToChain(evtId, obj); } };
GFx::MovieImpl* ASVM::GetMovieImpl() const {
return pMovieRoot->GetMovieImpl(); } }}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl_events {
void EventDispatcher::addEventListener(const Value& result, const ASString& type, const Value& listener, bool useCapture, SInt32 priority, bool useWeakReference)
{
(result);(type);(listener);(useCapture); (priority);(useWeakReference); if (!pImpl)
pImpl = new(GetVM().GetMemoryHeap()) EventDispatcherImpl;
ASStringHash<ListenersArray*>& listeners = (useCapture) ? pImpl->CaptureListeners : pImpl->Listeners;
ListenersArray** pplistenersArr = listeners.Get(ASString(type));
ListenersArray* plistenersArr;
if (!pplistenersArr) {
plistenersArr = new(GetVM().GetMemoryHeap()) ListenersArray;
listeners.Add(ASString(type), plistenersArr); } else
plistenersArr = *pplistenersArr;
bool installed = false; UPInt i = 0;
for (UPInt n = plistenersArr->GetSize(); i < n; ++i) {
const Value& func = (*plistenersArr)[i].mFunction;
if (func.IsValidWeakRef()) {
if (StrictEqual(func, listener)) { installed = true; break; } }
if (priority > (int)(*plistenersArr)[i].Priority) break; } if (!installed) {
for (UPInt j = i, n = plistenersArr->GetSize(); j < n; ++j) {
const Value& func = (*plistenersArr)[j].mFunction;
if (func.IsValidWeakRef()) {
if (StrictEqual(func, listener)) { installed = true; break; } } } } if (!installed) {
ASVM& vm = static_cast<ASVM&>(GetVM());
const StringManager& sm = GetVM().GetStringManager();
ASString evtType(type);
EventId::IdCode evtId = EventId::Event_End;
if (evtType == sm.GetBuiltin(AS3Builtin_enterFrame)) {
evtId = EventId::Event_EnterFrame;
vm.GetMovieImpl()->InvalidateOptAdvanceList();
pImpl->Flags |= EventDispatcherImpl::Flag_EnterFrame; }
else if (evtType == sm.GetBuiltin(AS3Builtin_frameConstructed)) {
evtId = EventId::Event_FrameConstructed;
pImpl->Flags |= EventDispatcherImpl::Flag_FrameConstructed; }
else if (evtType == sm.GetBuiltin(AS3Builtin_exitFrame)) {
evtId = EventId::Event_ExitFrame;
pImpl->Flags |= EventDispatcherImpl::Flag_ExitFrame; }
else if (evtType == sm.GetBuiltin(AS3Builtin_activate)) {
evtId = EventId::Event_Activate;
pImpl->Flags |= EventDispatcherImpl::Flag_Activate; }
else if (evtType == sm.GetBuiltin(AS3Builtin_deactivate)) {
evtId = EventId::Event_Deactivate;
pImpl->Flags |= EventDispatcherImpl::Flag_Deactivate; }
else if (evtType == sm.GetBuiltin(AS3Builtin_render)) {
evtId = EventId::Event_Render;
pImpl->Flags |= EventDispatcherImpl::Flag_Render; }
else if (evtType == sm.GetBuiltin(AS3Builtin_resize)) {
evtId = EventId::Event_Resize;
pImpl->Flags |= EventDispatcherImpl::Flag_Resize; }
if (evtId != EventId::Event_End) {
if (plistenersArr->GetSize() == 0) {
BuiltinTraitsType btt = GetTraitsType();
if (btt >= Traits_DisplayObject_Begin && btt <= Traits_DisplayObject_End && GetTraits().IsInstanceTraits()) {
fl_display::DisplayObject* dobj = static_cast<fl_display::DisplayObject*>(this);
vm.GetMovieRoot()->AddToEventChain(evtId, dobj->pDispObj); } } } else {
if (sm.GetBuiltin(AS3Builtin_mouseDown) == evtType ||
sm.GetBuiltin(AS3Builtin_mouseUp) == evtType ||
sm.GetBuiltin(AS3Builtin_click) == evtType ||
sm.GetBuiltin(AS3Builtin_doubleClick) == evtType ||
sm.GetBuiltin(AS3Builtin_mouseOver) == evtType ||
sm.GetBuiltin(AS3Builtin_mouseOut) == evtType ||
sm.GetBuiltin(AS3Builtin_rollOver) == evtType ||
sm.GetBuiltin(AS3Builtin_rollOut) == evtType) { if (useCapture) {
if (pImpl->CaptureButtonHandlersCnt < 255)
++pImpl->CaptureButtonHandlersCnt; } else {
if (pImpl->ButtonHandlersCnt < 255)
++pImpl->ButtonHandlersCnt; } } }
plistenersArr->InsertAt(i, Listener(priority, listener));
if (useWeakReference)
(*plistenersArr)[i].mFunction.MakeWeakRef(); } } }} }}}
}   // namespace f4m_142225860

// @f4 0x1422260e0
// Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent::clone   as3_obj_events_applifecycleevent.cpp:59
namespace f4m_1422260f0 {
// Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent::clone
// src: PDB 1.10.155


namespace Scaleform { namespace GFx { namespace AS3 {

// Reference-counted base of the engine's GC objects.  The count sits at
// offset 0x20 and the low 22 bits hold the number of owners; the flags in
// the upper bits are left alone by a release.
template <int Stat>
class RefCountBaseGC
{
public:
    RefCountBaseGC() : RefCount(0) {}

    void Release() const
    {
        if ((RefCount & 0x3FFFFF) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

protected:
    virtual ~RefCountBaseGC();

    void*    pHeap;
    void*    pAllocator;
    uint32_t StatId;
    uint32_t Flags;

    mutable uint32_t RefCount;
};

// Smart pointer that keeps an AS3 object alive.  A pointer with bit 0 set
// points at a static object and is not reference counted.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    ~SPtr()
    {
        if (pObject && (reinterpret_cast<uintptr_t>(pObject) & 1) == 0)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    SPtr<T>& SetPtr(T* p);

private:
    T* pObject;
};

}}}

namespace Scaleform { namespace GFx { namespace AS3 {

// The shared base of the ActionScript object instances.
class AS3Object : public RefCountBaseGC<328>
{
public:
    virtual ~AS3Object();
    virtual void GetClass() const = 0;
    virtual void GetBaseClass() const = 0;
    virtual bool IsInstanceOf(const AS3Object* rhs) const = 0;
    virtual void GetObjectType() const = 0;
    virtual void SetObjectType(unsigned int type) = 0;
    virtual void ToString() const = 0;
    virtual void ToNumber() const = 0;
    virtual void ToBoolean() const = 0;
    virtual void ToPrimitive() const = 0;
    virtual void GetProperty(unsigned int index) const = 0;
    virtual void SetProperty(unsigned int index) = 0;
    virtual void DeleteProperty(unsigned int index) = 0;
    virtual bool HasProperty(unsigned int index) const = 0;
    virtual void Call(unsigned int argc) = 0;
    virtual void Construct(unsigned int argc) = 0;
    virtual void GetSlot(unsigned int index) const = 0;
    virtual void SetSlot(unsigned int index) = 0;
    virtual void GetVtable() const = 0;
    virtual void Resolve(unsigned int index) const = 0;
    virtual void GetNamespace() const = 0;
    virtual void Coerce() const = 0;
};

}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

class Event : public AS3Object
{
public:
    virtual ~Event();

    // Returns a fresh event object of this event's runtime type.
    virtual SPtr<Event> CreateCopy() const;
};

class AppLifecycleEvent : public Event
{
public:
    void clone(SPtr<Event>& result) const;
};

}}}}}

void Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent::clone(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event>& result) const
{
    result.SetPtr(this->CreateCopy().GetPtr());
}
}   // namespace f4m_1422260f0

// @f4 0x142226130
// Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent::clone   as3_obj_events_errorevent.cpp:82
namespace f4m_142226140 {
// Scaleform GFx AS3 event clone.
// src: PDB 1.10.155 0x142226140


namespace Scaleform
{
namespace GFx
{
namespace AS3
{

namespace Instances
{
namespace fl_events
{
class Event;
}
}

// Base of every AS3 instance: reference count with a tag bit.
template <unsigned int Stat>
class RefCountBaseGC
{
public:
    virtual void Destroy();

    void AddRef() const;

    void Release() const
    {
        if ((reinterpret_cast<uintptr_t>(this) & 1) == 0)
        {
            if ((RefCount & 0x3FFFFF) != 0)
            {
                --RefCount;
                ReleaseInternal();
            }
        }
    }

private:
    void ReleaseInternal() const;

    void* pHeap;
    void* pGCNext;
    void* pGCInfo;
    mutable unsigned int RefCount;
};

// Smart pointer with a tagged pointer and an intrusive count.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    SPtr& operator=(const SPtr& src) { return SetPtr(src.pObject); }

    SPtr& SetPtr(T* p);

    T* GetPtr() const { return pObject; }

private:
    T* pObject;
};

namespace Instances
{
namespace fl_events
{

class Event : public RefCountBaseGC<328>
{
public:
    virtual void GetType();
    virtual void GetBubbles();
    virtual void GetCancelable();
    virtual void GetTarget();
    virtual void GetCurrentTarget();
    virtual void GetEventPhase();
    virtual void StopPropagation();
    virtual void StopImmediatePropagation();
    virtual void PreventDefault();
    virtual void IsDefaultPrevented();
    virtual void GetText();
    virtual void GetId();
    virtual void GetKeyCode();
    virtual void GetCharCode();
    virtual void GetKeyLocation();
    virtual void GetCtrlKey();
    virtual void GetShiftKey();
    virtual void GetAltKey();
    virtual void GetRelatedObject();
    virtual void GetDelta();
    virtual void GetLocalX();

    virtual SPtr<Event> Clone() const;
};

class ErrorEvent : public Event
{
public:
    SPtr<Event> clone() const;
};

SPtr<Event> ErrorEvent::clone() const
{
    SPtr<Event> result;
    result = this->Clone();
    return result;
}

} // namespace fl_events
} // namespace Instances

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142226140

// @f4 0x142226190
// Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent::clone   as3_obj_events_errorevent.cpp:57
namespace f4m_1422261a0 {
// src: PC_PDB_2019 0x1422261a0
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void AS3_RefCountBaseGC_ReleaseInternal(void *object) throw();
void AS3_SPtr_SetPtr(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			AS3_RefCountBaseGC_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

void fl_events_ErrorEvent_clone(EventOwner *self, SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	AS3_SPtr_SetPtr(result, made->pObject);
}
}   // namespace f4m_1422261a0

// @f4 0x1422261e0
// Scaleform::GFx::AS3::Instances::fl_events::Event::clone   as3_obj_events_event.cpp:115
namespace f4m_1422261f0 {
// src: PC_PDB_2019 0x1422261f0
namespace Scaleform { namespace GFx { namespace AS3 {

template <int Stat> class RefCountBaseGC
{
public:
    void AddRef() const
    {
        ++RefCount;
        RefCount &= 0x8FBFFFFF;
    }
    void Release() const
    {
        if ((RefCount & 0x3FFFFF) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
public:
    virtual void V0();
    char pad[0x18];
    mutable unsigned int RefCount; // 0x20
};

template <class T> class SPtr
{
public:
    SPtr() : pObject(0) {}
    ~SPtr()
    {
        if (pObject)
        {
            if ((unsigned __int64)pObject & 1)
                pObject = (T*)((unsigned __int64)pObject - 1);
            else
                pObject->Release();
        }
    }
    SPtr& operator=(const SPtr& other)
    {
        if (&other != this)
        {
            if (other.pObject)
                other.pObject->AddRef();
            if (pObject)
            {
                if ((unsigned __int64)pObject & 1)
                    pObject = (T*)((unsigned __int64)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = other.pObject;
        }
        return *this;
    }
    T* pObject;
};

namespace Instances { namespace fl_events {

class Event : public RefCountBaseGC<328>
{
public:
    virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21();
    virtual SPtr<Event> Clone() const; // slot 22 (+0xb0)
    void clone(SPtr<Event>& result);
};

void Event::clone(SPtr<Event>& result)
{
    SPtr<Event> e = Clone();
    result = e;
}

} }

} } }
}   // namespace f4m_1422261f0

// @f4 0x142226280
// Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::clone   as3_obj_events_focusevent.cpp:158
namespace f4m_142226290 {
// src: PC_PDB_2019 0x142226290
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void AS3_RefCountBaseGC_ReleaseInternal(void *object) throw();
void AS3_SPtr_SetPtr(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			AS3_RefCountBaseGC_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *fl_events_FocusEvent_clone(EventOwner *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	AS3_SPtr_SetPtr(result, made->pObject);
	return result;
}
}   // namespace f4m_142226290

// @f4 0x1422262e0
// Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::clone   as3_obj_events_focusevent.cpp:124
namespace f4m_1422262f0 {
// src: PC_PDB_2019 0x1422262f0
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void AS3_RefCountBaseGC_ReleaseInternal(void *object) throw();
void AS3_SPtr_SetPtr(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			AS3_RefCountBaseGC_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

void fl_events_FocusEvent_clone_2(EventOwner *self, SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	AS3_SPtr_SetPtr(result, made->pObject);
}
}   // namespace f4m_1422262f0

// @f4 0x142226410
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::clone   as3_obj_events_gestureevent.cpp:282
namespace f4m_142226420 {
// src: PC_PDB_2019 0x142226420
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void AS3_RefCountBaseGC_ReleaseInternal(void *object) throw();
void AS3_SPtr_SetPtr(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			AS3_RefCountBaseGC_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *fl_events_GestureEvent_clone(EventOwner *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	AS3_SPtr_SetPtr(result, made->pObject);
	return result;
}
}   // namespace f4m_142226420

// @f4 0x142226470
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::clone   as3_obj_events_gestureevent.cpp:239
namespace f4m_142226480 {
// src: PC_PDB_2019 0x142226480
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void AS3_RefCountBaseGC_ReleaseInternal(void *object) throw();
void AS3_SPtr_SetPtr(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			AS3_RefCountBaseGC_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

void fl_events_GestureEvent_clone_2(EventOwner *self, SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	AS3_SPtr_SetPtr(result, made->pObject);
}
}   // namespace f4m_142226480

// @f4 0x1422264e0
// Scaleform::GFx::AS3::Instances::fl_events::IOErrorEvent::clone   as3_obj_events_ioerrorevent.cpp:92
namespace f4m_1422264f0 {
// src: PC_PDB_2019 0x1422264f0
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void AS3_RefCountBaseGC_ReleaseInternal(void *object) throw();
void AS3_SPtr_SetPtr(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			AS3_RefCountBaseGC_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *fl_events_IOErrorEvent_clone(EventOwner *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	AS3_SPtr_SetPtr(result, made->pObject);
	return result;
}
}   // namespace f4m_1422264f0

// @f4 0x142226540
// Scaleform::GFx::AS3::Instances::fl_events::IOErrorEvent::clone   as3_obj_events_ioerrorevent.cpp:68
namespace f4m_142226550 {
// src: PC_PDB_2019 0x142226550
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void AS3_RefCountBaseGC_ReleaseInternal(void *object) throw();
void AS3_SPtr_SetPtr(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			AS3_RefCountBaseGC_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

void fl_events_IOErrorEvent_clone_2(EventOwner *self, SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	AS3_SPtr_SetPtr(result, made->pObject);
}
}   // namespace f4m_142226550

// @f4 0x142226590
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::clone   as3_obj_events_keyboardevent.cpp:235
namespace f4m_1422265a0 {
// src: PC_PDB_2019 0x1422265a0
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void AS3_RefCountBaseGC_ReleaseInternal(void *object) throw();
void AS3_SPtr_SetPtr(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			AS3_RefCountBaseGC_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *fl_events_KeyboardEvent_clone(EventOwner *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	AS3_SPtr_SetPtr(result, made->pObject);
	return result;
}
}   // namespace f4m_1422265a0

// @f4 0x1422265f0
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::clone   as3_obj_events_keyboardevent.cpp:196
namespace f4m_142226600 {
// src: PC_PDB_2019 0x142226600
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void AS3_RefCountBaseGC_ReleaseInternal(void *object) throw();
void AS3_SPtr_SetPtr(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			AS3_RefCountBaseGC_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

void fl_events_KeyboardEvent_clone_2(EventOwner *self, SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	AS3_SPtr_SetPtr(result, made->pObject);
}
}   // namespace f4m_142226600

// @f4 0x142226640
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::clone   as3_obj_events_mouseevent.cpp:344
namespace f4m_142226650 {
// src: PC_PDB_2019 0x142226650
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void AS3_RefCountBaseGC_ReleaseInternal(void *object) throw();
void AS3_SPtr_SetPtr(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			AS3_RefCountBaseGC_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *fl_events_MouseEvent_clone(EventOwner *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	AS3_SPtr_SetPtr(result, made->pObject);
	return result;
}
}   // namespace f4m_142226650

// @f4 0x1422266a0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::clone   as3_obj_events_mouseevent.cpp:295
namespace f4m_1422266b0 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void VUnk018();
    virtual void VUnk019();
    virtual void VUnk020();
    virtual void VUnk021();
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
        if (pObject && (reinterpret_cast<uintptr_t>(pObject) & 1) == 0)
            pObject->Release();
    }
    template <class U> SPtr(const SPtr<U>& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    SPtr& operator=(const SPtr& o) { return SetPtr(o.pObject); }
    SPtr& SetPtr(T* p);
    T* GetPtr() const { return pObject; }
    T* pObject;
};
namespace Instances { namespace fl_events {
class Event : public Object {
public:
    virtual SPtr<Event> Clone() const;   // b0
};
class MouseEvent : public Event {
public:
    void clone(SPtr<Event>& result);
};
}}
}}}

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_events;

// src: PC_PDB_2019 0x1422266b0
void MouseEvent::clone(SPtr<Event>& result) {
    result = Clone();
}
}   // namespace f4m_1422266b0

// @f4 0x1422266f0
// Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent::clone   as3_obj_events_netstatusevent.cpp:105
namespace f4m_142226700 {
// src: PC_PDB_2019 0x142226700
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void AS3_RefCountBaseGC_ReleaseInternal(void *object) throw();
void AS3_SPtr_SetPtr(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			AS3_RefCountBaseGC_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *fl_events_NetStatusEvent_clone(EventOwner *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	AS3_SPtr_SetPtr(result, made->pObject);
	return result;
}
}   // namespace f4m_142226700

// @f4 0x142226750
// Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent::clone   as3_obj_events_netstatusevent.cpp:80
namespace f4m_142226760 {
// src: PC_PDB_2019 0x142226760
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void AS3_RefCountBaseGC_ReleaseInternal(void *object) throw();
void AS3_SPtr_SetPtr(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			AS3_RefCountBaseGC_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

void fl_events_NetStatusEvent_clone_2(EventOwner *self, SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	AS3_SPtr_SetPtr(result, made->pObject);
}
}   // namespace f4m_142226760

// @f4 0x1422267a0
// Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent::clone   as3_obj_events_pressandtapgestureevent.cpp:148
namespace f4m_1422267b0 {
// src: PC_PDB_2019 0x1422267b0
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void AS3_RefCountBaseGC_ReleaseInternal(void *object) throw();
void AS3_SPtr_SetPtr(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			AS3_RefCountBaseGC_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *fl_events_PressAndTapGestureEvent_clone(EventOwner *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	AS3_SPtr_SetPtr(result, made->pObject);
	return result;
}
}   // namespace f4m_1422267b0

// @f4 0x142226800
// Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent::clone   as3_obj_events_pressandtapgestureevent.cpp:111
namespace f4m_142226810 {
// src: PC_PDB_2019 0x142226810
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void AS3_RefCountBaseGC_ReleaseInternal(void *object) throw();
void AS3_SPtr_SetPtr(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			AS3_RefCountBaseGC_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

void fl_events_PressAndTapGestureEvent_clone_2(EventOwner *self, SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	AS3_SPtr_SetPtr(result, made->pObject);
}
}   // namespace f4m_142226810

// @f4 0x142226850
// Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent::clone   as3_obj_events_progressevent.cpp:113
namespace f4m_142226860 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void VUnk018();
    virtual void VUnk019();
    virtual void VUnk020();
    virtual void VUnk021();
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
        if (pObject && (reinterpret_cast<uintptr_t>(pObject) & 1) == 0)
            pObject->Release();
    }
    template <class U> SPtr(const SPtr<U>& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    SPtr& operator=(const SPtr& o) { return SetPtr(o.pObject); }
    SPtr& SetPtr(T* p);
    T* GetPtr() const { return pObject; }
    T* pObject;
};
namespace Instances { namespace fl_events {
class Event : public Object {
public:
    virtual SPtr<Event> Clone() const;   // b0
};
class ProgressEvent : public Event {
public:
    SPtr<Event> clone();
};
}}
}}}

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_events;

// src: PC_PDB_2019 0x142226860
SPtr<Event> ProgressEvent::clone() {
    SPtr<Event> r;
    r = Clone();
    return r;
}
}   // namespace f4m_142226860

// @f4 0x1422268b0
// Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent::clone   as3_obj_events_progressevent.cpp:86
namespace f4m_1422268c0 {
// src: PC_PDB_2019 0x1422268c0
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void AS3_RefCountBaseGC_ReleaseInternal(void *object) throw();
void AS3_SPtr_SetPtr(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			AS3_RefCountBaseGC_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

void fl_events_ProgressEvent_clone(EventOwner *self, SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	AS3_SPtr_SetPtr(result, made->pObject);
}
}   // namespace f4m_1422268c0

// @f4 0x142226900
// Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent::clone   as3_obj_events_stageorientationevent.cpp:96
namespace f4m_142226910 {
// src: PC_PDB_2019 0x142226910
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void AS3_RefCountBaseGC_ReleaseInternal(void *object) throw();
void AS3_SPtr_SetPtr(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			AS3_RefCountBaseGC_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *fl_events_StageOrientationEvent_clone(EventOwner *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	AS3_SPtr_SetPtr(result, made->pObject);
	return result;
}
}   // namespace f4m_142226910

// @f4 0x142226960
// Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent::clone   as3_obj_events_stageorientationevent.cpp:69
namespace f4m_142226970 {
// src: PC_PDB_2019 0x142226970
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void AS3_RefCountBaseGC_ReleaseInternal(void *object) throw();
void AS3_SPtr_SetPtr(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			AS3_RefCountBaseGC_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

void fl_events_StageOrientationEvent_clone_2(EventOwner *self, SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	AS3_SPtr_SetPtr(result, made->pObject);
}
}   // namespace f4m_142226970

// @f4 0x1422269b0
// Scaleform::GFx::AS3::Instances::fl_events::StatusEvent::clone   as3_obj_events_statusevent.cpp:115
namespace f4m_1422269c0 {
// src: PC_PDB_2019 0x1422269c0
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void AS3_RefCountBaseGC_ReleaseInternal(void *object) throw();
void AS3_SPtr_SetPtr(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			AS3_RefCountBaseGC_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *fl_events_StatusEvent_clone(EventOwner *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	AS3_SPtr_SetPtr(result, made->pObject);
	return result;
}
}   // namespace f4m_1422269c0

// @f4 0x142226a60
// Scaleform::GFx::AS3::Instances::fl_events::TextEvent::clone   as3_obj_events_textevent.cpp:94
namespace f4m_142226a70 {
// src: PC_PDB_2019 0x142226a70
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void AS3_RefCountBaseGC_ReleaseInternal(void *object) throw();
void AS3_SPtr_SetPtr(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			AS3_RefCountBaseGC_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

SPtrStub *fl_events_TextEvent_clone(EventOwner *self, SPtrStub *result)
{
	result->pObject = 0;
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	AS3_SPtr_SetPtr(result, made->pObject);
	return result;
}
}   // namespace f4m_142226a70

// @f4 0x142226ac0
// Scaleform::GFx::AS3::Instances::fl_events::TextEvent::clone   as3_obj_events_textevent.cpp:68
namespace f4m_142226ad0 {
// src: PC_PDB_2019 0x142226ad0
// Scaleform AS3 event clone: ask the event (virtual call, slot 0xb0) to produce a new event into a temporary
// smart pointer, hand that object to the caller's SPtr, then release the temporary (inline reference-count
// decrement, then the garbage-collected base's ReleaseInternal).
void AS3_RefCountBaseGC_ReleaseInternal(void *object) throw();
void AS3_SPtr_SetPtr(void *sptr, void *object) throw();

struct EventStub {
	char pad[0x20];
	unsigned int refCount;

	void Release()
	{
		if (refCount & 0x3fffff) {
			refCount--;
			AS3_RefCountBaseGC_ReleaseInternal(this);
		}
	}
};

struct SPtrStub {
	EventStub *pObject;
};

struct TempSPtr {
	EventStub *pObject;

	TempSPtr() {}
	~TempSPtr()
	{
		if (pObject && !(reinterpret_cast<unsigned long long>(pObject) & 1)) {
			pObject->Release();
		}
	}
};

class EventOwner {
public:
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Slot8();
	virtual void Slot9();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual void Slot20();
	virtual void Slot21();
	virtual SPtrStub *MakeEvent(TempSPtr *out) throw();
};

void fl_events_TextEvent_clone_2(EventOwner *self, SPtrStub *result)
{
	TempSPtr temp;
	SPtrStub *made = self->MakeEvent(&temp);
	AS3_SPtr_SetPtr(result, made->pObject);
}
}   // namespace f4m_142226ad0

// @f4 0x142226f20
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::dispatchEvent   as3_obj_events_eventdispatcher.cpp:233
namespace f4m_142226f30 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Events/AS3_Obj_Events_EventDispatcher.cpp:232 (EventDispatcher::dispatchEvent);
//      Src/GFx/AS3/AS3_Value.h, AS3_GC.h, Abc/AS3_Abc_Type.h (SPtr), AS3_Object.h (Multiname), AS3_Traits.h, AS3_VM.h,
//      Src/GFx/GFx_ASString.h, Obj/Events/AS3_Obj_Events_Event.h
// src: PC_PDB_2019 0x142226f30
namespace Scaleform {
typedef unsigned long    UInt32;
typedef unsigned __int64 UPInt;
typedef __int64          SPInt;

template <class T>
class Pickable
{
    T* pV;
public:
    T* GetPtr() const { return pV; }
};

extern "C" UPInt strlen(const char* str);
inline UPInt SFstrlen(const char* str) { return strlen(str); }

namespace GFx {

class ASStringManager;
struct ASStringNode
{
    const char*      pData;
    ASStringManager* pManager;
    ASStringNode*    pNextAlloc;
    int              RefCount;
    UInt32           HashFlags;
    UInt32           Size;
    void AddRef()  { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    void ReleaseNode();
};

class ASString
{
public:
    ASStringNode* pNode;
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
};

class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
    ASString CreateConstString(const char* pstr)
    {
        return ASString(CreateConstStringNode(pstr, SFstrlen(pstr), 0));
    }
};

class DisplayObject;

namespace AS3 {

class VM;
class Traits;
class Object;
namespace ClassTraits { class Traits; }
namespace Instances { namespace fl { class Namespace; } }

// Memory stat id of the AS3 heap objects (StatMV_ActionScript_Mem; 0x148 in the game's decorated names)
enum { StatMV_ActionScript_Mem = 0x148 };

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_GC.h:66
template <int Stat = StatMV_ActionScript_Mem>
class RefCountBaseGC
{
    template <typename T> friend class SPtr;
    enum
    {
        Flag_ToBeFinalized = 0x0400000,
        Mask_RefCount      = 0x03FFFFF,
        Mask_State         = 0x7,
        Shift_State        = 28,
        State_InUse        = 0
    };
public:
    virtual ~RefCountBaseGC() {}
private:
    UPInt          pRCCRaw;
    const void*    pNext;
    const void*    pPrev;
    mutable UInt32 RefCount;

    void SetState(UInt32 c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) | ((c & Mask_State) << Shift_State);
    }
    void AddRef() const
    {
        ++RefCount;
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
    void ReleaseInternal() const;
    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Abc/AS3_Abc_Type.h:134
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;

    SPtr(ObjType* v = 0) : pObject(v) { AddRef(); }
    ~SPtr() { Release(); }

    SelfType& operator =(const SelfType& other) { return Set(other); }
    SelfType& operator =(ObjType* p) { return SetPtr(p); }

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
    SelfType& Set(const SelfType& other)
    {
        if (&other != this)
        {
            other.AddRef();
            Release();

            pObject = other.pObject;
        }

        return *this;
    }

    ObjType* operator->() const { return pObject; }
    ObjType& operator*() const  { return *pObject; }
    operator ObjType*() const   { return pObject; }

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
            if ((UPInt)pObject & 1)
                pObject = (ObjType*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }

    mutable ObjType* pObject;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Value.h:250
class Value
{
public:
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
        kVTableIndClosure
    };
    enum { kindMask = 0x1F, weakRefMask = 0x200 };

    Value() : Flags(kUndefined) {}
    Value(const ASString& v);
    ~Value() { Release(); }

    KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
    bool IsWeakRef() const   { return (Flags & weakRefMask) != 0; }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    Object* GetObject() const { return value.VObj; }

private:
    void ReleaseInternal();
    void ReleaseWeakRef();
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

    class WeakProxy;
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        WeakProxy* pWeakProxy;
    };
    struct VU
    {
        Object* VObj;
        void*   VSecond;
    };

    UInt32 Flags;
    Extra  Bonus;
    VU     value;
};

// Q14: Value::Value(Object*) is called by address; the kit binds no name for 0x142065d50.
Value AS3_Value_ctor(Object* v);

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Object.h:97
class Multiname
{
public:
    Multiname(Instances::fl::Namespace& ns, const Value& name);
private:
    UInt32                   Kind;
    SPtr<RefCountBaseGC<> >  Obj;
    Value                    Name;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Object.h (CheckResult)
class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
private:
    bool Result;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Traits.h:401
class Traits
{
public:
    enum { IsAbcObjectMask = 0x10, IsClassMask = 0x20 };
    UPInt  Unknown00[14];   // +0x00 (fields this function does not use)
    SPInt  Flags;           // +0x70
    int    TraitsType;      // +0x78
    VM*    pVM;             // +0x80

    bool IsInstanceTraits() const { return (Flags & IsClassMask) == 0; }
    bool IsAbcObject() const      { return (Flags & IsAbcObjectMask) != 0; }
    bool IsUserDefined() const    { return IsAbcObject(); }
    int  GetTraitsType() const    { return TraitsType; }
    VM&  GetVM() const            { return *pVM; }
};

enum BuiltinTraitsType
{
    Traits_DisplayObject_Begin = 0x11,
    Traits_DisplayObject_End   = 0x1d
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Object.h
class Object : public RefCountBaseGC<>
{
public:
    virtual void        VirtualSlot01();
    virtual void        VirtualSlot02();
    virtual void        VirtualSlot03();
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);

    Traits& GetTraits() const    { return *pTraits; }
    VM&     GetVM() const        { return pTraits->GetVM(); }
    int     GetTraitsType() const { return GetTraits().GetTraitsType(); }

    SPtr<Traits> pTraits;       // +0x28
    UPInt        Unknown30[2];  // +0x30 (fields this function does not use)
};

namespace ClassTraits {
class Traits : public AS3::Traits
{
};
}

class Class : public Object
{
public:
    ClassTraits::Traits& GetClassTraits() const { return static_cast<ClassTraits::Traits&>(GetTraits()); }
};

class StringManager
{
public:
    UPInt            Unknown00[65];    // +0x000 builtin strings (unused here)
    ASStringManager* pStringManager;   // +0x208
    ASString CreateConstString(const char* pstr) const { return pStringManager->CreateConstString(pstr); }
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_VM.h
class VM
{
public:
    enum ErrorID
    {
        eConvertNullToObjectError = 1009,
        eNullPointerError         = 2007
    };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
    private:
        ErrorID  ID;
        ASString Message;
    };

    // The kit binds the game's VM::ThrowTypeError as ThrowUninitializedError (shifted map names).
    void ThrowUninitializedError(const Error& e);
    void ExecuteUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        ExecuteInternalUnsafe(func, _this, result, argc, argv);
    }
    bool IsOfType(const Value& v, const ClassTraits::Traits& ctr) const;

    StringManager& GetStringManager() const { return *StringManagerRef; }
    bool IsException() const { return HandleException; }
    Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }

private:
    void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc,
                               const Value* argv, bool discard_result = false);
public:
    UPInt                               Unknown00[2];
    StringManager*                      StringManagerRef;   // +0x10
    UPInt                               Unknown18[18];
    bool                                HandleException;    // +0xa8
    UPInt                               UnknownB0[31];
    SPtr<Instances::fl::Namespace>      PublicNamespace;    // +0x1a8
};

class ASVM : public VM
{
public:
    UPInt       Unknown1B0[43];
    SPtr<Class> EventClass;     // +0x308
};

namespace Instances {
namespace fl {
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/AS3_Obj_Object.h
class Object : public AS3::Object
{
};
}

namespace fl_events {

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Events/AS3_Obj_Events_Event.h:66
class Event : public Instances::fl::Object
{
public:
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual SPtr<Event> Clone() const;

    bool IsDefaultPrevented() const { return DefaultPrevented; }
    bool NeedsCloning() const;

    ASString      Type;
    SPtr<Object>  CurrentTarget;
    SPtr<Object>  Target;
    unsigned      Phase;
    bool          Bubbles             :1;
    bool          Cancelable          :1;
    bool          DefaultPrevented    :1;
    bool          PropagationStopped  :1;
    bool          ImmPropagationStopped :1;
    bool          WasDispatched       :1;
};

}}

namespace Instances {
namespace fl_display { class DisplayObject; }
namespace fl_events {

class EventDispatcher : public Instances::fl::Object
{
public:
    void dispatchEvent(bool& result, Event* event);
protected:
    void DoDispatchEvent(Event* evt, GFx::DisplayObject* dispObj);
    UPInt Unknown40[3];   // +0x40 VMRef, pImpl (unused here)
};

}

namespace fl_display {
class DisplayObject : public fl_events::EventDispatcher
{
public:
    UPInt               Unknown58;  // +0x58 (field this function does not use)
    GFx::DisplayObject* pDispObj;   // +0x60
};
}

namespace fl_events {

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Events/AS3_Obj_Events_EventDispatcher.cpp:232
void EventDispatcher::dispatchEvent(bool& result, Instances::fl_events::Event* event)
{
    if (!event)
    {
        GetVM().ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, GetVM()));
        return;
    }

    SPtr<Instances::fl_events::Event> newEvent;

    if (event->NeedsCloning())
    {
        if (event->GetTraits().IsUserDefined())
        {
            Value _this = AS3_Value_ctor(event);
            Value result;
            Value cloneMethod;
            Multiname cloneMethodName(GetVM().GetPublicNamespace(), GetVM().GetStringManager().CreateConstString("clone"));
            if (event->GetProperty(cloneMethodName, cloneMethod))
            {
                GetVM().ExecuteUnsafe(cloneMethod, _this, result, 0, 0);
                if (GetVM().IsException())
                    return;
                ASVM& vm = static_cast<ASVM&>(GetVM());
                if (result.IsObject() && GetVM().IsOfType(result, vm.EventClass->GetClassTraits()))
                {
                    newEvent = static_cast<Instances::fl_events::Event*>(result.GetObject());
                }
            }
        }
        else
        {
            newEvent = event->Clone();
        }
    }
    else
        newEvent = event;
    if (!newEvent)
    {
        Value v(GetVM().GetStringManager().CreateConstString("event"));
        GetVM().ThrowUninitializedError(VM::Error(VM::eNullPointerError, GetVM()));
        return;
    }
    newEvent->Target = this;
    int tt = GetTraitsType();
    if (tt >= Traits_DisplayObject_Begin && tt <= Traits_DisplayObject_End && GetTraits().IsInstanceTraits())
    {
        Instances::fl_display::DisplayObject* dobj = static_cast<Instances::fl_display::DisplayObject*>(this);
        DoDispatchEvent(newEvent, dobj->pDispObj);
    }
    else
        DoDispatchEvent(newEvent, 0);

    result = !newEvent->IsDefaultPrevented();
}

}}
}}}
}   // namespace f4m_142226f30

// @f4 0x1422278b0
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::hasEventListener   as3_obj_events_eventdispatcher.cpp:302
namespace f4m_1422278c0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    template <class C, class HashF>
    class HashsetNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }

        SPInt NextInChain;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Entry>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

        template <class K>
        SPInt findIndexCore(const K& key, UPInt hashValue) const
        {
            UPInt index = hashValue;
            const Entry* e = &E(index);
            if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
                return -1;
            while (1)
            {
                if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                    return index;
                index = e->NextInChain;
                if (index == (UPInt)-1)
                    break;
                e = &E(index);
            }
            return -1;
        }

        template <class K>
        SPInt findIndexAlt(const K& key) const
        {
            if (!pTable)
                return -1;
            UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class K>
        const C* GetAlt(const K& key) const
        {
            SPInt index = findIndexAlt(key);
            if (index >= 0)
                return &E(index).Value;
            return 0;
        }

        TableType* pTable;
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
            UPInt operator()(const HashNode& data) const { return HashF()(data.First); }
        };
        struct NodeAltHashF
        {
            template <class K>
            UPInt operator()(const K& data) const { return HashF()(data); }
        };

        template <class K>
        bool operator==(const K& key) const { return First == key; }

        C First;
        U Second;
    };

    template <class C, class U, class HashF>
    class HashLH
    {
    public:
        typedef HashNode<C, U, HashF> NodeType;
        typedef HashSetBase<NodeType, typename NodeType::NodeHashF, typename NodeType::NodeAltHashF, HashsetNodeEntry<NodeType, typename NodeType::NodeHashF> > ContainerType;

        const U* Get(const C& key) const
        {
            const NodeType* p = mHash.GetAlt(key);
            if (p)
                return &p->Second;
            return 0;
        }

        ContainerType mHash;
    };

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
            unsigned HashFlags;
        };

        class ASString
        {
        public:
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            bool operator==(const ASString& str) const { return pNode == str.pNode; }
            UPInt GetHash() const { return pNode->HashFlags; }

            ASStringNode* pNode;
        };

        struct ASStringHashFunctor
        {
            UPInt operator()(const ASString& str) const { return str.GetHash(); }
        };

        namespace AS3
        {
            class VM;
            class Traits;

            namespace Instances
            {
                namespace fl
                {
                    class Object
                    {
                    public:
                        virtual ~Object();

                        void* unk08[4];
                        Traits* pTraits;
                        void* unk30[2];
                    };
                }

                namespace fl_events
                {
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        template <class T>
                        class ArrayLH
                        {
                        public:
                            UPInt GetSize() const { return Size; }

                            T* Data;
                            UPInt Size;
                            UPInt Policy;
                        };

                        typedef ArrayLH<void*> ListenerArr;
                        typedef HashLH<ASString, ListenerArr*, ASStringHashFunctor> ListenersHash;

                        struct EventDispatcherImpl
                        {
                            ListenersHash CaptureListeners;
                            ListenersHash Listeners;
                        };

                        bool HasEventHandler(const ASString& type, bool useCapture) const
                        {
                            if (!pImpl)
                                return false;
                            const ListenersHash& hash = useCapture ? pImpl->CaptureListeners : pImpl->Listeners;
                            ListenerArr* const* parr = hash.Get(type);
                            return parr && *parr && (*parr)->GetSize() > 0;
                        }
                        void hasEventListener(bool& result, const ASString& type);

                        VM* VMRef;
                        EventDispatcherImpl* pImpl;
                    };

                    // src: PC_PDB_2019 0x1422278c0
                    void EventDispatcher::hasEventListener(bool& result, const ASString& type)
                    {
                        result = HasEventHandler(ASString(type), false);
                        if (!result)
                            result = HasEventHandler(ASString(type), true);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422278c0

// @f4 0x142227c60
// Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent::infoSet   as3_obj_events_netstatusevent.cpp:64
namespace f4m_142227c70 {
extern void AS3_Value_ReleaseInternal(void* self);
extern void AS3_Value_ReleaseWeakRef(void* self);
extern void GFx_ASStringNode_ReleaseNode(void* self);
namespace Scaleform { namespace GFx {
struct ASStringNode {
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
};
class ASStringManager {
public:
    ASStringNode* CreateStringNode(const char*);
};
class ASString {
    ASStringNode* pNode;
public:
    ASString(ASStringManager& manager, const char* name) : pNode(manager.CreateStringNode(name)) { ++pNode->RefCount; }
    ~ASString() { ASStringNode* node = pNode; if (!--node->RefCount) GFx_ASStringNode_ReleaseNode(node); }
};
namespace AS3 {
class CheckResult {
    bool Result;
public:
    CheckResult(bool b) : Result(b) {}
    operator bool() const { return Result; }
};
class Object;
extern void AS3_Value_ctor_2(void*, const ASString&);
class Value {
public:
    unsigned long Flags;
    void* Bonus;
    union { Object* object; void* words[2]; } value;
    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& name) { AS3_Value_ctor_2(this,name); }
    CheckResult Convert2String(ASString&) const;
    ~Value() {
        if (static_cast<int>(Flags & 31) > 9) {
            if (static_cast<unsigned char>(Flags >> 9) & 1) AS3_Value_ReleaseWeakRef(this);
            else AS3_Value_ReleaseInternal(this);
        }
    }
};
template<int Stat> class RefCountBaseGC {
    void* links[4];
    mutable unsigned RefCount;
    void ReleaseInternal() const;
public:
    void Release() const {
        if (RefCount & 0x3fffff) { --RefCount; ReleaseInternal(); }
    }
};
template<class T> struct SPtr {
    T* pObject;
    ~SPtr() {
        if (pObject) {
            uintptr_t addr = reinterpret_cast<uintptr_t>(pObject);
            if (addr & 1) pObject = reinterpret_cast<T*>(addr - 1);
            else pObject->Release();
        }
    }
};
namespace Instances { namespace fl { class Namespace; } }
class Multiname {
    unsigned Kind;
    SPtr<RefCountBaseGC<328> > Obj;
    Value Name;
public:
    Multiname(Instances::fl::Namespace&, const Value&);
};
class Object {
public:
    virtual ~Object();
    virtual void AddRef();
    virtual void Release();
    virtual void SetProperty();
    virtual CheckResult GetProperty(const Multiname&, Value&);
};
struct StringManager { void* builtins[65]; ASStringManager* pStringManager; };
struct VM {
    void* runtimeHeader[2];
    StringManager& strings;
    char vmState[400];
    Instances::fl::Namespace* publicNamespace;
};
struct Traits { char traitState[128]; VM* pVM; };
namespace Instances { namespace fl_events {
class NetStatusEvent {
    char objectState[40];
    Traits* pTraits;
    char eventState[48];
    ASString Code, Level;
public:
    void infoSet(const Value& result, const Value& value);
};
// src: PC_PDB_2019 0x142227c70
void NetStatusEvent::infoSet(const Value& result, const Value& value)
{
    Object* object = value.value.object;
    StringManager& strings = pTraits->pVM->strings;
    Multiname mnCode(*pTraits->pVM->publicNamespace, Value(ASString(*strings.pStringManager, "code")));
    Multiname mnLevel(*pTraits->pVM->publicNamespace, Value(ASString(*strings.pStringManager, "level")));
    Value prop;
    if (object->GetProperty(mnCode, prop)) prop.Convert2String(Code);
    if (object->GetProperty(mnLevel, prop)) prop.Convert2String(Level);
}
}}}}}
}   // namespace f4m_142227c70
