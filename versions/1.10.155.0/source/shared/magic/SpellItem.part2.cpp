#include "f4_common.h"
#include "Setting.h"

// @f4 0x14007d340
// SpellItem::SpellItem   spellitem.cpp:54
namespace f4m_14007d340 {
class BGSEquipSlot;
class BGSPerk;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
};

class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
};

class TESFullName : public BaseFormComponent
{
public:
    void* fullName;
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm
{
public:
    MagicItem();

    virtual void InitializeData();

    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
};

class BGSEquipType : public BaseFormComponent
{
public:
    BGSEquipType();

    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void SetEquipSlot(BGSEquipSlot* apSlot);

    BGSEquipSlot* pEquipSlot;
};

class BGSMenuDisplayObject : public BaseFormComponent
{
public:
    BGSMenuDisplayObject();

    void* pMenuDisplayObject;
};

class TESDescription : public BaseFormComponent
{
public:
    TESDescription();

    uint64_t unk08;
    uint64_t unk10;
};

// The default equip slot for spells.
extern BGSEquipSlot* DAT_1458d0580;

enum
{
    FORM_TYPE_SPELL = 0x19
};

class SpellItem : public MagicItem, public BGSEquipType, public BGSMenuDisplayObject, public TESDescription
{
public:
    struct Data
    {
        Data() : iCostOverride(-1), uiFlags(0), eSpellType(0), fChargeTime(0.0f), eCastingType(3), eDelivery(5), fCastDuration(0.0f) { uint64_t* p = (uint64_t*)&fCastDuration; *p = 0; }

        int32_t iCostOverride;
        uint32_t uiFlags;
        int32_t eSpellType;
        float fChargeTime;
        int32_t eCastingType;
        int32_t eDelivery;
        float fCastDuration;
        float fRange;
        BGSPerk* pCastingPerk;
    };

    SpellItem();

    Data data;
};

// src: PC_PDB_2019 0x14007d340
SpellItem::SpellItem()
{
    formType = FORM_TYPE_SPELL;
    data.iCostOverride = -1;
    data.uiFlags = 0;
    data.eSpellType = 0;
    data.fChargeTime = 0.0f;
    data.eCastingType = 3;
    data.eDelivery = 5;
    data.fRange = 0.0f;
    data.pCastingPerk = 0;
    InitializeData();
    BGSEquipType* pEquipType = this;
    pEquipType->SetEquipSlot(DAT_1458d0580);
}
}   // namespace f4m_14007d340

// @f4 0x142b542d0
// `anonymous namespace'::`dynamic atexit destructor for 'sSpellItemFactory''
namespace f4m_142b542e0 {
// Destroys the global ConcreteFormFactory<SpellItem, 25>: clears the factory slot of form type 25 (0x19), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b542e0 {
public:
    virtual ~FormFactoryBase_142b542e0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class SpellItem;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b542e0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for SpellItem (form type 25).
extern ConcreteFormFactory<SpellItem, 25> sSpellItemFactory_f;

// Destroys the global factory at shutdown.
void destroy_sSpellItemFactory()
{
    sSpellItemFactory_f.ConcreteFormFactory<SpellItem, 25>::~ConcreteFormFactory();
}
}   // namespace f4m_142b542e0
