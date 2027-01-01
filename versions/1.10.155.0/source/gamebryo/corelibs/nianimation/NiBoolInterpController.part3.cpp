#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <new>

// @f4 0x141c55650
// NiBoolInterpController::CopyMembers   niboolinterpcontroller.cpp:79
namespace f4m_141c55660 {
// src: PC_PDB_2019 0x141c1f7e0
class NiSingleInterpController
{
public:
    void CopyMembers(NiSingleInterpController* pkDest, NiCloningProcess& kCloning);
};

class NiBoolInterpController : public NiSingleInterpController
{
public:
    void CopyMembers(NiBoolInterpController* pkDest, NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 0x141c55660
void NiBoolInterpController::CopyMembers(NiBoolInterpController* pkDest, NiCloningProcess& kCloning)
{
    NiSingleInterpController::CopyMembers(pkDest, kCloning);
}
}   // namespace f4m_141c55660

// @f4 0x141c557b0
// NiBoolInterpController::CreateBlendInterpolator   niboolinterpcontroller.cpp:57
namespace f4m_141c557c0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void* MemoryManager_Allocate(MemoryManager* pool, int size, int flags, int reserved);
void NiBlendBoolInterpolator_ctor(void* slot, uint8_t flag, float value, uint8_t extra);

void NiBoolInterpController_CreateBlendInterpolator(void* object, uint32_t index, uint8_t flag, void* context, float value, uint8_t extra)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* slot = MemoryManager_Allocate(&DAT_1438cc980, 0x50, 0, 0);
    if (slot != NULL)
        NiBlendBoolInterpolator_ctor(slot, flag, value, extra);
}
}   // namespace f4m_141c557c0

// @f4 0x141c55850
// NiBoolInterpController::InterpolatorIsCorrectType   niboolinterpcontroller.cpp:67
namespace f4m_141c55860 {
// NiBoolInterpController_InterpolatorIsCorrectType: calls virtual function 46 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c55860 {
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
    virtual void Unk2E();  // 170
};

struct Object_141c55860 {
    uint64_t unk00;  // 00

    void NiBoolInterpController_InterpolatorIsCorrectType(Inner_141c55860* a_object);
};

void Object_141c55860::NiBoolInterpController_InterpolatorIsCorrectType(Inner_141c55860* a_object)
{
    a_object->Unk2E();
}
}   // namespace f4m_141c55860

// @f4 0x142af22e0
// `dynamic initializer for 'NiBoolInterpController::ms_RTTI''   niboolinterpcontroller.cpp:22
namespace f4m_142af22f0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBoolInterpController_ms_RTTI;
extern TypeInfo NiSingleInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBoolInterpController type by name.  src: STRING "NiBoolInterpController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBoolInterpController_ms_RTTI, "NiBoolInterpController", &NiSingleInterpController_ms_RTTI);
}
}   // namespace f4m_142af22f0
