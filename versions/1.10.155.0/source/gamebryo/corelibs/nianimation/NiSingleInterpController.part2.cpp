#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x141c1f940
// NiSingleInterpController::IsEqual   nisingleinterpcontroller.cpp:160
namespace f4m_141c1f950 {
// src: modding community (Gamebryo NiObject: IsEqual is vtable slot 31)
class NiInterpolator {
public:
    virtual ~NiInterpolator();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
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
    virtual void Unk30();
    virtual bool IsEqual(NiInterpolator* other);
};

// src: RTTI (.?AVNiSingleInterpController@@); fields from this function, names from the modding community (Gamebryo)
class NiSingleInterpController {
public:
    virtual ~NiSingleInterpController();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiInterpolator* interpolator;  // 48
};

bool NiInterpController_IsEqual(NiSingleInterpController* controller, NiSingleInterpController* other);  // the base IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiSingleInterpController) and RTTI. Equal when the base is equal and
// both hold an equal interpolator, or neither holds one.
bool IsEqual(NiSingleInterpController* controller, NiSingleInterpController* other)
{
    if (!NiInterpController_IsEqual(controller, other)) {
        return false;
    }
    if ((controller->interpolator && !other->interpolator) || (!controller->interpolator && other->interpolator)) {
        return false;
    }
    if (controller->interpolator && !controller->interpolator->IsEqual(other->interpolator)) {
        return false;
    }
    return true;
}
}   // namespace f4m_141c1f950

// @f4 0x141c1fa50
// NiSingleInterpController::ResetTimeExtrema   nisingleinterpcontroller.cpp:81
namespace f4m_141c1fa60 {
struct Target_141c1fa60;

class NiSingleInterpController
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v44();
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
    virtual void NiSingleInterpController_ResetTimeExtrema();           // slot 56

    bool IsFlagged() const { return flagged; }

    void NiInterpController_ResetTimeExtrema();

    char pad08[0x10 - 0x8];
    uint16_t flagBits : 5;          // 0x10
    uint16_t flagged : 1;
    uint16_t flagRest : 10;
    char pad12[0x1c - 0x12];
    float startTime;                // 0x1c
    float endTime;                  // 0x20
    char pad24[0x48 - 0x24];
    Target_141c1fa60* target;       // 0x48
};

void NiInterpolator_GetActiveTimeRange(Target_141c1fa60* target, float* start, float* end, bool flag);

void NiSingleInterpController::NiSingleInterpController_ResetTimeExtrema()
{
    if (!IsFlagged())
    {
        NiInterpController_ResetTimeExtrema();
        if (target)
            NiInterpolator_GetActiveTimeRange(target, &startTime, &endTime, true);
    }
}
}   // namespace f4m_141c1fa60

// @f4 0x142af0a90
// `dynamic initializer for 'NiSingleInterpController::ms_RTTI''   nisingleinterpcontroller.cpp:21
namespace f4m_142af0aa0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiSingleInterpController_ms_RTTI;
extern TypeInfo NiInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSingleInterpController type by name.  src: STRING "NiSingleInterpController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiSingleInterpController_ms_RTTI, "NiSingleInterpController", &NiInterpController_ms_RTTI);
}
}   // namespace f4m_142af0aa0
