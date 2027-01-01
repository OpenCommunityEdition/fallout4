#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <cstring>

// @f4 0x1421ba740
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLStream::MakeClassTraits   as3_obj_net_urlstream.cpp:102
namespace f4m_1421ba750 {
// Memory heap: allocation is the eleventh virtual function.
struct Heap_1421ba750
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

struct Machine_1421ba750
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_1421ba750* heap;
};

// The unit's base traits and class types, as its other functions name them.
struct ClassTraits_1421babd0;
struct InstanceTraits_1421babd0;
struct Class_1421babd0;

struct ClassTraits_1421ba750;
struct InstanceTraits_1421ba750;

extern const char AS3_fl_net_URLStreamCI;
extern const char DAT_142ec9450;

void fl_events_EventDispatcher_ctor(ClassTraits_1421ba750* self, Machine_1421ba750* machine, const void* classInfo);
InstanceTraits_1421ba750* fl_events_EventDispatcher_ctor_2(InstanceTraits_1421ba750* self, Machine_1421ba750* machine, const void* classInfo);
void AS3_Class_ctor(Class_1421babd0*, ClassTraits_1421babd0*);
void ClassTraits_Traits_SetInstanceTraits(ClassTraits_1421babd0*, InstanceTraits_1421babd0*);

// Class traits of this class: the event dispatcher traits with its own vtable.
struct ClassTraits_1421ba750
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

    ClassTraits_1421ba750(Machine_1421ba750* machine)
    {
        fl_events_EventDispatcher_ctor(this, machine, &AS3_fl_net_URLStreamCI);
        vtable = &DAT_142ec9450;
    }

    static void* operator new(size_t size, Heap_1421ba750* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421ba750*) {}
};

// Instance traits: the event dispatcher's, used as they are.
struct InstanceTraits_1421ba750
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
};

// The class object: the base class, built by its out-of-line constructor.
struct Class_1421ba750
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

    Class_1421ba750(ClassTraits_1421ba750* classTraits) { AS3_Class_ctor((Class_1421babd0*)this, (ClassTraits_1421babd0*)classTraits); }

    static void* operator new(size_t size, Heap_1421ba750* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421ba750*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_1421ba750
{
    ClassTraits_1421ba750* pointer;

    explicit TraitsPointer_1421ba750(ClassTraits_1421ba750* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_1421ba750 fl_net_URLStream_MakeClassTraits(Machine_1421ba750* machine)
{
    Heap_1421ba750* heap = machine->heap;

    TraitsPointer_1421ba750 classTraits(new (heap) ClassTraits_1421ba750(machine));

    void* instanceMemory = heap->unk50(sizeof(InstanceTraits_1421ba750), 0);
    InstanceTraits_1421ba750* instanceTraits = instanceMemory ? fl_events_EventDispatcher_ctor_2((InstanceTraits_1421ba750*)instanceMemory, machine, &AS3_fl_net_URLStreamCI) : 0;
    ClassTraits_Traits_SetInstanceTraits((ClassTraits_1421babd0*)classTraits.pointer, (InstanceTraits_1421babd0*)instanceTraits);

    new (heap) Class_1421ba750(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_1421ba750

// @f4 0x1421babc0
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLVariables::MakeClassTraits   as3_obj_net_urlvariables.cpp:240
namespace f4m_1421babd0 {
// Memory heap: allocation is the eleventh virtual function.
struct Heap_1421babd0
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

struct Machine_1421babd0
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_1421babd0* heap;
};

struct ClassTraits_1421babd0;
struct InstanceTraits_1421babd0;
struct Class_1421babd0;

extern const char AS3_fl_net_URLVariablesCI;
extern const char DAT_142ec8c20;
extern const char DAT_142ec8ba0;

void fl_Object_ctor(ClassTraits_1421babd0* self, Machine_1421babd0* machine, const void* classInfo);
void fl_Object_ctor_2(InstanceTraits_1421babd0* self, Machine_1421babd0* machine, const void* classInfo);
void AS3_Class_ctor(Class_1421babd0* self, ClassTraits_1421babd0* classTraits);
void ClassTraits_Traits_SetInstanceTraits(ClassTraits_1421babd0* self, InstanceTraits_1421babd0* instanceTraits);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_1421babd0
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_1421babd0(Machine_1421babd0* machine)
    {
        fl_Object_ctor(this, machine, &AS3_fl_net_URLVariablesCI);
        vtable = &DAT_142ec8c20;
    }

    static void* operator new(size_t size, Heap_1421babd0* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421babd0*) {}
};

// Instance traits of this class.
struct InstanceTraits_1421babd0
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_1421babd0(Machine_1421babd0* machine)
    {
        fl_Object_ctor_2(this, machine, &AS3_fl_net_URLVariablesCI);
        vtable = &DAT_142ec8ba0;
    }

    static void* operator new(size_t size, Heap_1421babd0* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421babd0*) {}
};

// The class object itself, built by its out-of-line constructor.
struct Class_1421babd0
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_1421babd0(ClassTraits_1421babd0* classTraits) { AS3_Class_ctor(this, classTraits); }

    static void* operator new(size_t size, Heap_1421babd0* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421babd0*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_1421babd0
{
    ClassTraits_1421babd0* pointer;

    explicit TraitsPointer_1421babd0(ClassTraits_1421babd0* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_1421babd0 fl_net_URLVariables_MakeClassTraits(Machine_1421babd0* machine)
{
    Heap_1421babd0* heap = machine->heap;

    TraitsPointer_1421babd0 classTraits(new (heap) ClassTraits_1421babd0(machine));

    InstanceTraits_1421babd0* instanceTraits = new (heap) InstanceTraits_1421babd0(machine);
    ClassTraits_Traits_SetInstanceTraits(classTraits.pointer, instanceTraits);

    new (heap) Class_1421babd0(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_1421babd0

// @f4 0x1421bb1d0
// Scaleform::GFx::AS3::ThunkFunc5<Scaleform::GFx::AS3::Instances::fl_net::URLLoader,0,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool,long,bool   as3_marshalling.h:2710
namespace f4m_1421bb1e0 {
struct ASStringNode_1421bb1e0;
extern void GFx_ASStringNode_ReleaseNode(ASStringNode_1421bb1e0* node);
struct CheckResult_1421bb1e0 { bool result; };
struct Value_1421bb1e0;
struct VM_1421bb1e0;
struct ASString_1421bb1e0;
extern CheckResult_1421bb1e0* AS3_Value_Convert2Int32(const Value_1421bb1e0* val, CheckResult_1421bb1e0* cr, int32_t& out);
extern bool AS3_Value_Convert2Boolean(const Value_1421bb1e0* val);
extern CheckResult_1421bb1e0* AS3_Value_Convert2String(const Value_1421bb1e0* val, CheckResult_1421bb1e0* cr, ASString_1421bb1e0& out);
extern const Value_1421bb1e0& AS3_Value_GetUndefined();
extern void AS3_Value_AddRefWeakRef(const Value_1421bb1e0* v);
extern void AS3_Value_AddRefInternal(const Value_1421bb1e0* v);
extern void AS3_Value_ReleaseWeakRef(Value_1421bb1e0* val);
extern void AS3_Value_ReleaseInternal(Value_1421bb1e0* val);

struct ASStringManager_1421bb1e0;
struct ASStringNode_1421bb1e0 {
    uint64_t unk00;
    ASStringManager_1421bb1e0* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_1421bb1e0 {
    uint8_t unk00[0x40];
    ASStringNode_1421bb1e0 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_1421bb1e0 nullNode;
};

struct ASString_1421bb1e0 {
    ASStringNode_1421bb1e0* pNode;

    __forceinline ASString_1421bb1e0(ASStringNode_1421bb1e0* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    __forceinline ASString_1421bb1e0(ASStringNode_1421bb1e0* n, int) : pNode(n) {
        ++pNode->refCount;
    }
    __forceinline ASString_1421bb1e0(const ASString_1421bb1e0& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_1421bb1e0() {
        ASStringNode_1421bb1e0* n = pNode;
        if (--n->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_1421bb1e0* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_1421bb1e0* old = pNode;
        if (--old->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(old);
        }
        pNode = nn;
    }
};

struct VU_1421bb1e0 {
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
    __forceinline VU_1421bb1e0() {}
};

struct Value_1421bb1e0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1421bb1e0 value;
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline Value_1421bb1e0(const Value_1421bb1e0& o)
        : flags(o.flags), bonus(o.bonus), value(o.value) {
        if ((int)(o.flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                AS3_Value_AddRefWeakRef(&o);
            } else {
                AS3_Value_AddRefInternal(&o);
            }
        }
    }
    __forceinline ~Value_1421bb1e0() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                AS3_Value_ReleaseWeakRef(this);
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

struct StringMgrHolder_1421bb1e0 {
    uint8_t unk00[0x208];
    ASStringManager_1421bb1e0* stringMgr;
};
struct VM_1421bb1e0 {
    uint8_t unk00[0x10];
    StringMgrHolder_1421bb1e0* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};
struct DefArgs1_1421bb1e0 {
    ASString_1421bb1e0 d1;
    __forceinline DefArgs1_1421bb1e0(const ASString_1421bb1e0& p1) : d1(p1) {}
};
struct DefArgs2_1421bb1e0 : DefArgs1_1421bb1e0 {
    Value_1421bb1e0 d2;
    __forceinline DefArgs2_1421bb1e0(const ASString_1421bb1e0& p1, const Value_1421bb1e0& p2) : DefArgs1_1421bb1e0(p1), d2(p2) {}
};
struct DefArgs3_1421bb1e0 : DefArgs2_1421bb1e0 {
    bool d3;
    __forceinline DefArgs3_1421bb1e0(const ASString_1421bb1e0& p1, const Value_1421bb1e0& p2, bool p3) : DefArgs2_1421bb1e0(p1, p2), d3(p3) {}
};
struct DefArgs4_1421bb1e0 : DefArgs3_1421bb1e0 {
    int32_t d4;
    __forceinline DefArgs4_1421bb1e0(const ASString_1421bb1e0& p1, const Value_1421bb1e0& p2, bool p3, int32_t p4) : DefArgs3_1421bb1e0(p1, p2, p3), d4(p4) {}
};
struct DefArgs5_1421bb1e0 : DefArgs4_1421bb1e0 {
    bool d5;
    __forceinline DefArgs5_1421bb1e0(const ASString_1421bb1e0& p1, const Value_1421bb1e0& p2, bool p3, int32_t p4, bool p5) : DefArgs4_1421bb1e0(p1, p2, p3, p4), d5(p5) {}
};
typedef DefArgs5_1421bb1e0 DefArgs_1421bb1e0;

struct BaseA_1421bb1e0 { uint64_t a; };
struct BaseB_1421bb1e0 { uint64_t b; };
struct Target_1421bb1e0 : BaseA_1421bb1e0, BaseB_1421bb1e0 {};

typedef void (Target_1421bb1e0::*MethodPtr_1421bb1e0)(Value_1421bb1e0&, const ASString_1421bb1e0&, const Value_1421bb1e0&, bool, int32_t, bool);
extern MethodPtr_1421bb1e0 AS3_ThunkFunc5_Method;

struct UnboxBase_1421bb1e0 {
    VM_1421bb1e0* vm;
    Value_1421bb1e0* result;
    __forceinline UnboxBase_1421bb1e0(VM_1421bb1e0& v, Value_1421bb1e0& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1_1421bb1e0 : UnboxBase_1421bb1e0 {
    ASString_1421bb1e0 a1;

    __forceinline UnboxArgV1_1421bb1e0(VM_1421bb1e0& v, Value_1421bb1e0& res, uint32_t argc, const Value_1421bb1e0* argv, const DefArgs_1421bb1e0& defs)
        : UnboxBase_1421bb1e0(v, res), a1(defs.d1) {
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                a1.SetNull();
            } else {
                CheckResult_1421bb1e0 cr;
                AS3_Value_Convert2String(&argv[0], &cr, a1);
            }
        }
    }
};
struct UnboxArgV2_1421bb1e0 : UnboxArgV1_1421bb1e0 {
    const Value_1421bb1e0* a2;

    __forceinline UnboxArgV2_1421bb1e0(VM_1421bb1e0& v, Value_1421bb1e0& res, uint32_t argc, const Value_1421bb1e0* argv, const DefArgs_1421bb1e0& defs)
        : UnboxArgV1_1421bb1e0(v, res, argc, argv, defs), a2(argc > 1 ? &argv[1] : &defs.d2) {
    }
};
struct UnboxArgV3_1421bb1e0 : UnboxArgV2_1421bb1e0 {
    bool a3;

    __forceinline UnboxArgV3_1421bb1e0(VM_1421bb1e0& v, Value_1421bb1e0& res, uint32_t argc, const Value_1421bb1e0* argv, const DefArgs_1421bb1e0& defs)
        : UnboxArgV2_1421bb1e0(v, res, argc, argv, defs), a3(defs.d3) {
        if (!v.handleException && argc > 2) {
            a3 = AS3_Value_Convert2Boolean(&argv[2]);
        }
    }
};
struct UnboxArgV4_1421bb1e0 : UnboxArgV3_1421bb1e0 {
    int32_t a4;

    __forceinline UnboxArgV4_1421bb1e0(VM_1421bb1e0& v, Value_1421bb1e0& res, uint32_t argc, const Value_1421bb1e0* argv, const DefArgs_1421bb1e0& defs)
        : UnboxArgV3_1421bb1e0(v, res, argc, argv, defs), a4(defs.d4) {
        if (!v.handleException && argc > 3) {
            CheckResult_1421bb1e0 cr; AS3_Value_Convert2Int32(&argv[3], &cr, a4);
        }
    }
};
struct UnboxArgV5_1421bb1e0 : UnboxArgV4_1421bb1e0 {
    bool a5;

    __forceinline UnboxArgV5_1421bb1e0(VM_1421bb1e0& v, Value_1421bb1e0& res, uint32_t argc, const Value_1421bb1e0* argv, const DefArgs_1421bb1e0& defs)
        : UnboxArgV4_1421bb1e0(v, res, argc, argv, defs), a5(defs.d5) {
        if (!v.handleException && argc > 4) {
            a5 = AS3_Value_Convert2Boolean(&argv[4]);
        }
    }
};

struct ThunkInfo_1421bb1e0 {};

struct ThunkFunc5_1421bb1e0 {
    static void AS3_ThunkFunc5_Func(const ThunkInfo_1421bb1e0& ti, VM_1421bb1e0& vm, const Value_1421bb1e0& _this, Value_1421bb1e0& result, uint32_t argc, const Value_1421bb1e0* argv);
};

// src: PC_PDB_2019 0x1421bb1e0
void ThunkFunc5_1421bb1e0::AS3_ThunkFunc5_Func(const ThunkInfo_1421bb1e0& ti, VM_1421bb1e0& vm, const Value_1421bb1e0& _this, Value_1421bb1e0& result, uint32_t argc, const Value_1421bb1e0* argv) {
    Target_1421bb1e0* obj = (Target_1421bb1e0*)_this.value.vptr.p1;
    StringMgrHolder_1421bb1e0& sm = *vm.strHolder;
    DefArgs_1421bb1e0 defs(ASString_1421bb1e0(&sm.stringMgr->emptyNode, 0), Value_1421bb1e0(AS3_Value_GetUndefined()), false, 0, false);
    UnboxArgV5_1421bb1e0 args(vm, result, argc, argv, defs);
    if (!vm.handleException) {
        (obj->*AS3_ThunkFunc5_Method)(*args.result, args.a1, *args.a2, args.a3, args.a4, args.a5);
    }
}
}   // namespace f4m_1421bb1e0

// @f4 0x1421bc0d0
// Scaleform::GFx::AS3::ClassTraits::fl_net::XMLSocket::MakeClassTraits   as3_obj_net_xmlsocket.cpp:64
namespace f4m_1421bc0e0 {
struct ClassTraits_1421ba750;
struct InstanceTraits_1421ba750;
struct Machine_1421ba750;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_1421bc0e0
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

struct Machine_1421bc0e0
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_1421bc0e0* heap;
};

// The unit's base traits and class types, as its other functions name them.
struct ClassTraits_1421babd0;
struct InstanceTraits_1421babd0;
struct Class_1421babd0;

struct ClassTraits_1421bc0e0;
struct InstanceTraits_1421bc0e0;

extern const char AS3_fl_net_XMLSocketCI;
extern const char DAT_142ec94b0;
void fl_events_EventDispatcher_ctor(ClassTraits_1421ba750*, Machine_1421ba750*, const void*);
InstanceTraits_1421ba750* fl_events_EventDispatcher_ctor_2(InstanceTraits_1421ba750*, Machine_1421ba750*, const void*);
void AS3_Class_ctor(Class_1421babd0*, ClassTraits_1421babd0*);
void ClassTraits_Traits_SetInstanceTraits(ClassTraits_1421babd0*, InstanceTraits_1421babd0*);

// Class traits of this class: the event dispatcher traits with its own vtable.
struct ClassTraits_1421bc0e0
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

    ClassTraits_1421bc0e0(Machine_1421bc0e0* machine)
    {
        fl_events_EventDispatcher_ctor(reinterpret_cast<ClassTraits_1421ba750*>(this), reinterpret_cast<Machine_1421ba750*>(machine), &AS3_fl_net_XMLSocketCI);
        vtable = &DAT_142ec94b0;
    }

    static void* operator new(size_t size, Heap_1421bc0e0* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bc0e0*) {}
};

// Instance traits: the event dispatcher's, used as they are.
struct InstanceTraits_1421bc0e0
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
};

// The class object: the base class, built by its out-of-line constructor.
struct Class_1421bc0e0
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

    Class_1421bc0e0(ClassTraits_1421bc0e0* classTraits) { AS3_Class_ctor((Class_1421babd0*)this, (ClassTraits_1421babd0*)classTraits); }

    static void* operator new(size_t size, Heap_1421bc0e0* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bc0e0*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_1421bc0e0
{
    ClassTraits_1421bc0e0* pointer;

    explicit TraitsPointer_1421bc0e0(ClassTraits_1421bc0e0* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_1421bc0e0 fl_net_XMLSocket_MakeClassTraits(Machine_1421bc0e0* machine)
{
    Heap_1421bc0e0* heap = machine->heap;

    TraitsPointer_1421bc0e0 classTraits(new (heap) ClassTraits_1421bc0e0(machine));

    void* instanceMemory = heap->unk50(sizeof(InstanceTraits_1421bc0e0), 0);
    InstanceTraits_1421bc0e0* instanceTraits = instanceMemory ? reinterpret_cast<InstanceTraits_1421bc0e0*>(fl_events_EventDispatcher_ctor_2(reinterpret_cast<InstanceTraits_1421ba750*>((InstanceTraits_1421bc0e0*)instanceMemory), reinterpret_cast<Machine_1421ba750*>(machine), &AS3_fl_net_XMLSocketCI)) : 0;
    ClassTraits_Traits_SetInstanceTraits((ClassTraits_1421babd0*)classTraits.pointer, (InstanceTraits_1421babd0*)instanceTraits);

    new (heap) Class_1421bc0e0(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_1421bc0e0

// @f4 0x1421bc1b0
// Scaleform::GFx::AS3::ClassTraits::fl_net::NetConnection::MakeClassTraits   as3_obj_net_netconnection.cpp:273
namespace f4m_1421bc1c0 {
namespace Scaleform {

struct AllocInfo;

// The engine's memory heap interface (only the slots this function reaches are named).
class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, void* sysAlloc);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(size_t newLimit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t align, const AllocInfo* info);
};

// Holds a newly created object until something takes ownership of it.
template <class T>
class Pickable {
public:
    explicit Pickable(T* p) : pV(p) {}
    T* operator->() const { return pV; }

    T* pV;
};

namespace GFx {
namespace AS3 {

struct ClassInfo;
class StringManager;
class FlashUI;

class VM {
public:
    virtual ~VM();
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager* StringManagerRef;
    void* GC;
    FlashUI* UI;
    int InInitializer;
    MemoryHeap* MHeap;
};

// Objects allocated in the virtual machine's heap.
struct HeapObject {
    static void* operator new(size_t size, MemoryHeap* heap) { return heap->Alloc(size, static_cast<const AllocInfo*>(0)); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Common part of class and instance traits.
class Traits : public HeapObject {
public:
    void** vtable;
    uint8_t traitsData[0x70];
    int traitsType;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    Traits(VM& vm, const ClassInfo& ci);
    void SetInstanceTraits(Pickable<InstanceTraits::Traits> itr);
};
} // namespace ClassTraits

class Class : public HeapObject {
public:
    Class(ClassTraits::Traits& traits);

    void** vtable;
    uint8_t classData[0x48];
};

namespace ClassTraits {
namespace fl_events {
class EventDispatcher : public ClassTraits::Traits {
public:
    EventDispatcher(VM& vm, const ClassInfo& ci);
};
} // namespace fl_events
} // namespace ClassTraits

namespace InstanceTraits {
namespace fl_events {
class EventDispatcher : public InstanceTraits::Traits {
public:
    EventDispatcher(VM& vm, const ClassInfo& ci);
};
} // namespace fl_events
} // namespace InstanceTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern const Scaleform::GFx::AS3::ClassInfo AS3_fl_net_NetConnectionCI;
extern void* DAT_142ec77c0[];
extern void* DAT_142ec7740[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits {
namespace fl_net {
// The instance traits of NetConnection.
class NetConnection : public InstanceTraits::fl_events::EventDispatcher {
public:
    NetConnection(VM& vm, const ClassInfo& ci) : EventDispatcher(vm, ci)
    {
        vtable = DAT_142ec7740;
    }

    uint8_t instanceData[0x70];
};
} // namespace fl_net
} // namespace InstanceTraits

namespace Classes {
namespace fl_net {
// The class object of NetConnection.
class NetConnection : public Class {
public:
    NetConnection(ClassTraits::Traits& traits) : Class(traits) {}
};
} // namespace fl_net
} // namespace Classes

namespace ClassTraits {
namespace fl_net {
// The class traits of NetConnection.
class NetConnection : public ClassTraits::fl_events::EventDispatcher {
public:
    NetConnection(VM& vm, const ClassInfo& ci) : EventDispatcher(vm, ci)
    {
        vtable = DAT_142ec77c0;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint8_t classTraitsData[0x50];
};

// Creates the class traits, instance traits and class object of NetConnection.  src: PC_PDB_2019 0x1421bc1c0
Pickable<Traits> NetConnection::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) NetConnection(vm, AS3_fl_net_NetConnectionCI));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl_net::NetConnection(vm, AS3_fl_net_NetConnectionCI));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl_net::NetConnection(*ctr.pV);
    return ctr;
}
} // namespace fl_net
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421bc1c0

// @f4 0x1421bcb40
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,10,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_net::NetConnection *,Scaleform::GFx::ASStri   as3_marshalling.h:2653
namespace f4m_1421bcb50 {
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
            ASStringNode* CreateConstStringNode(const char* pstr, unsigned __int64 length, unsigned long stringFlags);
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
                ASString CreateConstString(const char* pstr) { return ASString(GetStringManager()->CreateConstStringNode(pstr, strlen(pstr), 0)); }
                ASStringManager* GetStringManager() const { return pStringManager; }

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
                namespace fl_net
                {
                    class NetConnection;
                }
            }
        }
    }
}

// NetConnection's type description
extern "C" const Scaleform::GFx::AS3::TypeInfo AS3_fl_net_NetConnectionTI;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            __forceinline void ReadArg(VM& vm, const Value& v, Instances::fl_net::NetConnection*& to)
            {
                Value r;
                Impl::CoerceInternal(vm, AS3_fl_net_NetConnectionTI, r, v);
                to = static_cast<Instances::fl_net::NetConnection*>(r.GetObject());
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

                namespace fl_net
                {
                    class NetConnection;

                    // stand-in for the second base
                    class SharedObjectBase2
                    {
                    public:
                        void* unk00;
                    };

                    class SharedObject : public fl_events::EventDispatcher, public SharedObjectBase2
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

// SharedObject's method 9 (bound by the thunk table)
extern "C" const Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_net::SharedObject, 9, const Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Instances::fl_net::NetConnection*, const Scaleform::GFx::ASString&>::TMethod AS3_ThunkFunc2_Method;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <>
            inline const ThunkFunc2<Instances::fl_net::SharedObject, 9, const Value, Instances::fl_net::NetConnection*, const ASString&>::TMethod& ThunkFunc2<Instances::fl_net::SharedObject, 9, const Value, Instances::fl_net::NetConnection*, const ASString&>::GetMethod()
            {
                return AS3_ThunkFunc2_Method;
            }

            // src: PC_PDB_2019 0x1421bcb50
            template <>
            void ThunkFunc2<Instances::fl_net::SharedObject, 9, const Value, Instances::fl_net::NetConnection*, const ASString&>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
            {
                Instances::fl_net::SharedObject* obj = static_cast<Instances::fl_net::SharedObject*>(_this.GetObject());
                DefArgs2<Instances::fl_net::NetConnection*, const ASString&> da(0, vm.GetStringManager().CreateConstString("null"));
                UnboxArgV2<const Value, Instances::fl_net::NetConnection*, const ASString&> args(vm, result, argc, argv, da);
                if (!vm.IsException())
                    (obj->*GetMethod())(args.Result, args._0, args._1);
            }
        }
    }
}
}   // namespace f4m_1421bcb50

// @f4 0x1421bcd40
// Scaleform::GFx::AS3::ClassTraits::fl_net::Socket::MakeClassTraits   as3_obj_net_socket.cpp:1234
namespace f4m_1421bcd50 {
struct ClassTraits_1421ba750;
struct ClassTraits_1421babd0;
struct Class_1421babd0;
struct InstanceTraits_1421ba750;
struct InstanceTraits_1421babd0;
struct Machine_1421ba750;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_1421bcd50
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

struct Machine_1421bcd50
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_1421bcd50* heap;
};

struct ClassTraits_1421bcd50;
struct InstanceTraits_1421bcd50;
struct Class_1421bcd50;

extern const char AS3_fl_net_SocketCI;
extern const char DAT_142ec87b0;
extern const char DAT_142ec8730;
void fl_events_EventDispatcher_ctor(ClassTraits_1421ba750*, Machine_1421ba750*, const void*);
InstanceTraits_1421ba750* fl_events_EventDispatcher_ctor_2(InstanceTraits_1421ba750*, Machine_1421ba750*, const void*);
void AS3_Class_ctor(Class_1421babd0*, ClassTraits_1421babd0*);
void ClassTraits_Traits_SetInstanceTraits(ClassTraits_1421babd0*, InstanceTraits_1421babd0*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_1421bcd50
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_1421bcd50(Machine_1421bcd50* machine)
    {
        fl_events_EventDispatcher_ctor(reinterpret_cast<ClassTraits_1421ba750*>(this), reinterpret_cast<Machine_1421ba750*>(machine), &AS3_fl_net_SocketCI);
        vtable = &DAT_142ec87b0;
    }

    static void* operator new(size_t size, Heap_1421bcd50* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bcd50*) {}
};

// Instance traits of this class.
struct InstanceTraits_1421bcd50
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_1421bcd50(Machine_1421bcd50* machine)
    {
        fl_events_EventDispatcher_ctor_2(reinterpret_cast<InstanceTraits_1421ba750*>(this), reinterpret_cast<Machine_1421ba750*>(machine), &AS3_fl_net_SocketCI);
        vtable = &DAT_142ec8730;
    }

    static void* operator new(size_t size, Heap_1421bcd50* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bcd50*) {}
};

// The class object itself, built by its out-of-line constructor.
struct Class_1421bcd50
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_1421bcd50(ClassTraits_1421bcd50* classTraits) { AS3_Class_ctor(reinterpret_cast<Class_1421babd0*>(this), reinterpret_cast<ClassTraits_1421babd0*>(classTraits)); }

    static void* operator new(size_t size, Heap_1421bcd50* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bcd50*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_1421bcd50
{
    ClassTraits_1421bcd50* pointer;

    explicit TraitsPointer_1421bcd50(ClassTraits_1421bcd50* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_1421bcd50 fl_net_Socket_MakeClassTraits(Machine_1421bcd50* machine)
{
    Heap_1421bcd50* heap = machine->heap;

    TraitsPointer_1421bcd50 classTraits(new (heap) ClassTraits_1421bcd50(machine));

    InstanceTraits_1421bcd50* instanceTraits = new (heap) InstanceTraits_1421bcd50(machine);
    ClassTraits_Traits_SetInstanceTraits(reinterpret_cast<ClassTraits_1421babd0*>(classTraits.pointer), reinterpret_cast<InstanceTraits_1421babd0*>(instanceTraits));

    new (heap) Class_1421bcd50(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_1421bcd50

// @f4 0x1421bd0b0
// Scaleform::GFx::AS3::ClassTraits::fl_net::FileReference::MakeClassTraits   as3_obj_net_filereference.cpp:87
namespace f4m_1421bd0c0 {
struct ClassTraits_1421ba750;
struct InstanceTraits_1421ba750;
struct Machine_1421ba750;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_1421bd0c0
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

struct Machine_1421bd0c0
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_1421bd0c0* heap;
};

// The unit's base traits and class types, as its other functions name them.
struct ClassTraits_1421babd0;
struct InstanceTraits_1421babd0;
struct Class_1421babd0;

struct ClassTraits_1421bd0c0;
struct InstanceTraits_1421bd0c0;

extern const char AS3_fl_net_FileReferenceCI;
extern const char DAT_142ec7340;
void fl_events_EventDispatcher_ctor(ClassTraits_1421ba750*, Machine_1421ba750*, const void*);
InstanceTraits_1421ba750* fl_events_EventDispatcher_ctor_2(InstanceTraits_1421ba750*, Machine_1421ba750*, const void*);
void AS3_Class_ctor(Class_1421babd0*, ClassTraits_1421babd0*);
void ClassTraits_Traits_SetInstanceTraits(ClassTraits_1421babd0*, InstanceTraits_1421babd0*);

// Class traits of this class: the event dispatcher traits with its own vtable.
struct ClassTraits_1421bd0c0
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

    ClassTraits_1421bd0c0(Machine_1421bd0c0* machine)
    {
        fl_events_EventDispatcher_ctor(reinterpret_cast<ClassTraits_1421ba750*>(this), reinterpret_cast<Machine_1421ba750*>(machine), &AS3_fl_net_FileReferenceCI);
        vtable = &DAT_142ec7340;
    }

    static void* operator new(size_t size, Heap_1421bd0c0* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bd0c0*) {}
};

// Instance traits: the event dispatcher's, used as they are.
struct InstanceTraits_1421bd0c0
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
};

// The class object: the base class, built by its out-of-line constructor.
struct Class_1421bd0c0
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

    Class_1421bd0c0(ClassTraits_1421bd0c0* classTraits) { AS3_Class_ctor((Class_1421babd0*)this, (ClassTraits_1421babd0*)classTraits); }

    static void* operator new(size_t size, Heap_1421bd0c0* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bd0c0*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_1421bd0c0
{
    ClassTraits_1421bd0c0* pointer;

    explicit TraitsPointer_1421bd0c0(ClassTraits_1421bd0c0* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_1421bd0c0 fl_net_FileReference_MakeClassTraits(Machine_1421bd0c0* machine)
{
    Heap_1421bd0c0* heap = machine->heap;

    TraitsPointer_1421bd0c0 classTraits(new (heap) ClassTraits_1421bd0c0(machine));

    void* instanceMemory = heap->unk50(sizeof(InstanceTraits_1421bd0c0), 0);
    InstanceTraits_1421bd0c0* instanceTraits = instanceMemory ? reinterpret_cast<InstanceTraits_1421bd0c0*>(fl_events_EventDispatcher_ctor_2(reinterpret_cast<InstanceTraits_1421ba750*>((InstanceTraits_1421bd0c0*)instanceMemory), reinterpret_cast<Machine_1421ba750*>(machine), &AS3_fl_net_FileReferenceCI)) : 0;
    ClassTraits_Traits_SetInstanceTraits((ClassTraits_1421babd0*)classTraits.pointer, (InstanceTraits_1421babd0*)instanceTraits);

    new (heap) Class_1421bd0c0(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_1421bd0c0

// @f4 0x1421bd550
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_net::SharedObject,14,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &>::Func   as3_marshalling.h:2653
namespace f4m_1421bd560 {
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

struct ThunkInfo { uint64_t qUnused; };

class CheckResult {
public:
    bool bResult;
};

class Value;

extern "C" {
    void AS3_Value_ReleaseInternal(Value* self);
}

struct ValueUnion {
    void* VObj;
    uint64_t Extra;
};

class Value {
private:
    void AddRefWeakRef() const;
    void ReleaseWeakRef();

public:
    uint32_t Flags;
    uint32_t Reserved;
    uint64_t Bonus;
    ValueUnion value;

    void AddRefInternal() const;
    static const Value& GetNull();
    CheckResult Convert2String(ASString& result) const;

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        uint32_t f = other.Flags;
        if (static_cast<int>(f & 0x1fu) > 9) {
            if (static_cast<uint8_t>(f >> 9) & 1u) {
                other.AddRefWeakRef();
            } else {
                other.AddRefInternal();
            }
        }
    }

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

    bool IsNull() const {
        uint32_t k = Flags & 0x1fu;
        return ((k - 12u) <= 3u || k == 10u) && value.VObj == 0;
    }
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

    ASStringManager& GetStringManager() const {
        return *pHolder->pStringManager;
    }
    bool IsException() const { return bException != 0; }
};

namespace Instances {
namespace fl_net {
    class BaseA { uint64_t qA; };
    class BaseB { uint64_t qB; };
    class SharedObject : public BaseA, public BaseB {};
}
}

typedef void (Instances::fl_net::SharedObject::*SSMethod)(Value&, const ASString&, const Value&);

extern "C" {
    extern SSMethod AS3_ThunkFunc2_Method_2;
}

struct DefArgs2 {
    ASString a1;
    Value a2;

    DefArgs2(const ASString& s1, const Value& s2) : a1(s1), a2(s2) {}
};

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;

    UnboxResult(VM& v, Value& r) : vm(v), result(r) {}
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    ASString a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const ASString& def1)
        : UnboxResult<R>(v, r), a1(def1) {
        if (argc > 0) {
            if (argv[0].IsNull()) {
                a1.AssignNode(&a1.pNode->pManager->NullNode);
            } else {
                argv[0].Convert2String(a1);
            }
        }
    }
};

template <class R, class A1, class A2>
struct UnboxArgV2 : public UnboxArgV1<R, A1> {
    const Value& a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs2& def)
        : UnboxArgV1<R, A1>(v, r, argc, argv, def.a1), a2(argc > 1 ? argv[1] : def.a2) {}
};

template <class T, int N, class R, class A1, class A2>
struct ThunkFunc2 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1421bd560
template <class T, int N, class R, class A1, class A2>
void ThunkFunc2<T, N, R, A1, A2>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv) {
    T* pThis = static_cast<T*>(obj.value.VObj);
    VM::StringMgrHolder* holder = vm.pHolder;
    DefArgs2 def(ASString(&holder->pStringManager->EmptyNode), Value(Value::GetNull()));
    UnboxArgV2<R, A1, A2> args(vm, result, argc, argv, def);
    if (!vm.IsException()) {
        (pThis->*AS3_ThunkFunc2_Method_2)(args.result, args.a1, args.a2);
    }
}

template void ThunkFunc2<Instances::fl_net::SharedObject, 14, const Value, const ASString&, const Value&>::Func(
    const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421bd560

// @f4 0x1421bdea0
// Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_net::NetConnection,11,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,bool,Scaleform::GFx::AS3::Value const &>::Fu   as3_marshalling.h:2671
namespace f4m_1421bdeb0 {
namespace Scaleform {
namespace GFx {
class ASStringManager;
struct ASStringNode {
  const char *pData;
  ASStringManager *pManager;
  ASStringNode *pLower;
  unsigned RefCount;
  void ReleaseNode();
  void Release() {
    if (!--RefCount)
      ReleaseNode();
  }
};
class ASStringManager {
public:
  char stringTable[0x40];
  ASStringNode empty;
  char builtinState[0x68 - 0x40 - sizeof(ASStringNode)];
  ASStringNode nullString;
};
class ASString {
public:
  ASStringNode *pNode;
  ASString(ASStringNode &node) : pNode(&node) { ++node.RefCount; }
  ASString(const ASString &s) : pNode(s.pNode) { ++pNode->RefCount; }
  ~ASString() { pNode->Release(); }
  void SetNull() {
    ASStringNode *next = &pNode->pManager->nullString;
    ++next->RefCount;
    pNode->Release();
    pNode = next;
  }
};
namespace AS3 {
class CheckResult {
  bool Result;

public:
  CheckResult(bool r) : Result(r) {}
};
struct ThunkInfo;
struct StringManager {
  char builtins[0x208];
  ASStringManager *manager;
};
class VM {
public:
  char operations[16];
  StringManager *strings;
  char runtime[0x90];
  bool exception;
};
extern void AS3_Value_ReleaseInternal(void *);
class Value {
public:
  unsigned Flags;
  void *Bonus;
  void *V1;
  void *V2;
  static const Value &GetNull();

private:
  void AddRefWeakRef() const;
  void AddRefInternal() const;
  void ReleaseWeakRef();

public:
  CheckResult Convert2String(ASString &) const;
  bool Convert2Boolean() const;
  int kind() const { return Flags & 31; }
  void AddRef() const {
    if (kind() > 9) {
      if (static_cast<unsigned char>(Flags >> 9) & 1)
        AddRefWeakRef();
      else
        AddRefInternal();
    }
  }
  Value(const Value &v) : Flags(v.Flags), Bonus(v.Bonus), V1(v.V1), V2(v.V2) {
    v.AddRef();
  }
  ~Value() {
    if (kind() > 9) {
      if (static_cast<unsigned char>(Flags >> 9) & 1)
        ReleaseWeakRef();
      else
        AS3_Value_ReleaseInternal(this);
    }
  }
  bool IsNull() const {
    int k = Flags & 31;
    return ((k >= 12 && k <= 15) || k == 10) && !V1;
  }
};
namespace Instances {
namespace fl_net {
class __multiple_inheritance NetConnection;
}
} // namespace Instances
using Instances::fl_net::NetConnection;
struct DefaultArgs {
  ASString name;
  bool mustConnect;
  Value command;
  DefaultArgs(const ASString &s, bool b, const Value &v)
      : name(s), mustConnect(b), command(v) {}
};
struct Args {
  VM &vm;
  Value &result;
  ASString name;
  bool mustConnect;
  const Value *command;
  Args(VM &vm, Value &result, const DefaultArgs &d, unsigned argc,
       const Value *argv)
      : vm(vm), result(result), name(d.name) {
    if (argc > 0) {
      if (argv[0].IsNull())
        name.SetNull();
      else
        argv[0].Convert2String(name);
    }
    mustConnect = d.mustConnect;
    if (!vm.exception && argc > 1)
      mustConnect = argv[1].Convert2Boolean();
    command = argc > 2 ? argv + 2 : &d.command;
  }
};
template <class C, int Id, class R, class A, class B, class D>
class ThunkFunc3 {
public:
  static void Func(const ThunkInfo &, VM &, const Value &, Value &, unsigned,
                   const Value *);
};
extern void (NetConnection::*AS3_ThunkFunc3_Method)(const Value &, const ASString &,
                                            bool, const Value &);
// src: PC_PDB_2019 0x1421bdeb0
template <>
void ThunkFunc3<NetConnection, 11, const Value, const ASString &, bool,
                const Value &>::Func(const ThunkInfo &, VM &vm,
                                     const Value &obj, Value &result,
                                     unsigned argc, const Value *argv) {
  NetConnection *self = static_cast<NetConnection *>(obj.V1);
  StringManager &strings = *vm.strings;
  DefaultArgs def_ags(ASString(strings.manager->empty), false,
                      Value(Value::GetNull()));
  Args args(vm, result, def_ags, argc, argv);
  if (!vm.exception)
    (self->*AS3_ThunkFunc3_Method)(args.result, args.name, args.mustConnect,
                           *args.command);
}
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421bdeb0

// @f4 0x1421be370
// Scaleform::GFx::AS3::ClassTraits::fl_net::FileReferenceList::MakeClassTraits   as3_obj_net_filereferencelist.cpp:61
namespace f4m_1421be380 {
struct ClassTraits_1421ba750;
struct InstanceTraits_1421ba750;
struct Machine_1421ba750;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_1421be380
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

struct Machine_1421be380
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_1421be380* heap;
};

// The unit's base traits and class types, as its other functions name them.
struct ClassTraits_1421babd0;
struct InstanceTraits_1421babd0;
struct Class_1421babd0;

struct ClassTraits_1421be380;
struct InstanceTraits_1421be380;

extern const char AS3_fl_net_FileReferenceListCI;
extern const char DAT_142ec7520;
void fl_events_EventDispatcher_ctor(ClassTraits_1421ba750*, Machine_1421ba750*, const void*);
InstanceTraits_1421ba750* fl_events_EventDispatcher_ctor_2(InstanceTraits_1421ba750*, Machine_1421ba750*, const void*);
void AS3_Class_ctor(Class_1421babd0*, ClassTraits_1421babd0*);
void ClassTraits_Traits_SetInstanceTraits(ClassTraits_1421babd0*, InstanceTraits_1421babd0*);

// Class traits of this class: the event dispatcher traits with its own vtable.
struct ClassTraits_1421be380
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

    ClassTraits_1421be380(Machine_1421be380* machine)
    {
        fl_events_EventDispatcher_ctor(reinterpret_cast<ClassTraits_1421ba750*>(this), reinterpret_cast<Machine_1421ba750*>(machine), &AS3_fl_net_FileReferenceListCI);
        vtable = &DAT_142ec7520;
    }

    static void* operator new(size_t size, Heap_1421be380* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421be380*) {}
};

// Instance traits: the event dispatcher's, used as they are.
struct InstanceTraits_1421be380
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
};

// The class object: the base class, built by its out-of-line constructor.
struct Class_1421be380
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

    Class_1421be380(ClassTraits_1421be380* classTraits) { AS3_Class_ctor((Class_1421babd0*)this, (ClassTraits_1421babd0*)classTraits); }

    static void* operator new(size_t size, Heap_1421be380* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421be380*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_1421be380
{
    ClassTraits_1421be380* pointer;

    explicit TraitsPointer_1421be380(ClassTraits_1421be380* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_1421be380 fl_net_FileReferenceList_MakeClassTraits(Machine_1421be380* machine)
{
    Heap_1421be380* heap = machine->heap;

    TraitsPointer_1421be380 classTraits(new (heap) ClassTraits_1421be380(machine));

    void* instanceMemory = heap->unk50(sizeof(InstanceTraits_1421be380), 0);
    InstanceTraits_1421be380* instanceTraits = instanceMemory ? reinterpret_cast<InstanceTraits_1421be380*>(fl_events_EventDispatcher_ctor_2(reinterpret_cast<InstanceTraits_1421ba750*>((InstanceTraits_1421be380*)instanceMemory), reinterpret_cast<Machine_1421ba750*>(machine), &AS3_fl_net_FileReferenceListCI)) : 0;
    ClassTraits_Traits_SetInstanceTraits((ClassTraits_1421babd0*)classTraits.pointer, (InstanceTraits_1421babd0*)instanceTraits);

    new (heap) Class_1421be380(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_1421be380

// @f4 0x1421be450
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLRequestHeader::MakeClassTraits   as3_obj_net_urlrequestheader.cpp:106
namespace f4m_1421be460 {
struct ClassTraits_1421babd0;
struct Class_1421babd0;
struct InstanceTraits_1421babd0;
struct Machine_1421babd0;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_1421be460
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

struct Machine_1421be460
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_1421be460* heap;
};

struct ClassTraits_1421be460;
struct InstanceTraits_1421be460;
struct Class_1421be460;

extern const char AS3_fl_net_URLRequestHeaderCI;
extern const char DAT_142ec92c0;
extern const char DAT_142ec9240;
void fl_Object_ctor(ClassTraits_1421babd0*, Machine_1421babd0*, const void*);
void fl_Object_ctor_2(InstanceTraits_1421babd0*, Machine_1421babd0*, const void*);
void AS3_Class_ctor(Class_1421babd0*, ClassTraits_1421babd0*);
void ClassTraits_Traits_SetInstanceTraits(ClassTraits_1421babd0*, InstanceTraits_1421babd0*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_1421be460
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_1421be460(Machine_1421be460* machine)
    {
        fl_Object_ctor(reinterpret_cast<ClassTraits_1421babd0*>(this), reinterpret_cast<Machine_1421babd0*>(machine), &AS3_fl_net_URLRequestHeaderCI);
        vtable = &DAT_142ec92c0;
    }

    static void* operator new(size_t size, Heap_1421be460* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421be460*) {}
};

// Instance traits of this class.
struct InstanceTraits_1421be460
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_1421be460(Machine_1421be460* machine)
    {
        fl_Object_ctor_2(reinterpret_cast<InstanceTraits_1421babd0*>(this), reinterpret_cast<Machine_1421babd0*>(machine), &AS3_fl_net_URLRequestHeaderCI);
        vtable = &DAT_142ec9240;
    }

    static void* operator new(size_t size, Heap_1421be460* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421be460*) {}
};

// The class object itself, built by its out-of-line constructor.
struct Class_1421be460
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_1421be460(ClassTraits_1421be460* classTraits) { AS3_Class_ctor(reinterpret_cast<Class_1421babd0*>(this), reinterpret_cast<ClassTraits_1421babd0*>(classTraits)); }

    static void* operator new(size_t size, Heap_1421be460* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421be460*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_1421be460
{
    ClassTraits_1421be460* pointer;

    explicit TraitsPointer_1421be460(ClassTraits_1421be460* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_1421be460 fl_net_URLRequestHeader_MakeClassTraits(Machine_1421be460* machine)
{
    Heap_1421be460* heap = machine->heap;

    TraitsPointer_1421be460 classTraits(new (heap) ClassTraits_1421be460(machine));

    InstanceTraits_1421be460* instanceTraits = new (heap) InstanceTraits_1421be460(machine);
    ClassTraits_Traits_SetInstanceTraits(reinterpret_cast<ClassTraits_1421babd0*>(classTraits.pointer), reinterpret_cast<InstanceTraits_1421babd0*>(instanceTraits));

    new (heap) Class_1421be460(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_1421be460

// @f4 0x1421be630
// Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Classes::fl_net::SharedObject,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASString const &,Sc   as3_marshalling.h:2671
namespace f4m_1421be640 {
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
            ASStringNode* CreateConstStringNode(const char* pstr, unsigned __int64 length, unsigned long stringFlags);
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
                bool Convert2Boolean() const;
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
                ASString CreateConstString(const char* pstr) { return ASString(GetStringManager()->CreateConstStringNode(pstr, strlen(pstr), 0)); }
                ASStringManager* GetStringManager() const { return pStringManager; }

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

            template <typename T0, typename T1, typename T2>
            struct DefArgs3 : public DefArgs2<T0, T1>
            {
                DefArgs3(T0 a0, T1 a1, T2 a2) : DefArgs2<T0, T1>(a0, a1), _2(a2) {}

                T2 _2;
            };

            __forceinline void ReadArg(VM& vm, const Value& v, bool& to)
            {
                to = v.Convert2Boolean();
            }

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

            template <typename R, typename T0, typename T1, typename T2>
            struct UnboxArgV3 : public UnboxArgV2<R, T0, T1>
            {
                UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs3<T0, T1, T2>& da)
                    : UnboxArgV2<R, T0, T1>(vm, result, argc, argv, da)
                    , _2(da._2)
                {
                    if (!vm.IsException() && argc > 2)
                        ReadArg(vm, argv[2], _2);
                }

                T2 _2;
            };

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

            }

            // stand-in for the class object base
            class Class
            {
            public:
                void* unk00;
            };


            template <typename T, int N, typename R, typename A0, typename A1, typename A2>
            struct ThunkFunc3
            {
                typedef void (T::*TMethod)(R&, A0, A1, A2);

                static const TMethod& GetMethod();
                static void Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
            };

            namespace Instances
            {
                namespace fl_net
                {
                    class SharedObject;
                }
            }

            namespace Classes
            {
                namespace fl_net
                {
                    // stand-in for the second base
                    class SharedObjectBase2
                    {
                    public:
                        void* unk00;
                    };

                    class SharedObject : public Class, public SharedObjectBase2
                    {
                    };
                }
            }
        }
    }
}

// SharedObject class method 0 (getLocal)
extern "C" const Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Classes::fl_net::SharedObject, 0, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>, const Scaleform::GFx::ASString&, const Scaleform::GFx::ASString&, bool>::TMethod AS3_ThunkFunc3_Method_2;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <>
            inline const ThunkFunc3<Classes::fl_net::SharedObject, 0, SPtr<Instances::fl_net::SharedObject>, const ASString&, const ASString&, bool>::TMethod& ThunkFunc3<Classes::fl_net::SharedObject, 0, SPtr<Instances::fl_net::SharedObject>, const ASString&, const ASString&, bool>::GetMethod()
            {
                return AS3_ThunkFunc3_Method_2;
            }

            // src: PC_PDB_2019 0x1421be640
            template <>
            void ThunkFunc3<Classes::fl_net::SharedObject, 0, SPtr<Instances::fl_net::SharedObject>, const ASString&, const ASString&, bool>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
            {
                Classes::fl_net::SharedObject* obj = static_cast<Classes::fl_net::SharedObject*>(_this.GetObject());
                StringManager& sm = vm.GetStringManager();
                DefArgs3<const ASString&, const ASString&, bool> da(sm.CreateEmptyString(), sm.CreateConstString("null"), false);
                UnboxArgV3<SPtr<Instances::fl_net::SharedObject>, const ASString&, const ASString&, bool> args(vm, result, argc, argv, da);
                if (!vm.IsException())
                    (obj->*GetMethod())(args.r, args._0, args._1, args._2);
            }
        }
    }
}
}   // namespace f4m_1421be640

// @f4 0x1421be9e0
// Scaleform::GFx::AS3::ThunkFunc4<Scaleform::GFx::AS3::Classes::fl_net::SharedObject,1,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASString const &,Sc   as3_marshalling.h:2690
namespace f4m_1421be9f0 {
extern "C" void AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* node) : pNode(node) {
        pNode->AddRef();
    }

    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }

    ~ASString() {
        pNode->Release();
    }
};

class ASStringManager {
public:
    uint8_t pad00[0x40];
    ASStringNode EmptyStringNode;

    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    ASString CreateEmptyString() {
        return ASString(&EmptyStringNode);
    }

    ASString CreateConstString(const char* pstr, size_t length, unsigned long strFlags = 0) {
        return ASString(CreateConstStringNode(pstr, length, strFlags));
    }
};

namespace AS3 {

struct ThunkInfo;

class StringManager {
public:
    uint8_t pad00[0x208];
    ASStringManager* pStringManager;

    ASString CreateEmptyString() {
        return pStringManager->CreateEmptyString();
    }

    ASString CreateConstString(const char* pstr, size_t length, unsigned long strFlags = 0) {
        return pStringManager->CreateConstString(pstr, length, strFlags);
    }
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union {
        bool VBool;
        void* VObj;
        struct {
            uint64_t _1;
            uint64_t _2;
        } VS;
    } value;

    Value(bool v) : Flags(1), Bonus(0) {
        value.VBool = v;
    }

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus) {
        value.VS._1 = other.value.VS._1;
        value.VS._2 = other.value.VS._2;
        other.AddRef();
    }

    ~Value() {
        Release();
    }

    bool IsRefCounted() const {
        return static_cast<int>(Flags & 0x1F) > 9;
    }

    bool IsWeakRef() const {
        return ((Flags >> 9) & 1) != 0;
    }

    void AddRef() const {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                AddRefWeakRef();
            } else {
                AddRefInternal();
            }
        }
    }

    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

    void* GetObject() const {
        return value.VObj;
    }

    bool Convert2Boolean() const;

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
};

class VM {
public:
    uint8_t pad00[0x10];
    StringManager& StringManagerRef;
    uint8_t pad18[0x90];
    bool HandleException;

    StringManager& GetStringManager() const {
        return StringManagerRef;
    }

    bool IsException() const {
        return HandleException;
    }
};

template <typename T>
class SPtr {
public:
    T* pObject;
};

namespace Instances {
namespace fl_net {
class SharedObject;
}
}

namespace Classes {
namespace fl_net {
class SharedObjectBase1 {
public:
    uint8_t pad[8];
};
class SharedObjectBase2 {
public:
    uint8_t pad[8];
};
class SharedObject : public SharedObjectBase1, public SharedObjectBase2 {
};
}
}

template <typename A1>
struct DefArgs1 {
    ASString Arg1;
    DefArgs1(const ASString& a1) : Arg1(a1) {}
};

template <typename A1, typename A2>
struct DefArgs2 : public DefArgs1<A1> {
    ASString Arg2;
    DefArgs2(const ASString& a1, const ASString& a2) : DefArgs1<A1>(a1), Arg2(a2) {}
};

template <typename A1, typename A2, typename A3>
struct DefArgs3 : public DefArgs2<A1, A2> {
    Value Arg3;
    DefArgs3(const ASString& a1, const ASString& a2, const Value& a3)
        : DefArgs2<A1, A2>(a1, a2), Arg3(a3) {}
};

template <typename A1, typename A2, typename A3, typename A4>
struct DefArgs4 : public DefArgs3<A1, A2, A3> {
    bool Arg4;
    DefArgs4(const ASString& a1, const ASString& a2, const Value& a3, bool a4)
        : DefArgs3<A1, A2, A3>(a1, a2, a3), Arg4(a4) {}
};

template <typename R, typename A1>
struct UnboxArgV1 {
    uint8_t pad00[0x10];
    R Result;
    ASString Arg1;

    ~UnboxArgV1();
};

template <typename R, typename A1, typename A2>
struct UnboxArgV2 : public UnboxArgV1<R, A1> {
    ASString Arg2;

    UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<A1, A2>& da);
};

template <typename R, typename A1, typename A2, typename A3>
struct UnboxArgV3 : public UnboxArgV2<R, A1, A2> {
    const Value* Arg3;

    UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs3<A1, A2, A3>& da)
        : UnboxArgV2<R, A1, A2>(vm, result, argc, argv, da)
        , Arg3(argc > 2 ? &argv[2] : &da.Arg3) {}
};

template <typename R, typename A1, typename A2, typename A3, typename A4>
struct UnboxArgV4 : public UnboxArgV3<R, A1, A2, A3> {
    bool Arg4;

    UnboxArgV4(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs4<A1, A2, A3, A4>& da)
        : UnboxArgV3<R, A1, A2, A3>(vm, result, argc, argv, da)
        , Arg4(da.Arg4) {
        if (!vm.IsException() && argc > 3) {
            Arg4 = argv[3].Convert2Boolean();
        }
    }
};

template <typename T, int N, typename R, typename A1, typename A2, typename A3, typename A4>
struct ThunkFunc4 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

}
}
}

extern void (Scaleform::GFx::AS3::Classes::fl_net::SharedObject::*AS3_ThunkFunc4_Method)(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>&,
    const Scaleform::GFx::ASString&,
    const Scaleform::GFx::ASString&,
    const Scaleform::GFx::AS3::Value&,
    bool);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x1421be9f0
template <>
void ThunkFunc4<
    Classes::fl_net::SharedObject,
    1,
    SPtr<Instances::fl_net::SharedObject>,
    const ASString&,
    const ASString&,
    const Value&,
    bool>::Func(
    const ThunkInfo&,
    VM& vm,
    const Value& obj,
    Value& result,
    unsigned int argc,
    const Value* argv) {
    Classes::fl_net::SharedObject* _this = static_cast<Classes::fl_net::SharedObject*>(obj.GetObject());
    StringManager& sm = vm.GetStringManager();
    DefArgs4<const ASString&, const ASString&, const Value&, bool> def_ags(
        sm.CreateEmptyString(),
        sm.CreateConstString("null", 4),
        Value(false),
        false);
    UnboxArgV4<SPtr<Instances::fl_net::SharedObject>, const ASString&, const ASString&, const Value&, bool> args(
        vm, result, argc, argv, def_ags);
    if (!vm.IsException()) {
        (_this->*AS3_ThunkFunc4_Method)(
            args.Result, args.Arg1, args.Arg2, *args.Arg3, args.Arg4);
    }
}

}
}
}
}   // namespace f4m_1421be9f0

// @f4 0x1421bec70
// Scaleform::GFx::AS3::ClassTraits::fl_net::IDynamicPropertyOutput::MakeClassTraits   as3_obj_net_idynamicpropertyoutput.cpp:58
namespace f4m_1421bec80 {
struct Machine_1421babd0;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_1421bec80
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

struct Machine_1421bec80
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_1421bec80* heap;
};

// The unit's base traits and class types, as its other functions name them.
struct ClassTraits_1421babd0;
struct InstanceTraits_1421babd0;
struct Class_1421babd0;

struct ClassTraits_1421bec80;
struct InstanceTraits_1421bec80;

extern const char AS3_fl_net_IDynamicPropertyOutputCI;
extern const char DAT_142ec7580;
void fl_Object_ctor(ClassTraits_1421babd0*, Machine_1421babd0*, const void*);
InstanceTraits_1421bec80* InstanceTraits_Interface_ctor(InstanceTraits_1421bec80* self, Machine_1421bec80* machine, const void* classInfo);
void AS3_Class_ctor(Class_1421babd0*, ClassTraits_1421babd0*);
void ClassTraits_Traits_SetInstanceTraits(ClassTraits_1421babd0*, InstanceTraits_1421babd0*);

// Class traits of this class: the event dispatcher traits with its own vtable.
struct ClassTraits_1421bec80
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

    ClassTraits_1421bec80(Machine_1421bec80* machine)
    {
        fl_Object_ctor(reinterpret_cast<ClassTraits_1421babd0*>(this), reinterpret_cast<Machine_1421babd0*>(machine), &AS3_fl_net_IDynamicPropertyOutputCI);
        vtable = &DAT_142ec7580;
    }

    static void* operator new(size_t size, Heap_1421bec80* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bec80*) {}
};

// Instance traits: the event dispatcher's, used as they are.
struct InstanceTraits_1421bec80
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
};

// The class object: the base class, built by its out-of-line constructor.
struct Class_1421bec80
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

    Class_1421bec80(ClassTraits_1421bec80* classTraits) { AS3_Class_ctor((Class_1421babd0*)this, (ClassTraits_1421babd0*)classTraits); }

    static void* operator new(size_t size, Heap_1421bec80* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bec80*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_1421bec80
{
    ClassTraits_1421bec80* pointer;

    explicit TraitsPointer_1421bec80(ClassTraits_1421bec80* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_1421bec80 fl_net_IDynamicPropertyOutput_MakeClassTraits(Machine_1421bec80* machine)
{
    Heap_1421bec80* heap = machine->heap;

    TraitsPointer_1421bec80 classTraits(new (heap) ClassTraits_1421bec80(machine));

    void* instanceMemory = heap->unk50(sizeof(InstanceTraits_1421bec80), 0);
    InstanceTraits_1421bec80* instanceTraits = instanceMemory ? InstanceTraits_Interface_ctor((InstanceTraits_1421bec80*)instanceMemory, machine, &AS3_fl_net_IDynamicPropertyOutputCI) : 0;
    ClassTraits_Traits_SetInstanceTraits((ClassTraits_1421babd0*)classTraits.pointer, (InstanceTraits_1421babd0*)instanceTraits);

    new (heap) Class_1421bec80(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_1421bec80

// @f4 0x1421bee90
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_net::Socket,22,Scaleform::GFx::ASString,unsigned long,Scaleform::GFx::ASString const &>::Func   as3_marshalling.h:2653
namespace f4m_1421beea0 {
struct ASStringNode_1421beea0;
struct ASString_1421beea0;
struct Value_1421beea0;
struct CheckResult_1421beea0 { bool result; };

extern void GFx_ASStringNode_ReleaseNode(ASStringNode_1421beea0* node);
extern CheckResult_1421beea0* AS3_Value_Convert2UInt32(const Value_1421beea0* val, CheckResult_1421beea0* cr, uint32_t& out);
extern CheckResult_1421beea0* AS3_Value_Convert2String(const Value_1421beea0* val, CheckResult_1421beea0* cr, ASString_1421beea0& out);
extern void AS3_Value_AssignUnsafe(Value_1421beea0* val, const ASString_1421beea0& s);

struct ASStringManager_1421beea0;
struct ASStringNode_1421beea0 {
    uint64_t unk00;
    ASStringManager_1421beea0* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_1421beea0 {
    uint8_t unk00[0x40];
    ASStringNode_1421beea0 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_1421beea0 nullNode;
};

struct ASString_1421beea0 {
    ASStringNode_1421beea0* pNode;

    __forceinline ASString_1421beea0(ASStringNode_1421beea0* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    __forceinline ASString_1421beea0(ASStringNode_1421beea0* n, int) : pNode(n) {
        ++pNode->refCount;
    }
    __forceinline ASString_1421beea0(const ASString_1421beea0& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_1421beea0() {
        ASStringNode_1421beea0* n = pNode;
        if (--n->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_1421beea0* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_1421beea0* old = pNode;
        if (--old->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(old);
        }
        pNode = nn;
    }
};

struct VU_1421beea0 {
    union {
        void* p1;
        struct { void* a; void* b; } vptr;
    };
};

struct Value_1421beea0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1421beea0 value;
};

struct StringMgrHolder_1421beea0 {
    uint8_t unk00[0x208];
    ASStringManager_1421beea0* stringMgr;
};

struct VM_1421beea0 {
    uint8_t unk00[0x10];
    StringMgrHolder_1421beea0* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};

struct BaseA_1421beea0 { uint64_t a; };
struct BaseB_1421beea0 { uint64_t b; };
struct Target_1421beea0 : BaseA_1421beea0, BaseB_1421beea0 {};

typedef void (Target_1421beea0::*MethodPtr_1421beea0)(ASString_1421beea0&, uint32_t, const ASString_1421beea0&);
extern MethodPtr_1421beea0 AS3_ThunkFunc2_Method_4;

struct UnboxBase_1421beea0 {
    VM_1421beea0* vm;
    Value_1421beea0* result;
    ASString_1421beea0 r;

    __forceinline UnboxBase_1421beea0(VM_1421beea0& v, Value_1421beea0& res)
        : vm(&v), result(&res), r(&vm->strHolder->stringMgr->emptyNode, 0) {}
    __forceinline ~UnboxBase_1421beea0() {
        if (!vm->handleException) {
            AS3_Value_AssignUnsafe(result, r);
        }
    }
};

struct UnboxArgV1_1421beea0 : UnboxBase_1421beea0 {
    uint32_t a1;

    __forceinline UnboxArgV1_1421beea0(VM_1421beea0& v, Value_1421beea0& res, uint32_t argc, const Value_1421beea0* argv, uint32_t d1)
        : UnboxBase_1421beea0(v, res), a1(d1) {
        if (argc > 0) {
            CheckResult_1421beea0 cr;
            AS3_Value_Convert2UInt32(&argv[0], &cr, a1);
        }
    }
};

struct UnboxArgV2_1421beea0 : UnboxArgV1_1421beea0 {
    ASString_1421beea0 a2;

    __forceinline UnboxArgV2_1421beea0(VM_1421beea0& v, Value_1421beea0& res, uint32_t argc, const Value_1421beea0* argv, uint32_t d1, const ASString_1421beea0& d2)
        : UnboxArgV1_1421beea0(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            uint32_t kind = argv[1].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[1].value.p1 == 0) {
                a2.SetNull();
            } else {
                CheckResult_1421beea0 cr;
                AS3_Value_Convert2String(&argv[1], &cr, a2);
            }
        }
    }
};

struct ThunkInfo_1421beea0 {};
struct ThunkFunc2_1421beea0 {
    static void AS3_ThunkFunc2_Func_2(const ThunkInfo_1421beea0& ti, VM_1421beea0& vm, const Value_1421beea0& _this, Value_1421beea0& result, uint32_t argc, const Value_1421beea0* argv);
};

// src: PC_PDB_2019 0x1421beea0
void ThunkFunc2_1421beea0::AS3_ThunkFunc2_Func_2(const ThunkInfo_1421beea0& ti, VM_1421beea0& vm, const Value_1421beea0& _this, Value_1421beea0& result, uint32_t argc, const Value_1421beea0* argv) {
    Target_1421beea0* obj = (Target_1421beea0*)_this.value.p1;
    ASString_1421beea0 def2(&vm.strHolder->stringMgr->emptyNode);
    UnboxArgV2_1421beea0 args(vm, result, argc, argv, 0u, def2);
    if (!vm.handleException) {
        (obj->*AS3_ThunkFunc2_Method_4)(args.r, args.a1, args.a2);
    }
}
}   // namespace f4m_1421beea0

// @f4 0x1421bf350
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLLoader::MakeClassTraits   as3_obj_net_urlloader.cpp:276
namespace f4m_1421bf360 {
struct ClassTraits_1421ba750;
struct ClassTraits_1421babd0;
struct Class_1421babd0;
struct InstanceTraits_1421ba750;
struct InstanceTraits_1421babd0;
struct Machine_1421ba750;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_1421bf360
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

struct Machine_1421bf360
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_1421bf360* heap;
};

struct ClassTraits_1421bf360;
struct InstanceTraits_1421bf360;
struct Class_1421bf360;

extern const char AS3_fl_net_URLLoaderCI;
extern const char DAT_142ec8aa0;
extern const char DAT_142ec8a20;
void fl_events_EventDispatcher_ctor(ClassTraits_1421ba750*, Machine_1421ba750*, const void*);
InstanceTraits_1421ba750* fl_events_EventDispatcher_ctor_2(InstanceTraits_1421ba750*, Machine_1421ba750*, const void*);
void AS3_Class_ctor(Class_1421babd0*, ClassTraits_1421babd0*);
void ClassTraits_Traits_SetInstanceTraits(ClassTraits_1421babd0*, InstanceTraits_1421babd0*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_1421bf360
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_1421bf360(Machine_1421bf360* machine)
    {
        fl_events_EventDispatcher_ctor(reinterpret_cast<ClassTraits_1421ba750*>(this), reinterpret_cast<Machine_1421ba750*>(machine), &AS3_fl_net_URLLoaderCI);
        vtable = &DAT_142ec8aa0;
    }

    static void* operator new(size_t size, Heap_1421bf360* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bf360*) {}
};

// Instance traits of this class.
struct InstanceTraits_1421bf360
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_1421bf360(Machine_1421bf360* machine)
    {
        fl_events_EventDispatcher_ctor_2(reinterpret_cast<InstanceTraits_1421ba750*>(this), reinterpret_cast<Machine_1421ba750*>(machine), &AS3_fl_net_URLLoaderCI);
        vtable = &DAT_142ec8a20;
    }

    static void* operator new(size_t size, Heap_1421bf360* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bf360*) {}
};

// The class object itself, built by its out-of-line constructor.
struct Class_1421bf360
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_1421bf360(ClassTraits_1421bf360* classTraits) { AS3_Class_ctor(reinterpret_cast<Class_1421babd0*>(this), reinterpret_cast<ClassTraits_1421babd0*>(classTraits)); }

    static void* operator new(size_t size, Heap_1421bf360* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bf360*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_1421bf360
{
    ClassTraits_1421bf360* pointer;

    explicit TraitsPointer_1421bf360(ClassTraits_1421bf360* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_1421bf360 fl_net_URLLoader_MakeClassTraits(Machine_1421bf360* machine)
{
    Heap_1421bf360* heap = machine->heap;

    TraitsPointer_1421bf360 classTraits(new (heap) ClassTraits_1421bf360(machine));

    InstanceTraits_1421bf360* instanceTraits = new (heap) InstanceTraits_1421bf360(machine);
    ClassTraits_Traits_SetInstanceTraits(reinterpret_cast<ClassTraits_1421babd0*>(classTraits.pointer), reinterpret_cast<InstanceTraits_1421babd0*>(instanceTraits));

    new (heap) Class_1421bf360(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_1421bf360

// @f4 0x1421bf430
// Scaleform::GFx::AS3::ClassTraits::fl_net::IDynamicPropertyWriter::MakeClassTraits   as3_obj_net_idynamicpropertywriter.cpp:59
namespace f4m_1421bf440 {
struct InstanceTraits_1421bec80;
struct Machine_1421babd0;
struct Machine_1421bec80;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_1421bf440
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

struct Machine_1421bf440
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_1421bf440* heap;
};

// The unit's base traits and class types, as its other functions name them.
struct ClassTraits_1421babd0;
struct InstanceTraits_1421babd0;
struct Class_1421babd0;

struct ClassTraits_1421bf440;
struct InstanceTraits_1421bf440;

extern const char AS3_fl_net_IDynamicPropertyWriterCI;
extern const char DAT_142ec75e0;
void fl_Object_ctor(ClassTraits_1421babd0*, Machine_1421babd0*, const void*);
InstanceTraits_1421bec80* InstanceTraits_Interface_ctor(InstanceTraits_1421bec80*, Machine_1421bec80*, const void*);
void AS3_Class_ctor(Class_1421babd0*, ClassTraits_1421babd0*);
void ClassTraits_Traits_SetInstanceTraits(ClassTraits_1421babd0*, InstanceTraits_1421babd0*);

// Class traits of this class: the event dispatcher traits with its own vtable.
struct ClassTraits_1421bf440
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

    ClassTraits_1421bf440(Machine_1421bf440* machine)
    {
        fl_Object_ctor(reinterpret_cast<ClassTraits_1421babd0*>(this), reinterpret_cast<Machine_1421babd0*>(machine), &AS3_fl_net_IDynamicPropertyWriterCI);
        vtable = &DAT_142ec75e0;
    }

    static void* operator new(size_t size, Heap_1421bf440* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bf440*) {}
};

// Instance traits: the event dispatcher's, used as they are.
struct InstanceTraits_1421bf440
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
};

// The class object: the base class, built by its out-of-line constructor.
struct Class_1421bf440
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

    Class_1421bf440(ClassTraits_1421bf440* classTraits) { AS3_Class_ctor((Class_1421babd0*)this, (ClassTraits_1421babd0*)classTraits); }

    static void* operator new(size_t size, Heap_1421bf440* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bf440*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_1421bf440
{
    ClassTraits_1421bf440* pointer;

    explicit TraitsPointer_1421bf440(ClassTraits_1421bf440* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_1421bf440 fl_net_IDynamicPropertyWriter_MakeClassTraits(Machine_1421bf440* machine)
{
    Heap_1421bf440* heap = machine->heap;

    TraitsPointer_1421bf440 classTraits(new (heap) ClassTraits_1421bf440(machine));

    void* instanceMemory = heap->unk50(sizeof(InstanceTraits_1421bf440), 0);
    InstanceTraits_1421bf440* instanceTraits = instanceMemory ? reinterpret_cast<InstanceTraits_1421bf440*>(InstanceTraits_Interface_ctor(reinterpret_cast<InstanceTraits_1421bec80*>((InstanceTraits_1421bf440*)instanceMemory), reinterpret_cast<Machine_1421bec80*>(machine), &AS3_fl_net_IDynamicPropertyWriterCI)) : 0;
    ClassTraits_Traits_SetInstanceTraits((ClassTraits_1421babd0*)classTraits.pointer, (InstanceTraits_1421babd0*)instanceTraits);

    new (heap) Class_1421bf440(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_1421bf440

// @f4 0x1421bf5f0
// Scaleform::GFx::AS3::ClassTraits::fl_net::URLRequest::MakeClassTraits   as3_obj_net_urlrequest.cpp:401
namespace f4m_1421bf600 {
struct ClassTraits_1421babd0;
struct Class_1421babd0;
struct InstanceTraits_1421babd0;
struct Machine_1421babd0;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_1421bf600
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

struct Machine_1421bf600
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_1421bf600* heap;
};

struct ClassTraits_1421bf600;
struct InstanceTraits_1421bf600;
struct Class_1421bf600;

extern const char AS3_fl_net_URLRequestCI;
extern const char DAT_142ec74c0;
extern const char DAT_142ec7440;
void fl_Object_ctor(ClassTraits_1421babd0*, Machine_1421babd0*, const void*);
void fl_Object_ctor_2(InstanceTraits_1421babd0*, Machine_1421babd0*, const void*);
void AS3_Class_ctor(Class_1421babd0*, ClassTraits_1421babd0*);
void ClassTraits_Traits_SetInstanceTraits(ClassTraits_1421babd0*, InstanceTraits_1421babd0*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_1421bf600
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_1421bf600(Machine_1421bf600* machine)
    {
        fl_Object_ctor(reinterpret_cast<ClassTraits_1421babd0*>(this), reinterpret_cast<Machine_1421babd0*>(machine), &AS3_fl_net_URLRequestCI);
        vtable = &DAT_142ec74c0;
    }

    static void* operator new(size_t size, Heap_1421bf600* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bf600*) {}
};

// Instance traits of this class.
struct InstanceTraits_1421bf600
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_1421bf600(Machine_1421bf600* machine)
    {
        fl_Object_ctor_2(reinterpret_cast<InstanceTraits_1421babd0*>(this), reinterpret_cast<Machine_1421babd0*>(machine), &AS3_fl_net_URLRequestCI);
        vtable = &DAT_142ec7440;
    }

    static void* operator new(size_t size, Heap_1421bf600* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bf600*) {}
};

// The class object itself, built by its out-of-line constructor.
struct Class_1421bf600
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_1421bf600(ClassTraits_1421bf600* classTraits) { AS3_Class_ctor(reinterpret_cast<Class_1421babd0*>(this), reinterpret_cast<ClassTraits_1421babd0*>(classTraits)); }

    static void* operator new(size_t size, Heap_1421bf600* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bf600*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_1421bf600
{
    ClassTraits_1421bf600* pointer;

    explicit TraitsPointer_1421bf600(ClassTraits_1421bf600* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_1421bf600 fl_net_URLRequest_MakeClassTraits(Machine_1421bf600* machine)
{
    Heap_1421bf600* heap = machine->heap;

    TraitsPointer_1421bf600 classTraits(new (heap) ClassTraits_1421bf600(machine));

    InstanceTraits_1421bf600* instanceTraits = new (heap) InstanceTraits_1421bf600(machine);
    ClassTraits_Traits_SetInstanceTraits(reinterpret_cast<ClassTraits_1421babd0*>(classTraits.pointer), reinterpret_cast<InstanceTraits_1421babd0*>(instanceTraits));

    new (heap) Class_1421bf600(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_1421bf600

// @f4 0x1421bf970
// Scaleform::GFx::AS3::ClassTraits::fl_net::LocalConnection::MakeClassTraits   as3_obj_net_localconnection.cpp:72
namespace f4m_1421bf980 {
struct ClassTraits_1421ba750;
struct InstanceTraits_1421ba750;
struct Machine_1421ba750;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_1421bf980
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

struct Machine_1421bf980
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_1421bf980* heap;
};

// The unit's base traits and class types, as its other functions name them.
struct ClassTraits_1421babd0;
struct InstanceTraits_1421babd0;
struct Class_1421babd0;

struct ClassTraits_1421bf980;
struct InstanceTraits_1421bf980;

extern const char AS3_fl_net_LocalConnectionCI;
extern const char DAT_142ec7640;
void fl_events_EventDispatcher_ctor(ClassTraits_1421ba750*, Machine_1421ba750*, const void*);
InstanceTraits_1421ba750* fl_events_EventDispatcher_ctor_2(InstanceTraits_1421ba750*, Machine_1421ba750*, const void*);
void AS3_Class_ctor(Class_1421babd0*, ClassTraits_1421babd0*);
void ClassTraits_Traits_SetInstanceTraits(ClassTraits_1421babd0*, InstanceTraits_1421babd0*);

// Class traits of this class: the event dispatcher traits with its own vtable.
struct ClassTraits_1421bf980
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

    ClassTraits_1421bf980(Machine_1421bf980* machine)
    {
        fl_events_EventDispatcher_ctor(reinterpret_cast<ClassTraits_1421ba750*>(this), reinterpret_cast<Machine_1421ba750*>(machine), &AS3_fl_net_LocalConnectionCI);
        vtable = &DAT_142ec7640;
    }

    static void* operator new(size_t size, Heap_1421bf980* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bf980*) {}
};

// Instance traits: the event dispatcher's, used as they are.
struct InstanceTraits_1421bf980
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
};

// The class object: the base class, built by its out-of-line constructor.
struct Class_1421bf980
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

    Class_1421bf980(ClassTraits_1421bf980* classTraits) { AS3_Class_ctor((Class_1421babd0*)this, (ClassTraits_1421babd0*)classTraits); }

    static void* operator new(size_t size, Heap_1421bf980* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bf980*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_1421bf980
{
    ClassTraits_1421bf980* pointer;

    explicit TraitsPointer_1421bf980(ClassTraits_1421bf980* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_1421bf980 fl_net_LocalConnection_MakeClassTraits(Machine_1421bf980* machine)
{
    Heap_1421bf980* heap = machine->heap;

    TraitsPointer_1421bf980 classTraits(new (heap) ClassTraits_1421bf980(machine));

    void* instanceMemory = heap->unk50(sizeof(InstanceTraits_1421bf980), 0);
    InstanceTraits_1421bf980* instanceTraits = instanceMemory ? reinterpret_cast<InstanceTraits_1421bf980*>(fl_events_EventDispatcher_ctor_2(reinterpret_cast<InstanceTraits_1421ba750*>((InstanceTraits_1421bf980*)instanceMemory), reinterpret_cast<Machine_1421ba750*>(machine), &AS3_fl_net_LocalConnectionCI)) : 0;
    ClassTraits_Traits_SetInstanceTraits((ClassTraits_1421babd0*)classTraits.pointer, (InstanceTraits_1421babd0*)instanceTraits);

    new (heap) Class_1421bf980(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_1421bf980

// @f4 0x1421c3cc0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASString const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx:
namespace f4m_1421c3cd0 {
// src: PC_PDB_2019 0x1421c3cd0
// Scaleform AS3 UnboxArgV1<SPtr<SharedObject>, const ASString&>'s destructor: drops the unboxed string argument,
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
namespace fl_net
{
class SharedObject : public Object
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
UnboxArgV1<SPtr<Instances::fl_net::SharedObject>, const ASString&>::~UnboxArgV1()
{
}
}
}
}
}   // namespace f4m_1421c3cd0

// @f4 0x1421c3e30
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &>::~UnboxArgV2<Scalefor
namespace f4m_1421c3e40 {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned char m_head[0x18];

    int m_refCount;   // +0x18

    void ReleaseNode();

    // Drops one reference; the node frees itself when the last one goes.
    void Release()
    {
        if (--m_refCount == 0)
            ReleaseNode();
    }
};

// A reference-counted AS3 string.
class ASString {
public:
    ~ASString() { m_pNode->Release(); }

    ASStringNode* m_pNode;   // +0x00
};

namespace AS3 {

template <class T>
class SPtr {
public:
    T* pObject;   // +0x00
};

namespace Instances {
namespace fl_net {
class SharedObject;
}
} // namespace Instances

// The first unpacked argument.
template <class T, class A>
class UnboxArgV1 {
public:
    ~UnboxArgV1();

private:
    unsigned char m_state[0x20];
};

// The second unpacked argument.
template <class T, class A, class B>
class UnboxArgV2 : public UnboxArgV1<T, A> {
public:
    ~UnboxArgV2();

private:
    ASString m_value;   // +0x20
};

template <class T, class A, class B>
UnboxArgV2<T, A, B>::~UnboxArgV2()
{
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421c3e40
template class Scaleform::GFx::AS3::UnboxArgV2<
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,
    const Scaleform::GFx::ASString&,
    const Scaleform::GFx::ASString&>;
}   // namespace f4m_1421c3e40

// @f4 0x1421c3ee0
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::V
namespace f4m_1421c3ef0 {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned char m_head[0x18];

    int m_refCount;   // +0x18

    void ReleaseNode();

    void Release()
    {
        if (--m_refCount == 0)
            ReleaseNode();
    }
};

class ASString {
public:
    ~ASString() { m_pNode->Release(); }

    ASStringNode* m_pNode;   // +0x00
};

namespace AS3 {

template <class T>
class SPtr {
public:
    T* pObject;   // +0x00
};

namespace Instances {
namespace fl_net {
class SharedObject;
}
} // namespace Instances

template <class T, class A>
class UnboxArgV1 {
public:
    ~UnboxArgV1();

private:
    unsigned char m_state[0x20];
};

template <class T, class A, class B, class C>
class UnboxArgV3 : public UnboxArgV1<T, A> {
public:
    ~UnboxArgV3();

private:
    ASString m_value;   // +0x20
};

template <class T, class A, class B, class C>
UnboxArgV3<T, A, B, C>::~UnboxArgV3()
{
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421c3ef0
template class Scaleform::GFx::AS3::UnboxArgV3<
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,
    const Scaleform::GFx::ASString&,
    const Scaleform::GFx::ASString&,
    bool>;
}   // namespace f4m_1421c3ef0

// @f4 0x1421c3f50
// Scaleform::GFx::AS3::UnboxArgV4<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::V
namespace f4m_1421c3f60 {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned char m_head[0x18];

    int m_refCount;   // +0x18

    void ReleaseNode();

    void Release()
    {
        if (--m_refCount == 0)
            ReleaseNode();
    }
};

class ASString {
public:
    ~ASString() { m_pNode->Release(); }

    ASStringNode* m_pNode;   // +0x00
};

namespace AS3 {

class Value;

template <class T>
class SPtr {
public:
    T* pObject;   // +0x00
};

namespace Instances {
namespace fl_net {
class SharedObject;
}
} // namespace Instances

template <class T, class A>
class UnboxArgV1 {
public:
    ~UnboxArgV1();

private:
    unsigned char m_state[0x20];
};

template <class T, class A, class B, class C, class D>
class UnboxArgV4 : public UnboxArgV1<T, A> {
public:
    ~UnboxArgV4();

private:
    ASString m_value;   // +0x20
};

template <class T, class A, class B, class C, class D>
UnboxArgV4<T, A, B, C, D>::~UnboxArgV4()
{
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421c3f60
template class Scaleform::GFx::AS3::UnboxArgV4<
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,
    const Scaleform::GFx::ASString&,
    const Scaleform::GFx::ASString&,
    const Scaleform::GFx::AS3::Value&,
    bool>;
}   // namespace f4m_1421c3f60

// @f4 0x1421c6f00
// Scaleform::GFx::AS3::Instances::fl_net::URLLoader::ExecuteOpenEvent   as3_obj_net_urlloader.cpp:141
namespace f4m_1421c6f10 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
namespace GFx {

// A shared string in the engine's string table.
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

private:
	char pad00[0x18];

public:
	int32_t RefCount;  // 0x18
};

namespace AS3 {

template <unsigned N>
class RefCountBaseGC;

void AS3_RefCountBaseGC_ReleaseInternal(const RefCountBaseGC<328>* self);

// The reference counter every garbage-collected engine object starts with.
template <unsigned N>
class RefCountBaseGC
{
public:
	RefCountBaseGC() : RefCount(1) {}

	void Release()
	{
		if (!(((uintptr_t)this) & 1) && (RefCount & 0x3FFFFF) != 0) {
			--RefCount;
			AS3_RefCountBaseGC_ReleaseInternal(this);
		}
	}

private:
	char pad00[0x20];

public:
	uint32_t RefCount;  // 0x20

private:
	char pad24[4];
};

// A counted reference to a garbage-collected object.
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

	operator T*() const { return pObject; }
	T* operator->() const { return pObject; }

	SPtr& SetPtr(T* p);

	T* pObject;  // 0x00
};

// A string handed out by the string table; holds its node for as long as it lives.
class ASString
{
public:
	ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }

	~ASString() { pNode->Release(); }

	ASStringNode* pNode;  // 0x00
};

class GlobalContext;
class StringManager;

class VM
{
public:
private:
	char pad00[0x80];

public:
	GlobalContext* pGlobalCtxt;  // 0x80
};

class GlobalContext
{
public:
private:
	char pad00[0x2d0];

public:
	StringManager* pStringManager;  // 0x2d0
};

// Owns the shared strings; the entry for the event name is kept here.
class StringManager
{
public:
private:
	char pad00[0x2b0];

public:
	ASStringNode* pOpenEventName;  // 0x2b0
};

namespace Instances {

class VMAppDomain;

namespace fl {

class Object : public RefCountBaseGC<328>
{
};

}  // namespace fl

namespace fl_display {

class DisplayObject;
class Loader;

}  // namespace fl_display

namespace fl_events {

class Event;

class EventDispatcher : public Instances::fl::Object
{
public:
	SPtr<Event> fl_events_EventDispatcher_CreateEventObject(const ASString& evtName, bool a, bool b);

protected:
	bool DispatchSingleEvent(Event* pEvent, bool b);
};

bool fl_events_EventDispatcher_HasEventHandler(const EventDispatcher* self, const ASString& evtName, bool b);
void AS3_RefCountBaseGC_ReleaseInternal(const RefCountBaseGC<328>* self);

class Event : public Instances::fl::Object
{
public:
private:
	char pad00[0x28];

public:
	SPtr<Object> pTarget;  // 0x50
};

}  // namespace fl_events

namespace fl_display {

class LoaderInfo : public fl_events::EventDispatcher
{
public:
	void ExecuteOpenEvent_1421c6f10();

private:
	VM* pVM;  // 0x28

	char pad30[0x28];

	uint32_t BytesLoaded;                                  // 0x58
	uint32_t BytesTotal;                                   // 0x5c
	SPtr<fl_display::DisplayObject> Content;               // 0x60
	SPtr<fl_display::Loader> pLoader;                      // 0x68
	SPtr<VMAppDomain> AppDomain;                           // 0x70
};

// Reports the open event of the loaded content to its listeners.
void LoaderInfo::ExecuteOpenEvent_1421c6f10()  // src: PC_PDB_2019 0x1421c6f10
{
	ASString evtName(pVM->pGlobalCtxt->pStringManager->pOpenEventName);
	if (fl_events_EventDispatcher_HasEventHandler(this, evtName, false)) {
		SPtr<fl_events::Event> efe = fl_events_EventDispatcher_CreateEventObject(evtName, false, false);
		efe->pTarget.SetPtr(this);
		DispatchSingleEvent(efe, false);
	}
}

}  // namespace fl_display

}  // namespace Instances

}  // namespace AS3

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1421c6f10

// @f4 0x1421c7090
// Scaleform::GFx::AS3::Instances::fl_net::Socket::ExecuteSocketDataEvent   as3_obj_net_socket.cpp:1085
namespace f4m_1421c70a0 {
// src: PC_PDB_2019 0x1421c70a0
// Socket::ExecuteSocketDataEvent: send a "socketData" progress event to the listeners.

namespace Scaleform {
namespace GFx {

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
    ASStringNode* pNextAlloc;
    int RefCount;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

enum BuiltinType
{
    AS3Builtin_socketData = 85
};

class StringManager
{
public:
    ASString GetBuiltin(BuiltinType t) const { return ASString(Builtins[t]); }

    ASStringNode* Builtins[AS3Builtin_socketData + 1];
};

class VM
{
public:
    StringManager& GetStringManager() const { return *pStringManager; }

    void* pVTable;
    char unk08[0x2d0 - 0x08];
    StringManager* pStringManager;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    char unk00[0x80];
    VM* pVM;
};

template <int Stat>
class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();

    void Release() const
    {
        if ((RefCount & 0x3fffff) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

public:
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned int RefCount;
};

namespace Instances {
namespace fl {

class Object : public RefCountBaseGC<328>
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    Traits* pTraits;
};

}
}

template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) == 0)
                pObject->Release();
        }
    }

    SPtr& SetPtr(T* p);
    SPtr& operator=(T* p) { return SetPtr(p); }
    T* operator->() const { return pObject; }
    T* GetPtr() const { return pObject; }

    T* pObject;
};

namespace Instances {
namespace fl_events {

class Event : public fl::Object
{
public:
    char unk30[0x50 - 0x30];
    SPtr<fl::Object> Target;
};

class ProgressEvent : public Event
{
public:
    char unk58[0x60 - 0x58];
    unsigned __int64 BytesLoaded;
    unsigned __int64 BytesTotal;
};

class EventDispatcher : public fl::Object
{
public:
    bool HasEventHandler(const ASString& type, bool useCapture) const;
    SPtr<ProgressEvent> CreateProgressEventObject(const ASString& type);

protected:
    bool DispatchSingleEvent(Event* evt, bool inCapture);

public:
    char unk30[0x58 - 0x30];
};

}

namespace fl_net {

class Socket : public fl_events::EventDispatcher
{
public:
    void ExecuteSocketDataEvent(unsigned long bytesLoaded, unsigned long totalBytes);
};

void Socket::ExecuteSocketDataEvent(unsigned long bytesLoaded, unsigned long totalBytes)
{
    ASString evtName(GetVM().GetStringManager().GetBuiltin(AS3Builtin_socketData));
    if (HasEventHandler(evtName, false))
    {
        SPtr<fl_events::ProgressEvent> efe = CreateProgressEventObject(evtName);
        efe->Target = this;
        efe->BytesLoaded = bytesLoaded;
        efe->BytesTotal = totalBytes;
        DispatchSingleEvent(efe.GetPtr(), false);
    }
}

}
}
}
}
}
}   // namespace f4m_1421c70a0

// @f4 0x1421c7b10
// Scaleform::GFx::AS3::InstanceTraits::fl_net::SharedObject::MakeObject   as3_obj_net_sharedobject.cpp:720
namespace f4m_1421c7b20 {
extern const void* DAT_142ec7ea0[];

namespace Scaleform
{
    class String
    {
    public:
        String();

        void* pData;
    };

    namespace GFx
    {
        namespace AS3
        {
            class Object
            {
            public:
                const void* const* vtable;
            };

            class Value
            {
            public:
                void Pick(Object* apObject);

                unsigned long Flags;
                void* Bonus;
                void* value[2];
            };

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

                namespace fl_net
                {
                    class SharedObject;
                }
            }

            namespace Instances
            {
                namespace fl_net
                {
                    class SharedObjectBase;
                }

                namespace fl_events
                {
                    class EventDispatcher : public Object
                    {
                        friend class fl_net::SharedObjectBase;

                    protected:
                        EventDispatcher(InstanceTraits::Traits& t);

                    public:
                        void* unk08[10];
                    };
                }

                namespace fl_net
                {
                    // The dispatcher part of a SharedObject: its own vtable and the cleared data pointer.
                    class SharedObjectBase : public fl_events::EventDispatcher
                    {
                    public:
                        SharedObjectBase(InstanceTraits::Traits& t) : fl_events::EventDispatcher(t)
                        {
                            vtable = DAT_142ec7ea0;
                            pData = 0;
                        }

                        void* pData;
                    };

                    class SharedObject : public SharedObjectBase
                    {
                    public:
                        SharedObject(InstanceTraits::Traits& t) : SharedObjectBase(t) {}

                        String Name;
                        String LocalPath;
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_events
                {
                    class EventDispatcher : public Traits
                    {
                    public:
                        virtual void MakeObject(Value& result, Traits& t);
                    };
                }

                namespace fl_net
                {
                    class SharedObject : public fl_events::EventDispatcher
                    {
                    public:
                        virtual void MakeObject(Value& result, Traits& t);
                    };
                }
            }
        }
    }
}

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1421c7b20
void InstanceTraits::fl_net::SharedObject::MakeObject(Value& result, InstanceTraits::Traits& t)
{
    result.Pick(new (t.Alloc()) Instances::fl_net::SharedObject(t));
}
}   // namespace f4m_1421c7b20

// @f4 0x1421c7c00
// Scaleform::GFx::AS3::InstanceTraits::fl_net::URLLoader::MakeObject   as3_obj_net_urlloader.cpp:254
namespace f4m_1421c7c10 {
extern "C++" {
extern const void* DAT_142ec8980[];
}

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t RefCount;
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* node) : pNode(node)
    {
        pNode->RefCount++;
    }

    void operator=(const char* str);
};

struct ASStringManagerBlock64 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

class ASStringManager {
public:
    ASStringManagerBlock64 unk00;
    ASStringNode EmptyStringNode;

    ASStringNode* GetEmptyStringNode()
    {
        return &EmptyStringNode;
    }
};

namespace AS3 {

class Object;

class StringManager {
public:
    ASStringManagerBlock64 unk000;
    ASStringManagerBlock64 unk040;
    ASStringManagerBlock64 unk080;
    ASStringManagerBlock64 unk0c0;
    ASStringManagerBlock64 unk100;
    ASStringManagerBlock64 unk140;
    ASStringManagerBlock64 unk180;
    ASStringManagerBlock64 unk1c0;
    uint64_t unk200;
    ASStringManager* pStrMgr;

    ASString CreateEmptyString()
    {
        return ASString(pStrMgr->GetEmptyStringNode());
    }
};

class VM {
public:
    uint64_t unk00;
    uint64_t unk08;
    StringManager* pStringManager;
};

class Value {
public:
    void Pick(Object* obj);
};

class Traits {
public:
    ASStringManagerBlock64 unk00;
    ASStringManagerBlock64 unk40;
    VM* pVM;

    void* Alloc() const;
};

namespace InstanceTraits {

class Traits : public AS3::Traits {
};

namespace fl_events {
class EventDispatcher : public InstanceTraits::Traits {
};
}

namespace fl_net {
class URLLoader : public fl_events::EventDispatcher {
public:
    virtual void MakeObject(Value& result, InstanceTraits::Traits& t);
};
}

} // namespace InstanceTraits

class Object {
public:
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    InstanceTraits::Traits* pTraits;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;

    StringManager& GetStringManager() const
    {
        return *pTraits->pVM->pStringManager;
    }
};

namespace Instances {

namespace fl_events {
class EventDispatcher : public Object {
protected:
    EventDispatcher(InstanceTraits::Traits& t);
};
}

namespace fl_net {
class URLLoader : public fl_events::EventDispatcher {
public:
    uint64_t unk58;
    uint32_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    ASString DataFormat;

    URLLoader(InstanceTraits::Traits& t)
        : fl_events::EventDispatcher(t)
        , unk58((vtable = DAT_142ec8980, 0))
        , unk60(0)
        , unk68(0)
        , DataFormat(GetStringManager().CreateEmptyString())
    {
        DataFormat = "text";
    }
};

template <class T>
class Pickable {
public:
    explicit Pickable(T* object) : pObject(object) {}

    T* GetPtr() const { return pObject; }

private:
    T* pObject;
};
}

} // namespace Instances

namespace InstanceTraits {
namespace fl_net {

inline Instances::fl_net::Pickable<Instances::fl_net::URLLoader> MakeInstance(InstanceTraits::Traits& trait)
{
    typedef Instances::fl_net::URLLoader Loader;
    return Instances::fl_net::Pickable<Loader>(::new (trait.Alloc()) Loader(trait));
}

// src: PC_PDB_2019 0x1421c7c10
void URLLoader::MakeObject(Value& result, InstanceTraits::Traits& t)
{
    result.Pick(MakeInstance(t).GetPtr());
}

} // namespace fl_net
} // namespace InstanceTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421c7c10

// @f4 0x1421c7e60
// Scaleform::GFx::AS3::ASSharedObjectLoader::PushArray   as3_obj_net_sharedobject.cpp:105
namespace f4m_1421c7e70 {
// src: PC_PDB_2019 0x1421c80f0 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, constructor)
    class StringDataPtr
    {
    public:
        StringDataPtr(const char* chars, unsigned __int64 length) : pStr(chars), Size(length) {}

        const char* pStr;
        unsigned __int64 Size;
    };

    // src: PDB 1.10.155 (members, HeapType, GetData, ToCStr, GetLength)
    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            unsigned __int64 Size;
            long RefCount;
            char Data[1];
        };

        union DataDescUnion
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
            uint8_t unknown000[0x8];
        };

        DataDesc* GetData() const
        {
            DataDescUnion bits;
            bits.pData = pData;
            bits.HeapTypeBits = bits.HeapTypeBits & ~(unsigned __int64)HT_Mask;
            return bits.pData;
        }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetLength() const;

        union
        {
            DataDesc* pData;
            uint8_t unknown000[0x8];
        };
    };

    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (Construct)
    template <class Elem>
    class ConstructorMov
    {
    public:
        static void Construct(void* where, const Elem& copyFrom) { ::new (where) Elem(copyFrom); }
    };

    // src: PDB 1.10.155 (base)
    template <class Elem, int StatId>
    struct AllocatorGH : ConstructorMov<Elem>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class Elem, class ElemAllocator, class CapacityPolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* heapOwner, unsigned __int64 capacity);

        void ResizeNoConstruct(const void* heapOwner, unsigned __int64 count)
        {
            unsigned __int64 currentSize = Size;
            if (count < currentSize)
            {
                if (count < (Policy.GetCapacity() >> 1))
                {
                    Reserve(heapOwner, count);
                }
            }
            else if (count > Policy.GetCapacity())
            {
                Reserve(heapOwner, count + (count >> 2));
            }
            Size = count;
        }

        Elem* Data;
        unsigned __int64 Size;
        CapacityPolicy Policy;
    };

    // src: PDB 1.10.155 (base, PushBack)
    template <class Elem, class ElemAllocator, class CapacityPolicy>
    struct ArrayData : ArrayDataBase<Elem, ElemAllocator, CapacityPolicy>
    {
        void PushBack(const Elem& item)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            ElemAllocator::Construct(this->Data + this->Size - 1, item);
        }
    };

    // src: PDB 1.10.155 (member, PushBack, Back)
    template <class Elem, int StatId, class CapacityPolicy>
    class Array
    {
    public:
        void PushBack(const Elem& item) { Data.PushBack(item); }
        Elem& Back() { return Data.Data[Data.Size - 1]; }

        ArrayData<Elem, AllocatorGH<Elem, StatId>, CapacityPolicy> Data;
    };

    // src: PDB 1.10.155 (member, constructor, GetPtr)
    template <class Elem>
    class Pickable
    {
    public:
        explicit Pickable(Elem* ptr) : pV(ptr) {}

        Elem* GetPtr() const { return pV; }

        Elem* pV;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (layout)
        class SharedObjectVisitor
        {
        public:
            virtual ~SharedObjectVisitor();

            uint8_t unknown008[0x8];
        };

        namespace AS3
        {
            template <int StatId> class RefCountCollector;

            namespace Abc
            {
                // src: PDB 1.10.155 (enum)
                enum MultinameKind
                {
                };
            }

            // src: PDB 1.10.155 (member, constructor, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}

                bool Result;
            };

            template <int StatId> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, members, Release, IsRefCntZero, Decrement)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* collector,
                                             void (*visit)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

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

            // src: PDB 1.10.155 (member, constructors, destructor, Release, GetPtr, conversion)
            template <class Elem>
            class SPtr
            {
            public:
                SPtr(Pickable<Elem> picked) : pObject(picked.GetPtr()) {}
                ~SPtr() { Release(); }

                Elem* GetPtr() const { return pObject; }
                operator Elem*() const { return pObject; }

                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<Elem*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                Elem* pObject;
            };

            class Multiname;
            class Value;
            class VM;
            class WeakProxy;

            // src: PDB 1.10.155 (base, virtual slot 3, layout)
            class Object : public GASRefCountBase
            {
            public:
                virtual CheckResult SetProperty(const Multiname& name, const Value& newValue);

                uint8_t unknown028[0x18];
            };

            // src: PDB 1.10.155 (members, constructor, destructor, AssignUnsafe, release helpers)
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

                template <class Held>
                explicit Value(const SPtr<Held>& held) : Flags(kUndefined)
                {
                    AssignUnsafe(held.GetPtr());
                }
                ~Value() { Release(); }

                void AssignUnsafe(Object* obj);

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

            // src: PDB 1.10.155 (members, constructor)
            class Multiname
            {
            public:
                Multiname(const VM& vm, const StringDataPtr& text);

                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            namespace Impl
            {
                // src: PDB 1.10.155 (PushBack)
                class SparseArray
                {
                public:
                    void PushBack(const Value& item);
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class Object : public AS3::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, member, PushBack)
                    class Array : public Object
                    {
                    public:
                        void PushBack(const Value& item) { SA.PushBack(item); }

                        Impl::SparseArray SA;
                    };
                }
            }

            // src: PDB 1.10.155 (MakeArray)
            class VM
            {
            public:
                Pickable<Instances::fl::Array> MakeArray() const;
            };

            // src: PDB 1.10.155 (base, members, Begin, PushObject)
            class ASSharedObjectLoader : public GFx::SharedObjectVisitor
            {
            public:
                virtual void Begin();
                virtual void PushArray(const String& name);

                VM* pVM;
                Instances::fl::Object* pData;
                Array<Instances::fl::Object*, 2, ArrayDefaultPolicy> ObjectStack;
                bool bArrayIsTop;
            };

            // src: PC_PDB_2019 0x1421c7e70
            // a new empty array goes into the array or under the given name of the object on top, then on the stack
            void ASSharedObjectLoader::PushArray(const String& name)
            {
                AS3::Object* top = ObjectStack.Back();
                SPtr<Instances::fl::Array> newObject = pVM->MakeArray();

                if (bArrayIsTop)
                {
                    Instances::fl::Array* topArray = static_cast<Instances::fl::Array*>(top);
                    topArray->PushBack(Value(newObject));
                }
                else
                {
                    top->SetProperty(Multiname(*pVM, StringDataPtr(name.ToCStr(), name.GetLength())), Value(newObject))
                        .DoNotCheck();
                }

                bArrayIsTop = true;
                ObjectStack.PushBack(newObject);
            }
        }
    }
}
}   // namespace f4m_1421c7e70

// @f4 0x1421c80e0
// Scaleform::GFx::AS3::ASSharedObjectLoader::PushObject   as3_obj_net_sharedobject.cpp:78
namespace f4m_1421c80f0 {
// src: PC_PDB_2019 0x1421c80f0 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, constructor)
    class StringDataPtr
    {
    public:
        StringDataPtr(const char* chars, unsigned __int64 length) : pStr(chars), Size(length) {}

        const char* pStr;
        unsigned __int64 Size;
    };

    // src: PDB 1.10.155 (members, HeapType, GetData, ToCStr, GetLength)
    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            unsigned __int64 Size;
            long RefCount;
            char Data[1];
        };

        union DataDescUnion
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
            uint8_t unknown000[0x8];
        };

        DataDesc* GetData() const
        {
            DataDescUnion bits;
            bits.pData = pData;
            bits.HeapTypeBits = bits.HeapTypeBits & ~(unsigned __int64)HT_Mask;
            return bits.pData;
        }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetLength() const;

        union
        {
            DataDesc* pData;
            uint8_t unknown000[0x8];
        };
    };

    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (Construct)
    template <class Elem>
    class ConstructorMov
    {
    public:
        static void Construct(void* where, const Elem& copyFrom) { ::new (where) Elem(copyFrom); }
    };

    // src: PDB 1.10.155 (base)
    template <class Elem, int StatId>
    struct AllocatorGH : ConstructorMov<Elem>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class Elem, class ElemAllocator, class CapacityPolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* heapOwner, unsigned __int64 capacity);

        void ResizeNoConstruct(const void* heapOwner, unsigned __int64 count)
        {
            unsigned __int64 currentSize = Size;
            if (count < currentSize)
            {
                if (count < (Policy.GetCapacity() >> 1))
                {
                    Reserve(heapOwner, count);
                }
            }
            else if (count > Policy.GetCapacity())
            {
                Reserve(heapOwner, count + (count >> 2));
            }
            Size = count;
        }

        Elem* Data;
        unsigned __int64 Size;
        CapacityPolicy Policy;
    };

    // src: PDB 1.10.155 (base, PushBack)
    template <class Elem, class ElemAllocator, class CapacityPolicy>
    struct ArrayData : ArrayDataBase<Elem, ElemAllocator, CapacityPolicy>
    {
        void PushBack(const Elem& item)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            ElemAllocator::Construct(this->Data + this->Size - 1, item);
        }
    };

    // src: PDB 1.10.155 (member, PushBack, Back)
    template <class Elem, int StatId, class CapacityPolicy>
    class Array
    {
    public:
        void PushBack(const Elem& item) { Data.PushBack(item); }
        Elem& Back() { return Data.Data[Data.Size - 1]; }

        ArrayData<Elem, AllocatorGH<Elem, StatId>, CapacityPolicy> Data;
    };

    // src: PDB 1.10.155 (member, constructor, GetPtr)
    template <class Elem>
    class Pickable
    {
    public:
        explicit Pickable(Elem* ptr) : pV(ptr) {}

        Elem* GetPtr() const { return pV; }

        Elem* pV;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (layout)
        class SharedObjectVisitor
        {
        public:
            virtual ~SharedObjectVisitor();

            uint8_t unknown008[0x8];
        };

        namespace AS3
        {
            template <int StatId> class RefCountCollector;

            namespace Abc
            {
                // src: PDB 1.10.155 (enum)
                enum MultinameKind
                {
                };
            }

            // src: PDB 1.10.155 (member, constructor, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}

                bool Result;
            };

            template <int StatId> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, members, Release, IsRefCntZero, Decrement)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* collector,
                                             void (*visit)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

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

            // src: PDB 1.10.155 (member, constructors, destructor, Release, GetPtr, conversion)
            template <class Elem>
            class SPtr
            {
            public:
                SPtr(Pickable<Elem> picked) : pObject(picked.GetPtr()) {}
                ~SPtr() { Release(); }

                Elem* GetPtr() const { return pObject; }
                operator Elem*() const { return pObject; }

                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<Elem*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                Elem* pObject;
            };

            class Multiname;
            class Value;
            class VM;
            class WeakProxy;

            // src: PDB 1.10.155 (base, virtual slot 3, layout)
            class Object : public GASRefCountBase
            {
            public:
                virtual CheckResult SetProperty(const Multiname& name, const Value& newValue);

                uint8_t unknown028[0x18];
            };

            // src: PDB 1.10.155 (members, constructor, destructor, AssignUnsafe, release helpers)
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

                template <class Held>
                explicit Value(const SPtr<Held>& held) : Flags(kUndefined)
                {
                    AssignUnsafe(held.GetPtr());
                }
                ~Value() { Release(); }

                void AssignUnsafe(Object* obj);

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

            // src: PDB 1.10.155 (members, constructor)
            class Multiname
            {
            public:
                Multiname(const VM& vm, const StringDataPtr& text);

                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            namespace Impl
            {
                // src: PDB 1.10.155 (PushBack)
                class SparseArray
                {
                public:
                    void PushBack(const Value& item);
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class Object : public AS3::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, member, PushBack)
                    class Array : public Object
                    {
                    public:
                        void PushBack(const Value& item) { SA.PushBack(item); }

                        Impl::SparseArray SA;
                    };
                }
            }

            // src: PDB 1.10.155 (MakeObject)
            class VM
            {
            public:
                Pickable<Instances::fl::Object> MakeObject() const;
            };

            // src: PDB 1.10.155 (base, members, Begin, PushObject)
            class ASSharedObjectLoader : public GFx::SharedObjectVisitor
            {
            public:
                virtual void Begin();
                virtual void PushObject(const String& name);

                VM* pVM;
                Instances::fl::Object* pData;
                Array<Instances::fl::Object*, 2, ArrayDefaultPolicy> ObjectStack;
                bool bArrayIsTop;
            };

            // a new empty object goes into the array or under the given name of the object on top, then on the stack
            void ASSharedObjectLoader::PushObject(const String& name)
            {
                AS3::Object* top = ObjectStack.Back();
                SPtr<Instances::fl::Object> newObject = pVM->MakeObject();

                if (bArrayIsTop)
                {
                    Instances::fl::Array* topArray = static_cast<Instances::fl::Array*>(top);
                    topArray->PushBack(Value(newObject));
                }
                else
                {
                    top->SetProperty(Multiname(*pVM, StringDataPtr(name.ToCStr(), name.GetLength())), Value(newObject))
                        .DoNotCheck();
                }

                bArrayIsTop = false;
                ObjectStack.PushBack(newObject);
            }
        }
    }
}
}   // namespace f4m_1421c80f0

// @f4 0x1421c86e0
// Scaleform::GFx::AS3::Instances::fl_net::URLLoader::SetBinaryData   as3_obj_net_urlloader.cpp:199
namespace f4m_1421c86f0 {
// src: PC_PDB_2019 0x1421c86f0

namespace Scaleform {

template <class T, int SID, class Policy>
class ArrayPOD
{
public:
    const T* GetDataPtr() const { return pData; }
    size_t GetSize() const { return Size; }

private:
    T* pData;       // 0x00
    size_t Size;    // 0x08
    Policy PolicyData;
};

struct ArrayDefaultPolicy
{
};

namespace GFx { namespace AS3 {

class ASVM;
class VMAppDomain;
class Object;
class Class;
class Value;
class RefCountBaseGC;

// A string that carries its own length, the form a class lookup takes.
struct StringDataPtr
{
    StringDataPtr(const char* str, size_t size) : pStr(str), Size(size) {}

    const char* pStr;   // 0x00
    size_t Size;        // 0x08
};

// Base of every reference-counted ActionScript object. The low 22 bits of RefCount hold
// the count, the upper bits the collector state.
class RefCountBaseGC
{
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }

    void* vfptr;        // 0x00
    void* unk08;        // 0x08
    void* unk10;        // 0x10
    void* unk18;        // 0x18
    unsigned RefCount;  // 0x20
    unsigned unk24;     // 0x24
};

// Common base of the trait objects; the VM pointer is the field this unit needs.
class Traits
{
public:
    void* vfptr;        // 0x00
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
    ASVM* pVM;          // 0x80
};

class Object : public RefCountBaseGC
{
public:
    Traits* pTraits;    // 0x28
};

class Class : public Object
{
};

// The virtual machine keeps the application domain it resolves classes in.
class ASVM
{
    unsigned char m_state[0x1a0];

public:
    VMAppDomain* pAppDomain;    // 0x1a0
};

class Value
{
public:
    unsigned Flags;     // 0x00
    uint64_t Data0;     // 0x08
    uint64_t Data1;     // 0x10
    uint64_t Data2;     // 0x18
};

void AS3_RefCountBaseGC_ReleaseInternal(Object* object);

// A counted reference to an ActionScript object. The pointer's low bit marks a static
// instance, so dropping such a reference only clears the bit.
template <class T>
class SPtr
{
public:
    SPtr() : pPtr(0) {}
    SPtr(T* p) : pPtr(p) { if (pPtr) pPtr->AddRef(); }
    ~SPtr() { Release(); }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

private:
    void Release()
    {
        T* p = pPtr;
        if (p)
        {
            if ((uintptr_t)p & 1)
                pPtr = (T*)((uintptr_t)p - 1);
            else if (p->RefCount & 0x3fffff)
            {
                p->RefCount = p->RefCount - 1;
                AS3_RefCountBaseGC_ReleaseInternal(p);
            }
        }
    }

    T* pPtr;
};

namespace Instances { namespace fl_events {

class EventDispatcher : public Object
{
public:
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
};

}}

namespace Instances { namespace fl_net {

class URLLoader : public fl_events::EventDispatcher
{
public:
    void SetBinaryData(const Scaleform::ArrayPOD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>& binaryData);

    unsigned bytesLoaded;   // 0x58
    unsigned bytesTotal;    // 0x5C
    Value data;             // 0x60
};

}}

Class* AS3_VM_GetClass(ASVM* vm, const StringDataPtr& name, VMAppDomain& appDomain);
bool AS3_ASVM_constructInstance(ASVM* vm, SPtr<Object>& instance, Object* pClass, unsigned argc, const Value* argv);
void fl_utils_ByteArray_Set(Object* byteArray, const void* pData, size_t size);
void AS3_Value_Assign(Value* value, Object* object);

namespace Instances { namespace fl_net {

void URLLoader::SetBinaryData(const Scaleform::ArrayPOD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>& binaryData)
{
    ASVM* vm = pTraits->pVM;

    SPtr<Class> pClass = AS3_VM_GetClass(vm, StringDataPtr("flash.utils.ByteArray", 21), *vm->pAppDomain);

    SPtr<Object> arrObj;
    if (AS3_ASVM_constructInstance(vm, arrObj, pClass, 0, 0))
    {
        fl_utils_ByteArray_Set(arrObj.GetPtr(), binaryData.GetDataPtr(), binaryData.GetSize());
        AS3_Value_Assign(&data, arrObj.GetPtr());
    }
}

}}

}}}
}   // namespace f4m_1421c86f0

// @f4 0x1421c8aa0
// Scaleform::GFx::AS3::Instances::fl_net::URLLoader::SetVariablesDataString   as3_obj_net_urlloader.cpp:172
namespace f4m_1421c8ab0 {
// src: PC_PDB_2019 0x1421c8ab0 (function name, class names)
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
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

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

        // src: PDB 1.10.155 (CreateStringNode, CreateString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* str);

            ASString CreateString(const char* str) { return ASString(CreateStringNode(str)); }
        };

        // src: PDB 1.10.155 (members, CreateString)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const char* str) const { return pStringManager->CreateString(str); }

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

            class VM;
            class VMAppDomain;
            class WeakProxy;

            // src: PDB 1.10.155 (member, AddRef, Release, ReleaseInternal)
            template <int Id>
            class RefCountBaseGC
            {
            public:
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
                uint8_t unknown000[0x20];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (member, constructor, destructor, AddRef, Release, GetPtr, operator->, conversion)
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* p = 0) : pObject(p) { AddRef(); }
                ~SPtr() { Release(); }

                T* GetPtr() const { return pObject; }
                T* operator->() const { return pObject; }
                operator T*() const { return pObject; }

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

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class Traits;

            // src: PDB 1.10.155 (members, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const;

                uint8_t unknown024[0x4];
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

                uint8_t unknown024[0x5c];
                VM* pVM;
            };

            inline VM& Object::GetVM() const { return pTraits->GetVM(); }

            // src: PDB 1.10.155 (members, KindType, constructor, destructor, operator=, Assign, release helpers)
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

                Value& operator=(Object* v)
                {
                    Assign(v);
                    return *this;
                }
                void Assign(Object* v);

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

            // src: PDB 1.10.155 (members, GetStringManager, GetClass, GetCurrentAppDomain)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Class* GetClass(const StringDataPtr& gname, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain.GetPtr(); }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
                uint8_t unknown018[0x188];
                SPtr<VMAppDomain> CurrentDomain;
            };

            // src: PDB 1.10.155 (ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv)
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

                namespace fl_events
                {
                    // src: PDB 1.10.155 (size)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        uint8_t unknown040[0x18];
                    };
                }

                namespace fl_net
                {
                    class URLVariables : public fl::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, members, SetVariablesDataString)
                    class URLLoader : public fl_events::EventDispatcher
                    {
                    public:
                        void SetVariablesDataString(const char* source);

                        unsigned long bytesLoaded;
                        unsigned long bytesTotal;
                        Value data;
                    };

                    // the variables class built from the text and kept as the loader's data
                    void URLLoader::SetVariablesDataString(const char* source)
                    {
                        ASVM& machine = static_cast<ASVM&>(GetVM());

                        SPtr<AS3::Object> varsClass = machine.GetClass("flash.net.URLVariables", machine.GetCurrentAppDomain());

                        ASString text(GetVM().GetStringManager().CreateString(source));
                        Value arg(text);
                        SPtr<URLVariables> vars;
                        if (machine.ConstructInstance(vars, varsClass, 1, &arg))
                        {
                            data = vars.GetPtr();
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421c8ab0

// @f4 0x1421c8cf0
// Scaleform::GFx::AS3::Instances::fl_net::Socket::ThrowIOError   as3_obj_net_socket.cpp:1052
namespace f4m_1421c8d00 {
namespace Scaleform
{
	typedef unsigned long UInt32;

	namespace GFx
	{
		namespace AS3
		{
			class VMAppDomain;
			class Value;
			void AS3_Value_ReleaseInternal(Value* v); // Value::ReleaseInternal

			namespace Instances
			{
				namespace fl_net
				{
					class Socket;
				}
			}

			class Value
			{
			public:
				enum KindType
				{
					kUndefined = 0,
					kString = 10,
					kObject = 12,
					kThunkFunction = 15
				};

				Value() : Flags(kUndefined), Bonus(0) {}
				~Value()
				{
					if (IsRefCounted())
						Release();
				}

				KindType GetKind() const { return (KindType)(Flags & 0x1f); }
				bool IsRefCounted() const { return GetKind() > 9; }
				bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
				bool IsUndefined() const { return GetKind() == kUndefined; }
				bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
				bool IsNull() const { return (IsObject() || GetKind() == kString) && value.VP == 0; }
				bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

				void Assign(const Value& other);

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

			class VM
			{
				friend class Instances::fl_net::Socket;

			public:
				bool IsException() const { return HandleException; }
				void Throw(const Value& e)
				{
					HandleException = true;
					ExceptionObj.Assign(e);
				}
				VMAppDomain& GetFrameAppDomain() const { return *FrameAppDomain; }

			private:
				bool Construct(const char* gname, VMAppDomain& appDomain, Value& result, unsigned argc = 0, const Value* argv = 0, bool extCall = false);

				char pad00[0xa8];
				bool HandleException;
				Value ExceptionObj;
				char padD0[0x1a0 - 0xd0];
				VMAppDomain* FrameAppDomain;
			};

			class Traits
			{
			public:
				VM& GetVM() const { return *pVM; }

				char pad00[0x80];
				VM* pVM;
			};

			namespace Instances
			{
				namespace fl_events
				{
					class EventDispatcher
					{
					public:
						const Traits& GetTraits() const { return *pTraits; }
						VM& GetVM() const { return GetTraits().GetVM(); }

						char pad00[0x28];
						Traits* pTraits;
						char pad30[0x58 - 0x30];
					};
				}

				namespace fl_net
				{
					class Socket : public fl_events::EventDispatcher
					{
					protected:
						void ThrowIOError();

						UInt32 Encoding;
					};

					// src: PC_PDB_2019 0x1421c8d00 (Scaleform 4 AS3_Obj_Net_Socket.cpp)
					void Socket::ThrowIOError()
					{
						Value v;
						VM& vm = GetVM();
						vm.Construct("flash.errors.IOError", vm.GetFrameAppDomain(), v, 0, 0, true);
						if (!vm.IsException() && !v.IsNullOrUndefined())
							GetVM().Throw(v);
					}
				}
			}
		}
	}
}
}   // namespace f4m_1421c8d00

// @f4 0x1421ca730
// Scaleform::GFx::AS3::Instances::fl_net::URLLoader::load   as3_obj_net_urlloader.cpp:75
namespace f4m_1421ca740 {
// src: PC_PDB_2019 0x1421ca740

namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    const char* pData;          // +0x00
    void* pManager;             // +0x08
    ASStringNode* pNextAlloc;   // +0x10
    unsigned long RefCount;     // +0x18
    unsigned long HashFlags;    // +0x1c
    unsigned int Size;          // +0x20

    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode() throw();
};

class ASStringManager
{
public:
    char pad00[0x40];
    ASStringNode EmptyStringNode;
};

class ASConstString
{
public:
    ASStringNode* pNode;

    ASStringNode* ToUpperNode() const throw();
    const char* ToCStr() const { return pNode->pData; }
};

class ASString : public ASConstString
{
public:
    ASString(ASStringNode* pnode)
    {
        pNode = pnode;
        pNode->AddRef();
    }

    ASString(const ASString& other)
    {
        pNode = other.pNode;
        pNode->AddRef();
    }

    ~ASString()
    {
        pNode->Release();
    }

    ASString& operator=(const ASString& other)
    {
        ASStringNode* newNode = other.pNode;
        newNode->AddRef();
        pNode->Release();
        pNode = newNode;
        return *this;
    }

    ASString ToUpper() const
    {
        return ASString(ToUpperNode());
    }
};

namespace AS3 {

class Value
{
public:
    unsigned long Flags;
    unsigned long pad04;
    void* Bonus;
    unsigned long long value[2];
};

class StringManager
{
public:
    char pad00[0x208];
    ASStringManager* pStringManager;

    ASString CreateEmptyString()
    {
        return ASString(&pStringManager->EmptyStringNode);
    }
};

class MovieRoot;

class VM
{
public:
    char pad00[0x10];
    StringManager* StringManagerRef;

    StringManager& GetStringManager() const { return *StringManagerRef; }
};

class ASVM : public VM
{
public:
    char pad18[0x2d0 - 0x18];
    MovieRoot* pMovieRoot;

    MovieRoot* GetMovieRoot() const { return pMovieRoot; }
};

class Traits
{
public:
    char pad00[0x80];
    VM* pVM;

    VM& GetVM() const { return *pVM; }
};

class Object
{
public:
    char pad00[0x28];
    Traits* pTraits;

    Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return GetTraits().GetVM(); }
    StringManager& GetStringManager() const { return GetVM().GetStringManager(); }
};

namespace Instances {
namespace fl {

class Object : public AS3::Object
{
public:
    char pad30[0x40 - 0x30];
};

} // namespace fl

namespace fl_events {

class EventDispatcher : public fl::Object
{
public:
    char pad40[0x58 - 0x40];
};

} // namespace fl_events

namespace fl_net {
class URLRequest;
class URLLoader;
}
} // namespace Instances

class MovieRoot;

} // namespace AS3

class LoadQueueEntry
{
public:
    enum LoadMethod
    {
        LM_None = 0,
        LM_Get  = 1,
        LM_Post = 2
    };
};

namespace AS3 {

namespace Instances {
namespace fl_net {

class URLRequest : public fl::Object
{
public:
    ASString Url;           // +0x40 (64)
    Value DataObj;          // +0x48 (72)
    ASString Method;        // +0x68 (104)
    ASString ContentType;   // +0x70 (112)
    void* Headers;          // +0x78 (120)

    ASString methodGet()
    {
        ASString result = GetStringManager().CreateEmptyString();
        methodGet(result);
        return result;
    }

    void methodGet(ASString& result)
    {
        result = Method;
    }
};

class URLLoader : public fl_events::EventDispatcher
{
public:
    unsigned long bytesLoaded;  // +0x58 (88)
    unsigned long bytesTotal;   // +0x5c (92)
    Value data;                 // +0x60 (96)
    ASString dataFormat;        // +0x80 (128)

    void load(Value const& result, URLRequest* request);
};

} // namespace fl_net
} // namespace Instances

class MovieRoot
{
public:
    void AddNewLoadQueueEntry(Instances::fl_net::URLRequest* request, Instances::fl_net::URLLoader* loader, GFx::LoadQueueEntry::LoadMethod method) throw();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void Scaleform::GFx::AS3::Instances::fl_net::URLLoader::load(
    Scaleform::GFx::AS3::Value const& result,
    Scaleform::GFx::AS3::Instances::fl_net::URLRequest* request)
{
    ASVM& asvm = static_cast<ASVM&>(GetVM());
    MovieRoot* movieRoot = asvm.GetMovieRoot();

    LoadQueueEntry::LoadMethod method = LoadQueueEntry::LM_None;
    ASString methodStr = request->methodGet().ToUpper();
    if (std::strcmp(methodStr.ToCStr(), "GET") == 0)
        method = LoadQueueEntry::LM_Get;
    else if (std::strcmp(methodStr.ToCStr(), "POST") == 0)
        method = LoadQueueEntry::LM_Post;

    movieRoot->AddNewLoadQueueEntry(request, this, method);
}
}   // namespace f4m_1421ca740

// @f4 0x1421ca900
// Scaleform::GFx::AS3::Instances::fl_net::URLRequest::methodGet   as3_obj_net_urlrequest.h:225
namespace f4m_1421ca910 {
namespace Scaleform {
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
    ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->RefCount; }
    ASString(const ASString& o) throw() : pNode(o.pNode) { ++pNode->RefCount; }
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    ASString& operator=(const ASString& o) throw()
    {
        ASStringNode* n = o.pNode;
        ++n->RefCount;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0)
            old->ReleaseNode();
        pNode = n;
        return *this;
    }
    ASStringNode* pNode;
};

namespace AS3 {

struct BuiltinStrings
{
    char pad[0x40];
    ASStringNode node;
};

struct StringManager
{
    char pad[0x208];
    BuiltinStrings* builtins;
};

class VM
{
public:
    char pad0[0x10];
    StringManager* StringManagerRef;
};

class Traits
{
public:
    char pad[0x80];
    VM* pVM;
};

namespace Instances { namespace fl_net {

class URLRequest
{
public:
    char pad[0x28];
    Traits* pTraits;
    char pad2[0x68 - 0x30];
    ASString Method;
    ASString methodGet();
};

// src: PC_PDB_2019 0x1421ca910
ASString URLRequest::methodGet()
{
    ASString result(&pTraits->pVM->StringManagerRef->builtins->node);
    result = Method;
    return result;
}

} }

} } }
}   // namespace f4m_1421ca910

