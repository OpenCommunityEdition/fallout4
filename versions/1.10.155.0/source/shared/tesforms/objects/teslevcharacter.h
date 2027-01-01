#pragma once
#include "shared/misc/xgamesetting.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/tesforms/objects/tesobject.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class GameSettingCollection;
class NiAVObject;
class TESFile;
class TESObjectREFR;
template <class T> class NiPointer;
template <class T> class SettingT;

class TESLevCharacter : public TESBoundAnimObject, public TESLeveledList, public BGSModelMaterialSwap {
public:
    TESLevCharacter();
    virtual ~TESLevCharacter();
    virtual bool Load(TESFile *apFile);
#ifdef BETAVERSION
    virtual void ErrorCheckList(TESForm *apOwner) const;
#endif
    virtual void Clone3D(TESObjectREFR *, NiPointer<NiAVObject> &);
    virtual void UnClone3D(TESObjectREFR *);
    virtual int GetMaxLevelDifference();
    virtual bool GetCanContainFormsOfType(ENUM_FORM_ID aucType) const;
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
    static SettingT<GameSettingCollection> iLevCharLevelDifferenceMax;
    static const unsigned int uiTypeID = LVLN_ID;
};
