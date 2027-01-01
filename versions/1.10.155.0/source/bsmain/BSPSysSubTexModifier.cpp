#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141cfdb10
// BSPSysSubTexModifier::CopyMembers   bspsyssubtexmodifier.cpp:103
namespace f4m_141cfdb20 {
struct CopyableRecord141cfdb20
{
    char base[0x30];
    int values[7];
};

void NiPSysModifier_CopyMembers(CopyableRecord141cfdb20* source, CopyableRecord141cfdb20* dest);

// src: reasoned name (base copy, then copies its seven own values)
void BSPSysSubTexModifier_CopyMembers(CopyableRecord141cfdb20* source, CopyableRecord141cfdb20* dest)
{
    NiPSysModifier_CopyMembers(source, dest);
    dest->values[0] = source->values[0];
    dest->values[1] = source->values[1];
    dest->values[2] = source->values[2];
    dest->values[3] = source->values[3];
    dest->values[4] = source->values[4];
    dest->values[5] = source->values[5];
    dest->values[6] = source->values[6];
}
}   // namespace f4m_141cfdb20

// @f4 0x141cfdb60
// BSPSysSubTexModifier::LoadBinary   bspsyssubtexmodifier.cpp:120
namespace f4m_141cfdb70 {
extern "C" void NiPSysModifier_LoadBinary(void* self);

struct Cls_141cfdb70 {
    uint8_t unk00[0x30];
    uint32_t u30;
    uint32_t u34;
    uint32_t u38;
    uint32_t u3c;
    uint32_t u40;
    uint32_t u44;
    uint32_t u48;
};

struct Vtbl_141cfdb70 {
    uint8_t unk00[0x28];
    void* (__fastcall* fn28)(void* self, void* dest, uint32_t size);
};

struct Obj_141cfdb70 {
    Vtbl_141cfdb70* vtable;
    uint64_t unk08;
};

struct Ctx_141cfdb70 {
    uint8_t unk00[0x398];
    Obj_141cfdb70* obj;
};

extern "C" void BSPSysSubTexModifier_LoadBinary(Cls_141cfdb70* self, Ctx_141cfdb70* ctx)
{
    NiPSysModifier_LoadBinary(self);
    Obj_141cfdb70* obj = ctx->obj;
    void* r = obj->vtable->fn28(obj, &self->u30, 4);
    obj->unk08 += reinterpret_cast<uint64_t>(r);
    obj = ctx->obj;
    r = obj->vtable->fn28(obj, &self->u34, 4);
    obj->unk08 += reinterpret_cast<uint64_t>(r);
    obj = ctx->obj;
    r = obj->vtable->fn28(obj, &self->u38, 4);
    obj->unk08 += reinterpret_cast<uint64_t>(r);
    obj = ctx->obj;
    r = obj->vtable->fn28(obj, &self->u3c, 4);
    obj->unk08 += reinterpret_cast<uint64_t>(r);
    obj = ctx->obj;
    r = obj->vtable->fn28(obj, &self->u40, 4);
    obj->unk08 += reinterpret_cast<uint64_t>(r);
    obj = ctx->obj;
    r = obj->vtable->fn28(obj, &self->u44, 4);
    obj->unk08 += reinterpret_cast<uint64_t>(r);
    obj = ctx->obj;
    r = obj->vtable->fn28(obj, &self->u48, 4);
    obj->unk08 += reinterpret_cast<uint64_t>(r);
}
}   // namespace f4m_141cfdb70

// @f4 0x141cfdc70
// BSPSysSubTexModifier::LinkObject   bspsyssubtexmodifier.cpp:133
namespace f4m_141cfdc80 {
void NiPSysModifier_LinkObject();

void BSPSysSubTexModifier_LinkObject(void)
{
    NiPSysModifier_LinkObject();
    return;
}
}   // namespace f4m_141cfdc80

// @f4 0x141cfdc80
// BSPSysSubTexModifier::RegisterStreamables   bspsyssubtexmodifier.cpp:138
namespace f4m_141cfdc90 {
extern "C" bool NiPSysModifier_RegisterStreamables(void* self, void* stream);
// src: PC_PDB_2019 0x141cfdc90
bool BSPSysSubTexModifier_RegisterStreamables(void* self, void* stream) { return NiPSysModifier_RegisterStreamables(self, stream); }
}   // namespace f4m_141cfdc90

// @f4 0x141cfdc90
// BSPSysSubTexModifier::SaveBinary   bspsyssubtexmodifier.cpp:143
namespace f4m_141cfdca0 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback5)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback6)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback7)(uint64_t, uint64_t, uint64_t);
void NiPSysModifier_SaveBinary();

void BSPSysSubTexModifier_SaveBinary(int64_t argument1,int64_t argument2)



{

  int64_t *value1;

  int64_t value2;

  

  NiPSysModifier_SaveBinary();

  value1 = *(int64_t **)(argument2 + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x30), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x34), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x38), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback4*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x3c), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback5*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x40), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback6*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x44), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback7*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x48), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  return;

}
}   // namespace f4m_141cfdca0

// @f4 0x141cfde30
// BSPSysSubTexModifier::CreateObject   bspsyssubtexmodifier.cpp:117
namespace f4m_141cfde40 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_142e34678[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void NiPSysModifier_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;

struct AutoTag_141cfde40 {
    uint32_t prev;
    AutoTag_141cfde40(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag_141cfde40() {
        etMemContextS = prev;
    }
};

struct CreatedObj_141cfde40 {
    void* vtbl;
};

static inline void* GetMemMgr_141cfde40() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and initializes a BSPSysSubTexModifier instance under TLS tag 0x3b.
// src: reasoned name
void* Create_BSPSysSubTexModifier_141cfde40()
{
    AutoTag_141cfde40 guard(0x3b);
    CreatedObj_141cfde40* obj = (CreatedObj_141cfde40*)MemoryManager_Allocate(GetMemMgr_141cfde40(), 0x50, 0, false);
    if (obj) {
        NiPSysModifier_ctor(obj);
        obj->vtbl = DAT_142e34678;
        return obj;
    }
    return 0;
}
}   // namespace f4m_141cfde40

// @f4 0x141cfdee0
// BSPSysSubTexModifier::BSPSysSubTexModifier   bspsyssubtexmodifier.cpp:36
namespace f4m_141cfdef0 {
extern "C" void* BSFixedString_ctor(void* self, const char* str);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void NiPSysModifier_ctor_2(void* self, void* name, uint32_t flags);
extern "C" uint8_t DAT_142e34678[];

struct Cls_141cfdef0 {
    void* vftable;
    uint8_t unk08[0x28];
    float unk30;
    float unk34;
    float unk38;
    float unk3c;
    float unk40;
    float unk44;
    float unk48;
};

extern "C" Cls_141cfdef0* BSPSysSubTexModifier_ctor(Cls_141cfdef0* self, const char* name, float a, float b,
                                        float c, float d, float e, float f, float g)
{
    uint8_t buf[8];
    void* str = BSFixedString_ctor(buf, name);
    NiPSysModifier_ctor_2(self, str, 0xbb8);
    BSFixedString_dtor(buf);
    self->vftable = DAT_142e34678;
    self->unk30 = a;
    self->unk34 = b;
    self->unk38 = c;
    self->unk3c = d;
    self->unk40 = e;
    self->unk44 = f;
    self->unk48 = g;
    return self;
}
}   // namespace f4m_141cfdef0

// @f4 0x141cfe0c0
// BSPSysSubTexModifier::BSPSysSubTexModifier   bspsyssubtexmodifier.cpp:43
namespace f4m_141cfe0d0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e34678[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BSPSysSubTexModifier_ctor_2();
};
// Base class constructor.
void NiPSysModifier_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BSPSysSubTexModifier_ctor_2()
{
    NiPSysModifier_ctor(this);
    vftable = DAT_142e34678;
    return this;
}
}   // namespace f4m_141cfe0d0

// @f4 0x141cfe0f0
// CreateNS_BSPSysSubTexModifier::Create   bspsyssubtexmodifier.cpp:117
namespace f4m_141cfe100 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSPSysSubTexModifier_CreateObject();

void CreateNS_BSPSysSubTexModifier_Create(void)
{
    BSPSysSubTexModifier_CreateObject();
    return;
}
}   // namespace f4m_141cfe100

// @f4 0x141cfe110
// BSPSysSubTexModifier::`scalar deleting destructor'
namespace f4m_141cfe120 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* BSPSysSubTexModifier_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiPSysModifier_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141cfe120

// @f4 0x141cfe170
// BSPSysSubTexModifier::GetRTTI   bspsyssubtexmodifier.h:30
namespace f4m_141cfe180 {
struct NiRTTI;
extern const NiRTTI BSPSysSubTexModifier_ms_RTTI;

class BSPSysSubTexModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPSysSubTexModifier::GetRTTI() const
{
    return &BSPSysSubTexModifier_ms_RTTI;
}
}   // namespace f4m_141cfe180

// @f4 0x142af5990
// `dynamic initializer for 'BSPSysSubTexModifier::ms_RTTI''   bspsyssubtexmodifier.cpp:21
namespace f4m_142af59a0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPSysSubTexModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysSubTexModifier type by name.  src: STRING "BSPSysSubTexModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSPSysSubTexModifier_ms_RTTI, "BSPSysSubTexModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af59a0
