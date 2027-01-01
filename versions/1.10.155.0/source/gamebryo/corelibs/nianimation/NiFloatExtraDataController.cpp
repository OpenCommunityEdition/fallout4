#include "f4_common.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141c257a0
// NiFloatExtraDataController::CreateClone   nifloatextradatacontroller.cpp:110
namespace f4m_141c257b0 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142e1e598[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiExtraDataController_ctor(void* mem);
void NiExtraDataController_CopyMembers(void* self, void* prop, void* arg);
}

struct _141c257b0_Tls {
    uint32_t prev;
    _141c257b0_Tls(uint32_t v) : prev(etMemContextS) {
        etMemContextS = v;
    }
    ~_141c257b0_Tls() {
        etMemContextS = prev;
    }
};

struct _141c257b0_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty_141c257b0(void* self, void* arg) {
    _141c257b0_Tls guard(0x74);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _141c257b0_Obj* obj = (_141c257b0_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0x60, 0, false);
    if (obj) {
        NiExtraDataController_ctor(obj);
        obj->vtbl = DAT_142e1e598;
    } else {
        obj = 0;
    }
    NiExtraDataController_CopyMembers(self, obj, arg);
    return obj;
}
}   // namespace f4m_141c257b0

// @f4 0x141c25880
// NiFloatExtraDataController::LoadBinary   nifloatextradatacontroller.cpp:125
namespace f4m_141c25890 {
void NiExtraDataController_LoadBinary();

void NiFloatExtraDataController_LoadBinary(void)
{
    NiExtraDataController_LoadBinary();
    return;
}
}   // namespace f4m_141c25890

// @f4 0x141c25890
// NiFloatExtraDataController::LinkObject   nifloatextradatacontroller.cpp:130
namespace f4m_141c258a0 {
void NiExtraDataController_LinkObject();

void NiFloatExtraDataController_LinkObject(void)
{
    NiExtraDataController_LinkObject();
    return;
}
}   // namespace f4m_141c258a0

// @f4 0x141c258a0
// NiFloatExtraDataController::RegisterStreamables   nifloatextradatacontroller.cpp:135
namespace f4m_141c258b0 {
void NiExtraDataController_RegisterStreamables();

void NiFloatExtraDataController_RegisterStreamables(void)
{
    NiExtraDataController_RegisterStreamables();
    return;
}
}   // namespace f4m_141c258b0

// @f4 0x141c258b0
// NiFloatExtraDataController::SaveBinary   nifloatextradatacontroller.cpp:140
namespace f4m_141c258c0 {
void NiExtraDataController_SaveBinary();

void NiFloatExtraDataController_SaveBinary(void)
{
    NiExtraDataController_SaveBinary();
    return;
}
}   // namespace f4m_141c258c0

// @f4 0x141c258c0
// NiFloatExtraDataController::IsEqual   nifloatextradatacontroller.cpp:145
namespace f4m_141c258d0 {
void NiExtraDataController_IsEqual();

void NiFloatExtraDataController_IsEqual(void)
{
    NiExtraDataController_IsEqual();
    return;
}
}   // namespace f4m_141c258d0

// @f4 0x141c258d0
// NiFloatExtraDataController::CreateObject   nifloatextradatacontroller.cpp:122
namespace f4m_141c258e0 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_142e1e598[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void NiExtraDataController_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;

struct AutoTag_141c258e0 {
    uint32_t prev;
    AutoTag_141c258e0(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag_141c258e0() {
        etMemContextS = prev;
    }
};

struct CreatedObj_141c258e0 {
    void* vtbl;
};

static inline void* GetMemMgr_141c258e0() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and initializes a NiFloatExtraDataController instance under TLS tag 0x74.
// src: reasoned name
void* Create_NiFloatExtraDataController_141c258e0()
{
    AutoTag_141c258e0 guard(0x74);
    CreatedObj_141c258e0* obj = (CreatedObj_141c258e0*)MemoryManager_Allocate(GetMemMgr_141c258e0(), 0x60, 0, false);
    if (obj) {
        NiExtraDataController_ctor(obj);
        obj->vtbl = DAT_142e1e598;
        return obj;
    }
    return 0;
}
}   // namespace f4m_141c258e0

// @f4 0x141c25980
// NiFloatExtraDataController::NiFloatExtraDataController   nifloatextradatacontroller.cpp:30
namespace f4m_141c25990 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e1e598[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiFloatExtraDataController_ctor();
};
// Base class constructor.
void NiExtraDataController_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiFloatExtraDataController_ctor()
{
    NiExtraDataController_ctor_2(this);
    vftable = DAT_142e1e598;
    return this;
}
}   // namespace f4m_141c25990

// @f4 0x141c259b0
// NiFloatExtraDataController::Update   nifloatextradatacontroller.cpp:72
namespace f4m_141c259c0 {
class NiObjectNET;

// src: Gamebryo (NiInterpolator: slot 44 Update for a float, slot 57 IsFloatValueSupported)
class NiFloatExtraInterpolator {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual bool v44(float time, NiObjectNET* target, float* value);
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual bool v57();
};

// src: modding community (NiFloatExtraData: the value at +0x18)
struct NiFloatExtraDataView {
    uint8_t unk00[0x18];
    float value;   // 18
};

// src: RTTI (.?AVNiFloatExtraDataController@@, an NiTimeController); the fields this function uses
struct NiFloatExtraDataControllerView {
    uint8_t unk00[0x10];
    uint16_t flags;                         // 10 (bit 5: use the fixed time)
    uint8_t unk12[0x1e];
    float lastTime;                         // 30
    uint8_t unk34[4];
    NiObjectNET* target;                    // 38
    uint8_t unk40[8];
    NiFloatExtraInterpolator* interpolator; // 48
    uint8_t unk50[8];
    NiFloatExtraDataView* data;             // 58

    bool TestFlag(uint32_t bit) const throw() { return (flags >> bit) & 1; }
};

extern float NiInterpController_INVALID_TIME;   // the fixed time
bool NiTimeController_DontDoUpdate(NiFloatExtraDataControllerView* controller, float time);   // NiTimeController::DontDoUpdate

// src: RTTI (slot 42 of NiFloatExtraDataController's vtable) and Gamebryo (Update): updates the extra data's float
// from the interpolator at the controller's time.
void Update(NiFloatExtraDataControllerView* controller, const float& time)
{
    if (controller->TestFlag(5)) {
        controller->lastTime = NiInterpController_INVALID_TIME;
    } else if (NiTimeController_DontDoUpdate(controller, time)) {
        if (!controller->interpolator || !controller->interpolator->v57()) {
            return;
        }
    }
    if (controller->interpolator) {
        float value;
        if (controller->interpolator->v44(controller->lastTime, controller->target, &value) && controller->data) {
            controller->data->value = value;
        }
    }
}
}   // namespace f4m_141c259c0

// @f4 0x141c25a40
// NiFloatExtraDataController::CreatePoseInterpolator   nifloatextradatacontroller.cpp:39
namespace f4m_141c25a50 {
struct Object;
struct Type1_58;

struct Object
{
	char pad00[0x58];
	Type1_58* p58;
};

struct Type1_58
{
	char pad00[0x18];
	float f18;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
void NiFloatInterpolator_ctor(unsigned __int64, float);

void NiFloatExtraDataController_CreatePoseInterpolator(Object* apThis)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x30, 0, false);
	if (r1)
	{
	NiFloatInterpolator_ctor(r1, apThis->p58->f18);
	return;
	}
}
}   // namespace f4m_141c25a50

// @f4 0x141c25ab0
// NiFloatExtraDataController::SynchronizePoseInterpolator   nifloatextradatacontroller.cpp:48
namespace f4m_141c25ac0 {
struct NiRTTI {
    const char* name;
    const NiRTTI* baseRTTI;
};

extern const NiRTTI NiFloatInterpolator_ms_RTTI;

class NiObject {
public:
    virtual ~NiObject();
    virtual void v01();
    virtual const NiRTTI* GetRTTI() const;
};

__forceinline bool IsKindOf(const NiRTTI* rtti, const NiRTTI* target) {
    for (; rtti; rtti = rtti->baseRTTI) {
        if (rtti == target) {
            return true;
        }
    }
    return false;
}

__forceinline NiObject* DynamicCast(NiObject* object) {
    if (!object) {
        return 0;
    }
    bool isKind = IsKindOf(object->GetRTTI(), &NiFloatInterpolator_ms_RTTI);
    return isKind ? object : 0;
}

void NiFloatInterpolator_SetPoseValue(NiObject* extraData, float value);

struct FloatInterpolatorData {
    uint8_t unk00[0x18];
    float value;
};

struct FloatExtraDataController {
    void NiFloatExtraDataController_SynchronizePoseInterpolator(NiObject* target);

    uint8_t unk00[0x58];
    FloatInterpolatorData* data;
};

// Applies the controller's value to the target's float extra data.
void FloatExtraDataController::NiFloatExtraDataController_SynchronizePoseInterpolator(NiObject* target) {
    NiFloatInterpolator_SetPoseValue(DynamicCast(target), data->value);
}
}   // namespace f4m_141c25ac0

// @f4 0x141c25b20
// NiFloatExtraDataController::CreateBlendInterpolator   nifloatextradatacontroller.cpp:63
namespace f4m_141c25b30 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void* MemoryManager_Allocate(MemoryManager* pool, int size, int flags, int reserved);
void NiBlendFloatInterpolator_ctor(void* slot, uint8_t flag, float value, uint8_t extra);

void NiFloatExtraDataController_CreateBlendInterpolator(void* object, uint32_t index, uint8_t flag, void* context, float value, uint8_t extra)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* slot = MemoryManager_Allocate(&DAT_1438cc980, 0x50, 0, 0);
    if (slot != NULL)
        NiBlendFloatInterpolator_ctor(slot, flag, value, extra);
}
}   // namespace f4m_141c25b30

// @f4 0x141c25b90
// NiFloatExtraDataController::NiFloatExtraDataController   nifloatextradatacontroller.cpp:34
namespace f4m_141c25ba0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e1e598[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiFloatExtraDataController_ctor_2();
};
// Base class constructor.
void NiExtraDataController_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiFloatExtraDataController_ctor_2()
{
    NiExtraDataController_ctor(this);
    vftable = DAT_142e1e598;
    return this;
}
}   // namespace f4m_141c25ba0

// @f4 0x141c25bc0
// NiFloatExtraDataController::InterpolatorIsCorrectType   nifloatextradatacontroller.cpp:100
namespace f4m_141c25bd0 {
// NiFloatExtraDataController_InterpolatorIsCorrectType: calls virtual function 47 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c25bd0 {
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
    virtual void Unk2F();  // 178
};

struct Object_141c25bd0 {
    uint64_t unk00;  // 00

    void NiFloatExtraDataController_InterpolatorIsCorrectType(Inner_141c25bd0* a_object);
};

void Object_141c25bd0::NiFloatExtraDataController_InterpolatorIsCorrectType(Inner_141c25bd0* a_object)
{
    a_object->Unk2F();
}
}   // namespace f4m_141c25bd0

// @f4 0x141c25be0
// CreateNS_NiFloatExtraDataController::Create   nifloatextradatacontroller.cpp:122
namespace f4m_141c25bf0 {
void NiFloatExtraDataController_CreateObject();

void CreateNS_NiFloatExtraDataController_Create(void)
{
    NiFloatExtraDataController_CreateObject();
    return;
}
}   // namespace f4m_141c25bf0

// @f4 0x141c25bf0
// NiFloatExtraDataController::~NiFloatExtraDataController
namespace f4m_141c25c00 {
void NiExtraDataController_dtor();

void NiFloatExtraDataController_dtor(void)
{
    NiExtraDataController_dtor();
    return;
}
}   // namespace f4m_141c25c00

// @f4 0x141c25c00
// NiFloatExtraDataController::`scalar deleting destructor'
namespace f4m_141c25c10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiExtraDataController_dtor(void*, int);

void* NiFloatExtraDataController_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiExtraDataController_dtor(apArg1, apArg2);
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
}   // namespace f4m_141c25c10

// @f4 0x141c25cf0
// NiFloatExtraDataController::GetRTTI   nifloatextradatacontroller.h:23
namespace f4m_141c25d00 {
struct NiRTTI;
extern const NiRTTI NiFloatExtraDataController_ms_RTTI;

class NiFloatExtraDataController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiFloatExtraDataController::GetRTTI() const
{
    return &NiFloatExtraDataController_ms_RTTI;
}
}   // namespace f4m_141c25d00

// @f4 0x141c25d00
// NiFloatExtraData::GetValue   nifloatextradata.inl:32
namespace f4m_141c25d10 {
struct Self141c25d10 {
    void* f000; void* f008; void* f010;
    float value;
};

// src: reasoned - float accessor at offset 0x18
float NiFloatExtraData_GetValue(Self141c25d10* self)
{
    return self->value;
}
}   // namespace f4m_141c25d10

// @f4 0x141c25d10
// NiFloatExtraData::SetValue   nifloatextradata.inl:37
namespace f4m_141c25d20 {
struct Self141c25d20 {
    void* f000; void* f008; void* f010;
    float value;
};

// src: reasoned - float accessor at offset 0x18
void NiFloatExtraData_SetValue(Self141c25d20* self, float value)
{
    self->value = value;
}
}   // namespace f4m_141c25d20

// @f4 0x141c25d20
// NiPointer<NiExtraData>::getPtr   nismartpointer.h:191
namespace f4m_141c25d30 {
struct Object_141c25d30
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t NiPointer_getPtr(const Object_141c25d30* object)
{
    return object->value;
}
}   // namespace f4m_141c25d30

// @f4 0x142af0c20
// `dynamic initializer for 'NiFloatExtraDataController::ms_RTTI''   nifloatextradatacontroller.cpp:24
namespace f4m_142af0c30 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiFloatExtraDataController_ms_RTTI;
extern TypeInfo NiExtraDataController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatExtraDataController type by name.  src: STRING "NiFloatExtraDataController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiFloatExtraDataController_ms_RTTI, "NiFloatExtraDataController", &NiExtraDataController_ms_RTTI);
}
}   // namespace f4m_142af0c30
