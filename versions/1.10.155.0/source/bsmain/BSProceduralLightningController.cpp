#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include <windows.h>
#include "NiPoint3.h"
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141cf5100
// BSProceduralLightningController::CreateClone   bsprocedurallightningcontroller.cpp:498
namespace f4m_141cf5110 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext_141cf5110
{
    explicit ScopedMemoryContext_141cf5110(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141cf5110() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class NiCloningProcess;
class NiObject;

class BSProceduralLightningController
{
public:
    BSProceduralLightningController() throw();
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(BSProceduralLightningController* kDest, NiCloningProcess& kCloning) throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }

    char data08[0x1b0 - 0x8];
};

// src: PC_PDB_2019 0x141cf5110
NiObject* BSProceduralLightningController::CreateClone(NiCloningProcess& kCloning)
{
    ScopedMemoryContext_141cf5110 context(0x74);
    BSProceduralLightningController* clone = new BSProceduralLightningController;
    CopyMembers(clone, kCloning);
    return (NiObject*)clone;
}
}   // namespace f4m_141cf5110

// @f4 0x141cf51c0
// BSProceduralLightningController::CopyMembers   bsprocedurallightningcontroller.cpp:504
namespace f4m_141cf51d0 {
class NiCloningProcess;  // src: RTTI

class NiObject  // src: RTTI
{
public:
	NiObject* CreateSharedClone(NiCloningProcess& a_cloning);
};

class NiInterpolator;  // src: RTTI

class NiTimeController : public NiObject  // src: RTTI
{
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
	virtual void Unk33();
	virtual void Unk34();
	virtual void Unk35();
	virtual void Unk36();
	virtual void SetInterpolator(NiInterpolator* a_interpolator, uint16_t a_index);  // 1B8

	void CopyMembers(NiTimeController* a_dest, NiCloningProcess& a_cloning);
};

class MultiInterpController : public NiTimeController
{
public:
	void BSProceduralLightningController_CopyMembers(MultiInterpController* a_dest, NiCloningProcess& a_cloning);

	uint8_t   unk008[0x120];
	NiObject* interpolators[9];  // 128
	uint32_t  unk170;            // 170
	uint16_t  unk174;            // 174
	uint16_t  pad176;            // 176
	uint32_t  unk178;            // 178
	uint32_t  unk17C;            // 17C
	uint32_t  unk180;            // 180
	uint32_t  unk184;            // 184
	uint32_t  unk188;            // 188
	uint32_t  unk18C;            // 18C
	uint32_t  unk190;            // 190
};

void MultiInterpController::BSProceduralLightningController_CopyMembers(MultiInterpController* a_dest, NiCloningProcess& a_cloning)
{
	NiTimeController::CopyMembers(a_dest, a_cloning);
	for (uint16_t i = 0; i < 9; ++i) {
		if (interpolators[i])
			a_dest->SetInterpolator(static_cast<NiInterpolator*>(static_cast<void*>(interpolators[i]->CreateSharedClone(a_cloning))), i);
	}
	a_dest->unk170 = unk170;
	a_dest->unk174 = unk174;
	a_dest->unk178 = unk178;
	a_dest->unk17C = unk17C;
	a_dest->unk180 = unk180;
	a_dest->unk184 = unk184;
	a_dest->unk188 = unk188;
	a_dest->unk18C = unk18C;
	a_dest->unk190 = unk190;
}
}   // namespace f4m_141cf51d0

// @f4 0x141cf52c0
// BSProceduralLightningController::LoadBinary   bsprocedurallightningcontroller.cpp:565
namespace f4m_141cf52d0 {
// Loads a procedural lightning controller: its base controller's data, nine links, the two parts at +0x170 and
// +0x178, then one more link.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (NiStream)
class NiStream
{
public:
    void NiStream_ReadLinkID();   // reads one link of the object being loaded
};

// The part at +0x170 of the controller (its type is not named by an allowed source)
struct ProceduralLightningPart170
{
    void Lightning_GenerationParams_LoadBinary(NiStream& stream);

    unsigned char unknown000[0x8];
};

// The part at +0x178 of the controller (its type is not named by an allowed source)
struct ProceduralLightningPart178
{
    void Lightning_ProcessParams_LoadBinary(NiStream& stream);

    unsigned char unknown000[0x8];
};

// src: RTTI (NiObject)
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiTimeController; NiObject first)
class NiTimeController : public NiObject
{
public:
    void NiTimeController_LoadBinary(NiStream& stream);   // NiTimeController::LoadBinary (src: CommonLibF4 NiObject.h, slot 1B)

    unsigned char unknown010[0x38];
};

// src: RTTI (BSProceduralLightningController; NiTimeController first); its parts are named by their offset
class BSProceduralLightningController : public NiTimeController
{
public:
    void LoadBinary(NiStream& stream);   // src: CommonLibF4 NiObject.h (NiObject slot 1B; vtable from the f4decomp symbol map)

    unsigned char unknown048[0x128];
    ProceduralLightningPart170 unknown170;   // 170
    ProceduralLightningPart178 unknown178;   // 178
};

void BSProceduralLightningController::LoadBinary(NiStream& stream)
{
    NiTimeController_LoadBinary(stream);
    for (int32_t i = 0; i < 9; ++i)
        stream.NiStream_ReadLinkID();
    unknown170.Lightning_GenerationParams_LoadBinary(stream);
    unknown178.Lightning_ProcessParams_LoadBinary(stream);
    stream.NiStream_ReadLinkID();
}
}   // namespace f4m_141cf52d0

// @f4 0x141cf5330
// BSProceduralLightningController::LinkObject   bsprocedurallightningcontroller.cpp:600
namespace f4m_141cf5340 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiObject
{
public:
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long m_uiRefCount;     // 0x08
};

class NiStream
{
public:
    NiObject* GetObjectFromLinkID();
};

class NiTimeController
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void LinkObject(NiStream& arStream);
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void SetInterpolator(NiObject* apInterpolator, unsigned short ausIndex);

    char pad08[0x120 - 0x08];
};

// src: RTTI (class name)
// src: PC_PDB_2019 0x141cf5340
class BSProceduralLightningController : public NiTimeController
{
public:
    NiObject* spShaderProperty;     // 0x120

    virtual void LinkObject(NiStream& arStream);
};

void BSProceduralLightningController::LinkObject(NiStream& arStream)
{
    NiTimeController::LinkObject(arStream);
    for (unsigned short i = 0; i < 9; ++i)
        SetInterpolator(arStream.GetObjectFromLinkID(), i);
    NiObject* spNew = arStream.GetObjectFromLinkID();
    NiObject* old = spShaderProperty;
    if (old != spNew)
    {
        if (spNew)
            _InterlockedIncrement(&spNew->m_uiRefCount);
        spShaderProperty = spNew;
        if (old && AtomicDecrement(&old->m_uiRefCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_141cf5340

// @f4 0x141cf53d0
// BSProceduralLightningController::RegisterStreamables   bsprocedurallightningcontroller.cpp:636
namespace f4m_141cf53e0 {
// Registers the lightning controller with the stream: its base class's objects, then each of its nine
// interpolators and the object at +0x120 when present.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// src: RTTI (NiTimeController)
class NiTimeController : public NiObject
{
public:
    bool NiTimeController_RegisterStreamables(NiStream& stream);   // NiTimeController::RegisterStreamables, the base class's own
};

class NiInterpolator : public NiObject
{
};

// src: RTTI (BSProceduralLightningController); a private stand-in until include/ has the type.
class BSProceduralLightningController : public NiTimeController
{
public:
    bool BSProceduralLightningController_RegisterStreamables(NiStream& stream);

    unsigned char unknown010[0x110];
    NiObject* object120;
    NiInterpolator* interpolators[9];
};

bool BSProceduralLightningController::BSProceduralLightningController_RegisterStreamables(NiStream& stream)
{
    bool result = NiTimeController::NiTimeController_RegisterStreamables(stream);
    if (result)
    {
        for (uint32_t i = 0; i < 9; ++i)
        {
            if (interpolators[i])
                interpolators[i]->RegisterStreamables(stream);
        }
        if (object120)
            object120->RegisterStreamables(stream);
    }
    return result;
}
}   // namespace f4m_141cf53e0

// @f4 0x141cf5470
// BSProceduralLightningController::SaveBinary   bsprocedurallightningcontroller.cpp:549
namespace f4m_141cf5480 {
// Types not in shared headers (flagged: Q5)

struct NiStream;

struct NiStreamVtable
{
    void* m_slots[11];
    void (*SaveLinkID)(NiStream* arStream, void* pObject);
};

struct NiStream
{
    NiStreamVtable* m_vtable;
};

struct NiPointer_NiInterpolator
{
    void* m_pObject;
};

struct NiPointer_NiShadeProperty
{
    void* m_pObject;
};

struct GenerationParams
{
    int m_pad0;
    int m_pad1;
};

struct ProcessParams
{
    int m_pad;
};

struct BSProceduralLightningController
{
    char pad_0[0x120];
    NiPointer_NiShadeProperty spShaderProperty;   // +0x120
    NiPointer_NiInterpolator InterpolatorA[9];    // +0x128
    GenerationParams GenParams;                    // +0x170
    ProcessParams ProcParams;                      // +0x178
};

void NiTimeController_SaveBinary(BSProceduralLightningController* thisPtr, NiStream* arStream);
void Lightning_GenerationParams_SaveBinary(GenerationParams* params, NiStream* arStream);
void Lightning_ProcessParams_SaveBinary(ProcessParams* params, NiStream* arStream);

void BSProceduralLightningController_SaveBinary(BSProceduralLightningController* thisPtr, NiStream* arStream) // BSProceduralLightningController::SaveBinary  src: PDB 1.10.155
{
    NiTimeController_SaveBinary(thisPtr, arStream);
    NiPointer_NiInterpolator* InterpolatorA = thisPtr->InterpolatorA;
    for (__int64 i = 9; i != 0; --i)
    {
        arStream->m_vtable->SaveLinkID(arStream, InterpolatorA->m_pObject);
        ++InterpolatorA;
    }
    Lightning_GenerationParams_SaveBinary(&thisPtr->GenParams, arStream);
    Lightning_ProcessParams_SaveBinary(&thisPtr->ProcParams, arStream);
    arStream->m_vtable->SaveLinkID(arStream, thisPtr->spShaderProperty.m_pObject);
}
}   // namespace f4m_141cf5480

// @f4 0x141cf5500
// BSProceduralLightningController::IsEqual   bsprocedurallightningcontroller.cpp:658
namespace f4m_141cf5510 {
// Compares a lightning controller with another one of the same type.

// src: PC_PDB_2019 (class name)
class NiObject {
public:
    virtual ~NiObject();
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
    // src: PC_PDB_2019 0x141b94a90
    virtual bool IsEqual(NiObject* object);

    uint64_t unk08;
};

// src: PC_PDB_2019 (class name)
class NiTimeController : public NiObject {
public:
    // src: PC_PDB_2019 0x141ba6840
    virtual bool IsEqual(NiObject* object);

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

namespace BSProceduralGeometry {
    namespace Lightning {
        // src: PC_PDB_2019 (class name)
        struct GenerationParams {
            uint64_t unk00;
        };

        // src: PC_PDB_2019 (class name)
        struct ProcessParams {
            uint64_t unk00;
        };

        // src: PC_PDB_2019 0x141cdabb0
        bool operator==(const GenerationParams& lhs, const GenerationParams& rhs);
        // src: PC_PDB_2019 0x141cdae20
        bool operator==(const ProcessParams& lhs, const ProcessParams& rhs);
    }
}

// src: PC_PDB_2019 (class name)
class BSProceduralLightningController : public NiTimeController {
public:
    // src: PC_PDB_2019 0x141cf5510
    virtual bool IsEqual(NiObject* object);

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
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    NiObject* unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    BSProceduralGeometry::Lightning::GenerationParams generationParams;  // src: reasoned name
    BSProceduralGeometry::Lightning::ProcessParams processParams;        // src: reasoned name
};

// src: PC_PDB_2019 0x141cf5510
bool BSProceduralLightningController::IsEqual(NiObject* object)
{
    BSProceduralLightningController* other = static_cast<BSProceduralLightningController*>(object);

    bool equal = NiTimeController::IsEqual(object);
    equal &= unk128 == other->unk128;
    equal &= unk130 == other->unk130;
    equal &= unk138 == other->unk138;
    equal &= unk140 == other->unk140;
    equal &= unk148 == other->unk148;
    equal &= unk150 == other->unk150;
    equal &= unk158 == other->unk158;
    equal &= unk160 == other->unk160;
    equal &= unk168 == other->unk168;
    equal &= generationParams == other->generationParams;
    equal &= processParams == other->processParams;
    return equal & ((unk120 && unk120->IsEqual(other->unk120)) || (!unk120 && !other->unk120));
}
}   // namespace f4m_141cf5510

// @f4 0x141cf5660
// BSProceduralLightningController::CreateObject   bsprocedurallightningcontroller.cpp:544
namespace f4m_141cf5670 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* BSProceduralLightningController_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag_141cf5670 {
    uint32_t prev;

    AutoTag_141cf5670(uint32_t v)
    {
        prev = etMemContextS;
        etMemContextS = v;
    }

    ~AutoTag_141cf5670()
    {
        etMemContextS = prev;
    }
};

static inline void* GetMemMgr_141cf5670()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and constructs a 0x1b0-byte object under TLS tag 0x74.
// src: reasoned name
void* AllocWithTag_141cf5670()
{
    AutoTag_141cf5670 guard(0x74);
    void* obj = MemoryManager_Allocate(GetMemMgr_141cf5670(), 0x1b0, 0, false);
    if (obj) {
        return BSProceduralLightningController_ctor(obj);
    }
    return 0;
}
}   // namespace f4m_141cf5670

// @f4 0x141cf5db0
// BSProceduralLightningController::GetCtlrID   bsprocedurallightningcontroller.cpp:210
namespace f4m_141cf5dc0 {
// Returns the string "ProcLightningController".  src: STRING "ProcLightningController"
const char* GetProcLightningControllerName()
{
    return "ProcLightningController";
}
}   // namespace f4m_141cf5dc0

// @f4 0x141cf5dc0
// BSProceduralLightningController::TargetIsRequiredType   bsprocedurallightningcontroller.cpp:398
namespace f4m_141cf5dd0 {
struct Object;
class Type1_38;

struct Object
{
	char pad00[0x38];
	Type1_38* p38;
};

class Type1_38
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual unsigned __int64 V4();
};



unsigned char BSProceduralLightningController_TargetIsRequiredType(Object* apThis)
{
	Type1_38* v0 = apThis->p38;
	if (v0)
	{
	unsigned __int64 r0 = v0->V4();
	unsigned __int64 v1 = r0;
	if (v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_141cf5dd0

// @f4 0x141cf5df0
// BSProceduralLightningController::GetInterpolatorCount   bsprocedurallightningcontroller.cpp:215
namespace f4m_141cf5e00 {
class BSProceduralLightningController;

unsigned int BSProceduralLightningController_GetInterpolatorCount(const BSProceduralLightningController*)
{
    return 0x9u;
}
}   // namespace f4m_141cf5e00

// @f4 0x141cf5e00
// BSProceduralLightningController::GetInterpolatorID   bsprocedurallightningcontroller.cpp:677
namespace f4m_141cf5e10 {
extern void *BSProceduralLightningController_InterpolatorTypesA[];

void *BSProceduralLightningController_GetInterpolatorID(void *, uint16_t index) {
  return index < 9 ? BSProceduralLightningController_InterpolatorTypesA[index] : nullptr;
}
}   // namespace f4m_141cf5e10

// @f4 0x141cf5e20
// BSProceduralLightningController::GetInterpolatorIndex   bsprocedurallightningcontroller.cpp:690
namespace f4m_141cf5e30 {
extern unsigned short NiInterpController_INVALID_INDEX;
extern const char* BSProceduralLightningController_InterpolatorTypesA[9];

unsigned short __fastcall fn_141cf5e30(void* a1, const char* name) {
    unsigned short res = NiInterpController_INVALID_INDEX;
    for (unsigned short i = 0; i < 9; ++i) {
        if (strcmp(BSProceduralLightningController_InterpolatorTypesA[i], name) == 0) {
            res = i;
        }
    }
    return res;
}
}   // namespace f4m_141cf5e30

// @f4 0x141cf5e90
// BSProceduralLightningController::GetInterpolatorIndexFx   bsprocedurallightningcontroller.cpp:706
namespace f4m_141cf5ea0 {
struct Controller {
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0(void* value);
};

void* BSFixedString_QString(void* key);

// BSProceduralLightningController_GetInterpolatorIndexFx: BSProceduralLightningController virtual function slot 53; converts its argument and forwards it to slot 52.  src: RTTI (class and slot), placeholder name
void BSProceduralLightningController_GetInterpolatorIndexFx(Controller* self, void* key)
{
    void* value = BSFixedString_QString(key);
    self->unk1a0(value);
}
}   // namespace f4m_141cf5ea0

// @f4 0x141cf5ec0
// BSProceduralLightningController::GetInterpolator   bsprocedurallightningcontroller.cpp:220
namespace f4m_141cf5ed0 {
// The controller's interpolator at an index.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiInterpolator)
class NiInterpolator : public NiObject
{
};

// src: RTTI (BSProceduralLightningController); its nine interpolators as the NIF format lists them (src: nif.xml
// (NifTools), Interpolator 1 to 9), held as one array named in our own words.
class BSProceduralLightningController : public NiObject
{
public:
    NiInterpolator* BSProceduralLightningController_GetInterpolator(uint16_t index) const;

    unsigned char unknown010[0x118];
    NiInterpolator* interpolators[9];   // 128
};

NiInterpolator* BSProceduralLightningController::BSProceduralLightningController_GetInterpolator(uint16_t index) const
{
    return interpolators[index];
}
}   // namespace f4m_141cf5ed0

// @f4 0x141cf5ee0
// BSProceduralLightningController::SetInterpolator   bsprocedurallightningcontroller.cpp:223
namespace f4m_141cf5ef0 {
extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Table
{
    uint8_t unknown000[0x128];
    RefCounted* objects[1];
};

void BSProceduralLightningController_SetInterpolator(Table* table, RefCounted* object, uint16_t index)
{
    RefCounted*& slot = table->objects[index];
    RefCounted* previous = slot;
    if (previous != object)
    {
        if (object != NULL)
            _InterlockedIncrement(&object->refCount);
        slot = object;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                previous->unknown008();
        }
    }
}
}   // namespace f4m_141cf5ef0

// @f4 0x141cf5f20
// BSProceduralLightningController::CreatePoseInterpolator   bsprocedurallightningcontroller.cpp:226
namespace f4m_141cf5f30 {
class BSProceduralLightningController;

int BSProceduralLightningController_CreatePoseInterpolator(const BSProceduralLightningController*)
{
    return 0;
}
}   // namespace f4m_141cf5f30

// @f4 0x141cf5f30
// BSProceduralLightningController::SynchronizePoseInterpolator   bsprocedurallightningcontroller.cpp:229
namespace f4m_141cf5f40 {
class BSProceduralLightningController;

void BSProceduralLightningController_SynchronizePoseInterpolator(BSProceduralLightningController*)
{
}
}   // namespace f4m_141cf5f40

// @f4 0x141cf5f40
// BSProceduralLightningController::CreateBlendInterpolator   bsprocedurallightningcontroller.cpp:744
namespace f4m_141cf5f50 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
void* AllocateDefaultAlignedBytes(size_t size);

void* NiBlendFloatInterpolator_ctor(void* memory, uint8_t flag, float value, uint8_t flag2);
void* NiBlendBoolInterpolator_ctor(void* memory, uint8_t flag, float value, uint8_t flag2);

void* BSProceduralLightningController_CreateBlendInterpolator(void* context, uint16_t type, uint8_t flag, void* unused, float value, uint8_t flag2)
{
    int kind = type;
    if (kind >= 0) {
        if (kind > 1) {
            if (kind <= 8) {
                void* memory = AllocateDefaultAlignedBytes(0x50);
                if (memory)
                    return NiBlendFloatInterpolator_ctor(memory, flag, value, flag2);
            }
        } else {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x50, 0, false);
            if (memory)
                return NiBlendBoolInterpolator_ctor(memory, flag, value, flag2);
        }
    }
    return 0;
}
}   // namespace f4m_141cf5f50

// @f4 0x141cf5ff0
// BSProceduralLightningController::GuaranteeTimeRange   bsprocedurallightningcontroller.cpp:232
namespace f4m_141cf6000 {
class BSProceduralLightningController;

void BSProceduralLightningController_GuaranteeTimeRange(BSProceduralLightningController*)
{
}
}   // namespace f4m_141cf6000

// @f4 0x141cf6000
// BSProceduralLightningController::ProcessClone   bsprocedurallightningcontroller.cpp:520
namespace f4m_141cf6010 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32(__int64);
};
struct vc1 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual __int64 s4(__int64);
};
struct vc2 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual __int64 s8();
};
struct vc3 {
    virtual void s0();
    virtual void s1();
};

void BSCRC32_GenerateCRC(__int64, __int64, int);
void NiTimeController_ProcessClone();

struct Hold16 { __int64 p; __int64 q; };
inline Hold16 hold16(__int64 p) { Hold16 r; r.p = p; r.q = 0; return r; }

void BSProceduralLightningController_ProcessClone(__int64 a0, __int64 a1)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1020;
    __int64 v1021;
    __int64 v1022;
    __int64 v1024;
    __int64 v1038;
    unsigned int v1039;
    __int64 v1040;
    __int64 v1054;
    unsigned int v1055;
    __int64 v1056;
    int v_lh0;
    __int64 v1057;
    __int64 v1058;
    __int64 v1059;
    __int64 v1060;
    __int64 v1065;
    __int64 v1066;
    __int64 v1072;
    __int64 v1081;
    __int64 v1082;
    __int64 v1088;
    __int64 v1097;
    __int64 v1098;
    __int64 v1113;
    __int64 v1114;
    __int64 t9;
    __int64 t10;
    __int64 t28;
    __int64 t33;
    __int64 t37;
    int t39;
    __int64 t43;
    int t45;
    v1005 = (__int64)((__int64)(a1));
    v1006 = (__int64)((__int64)(a0));
    NiTimeController_ProcessClone();
    v1020 = (__int64)(v1006 + (__int64)296);
    v1021 = (unsigned int)((int)9);
    do {
        v1022 = (__int64)(*(__int64*)((char*)(v1020)));
        if (v1022 != (__int64)0) {
            (*(__int64*)((char*)(v1022)));
            v1024 = (__int64)(v1005);
            ((vc0*)(v1022))->s32((__int64)(v1024));
        }
        v1020 = (__int64)(v1020 + (__int64)8);
        v1021 = (__int64)(v1021 - (__int64)1);
    } while (v1021 != (__int64)0);
    v1038 = (__int64)((__int64)&v_lh0);
    v1039 = (unsigned int)((unsigned int)0);
    v1040 = (__int64)(v1006);
    BSCRC32_GenerateCRC((__int64)(v1038), (__int64)(v1040), (int)((int)(v1039)));
    v1054 = (__int64)(*(__int64*)((char*)(v1005) + 40));
    if (v1054 != (__int64)0) {
        v1055 = (unsigned int)(*(int*)((char*)(v1005) + 12));
        v1056 = (unsigned int)(v_lh0);
        v1057 = (unsigned int)(v1055 - (unsigned int)1);
        v1058 = (__int64)(v1057 & v1056);
        t9 = (__int64)(v1058 << (int)1);
        v1059 = (__int64)(v1058 + t9);
        t10 = (__int64)(v1059 << (int)3);
        v1060 = (__int64)(v1054 + t10);
        if (v1060 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1060) + 16) != v1021) {
                L141cf6094:;
                if ((__int64)*(__int64*)((char*)(v1060)) != v1006) {
                    v1060 = (__int64)(*(__int64*)((char*)(v1060) + 16));
                    if (v1060 == (__int64)0) goto L141cf6167;
                    if (v1060 != (__int64)*(__int64*)((char*)(v1005) + 24)) goto L141cf6094;
                    return;
                }
                if (hold16(v1060).p != (__int64)0) {
                    v1065 = (__int64)(*(__int64*)((char*)(v1060) + 8));
                    if (v1065 != (__int64)0) {
                        if ((__int64)*(__int64*)((char*)(v1065) + 56) != (__int64)0) {
                            v1066 = (__int64)(*(__int64*)((char*)(v1006) + 56));
                            if (v1066 != (__int64)0) {
                                (*(__int64*)((char*)(v1066)));
                                v1072 = (__int64)((vc1*)(v1066))->s4((__int64)(v1054));
                                if (v1072 != (__int64)0) {
                                    if ((unsigned short)*(unsigned short*)((char*)(v1072) + 306) > (unsigned short)0) {
                                        v1081 = (__int64)(*(__int64*)((char*)(v1072) + 296));
                                        v1082 = (__int64)(*(__int64*)((char*)(v1081)));
                                        if (v1082 != (__int64)0) {
                                            (*(__int64*)((char*)(v1082)));
                                            v1088 = (__int64)((vc2*)(v1082))->s8();
                                            if (v1088 != (__int64)0) {
                                                v1097 = (__int64)(*(__int64*)((char*)(v1088) + 312));
                                                if (v1097 != (__int64)0) {
                                                    t28 = (__int64)((__int64)&*(int*)((char*)(v1097) + 8));
                                                    _InterlockedIncrement((long*)(t28));
                                                }
                                                v1098 = (__int64)(*(__int64*)((char*)(v1065) + 288));
                                                if (v1098 != v1097) {
                                                    if (v1097 != (__int64)0) {
                                                        t33 = (__int64)((__int64)&*(int*)((char*)(v1097) + 8));
                                                        _InterlockedIncrement((long*)(t33));
                                                    }
                                                    *(__int64*)((char*)(v1065) + 288) = (__int64)(v1097);
                                                    if (v1098 != (__int64)0) {
                                                        t37 = (__int64)((__int64)&*(int*)((char*)(v1098) + 8));
                                                        t39 = (int)_InterlockedDecrement((long*)(t37));
                                                        if (t39 == (int)0) {
                                                            (*(__int64*)((char*)(v1098)));
                                                            ((vc3*)(v1098))->s1();
                                                        }
                                                    }
                                                }
                                                if (v1097 != (__int64)0) {
                                                    t43 = (__int64)((__int64)&*(int*)((char*)(v1097) + 8));
                                                    t45 = (int)_InterlockedDecrement((long*)(t43));
                                                    if (t45 == (int)0) {
                                                        v1113 = (__int64)(*(__int64*)((char*)(v1097)));
                                                        v1114 = (__int64)(v1097);
                                                        ((void (*)(__int64))(*(__int64*)((char*)(v1113) + 8)))((__int64)(v1114));
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    L141cf6167:;
    return;
}
}   // namespace f4m_141cf6010

// @f4 0x141cf6170
// BSProceduralLightningController::PostLinkObject   bsprocedurallightningcontroller.cpp:617
namespace f4m_141cf6180 {
void NiObject_PostLinkObject();

void BSProceduralLightningController_PostLinkObject(void)
{
    NiObject_PostLinkObject();
    return;
}
}   // namespace f4m_141cf6180

// @f4 0x141cf6180
// BSProceduralLightningController::InitSDM   bsprocedurallightningcontroller.cpp:171
namespace f4m_141cf6190 {
class NiAVObject;
class NiNode;

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();

    const char* pString;
};

// src: PC_PDB_2019 (BSTaskJobber, reduced)
class BSTaskJobber
{
public:
    BSTaskJobber(bool abAutoStart, unsigned int auiMaxTasks) throw();
    virtual ~BSTaskJobber();

    bool Initialize(const BSFixedString& arName, const BSFixedString& arThreadName, unsigned char aucPriority,
                    unsigned int auiThreadCount, bool abStart) throw();
};

extern const void* const DAT_142e33a60[];   // `anonymous namespace'::Jobber vftable

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::Jobber): the lightning task jobber
    class __declspec(novtable) Jobber : public BSTaskJobber
    {
    public:
        Jobber() throw() : BSTaskJobber(false, 32)
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142e33a60;
        }
    };
}

extern Jobber* DAT_14609bd58;   // BSTSingletonSDM<Jobber>::pinstanceS
extern char DAT_14609bd60[];    // its static buffer (cBuffer)

class NiAVObject;
extern void (*DAT_14609bd38)(NiAVObject*);           // QueueRemoveGeom
extern void (*DAT_14609bd40)(NiAVObject*, NiNode*);  // QueueAddGeom

// src: PC_PDB_2019 (BSProceduralLightningController, reduced)
class BSProceduralLightningController
{
public:
    static void InitSDM(void (*aRemoveFunc)(NiAVObject*), void (*aAddFunc)(NiAVObject*, NiNode*));
};

// src: PC_PDB_2019 0x141cf6190
void BSProceduralLightningController::InitSDM(void (*aRemoveFunc)(NiAVObject*), void (*aAddFunc)(NiAVObject*, NiNode*))
{
    DAT_14609bd38 = aRemoveFunc;
    DAT_14609bd40 = aAddFunc;
    MemoryContextScope scope(0x5c);
    Jobber* pJobber = DAT_14609bd58;
    if (!pJobber)
    {
        pJobber = new (DAT_14609bd60) Jobber();
        DAT_14609bd58 = pJobber;
    }
    pJobber->Initialize(BSFixedString("BSProceduralLightningController0"), BSFixedString("BSProceduralLightningController1"), 1, 2, true);
}
}   // namespace f4m_141cf6190

// @f4 0x141cf6270
// BSProceduralLightningController::KillSDM   bsprocedurallightningcontroller.cpp:181
namespace f4m_141cf6280 {
extern "C" void BSTaskJobber_Shutdown(void* self);
extern "C" void* DAT_14609bd58;

extern "C" void BSProceduralLightningController_KillSDM()
{
    BSTaskJobber_Shutdown(DAT_14609bd58);
    void* obj = DAT_14609bd58;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*DestroyFunc)(void*, uint32_t);
        DestroyFunc destroy = reinterpret_cast<DestroyFunc>(vtable[0]);
        destroy(obj, 0);
        DAT_14609bd58 = nullptr;
    }
}
}   // namespace f4m_141cf6280

// @f4 0x141cf62b0
// BSProceduralLightningController::Flush   bsprocedurallightningcontroller.cpp:187
namespace f4m_141cf62c0 {
extern void* DAT_14609bd58;
void BSTaskJobber_Flush(void*);

void BSProceduralLightningController_Flush()
{
    BSTaskJobber_Flush(DAT_14609bd58);
}
}   // namespace f4m_141cf62c0

// @f4 0x141cf62d0
// BSProceduralLightningController::UpdateGenerationParams   bsprocedurallightningcontroller.cpp:363
namespace f4m_141cf62e0 {
struct NiInterpolator
{
    virtual ~NiInterpolator();
    virtual void pad08();
    virtual void pad10();
    virtual void pad18();
    virtual void pad20();
    virtual void pad28();
    virtual void pad30();
    virtual void pad38();
    virtual void pad40();
    virtual void pad48();
    virtual void pad50();
    virtual void pad58();
    virtual void pad60();
    virtual void pad68();
    virtual void pad70();
    virtual void pad78();
    virtual void pad80();
    virtual void pad88();
    virtual void pad90();
    virtual void pad98();
    virtual void padA0();
    virtual void padA8();
    virtual void padB0();
    virtual void padB8();
    virtual void padC0();
    virtual void padC8();
    virtual void padD0();
    virtual void padD8();
    virtual void padE0();
    virtual void padE8();
    virtual void padF0();
    virtual void padF8();
    virtual void pad100();
    virtual void pad108();
    virtual void pad110();
    virtual void pad118();
    virtual void pad120();
    virtual void pad128();
    virtual void pad130();
    virtual void pad138();
    virtual void pad140();
    virtual void pad148();
    virtual void pad150();
    virtual void pad158();
    virtual bool GetValue(float fTime, uint32_t index, float& fValue);
};

class BSProceduralLightningController
{
public:
    void UpdateGenerationParams(float afScaledTime);

    uint8_t pad0[0x138];
    NiInterpolator* interp0;
    NiInterpolator* interp1;
    NiInterpolator* interp2;
    uint8_t pad150[0x20];
    uint16_t gen0;
    uint16_t gen1;
    uint16_t gen2;
};

// src: PC_PDB_2019 0x141cf62e0
void BSProceduralLightningController::UpdateGenerationParams(float afScaledTime)
{
    float finterpolatorVal = 0.0f;
    if (interp0 && interp0->GetValue(afScaledTime, 0, finterpolatorVal))
        gen0 = (uint16_t)(int64_t)finterpolatorVal;
    if (interp1 && interp1->GetValue(afScaledTime, 0, finterpolatorVal))
        gen1 = (uint16_t)(int64_t)finterpolatorVal;
    if (interp2 && interp2->GetValue(afScaledTime, 0, finterpolatorVal))
        gen2 = (uint16_t)(int64_t)finterpolatorVal;
}
}   // namespace f4m_141cf62e0

// @f4 0x141cf6390
// BSProceduralLightningController::UpdateProcessParams   bsprocedurallightningcontroller.cpp:379
namespace f4m_141cf63a0 {
class FloatController
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual bool Update(float time, void* target, float& value);
};

struct ControllerOwner
{
    char field_0[0x150];
    FloatController* firstController;
    FloatController* secondController;
    FloatController* thirdController;
    FloatController* fourthController;
    char field_170[0x8];
    float firstValue;
    float secondValue;
    float thirdValue;
    float field_184;
    float fourthValue;
};

void BSProceduralLightningController_UpdateProcessParams(ControllerOwner* owner, float time)
{
    float value = 0.0f;
    if (owner->firstController && owner->firstController->Update(time, nullptr, value))
        owner->firstValue = value;
    if (owner->secondController && owner->secondController->Update(time, nullptr, value))
        owner->secondValue = value;
    if (owner->thirdController && owner->thirdController->Update(time, nullptr, value))
        owner->thirdValue = value;
    if (owner->fourthController && owner->fourthController->Update(time, nullptr, value))
        owner->fourthValue = value;
}
}   // namespace f4m_141cf63a0

// @f4 0x141cf6480
// BSProceduralLightningController::SendGeomEvent   bsprocedurallightningcontroller.cpp:421
namespace f4m_141cf6490 {
uint64_t BSTEventSource_Notify(uint64_t, uint64_t);

uint64_t BSProceduralLightningController_SendGeomEvent(uint64_t arg1)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xa0);
    outputValue1 = value1;
    const uint64_t callResult1 = BSTEventSource_Notify((arg1 + 0x48), reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace f4m_141cf6490

// @f4 0x141cf64b0
// BSProceduralLightningController::GetPropertyHolder   bsprocedurallightningcontroller.cpp:430
namespace f4m_141cf64c0 {
struct Item_141cf64c0
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void* GetResult();
};

struct Group_141cf64c0
{
    char pad[0x128];
    Item_141cf64c0** items;
    char pad2[2];
    uint16_t count;
};

struct Provider_141cf64c0
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Group_141cf64c0* GetGroup();
};

struct Owner_141cf64c0
{
    char pad[0x38];
    Provider_141cf64c0* provider;

    void* BSProceduralLightningController_GetPropertyHolder();
};

void* Owner_141cf64c0::BSProceduralLightningController_GetPropertyHolder()
{
    if (provider)
    {
        Group_141cf64c0* group = provider->GetGroup();
        if (group && group->count > 0)
        {
            Item_141cf64c0* item = *group->items;
            if (item)
                return item->GetResult();
        }
    }
    return 0;
}
}   // namespace f4m_141cf64c0

// @f4 0x141cf6500
// BSProceduralLightningController::AddTasklet   bsprocedurallightningcontroller.cpp:447
namespace f4m_141cf6510 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_14609bd58;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for the created object; its constructor is BSProceduralLightningTasklet_ctor.
class Created_FUN_141cf68e0
{
public:
    Created_FUN_141cf68e0(void* first, void* second) throw();
    virtual ~Created_FUN_141cf68e0();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef() { if (_InterlockedDecrement(&refCount) == 0) delete this; }

    char pad08[0xbc - 0x8];
    volatile long refCount;    // 0xBC
    char padC0[0xd0 - 0xc0];
};

void BSTaskJobber_AttachTask(void* queue, Created_FUN_141cf68e0* object);

template <class T>
struct Ptr_141cf6510
{
    Ptr_141cf6510& operator=(T* object)
    {
        if (object != ptr)
        {
            if (object)
                object->IncRef();
            if (ptr)
                ptr->DecRef();
            ptr = object;
        }
        return *this;
    }
    operator T*() const { return ptr; }
    T* ptr;
};

struct Owner_141cf6510
{
    char pad000[0x170];
    char first[0x8];                     // 0x170
    char second[0x8];                    // 0x178
    char pad180[0x198 - 0x180];
    Ptr_141cf6510<Created_FUN_141cf68e0> created;      // 0x198
};

void BSProceduralLightningController_AddTasklet(Owner_141cf6510* owner)
{
    if (!owner->created)
    {
        Created_FUN_141cf68e0* object = new Created_FUN_141cf68e0(owner->first, owner->second);
        owner->created = object;
        object->IncRef();
        BSTaskJobber_AttachTask(DAT_14609bd58, object);
    }
}
}   // namespace f4m_141cf6510

// @f4 0x141cf65e0
// BSProceduralLightningController::SetTasklet   bsprocedurallightningcontroller.cpp:474
namespace f4m_141cf65f0 {
class BSTasklet
{
public:
    virtual ~BSTasklet();
    char pad8[0xbc - 8];
    volatile long iRefCount;

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount() { if (_InterlockedDecrement(&iRefCount) == 0) delete this; }
};

class BSProceduralLightningController
{
public:
    void SetTasklet(BSTasklet* apTasklet);

    char pad0[0x198];
    BSTasklet* spTasklet;
};

// src: PC_PDB_2019 0x141cf65f0
void BSProceduralLightningController::SetTasklet(BSTasklet* apTasklet)
{
    if (apTasklet != spTasklet)
    {
        if (apTasklet)
            apTasklet->IncRefCount();
        if (spTasklet)
            spTasklet->DecRefCount();
        spTasklet = apTasklet;
    }
}
}   // namespace f4m_141cf65f0

// @f4 0x141cf6650
// CreateNS_BSProceduralLightningController::Create   bsprocedurallightningcontroller.cpp:544
namespace f4m_141cf6660 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSProceduralLightningController_CreateObject();

void CreateNS_BSProceduralLightningController_Create(void)
{
    BSProceduralLightningController_CreateObject();
    return;
}
}   // namespace f4m_141cf6660

// @f4 0x141cf6670
// <lambda_97a38d9a636292754943ec22ba17364e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141cf6680 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_97a38d9a_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141cf6680

// @f4 0x141cf6700
// <lambda_c31ab85c1eda1962ce6f1ebc4f1075ac>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141cf6710 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c31ab85c_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_141cf6710

// @f4 0x141cf6720
// <lambda_c31ab85c1eda1962ce6f1ebc4f1075ac>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141cf6730 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_c31ab85c(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_141cf6730

// @f4 0x141cf6750
// BSTArray<BSTEventSink<BSProceduralGeomEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSProceduralGeomEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141cf6760 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141cf6760

// @f4 0x141cf6770
// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo,BSTArrayHeapAllocator>::BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141cf6780 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141cf6780

// @f4 0x141cf67b0
// BSTEventSource<BSProceduralGeomEvent>::BSTEventSource<BSProceduralGeomEvent>   bstevent.h:126
namespace f4m_141cf67c0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141CF67C0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141CF67C0();
};

// Starts unlocked with empty lists.
LockedLists141CF67C0::LockedLists141CF67C0() : flag(false)
{
}
}   // namespace f4m_141cf67c0

// @f4 0x141cf68d0
// BSProceduralLightningTasklet::BSProceduralLightningTasklet   bsprocedurallightningcontroller.cpp:70
namespace f4m_141cf68e0 {
uint64_t BSTaskJobber_Task_ctor();
uint64_t Lightning_Instance_ctor(uint64_t);

extern unsigned char DAT_142e33a48[];

uint64_t BSProceduralLightningTasklet_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    BSTaskJobber_Task_ctor();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e33a48);
    Lightning_Instance_ctor(arg1 + 0x20);
    *reinterpret_cast<uint64_t*>(arg1 + 0x90) = static_cast<uint64_t>(0);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x98) = value5;
    const uint16_t value7 = *reinterpret_cast<const uint16_t*>(arg2 + 0x4);
    *reinterpret_cast<uint16_t*>(arg1 + 0x9c) = static_cast<uint16_t>(static_cast<uint32_t>(value7));
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0xa0) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg3 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0xa4) = value11;
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(arg3 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0xa8) = value13;
    const uint32_t value15 = *reinterpret_cast<const uint32_t*>(arg3 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xac) = value15;
    const uint32_t value17 = *reinterpret_cast<const uint32_t*>(arg3 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0xb0) = value17;
    const uint32_t value19 = *reinterpret_cast<const uint32_t*>(arg3 + 0x14);
    *reinterpret_cast<uint32_t*>(arg1 + 0xb4) = value19;
    const uint32_t value21 = *reinterpret_cast<const uint32_t*>(arg3 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0xbc) = 0;
    *reinterpret_cast<uint32_t*>(arg1 + 0xb8) = value21;
    *reinterpret_cast<uint8_t*>(arg1 + 0xbb) = 1;
    *reinterpret_cast<uint8_t*>(arg1 + 0xc0) = static_cast<uint8_t>(0);
    return arg1;
}
}   // namespace f4m_141cf68e0

// @f4 0x141cf6990
// BSProceduralGeometry::Lightning::Instance::Instance
namespace f4m_141cf69a0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A point or a direction in 3D.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// The point (0, 0, 0).  src: reasoned (.data)
extern NiPoint3 NiPoint3_ZERO;

namespace BSProceduralGeometry {
namespace Lightning {
// One bolt of procedural lightning.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class Instance {
public:
    Instance();

    uint32_t seed;
    void* start;
    void* end;
    void* geometry;
    void* shader;
    void* effect;
    NiPoint3 offset;
    uint32_t age;
    bool alive;
    uint64_t unknown48;
    BSTArray segments;
};

// src: modding community (Buffout 4 PDB)
Instance::Instance() : seed(0), start(0), end(0), geometry(0), shader(0), effect(0), offset(NiPoint3_ZERO), age(0), alive(true)
{
}
}
}
}   // namespace f4m_141cf69a0

// @f4 0x141cf6a10
// `anonymous namespace'::Jobber::Jobber   bsprocedurallightningcontroller.cpp:162
namespace f4m_141cf6a20 {
extern "C" void BSTaskJobber_ctor(void* self, uint32_t first, uint32_t second);
extern "C" uint8_t DAT_142e33a60[];
extern "C" void* DAT_14609bd58;

// The jobber object.  src: reasoned name
struct Jobber
{
    void* m_pVtable;       // 0x00
    uint8_t m_auGap08[0x50];
    uint8_t m_auBase58[1]; // 0x58
};

// src: reasoned name — initialises the jobber and registers its base pointer.
Jobber* Jobber_ctor(Jobber* self)
{
    BSTaskJobber_ctor(self, 0, 0x20);

    uint8_t* base = self->m_auBase58;
    if (base)
        DAT_14609bd58 = base - 0x58;
    else
        DAT_14609bd58 = NULL;

    self->m_pVtable = DAT_142e33a60;
    return self;
}
}   // namespace f4m_141cf6a20

// @f4 0x141cf6aa0
// BSTArray<BSTEventSink<BSProceduralGeomEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSProceduralGeomEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141cf6ab0 {
struct BSTEventSinkBSProceduralGeomEvent;  // BSTEventSink<BSProceduralGeomEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSProceduralGeomEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSProceduralGeomEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSProceduralGeomEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141cf6ab0

// @f4 0x141cf6ae0
// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo,BSTArrayHeapAllocator>::~BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141cf6af0 {
struct BSProceduralGeometry_Lightning_Instance_BranchInfo;  // BSProceduralGeometry::Lightning::Instance::BranchInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>
struct BSProceduralGeometry_Lightning_Instance_BranchInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSProceduralGeometry_Lightning_Instance_BranchInfoArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141cf6af0

// @f4 0x141cf6b40
// BSTEventSource<BSProceduralGeomEvent>::~BSTEventSource<BSProceduralGeomEvent>
namespace f4m_141cf6b50 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_141cf6b50

// @f4 0x141cf6cb0
// BSProceduralGeometry::Lightning::Instance::~Instance
namespace f4m_141cf6cc0 {
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&heap);
    }
};

// An object whose array sits at +0x50.  src: reasoned name
struct ArrayOwner {
    char unknown000[0x50];
    HeapArray array;

    void Lightning_Instance_dtor();
};

void BSProceduralGeometry_Geometry_Clear(ArrayOwner* owner);

// Tears the array down, then runs the base teardown.
void ArrayOwner::Lightning_Instance_dtor()
{
    array.Destroy();
    BSProceduralGeometry_Geometry_Clear(this);
}
}   // namespace f4m_141cf6cc0

// @f4 0x141cf6d10
// NiPointer<BSDynamicTriShape>::operator=   nismartpointer.h:143
namespace f4m_141cf6d20 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_141cf6d20

// @f4 0x141cf6d50
// NiPointer<BSDynamicTriShape>::operator=   nismartpointer.h:155
namespace f4m_141cf6d60 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141cf6d60

// @f4 0x141cf6d90
// NiPointer<NiShadeProperty>::operator=   nismartpointer.h:143
namespace f4m_141cf6da0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign_3(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_141cf6da0

// @f4 0x141cf6e50
// BSProceduralLightningController::`scalar deleting destructor'
namespace f4m_141cf6e60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSProceduralLightningController_dtor(void*, int);

void* BSProceduralLightningController_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSProceduralLightningController_dtor(apArg1, apArg2);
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
}   // namespace f4m_141cf6e60

// @f4 0x141cf6eb0
// BSProceduralLightningTasklet::`scalar deleting destructor'
namespace f4m_141cf6ec0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSProceduralLightningTasklet_dtor(void*, int);

void* BSProceduralLightningTasklet_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSProceduralLightningTasklet_dtor(apArg1, apArg2);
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
}   // namespace f4m_141cf6ec0

// @f4 0x141cf6f10
// `anonymous namespace'::Jobber::`scalar deleting destructor'
namespace f4m_141cf6f20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_14609bd58;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTaskJobber_dtor(void*, int);

void* Jobber_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    DAT_14609bd58 = 0;
    BSTaskJobber_dtor(apArg1, apArg2);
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
}   // namespace f4m_141cf6f20

// @f4 0x141cf6f80
// BSTArray<BSTEventSink<BSProceduralGeomEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141cf6f90 {
struct BSTEventSinkBSProceduralGeomEvent;  // BSTEventSink<BSProceduralGeomEvent>

// BSTArray<BSTEventSink<BSProceduralGeomEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSProceduralGeomEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSProceduralGeomEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141cf6f90

// @f4 0x141cf6fb0
// BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::Jobber>::Create   bstsingleton.h:217
namespace f4m_141cf6fc0 {
extern "C" void BSTaskJobber_ctor(void* self, uint32_t arg, uint32_t size);

// The jobber singleton object, the pointer published for it, and its virtual table.  src: RTTI (class key)
extern "C" uint8_t DAT_14609bd60[];
extern "C" void* DAT_14609bd58;
extern "C" uint8_t DAT_142e33a60[];

// Constructs the singleton in its static storage and publishes it.  src: reasoned name
void* Jobber_Init()
{
    BSTaskJobber_ctor(DAT_14609bd60, 0, 0x20);
    DAT_14609bd58 = DAT_14609bd60;
    *(void**)DAT_14609bd60 = DAT_142e33a60;
    return DAT_14609bd60;
}
}   // namespace f4m_141cf6fc0

// @f4 0x141cf7020
// BSProceduralLightningController::GetRTTI   bsprocedurallightningcontroller.h:60
namespace f4m_141cf7030 {
class NiRTTI;
class BSProceduralLightningController;
extern const NiRTTI BSProceduralLightningController_ms_RTTI;

// src: RTTI identifies the receiver of BSProceduralLightningController_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSProceduralLightningController_GetRTTI(const BSProceduralLightningController*)
{
    return &BSProceduralLightningController_ms_RTTI;
}
}   // namespace f4m_141cf7030

// @f4 0x141cf7030
// BSProceduralLightningTasklet::GetShape   bsprocedurallightningcontroller.cpp:137
namespace f4m_141cf7040 {
struct RefCounted_141cf7040
{
    virtual void Unk00();
    virtual void Release();
    long refCount;              
};

struct Holder_141cf7040
{
    uint8_t unk00[0x90];
    RefCounted_141cf7040* object;   
};

void BSProceduralLightningTasklet_GetShape(Holder_141cf7040* holder, RefCounted_141cf7040** slot)
{
    RefCounted_141cf7040* previous = *slot;
    RefCounted_141cf7040* incoming = holder->object;

    if (previous != incoming)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        *slot = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release();
    }
}
}   // namespace f4m_141cf7040

// @f4 0x141cf7070
// BSProceduralLightningTasklet::IncRef   bsprocedurallightningcontroller.cpp:76
namespace f4m_141cf7080 {
struct Object_141cf7080 {
    char unk00[0xbc];
    volatile long refCount;  // bc
};

// src: reasoned; atomically increments the +0xbc count and returns the new value. Name unknown.
long BSProceduralLightningTasklet_IncRef(Object_141cf7080* object)
{
    return _InterlockedIncrement(&object->refCount);
}
}   // namespace f4m_141cf7080

// @f4 0x141cf7080
// BSTSingletonSDM<`anonymous namespace'::Jobber,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141cf7090 {
struct JobberDispatch;
struct JobberStorage {
    const JobberDispatch* dispatch;
};

extern JobberStorage* DAT_14609bd58;
extern JobberStorage DAT_14609bd60;
extern const JobberDispatch DAT_142e33a60;

void BSTaskJobber_ctor(JobberStorage* storage, void* context, uint32_t capacity);

void BSTSingletonSDM_InitSDM()
{
    if (!DAT_14609bd58) {
        JobberStorage* storage = &DAT_14609bd60;
        BSTaskJobber_ctor(storage, 0, 0x20);
        DAT_14609bd58 = storage;
        storage->dispatch = &DAT_142e33a60;
    }
}
}   // namespace f4m_141cf7090

// @f4 0x141cf70d0
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::Jobber,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::Jobber> > >::InitSDM   bstsingleton.h:101
namespace f4m_141cf70e0 {
extern "C" void BSTaskJobber_ctor(void* self, uint32_t a, uint32_t b);
extern "C" void* DAT_142e33a60;
extern "C" void* DAT_14609bd58;
extern "C" void* DAT_14609bd60;

extern "C" void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_14609bd58 == nullptr) {
        void** obj = &DAT_14609bd60;
        BSTaskJobber_ctor(obj, 0, 0x20);
        DAT_14609bd58 = obj;
        DAT_14609bd60 = &DAT_142e33a60;
    }
}
}   // namespace f4m_141cf70e0

// @f4 0x141cf7120
// BSProceduralLightningController::InterpolatorIsCorrectType   bsprocedurallightningcontroller.cpp:715
namespace f4m_141cf7130 {
// src: modding community (Gamebryo NiRTTI: name, then the base class's RTTI)
struct LightningRTTI {
    const char* name;
    const LightningRTTI* base;
};

extern LightningRTTI NiBoolTimelineInterpolator_ms_RTTI;  // the exact interpolator class for the first two targets
extern LightningRTTI NiFloatInterpolator_ms_RTTI;  // NiFloatInterpolator::ms_RTTI

// src: modding community (Gamebryo NiObject: GetRTTI is vtable slot 2)
class LightningInterpolator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual const LightningRTTI* GetRTTI();  // slot 2
};

// src: modding community (Gamebryo NiIsKindOf, inlined)
inline bool IsKindOf(const LightningRTTI* rtti, LightningInterpolator* object)
{
    if (!object) {
        return false;
    }
    for (const LightningRTTI* r = object->GetRTTI(); r; r = r->base) {
        if (r == rtti) {
            return true;
        }
    }
    return false;
}

// src: modding community (Gamebryo NiIsExactKindOf, inlined)
inline bool IsExactKindOf(const LightningRTTI* rtti, LightningInterpolator* object)
{
    if (!object) {
        return false;
    }
    return object->GetRTTI() == rtti;
}

class BSProceduralLightningController;

// src: modding community (NiInterpController::InterpolatorIsCorrectType(interpolator, index), slot 62, overridden by
// BSProceduralLightningController) and RTTI. Targets 0 and 1 take one exact interpolator class, 2 to 8 any float
// interpolator.
bool InterpolatorIsCorrectType(BSProceduralLightningController* controller, LightningInterpolator* interpolator, unsigned short index)
{
    switch (index) {
    case 0:
    case 1:
        return IsExactKindOf(&NiBoolTimelineInterpolator_ms_RTTI, interpolator);
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        return IsKindOf(&NiFloatInterpolator_ms_RTTI, interpolator);
    default:
        return false;
    }
}
}   // namespace f4m_141cf7130

// @f4 0x141cf7190
// BSTSingletonSDM<`anonymous namespace'::Jobber,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141cf71a0 {
class SingletonObject141cf71a0
{
public:
    virtual ~SingletonObject141cf71a0();
};

extern SingletonObject141cf71a0* DAT_14609bd58;

// src: reasoned name (destroys the singleton in place and clears its pointer)
void BSTSingletonSDM_KillSDM()
{
    if (DAT_14609bd58) {
        DAT_14609bd58->~SingletonObject141cf71a0();
        DAT_14609bd58 = 0;
    }
}
}   // namespace f4m_141cf71a0

// @f4 0x141cf71c0
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::Jobber,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::Jobber> > >::KillSDM   bstsingleton.h:128
namespace f4m_141cf71d0 {
// `anonymous_namespace'::Jobber: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_Jobber {
public:
    virtual ~Anonymous_namespace_Jobber();
};

extern Anonymous_namespace_Jobber* g_14609bd58;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::Jobber,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::Jobber>>>
struct Anonymous_namespace_JobberSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_JobberSDMBase::KillSDM()
{
    if (g_14609bd58) {
        g_14609bd58->~Anonymous_namespace_Jobber();
        g_14609bd58 = nullptr;
    }
}
}   // namespace f4m_141cf71d0

// @f4 0x141cf71f0
// BSTEventSource<BSProceduralGeomEvent>::Notify   bstevent.h:207
namespace f4m_141cf7200 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141cf7200Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141cf7200Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141cf7200;
class Unknown141cf7200;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141cf7200 {
public:
    virtual ~UnknownSink141cf7200();
    virtual int ProcessEvent(const UnknownEvent141cf7200* event, Unknown141cf7200* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141cf7200 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141cf7200*> sinks;
    BSTArray<UnknownSink141cf7200*> pendingRegisters;
    BSTArray<UnknownSink141cf7200*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent141cf7200* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141cf7200::BSTEventSource_Notify(const UnknownEvent141cf7200* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141cf7200

// @f4 0x142af54c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142af54d0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142af54d0

// @f4 0x142af54d0
// `dynamic initializer for 'BSProceduralLightningController::ms_RTTI''   bsprocedurallightningcontroller.cpp:152
namespace f4m_142af54e0 {
struct Obj { uint8_t unknown0[8]; };
extern Obj BSProceduralLightningController_ms_RTTI;
extern void* NiInterpController_ms_RTTI;
void NiRTTI_ctor(Obj* obj, const char* name, void* reg);
// Registers the procedural lightning controller singleton.
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSProceduralLightningController_ms_RTTI, "BSProceduralLightningController", &NiInterpController_ms_RTTI);
}
}   // namespace f4m_142af54e0

// @f4 0x142bfebc0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bfebd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bfebd0
