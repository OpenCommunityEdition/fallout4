#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <stddef.h>
#include <new>
#include <xmmintrin.h>
#include <type_traits>

// @f4 0x141c39d60
// NiColorExtraDataController::CreateClone   nicolorextradatacontroller.cpp:110
namespace f4m_141c39d70 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142e21c28[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiExtraDataController_ctor(void* mem);
void NiExtraDataController_CopyMembers(void* self, void* prop, void* arg);
}

struct _141c39d70_Tls {
    uint32_t prev;
    _141c39d70_Tls(uint32_t v) : prev(etMemContextS) {
        etMemContextS = v;
    }
    ~_141c39d70_Tls() {
        etMemContextS = prev;
    }
};

struct _141c39d70_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty_141c39d70(void* self, void* arg) {
    _141c39d70_Tls guard(0x74);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _141c39d70_Obj* obj = (_141c39d70_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0x60, 0, false);
    if (obj) {
        NiExtraDataController_ctor(obj);
        obj->vtbl = DAT_142e21c28;
    } else {
        obj = 0;
    }
    NiExtraDataController_CopyMembers(self, obj, arg);
    return obj;
}
}   // namespace f4m_141c39d70

// @f4 0x141c39e40
// NiColorExtraDataController::LoadBinary   nicolorextradatacontroller.cpp:126
namespace f4m_141c39e50 {
void NiExtraDataController_LoadBinary();

void NiColorExtraDataController_LoadBinary(void)
{
    NiExtraDataController_LoadBinary();
    return;
}
}   // namespace f4m_141c39e50

// @f4 0x141c39e50
// NiColorExtraDataController::LinkObject   nicolorextradatacontroller.cpp:131
namespace f4m_141c39e60 {
void NiExtraDataController_LinkObject();

void NiColorExtraDataController_LinkObject(void)
{
    NiExtraDataController_LinkObject();
    return;
}
}   // namespace f4m_141c39e60

// @f4 0x141c39e60
// NiColorExtraDataController::RegisterStreamables   nicolorextradatacontroller.cpp:136
namespace f4m_141c39e70 {
void NiExtraDataController_RegisterStreamables();

void NiColorExtraDataController_RegisterStreamables(void)
{
    NiExtraDataController_RegisterStreamables();
    return;
}
}   // namespace f4m_141c39e70

// @f4 0x141c39e70
// NiColorExtraDataController::SaveBinary   nicolorextradatacontroller.cpp:141
namespace f4m_141c39e80 {
void NiExtraDataController_SaveBinary();

void NiColorExtraDataController_SaveBinary(void)
{
    NiExtraDataController_SaveBinary();
    return;
}
}   // namespace f4m_141c39e80

// @f4 0x141c39e80
// NiColorExtraDataController::IsEqual   nicolorextradatacontroller.cpp:146
namespace f4m_141c39e90 {
void NiExtraDataController_IsEqual();

void NiColorExtraDataController_IsEqual(void)
{
    NiExtraDataController_IsEqual();
    return;
}
}   // namespace f4m_141c39e90

// @f4 0x141c39e90
// NiColorExtraDataController::CreateObject   nicolorextradatacontroller.cpp:122
namespace f4m_141c39ea0 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_142e21c28[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void NiExtraDataController_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;

struct AutoTag_141c39ea0 {
    uint32_t prev;
    AutoTag_141c39ea0(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag_141c39ea0() {
        etMemContextS = prev;
    }
};

struct CreatedObj_141c39ea0 {
    void* vtbl;
};

static inline void* GetMemMgr_141c39ea0() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and initializes a NiColorExtraDataController instance under TLS tag 0x74.
// src: reasoned name
void* Create_NiColorExtraDataController_141c39ea0()
{
    AutoTag_141c39ea0 guard(0x74);
    CreatedObj_141c39ea0* obj = (CreatedObj_141c39ea0*)MemoryManager_Allocate(GetMemMgr_141c39ea0(), 0x60, 0, false);
    if (obj) {
        NiExtraDataController_ctor(obj);
        obj->vtbl = DAT_142e21c28;
        return obj;
    }
    return 0;
}
}   // namespace f4m_141c39ea0

// @f4 0x141c39f40
// NiColorExtraDataController::NiColorExtraDataController   nicolorextradatacontroller.cpp:30
namespace f4m_141c39f50 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void NiExtraDataController_ctor_2(ConstructedObject* object);

extern const char DAT_142e21c28;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* NiColorExtraDataController_ctor(ConstructedObject* object)
{
    NiExtraDataController_ctor_2(object);
    object->vtable = &DAT_142e21c28;
    return object;
}
}   // namespace f4m_141c39f50

// @f4 0x141c39f70
// NiColorExtraDataController::Update   nicolorextradatacontroller.cpp:72
namespace f4m_141c39f80 {
struct Color4
{
    float r,g,b,a;
    Color4(float red=0,float green=0,float blue=0,float alpha=0){r=red;g=green;b=blue;a=alpha;}
};

struct ColorInterpolator {
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void slot23();
virtual void slot24();
virtual void slot25();
virtual void slot26();
virtual void slot27();
virtual void slot28();
virtual void slot29();
virtual void slot30();
virtual void slot31();
virtual void slot32();
virtual void slot33();
virtual void slot34();
virtual void slot35();
virtual void slot36();
virtual void slot37();
virtual void slot38();
virtual void slot39();
virtual void slot40();
virtual bool Query(float,void*,Color4*);
virtual void slot42();
virtual void slot43();
virtual void slot44();
virtual void slot45();
virtual void slot46();
virtual void slot47();
virtual void slot48();
virtual void slot49();
virtual void slot50();
virtual void slot51();
virtual void slot52();
virtual void slot53();
virtual void slot54();
virtual void slot55();
virtual void slot56();
virtual bool IsReady();
};

struct ColorController
{
    char pad00[0x10];
    uint16_t flags;
    char pad12[0x1e];
    float time;
    char pad34[4];
    void* shape;
    char pad40[8];
    ColorInterpolator* query;
    char pad50[8];
    void* listener;

    void NiColorExtraDataController_Update(const float* delta);
    bool IsForced() const { return ((flags >> 5) & 1) != 0; }
};

extern float NiInterpController_INVALID_TIME;
bool NiTimeController_DontDoUpdate(ColorController* updater, float delta);
void NiColorExtraData_SetValue(void* listener, Color4 result);

void ColorController::NiColorExtraDataController_Update(const float* delta)
{
    if (IsForced()) {
        time = NiInterpController_INVALID_TIME;
    } else if (NiTimeController_DontDoUpdate(this, *delta)) {
        
        if (!query || !query->IsReady())
            return;
    }
    
    if (query) {
        Color4 result;
        if (query->Query( time, shape, &result) && listener)
            NiColorExtraData_SetValue(listener, result);
    }
}
}   // namespace f4m_141c39f80

// @f4 0x141c3a020
// NiColorExtraDataController::CreatePoseInterpolator   nicolorextradatacontroller.cpp:39
namespace f4m_141c3a030 {
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void MemoryManager_UpdateInitState(MemoryManager*,int*);typedef __m128 Value;struct Retained{void* field0;void* field8;void* field10;float x,y,z,w;Value GetValue()const{return _mm_loadu_ps(&x); }};struct Interpolator_FUN_141c1f090{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;Interpolator_FUN_141c1f090(const Value&) throw();};
struct Controller{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;Retained* retained;Interpolator_FUN_141c1f090* NiColorExtraDataController_CreatePoseInterpolator(unsigned short);};
Interpolator_FUN_141c1f090* Controller::NiColorExtraDataController_CreatePoseInterpolator(unsigned short index){if(DAT_1438cce00!=2)MemoryManager_UpdateInitState(&DAT_1438cc980,&DAT_1438cce00);void* memory=DAT_1438cc980.Allocate(sizeof(Interpolator_FUN_141c1f090),0,false);if(memory)return new(memory)Interpolator_FUN_141c1f090(retained->GetValue());return 0;}
}   // namespace f4m_141c3a030

// @f4 0x141c3a090
// NiColorExtraDataController::SynchronizePoseInterpolator   nicolorextradatacontroller.cpp:48
namespace f4m_141c3a0a0 {
// src: modding community (Gamebryo NiRTTI: name, then the base class's RTTI)
struct ColorControllerRTTI {
    const char* name;                  // 00
    const ColorControllerRTTI* base;   // 08
};

extern ColorControllerRTTI NiColorInterpolator_ms_RTTI;  // NiColorInterpolator::ms_RTTI (the class the interpolator must derive from)

// src: modding community (Gamebryo NiObject: GetRTTI is vtable slot 2)
class ColorControllerObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual const ColorControllerRTTI* GetRTTI();  // slot 2
};

// src: modding community (Gamebryo NiColorA)
struct NiColorA {
    float r;
    float g;
    float b;
    float a;
};

// src: reasoned layout: NiColorExtraData holds its color at +0x18
struct ColorExtraDataView {
    void* unk00;
    void* unk08;
    void* unk10;
    NiColorA color;  // 18
};

// src: RTTI (.?AVNiColorExtraDataController@@); fields from this function
struct ColorExtraDataControllerView {
    void* vtable;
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
    ColorExtraDataView* extraData;  // 58
};

// src: modding community (Gamebryo NiIsKindOf, inlined)
inline bool IsKindOf(const ColorControllerRTTI* rtti, ColorControllerObject* object)
{
    if (!object) {
        return false;
    }
    for (const ColorControllerRTTI* r = object->GetRTTI(); r; r = r->base) {
        if (r == rtti) {
            return true;
        }
    }
    return false;
}

void NiColorInterpolator_SetPoseValue(ColorControllerObject* interpolator, NiColorA value);  // NiColorInterpolator::SetPoseValue (modding-community name)

// src: modding community (NiInterpController slot 59, overridden by NiColorExtraDataController) and RTTI. Gives the
// interpolator (when it is a NiColorInterpolator) the extra data's current color as its pose value.
void NiColorExtraDataController_SynchronizePoseInterpolator(ColorExtraDataControllerView* controller, ColorControllerObject* interpolator)
{
    ColorControllerObject* color;
    if (!interpolator) {
        color = 0;
    } else {
        bool kind = IsKindOf(&NiColorInterpolator_ms_RTTI, interpolator);
        color = kind ? interpolator : 0;
    }
    NiColorInterpolator_SetPoseValue(color, controller->extraData->color);
}
}   // namespace f4m_141c3a0a0

// @f4 0x141c3a110
// NiColorExtraDataController::CreateBlendInterpolator   nicolorextradatacontroller.cpp:63
namespace f4m_141c3a120 {
struct MemoryManager;
struct ColorInterpolator;
struct ColorExtraDataController;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
ColorInterpolator* NiBlendColorInterpolator_ctor(void* memory, bool useDefault, float time, bool initialize);

ColorInterpolator* NiColorExtraDataController_CreateBlendInterpolator(ColorExtraDataController* controller, void* target, bool useDefault,
                                void* context, float time, bool initialize)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x60, 0, false);
    return memory ? NiBlendColorInterpolator_ctor(memory, useDefault, time, initialize) : 0;
}
}   // namespace f4m_141c3a120

// @f4 0x141c3a180
// NiColorExtraDataController::NiColorExtraDataController   nicolorextradatacontroller.cpp:34
namespace f4m_141c3a190 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e21c28[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiColorExtraDataController_ctor_2();
};
// Base class constructor.
void NiExtraDataController_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiColorExtraDataController_ctor_2()
{
    NiExtraDataController_ctor(this);
    vftable = DAT_142e21c28;
    return this;
}
}   // namespace f4m_141c3a190

// @f4 0x141c3a1b0
// NiColorExtraDataController::InterpolatorIsCorrectType   nicolorextradatacontroller.cpp:100
namespace f4m_141c3a1c0 {
// NiColorExtraDataController_InterpolatorIsCorrectType: calls virtual function 50 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c3a1c0 {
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
    virtual void Unk32();  // 190
};

struct Object_141c3a1c0 {
    uint64_t unk00;  // 00

    void NiColorExtraDataController_InterpolatorIsCorrectType(Inner_141c3a1c0* a_object);
};

void Object_141c3a1c0::NiColorExtraDataController_InterpolatorIsCorrectType(Inner_141c3a1c0* a_object)
{
    a_object->Unk32();
}
}   // namespace f4m_141c3a1c0

// @f4 0x141c3a1d0
// CreateNS_NiColorExtraDataController::Create   nicolorextradatacontroller.cpp:122
namespace f4m_141c3a1e0 {
void NiColorExtraDataController_CreateObject();

void CreateNS_NiColorExtraDataController_Create(void)
{
    NiColorExtraDataController_CreateObject();
    return;
}
}   // namespace f4m_141c3a1e0

// @f4 0x141c3a1e0
// NiColorExtraDataController::~NiColorExtraDataController
namespace f4m_141c3a1f0 {
void NiExtraDataController_dtor();

void NiColorExtraDataController_dtor(void)
{
    NiExtraDataController_dtor();
    return;
}
}   // namespace f4m_141c3a1f0

// @f4 0x141c3a1f0
// NiColorExtraDataController::`scalar deleting destructor'
namespace f4m_141c3a200 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiExtraDataController_dtor(void*, int);

void* NiColorExtraDataController_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141c3a200

// @f4 0x141c3a250
// NiColorExtraDataController::GetRTTI   nicolorextradatacontroller.h:23
namespace f4m_141c3a260 {
struct NiRTTI;
extern const NiRTTI NiColorExtraDataController_ms_RTTI;

class NiColorExtraDataController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiColorExtraDataController::GetRTTI() const
{
    return &NiColorExtraDataController_ms_RTTI;
}
}   // namespace f4m_141c3a260

// @f4 0x141c3a260
// NiColorExtraData::GetValue   nicolorextradata.inl:27
namespace f4m_141c3a270 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword18To0And1CTo4And20To8And24ToC(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[6];
    dest[1] = src[7];
    dest[2] = src[8];
    dest[3] = src[9];
    return dest;
}
}   // namespace f4m_141c3a270

// @f4 0x142af17a0
// `dynamic initializer for 'NiColorExtraDataController::ms_RTTI''   nicolorextradatacontroller.cpp:24
namespace f4m_142af17b0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiColorExtraDataController_ms_RTTI;
extern TypeInfo NiExtraDataController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiColorExtraDataController type by name.  src: STRING "NiColorExtraDataController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiColorExtraDataController_ms_RTTI, "NiColorExtraDataController", &NiExtraDataController_ms_RTTI);
}
}   // namespace f4m_142af17b0
