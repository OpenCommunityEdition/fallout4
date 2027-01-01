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

// @f4 0x141bc9af0
// NiTriBasedGeom::LoadBinary   nitribasedgeom.cpp:58
namespace f4m_141bc9b00 {
void NiGeometry_LoadBinary();

void NiTriBasedGeom_LoadBinary(void)
{
    NiGeometry_LoadBinary();
    return;
}
}   // namespace f4m_141bc9b00

// @f4 0x141bc9b00
// NiTriBasedGeom::LinkObject   nitribasedgeom.cpp:63
namespace f4m_141bc9b10 {
void NiGeometry_LinkObject();

void NiTriBasedGeom_LinkObject(void)
{
    NiGeometry_LinkObject();
    return;
}
}   // namespace f4m_141bc9b10

// @f4 0x141bc9b10
// NiTriBasedGeom::RegisterStreamables   nitribasedgeom.cpp:68
namespace f4m_141bc9b20 {
void NiGeometry_RegisterStreamables();

void NiTriBasedGeom_RegisterStreamables(void)
{
    NiGeometry_RegisterStreamables();
    return;
}
}   // namespace f4m_141bc9b20

// @f4 0x141bc9b20
// NiTriBasedGeom::SaveBinary   nitribasedgeom.cpp:73
namespace f4m_141bc9b30 {
void NiGeometry_SaveBinary();

void NiTriBasedGeom_SaveBinary(void)
{
    NiGeometry_SaveBinary();
    return;
}
}   // namespace f4m_141bc9b30

// @f4 0x141bc9b30
// NiTriBasedGeom::IsEqual   nitribasedgeom.cpp:78
namespace f4m_141bc9b40 {
void NiGeometry_IsEqual();

void NiTriBasedGeom_IsEqual(void)
{
    NiGeometry_IsEqual();
    return;
}
}   // namespace f4m_141bc9b40

// @f4 0x141bc9b40
// NiTriBasedGeom::~NiTriBasedGeom   nitribasedgeom.cpp:35
namespace f4m_141bc9b50 {
struct DispatchObject141bc9b50 { const void* dispatch; };
extern const char DAT_142e189c8[];
void NiGeometry_dtor(DispatchObject141bc9b50* self);

void NiTriBasedGeom_dtor(DispatchObject141bc9b50* self)
{
    self->dispatch = DAT_142e189c8;
    NiGeometry_dtor(self);
}
}   // namespace f4m_141bc9b50

// @f4 0x141bc9b60
// NiTriBasedGeom::SetModelData   nitribasedgeom.cpp:39
namespace f4m_141bc9b70 {
void NiGeometry_SetModelData();

void NiTriBasedGeom_SetModelData(void)
{
    NiGeometry_SetModelData();
    return;
}
}   // namespace f4m_141bc9b70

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

// @f4 0x141bc9ba0
// NiTriBasedGeom::NiTriBasedGeom   nitribasedgeom.cpp:27
namespace f4m_141bc9bb0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e189c8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiTriBasedGeom_ctor();
};
// Base class constructor.
void NiGeometry_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiTriBasedGeom_ctor()
{
    NiGeometry_ctor(this);
    vftable = DAT_142e189c8;
    return this;
}
}   // namespace f4m_141bc9bb0

// @f4 0x141bc9bd0
// NiTriBasedGeom::NiTriBasedGeom   nitribasedgeom.cpp:31
namespace f4m_141bc9be0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e189c8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiTriBasedGeom_ctor_2();
};
// Base class constructor.
void NiGeometry_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiTriBasedGeom_ctor_2()
{
    NiGeometry_ctor_2(this);
    vftable = DAT_142e189c8;
    return this;
}
}   // namespace f4m_141bc9be0

// @f4 0x141bc9c00
// NiTriBasedGeom::`scalar deleting destructor'
namespace f4m_141bc9c10 {
extern const void* const DAT_142e189c8[];
void NiGeometry_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTriBasedGeom; REASONED; destroys the object and conditionally releases its storage.
void* DeleteNiTriBasedGeom(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142e189c8;
    NiGeometry_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, true);
    }
    return object;
}
}   // namespace f4m_141bc9c10

// @f4 0x141bc9c80
// NiTriBasedGeom::GetRTTI   nitribasedgeom.h:28
namespace f4m_141bc9c90 {
struct NiRTTI;
extern const NiRTTI NiTriBasedGeom_ms_RTTI;

class NiTriBasedGeom {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTriBasedGeom::GetRTTI() const
{
    return &NiTriBasedGeom_ms_RTTI;
}
}   // namespace f4m_141bc9c90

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
