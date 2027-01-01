#include "f4_common.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141bc9ae0
// NiTriBasedGeom::CopyMembers   nitribasedgeom.cpp:49
namespace f4m_141bc9af0 {
void NiGeometry_CopyMembers();

void NiTriBasedGeom_CopyMembers(void)
{
    NiGeometry_CopyMembers();
    return;
}
}   // namespace f4m_141bc9af0

// @f4 0x141bc9b70
// NiTriBasedGeom::GetRenderableTris   nitribasedgeom.cpp:99
namespace f4m_141bc9b80 {
class Inner_141bc9b80 {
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
    virtual void Slot28();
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
    virtual unsigned short Slot46();
};

struct Object_141bc9b80 {
    char unk000[0x130];
    Inner_141bc9b80* inner;  // 130
};

// src: reasoned; the inner object slot 46 value, widened. Name unknown.
unsigned int NiTriBasedGeom_GetRenderableTris(const Object_141bc9b80* object)
{
    return object->inner->Slot46();
}
}   // namespace f4m_141bc9b80

// @f4 0x142aefae0
// `dynamic initializer for 'NiTriBasedGeom::ms_RTTI''   nitribasedgeom.cpp:22
namespace f4m_142aefaf0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTriBasedGeom_ms_RTTI;
extern TypeInfo NiGeometry_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTriBasedGeom type by name.  src: STRING "NiTriBasedGeom"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiTriBasedGeom_ms_RTTI, "NiTriBasedGeom", &NiGeometry_ms_RTTI);
}
}   // namespace f4m_142aefaf0
