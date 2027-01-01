#pragma once
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"

class BGSAttackData;
class BGSAttackDataMap;
class BGSEquipSlot;
class BGSKeyword;
class BSFixedString;
class NiPoint3;
class SpellItem;
class TESFile;
class TESForm;
class TESRace;
template <class T, class U, template <class, class> class V, class W, class X, int Y> struct BSTScatterTableTraits;
template <class T, class U, template <class, class> class V> struct BSTScatterTableEntry;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTScatterTableDefaultKVStorage;
template <class T> class NiPointer;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTScatterTableHeapAllocator;
namespace BSStreamer { class ScrapStreamer; }
namespace InteractionUtils { struct InteractionCombatData; }

struct AttackData {
    AttackData();
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    float fDamageMult;  // 0x0
    float fAttackChance;  // 0x4
    SpellItem * pAttackSpell;  // 0x8
    unsigned int uiFlags;  // 0x10
    float fAttackAngle;  // 0x14
    float fStrikeAngle;  // 0x18
    int iStaggerOffset;  // 0x1c
    BGSKeyword * pAttackType;  // 0x20
    float fKnockdown;  // 0x28
    float fRecoveryTime;  // 0x2c
    float fActionPointsMult;  // 0x30
};

class BGSAttackData : public NiRefObject {
public:
    enum FLAGS {
        IGNORE_WEAPON = 1,
        BASH_ATTACK,
        POWER_ATTACK = 4,
        CHARGE_ATTACK = 8,
        ROTATING_ATTACK = 16,
        CONTINUOUS_ATTACK = 32,
        OVERRIDDEN = -2147483648,
    };
    BGSAttackData();
    void Copy(BGSAttackData * apCopy, TESForm * apOwner);
    bool Compare(BGSAttackData * apCompare);
    const BSFixedString &QEvent() const { return Event; }
    float QDamageMult() const { return Data.fDamageMult; }
    float QAttackChance() const { return Data.fAttackChance; }
    SpellItem *QAttackSpell() const { return Data.pAttackSpell; }
    float QAttackAngle() const { return Data.fAttackAngle; }
    float QStrikeAngle() const { return Data.fStrikeAngle; }
    int QStaggerOffset() const { return Data.iStaggerOffset; }
    float QKnockdown() const { return Data.fKnockdown; }
    float QRecoveryTime() const { return Data.fRecoveryTime; }
    float QActionPointsMult() const { return Data.fActionPointsMult; }
    BGSKeyword *QAttackType() const { return Data.pAttackType; }
    BGSEquipSlot *QWeaponEquipSlot() const { return pWeaponEquipSlot; }
    BGSEquipSlot *QRequiredEquipSlot() const { return pRequiredEquipSlot; }
    bool QFlag(BGSAttackData::FLAGS aeFlag) const { return (Data.uiFlags & aeFlag) != 0; }
    static bool GetAttackClipData(const InteractionUtils::InteractionCombatData & arAttackAnimation, float & arfHitFrameTime, NiPoint3 & arHitFrameTranslation, NiPoint3 & arClipTranslation);
    static bool GetAttackClipData(const char * apProjectName, const BSFixedString & arClipName, float & arfHitFrameTime, NiPoint3 & arHitFrameTranslation, NiPoint3 & arClipTranslation);
    static const NiPointer<BGSAttackData> &QNull() { return spNull; }
protected:
    void SetEvent(const BSFixedString &arEvent) { Event = arEvent; }
    void SetDamageMult(float);
    void SetAttackChance(float);
    void SetAttackSpell(SpellItem *apSpell) { Data.pAttackSpell = apSpell; }
    void SetAttackAngle(float);
    void SetStrikeAngle(float);
    void SetStaggerOffset(int);
    void SetKnockdown(float);
    void SetRecoveryTime(float);
    void SetActionPointsMult(float);
    void SetAttackType(BGSKeyword *apAttackType) { Data.pAttackType = apAttackType; }
    void SetFlag(BGSAttackData::FLAGS, bool);
    void SetWeaponEquipSlot(BGSEquipSlot *apWeaponEquipSlot) { pWeaponEquipSlot = apWeaponEquipSlot; }
    void SetRequiredEquipSlot(BGSEquipSlot *apRequiredEquipSlot) { pRequiredEquipSlot = apRequiredEquipSlot; }
    static NiPointer<BGSAttackData> spNull;
    BSFixedString Event;  // 0x10
    AttackData Data;  // 0x18
    BGSEquipSlot * pWeaponEquipSlot;  // 0x50
    BGSEquipSlot * pRequiredEquipSlot;  // 0x58
};

class BGSAttackDataMap : public NiRefObject {
public:
    enum ATTACK_TYPE {
        NONE,
        ATTACK,
        POWER_ATTACK,
        BASH,
        POWER_BASH,
        SYNC_ATTACK,
    };
    typedef BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage> >, 8> >::ConstIterator Iterator;
    BGSAttackDataMap();
    virtual ~BGSAttackDataMap();
    void Clear();
    void Load(TESForm * apOwner, TESFile * apFile);
    void InitItem(TESForm * apOwner);
    void Copy(BGSAttackDataMap * apCopy, TESForm * apOwner);
    bool HasAttackData(const BSFixedString & arEvent) const;
    bool FindAttackData(const BSFixedString & arEvent, NiPointer<BGSAttackData> & arspAttackData) const;
    bool GetBestAttackData(NiPointer<BGSAttackData> & arspAttackData) const;
    void SetDefaultDataRace(TESRace *);
    TESRace *QDefaultDataRace() const { return pDefaultDataRace; }
    unsigned int QAttackDataCount() const { return AttackDataMap.QSize(); }
    static BGSAttackDataMap * GetAttackDataMap(TESForm * apForm);
    BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage> >, 8> >::ConstIterator Begin() const;
    BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage> >, 8> >::ConstIterator End() const;
    void GetNextAttackData(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage> >, 8> >::ConstIterator &, BSFixedString &, NiPointer<BGSAttackData> &) const;
    void GetNextAttackData(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage> >, 8> >::ConstIterator & arIterator, NiPointer<BGSAttackData> & arspAttackData) const;
    static BGSAttackDataMap::ATTACK_TYPE CheckAttackEvent(const char * apEvent);
protected:
    BSTHashMap<BSFixedString, NiPointer<BGSAttackData>, BSTDefaultScatterTable> AttackDataMap;  // 0x10
    TESRace * pDefaultDataRace;  // 0x40
};
