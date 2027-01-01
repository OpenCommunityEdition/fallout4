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

// @f4 0x141c246f0
// NiBlendTransformInterpolator::LoadBinary   niblendtransforminterpolator.cpp:310
namespace f4m_141c24700 {
void NiBlendInterpolator_LoadBinary();

void NiBlendTransformInterpolator_LoadBinary(void)
{
    NiBlendInterpolator_LoadBinary();
    return;
}
}   // namespace f4m_141c24700

// @f4 0x141c24700
// NiBlendTransformInterpolator::LinkObject   niblendtransforminterpolator.cpp:315
namespace f4m_141c24710 {
void NiBlendInterpolator_LinkObject();

void NiBlendTransformInterpolator_LinkObject(void)
{
    NiBlendInterpolator_LinkObject();
    return;
}
}   // namespace f4m_141c24710

// @f4 0x141c24710
// NiBlendTransformInterpolator::RegisterStreamables   niblendtransforminterpolator.cpp:320
namespace f4m_141c24720 {
void NiBlendInterpolator_RegisterStreamables();

void NiBlendTransformInterpolator_RegisterStreamables(void)
{
    NiBlendInterpolator_RegisterStreamables();
    return;
}
}   // namespace f4m_141c24720

// @f4 0x141c24720
// NiBlendTransformInterpolator::SaveBinary   niblendtransforminterpolator.cpp:325
namespace f4m_141c24730 {
void NiBlendInterpolator_SaveBinary();

void NiBlendTransformInterpolator_SaveBinary(void)
{
    NiBlendInterpolator_SaveBinary();
    return;
}
}   // namespace f4m_141c24730

// @f4 0x141c24730
// NiBlendTransformInterpolator::IsEqual   niblendtransforminterpolator.cpp:330
namespace f4m_141c24740 {
unsigned char NiBlendInterpolator_IsEqual();

bool NiBlendTransformInterpolator_IsEqual()
{
    unsigned char result = NiBlendInterpolator_IsEqual();
    return result != 0;
}
}   // namespace f4m_141c24740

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

// @f4 0x141c24800
// NiBlendTransformInterpolator::NiBlendTransformInterpolator   niblendtransforminterpolator.cpp:31
namespace f4m_141c24810 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void NiBlendInterpolator_ctor_2(ConstructedObject* object);

extern const char DAT_142e1e178;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* NiBlendTransformInterpolator_ctor(ConstructedObject* object)
{
    NiBlendInterpolator_ctor_2(object);
    object->vtable = &DAT_142e1e178;
    return object;
}
}   // namespace f4m_141c24810

// @f4 0x141c24830
// NiBlendTransformInterpolator::Update   niblendtransforminterpolator.cpp:264
namespace f4m_141c24840 {
class NiObjectNET;
struct NiQuatTransform;

// src: RTTI (.?AVNiBlendTransformInterpolator@@, a NiBlendInterpolator); fields from this function, names from the modding community (Gamebryo)
struct NiBlendTransformInterpolatorUpdateView {
    void* vtable;
    void* unk08;
    float lastTime;          // 10
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t interpCount;     // 1A
};

bool NiBlendTransformInterpolator_StoreSingleValue(NiBlendTransformInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuatTransform& value);  // StoreSingleValue
void NiBlendInterpolator_ComputeNormalizedWeights(NiBlendTransformInterpolatorUpdateView* interpolator);                                                  // NiBlendInterpolator::ComputeNormalizedWeights
bool NiBlendTransformInterpolator_BlendValues(NiBlendTransformInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuatTransform& value);  // BlendValues

// src: modding community (NiInterpolator::Update, slot 40, overridden by NiBlendTransformInterpolator) and RTTI. One interpolator
// stores its value directly; several are weighted and blended; the time is remembered either way.
bool Update(NiBlendTransformInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuatTransform& value)
{
    bool result = false;
    if (interpolator->interpCount == 1) {
        result = NiBlendTransformInterpolator_StoreSingleValue(interpolator, time, target, value);
    } else if (interpolator->interpCount > 0) {
        NiBlendInterpolator_ComputeNormalizedWeights(interpolator);
        result = NiBlendTransformInterpolator_BlendValues(interpolator, time, target, value);
    }
    interpolator->lastTime = time;
    return result;
}
}   // namespace f4m_141c24840

// @f4 0x141c248b0
// NiBlendTransformInterpolator::IsTransformValueSupported   niblendtransforminterpolator.cpp:39
namespace f4m_141c248c0 {
class NiBlendTransformInterpolator;

bool NiBlendTransformInterpolator_IsTransformValueSupported(const NiBlendTransformInterpolator*)
{
    return true;
}
}   // namespace f4m_141c248c0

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

// @f4 0x141c248d0
// NiBlendTransformInterpolator::NiBlendTransformInterpolator   niblendtransforminterpolator.cpp:35
namespace f4m_141c248e0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e1e178[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiBlendTransformInterpolator_ctor_2();
};
// Base class constructor.
void NiBlendInterpolator_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiBlendTransformInterpolator_ctor_2()
{
    NiBlendInterpolator_ctor(this);
    vftable = DAT_142e1e178;
    return this;
}
}   // namespace f4m_141c248e0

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

// @f4 0x141c24f50
// CreateNS_NiBlendTransformInterpolator::Create   niblendtransforminterpolator.cpp:307
namespace f4m_141c24f60 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBlendTransformInterpolator_CreateObject();

void CreateNS_NiBlendTransformInterpolator_Create(void)
{
    NiBlendTransformInterpolator_CreateObject();
    return;
}
}   // namespace f4m_141c24f60

// @f4 0x141c24f60
// NiBlendTransformInterpolator::`scalar deleting destructor'
namespace f4m_141c24f70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBlendInterpolator_dtor(void*, int);

void* NiBlendTransformInterpolator_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiBlendInterpolator_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c24f70

// @f4 0x141c24ff0
// NiBlendTransformInterpolator::GetRTTI   niblendtransforminterpolator.h:28
namespace f4m_141c25000 {
struct NiRTTI;
extern const NiRTTI NiBlendTransformInterpolator_ms_RTTI;

class NiBlendTransformInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendTransformInterpolator::GetRTTI() const
{
    return &NiBlendTransformInterpolator_ms_RTTI;
}
}   // namespace f4m_141c25000

// @f4 0x141c25050
// NiQuaternion::SetValues   niquaternion.inl:124
namespace f4m_141c25060 {
struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

void NiQuaternion_SetValues(Vector4* object, float x, float y, float z, float w)
{
    object->x = x;
    object->y = y;
    object->w = w;
    object->z = z;
}
}   // namespace f4m_141c25060

// @f4 0x141c25070
// NiBlendTransformInterpolator::Update   niblendtransforminterpolator.h:58
namespace f4m_141c25080 {
// src: PC_PDB_2019 0x141c25080
class NiObjectNET;

class NiInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, float& kValue);
};

class NiBlendInterpolator : public NiInterpolator
{
};

class NiBlendTransformInterpolator : public NiBlendInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue);
};

// src: PC_PDB_2019 0x141c25080
bool NiBlendTransformInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue)
{
    return NiInterpolator::Update(fTime, pkInterpTarget, kValue.x);
}
}   // namespace f4m_141c25080

// @f4 0x141c25080
// NiBlendTransformInterpolator::Update   niblendtransforminterpolator.h:60
namespace f4m_141c25090 {
void NiInterpolator_Update();

void NiBlendTransformInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}
}   // namespace f4m_141c25090

// @f4 0x141c25090
// NiBlendTransformInterpolator::Update   niblendtransforminterpolator.h:59
namespace f4m_141c250a0 {
void NiInterpolator_Update_2();

void NiBlendTransformInterpolator_Update_2(void)
{
    NiInterpolator_Update_2();
    return;
}
}   // namespace f4m_141c250a0

// @f4 0x141c250a0
// NiBlendTransformInterpolator::Update   niblendtransforminterpolator.h:61
namespace f4m_141c250b0 {
void NiInterpolator_Update_3();

void NiBlendTransformInterpolator_Update_3(void)
{
    NiInterpolator_Update_3();
    return;
}
}   // namespace f4m_141c250b0

// @f4 0x141c250b0
// NiBlendTransformInterpolator::Update   niblendtransforminterpolator.h:57
namespace f4m_141c250c0 {
void NiInterpolator_Update_4();

void NiBlendTransformInterpolator_Update_4(void)
{
    NiInterpolator_Update_4();
    return;
}
}   // namespace f4m_141c250c0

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
