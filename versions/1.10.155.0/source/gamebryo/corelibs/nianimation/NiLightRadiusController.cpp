#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include "MemoryManager.h"
#include "BSFixedString.h"

// @f4 0x141c3cd60
// NiLightRadiusController::CreateClone   nilightradiuscontroller.cpp:14
namespace f4m_141c3cd70 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142e229b8[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiFloatInterpController_ctor(void* mem);
void NiFloatInterpController_CopyMembers(void* self, void* prop, void* arg);
}

struct _141c3cd70_Tls {
    uint32_t prev;
    _141c3cd70_Tls(uint32_t v) : prev(etMemContextS) {
        etMemContextS = v;
    }
    ~_141c3cd70_Tls() {
        etMemContextS = prev;
    }
};

struct _141c3cd70_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty_141c3cd70(void* self, void* arg) {
    _141c3cd70_Tls guard(0x74);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _141c3cd70_Obj* obj = (_141c3cd70_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0x50, 0, false);
    if (obj) {
        NiFloatInterpController_ctor(obj);
        obj->vtbl = DAT_142e229b8;
    } else {
        obj = 0;
    }
    NiFloatInterpController_CopyMembers(self, obj, arg);
    return obj;
}
}   // namespace f4m_141c3cd70

// @f4 0x141c3ce40
// NiLightRadiusController::LoadBinary   nilightradiuscontroller.cpp:77
namespace f4m_141c3ce50 {
void NiFloatInterpController_LoadBinary();

void NiLightRadiusController_LoadBinary(void)
{
    NiFloatInterpController_LoadBinary();
    return;
}
}   // namespace f4m_141c3ce50

// @f4 0x141c3ce50
// NiLightRadiusController::LinkObject   nilightradiuscontroller.cpp:84
namespace f4m_141c3ce60 {
void NiFloatInterpController_LinkObject();

void NiLightRadiusController_LinkObject(void)
{
    NiFloatInterpController_LinkObject();
    return;
}
}   // namespace f4m_141c3ce60

// @f4 0x141c3ce60
// NiLightRadiusController::RegisterStreamables   nilightradiuscontroller.cpp:92
namespace f4m_141c3ce70 {
void NiFloatInterpController_RegisterStreamables();

void NiLightRadiusController_RegisterStreamables(void)
{
    NiFloatInterpController_RegisterStreamables();
    return;
}
}   // namespace f4m_141c3ce70

// @f4 0x141c3ce70
// NiLightRadiusController::SaveBinary   nilightradiuscontroller.cpp:99
namespace f4m_141c3ce80 {
void NiFloatInterpController_SaveBinary();

void NiLightRadiusController_SaveBinary(void)
{
    NiFloatInterpController_SaveBinary();
    return;
}
}   // namespace f4m_141c3ce80

// @f4 0x141c3ce80
// NiLightRadiusController::IsEqual   nilightradiuscontroller.cpp:107
namespace f4m_141c3ce90 {
void NiFloatInterpController_IsEqual();

void NiLightRadiusController_IsEqual(void)
{
    NiFloatInterpController_IsEqual();
    return;
}
}   // namespace f4m_141c3ce90

// @f4 0x141c3ce90
// NiLightRadiusController::CreateObject   nilightradiuscontroller.cpp:15
namespace f4m_141c3cea0 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_142e229b8[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void NiFloatInterpController_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;

struct AutoTag_141c3cea0 {
    uint32_t prev;
    AutoTag_141c3cea0(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag_141c3cea0() {
        etMemContextS = prev;
    }
};

struct CreatedObj_141c3cea0 {
    void* vtbl;
};

static inline void* GetMemMgr_141c3cea0() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and initializes a NiLightRadiusController instance under TLS tag 0x74.
// src: reasoned name
void* Create_NiLightRadiusController_141c3cea0()
{
    AutoTag_141c3cea0 guard(0x74);
    CreatedObj_141c3cea0* obj = (CreatedObj_141c3cea0*)MemoryManager_Allocate(GetMemMgr_141c3cea0(), 0x50, 0, false);
    if (obj) {
        NiFloatInterpController_ctor(obj);
        obj->vtbl = DAT_142e229b8;
        return obj;
    }
    return 0;
}
}   // namespace f4m_141c3cea0

// @f4 0x141c3cf40
// NiLightRadiusController::NiLightRadiusController   nilightradiuscontroller.cpp:19
namespace f4m_141c3cf50 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e229b8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiLightRadiusController_ctor();
};
// Base class constructor.
void NiFloatInterpController_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiLightRadiusController_ctor()
{
    NiFloatInterpController_ctor(this);
    vftable = DAT_142e229b8;
    return this;
}
}   // namespace f4m_141c3cf50

// @f4 0x141c3cf70
// NiLightRadiusController::~NiLightRadiusController   nilightradiuscontroller.cpp:24
namespace f4m_141c3cf80 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	void** pVtable;
	char pad08[0x40];
	NiRefObject* p48;
};
extern void* DAT_142e229b8[];
void NiTimeController_dtor(Object* apThis);

void NiLightRadiusController_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142e229b8;
	if (NiRefObject* p48 = apThis->p48)
	{
		if (_InterlockedDecrement(&p48->m_uiRefCount) == 0)
			p48->DeleteThis();
	}
	NiTimeController_dtor(apThis);
}
}   // namespace f4m_141c3cf80

// @f4 0x141c3d0b0
// NiLightRadiusController::InterpTargetIsCorrectType   nilightradiuscontroller.cpp:62
namespace f4m_141c3d0c0 {
struct TypeInfo { const char* name; TypeInfo* parent; };
extern TypeInfo NiLight_ms_RTTI;
struct Object { virtual void slot0(); virtual void slot1(); virtual TypeInfo* getType(); };
struct Controller { bool NiLightRadiusController_InterpTargetIsCorrectType(Object* object) const; };
// Checks the object's runtime type and its ancestors.
bool Controller::NiLightRadiusController_InterpTargetIsCorrectType(Object* object) const {
 if(object) {
  TypeInfo* type=object->getType();
  if(type) { do { if(type==&NiLight_ms_RTTI) return true; type=type->parent; } while(type); }
 }
 return false;
}
}   // namespace f4m_141c3d0c0

// @f4 0x141c3d100
// NiLightRadiusController::GetTargetFloatValue   nilightradiuscontroller.cpp:49
namespace f4m_141c3d110 {
struct Data_141c3d110 {
    char unk000[0x138];
    unsigned int value;  // 138
};

struct Object_141c3d110 {
    char unk00[0x38];
    Data_141c3d110* data;  // 38
};

// src: reasoned; copies the data +0x138 value into *result when there is data. Name unknown.
void NiLightRadiusController_GetTargetFloatValue(const Object_141c3d110* object, unsigned int* result)
{
    Data_141c3d110* data = object->data;
    if (data) {
        *result = data->value;
    }
}
}   // namespace f4m_141c3d110

// @f4 0x141c3d120
// CreateNS_NiLightRadiusController::Create   nilightradiuscontroller.cpp:15
namespace f4m_141c3d130 {
void NiLightRadiusController_CreateObject();

void CreateNS_NiLightRadiusController_Create(void)
{
    NiLightRadiusController_CreateObject();
    return;
}
}   // namespace f4m_141c3d130

// @f4 0x141c3d130
// NiLightRadiusController::`scalar deleting destructor'
namespace f4m_141c3d140 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	void** pVtable;
	char pad08[0x40];
	NiRefObject* p48;
};
extern void* DAT_142e229b8[];
void NiTimeController_dtor(Object* apThis);

Object* NiLightRadiusController_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142e229b8;
	if (NiRefObject* p48 = apThis->p48)
	{
		if (_InterlockedDecrement(&p48->m_uiRefCount) == 0)
			p48->DeleteThis();
	}
	NiTimeController_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141c3d140

// @f4 0x141c3d1b0
// NiLightRadiusController::GetRTTI   nilightradiuscontroller.h:23
namespace f4m_141c3d1c0 {
struct NiRTTI;
extern const NiRTTI NiLightRadiusController_ms_RTTI;

class NiLightRadiusController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiLightRadiusController::GetRTTI() const
{
    return &NiLightRadiusController_ms_RTTI;
}
}   // namespace f4m_141c3d1c0

// @f4 0x142af1950
// `dynamic initializer for 'NiLightRadiusController::ms_RTTI''   nilightradiuscontroller.cpp:13
namespace f4m_142af1960 {
// The engine's type description; only its address is used here.
struct NiRTTI;

// Description of a light-radius controller type.
extern NiRTTI NiLightRadiusController_ms_RTTI;
// Description of the float-controller base type.
extern NiRTTI NiFloatInterpController_ms_RTTI;

NiRTTI* NiRTTI_ctor(NiRTTI* typeInfo, const char* name, const NiRTTI* baseTypeInfo);

// Initialise the type description of the light-radius controller.
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiLightRadiusController_ms_RTTI, "NiLightRadiusController", &NiFloatInterpController_ms_RTTI);
}
}   // namespace f4m_142af1960
