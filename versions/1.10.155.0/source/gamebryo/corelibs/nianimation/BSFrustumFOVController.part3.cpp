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
