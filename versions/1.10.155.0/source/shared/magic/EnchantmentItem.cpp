#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "Setting.h"
#include <new>
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140073520
// EnchantmentItem::~EnchantmentItem   enchantmentitem.cpp:51
namespace f4m_140073520 {
struct Object
{
	void** pVtable;
	char pad08[0x60];
	void** pVtable68;
	char pad70[0x8];
	void** pVtable78;
	void** pVtable80;
};
extern void* DAT_142c4e768[];
extern void* DAT_142c4eb98[];
extern void* DAT_142c4ebe8[];
extern void* DAT_142c4ec30[];
void MagicItem_RemoveAllEffects(Object* apThis);
void MagicItem_dtor(Object* apThis);

void EnchantmentItem_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c4e768;
	apThis->pVtable68 = DAT_142c4eb98;
	apThis->pVtable78 = DAT_142c4ebe8;
	apThis->pVtable80 = DAT_142c4ec30;
	MagicItem_RemoveAllEffects(apThis);
	MagicItem_dtor(apThis);
}
}   // namespace f4m_140073520

// @f4 0x140073570
// EnchantmentItem::InitializeData   enchantmentitem.cpp:57
namespace f4m_140073570 {
void MagicItem_InitializeData(void*);

struct S3570 {
    char pad[0xd0];
    int d0;
    int d4;
    int d8;
    int dc;
    int e0;
    int e4;
    int e8;
    char pad2[0xf0 - 0xec];
    uint64_t f0, f8;
};

void EnchantmentItem_InitializeData(S3570* self)
{
    self->d0 = -1;
    self->dc = -1;
    self->e4 = 6;
    self->d8 = 3;
    self->e0 = 5;
    self->d4 = 0;
    self->e8 = 0;
    self->f0 = 0;
    self->f8 = 0;
    MagicItem_InitializeData(self);
}
}   // namespace f4m_140073570

// @f4 0x1400735d0
// EnchantmentItem::ClearData   enchantmentitem.cpp:89
namespace f4m_1400735d0 {
extern "C" void MagicItem_RemoveAllEffects(void* self);
// src: PC_PDB_2019 0x1400735d0
void EnchantmentItem_ClearData(void* self) { MagicItem_RemoveAllEffects(self); }
}   // namespace f4m_1400735d0

// @f4 0x1400735e0
// EnchantmentItem::InitItemImpl   enchantmentitem.cpp:68
namespace f4m_1400735e0 {
class TESForm{public:virtual ~TESForm();unsigned f8,fc,flags,f14;bool IsDeleted()const{return (flags>>3)&1;}void* TESForm_GetFile(int);};
class EnchantmentItem:public TESForm{};class BGSListForm:public TESForm{};
void TESForm_AddCompileIndex(unsigned&,void*);TESForm* TESForm_GetFormByNumericID(unsigned);
class Object:public TESForm{public:char unknown18[0xd8];EnchantmentItem* enchantment;BGSListForm* list;void MagicItem_InitItemImpl();void EnchantmentItem_InitItemImpl();};
void Object::EnchantmentItem_InitItemImpl(){if(IsDeleted())return;MagicItem_InitItemImpl();EnchantmentItem* e=enchantment;unsigned id=(unsigned)(size_t)e;if(id){TESForm_AddCompileIndex(id,TESForm_GetFile(-1));e=dynamic_cast<EnchantmentItem*>(TESForm_GetFormByNumericID(id));}enchantment=e;BGSListForm* l=list;id=(unsigned)(size_t)l;if(id){TESForm_AddCompileIndex(id,TESForm_GetFile(-1));l=dynamic_cast<BGSListForm*>(TESForm_GetFormByNumericID(id));}list=l;}
}   // namespace f4m_1400735e0

// @f4 0x1400736c0
// EnchantmentItem::IsValidEnchantForObject   enchantmentitem.cpp:130
namespace f4m_1400736c0 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unk08[0x1a - 0x08];
    uint8_t formType;  // 1a
    uint8_t unk1b[0x20 - 0x1b];
};

class TESObject : public TESForm
{
public:
    uint8_t unk20[0x2cf - 0x20];
    uint8_t unk2cf;  // 2cf
};

class MagicItem;

struct MagicItemVtbl1400736c0
{
    void* unk000[0x338 / 8];
    int (*vf338)(const MagicItem* item);
    void* unk340;
    int (*vf348)(const MagicItem* item);
    void* unk350;
    int (*vf358)(const MagicItem* item);
};

class MagicItem
{
public:
    MagicItemVtbl1400736c0* vtbl;
};

bool HasUnitMagicItemModes(const MagicItem* item);

// Tests whether the magic item can be used with the given form, by the form's type.
// src: reasoned name unknown; kept as the placeholder.
bool EnchantmentItem_IsValidEnchantForObject(const MagicItem* item, TESForm* form)
{
    TESObject* object = dynamic_cast<TESObject*>(form);
    bool result = false;
    if (object)
    {
        int type = object->formType;
        switch (type)
        {
        case 0x1d:
            result = item->vtbl->vf348(item) == 0 && item->vtbl->vf358(item) == 0;
            break;
        case 0x2b:
            if (object->unk2cf == 8)
                result = item->vtbl->vf338(item) == 0xc;
            else
                result = HasUnitMagicItemModes(item);
            break;
        case 0x2c:
        case 0x2d:
            result = HasUnitMagicItemModes(item);
            break;
        case 0x5a:
            result = true;
            break;
        }
    }
    return result;
}
}   // namespace f4m_1400736c0

// @f4 0x140073780
// EnchantmentItem::CanAddEffect   enchantmentitem.cpp:174
namespace f4m_140073780 {
// EffectArchetypes::ArchetypeID // src: PDB 1.10.155
typedef int ArchetypeID;

// EffectSetting::EffectSettingData (minimal, offsets from disassembly) // src: PDB 1.10.155
struct EffectSettingData
{
    unsigned int iFlags;          // offset 0x00
    float fBaseCost;              // offset 0x04
    void* pAssociatedForm;        // offset 0x08
    void* pAssociatedSkill;       // offset 0x10
    void* pResistVariable;        // offset 0x18
    int16_t iNumCounterEffects;   // offset 0x20
    int16_t pad22;                // offset 0x22
    void* pLight;                 // offset 0x28
    float fTaperWeight;           // offset 0x30
    void* pEffectShader;          // offset 0x38
    void* pEnchantEffect;         // offset 0x40
    int iMinimumSkill;            // offset 0x48
    int iSpellmakingArea;         // offset 0x4C
    float fSpellmakingChargeTime; // offset 0x50
    float fTaperCurve;            // offset 0x54
    float fTaperDuration;         // offset 0x58
    float fSecondaryAVWeight;     // offset 0x5C
    ArchetypeID eArchetype;       // offset 0x60
    void* pPrimaryAV;             // offset 0x68
    void* pProjectileBase;        // offset 0x70 -- but disassembly shows [rdx+0x70] = iFlags
};

// EffectSetting (minimal, offsets from disassembly) // src: PDB 1.10.155
// [rdx+0x70] = iFlags, [rdx+0xd0] = eArchetype
// EffectSetting inherits TESForm, TESFullName, BGSMenuDisplayObject, BGSKeywordForm
// then has pFilterValidationFunction (8), pFilterValidationItem (8), then data
struct EffectSetting
{
    char _pad0[0x70];             // base classes + function pointers
    EffectSettingData data;       // starts at 0x70 (iFlags at 0x70, eArchetype at 0xD0)
};

// BSTArray<EffectItem*, BSTArrayHeapAllocator> layout:
// BSTArrayHeapAllocator: void* data (8) + uint32_t capacity (4) + 4 padding = 16 bytes
// BSTArrayBase: uint32_t size (4)
// Total: 20 bytes, but aligned to 8 = 24 bytes
// EnchantmentItem inherits MagicItem which inherits TESBoundObject, TESFullName, BGSKeywordForm
// listOfEffects is the first field of MagicItem after base classes
// [rcx+0xa8] = listOfEffects.size
struct EnchantmentItem
{
    char _pad0[0x98];             // base classes up to listOfEffects start
    BSTArrayHeapAllocator listOfEffects_alloc;  // offset 0x98: data (8) + capacity (4) + pad (4) = 16
    BSTArrayBase listOfEffects_base;            // offset 0xa8: size (4)
};

// Callees from pack.json
int __fastcall EffectArchetypes_GetAssociatedFormType(int a1); // EffectArchetypes::GetAssociatedFormType // src: PDB 1.10.155
bool __fastcall MagicItem_HasEffect(EnchantmentItem* a1, int a2); // MagicItem::HasEffect // src: PDB 1.10.155

// EnchantmentItem::CanAddEffect // src: PDB 1.10.155
bool __fastcall EnchantmentItem_CanAddEffect(EnchantmentItem* a_this, EffectSetting* apEffect)
{
    if (a_this->listOfEffects_base.size != 0)
    {
        if ((unsigned int)EffectArchetypes_GetAssociatedFormType(apEffect->data.eArchetype) != 0)
        {
            if (((unsigned char)((unsigned int)apEffect->data.iFlags >> 0x12)) & 1)
            {
                return MagicItem_HasEffect(a_this, 0x40000) == 0;
            }
        }
    }
    return true;
}
}   // namespace f4m_140073780

// @f4 0x1400737f0
// EnchantmentItem::EnchantmentItemFilterValidationFunction   enchantmentitem.cpp:199
namespace f4m_1400737f0 {
// The flag word at +0x70: the 0x40000 bit is bit 18.
struct UnkFlagWord
{
    uint32_t unkBits : 18;   // bits 00-11
    uint32_t flag40000 : 1;  // bit 12
    uint32_t unkRest : 13;   // bits 13-1F
};

// The object the check reads its flags and its id from.
struct UnkFlagSource
{
    uint64_t unk000; // 000
    uint64_t unk008; // 008
    uint64_t unk010; // 010
    uint64_t unk018; // 018
    uint64_t unk020; // 020
    uint64_t unk028; // 028
    uint64_t unk030; // 030
    uint64_t unk038; // 038
    uint64_t unk040; // 040
    uint64_t unk048; // 048
    uint64_t unk050; // 050
    uint64_t unk058; // 058
    uint64_t unk060; // 060
    uint64_t unk068; // 068
    UnkFlagWord unk070; // 070
    uint32_t unk074; // 074
    uint64_t unk078; // 078
    uint64_t unk080; // 080
    uint64_t unk088; // 088
    uint64_t unk090; // 090
    uint64_t unk098; // 098
    uint64_t unk0A0; // 0A0
    uint64_t unk0A8; // 0A8
    uint64_t unk0B0; // 0B0
    uint64_t unk0B8; // 0B8
    uint64_t unk0C0; // 0C0
    uint64_t unk0C8; // 0C8
    uint32_t unk0D0; // 0D0
};

// The other object: only its dword at 0xA8 matters here.
struct UnkFlagQuery
{
    uint64_t unk000; // 000
    uint64_t unk008; // 008
    uint64_t unk010; // 010
    uint64_t unk018; // 018
    uint64_t unk020; // 020
    uint64_t unk028; // 028
    uint64_t unk030; // 030
    uint64_t unk038; // 038
    uint64_t unk040; // 040
    uint64_t unk048; // 048
    uint64_t unk050; // 050
    uint64_t unk058; // 058
    uint64_t unk060; // 060
    uint64_t unk068; // 068
    uint64_t unk070; // 070
    uint64_t unk078; // 078
    uint64_t unk080; // 080
    uint64_t unk088; // 088
    uint64_t unk090; // 090
    uint64_t unk098; // 098
    uint64_t unk0A0; // 0A0
    uint32_t unk0A8; // 0A8
};

int32_t EffectArchetypes_GetAssociatedFormType(uint32_t id);
bool MagicItem_HasEffect(UnkFlagQuery* target, uint32_t flags);

// Whether the owner's id is live and carries the 0x40000 bit, and the target does
// not itself answer for that flag.
bool EnchantmentItem_EnchantmentItemFilterValidationFunction(UnkFlagSource* owner, UnkFlagQuery* target)
{
    bool result = true;
    if (target->unk0A8 != 0 && EffectArchetypes_GetAssociatedFormType(owner->unk0D0) && static_cast<bool>(owner->unk070.flag40000))
        result = !MagicItem_HasEffect(target, 0x40000);
    return result;
}
}   // namespace f4m_1400737f0

// @f4 0x140073860
// EnchantmentItem::SetCastingType   enchantmentitem.cpp:218
namespace f4m_140073860 {
// An object whose dword at 0xD8 is handed to the follow-up call.
struct UnkHeldValueOwner
{
    uint64_t unk000; // 000
    uint64_t unk008; // 008
    uint64_t unk010; // 010
    uint64_t unk018; // 018
    uint64_t unk020; // 020
    uint64_t unk028; // 028
    uint64_t unk030; // 030
    uint64_t unk038; // 038
    uint64_t unk040; // 040
    uint64_t unk048; // 048
    uint64_t unk050; // 050
    uint64_t unk058; // 058
    uint64_t unk060; // 060
    uint64_t unk068; // 068
    uint64_t unk070; // 070
    uint64_t unk078; // 078
    uint64_t unk080; // 080
    uint64_t unk088; // 088
    uint64_t unk090; // 090
    uint64_t unk098; // 098
    uint64_t unk0A0; // 0A0
    uint64_t unk0A8; // 0A8
    uint64_t unk0B0; // 0B0
    uint64_t unk0B8; // 0B8
    uint64_t unk0C0; // 0C0
    uint64_t unk0C8; // 0C8
    uint64_t unk0D0; // 0D0

    uint32_t unkD8; // 0D8
};

void MagicItem_SetCastingType(UnkHeldValueOwner* owner, uint32_t value);

// Stores the value and lets the follow-up call refresh what depends on it.
void EnchantmentItem_SetCastingType(UnkHeldValueOwner* owner, uint32_t value)
{
    owner->unkD8 = value;
    MagicItem_SetCastingType(owner, value);
}
}   // namespace f4m_140073860

// @f4 0x140073880
// EnchantmentItem::SetDelivery   enchantmentitem.cpp:226
namespace f4m_140073880 {
class EnchantmentItem {
public:
    virtual ~EnchantmentItem();
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual void ReservedSlot40() = 0;
    virtual void ReservedSlot41() = 0;
    virtual void ReservedSlot42() = 0;
    virtual void ReservedSlot43() = 0;
    virtual void ReservedSlot44() = 0;
    virtual void ReservedSlot45() = 0;
    virtual void ReservedSlot46() = 0;
    virtual void ReservedSlot47() = 0;
    virtual void ReservedSlot48() = 0;
    virtual void ReservedSlot49() = 0;
    virtual void ReservedSlot50() = 0;
    virtual void ReservedSlot51() = 0;
    virtual void ReservedSlot52() = 0;
    virtual void ReservedSlot53() = 0;
    virtual void ReservedSlot54() = 0;
    virtual void ReservedSlot55() = 0;
    virtual void ReservedSlot56() = 0;
    virtual void ReservedSlot57() = 0;
    virtual void ReservedSlot58() = 0;
    virtual void ReservedSlot59() = 0;
    virtual void ReservedSlot60() = 0;
    virtual void ReservedSlot61() = 0;
    virtual void ReservedSlot62() = 0;
    virtual void ReservedSlot63() = 0;
    virtual void ReservedSlot64() = 0;
    virtual void ReservedSlot65() = 0;
    virtual void ReservedSlot66() = 0;
    virtual void ReservedSlot67() = 0;
    virtual void ReservedSlot68() = 0;
    virtual void ReservedSlot69() = 0;
    virtual void ReservedSlot70() = 0;
    virtual void ReservedSlot71() = 0;
    virtual void ReservedSlot72() = 0;
    virtual void ReservedSlot73() = 0;
    virtual void ReservedSlot74() = 0;
    virtual void ReservedSlot75() = 0;
    virtual void ReservedSlot76() = 0;
    virtual void ReservedSlot77() = 0;
    virtual void ReservedSlot78() = 0;
    virtual void ReservedSlot79() = 0;
    virtual void ReservedSlot80() = 0;
    virtual void ReservedSlot81() = 0;
    virtual void ReservedSlot82() = 0;
    virtual void ReservedSlot83() = 0;
    virtual void ReservedSlot84() = 0;
    virtual void ReservedSlot85() = 0;
    virtual void ReservedSlot86() = 0;
    virtual void ReservedSlot87() = 0;
    virtual void ReservedSlot88() = 0;
    virtual void ReservedSlot89() = 0;
    virtual void ReservedSlot90() = 0;
    virtual void ReservedSlot91() = 0;
    virtual void ReservedSlot92() = 0;
    virtual void ReservedSlot93() = 0;
    virtual void ReservedSlot94() = 0;
    virtual void ReservedSlot95() = 0;
    virtual void ReservedSlot96() = 0;
    virtual void ReservedSlot97() = 0;
    virtual void ReservedSlot98() = 0;
    virtual void ReservedSlot99() = 0;
    virtual void ReservedSlot100() = 0;
    virtual void ReservedSlot101() = 0;
    virtual void ReservedSlot102() = 0;
    virtual void ReservedSlot103() = 0;
    virtual void ReservedSlot104() = 0;
    virtual void ReservedSlot105() = 0;
    virtual void EnchantmentItem_SetDelivery(int32_t value);
    virtual void ReservedSlot107() = 0;
    virtual bool CanUpdateValue() const = 0;
};
extern void MagicItem_SetDelivery(EnchantmentItem* item, int32_t value);

// src: RTTI for EnchantmentItem, virtual slot 106; updates the stored value when permitted.
void EnchantmentItem::EnchantmentItem_SetDelivery(int32_t value)
{
    if (CanUpdateValue()) {
        *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(this) + 0xe0) = value;
        MagicItem_SetDelivery(this, value);
    }
}
}   // namespace f4m_140073880

// @f4 0x1400738c0
// EnchantmentItem::GetAssociatedSkill   enchantmentitem.cpp:317
namespace f4m_1400738c0 {
extern "C" {
    void* BSTSingletonImplicit_QInstance();
}

void* EnchantmentItem_GetAssociatedSkill()
{
    void* p = BSTSingletonImplicit_QInstance();
    return *(void**)((char*)p + 0xb8);
}
}   // namespace f4m_1400738c0

// @f4 0x1400738e0
// EnchantmentItem::GetChargeTime   enchantmentitem.cpp:237
namespace f4m_1400738e0 {
// MagicItem::Data // src: PDB 1.10.155
struct MagicItemData
{
    int iCostOverride;              // 0x00
    unsigned int iFlags;            // 0x04
};

// EnchantmentItem::Data : MagicItem::Data // src: PDB 1.10.155
struct EnchantmentItemData : MagicItemData
{
    int eCastingType;               // 0x08
    int iChargeOverride;            // 0x0C
    int eDelivery;                  // 0x10
    int eSpellType;                 // 0x14
    float fChargeTime;              // 0x18
    void* pBaseEnchantment;         // 0x20
    void* pWornRestrictions;        // 0x28
};

// The effect flags dword; its top byte holds one flag per bit. // src: reasoned
struct EffectSettingFlags
{
    unsigned char ucLow;                  // 0x00
    unsigned char ucMid;                  // 0x01
    unsigned char ucHigh;                 // 0x02
    unsigned char ucNoChargeTime : 1;     // 0x03: bit 0x01000000 of the flags
    unsigned char : 7;
};

// EffectSetting::EffectSettingData // src: PDB 1.10.155
struct EffectSettingData
{
    EffectSettingFlags flags;               // 0x00
    float fBaseCost;                        // 0x04
    void* pAssociatedForm;                  // 0x08
    void* pAssociatedSkill;                 // 0x10
    void* pResistVariable;                  // 0x18
    __int16 iNumCounterEffects;             // 0x20
    char pad22[6];                          // 0x22
    void* pLight;                           // 0x28
    float fTaperWeight;                     // 0x30
    void* pEffectShader;                    // 0x38
    void* pEnchantEffect;                   // 0x40
    int iMinimumSkill;                      // 0x48
    int iSpellmakingArea;                   // 0x4C
    float fSpellmakingChargeTime;           // 0x50
};

// EffectSetting: TESForm and its components, two filter pointers, then the data // src: PDB 1.10.155
struct EffectSetting
{
    char _pad0[0x70];
    EffectSettingData data;                 // 0x70
};

// EffectItemData // src: PDB 1.10.155
struct EffectItemData
{
    float fMagnitude;               // 0x00
    int iArea;                      // 0x04
    int iDuration;                  // 0x08
};

// EffectItem // src: PDB 1.10.155
struct EffectItem
{
    EffectItemData data;                    // 0x00
    char pad0c[4];                          // 0x0C
    EffectSetting* pEffectSetting;          // 0x10
};

// EnchantmentItem : MagicItem : TESBoundObject, TESFullName, BGSKeywordForm // src: RTTI
struct EnchantmentItem
{
    virtual void pad_0() {}   virtual void pad_1() {}   virtual void pad_2() {}   virtual void pad_3() {}
    virtual void pad_4() {}   virtual void pad_5() {}   virtual void pad_6() {}   virtual void pad_7() {}
    virtual void pad_8() {}   virtual void pad_9() {}   virtual void pad_10() {}  virtual void pad_11() {}
    virtual void pad_12() {}  virtual void pad_13() {}  virtual void pad_14() {}  virtual void pad_15() {}
    virtual void pad_16() {}  virtual void pad_17() {}  virtual void pad_18() {}  virtual void pad_19() {}
    virtual void pad_20() {}  virtual void pad_21() {}  virtual void pad_22() {}  virtual void pad_23() {}
    virtual void pad_24() {}  virtual void pad_25() {}  virtual void pad_26() {}  virtual void pad_27() {}
    virtual void pad_28() {}  virtual void pad_29() {}  virtual void pad_30() {}  virtual void pad_31() {}
    virtual void pad_32() {}  virtual void pad_33() {}  virtual void pad_34() {}  virtual void pad_35() {}
    virtual void pad_36() {}  virtual void pad_37() {}  virtual void pad_38() {}  virtual void pad_39() {}
    virtual void pad_40() {}  virtual void pad_41() {}  virtual void pad_42() {}  virtual void pad_43() {}
    virtual void pad_44() {}  virtual void pad_45() {}  virtual void pad_46() {}  virtual void pad_47() {}
    virtual void pad_48() {}  virtual void pad_49() {}  virtual void pad_50() {}  virtual void pad_51() {}
    virtual void pad_52() {}  virtual void pad_53() {}  virtual void pad_54() {}  virtual void pad_55() {}
    virtual void pad_56() {}  virtual void pad_57() {}  virtual void pad_58() {}  virtual void pad_59() {}
    virtual void pad_60() {}  virtual void pad_61() {}  virtual void pad_62() {}  virtual void pad_63() {}
    virtual void pad_64() {}  virtual void pad_65() {}  virtual void pad_66() {}  virtual void pad_67() {}
    virtual void pad_68() {}  virtual void pad_69() {}  virtual void pad_70() {}  virtual void pad_71() {}
    virtual void pad_72() {}  virtual void pad_73() {}  virtual void pad_74() {}  virtual void pad_75() {}
    virtual bool IsAutoCalc() { return false; }
    virtual void pad_77() {}  virtual void pad_78() {}  virtual void pad_79() {}  virtual void pad_80() {}
    virtual void pad_81() {}  virtual void pad_82() {}  virtual void pad_83() {}  virtual void pad_84() {}
    virtual void pad_85() {}  virtual void pad_86() {}  virtual void pad_87() {}  virtual void pad_88() {}
    virtual void pad_89() {}  virtual void pad_90() {}  virtual void pad_91() {}  virtual void pad_92() {}
    virtual void pad_93() {}  virtual void pad_94() {}  virtual void pad_95() {}  virtual void pad_96() {}
    virtual void pad_97() {}  virtual void pad_98() {}  virtual void pad_99() {}  virtual void pad_100() {}
    virtual void pad_101() {} virtual void pad_102() {}
    virtual int GetSpellType() { return 0; }

    char _pad0[0x90];                             // base classes up to listOfEffects
    BSTArrayHeapAllocator listOfEffects_alloc;    // 0x98
    BSTArrayBase listOfEffects_base;              // 0xA8: element count
    char _pad1[0x24];                             // 0xAC
    EnchantmentItemData data;                     // 0xD0
};

// EnchantmentItem::GetChargeTime // src: PDB 1.10.155
float __fastcall EnchantmentItem_GetChargeTime(EnchantmentItem* a_this)
{
    const int kStaffEnchantment = 12;

    float fMaxChargeTime = 0.0f;

    if (a_this->GetSpellType() == kStaffEnchantment)
    {
        float fChargeTime = a_this->data.fChargeTime;
        if (a_this->IsAutoCalc())
        {
            for (unsigned int i = 0; i < a_this->listOfEffects_base.size; ++i)
            {
                EffectSetting* pEffectSetting =
                    ((EffectItem**)a_this->listOfEffects_alloc.data)[i]->pEffectSetting;
                if (!pEffectSetting->data.flags.ucNoChargeTime
                    && pEffectSetting->data.fSpellmakingChargeTime > fMaxChargeTime)
                {
                    fMaxChargeTime = pEffectSetting->data.fSpellmakingChargeTime;
                }
            }
            return fMaxChargeTime;
        }
        return fChargeTime;
    }
    return fMaxChargeTime;
}
}   // namespace f4m_1400738e0

// @f4 0x140073a60
// EnchantmentItem::GetCharge   enchantmentitem.cpp:118
namespace f4m_140073a60 {
struct Flags_73a60 { char pad[4]; uint8_t flag : 1; uint8_t rest : 7; };
struct S_73a60 { void* vt; char pad[0xd4]; uint32_t f_dc; };
extern "C" void MagicItem_GetCost(void*, uint32_t);
extern "C" float MagicFormulas_GetEnchantmentCharge();
int32_t EnchantmentItem_GetCharge(S_73a60* self)
{
    void** vt = (void**)self->vt;
    void* r = ((void*(*)(void*))vt[0x400/8])(self);
    if (((Flags_73a60*)r)->flag)
        return self->f_dc;
    MagicItem_GetCost(self, 0);
    return (int)MagicFormulas_GetEnchantmentCharge();
}
}   // namespace f4m_140073a60

// @f4 0x140073ab0
// EnchantmentItem::ModEnchantments   enchantmentitem.cpp:265
namespace f4m_140073ab0 {
class TESBoundObject;

// src: modding community (form header layout and form type)
class TESForm {
public:
    virtual ~TESForm();

    enum FormType {
        kEnchantment = 0x18
    };

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class EnchantmentItem;

// src: PC_PDB_2019 (array specialization used for instance enchantments)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator() : entry(nullptr) {}
        explicit iterator(T* element) : entry(element) {}

        T& operator*() const { return *entry; }
        void operator++() { ++entry; }
        bool operator==(iterator right) const { return entry == right.entry; }
        uint32_t IndexFrom(T* first) const { return static_cast<uint32_t>(entry - first); }

    private:
        T* entry;
    };
};

// src: RTTI (refcount base)
struct BSIntrusiveRefCounted {
    uint32_t refCount;
};

// src: PC_PDB_2019 (class and base); enchantment methods named for their effects
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual BSTArray<EnchantmentItem*>* GetEnchantments();
    virtual void ClearEnchantments();
    virtual void CreateEnchantments();
};

namespace BGSMod {
namespace Property {

// src: PC_PDB_2019 (layout); operation names follow their effects on enchantments
class Mod {
public:
    union DATATYPE {
        TESForm* form;
        uint64_t raw;
    };

    enum Operation {
        kSet,
        kRemove,
        kAdd
    };

    DATATYPE Data;
    unsigned int uiTarget : 11;
    unsigned int eOp : 2;
    unsigned int eType : 3;
    short sStep;
};

} // namespace Property
} // namespace BGSMod

// src: PC_PDB_2019 0x1400078e0
enum MEM_CONTEXT {
    kEnchantmentMemoryContext = 87
};

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    void Restore() const { etMemContextS = previousContext; }

private:
    uint32_t previousContext;
};

// src: PC_PDB_2019 0x140073ab0
class EnchantmentItem {
public:
    static void ModEnchantments(TBO_InstanceData& arData, const BGSMod::Property::Mod& arMod,
                                const TESBoundObject* apObj, unsigned char acRank);
};

void EnchantmentItem::ModEnchantments(TBO_InstanceData& arData, const BGSMod::Property::Mod& arMod,
                                      const TESBoundObject*, unsigned char)
{
    using BGSMod::Property::Mod;

    TESForm* form = arMod.Data.form;
    if (!form || form->formType != TESForm::kEnchantment)
        return;

    EnchantmentItem* enchantment = reinterpret_cast<EnchantmentItem*>(form);
    const AutoMemContext memoryContext(kEnchantmentMemoryContext);
    BSTArray<EnchantmentItem*>* enchantments = arData.GetEnchantments();
    if (!enchantments) {
        if (arMod.eOp == Mod::kRemove)
            goto restoreMemoryContext;

        arData.CreateEnchantments();
        enchantments = arData.GetEnchantments();
        if (!enchantments)
            goto restoreMemoryContext;
    }

    typedef BSTArray<EnchantmentItem*>::iterator Iterator;

    switch (static_cast<Mod::Operation>(arMod.eOp)) {
    case Mod::kSet:
        if (enchantments->data)
            enchantments->size = 0;
        // Fall through to append the replacement.
    case Mod::kAdd: {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(enchantments);
        const uint32_t index =
            enchantments->AddUninitialized(allocator, enchantments->capacity, sizeof(EnchantmentItem*));
        if (index != UINT32_MAX) {
            EnchantmentItem** entry = static_cast<EnchantmentItem**>(enchantments->data) + index;
            if (entry)
                new (entry) EnchantmentItem*(enchantment);
        }
        break;
    }
    case Mod::kRemove: {
        Iterator entry;
        if (enchantments->size)
            entry = Iterator(static_cast<EnchantmentItem**>(enchantments->data));

        for (;;) {
            Iterator end;
            if (!enchantments->size)
                end = Iterator();
            else
                end = Iterator(static_cast<EnchantmentItem**>(enchantments->data) + enchantments->size);

            if (entry == end)
                break;

            if (*entry == enchantment) {
                const uint32_t index = entry.IndexFrom(static_cast<EnchantmentItem**>(enchantments->data));
                if (enchantments->size == 1) {
                    if (enchantments->data)
                        enchantments->size = 0;
                } else {
                    enchantments->MoveItems(enchantments->data, index, index + 1, enchantments->size - index - 1, sizeof(EnchantmentItem*));
                    --enchantments->size;
                }
                if (!enchantments->size)
                    entry = Iterator();
                else
                    entry = Iterator(static_cast<EnchantmentItem**>(enchantments->data) + index);
            } else {
                ++entry;
            }
        }
        break;
    }
    }

    if (!enchantments->size)
        arData.ClearEnchantments();

restoreMemoryContext:
    memoryContext.Restore();
}
}   // namespace f4m_140073ab0

// @f4 0x140073ca0
// EnchantmentItem::InitFromChunk   enchantmentitem.cpp:310
namespace f4m_140073ca0 {
void TESFile_GetChunkDataStructStream(void*, void*);

struct SCA0 { char pad[0xd0]; int v; };

void FUN_140073CA0(SCA0* self, void* other)
{
    TESFile_GetChunkDataStructStream(other, &self->v);
}
}   // namespace f4m_140073ca0

// @f4 0x140073cc0
// EnchantmentItem::CopyMagicItemData   enchantmentitem.cpp:97
namespace f4m_140073cc0 {
// Private stand-in (Q5 debt): a tagged record with a scattered field block.
struct TaggedRecord {
    char pad0000[0x1A];
    unsigned char tag;           // 0x1A
    char pad001B[0xB5];
    unsigned int fD0;            // 0xD0
    unsigned int fD4;            // 0xD4
    unsigned int fD8;            // 0xD8
    unsigned int fDC;            // 0xDC
    unsigned int fE0;            // 0xE0
    unsigned int fE4;            // 0xE4
    unsigned int fE8;            // 0xE8
    unsigned int pad0EC;
    unsigned long long fF0;      // 0xF0
    unsigned long long fF8;      // 0xF8
};

// Copies the record block when the tags agree; a missing source is tolerated.
void EnchantmentItem_CopyMagicItemData(TaggedRecord* dst, const TaggedRecord* src)
{
    if (src == NULL) {
        return;
    }
    if (src->tag == dst->tag) {
        dst->fD0 = src->fD0;
        dst->fD4 = src->fD4;
        dst->fE4 = src->fE4;
        dst->fD8 = src->fD8;
        dst->fDC = src->fDC;
        dst->fE0 = src->fE0;
        dst->fE8 = src->fE8;
        dst->fF0 = src->fF0;
        dst->fF8 = src->fF8;
    }
}
}   // namespace f4m_140073cc0

// @f4 0x140073d50
// EnchantmentItem::Data::LoadFrom   enchantmentitem.cpp:324
namespace f4m_140073d50 {
struct EnchantmentData {
    int cost;
    unsigned flags;
    unsigned castType;
    int amount;
    unsigned targetType;
    unsigned enchantType;
    float chargeTime;
    unsigned __int64 baseEnchantment;
    unsigned __int64 wornRestrictions;
};

struct EnchantmentReader {
    const unsigned char* begin;
    const unsigned char* end;
    const unsigned char* cursor;

    template<class T> void Read(T& field) {
        unsigned char* bytes = reinterpret_cast<unsigned char*>(&field);
        for (unsigned i = 0; i < sizeof(T); ++i) {
            bytes[i] = *cursor;
            ++cursor;
        }
    }
};

void EnchantmentItem_Data_LoadFrom(EnchantmentData* data, EnchantmentReader* reader)
{
    int cost = 0;
    unsigned flags = 0;
    unsigned baseEnchantment = 0;
    unsigned wornRestrictions = 0;
    reader->Read(cost);
    reader->Read(flags);
    reader->Read(data->castType);
    reader->Read(data->amount);
    reader->Read(data->targetType);
    reader->Read(data->enchantType);
    reader->Read(data->chargeTime);
    reader->Read(baseEnchantment);
    reader->Read(wornRestrictions);
    data->baseEnchantment = baseEnchantment;
    data->wornRestrictions = wornRestrictions;
    data->cost = cost;
    data->flags = flags;
}
}   // namespace f4m_140073d50

// @f4 0x140073fb0
// <lambda_363ac66cef634068613dc9b10db1430b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140073fb0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_363ac66c_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140073fb0

// @f4 0x140074030
// <lambda_4fc2fb53c51850db1604735d632da36e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140074030 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_4fc2fb53_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140074030

// @f4 0x1400740c0
// <lambda_dee671a62b706ef1a338d289e37f7e91>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1400740c0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_dee671a6_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1400740c0

// @f4 0x1400740e0
// <lambda_dee671a62b706ef1a338d289e37f7e91>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1400740e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_dee671a6(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1400740e0

// @f4 0x140074110
// <lambda_50ad5b6c11597ecd9daca812e6840bb6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140074110 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_50ad5b6c_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140074110

// @f4 0x140074160
// <lambda_50ad5b6c11597ecd9daca812e6840bb6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140074160 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_50ad5b6c(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140074160

// @f4 0x1400742e0
// TESFile::GetChunkDataStructStream<EnchantmentItem::Data>   tesfile.h:638
namespace f4m_1400742e0 {
struct Key_1400742e0
{
    void* ptr;          // 0x00
    uint32_t count;     // 0x08
    void* data;         // 0x10
    uint16_t id;        // 0x18
};

Key_1400742e0* BSStreamer_ScrapAllocator_Allocate(Key_1400742e0* self) throw();
void BSStreamer_ScrapAllocator_Free(Key_1400742e0* self) throw();

struct Owner_1400742e0
{
    char pad00[0x2b0];
    uint16_t id;        // 0x2b0
    uint16_t pad2b2[3];
    uint32_t count;     // 0x2b8

    bool TESFile_GetChunkData(void* ptr, uint32_t count) throw();
    bool TESFile_GetChunkDataStructStream(void* out);
};

void EnchantmentItem_Data_LoadFrom(void* out, Key_1400742e0* key) throw();

bool Owner_1400742e0::TESFile_GetChunkDataStructStream(void* out)
{
    Key_1400742e0 key;
    key.count = count;
    BSStreamer_ScrapAllocator_Allocate(&key);
    key.data = key.ptr;
    key.id = id;
    bool ok = TESFile_GetChunkData(key.ptr, key.count);
    if (ok)
        EnchantmentItem_Data_LoadFrom(out, &key);
    BSStreamer_ScrapAllocator_Free(&key);
    return ok;
}
}   // namespace f4m_1400742e0

// @f4 0x1400743c0
// TESForm::InitItemTT<BGSListForm,TESForm::DefaultFormIDResolver<BGSListForm> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSListForm_DEFINED")
namespace f4m_1400743c0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSListForm_DEFINED
#define F4_FORM_REFERENCE_BGSListForm_DEFINED
class BGSListForm : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<BGSListForm>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSListForm*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1400743c0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSListForm_DEFINED")

// @f4 0x140074440
// TESForm::InitItemTT<EnchantmentItem,TESForm::DefaultFormIDResolver<EnchantmentItem> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_EnchantmentItem_DEFINED")
namespace f4m_140074440 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_EnchantmentItem_DEFINED
#define F4_FORM_REFERENCE_EnchantmentItem_DEFINED
class EnchantmentItem : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_2(FormReference<EnchantmentItem>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<EnchantmentItem*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140074440
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_EnchantmentItem_DEFINED")

// @f4 0x1400744c0
// RemoveAllEqual<EnchantmentItem *,ArrayEqualFunctor<EnchantmentItem *,EnchantmentItem *>,BSTArrayHeapAllocator,EnchantmentItem *>   bstarrayalg.h:428
namespace f4m_1400744c0 {
// addr: 0x1402d7870
// src: public symbol RemoveAllEqual for an array of BGSMaterialSwap pointers, PC_PDB_2019 0x1402d7870

class BGSMaterialSwap;

// BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>
struct MaterialSwapArray_1402d7870 : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct MaterialSwapIterator_1402d7870
{
    BGSMaterialSwap** ptr;
};

struct ArrayEqualFunctor_1402d7870
{
    uint8_t unk00;
};

uint32_t RemoveAllEqual_f(MaterialSwapArray_1402d7870& arArray, BGSMaterialSwap* const& arValue, const ArrayEqualFunctor_1402d7870& arFunctor)
{
    uint32_t uiOldSize = arArray.size;
    MaterialSwapIterator_1402d7870 it;
    it.ptr = 0;
    if (arArray.size)
        it.ptr = (BGSMaterialSwap**)arArray.data;
    while (it.ptr != (arArray.size == 0 ? 0 : (BGSMaterialSwap**)arArray.data + arArray.size)) {
        if (*it.ptr == arValue) {
            uint32_t uiIndex = (uint32_t)(it.ptr - (BGSMaterialSwap**)arArray.data);
            if (arArray.size == 1) {
                if (arArray.data)
                    arArray.size = 0;
            } else {
                uint32_t uiCount = arArray.size - uiIndex - 1;
                arArray.MoveItems(arArray.data, uiIndex, uiIndex + 1, uiCount, sizeof(BGSMaterialSwap*));
                --arArray.size;
            }
            it.ptr = arArray.size == 0 ? 0 : (BGSMaterialSwap**)arArray.data + uiIndex;
        } else {
            ++it.ptr;
        }
    }
    return uiOldSize - arArray.size;
}
}   // namespace f4m_1400744c0

// @f4 0x1400745e0
// ConcreteFormFactory<EnchantmentItem,24>::ConcreteFormFactory<EnchantmentItem,24>   tesform.h:206
namespace f4m_1400745e0 {
class EnchantmentItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<EnchantmentItem, 24>; registers the named form factory.
template <>
ConcreteFormFactory<EnchantmentItem, 24>::ConcreteFormFactory(const char* name) : name(name)
{
    IFormFactory_RegisterFormFactory(24, this);
}
}   // namespace f4m_1400745e0

// @f4 0x140074610
// ConcreteObjectFormFactory<EnchantmentItem,24,16,2>::ConcreteObjectFormFactory<EnchantmentItem,24,16,2>   tesform.h:231
namespace f4m_140074610 {
class EnchantmentItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name) : name(name) { IFormFactory_RegisterFormFactory(static_cast<uint8_t>(Type), this); }
    virtual ~ConcreteFormFactory();
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the EnchantmentItem object factory specialization.
template <>
ConcreteObjectFormFactory<EnchantmentItem, 24, 16, 2>::ConcreteObjectFormFactory(const char* name)
    : ConcreteFormFactory<EnchantmentItem, 24>(name)
{}
}   // namespace f4m_140074610

// @f4 0x1400746b0
// ConcreteFormFactory<EnchantmentItem,24>::~ConcreteFormFactory<EnchantmentItem,24>   tesform.h:207
namespace f4m_1400746b0 {
class EnchantmentItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<EnchantmentItem, 24>; unregisters the form factory.
template <>
ConcreteFormFactory<EnchantmentItem, 24>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(24);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1400746b0

// @f4 0x1400746e0
// ConcreteObjectFormFactory<EnchantmentItem,24,16,2>::~ConcreteObjectFormFactory<EnchantmentItem,24,16,2>
namespace f4m_1400746e0 {
class EnchantmentItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory() {
        IFormFactory_UnregisterFormFactory(static_cast<uint8_t>(Type));
        IFormFactory_dtor(this);
    }
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the EnchantmentItem object factory specialization; destroys its form-factory base.
template <>
ConcreteObjectFormFactory<EnchantmentItem, 24, 16, 2>::~ConcreteObjectFormFactory()
{}
}   // namespace f4m_1400746e0

// @f4 0x1400747b0
// TESForm::DefaultFormIDResolver<BGSListForm>::operator()   tesform.h:1147
namespace f4m_1400747b0 {
class BGSListForm : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and BGSListForm; looks up a form and checks the requested type.
BGSListForm* LookupListForm(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<BGSListForm*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_1400747b0

// @f4 0x1400747e0
// TESForm::DefaultFormIDResolver<EnchantmentItem>::operator()   tesform.h:1147
namespace f4m_1400747e0 {
class EnchantmentItem : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and EnchantmentItem; looks up a form and checks the requested type.
EnchantmentItem* LookupEnchantmentItem(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<EnchantmentItem*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_1400747e0

// @f4 0x140074840
// ConcreteFormFactory<EnchantmentItem,24>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140074840 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class EnchantmentItem;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<EnchantmentItem, 24>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<EnchantmentItem, 24>* object, unsigned int flags)
{
    object->ConcreteFormFactory<EnchantmentItem, 24>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140074840
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1400748b0
// ConcreteObjectFormFactory<EnchantmentItem,24,16,2>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1400748b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class EnchantmentItem;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<EnchantmentItem, 24>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<EnchantmentItem, 24>* object, unsigned int flags)
{
    object->ConcreteFormFactory<EnchantmentItem, 24>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400748b0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140074920
// EnchantmentItem::`scalar deleting destructor'
namespace f4m_140074920 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// EnchantmentItem (src: RTTI)
struct EnchantmentItem {
    const void* const* vtable;
    char unknown08[0x60];
    const void* const* vtableTESFullName;
    char unknown70[0x08];
    const void* const* vtableBGSKeywordForm;
    const void* const* vtableIKeywordFormBase;
};

// src: RTTI vtable ??_7EnchantmentItem@@6B@
extern const void* const DAT_142c4e768[];
// src: RTTI vtable ??_7EnchantmentItem@@6BTESFullName@@@
extern const void* const DAT_142c4eb98[];
// src: RTTI vtable ??_7EnchantmentItem@@6BBGSKeywordForm@@@
extern const void* const DAT_142c4ebe8[];
// src: RTTI vtable ??_7EnchantmentItem@@6BIKeywordFormBase@@@
extern const void* const DAT_142c4ec30[];
void MagicItem_RemoveAllEffects(void* object);
void MagicItem_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the EnchantmentItem vtable)
EnchantmentItem* EnchantmentItem_ScalarDeletingDestructor(EnchantmentItem* object, uint32_t flags)
{
    object->vtable = DAT_142c4e768;
    object->vtableTESFullName = DAT_142c4eb98;
    object->vtableBGSKeywordForm = DAT_142c4ebe8;
    object->vtableIKeywordFormBase = DAT_142c4ec30;
    MagicItem_RemoveAllEffects(object);
    MagicItem_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140074920

// @f4 0x1400749b0
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1400749b0 {
struct EnchantmentItem;  // EnchantmentItem

// BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>
struct EnchantmentItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add(EnchantmentItem* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t EnchantmentItemPtrArray::BSTArray_Add(EnchantmentItem* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(EnchantmentItem*));
    if (index != (uint32_t)-1) {
        new (&static_cast<EnchantmentItem**>(data)[index]) EnchantmentItem*(item);
    }
    return index;
}
}   // namespace f4m_1400749b0

// @f4 0x140074a10
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140074a10 {
struct EnchantmentItem;  // EnchantmentItem

// BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>
struct EnchantmentItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EnchantmentItemPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(EnchantmentItem*));
}
}   // namespace f4m_140074a10

// @f4 0x140074a50
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140074a50 {
struct EnchantmentItem;  // EnchantmentItem

// BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>
struct EnchantmentItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void EnchantmentItemPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140074a50

// @f4 0x140074a80
// ConcreteFormFactory<EnchantmentItem,24>::Create   tesform.h:210
namespace f4m_140074a80 {
class MemoryManager;
class EnchantmentItem;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern EnchantmentItem* EnchantmentItem_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<EnchantmentItem, static_cast<ENUM_FORM_ID>(24)> {
public:
    virtual EnchantmentItem* ConcreteFormFactory_Create();
};

// src: RTTI identifies the form factory specialization.
EnchantmentItem* ConcreteFormFactory<EnchantmentItem, static_cast<ENUM_FORM_ID>(24)>::ConcreteFormFactory_Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x100;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return EnchantmentItem_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140074a80

// @f4 0x140074ae0
// EnchantmentItem::GetCastingType   enchantmentitem.h:106
namespace f4m_140074ae0 {
class EnchantmentItem {
public:
    virtual ~EnchantmentItem();
    uint32_t EnchantmentItem_GetCastingType() const;
    uint32_t EnchantmentItem_GetDelivery() const;
    const void* GetEmbeddedData() const;
};

// src: RTTI for EnchantmentItem; reads the corresponding stored parameter.
uint32_t EnchantmentItem::EnchantmentItem_GetCastingType() const
{
    return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0xd8);
}
}   // namespace f4m_140074ae0

// @f4 0x140074af0
// EnchantmentItem::GetChunkID   enchantmentitem.h:159
namespace f4m_140074af0 {
class EnchantmentItem;

unsigned int EnchantmentItem_GetChunkID(const EnchantmentItem*)
{
    return 0x54494e45u;
}
}   // namespace f4m_140074af0

// @f4 0x140074b00
// EnchantmentItem::GetData   enchantmentitem.h:163
namespace f4m_140074b00 {
class EnchantmentItem {
public:
    virtual ~EnchantmentItem();
    void* GetEmbeddedData();
};

// src: RTTI for EnchantmentItem; reasoned accessor name for its embedded data.
void* EnchantmentItem::GetEmbeddedData()
{
    return reinterpret_cast<uint8_t*>(this) + 0xd0;
}
}   // namespace f4m_140074b00

// @f4 0x140074b10
// EnchantmentItem::GetData   enchantmentitem.h:164
namespace f4m_140074b10 {
class EnchantmentItem {
public:
    virtual ~EnchantmentItem();
    uint32_t EnchantmentItem_GetCastingType() const;
    uint32_t EnchantmentItem_GetDelivery() const;
    const void* GetEmbeddedData() const;
};

// src: RTTI for EnchantmentItem; reasoned const accessor for its embedded data.
const void* EnchantmentItem::GetEmbeddedData() const
{
    return reinterpret_cast<const uint8_t*>(this) + 0xd0;
}
}   // namespace f4m_140074b10

// @f4 0x140074b20
// EnchantmentItem::GetDataSize   enchantmentitem.h:168
namespace f4m_140074b20 {
class EnchantmentItem;

unsigned int EnchantmentItem_GetDataSize(const EnchantmentItem*)
{
    return 0x30u;
}
}   // namespace f4m_140074b20

// @f4 0x140074b30
// EnchantmentItem::GetDelivery   enchantmentitem.h:115
namespace f4m_140074b30 {
class EnchantmentItem {
public:
    virtual ~EnchantmentItem();
    uint32_t EnchantmentItem_GetCastingType() const;
    uint32_t EnchantmentItem_GetDelivery() const;
    const void* GetEmbeddedData() const;
};

// src: RTTI for EnchantmentItem; reads the corresponding stored parameter.
uint32_t EnchantmentItem::EnchantmentItem_GetDelivery() const
{
    return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0xe0);
}
}   // namespace f4m_140074b30

// @f4 0x140074b40
// BGSMod::Property::Mod::GetForm   bgsmod_property.h:239
namespace f4m_140074b40 {
struct LeadingPointer
{
    void* pointer;    // 0x00
};

// Returns the pointer held in the object's first field.
void* Property_Mod_GetForm(LeadingPointer* object)
{
    return object->pointer;
}
}   // namespace f4m_140074b40

// @f4 0x140074b50
// ConcreteFormFactory<EnchantmentItem,24>::GetFormID   tesform.h:219
namespace f4m_140074b50 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: EnchantmentItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetEnchantmentItemFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x18);
}
}   // namespace f4m_140074b50

// @f4 0x140074b60
// ConcreteFormFactory<EnchantmentItem,24>::GetFormName   tesform.h:215
namespace f4m_140074b60 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *ConcreteFormFactory_GetFormName();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::ConcreteFormFactory_GetFormName()
{
    return form;
}
}   // namespace f4m_140074b60

// @f4 0x140074b70
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::GetIndex   bstarray.inl:865
namespace f4m_140074b70 {
struct PointerIterator {
    void** position;
};

// src: reasoned name; counts pointer elements between two iterators.
int64_t DistanceBetweenPointerIterators(const PointerIterator* first, const PointerIterator* last)
{
    return last->position - first->position;
}
}   // namespace f4m_140074b70

// @f4 0x140074b80
// ConcreteObjectFormFactory<EnchantmentItem,24,16,2>::GetObjectCategory   tesform.h:235
namespace f4m_140074b80 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: EnchantmentItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetEnchantmentItemFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x2);
}
}   // namespace f4m_140074b80

// @f4 0x140074b90
// ConcreteObjectFormFactory<EnchantmentItem,24,16,2>::GetObjectName   tesform.h:233
namespace f4m_140074b90 {
struct HolderE
{
    void* unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(HolderE* self)
{
    return self->unk08;
}
}   // namespace f4m_140074b90

// @f4 0x140074ba0
// ConcreteObjectFormFactory<EnchantmentItem,24,16,2>::GetObjectType   tesform.h:234
namespace f4m_140074ba0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: EnchantmentItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetEnchantmentItemFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x10);
}
}   // namespace f4m_140074ba0

// @f4 0x140074bb0
// EnchantmentItem::GetSpellType   enchantmentitem.h:102
namespace f4m_140074bb0 {
class EnchantmentItem
{
public:
    enum class SpellType : int32_t;
    SpellType EnchantmentItem_GetSpellType() const;

private:
    struct Data
    {
        int32_t costOverride;
        uint32_t flags;
        int32_t castingType;
        int32_t chargeOverride;
        int32_t delivery;
        SpellType spellType;
    };
};

EnchantmentItem::SpellType EnchantmentItem::EnchantmentItem_GetSpellType() const
{
    const uint8_t* record = reinterpret_cast<const uint8_t*>(this);
    const Data* data = reinterpret_cast<const Data*>(record + 0xD0);
    return data->spellType;
}
}   // namespace f4m_140074bb0

// @f4 0x140074bc0
// EnchantmentItem::Data::Initialize   enchantmentitem.h:202
namespace f4m_140074bc0 {
struct C {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    int f14;
    int f18;
    __int64 f20;
    __int64 f28;
};

void EnchantmentItem_Data_Initialize(C* self) {
    self->f0 = -1;
    self->fc = -1;
    self->f14 = 6;
    self->f8 = 3;
    self->f10 = 5;
    self->f4 = 0;
    self->f18 = 0;
    self->f20 = 0;
    self->f28 = 0;
}
}   // namespace f4m_140074bc0

// @f4 0x140074c00
// EffectSetting::IsAssociatedFormUsed   effectsetting.h:666
namespace f4m_140074c00 {
class EffectSetting;
extern uint32_t EffectArchetypes_GetAssociatedFormType(uint32_t archetype);

// src: reasoned name; tests whether the effect archetype has a classified category.
bool HasArchetypeCategory(const EffectSetting* setting)
{
    uint32_t archetype = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0xd0);
    return EffectArchetypes_GetAssociatedFormType(archetype) != 0;
}
}   // namespace f4m_140074c00

// @f4 0x140074c30
// MagicItem::IsMedicine   magicitem.h:325
namespace f4m_140074c30 {
// Always false (a trivial override).
bool MagicItem_IsMedicine()
{
    return false;
}
}   // namespace f4m_140074c30

// @f4 0x140074c40
// MagicItem::IsPoison   magicitem.h:315
namespace f4m_140074c40 {
// MagicItem_IsPoison: 24 bytes.
// Read it with `python3 f4check.py --disasm 0x140074c40` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

// The object is an EnchantmentItem (src: RTTI); only its vtable pointer is modelled,
// the shared headers do not define the class yet.
struct EnchantmentItem;

struct EnchantmentItemVTable
{
    int (*entries[104])(EnchantmentItem*);
};

struct EnchantmentItem
{
    EnchantmentItemVTable* vtable;
};

bool MagicItem_IsPoison(EnchantmentItem* item)
{
    return item->vtable->entries[103](item) == 5;
}
}   // namespace f4m_140074c40

// @f4 0x140074c60
// EnchantmentItem::IsValidEnchantmentForWeapon   enchantmentitem.h:74
namespace f4m_140074c60 {
class MagicItem {
public:
    virtual ~MagicItem();
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual void ReservedSlot40() = 0;
    virtual void ReservedSlot41() = 0;
    virtual void ReservedSlot42() = 0;
    virtual void ReservedSlot43() = 0;
    virtual void ReservedSlot44() = 0;
    virtual void ReservedSlot45() = 0;
    virtual void ReservedSlot46() = 0;
    virtual void ReservedSlot47() = 0;
    virtual void ReservedSlot48() = 0;
    virtual void ReservedSlot49() = 0;
    virtual void ReservedSlot50() = 0;
    virtual void ReservedSlot51() = 0;
    virtual void ReservedSlot52() = 0;
    virtual void ReservedSlot53() = 0;
    virtual void ReservedSlot54() = 0;
    virtual void ReservedSlot55() = 0;
    virtual void ReservedSlot56() = 0;
    virtual void ReservedSlot57() = 0;
    virtual void ReservedSlot58() = 0;
    virtual void ReservedSlot59() = 0;
    virtual void ReservedSlot60() = 0;
    virtual void ReservedSlot61() = 0;
    virtual void ReservedSlot62() = 0;
    virtual void ReservedSlot63() = 0;
    virtual void ReservedSlot64() = 0;
    virtual void ReservedSlot65() = 0;
    virtual void ReservedSlot66() = 0;
    virtual void ReservedSlot67() = 0;
    virtual void ReservedSlot68() = 0;
    virtual void ReservedSlot69() = 0;
    virtual void ReservedSlot70() = 0;
    virtual void ReservedSlot71() = 0;
    virtual void ReservedSlot72() = 0;
    virtual void ReservedSlot73() = 0;
    virtual void ReservedSlot74() = 0;
    virtual void ReservedSlot75() = 0;
    virtual void ReservedSlot76() = 0;
    virtual void ReservedSlot77() = 0;
    virtual void ReservedSlot78() = 0;
    virtual void ReservedSlot79() = 0;
    virtual void ReservedSlot80() = 0;
    virtual void ReservedSlot81() = 0;
    virtual void ReservedSlot82() = 0;
    virtual void ReservedSlot83() = 0;
    virtual void ReservedSlot84() = 0;
    virtual void ReservedSlot85() = 0;
    virtual void ReservedSlot86() = 0;
    virtual void ReservedSlot87() = 0;
    virtual void ReservedSlot88() = 0;
    virtual void ReservedSlot89() = 0;
    virtual void ReservedSlot90() = 0;
    virtual void ReservedSlot91() = 0;
    virtual void ReservedSlot92() = 0;
    virtual void ReservedSlot93() = 0;
    virtual void ReservedSlot94() = 0;
    virtual void ReservedSlot95() = 0;
    virtual void ReservedSlot96() = 0;
    virtual void ReservedSlot97() = 0;
    virtual void ReservedSlot98() = 0;
    virtual void ReservedSlot99() = 0;
    virtual void ReservedSlot100() = 0;
    virtual void ReservedSlot101() = 0;
    virtual void ReservedSlot102() = 0;
    virtual uint32_t GetSpellType() const = 0;
    virtual void ReservedSlot104() = 0;
    virtual uint32_t GetPrimaryMode() const = 0;
    virtual void ReservedSlot106() = 0;
    virtual uint32_t GetSecondaryMode() const = 0;
};

// src: reasoned name; requires both virtual mode queries to have the requested value.
bool HasUnitMagicItemModes(const MagicItem* item)
{
    if (item->GetPrimaryMode() == 1 && item->GetSecondaryMode() == 1)
        return true;
    return false;
}
}   // namespace f4m_140074c60

// @f4 0x140074ca0
// EnchantmentItem::IsValidEnchantmentForWorn   enchantmentitem.h:76
namespace f4m_140074ca0 {
class MagicItem {
public:
    virtual ~MagicItem();
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual void ReservedSlot40() = 0;
    virtual void ReservedSlot41() = 0;
    virtual void ReservedSlot42() = 0;
    virtual void ReservedSlot43() = 0;
    virtual void ReservedSlot44() = 0;
    virtual void ReservedSlot45() = 0;
    virtual void ReservedSlot46() = 0;
    virtual void ReservedSlot47() = 0;
    virtual void ReservedSlot48() = 0;
    virtual void ReservedSlot49() = 0;
    virtual void ReservedSlot50() = 0;
    virtual void ReservedSlot51() = 0;
    virtual void ReservedSlot52() = 0;
    virtual void ReservedSlot53() = 0;
    virtual void ReservedSlot54() = 0;
    virtual void ReservedSlot55() = 0;
    virtual void ReservedSlot56() = 0;
    virtual void ReservedSlot57() = 0;
    virtual void ReservedSlot58() = 0;
    virtual void ReservedSlot59() = 0;
    virtual void ReservedSlot60() = 0;
    virtual void ReservedSlot61() = 0;
    virtual void ReservedSlot62() = 0;
    virtual void ReservedSlot63() = 0;
    virtual void ReservedSlot64() = 0;
    virtual void ReservedSlot65() = 0;
    virtual void ReservedSlot66() = 0;
    virtual void ReservedSlot67() = 0;
    virtual void ReservedSlot68() = 0;
    virtual void ReservedSlot69() = 0;
    virtual void ReservedSlot70() = 0;
    virtual void ReservedSlot71() = 0;
    virtual void ReservedSlot72() = 0;
    virtual void ReservedSlot73() = 0;
    virtual void ReservedSlot74() = 0;
    virtual void ReservedSlot75() = 0;
    virtual void ReservedSlot76() = 0;
    virtual void ReservedSlot77() = 0;
    virtual void ReservedSlot78() = 0;
    virtual void ReservedSlot79() = 0;
    virtual void ReservedSlot80() = 0;
    virtual void ReservedSlot81() = 0;
    virtual void ReservedSlot82() = 0;
    virtual void ReservedSlot83() = 0;
    virtual void ReservedSlot84() = 0;
    virtual void ReservedSlot85() = 0;
    virtual void ReservedSlot86() = 0;
    virtual void ReservedSlot87() = 0;
    virtual void ReservedSlot88() = 0;
    virtual void ReservedSlot89() = 0;
    virtual void ReservedSlot90() = 0;
    virtual void ReservedSlot91() = 0;
    virtual void ReservedSlot92() = 0;
    virtual void ReservedSlot93() = 0;
    virtual void ReservedSlot94() = 0;
    virtual void ReservedSlot95() = 0;
    virtual void ReservedSlot96() = 0;
    virtual void ReservedSlot97() = 0;
    virtual void ReservedSlot98() = 0;
    virtual void ReservedSlot99() = 0;
    virtual void ReservedSlot100() = 0;
    virtual void ReservedSlot101() = 0;
    virtual void ReservedSlot102() = 0;
    virtual uint32_t GetSpellType() const = 0;
    virtual void ReservedSlot104() = 0;
    virtual uint32_t GetPrimaryMode() const = 0;
    virtual void ReservedSlot106() = 0;
    virtual uint32_t GetSecondaryMode() const = 0;
};

// src: reasoned name; requires both virtual mode queries to have the requested value.
bool HasZeroMagicItemModes(const MagicItem* item)
{
    if (item->GetPrimaryMode() == 0 && item->GetSecondaryMode() == 0)
        return true;
    return false;
}
}   // namespace f4m_140074ca0

// @f4 0x140074ce0
// MagicItem::LoadMagicItemChunk   magicitem.h:452
namespace f4m_140074ce0 {
// Does nothing (an empty override or callback).
void MagicItem_LoadMagicItemChunk()
{
}
}   // namespace f4m_140074ce0

// @f4 0x140074cf0
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140074cf0 {
struct EnchantmentItem;  // EnchantmentItem

// BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>
struct EnchantmentItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void EnchantmentItemPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(EnchantmentItem*));
}
}   // namespace f4m_140074cf0

// @f4 0x140074d90
// ActorValue::QENCHANTING   actorvalue.h:214
namespace f4m_140074d90 {
extern "C" void* BSTSingletonImplicit_QInstance();
void* ActorValue_QENCHANTING() { void* p = BSTSingletonImplicit_QInstance(); return *(void**)((char*)p + 0xb8); }
}   // namespace f4m_140074d90

// @f4 0x140074e10
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140074e10 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140074e10

// @f4 0x140074e70
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_140074e70 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator Erase(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::Erase(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_140074e70

// @f4 0x1429a4170
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429a4180 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429a4180

// @f4 0x1429a4180
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429a4190 {
void destroy_MaxKeyValue_2();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_2()
{
    return atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429a4190

// @f4 0x1429a4190
// `anonymous namespace'::`dynamic initializer for 'sEnchantmentFactory''   enchantmentitem.cpp:37
namespace f4m_1429a41a0 {
extern void* sEnchantmentFactory_f;
extern void* DAT_142c4eca8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sEnchantmentFactory();
int atexit_f(void (*apFunc)());

void init_sEnchantmentFactory()
{
	IFormFactory_RegisterFormFactory(0x18, &sEnchantmentFactory_f);
	sEnchantmentFactory_f = DAT_142c4eca8;
	atexit_f(destroy_sEnchantmentFactory);
}
}   // namespace f4m_1429a41a0

// @f4 0x142b53100
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b53110 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b53110

// @f4 0x142b53110
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b53120 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b53120
