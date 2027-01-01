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
    const BSFixedString & QEvent() const;
    float QDamageMult() const;
    float QAttackChance() const;
    SpellItem * QAttackSpell() const;
    float QAttackAngle() const;
    float QStrikeAngle() const;
    int QStaggerOffset() const;
    float QKnockdown() const;
    float QRecoveryTime() const;
    float QActionPointsMult() const;
    BGSKeyword * QAttackType() const;
    BGSEquipSlot * QWeaponEquipSlot() const;
    BGSEquipSlot * QRequiredEquipSlot() const;
    bool QFlag(BGSAttackData::FLAGS aeFlag) const;
    static bool GetAttackClipData(const InteractionUtils::InteractionCombatData & arAttackAnimation, float & arfHitFrameTime, NiPoint3 & arHitFrameTranslation, NiPoint3 & arClipTranslation);
    static bool GetAttackClipData(const char * apProjectName, const BSFixedString & arClipName, float & arfHitFrameTime, NiPoint3 & arHitFrameTranslation, NiPoint3 & arClipTranslation);
    static const NiPointer<BGSAttackData> & QNull();
protected:
    void SetEvent(const BSFixedString & arEvent);
    void SetDamageMult(float);
    void SetAttackChance(float);
    void SetAttackSpell(SpellItem * apSpell);
    void SetAttackAngle(float);
    void SetStrikeAngle(float);
    void SetStaggerOffset(int);
    void SetKnockdown(float);
    void SetRecoveryTime(float);
    void SetActionPointsMult(float);
    void SetAttackType(BGSKeyword * apAttackType);
    void SetFlag(BGSAttackData::FLAGS, bool);
    void SetWeaponEquipSlot(BGSEquipSlot * apWeaponEquipSlot);
    void SetRequiredEquipSlot(BGSEquipSlot * apRequiredEquipSlot);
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
    TESRace * QDefaultDataRace() const;
    unsigned int QAttackDataCount() const;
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
