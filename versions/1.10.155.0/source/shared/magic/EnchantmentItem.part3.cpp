#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "Setting.h"
#include <new>
#include "TESForm.h"
#include <intrin.h>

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
