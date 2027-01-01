#pragma once
#include "shared/misc/xgamesetting.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/objects/tesobjectmisc.h"

class BGSKeyword;
class GameSettingCollection;
class TESFile;
class TESSoulGem;
template <class T> class SettingT;

class TESSoulGem : public TESObjectMISC {
public:
    TESSoulGem();
    virtual ~TESSoulGem();
    virtual void InitializeData();
    virtual BGSKeyword *GetDefaultKeyword() const;
    SOUL_LEVEL QSoul() const;
    void SetSoul(SOUL_LEVEL);
    SOUL_LEVEL QSoulCapacity() const;
    void SetSoulCapacity(SOUL_LEVEL);
    static const char *GetSoulLevelName(SOUL_LEVEL aeVal);
    static unsigned int GetSoulLevelValue(SOUL_LEVEL aeVal);
    TESSoulGem *QLinkedSoulGem() const;
protected:
    virtual void LoadImpl(TESFile *apFile, CHUNK_ID aeChunkID);
    virtual void InitItemImpl();
public:
    static const unsigned int uiTypeID = SLGM_ID;
protected:
    static SettingT<GameSettingCollection> sSoulLevelNamePetty;
    static SettingT<GameSettingCollection> iSoulLevelValuePetty;
    static SettingT<GameSettingCollection> sSoulLevelNameLesser;
    static SettingT<GameSettingCollection> iSoulLevelValueLesser;
    static SettingT<GameSettingCollection> sSoulLevelNameCommon;
    static SettingT<GameSettingCollection> iSoulLevelValueCommon;
    static SettingT<GameSettingCollection> sSoulLevelNameGreater;
    static SettingT<GameSettingCollection> iSoulLevelValueGreater;
    static SettingT<GameSettingCollection> sSoulLevelNameGrand;
    static SettingT<GameSettingCollection> iSoulLevelValueGrand;
    TESSoulGem *pLinkedSoulGem;
    unsigned char cCurrentSoul;
    unsigned char cSoulCapacity;
};
