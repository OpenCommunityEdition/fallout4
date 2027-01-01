#pragma once
#include "shared/misc/xgamesetting.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/tesforms/objects/tesobject.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class GameSettingCollection;
class TESFile;
template <class T> class SettingT;

class TESLevItem : public TESBoundObject, public TESLeveledList {
public:
    TESLevItem();
    virtual ~TESLevItem();
    virtual int GetMaxLevelDifference();
    virtual const char *GetOverrideName();
    virtual bool GetCanContainFormsOfType(ENUM_FORM_ID aucType) const;
    virtual bool Load(TESFile *apFile);
    virtual void ClearData();
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
    static SettingT<GameSettingCollection> iLevItemLevelDifferenceMax;
    static const unsigned int uiTypeID = LVLI_ID;
};
