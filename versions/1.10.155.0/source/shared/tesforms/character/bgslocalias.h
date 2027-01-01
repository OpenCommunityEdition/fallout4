#pragma once
#include "shared/tesforms/character/bgsbasealias.h"

class BGSKeyword;
class BGSLocAlias;
class BGSLocation;
class BSFixedString;
class TESCondition;
class TESFile;
class TESForm;
class TESQuest;

class BGSLocAlias : public BGSBaseAlias {
public:
    enum FILL_TYPE {
        CONDITIONS,
        FORCED,
        FROMALIAS,
        FROMEVENT,
        FROMEXTERNAL,
    };
    BGSLocAlias(TESQuest *apQuest, unsigned int aiID, const BSFixedString &aName);
    BGSLocAlias(TESQuest *apQuest, unsigned int aiID);
    BGSLocAlias();
    virtual ~BGSLocAlias();
    static const BGSLocAlias *IsLocAlias(const BGSBaseAlias *apBase) {
        const BGSLocAlias *palias = 0;
        if (apBase && apBase->QType() == Type)
            palias = static_cast<const BGSLocAlias *>(apBase);
        return palias;
    }
    static BGSLocAlias *IsLocAlias(BGSBaseAlias *apBase) {
        BGSLocAlias *palias = 0;
        if (apBase && apBase->QType() == Type)
            palias = static_cast<BGSLocAlias *>(apBase);
        return palias;
    }
    virtual bool Load(TESFile *apFile);
    virtual void InitItem(TESForm *apOwner);
    BGSLocation *QForcedLoc() const { return pForcedLoc; }
    unsigned int QForcedFromAlias() const { return uiForcedFromAlias; }
    BGSKeyword *QForcedFromAliasFilter() const { return pForcedFromAliasFilter; }
    unsigned int QForcedFromEvent() const { return uiForcedFromEvent; }
    unsigned int QForcedEventData() const { return uiForcedEventData; }
    virtual TESQuest *QExternalQuest() const { return pExternalQuest; }
    virtual void ClearExternalQuest() { pExternalQuest = 0; }
    unsigned int QExternalAlias() const { return uiExternalAlias; }
    TESCondition *QConditions() const { return pConditions; }
    unsigned int QClosestToAlias() const { return uiClosestToAlias; }
    virtual const BSFixedString &QType() const { return Type; }
    virtual void UpdateFromExternalAlias() const;
    virtual BGSBaseAlias *GetLinkedAlias() const;
    static const unsigned int uiTypeID = 162;
protected:
    static BSFixedString Type;
    BGSLocation *pForcedLoc;
    BGSKeyword *pForcedFromAliasFilter;
    TESQuest *pExternalQuest;
    TESCondition *pConditions;
    unsigned int uiForcedFromAlias;
    unsigned int uiForcedFromEvent;
    unsigned int uiForcedEventData;
    unsigned int uiExternalAlias;
    unsigned int uiClosestToAlias;
};
