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
    BGSLocAlias(TESQuest * apQuest, unsigned int aiID, const BSFixedString & aName);
    BGSLocAlias(TESQuest * apQuest, unsigned int aiID);
    BGSLocAlias();
    virtual ~BGSLocAlias();
    static const BGSLocAlias * IsLocAlias(const BGSBaseAlias * apBase);
    static BGSLocAlias * IsLocAlias(BGSBaseAlias * apBase);
    virtual bool Load(TESFile * apFile);
    virtual void InitItem(TESForm * apOwner);
    BGSLocation * QForcedLoc() const;
    unsigned int QForcedFromAlias() const;
    BGSKeyword * QForcedFromAliasFilter() const;
    unsigned int QForcedFromEvent() const;
    unsigned int QForcedEventData() const;
    virtual TESQuest * QExternalQuest() const;
    virtual void ClearExternalQuest();
    unsigned int QExternalAlias() const;
    TESCondition * QConditions() const;
    unsigned int QClosestToAlias() const;
    virtual const BSFixedString & QType() const;
    virtual void UpdateFromExternalAlias() const;
    virtual BGSBaseAlias * GetLinkedAlias() const;
    static const unsigned int uiTypeID;
protected:
    static BSFixedString Type;
    BGSLocation * pForcedLoc;  // 0x28
    BGSKeyword * pForcedFromAliasFilter;  // 0x30
    TESQuest * pExternalQuest;  // 0x38
    TESCondition * pConditions;  // 0x40
    unsigned int uiForcedFromAlias;  // 0x48
    unsigned int uiForcedFromEvent;  // 0x4c
    unsigned int uiForcedEventData;  // 0x50
    unsigned int uiExternalAlias;  // 0x54
    unsigned int uiClosestToAlias;  // 0x58
};
