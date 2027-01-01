#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <stddef.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <utility>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x1407e46f0
// TESWaterDisplacement::`scalar deleting destructor'
namespace f4m_1407e4700 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESWaterDisplacement_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESWaterDisplacement_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESWaterDisplacement_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407e4700

// @f4 0x1407e4750
// TESWaterNormals::`scalar deleting destructor'
namespace f4m_1407e4760 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESWaterNormals_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESWaterNormals_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESWaterNormals_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407e4760

// @f4 0x1407e47b0
// TESWaterObject::`scalar deleting destructor'
namespace f4m_1407e47c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESWaterObject_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESWaterObject_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESWaterObject_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407e47c0

// @f4 0x1407e4810
// TESWaterReflections::`scalar deleting destructor'
namespace f4m_1407e4820 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESWaterReflections_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESWaterReflections_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESWaterReflections_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407e4820

// @f4 0x1407e5330
// NiFrustumPlanes::GetActivePlaneState   nifrustumplanes.inl:109
namespace f4m_1407e5340 {
// A holder whose 32-bit field at 0x60 is read here.
struct UnkHolder_1407e5340
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint32_t unk60;
};

// Returns the holder's field at 0x60.
uint32_t NiFrustumPlanes_GetActivePlaneState(const UnkHolder_1407e5340* object)
{
    return object->unk60;
}
}   // namespace f4m_1407e5340

// @f4 0x1407e56d0
// TESWaterSystem::IsWaterVisible   teswater.h:367
namespace f4m_1407e56e0 {
// TESWaterSystem_IsWaterVisible: returns the byte at +0xB2.
// src: reasoned (name unknown)
struct Object_1407e56e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint16_t unkB0;  // B0
    uint8_t  value;  // B2

    uint8_t TESWaterSystem_IsWaterVisible();
};

uint8_t Object_1407e56e0::TESWaterSystem_IsWaterVisible()
{
    return value;
}
}   // namespace f4m_1407e56e0

// @f4 0x1407e5830
// NiAVObject::QAlwaysDraw   niavobject.h:148
namespace f4m_1407e5840 {
struct Flags
{
	char pad00[0x108];
	unsigned int uiFlags;
};

unsigned int NiAVObject_QAlwaysDraw(const Flags* apThis)
{
	return static_cast<unsigned int>((static_cast<unsigned __int64>(apThis->uiFlags) >> 11) & 0x1);
}
}   // namespace f4m_1407e5840

// @f4 0x1407e5850
// Main::QFrameCount   main.h:304
namespace f4m_1407e5860 {
extern uint32_t Main_iFrameCounter;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the 32-bit global 0x14378e3a8.
uint32_t Main_QFrameCount()
{
    return Main_iFrameCounter;
}
}   // namespace f4m_1407e5860

// @f4 0x1407e58a0
// BSPortal::QMultiBoundRoomLeft   bsportal.h:128
namespace f4m_1407e58b0 {
struct Obj {
    char m_pad_0x0[0x130];
    void* m_value;
};

void* BSPortal_QMultiBoundRoomLeft(Obj* self) { return self->m_value; }
}   // namespace f4m_1407e58b0

// @f4 0x1407e58b0
// BSPortal::QMultiBoundRoomRight   bsportal.h:131
namespace f4m_1407e58c0 {
uintptr_t BSPortal_QMultiBoundRoomRight(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const uintptr_t*>(data + 0x138);
}
}   // namespace f4m_1407e58c0

// @f4 0x1407e58c0
// TESWaterForm::QNoiseWindDirection0   teswaterform.h:242
namespace f4m_1407e58d0 {
// TESWaterForm_QNoiseWindDirection0: returns the float at +0x130.
// src: reasoned (name unknown)
struct Object_1407e58d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    float    value;  // 130

    float TESWaterForm_QNoiseWindDirection0();
};

float Object_1407e58d0::TESWaterForm_QNoiseWindDirection0()
{
    return value;
}
}   // namespace f4m_1407e58d0

// @f4 0x1407e58d0
// TESWaterForm::QNoiseWindDirection1   teswaterform.h:243
namespace f4m_1407e58e0 {
// TESWaterForm_QNoiseWindDirection1: returns the float at +0x134.
// src: reasoned (name unknown)
struct Object_1407e58e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint32_t unk130;  // 130
    float    value;  // 134

    float TESWaterForm_QNoiseWindDirection1();
};

float Object_1407e58e0::TESWaterForm_QNoiseWindDirection1()
{
    return value;
}
}   // namespace f4m_1407e58e0

// @f4 0x1407e58e0
// TESWaterForm::QNoiseWindDirection2   teswaterform.h:244
namespace f4m_1407e58f0 {
// TESWaterForm_QNoiseWindDirection2: returns the float at +0x138.
// src: reasoned (name unknown)
struct Object_1407e58f0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    float    value;  // 138

    float TESWaterForm_QNoiseWindDirection2();
};

float Object_1407e58f0::TESWaterForm_QNoiseWindDirection2()
{
    return value;
}
}   // namespace f4m_1407e58f0

// @f4 0x1407e58f0
// TESWaterForm::QNoiseWindSpeed0   teswaterform.h:245
namespace f4m_1407e5900 {
// TESWaterForm_QNoiseWindSpeed0: returns the float at +0x13C.
// src: reasoned (name unknown)
struct Object_1407e5900 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint32_t unk138;  // 138
    float    value;  // 13C

    float TESWaterForm_QNoiseWindSpeed0();
};

float Object_1407e5900::TESWaterForm_QNoiseWindSpeed0()
{
    return value;
}
}   // namespace f4m_1407e5900

// @f4 0x1407e5900
// TESWaterForm::QNoiseWindSpeed1   teswaterform.h:246
namespace f4m_1407e5910 {
// TESWaterForm_QNoiseWindSpeed1: returns the float at +0x140.
// src: reasoned (name unknown)
struct Object_1407e5910 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    float    value;  // 140

    float TESWaterForm_QNoiseWindSpeed1();
};

float Object_1407e5910::TESWaterForm_QNoiseWindSpeed1()
{
    return value;
}
}   // namespace f4m_1407e5910

// @f4 0x1407e5910
// TESWaterForm::QNoiseWindSpeed2   teswaterform.h:247
namespace f4m_1407e5920 {
// TESWaterForm_QNoiseWindSpeed2: returns the float at +0x144.
// src: reasoned (name unknown)
struct Object_1407e5920 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint32_t unk140;  // 140
    float    value;  // 144

    float TESWaterForm_QNoiseWindSpeed2();
};

float Object_1407e5920::TESWaterForm_QNoiseWindSpeed2()
{
    return value;
}
}   // namespace f4m_1407e5920

// @f4 0x1407e5920
// BSPortalSharedNode::QPortal   bsportal.h:74
namespace f4m_1407e5930 {
struct Obj {
    char m_pad_0x0[0x158];
    void* m_value;
};

void* BSPortalSharedNode_QPortal(Obj* self) { return self->m_value; }
}   // namespace f4m_1407e5930

// @f4 0x1407e5930
// TESWaterForm::QResetNoiseTextures   teswaterform.h:280
namespace f4m_1407e5940 {
// TESWaterForm_QResetNoiseTextures: returns the byte at +0x200.
// src: reasoned (name unknown)
struct Object_1407e5940 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint8_t  value;  // 200

    uint8_t TESWaterForm_QResetNoiseTextures();
};

uint8_t Object_1407e5940::TESWaterForm_QResetNoiseTextures()
{
    return value;
}
}   // namespace f4m_1407e5940

// @f4 0x1407e5940
// BSCompoundFrustum::QSkipViewFrustum   bscompoundfrustum.h:147
namespace f4m_1407e5950 {
// BSCompoundFrustum_QSkipViewFrustum: returns the byte at +0xCC.
// src: reasoned (name unknown)
struct Object_1407e5950 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint32_t unkC8;  // C8
    uint8_t  value;  // CC

    uint8_t BSCompoundFrustum_QSkipViewFrustum();
};

uint8_t Object_1407e5950::BSCompoundFrustum_QSkipViewFrustum()
{
    return value;
}
}   // namespace f4m_1407e5950

// @f4 0x1407e5970
// TESWaterForm::QUnderwaterFogAmount   teswaterform.h:212
namespace f4m_1407e5980 {
struct Record_1407e5980
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    float value;
};
float TESWaterForm_QUnderwaterFogAmount(const Record_1407e5980* record)
{
    return record->value;
}
}   // namespace f4m_1407e5980

// @f4 0x1407e5980
// TESWaterForm::QUnderwaterFogDistFar   teswaterform.h:214
namespace f4m_1407e5990 {
// TESWaterForm_QUnderwaterFogDistFar: returns the float at +0xE0.
// src: reasoned (name unknown)
struct Object_1407e5990 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    float    value;  // E0

    float TESWaterForm_QUnderwaterFogDistFar();
};

float Object_1407e5990::TESWaterForm_QUnderwaterFogDistFar()
{
    return value;
}
}   // namespace f4m_1407e5990

// @f4 0x1407e5990
// TESWaterForm::QUnderwaterFogDistNear   teswaterform.h:213
namespace f4m_1407e59a0 {
float TESWaterForm_QUnderwaterFogDistNear(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0xdc);
}
}   // namespace f4m_1407e59a0

// @f4 0x1407e59b0
// TESWaterForm::QWaterMaterial   teswaterform.h:286
namespace f4m_1407e59c0 {
struct Obj {
    char m_pad_0x0[0x1f8];
    void* m_value;
};

void* TESWaterForm_QWaterMaterial(Obj* self) { return self->m_value; }
}   // namespace f4m_1407e59c0

// @f4 0x1407e61a0
// BSSpinLock::TryLock   bsspinlock.h:63
namespace f4m_1407e61b0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// BSSpinLock::try_lock: takes the lock without waiting; the owning thread may take it again.  src: CommonLibF4 (BSLock.h)
bool BSSpinLock_TryLock(BSSpinLock* lock)
{
    const uint32_t id = GetCurrentThreadId();
    if (lock->owningThread == id) {
        _InterlockedIncrement((long*)&lock->lockCount);
        return true;
    }
    const bool locked = _InterlockedCompareExchange((long*)&lock->lockCount, 1, 0) == 0;
    if (locked) {
        lock->owningThread = id;
        _mm_mfence();
    }
    return locked;
}
}   // namespace f4m_1407e61b0
