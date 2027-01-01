#pragma once
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/objects/tesobject.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class SpellItem;
class TESFile;
class TESForm;
template <class T> class BSSimpleList;

class TESLevSpell : public TESBoundObject, public TESLeveledList {
public:
    TESLevSpell();
    virtual ~TESLevSpell();
    virtual bool Load(TESFile *apFile);
    SpellItem *GetLeveledSpell(MagicSystem::School aeSchool, short asLevel);
    BSSimpleList<SpellItem *> *GetLeveledSpells(Actor *apCaster);
    BSSimpleList<SpellItem *> *GetLeveledSpells(MagicSystem::School aeSchool, short asLevel);
    virtual bool GetCanContainFormsOfType(ENUM_FORM_ID aucType) const;
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
private:
    void CalculateCurrentForm(MagicSystem::School aeSchool, unsigned short asLevel, TESForm *&apOutForm, unsigned short &asOutCount,
                              bool abRecurse);
public:
    static const unsigned int uiTypeID = LVSP_ID;
};
