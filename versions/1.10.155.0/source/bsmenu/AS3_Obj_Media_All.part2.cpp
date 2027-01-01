#include "f4_common.h"
#include <stdint.h>

// @f4 0x1423b96a0
// Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_media::Sound,8,Scaleform::GFx::AS3::Value,double,long,Scaleform::GFx::AS3::Instances::fl_media::SoundTransform *>::Func   as3_marshalling.h:2671
namespace f4m_1423b96b0 {
struct CheckResult_1423b96b0 { bool result; };
struct Value_1423b96b0;
struct VM_1423b96b0;
extern CheckResult_1423b96b0* AS3_Value_Convert2Number(const Value_1423b96b0* val, CheckResult_1423b96b0* cr, double& out);
extern CheckResult_1423b96b0* AS3_Value_Convert2Int32(const Value_1423b96b0* val, CheckResult_1423b96b0* cr, int32_t& out);
extern void AS3_Impl_CoerceInternal(VM_1423b96b0* vm, const void* ti, Value_1423b96b0* dst, const Value_1423b96b0* src);
extern uint8_t AS3_fl_media_SoundTransformTI[];
extern void AS3_Value_ReleaseWeakRef(Value_1423b96b0* val);
extern void AS3_Value_ReleaseInternal(Value_1423b96b0* val);

struct VU_1423b96b0 {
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
    __forceinline VU_1423b96b0() {}
};

struct Value_1423b96b0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1423b96b0 value;
    __forceinline Value_1423b96b0() : flags(0), bonus(0) {}
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline ~Value_1423b96b0() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                AS3_Value_ReleaseWeakRef(this);
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

struct VM_1423b96b0 {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA_1423b96b0 { uint64_t a; };
struct BaseB_1423b96b0 { uint64_t b; };
struct Target_1423b96b0 : BaseA_1423b96b0, BaseB_1423b96b0 {};

typedef void (Target_1423b96b0::*MethodPtr_1423b96b0)(Value_1423b96b0&, double, int32_t, void*);
extern MethodPtr_1423b96b0 AS3_ThunkFunc3_Method;

struct UnboxBase_1423b96b0 {
    VM_1423b96b0* vm;
    Value_1423b96b0* result;
    __forceinline UnboxBase_1423b96b0(VM_1423b96b0& v, Value_1423b96b0& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1_1423b96b0 : UnboxBase_1423b96b0 {
    double a1;

    __forceinline UnboxArgV1_1423b96b0(VM_1423b96b0& v, Value_1423b96b0& res, uint32_t argc, const Value_1423b96b0* argv, double d1)
        : UnboxBase_1423b96b0(v, res), a1(d1) {
        if (argc > 0) {
            CheckResult_1423b96b0 cr; AS3_Value_Convert2Number(&argv[0], &cr, a1);
        }
    }
};
struct UnboxArgV2_1423b96b0 : UnboxArgV1_1423b96b0 {
    int32_t a2;

    __forceinline UnboxArgV2_1423b96b0(VM_1423b96b0& v, Value_1423b96b0& res, uint32_t argc, const Value_1423b96b0* argv, double d1, int32_t d2)
        : UnboxArgV1_1423b96b0(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_1423b96b0 cr; AS3_Value_Convert2Int32(&argv[1], &cr, a2);
        }
    }
};
struct UnboxArgV3_1423b96b0 : UnboxArgV2_1423b96b0 {
    void* a3;

    __forceinline UnboxArgV3_1423b96b0(VM_1423b96b0& v, Value_1423b96b0& res, uint32_t argc, const Value_1423b96b0* argv, double d1, int32_t d2, void* d3)
        : UnboxArgV2_1423b96b0(v, res, argc, argv, d1, d2), a3(d3) {
        if (!v.handleException && argc > 2) {
            Value_1423b96b0 tmp;
            AS3_Impl_CoerceInternal(&v, AS3_fl_media_SoundTransformTI, &tmp, &argv[2]);
            a3 = tmp.value.vptr.p1;
        }
    }
};

struct ThunkInfo_1423b96b0 {};

struct ThunkFunc3_1423b96b0 {
    static void Func(const ThunkInfo_1423b96b0& ti, VM_1423b96b0& vm, const Value_1423b96b0& _this, Value_1423b96b0& result, uint32_t argc, const Value_1423b96b0* argv);
};

// src: PC_PDB_2019 0x1423b96b0
void ThunkFunc3_1423b96b0::Func(const ThunkInfo_1423b96b0& ti, VM_1423b96b0& vm, const Value_1423b96b0& _this, Value_1423b96b0& result, uint32_t argc, const Value_1423b96b0* argv) {
    Target_1423b96b0* obj = (Target_1423b96b0*)_this.value.vptr.p1;
    UnboxArgV3_1423b96b0 args(vm, result, argc, argv, 0.0, 0, 0);
    if (!vm.handleException) {
        (obj->*AS3_ThunkFunc3_Method)(*args.result, args.a1, args.a2, args.a3);
    }
}
}   // namespace f4m_1423b96b0

// @f4 0x1423bbf70
// Scaleform::GFx::AS3::Instances::fl_media::Sound::id3Get   as3_obj_media_sound.cpp:214
namespace f4m_1423bbf80 {
// fl_media_Sound_id3Get: a script object's method that is not implemented: it returns an empty object pointer and prints a
// warning (kind 2) through the output of the object's machine. The object, its type, the machine, its output and the
// object pointer are private stand-ins in own words, with untouched fields named by offset.

struct MessageOutput
{
    virtual void unknown000();
    virtual void unknown008(int kind, const char* text);
};

struct ScriptMachine
{
    uint8_t unknown00[0x20];
    MessageOutput* output;
};

struct ScriptType
{
    uint8_t unknown00[0x80];
    ScriptMachine* machine;
};

// A counted pointer to a script object; empty here.
struct ObjectPointer
{
    ObjectPointer() : object(0) {}
    ~ObjectPointer();

    void* object;
};

struct ScriptObject
{
    ObjectPointer fl_media_Sound_id3Get();

    uint8_t unknown00[0x28];
    ScriptType* type;
};

ObjectPointer ScriptObject::fl_media_Sound_id3Get()
{
    ObjectPointer result;
    type->machine->output->unknown008(2, "The method Sound::id3Get() is not implemented\n");
    return result;
}
}   // namespace f4m_1423bbf80
