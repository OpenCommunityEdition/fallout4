#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x141bd88e0
// BSLODTriShape::CopyMembers   bslodtrishape.cpp:32
namespace f4m_141bd88f0 {
extern "C" void NiTriShape_CopyMembers(void* self, void* other);

struct Obj_141bd88f0 {
    uint8_t unk000[0x150];
    uint32_t unk150;
    uint32_t unk154;
    uint32_t unk158;
};

extern "C" void BSLODTriShape_CopyMembers(Obj_141bd88f0* self, Obj_141bd88f0* other)
{
    NiTriShape_CopyMembers(self, other);
    other->unk150 = self->unk150;
    other->unk154 = self->unk154;
    other->unk158 = self->unk158;
}
}   // namespace f4m_141bd88f0

// @f4 0x141bd8930
// BSLODTriShape::LoadBinary   bslodtrishape.cpp:46
namespace f4m_141bd8940 {
struct Binary_141bd8940 {
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10(); virtual void Slot18(); virtual void Slot20();
    virtual unsigned __int64 Transfer(void*, unsigned int);
    unsigned __int64 position;
};
struct Stream_141bd8940 {
    unsigned __int64 unk000;
    unsigned __int64 unk008;
    unsigned __int64 unk010;
    unsigned __int64 unk018;
    unsigned __int64 unk020;
    unsigned __int64 unk028;
    unsigned __int64 unk030;
    unsigned __int64 unk038;
    unsigned __int64 unk040;
    unsigned __int64 unk048;
    unsigned __int64 unk050;
    unsigned __int64 unk058;
    unsigned __int64 unk060;
    unsigned __int64 unk068;
    unsigned __int64 unk070;
    unsigned __int64 unk078;
    unsigned __int64 unk080;
    unsigned __int64 unk088;
    unsigned __int64 unk090;
    unsigned __int64 unk098;
    unsigned __int64 unk0a0;
    unsigned __int64 unk0a8;
    unsigned __int64 unk0b0;
    unsigned __int64 unk0b8;
    unsigned __int64 unk0c0;
    unsigned __int64 unk0c8;
    unsigned __int64 unk0d0;
    unsigned __int64 unk0d8;
    unsigned __int64 unk0e0;
    unsigned __int64 unk0e8;
    unsigned __int64 unk0f0;
    unsigned __int64 unk0f8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 unk278;
    unsigned __int64 unk280;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 unk298;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 unk2b0;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 unk2f0;
    unsigned __int64 unk2f8;
    unsigned __int64 unk300;
    unsigned __int64 unk308;
    unsigned __int64 unk310;
    unsigned __int64 unk318;
    unsigned __int64 unk320;
    unsigned __int64 unk328;
    unsigned __int64 unk330;
    unsigned __int64 unk338;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 unk350;
    unsigned __int64 unk358;
    unsigned __int64 unk360;
    unsigned __int64 unk368;
    unsigned __int64 unk370;
    unsigned __int64 unk378;
    unsigned __int64 unk380;
    unsigned __int64 unk388;
    unsigned __int64 unk390;
    Binary_141bd8940* binary;
};
struct BSLODTriShape {
    unsigned __int64 unk000;
    unsigned __int64 unk008;
    unsigned __int64 unk010;
    unsigned __int64 unk018;
    unsigned __int64 unk020;
    unsigned __int64 unk028;
    unsigned __int64 unk030;
    unsigned __int64 unk038;
    unsigned __int64 unk040;
    unsigned __int64 unk048;
    unsigned __int64 unk050;
    unsigned __int64 unk058;
    unsigned __int64 unk060;
    unsigned __int64 unk068;
    unsigned __int64 unk070;
    unsigned __int64 unk078;
    unsigned __int64 unk080;
    unsigned __int64 unk088;
    unsigned __int64 unk090;
    unsigned __int64 unk098;
    unsigned __int64 unk0a0;
    unsigned __int64 unk0a8;
    unsigned __int64 unk0b0;
    unsigned __int64 unk0b8;
    unsigned __int64 unk0c0;
    unsigned __int64 unk0c8;
    unsigned __int64 unk0d0;
    unsigned __int64 unk0d8;
    unsigned __int64 unk0e0;
    unsigned __int64 unk0e8;
    unsigned __int64 unk0f0;
    unsigned __int64 unk0f8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned int value150, value154, value158;
    void NiTriShape_LoadBinary(Stream_141bd8940*);
    void BSLODTriShape_LoadBinary(Stream_141bd8940*);
};
void BSLODTriShape::BSLODTriShape_LoadBinary(Stream_141bd8940* stream) {
    NiTriShape_LoadBinary(stream);
    Binary_141bd8940* binary=stream->binary;
    binary->position += binary->Transfer(&value150, 12);
}
}   // namespace f4m_141bd8940

// @f4 0x141bd8980
// BSLODTriShape::LinkObject   bslodtrishape.cpp:53
namespace f4m_141bd8990 {
void NiTriShape_LinkObject();

void BSLODTriShape_LinkObject(void)
{
    NiTriShape_LinkObject();
    return;
}
}   // namespace f4m_141bd8990

// @f4 0x141bd8990
// BSLODTriShape::RegisterStreamables   bslodtrishape.cpp:58
namespace f4m_141bd89a0 {
void NiTriShape_RegisterStreamables();

void BSLODTriShape_RegisterStreamables(void)
{
    NiTriShape_RegisterStreamables();
    return;
}
}   // namespace f4m_141bd89a0

// @f4 0x141bd89a0
// BSLODTriShape::SaveBinary   bslodtrishape.cpp:63
namespace f4m_141bd89b0 {
struct Binary_141bd89b0 {
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10(); virtual void Slot18(); virtual void Slot20();
    virtual void Slot28();
    virtual unsigned __int64 Transfer(void*, unsigned int);
    unsigned __int64 position;
};
struct Stream_141bd89b0 {
    unsigned __int64 unk000;
    unsigned __int64 unk008;
    unsigned __int64 unk010;
    unsigned __int64 unk018;
    unsigned __int64 unk020;
    unsigned __int64 unk028;
    unsigned __int64 unk030;
    unsigned __int64 unk038;
    unsigned __int64 unk040;
    unsigned __int64 unk048;
    unsigned __int64 unk050;
    unsigned __int64 unk058;
    unsigned __int64 unk060;
    unsigned __int64 unk068;
    unsigned __int64 unk070;
    unsigned __int64 unk078;
    unsigned __int64 unk080;
    unsigned __int64 unk088;
    unsigned __int64 unk090;
    unsigned __int64 unk098;
    unsigned __int64 unk0a0;
    unsigned __int64 unk0a8;
    unsigned __int64 unk0b0;
    unsigned __int64 unk0b8;
    unsigned __int64 unk0c0;
    unsigned __int64 unk0c8;
    unsigned __int64 unk0d0;
    unsigned __int64 unk0d8;
    unsigned __int64 unk0e0;
    unsigned __int64 unk0e8;
    unsigned __int64 unk0f0;
    unsigned __int64 unk0f8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 unk278;
    unsigned __int64 unk280;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 unk298;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 unk2b0;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 unk2f0;
    unsigned __int64 unk2f8;
    unsigned __int64 unk300;
    unsigned __int64 unk308;
    unsigned __int64 unk310;
    unsigned __int64 unk318;
    unsigned __int64 unk320;
    unsigned __int64 unk328;
    unsigned __int64 unk330;
    unsigned __int64 unk338;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 unk350;
    unsigned __int64 unk358;
    unsigned __int64 unk360;
    unsigned __int64 unk368;
    unsigned __int64 unk370;
    unsigned __int64 unk378;
    unsigned __int64 unk380;
    unsigned __int64 unk388;
    unsigned __int64 unk390;
    unsigned __int64 unk398;
    Binary_141bd89b0* binary;
};
struct BSLODTriShape {
    unsigned __int64 unk000;
    unsigned __int64 unk008;
    unsigned __int64 unk010;
    unsigned __int64 unk018;
    unsigned __int64 unk020;
    unsigned __int64 unk028;
    unsigned __int64 unk030;
    unsigned __int64 unk038;
    unsigned __int64 unk040;
    unsigned __int64 unk048;
    unsigned __int64 unk050;
    unsigned __int64 unk058;
    unsigned __int64 unk060;
    unsigned __int64 unk068;
    unsigned __int64 unk070;
    unsigned __int64 unk078;
    unsigned __int64 unk080;
    unsigned __int64 unk088;
    unsigned __int64 unk090;
    unsigned __int64 unk098;
    unsigned __int64 unk0a0;
    unsigned __int64 unk0a8;
    unsigned __int64 unk0b0;
    unsigned __int64 unk0b8;
    unsigned __int64 unk0c0;
    unsigned __int64 unk0c8;
    unsigned __int64 unk0d0;
    unsigned __int64 unk0d8;
    unsigned __int64 unk0e0;
    unsigned __int64 unk0e8;
    unsigned __int64 unk0f0;
    unsigned __int64 unk0f8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned int value150, value154, value158;
    void NiTriShape_SaveBinary(Stream_141bd89b0*);
    void BSLODTriShape_SaveBinary(Stream_141bd89b0*);
};
void BSLODTriShape::BSLODTriShape_SaveBinary(Stream_141bd89b0* stream) {
    NiTriShape_SaveBinary(stream);
    Binary_141bd89b0* binary=stream->binary;
    binary->position += binary->Transfer(&value150, 12);
}
}   // namespace f4m_141bd89b0

// @f4 0x141bd89f0
// BSLODTriShape::IsEqual   bslodtrishape.cpp:70
namespace f4m_141bd8a00 {
void NiTriShape_IsEqual();

void BSLODTriShape_IsEqual(void)
{
    NiTriShape_IsEqual();
    return;
}
}   // namespace f4m_141bd8a00

// @f4 0x141bd8a00
// BSLODTriShape::CreateObject   bslodtrishape.cpp:43
namespace f4m_141bd8a10 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The object's base part; its constructor is the shared one.  src: reasoned name
struct ObjectBase141bca4a0 {
    void** vtable;
    char unknown008[0x158];
};

void NiTriShape_ctor(ObjectBase141bca4a0* base) throw();

// src: RTTI BSLODTriShape
extern void* DAT_142e1b428[];

// src: RTTI BSLODTriShape
struct BSLODTriShape : ObjectBase141bca4a0 {
    BSLODTriShape()
    {
        NiTriShape_ctor(this);
        vtable = DAT_142e1b428;
    }
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(etMemContextS) { etMemContextS = id; }
    ~ContextScope() { etMemContextS = saved; }
};

// Creates a BSLODTriShape (16-byte aligned) with the thread context set to 0x3b.
BSLODTriShape* BSLODTriShape_CreateObject()
{
    ContextScope scope(0x3b);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(BSLODTriShape), 0x10, true);
    if (memory)
        return new (memory) BSLODTriShape();
    return nullptr;
}
}   // namespace f4m_141bd8a10

// @f4 0x141bd8ab0
// BSLODTriShape::BSLODTriShape   bslodtrishape.cpp:98
namespace f4m_141bd8ac0 {
extern "C" void NiTriShape_ctor_2(void* self);
extern "C" void* DAT_142e1b428;

struct BSLODTriShape_141bd8ac0 {
    void* vtable;
    uint8_t unk008[0x148];
    uint32_t unk150;
    uint32_t unk154;
    uint32_t unk158;
};

extern "C" BSLODTriShape_141bd8ac0* BSLODTriShape_ctor(BSLODTriShape_141bd8ac0* self, uint32_t* unused, uint32_t* src)
{
    NiTriShape_ctor_2(self);
    self->vtable = &DAT_142e1b428;
    self->unk150 = src[0];
    self->unk154 = src[1];
    self->unk158 = src[2];
    return self;
}
}   // namespace f4m_141bd8ac0

// @f4 0x141bd8b00
// BSLODTriShape::BSLODTriShape   bslodtrishape.cpp:110
namespace f4m_141bd8b10 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e1b428[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BSLODTriShape_ctor_2();
};
// Base class constructor.
void NiTriShape_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BSLODTriShape_ctor_2()
{
    NiTriShape_ctor(this);
    vftable = DAT_142e1b428;
    return this;
}
}   // namespace f4m_141bd8b10

// @f4 0x141bd8b30
// BSLODTriShape::GetStartIndex   bslodtrishape.cpp:117
namespace f4m_141bd8b40 {
struct ValueTable
{
    uint8_t m_auGap00[0x150];
    uint32_t m_auValues[1];  // 0x150
};

int BSLODTriShape_GetStartIndex(const ValueTable* table, uint32_t flags)
{
    int sum = 0;
    if ((flags & 0x80) > 0)
    {
        uint32_t count = flags & ~0x80u;
        for (uint32_t i = 0; i < count; ++i)
            sum += table->m_auValues[i];
    }
    return sum * 3;
}
}   // namespace f4m_141bd8b40

// @f4 0x141bd8bc0
// BSLODTriShape::GetRenderableTris   bslodtrishape.cpp:168
namespace f4m_141bd8bd0 {
void BSLODTriShape_GetNumPrimitivesAtLodMode();

void BSLODTriShape_GetRenderableTris(void)
{
    BSLODTriShape_GetNumPrimitivesAtLodMode();
    return;
}
}   // namespace f4m_141bd8bd0

// @f4 0x141bd8bd0
// BSLODTriShape::GetRenderable   bslodtrishape.cpp:179
namespace f4m_141bd8be0 {
// src: PC_PDB_2019 0x141bd8be0
class NiSkinPartition
{
public:
    bool GetLevelActive(unsigned int partitionLevel, unsigned int lod);
};

class NiSkinInstance
{
public:
    unsigned char baseAndSkinData[24];
    NiSkinPartition* skinPartition;
};

class NiTriShape
{
protected:
    unsigned char geometryState[312];
    NiSkinInstance* skinInstance;
    unsigned char remainingState[16];
};

class BSLODTriShape : public NiTriShape
{
public:
    bool GetRenderable(unsigned int auiLODMode, unsigned int auiFadeLOD, bool abMeshLODFade);
    unsigned int GetNumPrimitivesAtLodMode(unsigned int auiLODMode) const;

private:
    unsigned int uiNumPrimitivesA[3];
};

bool BSLODTriShape::GetRenderable(unsigned int auiLODMode, unsigned int auiFadeLOD, bool abMeshLODFade)
{
    const unsigned int partitionFlag = 1u << 7;
    bool renderable = true;
    bool active;
    if (skinInstance)
        active = skinInstance->skinPartition->GetLevelActive((auiLODMode >> 7) & 1u, auiLODMode & ~partitionFlag);
    else
        active = GetNumPrimitivesAtLodMode(auiLODMode) != 0;

    bool fadeActive = abMeshLODFade;
    if (abMeshLODFade)
    {
        if (skinInstance)
            fadeActive = skinInstance->skinPartition->GetLevelActive((auiFadeLOD >> 7) & 1u, auiFadeLOD & ~partitionFlag);
        else
            fadeActive = GetNumPrimitivesAtLodMode(auiFadeLOD) != 0;
    }
    if (!active && !fadeActive)
        renderable = false;
    return renderable;
}
}   // namespace f4m_141bd8be0

// @f4 0x141bd8cb0
// BSLODTriShape::GetNumPrimitivesAtLodMode   bslodtrishape.cpp:139
namespace f4m_141bd8cc0 {
class BSLODTriShape {
public:
    unsigned int GetNumPrimitivesAtLodMode(unsigned int mode) const;
    char geometry[0x150];
    unsigned int lodSizes[3];
};

// src: PC_PDB_2019 0x141bd8cc0
unsigned int BSLODTriShape::GetNumPrimitivesAtLodMode(unsigned int mode) const {
    unsigned int count = 0;
    if ((mode & 0x80u) > 0u) {
        count = lodSizes[mode & ~0x80u];
    } else {
        for (unsigned int i = 0; i < mode; ++i)
            count += lodSizes[i];
    }
    return count;
}
}   // namespace f4m_141bd8cc0

// @f4 0x141bd8d60
// BSLODTriShape::`scalar deleting destructor'
namespace f4m_141bd8d70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NiTriShape_dtor(void*, int);

void* BSLODTriShape_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiTriShape_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141bd8d70

// @f4 0x141bd8dc0
// BSLODTriShape::GetRTTI   bslodtrishape.h:36
namespace f4m_141bd8dd0 {
struct NiRTTI;
extern const NiRTTI BSLODTriShape_ms_RTTI;

class BSLODTriShape {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSLODTriShape::GetRTTI() const
{
    return &BSLODTriShape_ms_RTTI;
}
}   // namespace f4m_141bd8dd0

// @f4 0x142af0270
// `dynamic initializer for 'BSLODTriShape::ms_RTTI''   bslodtrishape.cpp:24
namespace f4m_142af0280 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLODTriShape_ms_RTTI;
extern TypeInfo NiTriShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLODTriShape type by name.  src: STRING "BSLODTriShape"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSLODTriShape_ms_RTTI, "BSLODTriShape", &NiTriShape_ms_RTTI);
}
}   // namespace f4m_142af0280
