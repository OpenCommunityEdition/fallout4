#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141c26160
// NiTransformController::CreateClone   nitransformcontroller.cpp:139
namespace f4m_141c26170 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142e1e9f8[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiSingleInterpController_ctor(void* mem);
void NiSingleInterpController_CopyMembers(void* self, void* prop, void* arg);
}

struct _141c26170_Tls {
    uint32_t prev;
    _141c26170_Tls(uint32_t v) : prev(etMemContextS) {
        etMemContextS = v;
    }
    ~_141c26170_Tls() {
        etMemContextS = prev;
    }
};

struct _141c26170_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty_141c26170(void* self, void* arg) {
    _141c26170_Tls guard(0x74);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _141c26170_Obj* obj = (_141c26170_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0x50, 0, false);
    if (obj) {
        NiSingleInterpController_ctor(obj);
        obj->vtbl = DAT_142e1e9f8;
    } else {
        obj = 0;
    }
    NiSingleInterpController_CopyMembers(self, obj, arg);
    return obj;
}
}   // namespace f4m_141c26170

// @f4 0x141c26240
// NiTransformController::LoadBinary   nitransformcontroller.cpp:154
namespace f4m_141c26250 {
void NiSingleInterpController_LoadBinary();

void NiTransformController_LoadBinary(void)
{
    NiSingleInterpController_LoadBinary();
    return;
}
}   // namespace f4m_141c26250

// @f4 0x141c26250
// NiTransformController::LinkObject   nitransformcontroller.cpp:159
namespace f4m_141c26260 {
void NiSingleInterpController_LinkObject();

void NiTransformController_LinkObject(void)
{
    NiSingleInterpController_LinkObject();
    return;
}
}   // namespace f4m_141c26260

// @f4 0x141c26260
// NiTransformController::RegisterStreamables   nitransformcontroller.cpp:164
namespace f4m_141c26270 {
void NiSingleInterpController_RegisterStreamables();

void NiTransformController_RegisterStreamables(void)
{
    NiSingleInterpController_RegisterStreamables();
    return;
}
}   // namespace f4m_141c26270

// @f4 0x141c26270
// NiTransformController::SaveBinary   nitransformcontroller.cpp:169
namespace f4m_141c26280 {
void NiSingleInterpController_SaveBinary();

void NiTransformController_SaveBinary(void)
{
    NiSingleInterpController_SaveBinary();
    return;
}
}   // namespace f4m_141c26280

// @f4 0x141c26280
// NiTransformController::IsEqual   nitransformcontroller.cpp:174
namespace f4m_141c26290 {
unsigned char NiSingleInterpController_IsEqual();

bool NiTransformController_IsEqual()
{
    unsigned char result = NiSingleInterpController_IsEqual();
    return result != 0;
}
}   // namespace f4m_141c26290

// @f4 0x141c262a0
// NiTransformController::CreateObject   nitransformcontroller.cpp:151
namespace f4m_141c262b0 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_142e1e9f8[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void NiSingleInterpController_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;

struct AutoTag_141c262b0 {
    uint32_t prev;
    AutoTag_141c262b0(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag_141c262b0() {
        etMemContextS = prev;
    }
};

struct CreatedObj_141c262b0 {
    void* vtbl;
};

static inline void* GetMemMgr_141c262b0() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and initializes a NiTransformController instance under TLS tag 0x74.
// src: reasoned name
void* Create_NiTransformController_141c262b0()
{
    AutoTag_141c262b0 guard(0x74);
    CreatedObj_141c262b0* obj = (CreatedObj_141c262b0*)MemoryManager_Allocate(GetMemMgr_141c262b0(), 0x50, 0, false);
    if (obj) {
        NiSingleInterpController_ctor(obj);
        obj->vtbl = DAT_142e1e9f8;
        return obj;
    }
    return 0;
}
}   // namespace f4m_141c262b0

// @f4 0x141c26350
// NiTransformController::NiTransformController   nitransformcontroller.cpp:29
namespace f4m_141c26360 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e1e9f8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiTransformController_ctor();
};
// Base class constructor.
void NiSingleInterpController_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiTransformController_ctor()
{
    NiSingleInterpController_ctor(this);
    vftable = DAT_142e1e9f8;
    return this;
}
}   // namespace f4m_141c26360

// @f4 0x141c26500
// NiTransformController::IsTransformController   nitransformcontroller.cpp:131
namespace f4m_141c26510 {
class NiTransformController;

bool NiTransformController_IsTransformController(const NiTransformController*)
{
    return true;
}
}   // namespace f4m_141c26510

// @f4 0x141c26640
// NiTransformController::SynchronizePoseInterpolator   nitransformcontroller.cpp:47
namespace f4m_141c26650 {
// src: PC_PDB_2019 (NiRTTI)
class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;          // 00
    const NiRTTI* m_pkBaseRTTI;    // 08
};

// NiTransformInterpolator::ms_RTTI
extern const NiRTTI NiTransformInterpolator_ms_RTTI;

// src: Gamebryo (NiObject, the first virtual functions)
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        for (const NiRTTI* pkTmp = GetRTTI(); pkTmp; pkTmp = pkTmp->GetBaseRTTI())
        {
            if (pkTmp == pkRTTI)
                return true;
        }
        return false;
    }

    static NiObject* DynamicCast(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)
            return 0;
        return pkObject->IsKindOf(pkRTTI) ? (NiObject*)pkObject : 0;
    }

    unsigned int m_uiRefCount;  // 08 (NiRefObject)
};

// src: Gamebryo (NiPoint3)
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    float x;
    float y;
    float z;
};

// src: Gamebryo (NiMatrix3; the game's rows are padded to four floats)
class NiMatrix3
{
public:
    float m_pEntry[3][4];
};

// src: Gamebryo (NiQuaternion)
class NiQuaternion
{
public:
    void FromRotation(const NiMatrix3& kRot);

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: Gamebryo (NiQuatTransform)
class NiQuatTransform
{
public:
    NiQuatTransform(NiPoint3 kTranslate, const NiQuaternion& kRotate, float fScale)
        : m_kTranslate(kTranslate), m_kRotate(kRotate), m_fScale(fScale) {}
    NiQuatTransform(const NiQuatTransform& kOther)
        : m_kTranslate(kOther.m_kTranslate), m_kRotate(kOther.m_kRotate), m_fScale(kOther.m_fScale) {}

    NiPoint3 m_kTranslate;      // 00
    NiQuaternion m_kRotate;     // 0c
    float m_fScale;             // 1c
};

// src: Gamebryo (NiTransform)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;         // 00
    NiPoint3 m_Translate;       // 30
    float m_fScale;             // 3c
};

// src: Gamebryo (NiObjectNET / NiAVObject, reduced to the local transform)
class NiObjectNET : public NiObject
{
};

class NiAVObject : public NiObjectNET
{
public:
    const NiMatrix3& GetRotate() const { return m_kLocal.m_Rotate; }
    const NiPoint3& GetTranslate() const { return m_kLocal.m_Translate; }
    float GetScale() const { return m_kLocal.m_fScale; }

    void* m_pkParent;           // 10
    void* m_spCollisionObject;  // 18
    void* m_pkWorldBound;       // 20
    void* m_pkExtraData;        // 28 (game layout, reduced)
    NiTransform m_kLocal;       // 30
};

// src: Gamebryo (NiInterpolator)
class NiInterpolator : public NiObject
{
public:
    float m_fLastTime;          // 10
};

// src: Gamebryo (NiTransformInterpolator)
class NiTransformInterpolator : public NiInterpolator
{
public:
    static NiTransformInterpolator* DynamicCast(const NiObject* pkObject)
    {
        return (NiTransformInterpolator*)NiObject::DynamicCast(&NiTransformInterpolator_ms_RTTI, pkObject);
    }

    void SetPoseValue(NiQuatTransform kPoseValue);
};

// src: Gamebryo (NiTimeController, the target)
class NiTimeController : public NiObject
{
public:
    unsigned short m_uFlags;    // 10
    float m_fFrequency;         // 14
    float m_fPhase;             // 18
    float m_fLoKeyTime;         // 1c
    float m_fHiKeyTime;         // 20
    float m_fStartTime;         // 24
    float m_fLastTime;          // 28
    float m_fWeightedLastTime;  // 2c
    float m_fScaledTime;        // 30
    NiObjectNET* m_pkTarget;    // 38
};

// src: PC_PDB_2019 (NiTransformController : NiSingleInterpController)
class NiTransformController : public NiTimeController
{
public:
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex);
};

// src: PC_PDB_2019 0x141c26650 (Gamebryo/CoreLibs/NiAnimation/NiTransformController.cpp)
// Sets the transform interpolator's pose to the target's current local transform.
void NiTransformController::SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex)
{
    NiTransformInterpolator* pkTransformInterp = NiTransformInterpolator::DynamicCast(pkInterp);
    NiAVObject* pkAVObject = (NiAVObject*)m_pkTarget;

    NiQuaternion kRotate;
    kRotate.FromRotation(pkAVObject->GetRotate());
    NiQuatTransform kValue(pkAVObject->GetTranslate(), kRotate, pkAVObject->GetScale());
    pkTransformInterp->SetPoseValue(kValue);
}
}   // namespace f4m_141c26650

// @f4 0x141c26730
// NiTransformController::CreateBlendInterpolator   nitransformcontroller.cpp:66
namespace f4m_141c26740 {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
unsigned int NiBlendAccumTransformInterpolator_ctor(unsigned __int64, unsigned int, float, unsigned int);
unsigned int NiBlendTransformInterpolator_ctor(unsigned __int64, unsigned int, float, unsigned int);

unsigned int NiTransformController_CreateBlendInterpolator(void*, void*, unsigned char auiArg2, unsigned char auiArg3, float afArg4, unsigned char auiArg5)
{
	if ((unsigned char)auiArg3)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x78, 0, false);
	if (!r1)
	{
	return 0;
	}
	return NiBlendAccumTransformInterpolator_ctor(r1, (unsigned char)((unsigned char)auiArg2), afArg4, (unsigned char)auiArg5);

	}
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r4 = (unsigned __int64)DAT_1438cc980.Allocate(0x48, 0, false);
	if (r4)
	{
	return NiBlendTransformInterpolator_ctor(r4, (unsigned char)((unsigned char)auiArg2), afArg4, (unsigned char)auiArg5);

	}
	return 0;
}
}   // namespace f4m_141c26740

// @f4 0x141c26800
// NiTransformController::InterpTargetIsCorrectType   nitransformcontroller.cpp:118
namespace f4m_141c26810 {
// Tells whether an object can be driven by this controller: true when the object's runtime type is NiAVObject or
// derives from it, found by walking the object's NiRTTI chain up to the root.
// Skyrim SE counterpart: NiTransformController::IsValidTransformTarget (skyrim_decomp, CC0)

// Gamebryo's runtime type record (layout after CommonLibF4 NiRTTI.h).
class NiRTTI
{
public:
    const char* name;
    NiRTTI* baseRTTI;
};

// NiAVObject's NiRTTI (src: CommonLibF4 Ni_RTTI::NiAVObject, id 317000)
extern NiRTTI NiAVObject_ms_RTTI;

class NiObjectNET
{
public:
    virtual ~NiObjectNET();
    virtual void DeleteThis();               // src: CommonLibF4 NiRefObject.h, slot 01
    virtual const NiRTTI* GetRTTI() const;   // src: CommonLibF4 NiObject.h, slot 02
};

// src: RTTI (NiTransformController); a private stand-in until include/ has the type.
class NiTransformController
{
public:
    bool NiTransformController_InterpTargetIsCorrectType(const NiObjectNET* target) const;
};

bool NiTransformController::NiTransformController_InterpTargetIsCorrectType(const NiObjectNET* target) const
{
    if (target)
    {
        for (const NiRTTI* rtti = target->GetRTTI(); rtti; rtti = rtti->baseRTTI)
        {
            if (rtti == &NiAVObject_ms_RTTI)
                return true;
        }
    }
    return false;
}
}   // namespace f4m_141c26810

// @f4 0x141c26850
// NiTransformController::InterpolatorIsCorrectType   nitransformcontroller.cpp:124
namespace f4m_141c26860 {
// NiTransformController_InterpolatorIsCorrectType: calls virtual function 51 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c26860 {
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

struct Object_141c26860 {
    uint64_t unk00;  // 00

    void NiTransformController_InterpolatorIsCorrectType(Inner_141c26860* a_object);
};

void Object_141c26860::NiTransformController_InterpolatorIsCorrectType(Inner_141c26860* a_object)
{
    a_object->Unk33();
}
}   // namespace f4m_141c26860

// @f4 0x141c26870
// CreateNS_NiTransformController::Create   nitransformcontroller.cpp:151
namespace f4m_141c26880 {
void NiTransformController_CreateObject();

void CreateNS_NiTransformController_Create(void)
{
    NiTransformController_CreateObject();
    return;
}
}   // namespace f4m_141c26880

// @f4 0x141c26880
// NiBlendAccumTransformInterpolator::AccumArrayItem::AccumArrayItem   niblendaccumtransforminterpolator.inl:17
namespace f4m_141c26890 {
uint64_t NiBlendAccumTransformInterpolator_AccumArrayItem_ClearValues(float, float);

extern float NiQuatTransform_INVALID_TRANSLATE;
extern float DAT_14384a53c;
extern float DAT_14384a540;
extern uint32_t NiQuatTransform_INVALID_ROTATE;
extern uint32_t DAT_145c0a84c;
extern uint32_t DAT_145c0a850;
extern uint32_t DAT_145c0a854;
extern float NiQuatTransform_INVALID_SCALE;

uint64_t NiBlendAccumTransformInterpolator_AccumArrayItem_ctor(uint64_t arg1)
{
    const float value1 = NiQuatTransform_INVALID_TRANSLATE;
    *reinterpret_cast<float*>(arg1 + 0x4) = value1;
    const float value3 = DAT_14384a53c;
    *reinterpret_cast<float*>(arg1 + 0x8) = value3;
    const float value5 = DAT_14384a540;
    *reinterpret_cast<float*>(arg1 + 0xc) = value5;
    const uint32_t value7 = NiQuatTransform_INVALID_ROTATE;
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value7;
    const uint32_t value9 = DAT_145c0a84c;
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = value9;
    const uint32_t value11 = DAT_145c0a850;
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value11;
    const uint32_t value13 = DAT_145c0a854;
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value13;
    const float value15 = NiQuatTransform_INVALID_SCALE;
    *reinterpret_cast<float*>(arg1 + 0x20) = value15;
    const float value17 = NiQuatTransform_INVALID_TRANSLATE;
    *reinterpret_cast<float*>(arg1 + 0x24) = value17;
    const float value19 = DAT_14384a53c;
    *reinterpret_cast<float*>(arg1 + 0x28) = value19;
    const float value21 = DAT_14384a540;
    *reinterpret_cast<float*>(arg1 + 0x2c) = value21;
    const uint32_t value23 = NiQuatTransform_INVALID_ROTATE;
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = value23;
    const uint32_t value25 = DAT_145c0a84c;
    *reinterpret_cast<uint32_t*>(arg1 + 0x34) = value25;
    const uint32_t value27 = DAT_145c0a850;
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = value27;
    const uint32_t value29 = DAT_145c0a854;
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = value29;
    const float value31 = NiQuatTransform_INVALID_SCALE;
    *reinterpret_cast<float*>(arg1 + 0x40) = value31;
    NiBlendAccumTransformInterpolator_AccumArrayItem_ClearValues(value31, value21);
    return arg1;
}
}   // namespace f4m_141c26890

// @f4 0x141c26a70
// NiTransformController::~NiTransformController
namespace f4m_141c26a80 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void NiTimeController_dtor(void* apThis);

void NiTransformController_dtor(char* apThis)
{
	RefCounted* pObject = *reinterpret_cast<RefCounted**>(apThis + 0x48);
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
	NiTimeController_dtor(apThis);
}
}   // namespace f4m_141c26a80

// @f4 0x141c26aa0
// NiBlendAccumTransformInterpolator::`scalar deleting destructor'
namespace f4m_141c26ab0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBlendAccumTransformInterpolator_dtor(void*, int);

void* NiBlendAccumTransformInterpolator_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiBlendAccumTransformInterpolator_dtor(apArg1, apArg2);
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
}   // namespace f4m_141c26ab0

// @f4 0x141c26b00
// NiTransformController::`scalar deleting destructor'
namespace f4m_141c26b10 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiInterpController;

void NiTimeController_dtor(NiInterpController* object);  // NiInterpController's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiTransformControllerMemberRef {
public:
    virtual ~NiTransformControllerMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVNiTransformController@@); the reference it holds at +0x48
struct NiTransformControllerDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiTransformControllerMemberRef* member;  // 48
};

// src: RTTI (slot 0 of NiTransformController's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x48 (an NiPointer), runs NiInterpController's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiTransformControllerDtorView* object, unsigned int flags)
{
    NiTransformControllerMemberRef* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    NiTimeController_dtor(reinterpret_cast<NiInterpController*>(object));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141c26b10

// @f4 0x141c26b70
// NiBlendAccumTransformInterpolator::AccumArrayItem::ClearValues   niblendaccumtransforminterpolator.inl:22
namespace f4m_141c26b80 {
// src: PC_PDB_2019 0x141c26b80 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (members, SetX and its parameter)
class NiQuaternion
{
public:
    void SetX(float fX) { m_fX = fX; }

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: PDB 1.10.155 (members, the validity setters, MakeInvalid and their parameters); a part is invalid when its first
// value is -FLT_MAX
class NiQuatTransform
{
public:
    void SetTranslateValid(bool bValid)
    {
        if (!bValid)
            m_kTranslate.x = -FLT_MAX;
    }
    void SetRotateValid(bool bValid)
    {
        if (!bValid)
            m_kRotate.SetX(-FLT_MAX);
    }
    void SetScaleValid(bool bValid)
    {
        if (!bValid)
            m_fScale = -FLT_MAX;
    }
    void MakeInvalid()
    {
        SetTranslateValid(false);
        SetRotateValid(false);
        SetScaleValid(false);
    }

private:
    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};

// src: PDB 1.10.155 (members, assignment, X / Y / Z / W, Set and their parameters)
class NiPoint4
{
public:
    struct NiPoint4Struct
    {
        float x;
        float y;
        float z;
        float w;
    };

    const NiPoint4& operator=(const NiPoint4& arRhs)
    {
        Set(arRhs.X(), arRhs.Y(), arRhs.Z(), arRhs.W());
        return *this;
    }

    float X() const { return v.x; }
    float Y() const { return v.y; }
    float Z() const { return v.z; }
    float W() const { return v.w; }

    void Set(float fX, float fY, float fZ, float fW)
    {
        m_pt[0] = fX;
        m_pt[1] = fY;
        m_pt[2] = fZ;
        m_pt[3] = fW;
    }

    union
    {
        NiPoint4Struct v;
        float m_pt[4];
    };
};

// src: PDB 1.10.155 (member)
class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

// NiMatrix3::IDENTITY (src: PDB 1.10.155), a static member the shared map does not name
extern const NiMatrix3 NiMatrix3_IDENTITY;

// src: PDB 1.10.155 (the nested AccumArrayItem: members, ClearValues)
class NiBlendAccumTransformInterpolator
{
public:
    class AccumArrayItem
    {
    public:
        void ClearValues();

    private:
        float m_fLastTime;
        NiQuatTransform m_kLastValue;
        NiQuatTransform m_kDeltaValue;
        uint8_t unknown044[0xC];
        NiMatrix3 m_kRefFrame;
    };
};

// Forgets what was accumulated: no last time, the last and delta transforms invalid, the identity as reference frame.
void NiBlendAccumTransformInterpolator::AccumArrayItem::ClearValues()
{
    m_fLastTime = -FLT_MAX;
    m_kLastValue.MakeInvalid();
    m_kDeltaValue.MakeInvalid();
    m_kRefFrame = NiMatrix3_IDENTITY;
}
}   // namespace f4m_141c26b80

// @f4 0x141c26c40
// NiBlendAccumTransformInterpolator::GetRTTI   niblendaccumtransforminterpolator.h:29
namespace f4m_141c26c50 {
struct NiRTTI;
extern const NiRTTI NiBlendAccumTransformInterpolator_ms_RTTI;

class NiBlendAccumTransformInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendAccumTransformInterpolator::GetRTTI() const
{
    return &NiBlendAccumTransformInterpolator_ms_RTTI;
}
}   // namespace f4m_141c26c50

// @f4 0x141c26c50
// NiTransformController::GetRTTI   nitransformcontroller.h:25
namespace f4m_141c26c60 {
struct NiRTTI;
extern const NiRTTI NiTransformController_ms_RTTI;

class NiTransformController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTransformController::GetRTTI() const
{
    return &NiTransformController_ms_RTTI;
}
}   // namespace f4m_141c26c60

// @f4 0x141c26c60
// NiTransformInterpolator::SetPoseRotate   nitransforminterpolator.inl:120
namespace f4m_141c26c70 {
extern "C" void NiTransformData_ReplaceRotAnim(void* self, void* a, int32_t b, int32_t c);

// A four-word vector stored at 0x24 and a target pointer at 0x38.  src: reasoned name
struct Target {
    uint8_t pad000[0x24];
    uint32_t x;      // 0x24
    uint32_t y;      // 0x28
    uint32_t z;      // 0x2c
    uint32_t w;      // 0x30
    uint32_t pad34;  // 0x34
    void* target;    // 0x38
};

// Copies the four words and refreshes the target when one is set.  src: reasoned name
void NiTransformInterpolator_SetPoseRotate(Target* self, const uint32_t* words)
{
    self->x = words[0];
    self->y = words[1];
    self->z = words[2];
    self->w = words[3];

    if (self->target != NULL)
        NiTransformData_ReplaceRotAnim(self->target, NULL, 0, 0);
}
}   // namespace f4m_141c26c70

// @f4 0x141c26c90
// NiTransformInterpolator::SetPoseScale   nitransforminterpolator.inl:168
namespace f4m_141c26ca0 {
uint64_t NiTransformData_ReplaceScaleAnim(uint64_t, uint32_t, uint32_t, uint32_t);

void NiTransformInterpolator_SetPoseScale(uint64_t arg1, float arg2)
{
    *reinterpret_cast<float*>(arg1 + 0x34) = arg2;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    if (value2 == 0) {
        return;
    }
    NiTransformData_ReplaceScaleAnim(value2, 0, 0, 0);
    return;
}
}   // namespace f4m_141c26ca0

// @f4 0x141c26cb0
// NiTransformInterpolator::SetPoseTranslate   nitransforminterpolator.inl:73
namespace f4m_141c26cc0 {
uint64_t NiTransformData_ReplacePosAnim(uint64_t, uint32_t, uint32_t, uint32_t);

uint64_t NiTransformInterpolator_SetPoseTranslate(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    if (value7 == 0) {
        return static_cast<uint64_t>(value5);
    }
    return NiTransformData_ReplacePosAnim(value7, 0, 0, 0);
}
}   // namespace f4m_141c26cc0

// @f4 0x141c26da0
// NiBlendAccumTransformInterpolator::Update   niblendaccumtransforminterpolator.h:53
namespace f4m_141c26db0 {
void NiInterpolator_Update();

void NiBlendAccumTransformInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}
}   // namespace f4m_141c26db0

// @f4 0x141c26db0
// NiBlendAccumTransformInterpolator::Update   niblendaccumtransforminterpolator.h:55
namespace f4m_141c26dc0 {
void NiInterpolator_Update_2();

void NiBlendAccumTransformInterpolator_Update_2(void)
{
    NiInterpolator_Update_2();
    return;
}
}   // namespace f4m_141c26dc0

// @f4 0x141c26dc0
// NiBlendAccumTransformInterpolator::Update   niblendaccumtransforminterpolator.h:54
namespace f4m_141c26dd0 {
void NiInterpolator_Update_3();

void NiBlendAccumTransformInterpolator_Update_3(void)
{
    NiInterpolator_Update_3();
    return;
}
}   // namespace f4m_141c26dd0

// @f4 0x141c26dd0
// NiBlendAccumTransformInterpolator::Update   niblendaccumtransforminterpolator.h:56
namespace f4m_141c26de0 {
void NiInterpolator_Update_4();

void NiBlendAccumTransformInterpolator_Update_4(void)
{
    NiInterpolator_Update_4();
    return;
}
}   // namespace f4m_141c26de0

// @f4 0x141c26de0
// NiBlendAccumTransformInterpolator::Update   niblendaccumtransforminterpolator.h:52
namespace f4m_141c26df0 {
void NiInterpolator_Update_5();

void NiBlendAccumTransformInterpolator_Update_5(void)
{
    NiInterpolator_Update_5();
    return;
}
}   // namespace f4m_141c26df0

// @f4 0x142af0cb0
// `dynamic initializer for 'NiTransformController::ms_RTTI''   nitransformcontroller.cpp:25
namespace f4m_142af0cc0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTransformController_ms_RTTI;
extern TypeInfo NiSingleInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTransformController type by name.  src: STRING "NiTransformController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiTransformController_ms_RTTI, "NiTransformController", &NiSingleInterpController_ms_RTTI);
}
}   // namespace f4m_142af0cc0
