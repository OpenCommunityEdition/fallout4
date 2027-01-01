#include "f4_common.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141c24610
// NiBlendTransformInterpolator::CreateClone   niblendtransforminterpolator.cpp:287
namespace f4m_141c24620 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142e1e178[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiBlendInterpolator_ctor(void* mem);
void NiBlendInterpolator_CopyMembers(void* self, void* prop, void* arg);
}

struct _141c24620_Tls {
    uint32_t prev;
    _141c24620_Tls(uint32_t v) : prev(etMemContextS) {
        etMemContextS = v;
    }
    ~_141c24620_Tls() {
        etMemContextS = prev;
    }
};

struct _141c24620_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty_141c24620(void* self, void* arg) {
    _141c24620_Tls guard(0x74);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _141c24620_Obj* obj = (_141c24620_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0x48, 0, false);
    if (obj) {
        NiBlendInterpolator_ctor(obj);
        obj->vtbl = DAT_142e1e178;
    } else {
        obj = 0;
    }
    NiBlendInterpolator_CopyMembers(self, obj, arg);
    return obj;
}
}   // namespace f4m_141c24620

// @f4 0x141c24750
// NiBlendTransformInterpolator::CreateObject   niblendtransforminterpolator.cpp:307
namespace f4m_141c24760 {
class NiBlendInterpolator
{
public:
    virtual void vm00();
};

class NiBlendTransformInterpolator
{
public:
    virtual void vm00();
};

// Per-thread heap guard: .tls + 0x9c0 (template VA 0x146a8c9c0).
extern __declspec(thread) int etMemContextS[1];

extern unsigned char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, unsigned int* state);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int align, unsigned int flags);
void NiBlendInterpolator_ctor(void* self);

// The saved guard value kept in a holder object.
struct Holder
{
    int saved;
};

NiBlendTransformInterpolator* NiBlendTransformInterpolator_CreateObject()
{
    Holder holder;
    holder.saved = etMemContextS[0];
    etMemContextS[0] = 0x74;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x48, 0, 0);
    if (mem != 0)
    {
        NiBlendInterpolator_ctor(mem);
        ((NiBlendTransformInterpolator*)mem)
            ->NiBlendTransformInterpolator::NiBlendTransformInterpolator();
        etMemContextS[0] = holder.saved;
        return (NiBlendTransformInterpolator*)mem;
    }
    etMemContextS[0] = holder.saved;
    return 0;
}
}   // namespace f4m_141c24760

// @f4 0x141c248c0
// NiBlendTransformInterpolator::CreateCloneInPlace   niblendtransforminterpolator.cpp:291
namespace f4m_141c248d0 {
void NiBlendInterpolator_CopyMembers();

void NiBlendTransformInterpolator_CreateCloneInPlace(void)
{
    NiBlendInterpolator_CopyMembers();
    return;
}
}   // namespace f4m_141c248d0

// @f4 0x141c24900
// NiBlendTransformInterpolator::InterpolatorIsCorrectType   niblendtransforminterpolator.cpp:45
namespace f4m_141c24910 {
// NiBlendTransformInterpolator_InterpolatorIsCorrectType: calls virtual function 51 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c24910 {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();  // 198
};

struct Object_141c24910 {
    uint64_t unk00;  // 00

    void NiBlendTransformInterpolator_InterpolatorIsCorrectType(Inner_141c24910* a_object);
};

void Object_141c24910::NiBlendTransformInterpolator_InterpolatorIsCorrectType(Inner_141c24910* a_object)
{
    a_object->Unk33();
}
}   // namespace f4m_141c24910

// @f4 0x142af0b90
// `dynamic initializer for 'NiBlendTransformInterpolator::ms_RTTI''   niblendtransforminterpolator.cpp:20
namespace f4m_142af0ba0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBlendTransformInterpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendTransformInterpolator type by name.  src: STRING "NiBlendTransformInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBlendTransformInterpolator_ms_RTTI, "NiBlendTransformInterpolator", &NiBlendInterpolator_ms_RTTI);
}
}   // namespace f4m_142af0ba0
