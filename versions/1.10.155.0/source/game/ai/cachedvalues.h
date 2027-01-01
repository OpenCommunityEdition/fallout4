#pragma once
#include "bscore/bstarray.h"

class ActorValueInfo;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSTArrayHeapAllocator;
class CachedValueData;
class CachedValues;

class CachedValueData {
public:
    CachedValueData() : fValue(0.0f), bDirty(true) {}
    float QValue() const { return fValue; }
    void SetValue(float afValue) { fValue = afValue; }
    bool IsDirty() const { return bDirty; }
    void SetDirty(bool abDirty) { bDirty = abDirty; }
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void Copy(CachedValueData & arFrom);
private:
    float fValue;  // 0x0
    bool bDirty;  // 0x4
};

class CachedValues {
public:
    enum Flags {
        CVF_RADIUS = 1,
        CVF_WIDTH,
        CVF_LENGTH = 4,
        CVF_DPS = 8,
        CVF_MEDICINE_EFFECTIVENESS_MULT = 16,
        CVF_EYE_LEVEL = 512,
        CVF_CONDITION_PREVENTS_RUN = 0x4000,
        CVF_FORWARD_LENGTH = 0x8000,
        CVF_ACTOR_IS_GHOST = 0x100000,
        CVF_HEALTH_DAMAGED = 0x200000,
        CVF_ACTION_POINTS_DAMAGED = 0x400000,
        CVF_STAMINA_DAMAGED = 0x800000,
        CVF_RADS_DAMAGED = 0x1000000,
        CVF_OWNER_IS_NPC = 0x2000000,
        CVF_OWNER_IS_UNDEAD = 0x4000000,
        CVF_OWNER_IS_IN_COMBATANT_FACTION = 0x8000000,
    };
    enum BooleanValue {
        BCV_CONDITION_PREVENTS_RUN,
        BCV_OWNER_IS_NPC,
        BCV_OWNER_IS_UNDEAD,
        BCV_OWNER_IS_IN_COMBATANT_FACTION,
    };
    void SetBooleanValue(CachedValues::BooleanValue aeBoolean, bool abValue) {
        if (abValue)
            uiBooleanValues |= 1 << aeBoolean;
        else
            uiBooleanValues &= ~(1 << aeBoolean);
    }
    bool QBooleanValue(CachedValues::BooleanValue aeBoolean) const { return (uiBooleanValues & (1 << aeBoolean)) != 0; }
    CachedValues();
    ~CachedValues();
    void Copy(CachedValues * apSource);
    void Reset();
    void Revert();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void SetUpToDate(CachedValues::Flags aiFlag) { iFlags |= aiFlag; }
    void SetDirty(CachedValues::Flags aiFlag) { iFlags &= ~aiFlag; }
    bool IsDirty(CachedValues::Flags aiFlag) const { return (iFlags & aiFlag) == 0; }
    bool IsActorValueDirty(const ActorValueInfo & arInfo) const;
    void SetActorValueDirty(const ActorValueInfo & arInfo);
    bool IsPermanentActorValueDirty(const ActorValueInfo & arInfo) const;
    void SetPermanentActorValueDirty(const ActorValueInfo & arInfo);
    bool GetCachedActorValue(const ActorValueInfo & arInfo, float & arfValue);
    float GetCachedActorValue(const ActorValueInfo & arInfo);
    void SetCachedActorValue(const ActorValueInfo & arInfo, float afValue);
    bool GetCachedPermanentActorValue(const ActorValueInfo & arInfo, float & arfValue);
    float GetCachedPermanentActorValue(const ActorValueInfo & arInfo);
    void SetCachedPermanentActorValue(const ActorValueInfo & arInfo, float afValue);
    void ClearCachedActorValues();
    void SetFlag(CachedValues::Flags aiFlag, bool abSet) {
        if (abSet)
            iFlags |= aiFlag;
        else
            iFlags &= ~aiFlag;
    }
    bool IsFlagSet(CachedValues::Flags) const;
    float fCachedRadius;  // 0x0
    float fCachedWidth;  // 0x4
    float fCachedLength;  // 0x8
    float fCachedForwardLength;  // 0xc
    float fCachedDPS;  // 0x10
    float fCachedEyeLevel;  // 0x14
    float fCachedWalkSpeed;  // 0x18
    float fCachedRunSpeed;  // 0x1c
    float fCachedJogSpeed;  // 0x20
    float fCachedFastWalkSpeed;  // 0x24
    unsigned int uiBooleanValues;  // 0x28
    unsigned int iFlags;  // 0x2c
    BSTArray<CachedValueData, BSTArrayHeapAllocator> pActorValueCache;  // 0x30
    BSTArray<CachedValueData, BSTArrayHeapAllocator> pPermanentActorValueCache;  // 0x48
};
