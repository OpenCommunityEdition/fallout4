#pragma once
#include "shared/tesforms/character/bgsrefalias.h"

class BGSBaseAlias;
class BGSRefCollectionAlias;
class BSFixedString;
class TESFile;
class TESQuest;

class BGSRefCollectionAlias : public BGSRefAlias {
public:
    BGSRefCollectionAlias(TESQuest * apQuest, unsigned int aiID, const BSFixedString & aName);
    BGSRefCollectionAlias(TESQuest * apQuest, unsigned int aiID);
    BGSRefCollectionAlias();
    virtual ~BGSRefCollectionAlias();
    unsigned char QMaxInitialCount() const;
    virtual const BSFixedString & QType() const;
    static const BGSRefCollectionAlias * IsRefCollectionAlias(const BGSBaseAlias * apBase);
    static BGSRefCollectionAlias * IsRefCollectionAlias(BGSBaseAlias * apBase);
    virtual bool Load(TESFile * apFile);
    virtual void UpdateFromExternalAlias() const;
    static const unsigned int uiTypeID;
protected:
    unsigned char ucMaxInitialCount;  // 0x48
};
