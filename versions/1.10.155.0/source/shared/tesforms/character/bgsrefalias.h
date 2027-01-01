#pragma once
#include "bsmain/bspointerhandle.h"
#include "shared/tesforms/character/bgsbasealias.h"

class BGSKeyword;
class BGSKeywordForm;
class BGSLocationRefType;
class BGSMessage;
class BGSOverridePackCollection;
class BGSRefAlias;
class BGSVoiceType;
class BSFixedString;
class BSTArrayHeapAllocator;
class SpellItem;
class TESBoundObject;
class TESCondition;
class TESContainer;
class TESFaction;
class TESFile;
class TESForm;
class TESLevItem;
class TESNPC;
class TESObjectREFR;
class TESPackage;
class TESQuest;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTTuple;
template <int T, int U> class BSUntypedPointerHandle;

class BGSRefAlias : public BGSBaseAlias {
public:
    enum FILL_TYPE {
        CONDITIONS,
        FORCED,
        FROMALIAS,
        FROMEVENT,
        CREATED,
        FROMEXTERNAL,
        UNIQUEACTOR,
        NEARALIAS,
    };
    enum FLAGS {
        CREATE_IN = -2147483648,
    };
    struct ForcedFillData {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hForcedRef;  // 0x0
    };
    struct FromAliasFillData {
        unsigned int uiForcedFromAlias;  // 0x0
        BGSLocationRefType * pForcedRefType;  // 0x8
    };
    struct NearAliasFillData {
        enum NEARFILLTYPE {
            LINKEDCHILDREN,
            LINKEDPARENTS,
        };
        unsigned __int64 uiNearAlias;  // 0x0
        unsigned __int64 uiNearFillType;  // 0x8
    };
    struct FromEventFillData {
        unsigned __int64 uiForcedFromEvent;  // 0x0
        unsigned __int64 uiForcedEventData;  // 0x8
    };
    struct CreatedFillData {
        TESBoundObject * pCreateObject;  // 0x0
        unsigned __int64 uiCreateAtAlias;  // 0x8
        unsigned __int64 uiCreateLevelMod;  // 0x10
    };
    struct FromExternalFillData {
        TESQuest * pExternalQuest;  // 0x0
        unsigned __int64 uiExternalAlias;  // 0x8
    };
    struct UniqueActorFillData {
        TESNPC * pUniqueActor;  // 0x0
    };
    struct ConditionalFillData {
        unsigned __int64 uiClosestAliasID;  // 0x0
    };
    struct GenericFillData {
        GenericFillData();
        unsigned __int64 iData1;  // 0x0
        unsigned __int64 iData2;  // 0x8
        unsigned __int64 iData3;  // 0x10
    };
    BGSRefAlias(TESQuest * apQuest, unsigned int aiID, const BSFixedString & aName);
    BGSRefAlias(TESQuest * apQuest, unsigned int aiID);
    BGSRefAlias();
    virtual ~BGSRefAlias();
    static void KillSDM();
    static const BGSRefAlias * IsRefAlias(const BGSBaseAlias * apBase);
    static BGSRefAlias * IsRefAlias(BGSBaseAlias * apBase);
    void ApplyToRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, bool abRecalc) const;
    void RemoveFromRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetLinkedRef(BGSKeyword * apKeyword) const;
    virtual bool Load(TESFile * apFile);
    virtual void InitItem(TESForm * apOwner);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QForcedRef() const;
    unsigned int QForcedFromAlias() const;
    BGSLocationRefType * QForcedRefType() const;
    unsigned int QForcedFromEvent() const;
    unsigned int QFromNearAlias() const;
    bool QFromNearAliasLinkedChildren() const;
    bool QFromNearAliasLinkedParents() const;
    unsigned int QForcedEventData() const;
    bool QRunOnAllEventRefs() const;
    TESBoundObject * QCreateObject() const;
    unsigned int QCreateAtAliasRaw() const;
    unsigned int QCreateAtAlias() const;
    bool QCreateInFlag() const;
    unsigned int QCreateLevelMod() const;
    virtual TESQuest * QExternalQuest() const;
    virtual void ClearExternalQuest();
    unsigned int QExternalAlias() const;
    TESNPC * QUniqueActor() const;
    unsigned int QClosestToAlias() const;
    TESCondition * QAliasConditions() const;
    virtual const BSFixedString & QType() const;
    bool HasKeyword(const BGSKeyword * apKeyword) const;
    const BSTArray<TESPackage *, BSTArrayHeapAllocator> * QAliasPackageArray() const;
    const BSTArray<SpellItem *, BSTArrayHeapAllocator> * QAliasSpellArray() const;
    BGSMessage * QDisplayName() const;
    const BGSOverridePackCollection * QAliasOverridePackageData() const;
    const BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSTArrayHeapAllocator> * QLinkedAliasArray() const;
    TESLevItem * GetDeathItem() const;
    BGSVoiceType * GetForcedVoiceType() const;
    virtual void UpdateFromExternalAlias() const;
    virtual BGSBaseAlias * GetLinkedAlias() const;
protected:
    void SetDeathItem(TESLevItem * apItem);
    void SetForcedVoiceType(BGSVoiceType * apVoice);
    const BGSRefAlias::ForcedFillData * QForcedFillData() const;
    BGSRefAlias::ForcedFillData * QForcedFillData();
    const BGSRefAlias::FromAliasFillData * QFromAliasFillData() const;
    BGSRefAlias::FromAliasFillData * QFromAliasFillData();
    const BGSRefAlias::NearAliasFillData * QNearAliasFillData() const;
    BGSRefAlias::NearAliasFillData * QNearAliasFillData();
    const BGSRefAlias::FromEventFillData * QFromEventFillData() const;
    BGSRefAlias::FromEventFillData * QFromEventFillData();
    const BGSRefAlias::CreatedFillData * QCreatedFillData() const;
    BGSRefAlias::CreatedFillData * QCreatedFillData();
    const BGSRefAlias::FromExternalFillData * QFromExternalFillData() const;
    BGSRefAlias::FromExternalFillData * QFromExternalFillData();
    const BGSRefAlias::UniqueActorFillData * QUniqueActorFillData() const;
    BGSRefAlias::UniqueActorFillData * QUniqueActorFillData();
    const BGSRefAlias::ConditionalFillData * QConditionalFillData() const;
    BGSRefAlias::ConditionalFillData * QConditionalFillData();
public:
    static const unsigned int uiTypeID;
protected:
    static BSFixedString Type;
    static BSFixedString CollType;
    static BSTHashMap<const BGSRefAlias *, TESContainer *, BSTDefaultScatterTable> AllContainersMap;
    static BSTHashMap<const BGSRefAlias *, BSTArray<SpellItem *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> AllSpellArraysMap;
    static BSTHashMap<const BGSRefAlias *, BSTArray<TESFaction *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> AllFactionArraysMap;
    static BSTHashMap<const BGSRefAlias *, BSTArray<TESPackage *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> AllPackageArraysMap;
    static BSTHashMap<const BGSRefAlias *, BGSKeywordForm *, BSTDefaultScatterTable> AllKeywordDataMap;
    static BSTHashMap<const BGSRefAlias *, BGSMessage *, BSTDefaultScatterTable> AllDisplayNamesMap;
    static BSTHashMap<const BGSRefAlias *, BGSOverridePackCollection *, BSTDefaultScatterTable> AllOverridePacksMap;
    static BSTHashMap<const BGSRefAlias *, BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> AllLinkedAliasAMap;
    BGSRefAlias::GenericFillData FillData;  // 0x28
    TESCondition * pConditions;  // 0x40
};
