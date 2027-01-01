#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x14007d540
// SpellItem::InitializeData   spellitem.cpp:68
namespace f4m_14007d540 {
extern "C" void MagicItem_InitializeData(void*);
extern void* DAT_1458d0580;

struct S {
    char pad[0xd0];
    void** comp_vtbl;
    char pad2[0x38];
};

void* SpellItem_InitializeData(S* self)
{
    *(uint32_t*)((char*)self + 0x108) = 0xffffffff;
    *(uint32_t*)((char*)self + 0x118) = 3;
    *(uint64_t*)((char*)self + 0x11c) = 5;
    *(uint64_t*)((char*)self + 0x10c) = 0;
    *(uint32_t*)((char*)self + 0x114) = 0;
    *(uint32_t*)((char*)self + 0x124) = 0;
    *(uint64_t*)((char*)self + 0x128) = 0;
    MagicItem_InitializeData(self);
    void** vt = self->comp_vtbl;
    return ((void* (*)(void*, void*))vt[8])((char*)self + 0xd0, DAT_1458d0580);
}
}   // namespace f4m_14007d540

// @f4 0x14007d5c0
// SpellItem::InitItemImpl   spellitem.cpp:86
namespace f4m_14007d5c0 {
class MagicItem;
class SpellItem;
class TESFile;
class TESForm;
class MagicItem {
public:
    virtual void InitItemImpl();
};
class SpellItem {
public:
    virtual void InitItemImpl();
};
class TESForm {
public:
    static TESForm * GetFormByNumericID(unsigned int);
    TESFile * GetFile(int);
    static void AddCompileIndex(unsigned int &, TESFile *);
};

extern uint8_t DAT_1436cb140;
extern uint8_t DAT_1436cfbb0;
extern uint64_t DAT_1458d0580;

uint64_t RTDynamicCast(uint8_t *, uint64_t, uint8_t * *, uint8_t * *, uint32_t);
inline bool bit_3(uint32_t f) { return (f >> 3) & 1; }

// src: PC_PDB_2019 0x14007d5c0
void SpellItem::InitItemImpl()
{
    uint8_t *self = (uint8_t *)this;
    int64_t v1;
    uint8_t *v2;
    uint8_t *v3;
    uint64_t v4;
    uint32_t home_8;

    if (!bit_3(*(uint32_t *)(self + 0x10))) {
        ((MagicItem *)((uint8_t *)self))->MagicItem::InitItemImpl();
        v1 = (*(int64_t (**)(uint8_t *, uint32_t))(*(int64_t *)(self + 0xd0) + 0x38))(self + 0xd0,0);
        if (v1 == 0) {
            (*(void (**)(uint8_t *, uint64_t))(*(int64_t *)(self + 0xd0) + 0x40))(self + 0xd0,DAT_1458d0580);
        }
        v4 = *(uint64_t *)(self + 0x128);
        home_8 = (uint32_t)v4;
        if (home_8 != 0) {
            v2 = ((uint8_t *)(((TESForm *)((uint8_t *)self))->GetFile(-1)));
            TESForm::AddCompileIndex(*(unsigned int *)(&home_8), (TESFile *)(v2));
            v3 = ((uint8_t *)(TESForm::GetFormByNumericID(home_8)));
            v4 = RTDynamicCast(v3,0,(uint8_t **)(&DAT_1436cb140), (uint8_t **)(&DAT_1436cfbb0),0);
        }
        *(uint64_t *)(self + 0x128) = v4;
    }
    return;
}
}   // namespace f4m_14007d5c0

// @f4 0x14007d680
// SpellItem::GetMenuDisplayObject   spellitem.cpp:141
namespace f4m_14007d680 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* SpellItem_GetMenuDisplayObject(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14007d680

// @f4 0x14007d690
// SpellItem::IgnoreResistance   spellitem.cpp:238
namespace f4m_14007d690 {
struct I {
    virtual void* f0();
    virtual void* f1();
    virtual void* f2();
    virtual void* f3();
    virtual void* f4();
    virtual void* f5();
    virtual void* f6();
    virtual void* f7();
    virtual void* f8();
    virtual void* f9();
    virtual void* f10();
    virtual void* f11();
    virtual void* f12();
    virtual void* f13();
    virtual void* f14();
    virtual void* f15();
    virtual void* f16();
    virtual void* f17();
    virtual void* f18();
    virtual void* f19();
    virtual void* f20();
    virtual void* f21();
    virtual void* f22();
    virtual void* f23();
    virtual void* f24();
    virtual void* f25();
    virtual void* f26();
    virtual void* f27();
    virtual void* f28();
    virtual void* f29();
    virtual void* f30();
    virtual void* f31();
    virtual void* f32();
    virtual void* f33();
    virtual void* f34();
    virtual void* f35();
    virtual void* f36();
    virtual void* f37();
    virtual void* f38();
    virtual void* f39();
    virtual void* f40();
    virtual void* f41();
    virtual void* f42();
    virtual void* f43();
    virtual void* f44();
    virtual void* f45();
    virtual void* f46();
    virtual void* f47();
    virtual void* f48();
    virtual void* f49();
    virtual void* f50();
    virtual void* f51();
    virtual void* f52();
    virtual void* f53();
    virtual void* f54();
    virtual void* f55();
    virtual void* f56();
    virtual void* f57();
    virtual void* f58();
    virtual void* f59();
    virtual void* f60();
    virtual void* f61();
    virtual void* f62();
    virtual void* f63();
    virtual void* f64();
    virtual void* f65();
    virtual void* f66();
    virtual void* f67();
    virtual void* f68();
    virtual void* f69();
    virtual void* f70();
    virtual void* f71();
    virtual void* f72();
    virtual void* f73();
    virtual void* f74();
    virtual void* f75();
    virtual void* f76();
    virtual void* f77();
    virtual void* f78();
    virtual void* f79();
    virtual void* f80();
    virtual void* f81();
    virtual void* f82();
    virtual void* f83();
    virtual void* f84();
    virtual void* f85();
    virtual void* f86();
    virtual void* f87();
    virtual void* f88();
    virtual void* f89();
    virtual void* f90();
    virtual void* f91();
    virtual void* f92();
    virtual void* f93();
    virtual void* f94();
    virtual void* f95();
    virtual void* f96();
    virtual void* f97();
    virtual void* f98();
    virtual void* f99();
    virtual void* f100();
    virtual void* f101();
    virtual void* f102();
    virtual void* f103();
    virtual void* f104();
    virtual void* f105();
    virtual void* f106();
    virtual void* f107();
    virtual void* f108();
    virtual void* f109();
    virtual void* f110();
    virtual void* f111();
    virtual void* f112();
    virtual void* f113();
    virtual void* f114();
    virtual void* f115();
    virtual void* f116();
    virtual void* f117();
    virtual void* f118();
    virtual void* f119();
    virtual void* f120();
    virtual void* f121();
    virtual void* f122();
    virtual void* f123();
    virtual void* f124();
    virtual void* f125();
    virtual void* f126();
    virtual void* f127();
    virtual void* f128();
};

uint32_t SpellItem_IgnoreResistance(I* self)
{
    void* p = self->f128();
    uint32_t bits = *(uint32_t*)((char*)p + 4);
    return (bits >> 20) & 1;
}
}   // namespace f4m_14007d690

// @f4 0x14007d6c0
// SpellItem::IgnoreLOS   spellitem.cpp:245
namespace f4m_14007d6c0 {
struct I {
    virtual void* f0();
    virtual void* f1();
    virtual void* f2();
    virtual void* f3();
    virtual void* f4();
    virtual void* f5();
    virtual void* f6();
    virtual void* f7();
    virtual void* f8();
    virtual void* f9();
    virtual void* f10();
    virtual void* f11();
    virtual void* f12();
    virtual void* f13();
    virtual void* f14();
    virtual void* f15();
    virtual void* f16();
    virtual void* f17();
    virtual void* f18();
    virtual void* f19();
    virtual void* f20();
    virtual void* f21();
    virtual void* f22();
    virtual void* f23();
    virtual void* f24();
    virtual void* f25();
    virtual void* f26();
    virtual void* f27();
    virtual void* f28();
    virtual void* f29();
    virtual void* f30();
    virtual void* f31();
    virtual void* f32();
    virtual void* f33();
    virtual void* f34();
    virtual void* f35();
    virtual void* f36();
    virtual void* f37();
    virtual void* f38();
    virtual void* f39();
    virtual void* f40();
    virtual void* f41();
    virtual void* f42();
    virtual void* f43();
    virtual void* f44();
    virtual void* f45();
    virtual void* f46();
    virtual void* f47();
    virtual void* f48();
    virtual void* f49();
    virtual void* f50();
    virtual void* f51();
    virtual void* f52();
    virtual void* f53();
    virtual void* f54();
    virtual void* f55();
    virtual void* f56();
    virtual void* f57();
    virtual void* f58();
    virtual void* f59();
    virtual void* f60();
    virtual void* f61();
    virtual void* f62();
    virtual void* f63();
    virtual void* f64();
    virtual void* f65();
    virtual void* f66();
    virtual void* f67();
    virtual void* f68();
    virtual void* f69();
    virtual void* f70();
    virtual void* f71();
    virtual void* f72();
    virtual void* f73();
    virtual void* f74();
    virtual void* f75();
    virtual void* f76();
    virtual void* f77();
    virtual void* f78();
    virtual void* f79();
    virtual void* f80();
    virtual void* f81();
    virtual void* f82();
    virtual void* f83();
    virtual void* f84();
    virtual void* f85();
    virtual void* f86();
    virtual void* f87();
    virtual void* f88();
    virtual void* f89();
    virtual void* f90();
    virtual void* f91();
    virtual void* f92();
    virtual void* f93();
    virtual void* f94();
    virtual void* f95();
    virtual void* f96();
    virtual void* f97();
    virtual void* f98();
    virtual void* f99();
    virtual void* f100();
    virtual void* f101();
    virtual void* f102();
    virtual void* f103();
    virtual void* f104();
    virtual void* f105();
    virtual void* f106();
    virtual void* f107();
    virtual void* f108();
    virtual void* f109();
    virtual void* f110();
    virtual void* f111();
    virtual void* f112();
    virtual void* f113();
    virtual void* f114();
    virtual void* f115();
    virtual void* f116();
    virtual void* f117();
    virtual void* f118();
    virtual void* f119();
    virtual void* f120();
    virtual void* f121();
    virtual void* f122();
    virtual void* f123();
    virtual void* f124();
    virtual void* f125();
    virtual void* f126();
    virtual void* f127();
    virtual void* f128();
};

uint32_t SpellItem_IgnoreLOS(I* self)
{
    void* p = self->f128();
    uint32_t bits = *(uint32_t*)((char*)p + 4);
    return (bits >> 19) & 1;
}
}   // namespace f4m_14007d6c0

// @f4 0x14007d6f0
// SpellItem::GetNoAbsorb   spellitem.cpp:253
namespace f4m_14007d6f0 {
struct I {
    virtual void* f0();
    virtual void* f1();
    virtual void* f2();
    virtual void* f3();
    virtual void* f4();
    virtual void* f5();
    virtual void* f6();
    virtual void* f7();
    virtual void* f8();
    virtual void* f9();
    virtual void* f10();
    virtual void* f11();
    virtual void* f12();
    virtual void* f13();
    virtual void* f14();
    virtual void* f15();
    virtual void* f16();
    virtual void* f17();
    virtual void* f18();
    virtual void* f19();
    virtual void* f20();
    virtual void* f21();
    virtual void* f22();
    virtual void* f23();
    virtual void* f24();
    virtual void* f25();
    virtual void* f26();
    virtual void* f27();
    virtual void* f28();
    virtual void* f29();
    virtual void* f30();
    virtual void* f31();
    virtual void* f32();
    virtual void* f33();
    virtual void* f34();
    virtual void* f35();
    virtual void* f36();
    virtual void* f37();
    virtual void* f38();
    virtual void* f39();
    virtual void* f40();
    virtual void* f41();
    virtual void* f42();
    virtual void* f43();
    virtual void* f44();
    virtual void* f45();
    virtual void* f46();
    virtual void* f47();
    virtual void* f48();
    virtual void* f49();
    virtual void* f50();
    virtual void* f51();
    virtual void* f52();
    virtual void* f53();
    virtual void* f54();
    virtual void* f55();
    virtual void* f56();
    virtual void* f57();
    virtual void* f58();
    virtual void* f59();
    virtual void* f60();
    virtual void* f61();
    virtual void* f62();
    virtual void* f63();
    virtual void* f64();
    virtual void* f65();
    virtual void* f66();
    virtual void* f67();
    virtual void* f68();
    virtual void* f69();
    virtual void* f70();
    virtual void* f71();
    virtual void* f72();
    virtual void* f73();
    virtual void* f74();
    virtual void* f75();
    virtual void* f76();
    virtual void* f77();
    virtual void* f78();
    virtual void* f79();
    virtual void* f80();
    virtual void* f81();
    virtual void* f82();
    virtual void* f83();
    virtual void* f84();
    virtual void* f85();
    virtual void* f86();
    virtual void* f87();
    virtual void* f88();
    virtual void* f89();
    virtual void* f90();
    virtual void* f91();
    virtual void* f92();
    virtual void* f93();
    virtual void* f94();
    virtual void* f95();
    virtual void* f96();
    virtual void* f97();
    virtual void* f98();
    virtual void* f99();
    virtual void* f100();
    virtual void* f101();
    virtual void* f102();
    virtual void* f103();
    virtual void* f104();
    virtual void* f105();
    virtual void* f106();
    virtual void* f107();
    virtual void* f108();
    virtual void* f109();
    virtual void* f110();
    virtual void* f111();
    virtual void* f112();
    virtual void* f113();
    virtual void* f114();
    virtual void* f115();
    virtual void* f116();
    virtual void* f117();
    virtual void* f118();
    virtual void* f119();
    virtual void* f120();
    virtual void* f121();
    virtual void* f122();
    virtual void* f123();
    virtual void* f124();
    virtual void* f125();
    virtual void* f126();
    virtual void* f127();
    virtual void* f128();
};

uint32_t SpellItem_GetNoAbsorb(I* self)
{
    void* p = self->f128();
    uint32_t bits = *(uint32_t*)((char*)p + 4);
    return (bits >> 21) & 1;
}
}   // namespace f4m_14007d6f0

// @f4 0x14007d720
// SpellItem::GetNoDualCastModifications   spellitem.cpp:260
namespace f4m_14007d720 {
struct I {
    virtual void* f0();
    virtual void* f1();
    virtual void* f2();
    virtual void* f3();
    virtual void* f4();
    virtual void* f5();
    virtual void* f6();
    virtual void* f7();
    virtual void* f8();
    virtual void* f9();
    virtual void* f10();
    virtual void* f11();
    virtual void* f12();
    virtual void* f13();
    virtual void* f14();
    virtual void* f15();
    virtual void* f16();
    virtual void* f17();
    virtual void* f18();
    virtual void* f19();
    virtual void* f20();
    virtual void* f21();
    virtual void* f22();
    virtual void* f23();
    virtual void* f24();
    virtual void* f25();
    virtual void* f26();
    virtual void* f27();
    virtual void* f28();
    virtual void* f29();
    virtual void* f30();
    virtual void* f31();
    virtual void* f32();
    virtual void* f33();
    virtual void* f34();
    virtual void* f35();
    virtual void* f36();
    virtual void* f37();
    virtual void* f38();
    virtual void* f39();
    virtual void* f40();
    virtual void* f41();
    virtual void* f42();
    virtual void* f43();
    virtual void* f44();
    virtual void* f45();
    virtual void* f46();
    virtual void* f47();
    virtual void* f48();
    virtual void* f49();
    virtual void* f50();
    virtual void* f51();
    virtual void* f52();
    virtual void* f53();
    virtual void* f54();
    virtual void* f55();
    virtual void* f56();
    virtual void* f57();
    virtual void* f58();
    virtual void* f59();
    virtual void* f60();
    virtual void* f61();
    virtual void* f62();
    virtual void* f63();
    virtual void* f64();
    virtual void* f65();
    virtual void* f66();
    virtual void* f67();
    virtual void* f68();
    virtual void* f69();
    virtual void* f70();
    virtual void* f71();
    virtual void* f72();
    virtual void* f73();
    virtual void* f74();
    virtual void* f75();
    virtual void* f76();
    virtual void* f77();
    virtual void* f78();
    virtual void* f79();
    virtual void* f80();
    virtual void* f81();
    virtual void* f82();
    virtual void* f83();
    virtual void* f84();
    virtual void* f85();
    virtual void* f86();
    virtual void* f87();
    virtual void* f88();
    virtual void* f89();
    virtual void* f90();
    virtual void* f91();
    virtual void* f92();
    virtual void* f93();
    virtual void* f94();
    virtual void* f95();
    virtual void* f96();
    virtual void* f97();
    virtual void* f98();
    virtual void* f99();
    virtual void* f100();
    virtual void* f101();
    virtual void* f102();
    virtual void* f103();
    virtual void* f104();
    virtual void* f105();
    virtual void* f106();
    virtual void* f107();
    virtual void* f108();
    virtual void* f109();
    virtual void* f110();
    virtual void* f111();
    virtual void* f112();
    virtual void* f113();
    virtual void* f114();
    virtual void* f115();
    virtual void* f116();
    virtual void* f117();
    virtual void* f118();
    virtual void* f119();
    virtual void* f120();
    virtual void* f121();
    virtual void* f122();
    virtual void* f123();
    virtual void* f124();
    virtual void* f125();
    virtual void* f126();
    virtual void* f127();
    virtual void* f128();
};

uint32_t SpellItem_GetNoDualCastModifications(I* self)
{
    void* p = self->f128();
    uint32_t bits = *(uint32_t*)((char*)p + 4);
    return (bits >> 23) & 1;
}
}   // namespace f4m_14007d720

// @f4 0x14007d7b0
// SpellItem::GetAssociatedSkill   spellitem.cpp:304
namespace f4m_14007d7b0 {
extern uint8_t *MagicItem_GetCostliestEffect(const void *spell, uint32_t effectKind,
                              uint32_t flags);

// src: RTTI SpellItem; reasoned selection of an associated effect object.
void *GetSpellEffectAssociation(const void *spell) {
  uint32_t kind = *reinterpret_cast<const uint32_t *>(
      static_cast<const uint8_t *>(spell) + 0x110);
  void *association = 0;
  switch (kind) {
  case 2:
  case 3:
  case 11:
    break;
  default: {
    uint8_t *effect = MagicItem_GetCostliestEffect(spell, 5, 0);
    if (effect) {
      uint8_t *definition = *reinterpret_cast<uint8_t **>(effect + 0x10);
      association = *reinterpret_cast<void **>(definition + 0x80);
    }
    break;
  }
  }
  return association;
}
}   // namespace f4m_14007d7b0

// @f4 0x14007d830
// SpellItem::AdjustCost   spellitem.cpp:161
namespace f4m_14007d830 {
extern float ActorValueOwner_GetClampedActorValue(void *component, const void *property);
extern float MagicFormulas_AdjustMagicSpellCost(void *component, float value, int32_t index);

// src: RTTI ScrollItem; reasoned adjustment using an actor property index.
void ApplyScrollPropertyAdjustment(void *scroll, float *value, void *actor) {
  typedef const uint8_t *(*Query)(void *);
  const uint8_t *property = reinterpret_cast<Query>(
      (*static_cast<void ***>(scroll))[122])(scroll);
  if (actor && property &&
      *reinterpret_cast<const uint32_t *>(property + 0x170) == 2) {
    void *component = static_cast<uint8_t *>(actor) + 0x58;
    int32_t index = static_cast<int32_t>(ActorValueOwner_GetClampedActorValue(component, property));
    *value = MagicFormulas_AdjustMagicSpellCost(component, *value, index);
  }
}
}   // namespace f4m_14007d830

// @f4 0x14007d890
// SpellItem::GetSkillUsageData   spellitem.cpp:171
namespace f4m_14007d890 {
namespace MagicSystem
{
enum SpellType
{
    DISEASE      = 1,
    POWER        = 2,
    LESSER_POWER = 3,
    ADDICTION    = 10
};

enum Delivery
{
    DELIVERY_SELF     = 0,
    DELIVERY_TOUCH    = 1,
    DELIVERY_AIMED    = 2,
    DELIVERY_TARGET_ACTOR    = 3,
    DELIVERY_TARGET_LOCATION = 4,
    DELIVERY_COUNT    = 5
};
} // namespace MagicSystem

namespace ActorValue
{
enum AVType
{
    DERIVED_ATTRIBUTE = 0,
    ATTRIBUTE         = 1,
    SKILL             = 2,
    AI_ATTRIBUTE      = 3,
    RESISTANCE        = 4,
    CONDITION         = 5,
    INT_VALUE         = 7,
    VARIABLE          = 8,
    RESOURCE          = 9
};
} // namespace ActorValue

namespace EffectArchetypes
{
enum ArchetypeID
{
    ARCHETYPE_NONE = 0
};

bool IsFlagSet(ArchetypeID aeArchetype, unsigned int auiFlags);
} // namespace EffectArchetypes

class Actor;
struct ActorValueInfo;

// ActorValueInfo, the tail this function reads // src: CommonLibF4
struct ActorValueInfo
{
    char _pad000[0x170];
    ActorValue::AVType eAVType;             // 0x170
};

// EffectItem // src: PDB 1.10.155
class EffectItem
{
public:
    char _pad00[0x10];
    struct EffectSetting* pEffectSetting;   // 0x10

    float GetCost(Actor* apActor) const;
};

// EffectSetting::EffectSettingData // src: CommonLibF4
struct EffectSettingData
{
    char _pad00[0x10];
    ActorValueInfo* pAssociatedSkill;                  // 0x10
    char _pad18[0x48];
    EffectArchetypes::ArchetypeID eArchetype;          // 0x60
    char _pad64[0x44];
    float fSkillUsageMult;                             // 0xA8
};

// EffectSetting // src: CommonLibF4
struct EffectSetting
{
    char _pad00[0x70];
    EffectSettingData data;                 // 0x70
};

// MagicItem : TESBoundObject, TESFullName, BGSKeywordForm // src: PDB 1.10.155
class MagicItem
{
public:
    // MagicItem::SkillUsageData // src: PDB 1.10.155
    struct SkillUsageData
    {
        EffectItem* pEffect;                // 0x00
        const ActorValueInfo* pSkill;       // 0x08
        float fMagnitude;                   // 0x10
        bool bCustom;                       // 0x14
    };

    // MagicItem::Data // src: PDB 1.10.155
    struct Data
    {
        int iCostOverride;                  // 0x00
        unsigned int iFlags;                // 0x04
    };

    virtual void pad_00();   virtual void pad_01();   virtual void pad_02();   virtual void pad_03();
    virtual void pad_04();   virtual void pad_05();   virtual void pad_06();   virtual void pad_07();
    virtual void pad_08();   virtual void pad_09();   virtual void pad_10();   virtual void pad_11();
    virtual void pad_12();   virtual void pad_13();   virtual void pad_14();   virtual void pad_15();
    virtual void pad_16();   virtual void pad_17();   virtual void pad_18();   virtual void pad_19();
    virtual void pad_20();   virtual void pad_21();   virtual void pad_22();   virtual void pad_23();
    virtual void pad_24();   virtual void pad_25();   virtual void pad_26();   virtual void pad_27();
    virtual void pad_28();   virtual void pad_29();   virtual void pad_30();   virtual void pad_31();
    virtual void pad_32();   virtual void pad_33();   virtual void pad_34();   virtual void pad_35();
    virtual void pad_36();   virtual void pad_37();   virtual void pad_38();   virtual void pad_39();
    virtual void pad_40();   virtual void pad_41();   virtual void pad_42();   virtual void pad_43();
    virtual void pad_44();   virtual void pad_45();   virtual void pad_46();   virtual void pad_47();
    virtual void pad_48();   virtual void pad_49();   virtual void pad_50();   virtual void pad_51();
    virtual void pad_52();   virtual void pad_53();   virtual void pad_54();   virtual void pad_55();
    virtual void pad_56();   virtual void pad_57();   virtual void pad_58();   virtual void pad_59();
    virtual void pad_60();   virtual void pad_61();   virtual void pad_62();   virtual void pad_63();
    virtual void pad_64();   virtual void pad_65();   virtual void pad_66();   virtual void pad_67();
    virtual void pad_68();   virtual void pad_69();   virtual void pad_70();   virtual void pad_71();
    virtual void pad_72();   virtual void pad_73();   virtual void pad_74();   virtual void pad_75();
    virtual bool IsAutoCalc() const;                          // slot 76 (+0x260)
    virtual void pad_77();   virtual void pad_78();   virtual void pad_79();   virtual void pad_80();
    virtual void pad_81();   virtual void pad_82();   virtual void pad_83();   virtual void pad_84();
    virtual void pad_85();   virtual void pad_86();   virtual void pad_87();   virtual void pad_88();
    virtual void pad_89();   virtual void pad_90();   virtual void pad_91();   virtual void pad_92();
    virtual void pad_93();   virtual void pad_94();   virtual void pad_95();   virtual void pad_96();
    virtual void pad_97();   virtual void pad_98();   virtual void pad_99();   virtual void pad_100();
    virtual void pad_101();  virtual void pad_102();  virtual void pad_103();  virtual void pad_104();
    virtual void pad_105();  virtual void pad_106();  virtual void pad_107();  virtual void pad_108();
    virtual void pad_109();  virtual void pad_110();  virtual void pad_111();  virtual void pad_112();
    virtual void pad_113();  virtual void pad_114();  virtual void pad_115();  virtual void pad_116();
    virtual void pad_117();  virtual void pad_118();  virtual void pad_119();  virtual void pad_120();
    virtual void pad_121();  virtual void pad_122();  virtual void pad_123();  virtual void pad_124();
    virtual void pad_125();  virtual void pad_126();  virtual void pad_127();
    virtual Data* GetData() const;                            // slot 128 (+0x400)

    EffectItem* GetCostliestEffect(MagicSystem::Delivery aeDelivery, bool abNoOverrides) const;
};

// SpellItem::Data : MagicItem::Data // src: PDB 1.10.155
struct SpellItemData : MagicItem::Data
{
    MagicSystem::SpellType eSpellType;      // 0x08
    char _pad0C[0x1C];
};

// SpellItem : MagicItem, BGSEquipType, BGSMenuDisplayObject, TESDescription // src: PDB 1.10.155
class SpellItem : public MagicItem
{
public:
    char _pad0[0x100];
    SpellItemData data;                     // 0x108

    virtual bool GetSkillUsageData(MagicItem::SkillUsageData& arData) const;  // src: PC_PDB_2019 0x14007d890
};

bool SpellItem::GetSkillUsageData(MagicItem::SkillUsageData& arData) const
{
    bool bHasSkillUsage = false;

    // Power, lesser power and voice power spells carry no skill usage; addictions never do.
    MagicSystem::SpellType eSpellType = this->data.eSpellType;
    if (((eSpellType - 2) & 0xFFFFFFF6) != 0 || eSpellType == MagicSystem::ADDICTION)
    {
        if (arData.pEffect == nullptr)
            arData.pEffect = GetCostliestEffect(MagicSystem::DELIVERY_COUNT, false);

        if (arData.pEffect != nullptr)
        {
            EffectSetting* pEffectSetting = arData.pEffect->pEffectSetting;
            float fCost = arData.pEffect->GetCost(nullptr);

            if (!this->IsAutoCalc())
            {
                float fCostOverride = (float)this->GetData()->iCostOverride;
                if (fCost >= fCostOverride)
                    fCost = fCostOverride;
            }

            arData.fMagnitude = fCost * pEffectSetting->data.fSkillUsageMult;
            arData.pSkill = pEffectSetting->data.pAssociatedSkill;
            arData.bCustom = EffectArchetypes::IsFlagSet(pEffectSetting->data.eArchetype, 0x80);

            const ActorValueInfo* pSkill = arData.pSkill;
            bHasSkillUsage = pSkill != nullptr && pSkill->eAVType == ActorValue::SKILL;
        }
    }
    return bHasSkillUsage;
}
}   // namespace f4m_14007d890

// @f4 0x14007d990
// SpellItem::GetChargeTime   spellitem.cpp:207
namespace f4m_14007d990 {
// src: PC_PDB_2019 0x14007d990

class SpellItem;
class EffectSetting;

class EffectItem
{
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    EffectSetting* m_pSetting;   // +0x10
};

class EffectSetting
{
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    uint64_t m_unk50;
    uint64_t m_unk58;
    uint64_t m_unk60;
    uint64_t m_unk68;
    uint8_t m_unk70;
    uint8_t m_unk71;
    uint8_t m_unk72;
    uint8_t m_uiFlags73;          // +0x73
    uint32_t m_unk74;
    uint64_t m_unk78;
    uint64_t m_unk80;
    uint64_t m_unk88;
    uint64_t m_unk90;
    uint64_t m_unk98;
    uint64_t m_unkA0;
    uint64_t m_unkA8;
    uint64_t m_unkB0;
    uint64_t m_unkB8;
    float m_fC0;                  // +0xc0
};

struct SpellItemVTable
{
    void* m_slot00;
    void* m_slot01;
    void* m_slot02;
    void* m_slot03;
    void* m_slot04;
    void* m_slot05;
    void* m_slot06;
    void* m_slot07;
    void* m_slot08;
    void* m_slot09;
    void* m_slot0A;
    void* m_slot0B;
    void* m_slot0C;
    void* m_slot0D;
    void* m_slot0E;
    void* m_slot0F;
    void* m_slot10;
    void* m_slot11;
    void* m_slot12;
    void* m_slot13;
    void* m_slot14;
    void* m_slot15;
    void* m_slot16;
    void* m_slot17;
    void* m_slot18;
    void* m_slot19;
    void* m_slot1A;
    void* m_slot1B;
    void* m_slot1C;
    void* m_slot1D;
    void* m_slot1E;
    void* m_slot1F;
    void* m_slot20;
    void* m_slot21;
    void* m_slot22;
    void* m_slot23;
    void* m_slot24;
    void* m_slot25;
    void* m_slot26;
    void* m_slot27;
    void* m_slot28;
    void* m_slot29;
    void* m_slot2A;
    void* m_slot2B;
    void* m_slot2C;
    void* m_slot2D;
    void* m_slot2E;
    void* m_slot2F;
    void* m_slot30;
    void* m_slot31;
    void* m_slot32;
    void* m_slot33;
    void* m_slot34;
    void* m_slot35;
    void* m_slot36;
    void* m_slot37;
    void* m_slot38;
    void* m_slot39;
    void* m_slot3A;
    void* m_slot3B;
    void* m_slot3C;
    void* m_slot3D;
    void* m_slot3E;
    void* m_slot3F;
    void* m_slot40;
    void* m_slot41;
    void* m_slot42;
    void* m_slot43;
    void* m_slot44;
    void* m_slot45;
    void* m_slot46;
    void* m_slot47;
    void* m_slot48;
    void* m_slot49;
    void* m_slot4A;
    void* m_slot4B;
    bool (*m_pfn260)(const SpellItem*);   // +0x260
};

class SpellItem
{
public:
    float GetChargeTime() const;

    const SpellItemVTable* m_pVTable;   // +0x00
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    uint64_t m_unk50;
    uint64_t m_unk58;
    uint64_t m_unk60;
    uint64_t m_unk68;
    uint64_t m_unk70;
    uint64_t m_unk78;
    uint64_t m_unk80;
    uint64_t m_unk88;
    uint64_t m_unk90;
    EffectItem** m_pEffects;      // +0x98
    uint64_t m_unkA0;             // +0xa0
    uint32_t m_uiEffectCount;     // +0xa8
    uint32_t m_unkAC;             // +0xac
    uint64_t m_unkB0;
    uint64_t m_unkB8;
    uint64_t m_unkC0;
    uint64_t m_unkC8;
    uint64_t m_unkD0;
    uint64_t m_unkD8;
    uint64_t m_unkE0;
    uint64_t m_unkE8;
    uint64_t m_unkF0;
    uint64_t m_unkF8;
    uint64_t m_unk100;
    uint64_t m_unk108;
    uint32_t m_unk110;            // +0x110
    float m_fChargeTime;          // +0x114
};

// src: PC_PDB_2019 0x14007d990
float SpellItem::GetChargeTime() const
{
    float chargeTime = m_fChargeTime;
    if (m_pVTable->m_pfn260(this))
    {
        float maxMagnitude = 0.0f;
        for (uint32_t i = 0; i < m_uiEffectCount; ++i)
        {
            EffectSetting* pSetting = m_pEffects[i]->m_pSetting;
            if (!(pSetting->m_uiFlags73 & 1))
            {
                if (pSetting->m_fC0 > maxMagnitude)
                    maxMagnitude = pSetting->m_fC0;
            }
        }
        return maxMagnitude;
    }
    return chargeTime;
}
}   // namespace f4m_14007d990

// @f4 0x14007db50
// SpellItem::LoadMagicItemChunk   spellitem.cpp:107
namespace f4m_14007db50 {
// src: PC_PDB_2019 0x14007db50

// Chunk IDs hold the four header bytes as the little-endian 32-bit value the
// file reader gets.
enum CHUNK_ID
{
    CHUNK_ID_ETYP = 0x50595445,
    CHUNK_ID_DESC = 0x43534544,
    CHUNK_ID_MDOB = 0x424f444d
};

class TESFile
{
public:
    bool GetChunkData(void* apData, unsigned int auiSize);
};

class TESForm;
class BaseFormComponent;

class BGSEquipType
{
public:
    virtual ~BGSEquipType();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void CopyComponent(BaseFormComponent* apComponent);
    virtual void* GetEquipType();
    virtual void SetEquipTypeID(unsigned int auiEquipType);

    void* equipType; // 0x08
};

class BGSMenuDisplayObject
{
public:
    virtual ~BGSMenuDisplayObject();

    TESForm* menuDisplayObject; // 0x08
};

class TESDescription
{
public:
    static void LoadDescriptionData(TESDescription* apDescription, TESFile* apFile);
};

class SpellItem
{
public:
    // 0x00 vtable

protected:
    virtual void LoadMagicItemChunk(TESFile* apFile, CHUNK_ID apChunkID);

public:
    unsigned long long unk008; // 0x008
    unsigned long long unk010; // 0x010
    unsigned long long unk018; // 0x018
    unsigned long long unk020; // 0x020
    unsigned long long unk028; // 0x028
    unsigned long long unk030; // 0x030
    unsigned long long unk038; // 0x038
    unsigned long long unk040; // 0x040
    unsigned long long unk048; // 0x048
    unsigned long long unk050; // 0x050
    unsigned long long unk058; // 0x058
    unsigned long long unk060; // 0x060
    unsigned long long unk068; // 0x068
    unsigned long long unk070; // 0x070
    unsigned long long unk078; // 0x078
    unsigned long long unk080; // 0x080
    unsigned long long unk088; // 0x088
    unsigned long long unk090; // 0x090
    unsigned long long unk098; // 0x098
    unsigned long long unk0A0; // 0x0A0
    unsigned long long unk0A8; // 0x0A8
    unsigned long long unk0B0; // 0x0B0
    unsigned long long unk0B8; // 0x0B8
    unsigned long long unk0C0; // 0x0C0
    unsigned long long unk0C8; // 0x0C8
    BGSEquipType equipType;                 // 0x0D0
    BGSMenuDisplayObject menuDisplayObject; // 0x0E0
    TESDescription description;             // 0x0F0
};

void SpellItem::LoadMagicItemChunk(TESFile* apFile, CHUNK_ID apChunkID)
{
    switch (apChunkID)
    {
    case CHUNK_ID_ETYP:
        {
            unsigned int uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            equipType.SetEquipTypeID(uitempint);
        }
        break;
    case CHUNK_ID_DESC:
        {
            TESDescription* pDescription = this ? &this->description : 0;
            TESDescription::LoadDescriptionData(pDescription, apFile);
        }
        break;
    case CHUNK_ID_MDOB:
        {
            unsigned int uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            menuDisplayObject.menuDisplayObject =
                reinterpret_cast<TESForm*>(static_cast<uintptr_t>(uitempint));
        }
        break;
    }
}
}   // namespace f4m_14007db50

// @f4 0x14007dcb0
// SpellItem::Data::LoadFrom   spellitem.cpp:342
namespace f4m_14007dcb0 {
namespace packed_record {
struct Reader {
    uintptr_t unknown00;
    uintptr_t unknown08;
    const uint8_t* cursor;

    void ReadWord(void* value) {
        uint8_t* output = static_cast<uint8_t*>(value);
        for (unsigned i = 0; i < sizeof(uint32_t); ++i) {
            *output++ = *cursor;
            ++cursor;
        }
    }
};

struct Record {
    uint32_t first;
    uint32_t second;
    uint32_t words[6];
    uint64_t last;
};
}

// src: reasoned from nine sequential four-byte reads and the widened final field.
void ReadWidenedRecord(packed_record::Record* output, packed_record::Reader* reader) {
    uint32_t first = 0;
    uint32_t second = 0;
    uint32_t last = 0;
    reader->ReadWord(&first);
    reader->ReadWord(&second);
    reader->ReadWord(&output->words[0]);
    reader->ReadWord(&output->words[1]);
    reader->ReadWord(&output->words[2]);
    reader->ReadWord(&output->words[3]);
    reader->ReadWord(&output->words[4]);
    reader->ReadWord(&output->words[5]);
    reader->ReadWord(&last);
    output->first = first;
    output->second = second;
    output->last = last;
}
}   // namespace f4m_14007dcb0

// @f4 0x14007df90
// <lambda_32545ab8404dd765b11c8970d362837e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14007df90 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_32545ab8_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14007df90

// @f4 0x14007e0f0
// <lambda_f4465f3215b026e55e42d500c116c737>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14007e0f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f4465f32_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14007e0f0

// @f4 0x14007e380
// BGSEquipSlot::ForEachBaseSlot<<lambda_f6816733214c923dd6d9c8ef9486f28f>,<lambda_aac571ceb26479f25a80ab0f20a59873> >   bgsequipslot.h:126
namespace f4m_14007e380 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_14007e380

// @f4 0x1429a5c90
// `dynamic initializer for 'NukaColaSpell_DO''   spellitem.cpp:45
namespace f4m_1429a5ca0 {
extern unsigned char NukaColaSpell_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_NukaColaSpell_DO();

void init_NukaColaSpell_DO()
{
    BGSDefaultObject_ctor(NukaColaSpell_DO_f, "NukaColaSpell_DO", 0x19, "Dummy spell indicating the effect of a nuka cola");
    atexit_f(destroy_NukaColaSpell_DO);
}
}   // namespace f4m_1429a5ca0

// @f4 0x1429a5cd0
// `dynamic initializer for 'SpellEquipSlot''   spellitem.cpp:42
namespace f4m_1429a5ce0 {
extern unsigned char SpellEquipSlot_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_SpellEquipSlot();

void init_SpellEquipSlot()
{
    BGSDefaultObject_ctor(SpellEquipSlot_f, "Spell Equip Slot", 0x7c, "Default Equip Slot for spells");
    atexit_f(destroy_SpellEquipSlot);
}
}   // namespace f4m_1429a5ce0

// @f4 0x1429a5d90
// `anonymous namespace'::`dynamic initializer for 'sSpellItemFactory''   spellitem.cpp:49
namespace f4m_1429a5da0 {
extern void* sSpellItemFactory_f;
extern void* DAT_142c51998[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sSpellItemFactory();
int atexit_f(void (*apFunc)());

void init_sSpellItemFactory()
{
	IFormFactory_RegisterFormFactory(0x19, &sSpellItemFactory_f);
	sSpellItemFactory_f = DAT_142c51998;
	atexit_f(destroy_sSpellItemFactory);
}
}   // namespace f4m_1429a5da0

// @f4 0x142b54220
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b54230 {
class BSHandleRefObject142b54230 {
public:
    virtual ~BSHandleRefObject142b54230();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b54230 {
    BSHandleRefObject142b54230* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b54230 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b54230()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b54230* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b54230* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b54230

// @f4 0x142b542b0
// `dynamic atexit destructor for 'NukaColaSpell_DO''
namespace f4m_142b542c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NukaColaSpell_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_NukaColaSpell_DO() { BGSDefaultObject_dtor(&NukaColaSpell_DO_f); }
}   // namespace f4m_142b542c0

// @f4 0x142b542c0
// `dynamic atexit destructor for 'SpellEquipSlot''
namespace f4m_142b542d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SpellEquipSlot_f;
void BGSDefaultObject_dtor(void *object);

void destroy_SpellEquipSlot() { BGSDefaultObject_dtor(&SpellEquipSlot_f); }
}   // namespace f4m_142b542d0
