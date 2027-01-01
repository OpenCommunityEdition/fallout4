#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x141c3c910
// NiLightDimmerController::CreateClone   nilightdimmercontroller.cpp:81
namespace f4m_141c3c920 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142e22788[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiFloatInterpController_ctor(void* mem);
void NiFloatInterpController_CopyMembers(void* self, void* prop, void* arg);
}

struct _141c3c920_Tls {
    uint32_t prev;
    _141c3c920_Tls(uint32_t v) : prev(etMemContextS) {
        etMemContextS = v;
    }
    ~_141c3c920_Tls() {
        etMemContextS = prev;
    }
};

struct _141c3c920_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty_141c3c920(void* self, void* arg) {
    _141c3c920_Tls guard(0x74);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _141c3c920_Obj* obj = (_141c3c920_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0x50, 0, false);
    if (obj) {
        NiFloatInterpController_ctor(obj);
        obj->vtbl = DAT_142e22788;
    } else {
        obj = 0;
    }
    NiFloatInterpController_CopyMembers(self, obj, arg);
    return obj;
}
}   // namespace f4m_141c3c920

// @f4 0x141c3ca60
// NiLightDimmerController::CreateObject   nilightdimmercontroller.cpp:93
namespace f4m_141c3ca70 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_142e22788[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void NiFloatInterpController_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;

struct AutoTag_141c3ca70 {
    uint32_t prev;
    AutoTag_141c3ca70(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag_141c3ca70() {
        etMemContextS = prev;
    }
};

struct CreatedObj_141c3ca70 {
    void* vtbl;
};

static inline void* GetMemMgr_141c3ca70() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and initializes a NiLightDimmerController instance under TLS tag 0x74.
// src: reasoned name
void* Create_NiLightDimmerController_141c3ca70()
{
    AutoTag_141c3ca70 guard(0x74);
    CreatedObj_141c3ca70* obj = (CreatedObj_141c3ca70*)MemoryManager_Allocate(GetMemMgr_141c3ca70(), 0x50, 0, false);
    if (obj) {
        NiFloatInterpController_ctor(obj);
        obj->vtbl = DAT_142e22788;
        return obj;
    }
    return 0;
}
}   // namespace f4m_141c3ca70

// @f4 0x141c3cb40
// NiLightDimmerController::~NiLightDimmerController   nilightdimmercontroller.cpp:30
namespace f4m_141c3cb50 {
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
extern void* DAT_142e22788[];
void NiTimeController_dtor(Object* apThis);

void NiLightDimmerController_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142e22788;
	if (NiRefObject* p48 = apThis->p48)
	{
		if (_InterlockedDecrement(&p48->m_uiRefCount) == 0)
			p48->DeleteThis();
	}
	NiTimeController_dtor(apThis);
}
}   // namespace f4m_141c3cb50

// @f4 0x141c3cb80
// NiLightDimmerController::Update   nilightdimmercontroller.cpp:40
namespace f4m_141c3cb90 {
extern float NiInterpController_INVALID_TIME;extern float DAT_142c75d78;struct Data{unsigned field000;unsigned field004;unsigned field008;unsigned field00c;unsigned field010;unsigned field014;unsigned field018;unsigned field01c;unsigned field020;unsigned field024;unsigned field028;unsigned field02c;unsigned field030;unsigned field034;unsigned field038;unsigned field03c;unsigned field040;unsigned field044;unsigned field048;unsigned field04c;unsigned field050;unsigned field054;unsigned field058;unsigned field05c;unsigned field060;unsigned field064;unsigned field068;unsigned field06c;unsigned field070;unsigned field074;unsigned field078;unsigned field07c;unsigned field080;unsigned field084;unsigned field088;unsigned field08c;unsigned field090;unsigned field094;unsigned field098;unsigned field09c;unsigned field0a0;unsigned field0a4;unsigned field0a8;unsigned field0ac;unsigned field0b0;unsigned field0b4;unsigned field0b8;unsigned field0bc;unsigned field0c0;unsigned field0c4;unsigned field0c8;unsigned field0cc;unsigned field0d0;unsigned field0d4;unsigned field0d8;unsigned field0dc;unsigned field0e0;unsigned field0e4;unsigned field0e8;unsigned field0ec;unsigned field0f0;unsigned field0f4;unsigned field0f8;unsigned field0fc;unsigned field100;unsigned field104;unsigned field108;unsigned field10c;unsigned field110;unsigned field114;unsigned field118;unsigned field11c;unsigned field120;unsigned field124;unsigned field128;unsigned field12c;unsigned field130;unsigned field134;unsigned field138;unsigned field13c;unsigned field140;float value;};struct Target{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual Data* GetData();};struct Interpolator{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();virtual void v32();virtual void v33();virtual void v34();virtual void v35();virtual void v36();virtual void v37();virtual void v38();virtual void v39();virtual void v40();virtual void v41();virtual void v42();virtual void v43();virtual bool Update(float,Target*,float&);virtual void v45();virtual void v46();virtual void v47();virtual void v48();virtual void v49();virtual void v50();virtual void v51();virtual void v52();virtual void v53();virtual void v54();virtual void v55();virtual void v56();virtual bool AlwaysUpdate();};struct Controller{void* vtable;void* field08;unsigned short flags;unsigned short field12;unsigned field14;void* field18;void* field20;void* field28;float time;unsigned field34;Target* target;void* field40;Interpolator* interpolator;bool NiTimeController_DontDoUpdate(float);void NiLightDimmerController_Update(float&);};void Controller::NiLightDimmerController_Update(float& input){bool b=(flags&0x20)!=0;if((unsigned char)b&1)time=NiInterpController_INVALID_TIME;else if(NiTimeController_DontDoUpdate(input)){if(!interpolator || !interpolator->AlwaysUpdate())return;}if(interpolator){float value;if(interpolator->Update(time,target,value)){if(target)target->GetData()->value=value;}}}
}   // namespace f4m_141c3cb90

// @f4 0x141c3cc70
// NiLightDimmerController::GetTargetFloatValue   nilightdimmercontroller.cpp:68
namespace f4m_141c3cc80 {
// The dimmer of the controller's target light, when it has a target; otherwise leaves the value as it is.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiObjectNET)
class NiObjectNET : public NiObject
{
};

// src: RTTI (NiLight; base NiAVObject); the field as the NIF format names it (src: nif.xml (NifTools), Dimmer).
class NiLight : public NiObjectNET
{
public:
    unsigned char unknown010[0x134];
    float dimmer;   // 144
};

// src: RTTI (NiLightDimmerController; bases NiFloatInterpController ... NiTimeController); target after CommonLibF4
// NiTimeController.h
class NiLightDimmerController : public NiObject
{
public:
    void NiLightDimmerController_GetTargetFloatValue(float& value) const;

    unsigned char unknown010[0x28];
    NiObjectNET* target;   // 038
};

void NiLightDimmerController::NiLightDimmerController_GetTargetFloatValue(float& value) const
{
    if (target)
        value = static_cast<NiLight*>(target)->dimmer;
}
}   // namespace f4m_141c3cc80

// @f4 0x141c3ccd0
// NiLightDimmerController::`scalar deleting destructor'
namespace f4m_141c3cce0 {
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
extern void* DAT_142e22788[];
void NiTimeController_dtor(Object* apThis);

Object* NiLightDimmerController_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142e22788;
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
}   // namespace f4m_141c3cce0

// @f4 0x142af18e0
// `dynamic initializer for 'NiLightDimmerController::ms_RTTI''   nilightdimmercontroller.cpp:21
namespace f4m_142af18f0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiLightDimmerController_ms_RTTI;
extern TypeInfo NiFloatInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiLightDimmerController type by name.  src: STRING "NiLightDimmerController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiLightDimmerController_ms_RTTI, "NiLightDimmerController", &NiFloatInterpController_ms_RTTI);
}
}   // namespace f4m_142af18f0
