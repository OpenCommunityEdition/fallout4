#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141c2b5b0
// BSBlendTreadTransfInterpolator::LoadBinary   bsblendtreadtransfinterpolator.cpp:48
namespace f4m_141c2b5c0 {
void NiBlendInterpolator_LoadBinary();

void BSBlendTreadTransfInterpolator_LoadBinary(void)
{
    NiBlendInterpolator_LoadBinary();
    return;
}
}   // namespace f4m_141c2b5c0

// @f4 0x141c2b5c0
// BSBlendTreadTransfInterpolator::LinkObject   bsblendtreadtransfinterpolator.cpp:57
namespace f4m_141c2b5d0 {
void NiBlendInterpolator_LinkObject();

void BSBlendTreadTransfInterpolator_LinkObject(void)
{
    NiBlendInterpolator_LinkObject();
    return;
}
}   // namespace f4m_141c2b5d0

// @f4 0x141c2b5d0
// BSBlendTreadTransfInterpolator::RegisterStreamables   bsblendtreadtransfinterpolator.cpp:67
namespace f4m_141c2b5e0 {
void NiBlendInterpolator_RegisterStreamables();

void BSBlendTreadTransfInterpolator_RegisterStreamables(void)
{
    NiBlendInterpolator_RegisterStreamables();
    return;
}
}   // namespace f4m_141c2b5e0

// @f4 0x141c2b5e0
// BSBlendTreadTransfInterpolator::SaveBinary   bsblendtreadtransfinterpolator.cpp:76
namespace f4m_141c2b5f0 {
void NiBlendInterpolator_SaveBinary();

void BSBlendTreadTransfInterpolator_SaveBinary(void)
{
    NiBlendInterpolator_SaveBinary();
    return;
}
}   // namespace f4m_141c2b5f0

// @f4 0x141c2b5f0
// BSBlendTreadTransfInterpolator::IsEqual   bsblendtreadtransfinterpolator.cpp:86
namespace f4m_141c2b600 {
void NiBlendInterpolator_IsEqual();

void BSBlendTreadTransfInterpolator_IsEqual(void)
{
    NiBlendInterpolator_IsEqual();
    return;
}
}   // namespace f4m_141c2b600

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

// @f4 0x141c2b7c0
// BSBlendTreadTransfInterpolator::BSBlendTreadTransfInterpolator   bsblendtreadtransfinterpolator.cpp:31
namespace f4m_141c2b7d0 {
// The constructor of BSBlendTreadTransfInterpolator: builds the base part, sets its own vtable and clears the 32-bit value at +0x48.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141c2aaa0, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base_141c2b7d0 {
public:
    Base_141c2b7d0() { NiBlendInterpolator_ctor(); }
    virtual ~Base_141c2b7d0();

    void NiBlendInterpolator_ctor();  // the base part's constructor body

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// src: RTTI
class BSBlendTreadTransfInterpolator : public Base_141c2b7d0 {
public:
    BSBlendTreadTransfInterpolator();
    virtual ~BSBlendTreadTransfInterpolator();

    uint32_t value;  // 48
};

BSBlendTreadTransfInterpolator::BSBlendTreadTransfInterpolator() : value(0)
{
}
}   // namespace f4m_141c2b7d0

// @f4 0x141c2b7f0
// BSBlendTreadTransfInterpolator::~BSBlendTreadTransfInterpolator   bsblendtreadtransfinterpolator.cpp:38
namespace f4m_141c2b800 {
struct Obj {
    void* m_value;
};

extern "C" char DAT_142e1f0e8;
extern "C" void NiBlendInterpolator_dtor(Obj*);
void BSBlendTreadTransfInterpolator_dtor(Obj* self) { self->m_value = &DAT_142e1f0e8; NiBlendInterpolator_dtor(self); }
}   // namespace f4m_141c2b800

// @f4 0x141c2b810
// BSBlendTreadTransfInterpolator::Update   bsblendtreadtransfinterpolator.cpp:117
namespace f4m_141c2b820 {
class NiObjectNET;
struct NiQuatTransform;

// src: RTTI (.?AVBSBlendTreadTransfInterpolator@@, a NiBlendInterpolator); fields from this function, names from the modding community (Gamebryo)
struct BSBlendTreadTransfInterpolatorUpdateView {
    void* vtable;
    void* unk08;
    float lastTime;          // 10
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t interpCount;     // 1A
};

bool BSBlendTreadTransfInterpolator_StoreSingleValue(BSBlendTreadTransfInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuatTransform& value);  // StoreSingleValue
void NiBlendInterpolator_ComputeNormalizedWeights(BSBlendTreadTransfInterpolatorUpdateView* interpolator);                                                  // NiBlendInterpolator::ComputeNormalizedWeights
bool BSBlendTreadTransfInterpolator_BlendValues(BSBlendTreadTransfInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuatTransform& value);  // BlendValues

// src: modding community (NiInterpolator::Update, slot 40, overridden by BSBlendTreadTransfInterpolator) and RTTI. One interpolator
// stores its value directly; several are weighted and blended; the time is remembered either way.
bool Update(BSBlendTreadTransfInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuatTransform& value)
{
    bool result = false;
    if (interpolator->interpCount == 1) {
        result = BSBlendTreadTransfInterpolator_StoreSingleValue(interpolator, time, target, value);
    } else if (interpolator->interpCount > 0) {
        NiBlendInterpolator_ComputeNormalizedWeights(interpolator);
        result = BSBlendTreadTransfInterpolator_BlendValues(interpolator, time, target, value);
    }
    interpolator->lastTime = time;
    return result;
}
}   // namespace f4m_141c2b820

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

// @f4 0x141c2bbd0
// CreateNS_BSBlendTreadTransfInterpolator::Create   bsblendtreadtransfinterpolator.cpp:40
namespace f4m_141c2bbe0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSBlendTreadTransfInterpolator_CreateObject();

void CreateNS_BSBlendTreadTransfInterpolator_Create(void)
{
    BSBlendTreadTransfInterpolator_CreateObject();
    return;
}
}   // namespace f4m_141c2bbe0

// @f4 0x141c2bbe0
// BSBlendTreadTransfInterpolator::`scalar deleting destructor'
namespace f4m_141c2bbf0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiBlendInterpolator_dtor(void* object);

// src: RTTI (BSBlendTreadTransfInterpolator, vtable slot 0 is its scalar deleting destructor)
class BSBlendTreadTransfInterpolator
{
public:
	virtual ~BSBlendTreadTransfInterpolator() { NiBlendInterpolator_dtor(this); }

	void* BSBlendTreadTransfInterpolator_scalar_deleting_destructor(unsigned int flags);
};

void* BSBlendTreadTransfInterpolator::BSBlendTreadTransfInterpolator_scalar_deleting_destructor(unsigned int flags)
{
	this->BSBlendTreadTransfInterpolator::~BSBlendTreadTransfInterpolator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141c2bbf0

// @f4 0x141c2bc40
// BSBlendTreadTransfInterpolator::GetRTTI   bsblendtreadtransfinterpolator.h:38
namespace f4m_141c2bc50 {
struct NiRTTI;
extern const NiRTTI BSBlendTreadTransfInterpolator_ms_RTTI;

class BSBlendTreadTransfInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSBlendTreadTransfInterpolator::GetRTTI() const
{
    return &BSBlendTreadTransfInterpolator_ms_RTTI;
}
}   // namespace f4m_141c2bc50

// @f4 0x141c2bc50
// BSTreadTransfInterpolator::QDiffLerp   bstreadtransfinterpolator.h:74
namespace f4m_141c2bc60 {
struct Self141c2bc60 {
    void* f000; void* f008; void* f010; void* f018; void* f020;
    float value;
};

// src: reasoned - float accessor at offset 0x28
float BSTreadTransfInterpolator_QDiffLerp(Self141c2bc60* self)
{
    return self->value;
}
}   // namespace f4m_141c2bc60

// @f4 0x141c2bc60
// BSBlendTreadTransfInterpolator::Update   bsblendtreadtransfinterpolator.h:52
namespace f4m_141c2bc70 {
void NiInterpolator_Update();

void BSBlendTreadTransfInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}
}   // namespace f4m_141c2bc70

// @f4 0x141c2bc70
// BSBlendTreadTransfInterpolator::Update   bsblendtreadtransfinterpolator.h:54
namespace f4m_141c2bc80 {
void NiInterpolator_Update_2();

void BSBlendTreadTransfInterpolator_Update_2(void)
{
    NiInterpolator_Update_2();
    return;
}
}   // namespace f4m_141c2bc80

// @f4 0x141c2bc80
// BSBlendTreadTransfInterpolator::Update   bsblendtreadtransfinterpolator.h:53
namespace f4m_141c2bc90 {
void NiInterpolator_Update_3();

void BSBlendTreadTransfInterpolator_Update_3(void)
{
    NiInterpolator_Update_3();
    return;
}
}   // namespace f4m_141c2bc90

// @f4 0x141c2bc90
// BSBlendTreadTransfInterpolator::Update   bsblendtreadtransfinterpolator.h:55
namespace f4m_141c2bca0 {
void NiInterpolator_Update_4();

void BSBlendTreadTransfInterpolator_Update_4(void)
{
    NiInterpolator_Update_4();
    return;
}
}   // namespace f4m_141c2bca0

// @f4 0x141c2bca0
// BSBlendTreadTransfInterpolator::Update   bsblendtreadtransfinterpolator.h:51
namespace f4m_141c2bcb0 {
void NiInterpolator_Update_5();

void BSBlendTreadTransfInterpolator_Update_5(void)
{
    NiInterpolator_Update_5();
    return;
}
}   // namespace f4m_141c2bcb0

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
