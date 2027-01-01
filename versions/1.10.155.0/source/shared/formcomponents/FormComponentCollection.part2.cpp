#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <stddef.h>

// @f4 0x1401474b0
// FormComponentCollection::InitFormComponentArray   formcomponentcollection.cpp:75
namespace f4m_1401474c0 {
class TESForm;
struct FormMethods {
    void* inherited[68];
    void* (*GetObjectTemplate)(TESForm*);
    void* (*GetPreviewTransform)(TESForm*);
    void* (*GetAttachParent)(TESForm*);
};
class TESForm {
public:
    virtual ~TESForm();
    FormMethods& Methods() { return **reinterpret_cast<FormMethods**>(this); }
};
class TESAIForm {};
class TESActorBaseData {};
class TESAttackDamageForm {};
class TESBipedModelForm {};
class BGSBipedObjectForm {};
class TESDescription {};
class TESEnchantableForm {};
class TESFullName {};
class TESHealthForm {};
class TESTexture {};
class TESLeveledList {};
class TESModel {};
class TESProduceForm {};
class TESRaceForm {};
class TESSpellList {};
class TESValueForm {};
class TESWeightForm {};
class TESReactionForm {};
class BGSIdleCollection {};
class BGSDestructibleObjectForm {};
class BGSEquipType {};
class TESImageSpaceModifiableForm {};
template<int Count> class TESImageSpaceModifiableCountForm {};
class BGSMessageIcon {};
class BGSPickupPutdownSounds {};
class BGSSkinForm {};
class BGSKeywordForm {};
class BGSBlockBashData {};
class BGSMenuDisplayObject {};
class BGSAttackDataForm {};
class BGSOverridePackCollection {};
class BGSPerkRankArray {};
class BGSInstanceNamingRulesForm {};
class BGSPropertySheet {};

extern void* TESForm_GetFormComponent(TESForm*, unsigned);

struct FormComponents {
    TESForm* form;
    TESAIForm* aiForm;
    TESActorBaseData* actorBaseData;
    TESAttackDamageForm* attackDamageForm;
    TESBipedModelForm* bipedModelForm;
    void* ccntComponent;
    TESDescription* description;
    TESEnchantableForm* enchantableForm;
    TESFullName* fullName;
    TESHealthForm* healthForm;
    TESTexture* texture;
    TESLeveledList* leveledList;
    TESModel* model;
    TESProduceForm* produceForm;
    TESRaceForm* raceForm;
    BGSBipedObjectForm* bipedObjectForm;
    TESSpellList* spellList;
    TESValueForm* valueForm;
    TESWeightForm* weightForm;
    TESReactionForm* reactionForm;
    BGSIdleCollection* idleCollection;
    BGSDestructibleObjectForm* destructibleObjectForm;
    BGSEquipType* equipType;
    void* reservedComponent;
    TESImageSpaceModifiableForm* imageSpaceModifiableForm;
    TESImageSpaceModifiableCountForm<4>* imageSpaceModifiableCountFormFour;
    BGSMessageIcon* messageIcon;
    BGSPickupPutdownSounds* pickupPutdownSounds;
    BGSSkinForm* skinForm;
    BGSKeywordForm* keywordForm;
    BGSBlockBashData* blockBashData;
    BGSMenuDisplayObject* menuDisplayObject;
    BGSAttackDataForm* attackDataForm;
    BGSOverridePackCollection* overridePackCollection;
    BGSPerkRankArray* perkRankArray;
    void* appaComponent;
    void* objtComponent;
    void* ptrnComponent;
    void* cmfiComponent;
    BGSInstanceNamingRulesForm* instanceNamingRulesForm;
    void* cprsComponent;
    void* cflrComponent;
    void* cntrComponent;
    void* ccusComponent;
    void* catcComponent;
    void* feimComponent;
};

void FormComponentCollection_InitFormComponentArray(FormComponents* parts, TESForm* form)
{
    memset(parts, 0, sizeof(*parts));
    parts->form = form;
    parts->aiForm = dynamic_cast<TESAIForm*>(form);
    parts->actorBaseData = dynamic_cast<TESActorBaseData*>(form);
    parts->attackDamageForm = dynamic_cast<TESAttackDamageForm*>(form);
    parts->bipedModelForm = dynamic_cast<TESBipedModelForm*>(form);
    parts->bipedObjectForm = dynamic_cast<BGSBipedObjectForm*>(form);
    parts->cflrComponent = TESForm_GetFormComponent(form, 'RLFC');
    parts->ccntComponent = TESForm_GetFormComponent(form, 'TNCC');
    parts->appaComponent = TESForm_GetFormComponent(form, 'APPA');
    parts->objtComponent = TESForm_GetFormComponent(form, 'TJBO');
    if (!parts->objtComponent) parts->objtComponent = form->Methods().GetObjectTemplate(form);
    parts->ptrnComponent = TESForm_GetFormComponent(form, 'NRTP');
    if (!parts->ptrnComponent) parts->ptrnComponent = form->Methods().GetPreviewTransform(form);
    parts->cmfiComponent = TESForm_GetFormComponent(form, 'IFMC');
    parts->description = dynamic_cast<TESDescription*>(form);
    parts->enchantableForm = dynamic_cast<TESEnchantableForm*>(form);
    parts->fullName = dynamic_cast<TESFullName*>(form);
    parts->healthForm = dynamic_cast<TESHealthForm*>(form);
    parts->texture = dynamic_cast<TESTexture*>(form);
    parts->leveledList = dynamic_cast<TESLeveledList*>(form);
    parts->model = dynamic_cast<TESModel*>(form);
    parts->produceForm = dynamic_cast<TESProduceForm*>(form);
    parts->raceForm = dynamic_cast<TESRaceForm*>(form);
    parts->spellList = dynamic_cast<TESSpellList*>(form);
    parts->valueForm = dynamic_cast<TESValueForm*>(form);
    parts->weightForm = dynamic_cast<TESWeightForm*>(form);
    parts->reactionForm = dynamic_cast<TESReactionForm*>(form);
    parts->idleCollection = dynamic_cast<BGSIdleCollection*>(form);
    parts->destructibleObjectForm = dynamic_cast<BGSDestructibleObjectForm*>(form);
    parts->equipType = dynamic_cast<BGSEquipType*>(form);
    parts->imageSpaceModifiableForm = dynamic_cast<TESImageSpaceModifiableForm*>(form);
    parts->imageSpaceModifiableCountFormFour = dynamic_cast<TESImageSpaceModifiableCountForm<4>*>(form);
    parts->messageIcon = dynamic_cast<BGSMessageIcon*>(form);
    parts->pickupPutdownSounds = dynamic_cast<BGSPickupPutdownSounds*>(form);
    parts->skinForm = dynamic_cast<BGSSkinForm*>(form);
    parts->keywordForm = dynamic_cast<BGSKeywordForm*>(form);
    parts->blockBashData = dynamic_cast<BGSBlockBashData*>(form);
    parts->menuDisplayObject = dynamic_cast<BGSMenuDisplayObject*>(form);
    parts->attackDataForm = dynamic_cast<BGSAttackDataForm*>(form);
    parts->overridePackCollection = dynamic_cast<BGSOverridePackCollection*>(form);
    parts->perkRankArray = dynamic_cast<BGSPerkRankArray*>(form);
    parts->instanceNamingRulesForm = dynamic_cast<BGSInstanceNamingRulesForm*>(form);
    parts->cprsComponent = TESForm_GetFormComponent(form, 'SRPC');
    if (!parts->cprsComponent) parts->cprsComponent = dynamic_cast<BGSPropertySheet*>(form);
    parts->cntrComponent = TESForm_GetFormComponent(form, 'RTNC');
    parts->ccusComponent = TESForm_GetFormComponent(form, 'SUCC');
    parts->catcComponent = TESForm_GetFormComponent(form, 'CTAC');
    if (!parts->catcComponent) parts->catcComponent = form->Methods().GetAttachParent(form);
    parts->feimComponent = TESForm_GetFormComponent(form, 'MIEF');
}
}   // namespace f4m_1401474c0

// @f4 0x140147b30
// FormComponentCollection::CopyAllComponents   formcomponentcollection.cpp:178
namespace f4m_140147b40 {
struct LinkedComponent
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Relink(LinkedComponent* source, LinkedComponent* root);
    virtual void Copy(LinkedComponent* source);
};

struct ComponentSlotSet
{
    LinkedComponent* components[46];
    void CopyAndRelink(ComponentSlotSet* source);
};

// src: reasoned name; copies 46 optional component slots and relinks each to the destination root.
void ComponentSlotSet::CopyAndRelink(ComponentSlotSet* sourceSet)
{
    if (sourceSet) {
        LinkedComponent** source = sourceSet->components;
        LinkedComponent** destination = components;
        LinkedComponent** root = destination;
        size_t remaining = 46;
        do {
            if (*destination && *source) {
                (*destination)->Copy(*source);
                if (*root)
                    (*destination)->Relink(*source, *root);
            }
            ++destination;
            ++source;
        } while (--remaining);
    }
}
}   // namespace f4m_140147b40
