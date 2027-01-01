#pragma once
#include "shared/tesforms/character/bgsrefalias.h"

class BGSBaseAlias;
class BGSRefCollectionAlias;
class BSFixedString;
class TESFile;
class TESQuest;

class BGSRefCollectionAlias : public BGSRefAlias {
public:
    BGSRefCollectionAlias(TESQuest *apQuest, unsigned int aiID, const BSFixedString &aName);
    BGSRefCollectionAlias(TESQuest *apQuest, unsigned int aiID);
    BGSRefCollectionAlias();
    virtual ~BGSRefCollectionAlias();
    unsigned char QMaxInitialCount() const { return ucMaxInitialCount; }
    virtual const BSFixedString &QType() const { return BGSRefAlias::CollType; }

    static const BGSRefCollectionAlias *IsRefCollectionAlias(const BGSBaseAlias *apBase) {
        const BGSRefCollectionAlias *palias = 0;
        if (apBase && apBase->QType() == CollType)
            palias = static_cast<const BGSRefCollectionAlias *>(apBase);
        return palias;
    }

    static BGSRefCollectionAlias *IsRefCollectionAlias(BGSBaseAlias *apBase) {
        BGSRefCollectionAlias *palias = 0;
        if (apBase && apBase->QType() == CollType)
            palias = static_cast<BGSRefCollectionAlias *>(apBase);
        return palias;
    }

    virtual bool Load(TESFile *apFile);
    virtual void UpdateFromExternalAlias() const;
    static const unsigned int uiTypeID = 165;
protected:
    unsigned char ucMaxInitialCount;
};
