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
