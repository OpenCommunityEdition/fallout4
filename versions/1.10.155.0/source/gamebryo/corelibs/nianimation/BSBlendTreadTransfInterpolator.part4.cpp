#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141c2b790
// BSBlendTreadTransfInterpolator::CopyMembers   bsblendtreadtransfinterpolator.cpp:97
namespace f4m_141c2b7a0 {
struct Object
{
    uint8_t unknown000[0x48];
    uint32_t unknown048;
};

void NiBlendInterpolator_CopyMembers(Object* object, Object* source);

void BSBlendTreadTransfInterpolator_CopyMembers(Object* object, Object* source)
{
    NiBlendInterpolator_CopyMembers(object, source);
    source->unknown048 = object->unknown048;
}
}   // namespace f4m_141c2b7a0

// @f4 0x141c2b890
// BSBlendTreadTransfInterpolator::InterpolatorIsCorrectType   bsblendtreadtransfinterpolator.cpp:105
namespace f4m_141c2b8a0 {
// BSBlendTreadTransfInterpolator_InterpolatorIsCorrectType: calls virtual function 51 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c2b8a0 {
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

struct Object_141c2b8a0 {
    uint64_t unk00;  // 00

    void BSBlendTreadTransfInterpolator_InterpolatorIsCorrectType(Inner_141c2b8a0* a_object);
};

void Object_141c2b8a0::BSBlendTreadTransfInterpolator_InterpolatorIsCorrectType(Inner_141c2b8a0* a_object)
{
    a_object->Unk33();
}
}   // namespace f4m_141c2b8a0

// @f4 0x142af1030
// `dynamic initializer for 'BSBlendTreadTransfInterpolator::ms_RTTI''   bsblendtreadtransfinterpolator.cpp:24
namespace f4m_142af1040 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSBlendTreadTransfInterpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBlendTreadTransfInterpolator type by name.  src: STRING "BSBlendTreadTransfInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSBlendTreadTransfInterpolator_ms_RTTI, "BSBlendTreadTransfInterpolator", &NiBlendInterpolator_ms_RTTI);
}
}   // namespace f4m_142af1040
