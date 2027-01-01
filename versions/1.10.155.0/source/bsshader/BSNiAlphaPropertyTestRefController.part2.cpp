#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1428c6700
// BSNiAlphaPropertyTestRefController::CreateClone   bsnialphapropertytestrefcontroller.cpp:21
namespace f4m_1428c6710 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_14309d478[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiFloatInterpController_ctor(void* mem);
void NiFloatInterpController_CopyMembers(void* self, void* prop, void* arg);
}

struct _1428c6710_Tls {
    uint32_t prev;
    _1428c6710_Tls(uint32_t v) : prev(etMemContextS) {
        etMemContextS = v;
    }
    ~_1428c6710_Tls() {
        etMemContextS = prev;
    }
};

struct _1428c6710_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty_1428c6710(void* self, void* arg) {
    _1428c6710_Tls guard(0x3b);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _1428c6710_Obj* obj = (_1428c6710_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0x50, 0, false);
    if (obj) {
        NiFloatInterpController_ctor(obj);
        obj->vtbl = DAT_14309d478;
    } else {
        obj = 0;
    }
    NiFloatInterpController_CopyMembers(self, obj, arg);
    return obj;
}
}   // namespace f4m_1428c6710

// @f4 0x1428c67e0
// BSNiAlphaPropertyTestRefController::LoadBinary   bsnialphapropertytestrefcontroller.cpp:35
namespace f4m_1428c67f0 {
void NiFloatInterpController_LoadBinary();

void BSNiAlphaPropertyTestRefController_LoadBinary(void)
{
    NiFloatInterpController_LoadBinary();
    return;
}
}   // namespace f4m_1428c67f0

// @f4 0x1428c67f0
// BSNiAlphaPropertyTestRefController::LinkObject   bsnialphapropertytestrefcontroller.cpp:42
namespace f4m_1428c6800 {
// src: PC_PDB_2019 0x1428c6800
class NiStream;

// src: PC_PDB_2019 0x141c56430
class NiFloatInterpController
{
public:
    virtual void LinkObject(NiStream& arStream);
};

class BSNiAlphaPropertyTestRefController : public NiFloatInterpController
{
public:
    virtual void LinkObject(NiStream& arStream);
};

// src: PC_PDB_2019 0x1428c6800
void BSNiAlphaPropertyTestRefController::LinkObject(NiStream& arStream)
{
    NiFloatInterpController::LinkObject(arStream);
}
}   // namespace f4m_1428c6800

// @f4 0x1428c6800
// BSNiAlphaPropertyTestRefController::RegisterStreamables   bsnialphapropertytestrefcontroller.cpp:50
namespace f4m_1428c6810 {
void NiFloatInterpController_RegisterStreamables();

void BSNiAlphaPropertyTestRefController_RegisterStreamables(void)
{
    NiFloatInterpController_RegisterStreamables();
    return;
}
}   // namespace f4m_1428c6810

// @f4 0x1428c6810
// BSNiAlphaPropertyTestRefController::SaveBinary   bsnialphapropertytestrefcontroller.cpp:57
namespace f4m_1428c6820 {
void NiFloatInterpController_SaveBinary();

void BSNiAlphaPropertyTestRefController_SaveBinary(void)
{
    NiFloatInterpController_SaveBinary();
    return;
}
}   // namespace f4m_1428c6820

// @f4 0x1428c6820
// BSNiAlphaPropertyTestRefController::IsEqual   bsnialphapropertytestrefcontroller.cpp:65
namespace f4m_1428c6830 {
void NiFloatInterpController_IsEqual();

void BSNiAlphaPropertyTestRefController_IsEqual(void)
{
    NiFloatInterpController_IsEqual();
    return;
}
}   // namespace f4m_1428c6830

// @f4 0x1428c6830
// BSNiAlphaPropertyTestRefController::CreateObject   bsnialphapropertytestrefcontroller.cpp:22
namespace f4m_1428c6840 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_14309d478[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void NiFloatInterpController_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;

struct AutoTag_1428c6840 {
    uint32_t prev;
    AutoTag_1428c6840(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag_1428c6840() {
        etMemContextS = prev;
    }
};

struct CreatedObj_1428c6840 {
    void* vtbl;
};

static inline void* GetMemMgr_1428c6840() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and initializes a BSNiAlphaPropertyTestRefController instance under TLS tag 0x3b.
// src: reasoned name
void* Create_BSNiAlphaPropertyTestRefController_1428c6840()
{
    AutoTag_1428c6840 guard(0x3b);
    CreatedObj_1428c6840* obj = (CreatedObj_1428c6840*)MemoryManager_Allocate(GetMemMgr_1428c6840(), 0x50, 0, false);
    if (obj) {
        NiFloatInterpController_ctor(obj);
        obj->vtbl = DAT_14309d478;
        return obj;
    }
    return 0;
}
}   // namespace f4m_1428c6840

// @f4 0x1428c68e0
// BSNiAlphaPropertyTestRefController::Update   bsnialphapropertytestrefcontroller.cpp:82
namespace f4m_1428c68f0 {
extern float NiInterpController_INVALID_TIME;extern float DAT_142c75d78;struct Target{void* field0;void* field8;void* field10;void* field18;void* field20;unsigned short field28;unsigned char value;};struct Interpolator{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();virtual void v32();virtual void v33();virtual void v34();virtual void v35();virtual void v36();virtual void v37();virtual void v38();virtual void v39();virtual void v40();virtual void v41();virtual void v42();virtual void v43();virtual bool Update(float,Target*,float&);virtual void v45();virtual void v46();virtual void v47();virtual void v48();virtual void v49();virtual void v50();virtual void v51();virtual void v52();virtual void v53();virtual void v54();virtual void v55();virtual void v56();virtual bool AlwaysUpdate();};struct Controller{void* vtable;void* field08;unsigned short flags;unsigned short field12;unsigned field14;void* field18;void* field20;void* field28;float time;unsigned field34;Target* target;void* field40;Interpolator* interpolator;bool NiTimeController_DontDoUpdate(float);void BSNiAlphaPropertyTestRefController_Update(float&);};void Controller::BSNiAlphaPropertyTestRefController_Update(float& input){bool b=(flags&0x20)!=0;if((unsigned char)b&1)time=NiInterpController_INVALID_TIME;else if(NiTimeController_DontDoUpdate(input)){if(!interpolator || !interpolator->AlwaysUpdate())return;}if(interpolator){float value;if(interpolator->Update(time,target,value)){if(target){float limit=255.0f;if(value>limit)value=limit;else if(!(value>=0))value=0;target->value=(unsigned char)value;}}}}
}   // namespace f4m_1428c68f0

// @f4 0x1428c6990
// BSNiAlphaPropertyTestRefController::InterpTargetIsCorrectType   bsnialphapropertytestrefcontroller.cpp:113
namespace f4m_1428c69a0 {
struct TypeInfo { const char* name; TypeInfo* parent; };
extern TypeInfo NiAlphaProperty_ms_RTTI;
struct Object { virtual void slot0(); virtual void slot1(); virtual TypeInfo* getType(); };
struct Controller { bool BSNiAlphaPropertyTestRefController_InterpTargetIsCorrectType(Object* object) const; };
// Checks the object's runtime type and its ancestors.
bool Controller::BSNiAlphaPropertyTestRefController_InterpTargetIsCorrectType(Object* object) const {
 if(object) {
  TypeInfo* type=object->getType();
  if(type) { do { if(type==&NiAlphaProperty_ms_RTTI) return true; type=type->parent; } while(type); }
 }
 return false;
}
}   // namespace f4m_1428c69a0

// @f4 0x1428c69e0
// BSNiAlphaPropertyTestRefController::GetTargetFloatValue   bsnialphapropertytestrefcontroller.cpp:120
namespace f4m_1428c69f0 {
// Stand-in for the alpha property read by this controller.  src: RTTI / layout from the access at +0x2a
struct NiAlphaPropertyStub {
    uint8_t unk00[0x2a];
    uint8_t alpha;
};

// BSNiAlphaPropertyTestRefController, virtual function slot 64.  src: RTTI
class BSNiAlphaPropertyTestRefController {
    uint8_t unk00[0x38];
    NiAlphaPropertyStub* alphaProperty;
public:
    void BSNiAlphaPropertyTestRefController_GetTargetFloatValue(float* out);
};

void BSNiAlphaPropertyTestRefController::BSNiAlphaPropertyTestRefController_GetTargetFloatValue(float* out) {
    NiAlphaPropertyStub* prop = alphaProperty;
    if (prop) {
        *out = (float)prop->alpha;
    } else {
        *out = 0.0f;
    }
}
}   // namespace f4m_1428c69f0

// @f4 0x1428c6a10
// CreateNS_BSNiAlphaPropertyTestRefController::Create   bsnialphapropertytestrefcontroller.cpp:22
namespace f4m_1428c6a20 {
void BSNiAlphaPropertyTestRefController_CreateObject();

void CreateNS_BSNiAlphaPropertyTestRefController_Create(void)
{
    BSNiAlphaPropertyTestRefController_CreateObject();
    return;
}
}   // namespace f4m_1428c6a20

// @f4 0x1428c6a20
// BSNiAlphaPropertyTestRefController::BSNiAlphaPropertyTestRefController   bsnialphapropertytestrefcontroller.h:33
namespace f4m_1428c6a30 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void NiFloatInterpController_ctor(ConstructedObject* object);

extern const char DAT_14309d478;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSNiAlphaPropertyTestRefController_ctor(ConstructedObject* object)
{
    NiFloatInterpController_ctor(object);
    object->vtable = &DAT_14309d478;
    return object;
}
}   // namespace f4m_1428c6a30

// @f4 0x1428c6a50
// BSNiAlphaPropertyTestRefController::~BSNiAlphaPropertyTestRefController
namespace f4m_1428c6a60 {
struct RefCounted
{
	virtual ~RefCounted() {}
	virtual void DeleteThis() {}
	long refCount;

	void DecRef()
	{
		if ( _InterlockedDecrement( &refCount ) == 0 )
		{
			DeleteThis();
		}
	}
};

struct Container
{
	uint64_t unk_field_1;
	uint64_t unk_field_2;
	uint64_t unk_field_3;
	uint64_t unk_field_4;
	uint64_t unk_field_5;
	uint64_t unk_field_6;
	uint64_t unk_field_7;
	uint64_t unk_field_8;
	uint64_t unk_field_9;
	RefCounted* refCountedPtr;
};

extern "C" void NiTimeController_dtor(void* param);

void BSNiAlphaPropertyTestRefController_dtor(Container* container)
{
	RefCounted* ptr = container->refCountedPtr;
	if ( ptr )
	{
		ptr->DecRef();
	}
	NiTimeController_dtor(container);
}
}   // namespace f4m_1428c6a60

// @f4 0x1428c6a80
// BSNiAlphaPropertyTestRefController::`scalar deleting destructor'
namespace f4m_1428c6a90 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void NiTimeController_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSNiAlphaPropertyTestRefController_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[9]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    NiTimeController_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1428c6a90

// @f4 0x1428c6af0
// BSNiAlphaPropertyTestRefController::GetRTTI   bsnialphapropertytestrefcontroller.h:26
namespace f4m_1428c6b00 {
class NiRTTI;
class BSNiAlphaPropertyTestRefController;
extern const NiRTTI BSNiAlphaPropertyTestRefController_ms_RTTI;

// src: RTTI identifies the receiver of BSNiAlphaPropertyTestRefController_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSNiAlphaPropertyTestRefController_GetRTTI(const BSNiAlphaPropertyTestRefController*)
{
    return &BSNiAlphaPropertyTestRefController_ms_RTTI;
}
}   // namespace f4m_1428c6b00

// @f4 0x142b4fc10
// `dynamic initializer for 'BSNiAlphaPropertyTestRefController::ms_RTTI''   bsnialphapropertytestrefcontroller.cpp:20
namespace f4m_142b4fc20 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSNiAlphaPropertyTestRefController_ms_RTTI;
extern TypeInfo NiFloatInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSNiAlphaPropertyTestRefController type by name.  src: STRING "BSNiAlphaPropertyTestRefController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSNiAlphaPropertyTestRefController_ms_RTTI, "BSNiAlphaPropertyTestRefController", &NiFloatInterpController_ms_RTTI);
}
}   // namespace f4m_142b4fc20
