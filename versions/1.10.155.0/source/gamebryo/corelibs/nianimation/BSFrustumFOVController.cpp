#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <math.h>
#include "MemoryManager.h"
#include "NiObject.h"

// @f4 0x141c4a710
// BSFrustumFOVController::CreateClone   bsfrustumfovcontroller.cpp:70
namespace f4m_141c4a720 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142e24cf8[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiFloatInterpController_ctor(void* mem);
void NiFloatInterpController_CopyMembers(void* self, void* prop, void* arg);
}

struct _141c4a720_Tls {
    uint32_t prev;
    _141c4a720_Tls(uint32_t v) : prev(etMemContextS) {
        etMemContextS = v;
    }
    ~_141c4a720_Tls() {
        etMemContextS = prev;
    }
};

struct _141c4a720_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty_141c4a720(void* self, void* arg) {
    _141c4a720_Tls guard(0x74);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _141c4a720_Obj* obj = (_141c4a720_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0x50, 0, false);
    if (obj) {
        NiFloatInterpController_ctor(obj);
        obj->vtbl = DAT_142e24cf8;
    } else {
        obj = 0;
    }
    NiFloatInterpController_CopyMembers(self, obj, arg);
    return obj;
}
}   // namespace f4m_141c4a720

// @f4 0x141c4a7f0
// BSFrustumFOVController::LoadBinary   bsfrustumfovcontroller.cpp:86
namespace f4m_141c4a800 {
// src: PC_PDB_2019 0x141c4a800
class NiStream;

// src: PC_PDB_2019 0x141c56420
class NiFloatInterpController
{
public:
    virtual void LoadBinary(NiStream& kStream);
};

class BSFrustumFOVController : public NiFloatInterpController
{
public:
    virtual void LoadBinary(NiStream& kStream) override;
};

// src: PC_PDB_2019 0x141c4a800
void BSFrustumFOVController::LoadBinary(NiStream& kStream)
{
    NiFloatInterpController::LoadBinary(kStream);
}
}   // namespace f4m_141c4a800

// @f4 0x141c4a800
// BSFrustumFOVController::LinkObject   bsfrustumfovcontroller.cpp:91
namespace f4m_141c4a810 {
void NiFloatInterpController_LinkObject();

void BSFrustumFOVController_LinkObject(void)
{
    NiFloatInterpController_LinkObject();
    return;
}
}   // namespace f4m_141c4a810

// @f4 0x141c4a810
// BSFrustumFOVController::RegisterStreamables   bsfrustumfovcontroller.cpp:96
namespace f4m_141c4a820 {
void NiFloatInterpController_RegisterStreamables();

void BSFrustumFOVController_RegisterStreamables(void)
{
    NiFloatInterpController_RegisterStreamables();
    return;
}
}   // namespace f4m_141c4a820

// @f4 0x141c4a820
// BSFrustumFOVController::SaveBinary   bsfrustumfovcontroller.cpp:101
namespace f4m_141c4a830 {
void NiFloatInterpController_SaveBinary();

void BSFrustumFOVController_SaveBinary(void)
{
    NiFloatInterpController_SaveBinary();
    return;
}
}   // namespace f4m_141c4a830

// @f4 0x141c4a830
// BSFrustumFOVController::IsEqual   bsfrustumfovcontroller.cpp:106
namespace f4m_141c4a840 {
void NiFloatInterpController_IsEqual();

void BSFrustumFOVController_IsEqual(void)
{
    NiFloatInterpController_IsEqual();
    return;
}
}   // namespace f4m_141c4a840

// @f4 0x141c4a840
// BSFrustumFOVController::CreateObject   bsfrustumfovcontroller.cpp:82
namespace f4m_141c4a850 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_142e24cf8[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void NiFloatInterpController_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;

struct AutoTag_141c4a850 {
    uint32_t prev;
    AutoTag_141c4a850(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag_141c4a850() {
        etMemContextS = prev;
    }
};

struct CreatedObj_141c4a850 {
    void* vtbl;
};

static inline void* GetMemMgr_141c4a850() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and initializes a BSFrustumFOVController instance under TLS tag 0x74.
// src: reasoned name
void* Create_BSFrustumFOVController_141c4a850()
{
    AutoTag_141c4a850 guard(0x74);
    CreatedObj_141c4a850* obj = (CreatedObj_141c4a850*)MemoryManager_Allocate(GetMemMgr_141c4a850(), 0x50, 0, false);
    if (obj) {
        NiFloatInterpController_ctor(obj);
        obj->vtbl = DAT_142e24cf8;
        return obj;
    }
    return 0;
}
}   // namespace f4m_141c4a850

// @f4 0x141c4a8f0
// BSFrustumFOVController::BSFrustumFOVController   bsfrustumfovcontroller.cpp:24
namespace f4m_141c4a900 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e24cf8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BSFrustumFOVController_ctor();
};
// Base class constructor.
void NiFloatInterpController_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BSFrustumFOVController_ctor()
{
    NiFloatInterpController_ctor(this);
    vftable = DAT_142e24cf8;
    return this;
}
}   // namespace f4m_141c4a900

// @f4 0x141c4a920
// BSFrustumFOVController::Update   bsfrustumfovcontroller.cpp:39
namespace f4m_141c4a930 {
extern const float NiInterpController_INVALID_TIME;

class NiFrustum {
public:
    float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
    bool m_bOrtho;
};
class NiCamera {
public:
    char sceneObjectAndWorldToCam[0x160];
    NiFrustum m_kViewFrustum;
};
class NiInterpolator;
struct InterpolatorMethods {
    void* objectAndInterpolation[44];
    bool (*UpdateFloat)(NiInterpolator*, float, NiCamera*, float&);
    void* channelOperations[12];
    bool (*AlwaysUpdate)(NiInterpolator*);
};
class NiInterpolator {
public:
    InterpolatorMethods* methods;
};
class NiTimeController {
public:
    virtual ~NiTimeController();
    unsigned refCount, objectFlags;
    unsigned short m_uFlags;
    float m_fFrequency, m_fPhase, m_fLoKeyTime, m_fHiKeyTime;
    float m_fStartTime, m_fLastTime, m_fWeightedLastTime, m_fScaledTime;
    NiCamera* m_pkTarget;
    NiTimeController* m_spNext;
};
class NiUpdateData { public: float fTime; };
class BSFrustumFOVController : public NiTimeController {
    NiInterpolator* m_spInterpolator;
public:
    virtual void Update(NiUpdateData& UpdateData);
};
extern bool NiTimeController_DontDoUpdate(NiTimeController *self, float fTime);
extern void NiCamera_SetViewFrustum(NiCamera *self, NiFrustum const& kFrustum);

// src: PC_PDB_2019 0x141c4a930
void BSFrustumFOVController::Update(NiUpdateData& UpdateData)
{
    if (static_cast<unsigned char>(m_uFlags >> 5) & 1)
        m_fScaledTime = NiInterpController_INVALID_TIME;
    else if (NiTimeController_DontDoUpdate(this, UpdateData.fTime) &&
             (!m_spInterpolator || !m_spInterpolator->methods->AlwaysUpdate(m_spInterpolator)))
        return;

    float ftanFOV;
    if (m_spInterpolator && m_spInterpolator->methods->UpdateFloat(
            m_spInterpolator, m_fScaledTime, m_pkTarget, ftanFOV)) {
        NiCamera* camera = m_pkTarget;
        NiFrustum newFrustum = camera->m_kViewFrustum;
        newFrustum.m_fLeft = -ftanFOV;
        newFrustum.m_fRight = ftanFOV;
        newFrustum.m_fTop = ftanFOV * 0.75f;
        newFrustum.m_fBottom = ftanFOV * -0.75f;
        NiCamera_SetViewFrustum(camera, newFrustum);
    }
}
}   // namespace f4m_141c4a930

// @f4 0x141c4aa60
// BSFrustumFOVController::InterpTargetIsCorrectType   bsfrustumfovcontroller.cpp:28
namespace f4m_141c4aa70 {
// addr: 0x141c4aa70
// src: reasoned from disassembly - RTTI base-class chain membership test

struct Rtti141c4aa70 {
    void* name;
    Rtti141c4aa70* base;
};

struct Obj141c4aa70 {
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual Rtti141c4aa70* rtti() = 0;
};

extern Rtti141c4aa70 NiCamera_ms_RTTI;

bool BSFrustumFOVController_InterpTargetIsCorrectType(void* a1, Obj141c4aa70* obj)
{
    if (!obj)
        return false;
    Rtti141c4aa70* t = obj->rtti();
    while (t) {
        if (t == &NiCamera_ms_RTTI)
            return true;
        t = t->base;
    }
    return false;
}
}   // namespace f4m_141c4aa70

// @f4 0x141c4aab0
// BSFrustumFOVController::GetTargetFloatValue   bsfrustumfovcontroller.cpp:33
namespace f4m_141c4aac0 {
// The camera object holding the field of view.  src: reasoned name
struct Camera {
    uint8_t m_pad000[0x164];
    float m_fField164;   // +0x164
};

// The controller that owns the camera.  src: RTTI (BSFrustumFOVController)
struct BSFrustumFOVController {
    uint8_t m_pad00[0x38];
    Camera* m_pField38;  // +0x38
};

// The angle scale.  src: data in the executable
extern "C" float DAT_142c49180;

// Writes the controller's vertical half-angle.  src: RTTI (BSFrustumFOVController,
// virtual function slot 64)
void BSFrustumFOVController_GetTargetFloatValue(BSFrustumFOVController* self, float* pResult)
{
    Camera* pCamera = self->m_pField38;
    *pResult = atanf(pCamera->m_fField164) * DAT_142c49180;
}
}   // namespace f4m_141c4aac0

// @f4 0x141c4aaf0
// CreateNS_BSFrustumFOVController::Create   bsfrustumfovcontroller.cpp:82
namespace f4m_141c4ab00 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSFrustumFOVController_CreateObject();

void CreateNS_BSFrustumFOVController_Create(void)
{
    BSFrustumFOVController_CreateObject();
    return;
}
}   // namespace f4m_141c4ab00

// @f4 0x141c4ab00
// BSFrustumFOVController::~BSFrustumFOVController
namespace f4m_141c4ab10 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void NiTimeController_dtor(void* apThis);

void BSFrustumFOVController_dtor(char* apThis)
{
	RefCounted* pObject = *reinterpret_cast<RefCounted**>(apThis + 0x48);
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
	NiTimeController_dtor(apThis);
}
}   // namespace f4m_141c4ab10

// @f4 0x141c4ab30
// BSFrustumFOVController::`scalar deleting destructor'
namespace f4m_141c4ab40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiInterpController;

void NiTimeController_dtor(NiInterpController* object);  // NiInterpController's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class BSFrustumFOVControllerMemberRef {
public:
    virtual ~BSFrustumFOVControllerMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVBSFrustumFOVController@@); the reference it holds at +0x48
struct BSFrustumFOVControllerDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    BSFrustumFOVControllerMemberRef* member;  // 48
};

// src: RTTI (slot 0 of BSFrustumFOVController's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x48 (an NiPointer), runs NiInterpController's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSFrustumFOVControllerDtorView* object, unsigned int flags)
{
    BSFrustumFOVControllerMemberRef* member = object->member;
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
}   // namespace f4m_141c4ab40

// @f4 0x141c4aba0
// BSFrustumFOVController::GetRTTI   bsfrustumfovcontroller.h:22
namespace f4m_141c4abb0 {
struct NiRTTI;
extern const NiRTTI BSFrustumFOVController_ms_RTTI;

class BSFrustumFOVController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFrustumFOVController::GetRTTI() const
{
    return &BSFrustumFOVController_ms_RTTI;
}
}   // namespace f4m_141c4abb0

// @f4 0x142af1ea0
// `dynamic initializer for 'BSFrustumFOVController::ms_RTTI''   bsfrustumfovcontroller.cpp:16
namespace f4m_142af1eb0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSFrustumFOVController_ms_RTTI;
extern TypeInfo NiFloatInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSFrustumFOVController type by name.  src: STRING "BSFrustumFOVController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSFrustumFOVController_ms_RTTI, "BSFrustumFOVController", &NiFloatInterpController_ms_RTTI);
}
}   // namespace f4m_142af1eb0
