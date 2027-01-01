#pragma once
#include "shared/ai/actorvalueowner.h"
#include "shared/formcomponents/bgsattackdataform.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsperkrankarray.h"
#include "shared/formcomponents/bgspropertysheet.h"
#include "shared/formcomponents/bgsskinform.h"
#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/formcomponents/tesaiform.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesspelllist.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/objects/tesobject.h"

class ActorValueInfo;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESCombatStyle;
class TESForm;
class TESObjectREFR;

class TESActorBase : public TESBoundAnimObject, public TESActorBaseData, public TESContainer, public TESSpellList, public TESAIForm,
        public TESFullName, public ActorValueOwner, public BGSDestructibleObjectForm, public BGSSkinForm, public BGSKeywordForm,
        public BGSAttackDataForm, public BGSPerkRankArray, public BGSPropertySheet {
public:
    virtual bool GetHasPLSpecTex() const { return false; }
    virtual TESCombatStyle *GetCombatStyle() { return 0; }
    virtual void SetCombatStyle(TESCombatStyle *) {}
    virtual TESForm *GetAsForm() { return this; }
    SEX GetSex() const;
    virtual bool IsAutoCalc() const;
    virtual void SetAutoCalc(bool abAC);
    unsigned short GetActorLevel();
    virtual float GetActorValue(const ActorValueInfo &arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo &arInfo) const { return GetActorValue(arInfo); }
    virtual float GetBaseActorValue(const ActorValueInfo &arInfo) const { return GetActorValue(arInfo); }
    virtual void SetBaseActorValue(const ActorValueInfo &arInfo, float afValue);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER, const ActorValueInfo &, float) {}
    virtual bool GetIsPlayerOwner() const;
    bool ShouldRunInitDefaultWorn(TESObjectREFR *apRef);
    virtual bool AddChange(int aiChangeFlags);
    virtual void RemoveChange(int aiChangeFlags);
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
    void Reset3DForLoadedActors(unsigned char acResetFlags);
};
