#pragma once
#include "bscore/bsthashmap.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "bscore/bsttuple.h"
#include "bscore/bstscattertable.h"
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

template <>
struct BSTScatterTableDefaultHashPolicy<const BGSRefAlias *> {
    BSTScatterTableDefaultHashPolicy() {}
    ~BSTScatterTableDefaultHashPolicy() {}
    // Forms are big and aligned: the address itself is the hash.
    unsigned int Hash(const BGSRefAlias *apKey) const { return static_cast<unsigned int>(reinterpret_cast<size_t>(apKey) >> 3); }
};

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
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hForcedRef;
    };
    struct FromAliasFillData {
        unsigned int uiForcedFromAlias;
        BGSLocationRefType *pForcedRefType;
    };
    struct NearAliasFillData {
        enum NEARFILLTYPE {
            LINKEDCHILDREN,
            LINKEDPARENTS,
        };
        unsigned __int64 uiNearAlias;
        unsigned __int64 uiNearFillType;
    };
    struct FromEventFillData {
        unsigned __int64 uiForcedFromEvent;
        unsigned __int64 uiForcedEventData;
    };
    struct CreatedFillData {
        TESBoundObject *pCreateObject;
        unsigned __int64 uiCreateAtAlias;
        unsigned __int64 uiCreateLevelMod;
    };
    struct FromExternalFillData {
        TESQuest *pExternalQuest;
        unsigned __int64 uiExternalAlias;
    };
    struct UniqueActorFillData {
        TESNPC *pUniqueActor;
    };
    struct ConditionalFillData {
        unsigned __int64 uiClosestAliasID;
    };
    struct GenericFillData {
        GenericFillData() : iData1(0), iData2(0), iData3(0) {}
        unsigned __int64 iData1;
        unsigned __int64 iData2;
        unsigned __int64 iData3;
    };
    BGSRefAlias(TESQuest *apQuest, unsigned int aiID, const BSFixedString &aName);
    BGSRefAlias(TESQuest *apQuest, unsigned int aiID);
    BGSRefAlias();
    virtual ~BGSRefAlias();
    static void KillSDM();
    static const BGSRefAlias *IsRefAlias(const BGSBaseAlias *apBase) {
        const BGSRefAlias *palias = 0;
        if (apBase && (apBase->QType() == Type || apBase->QType() == CollType))
            palias = static_cast<const BGSRefAlias *>(apBase);
        return palias;
    }
    static BGSRefAlias *IsRefAlias(BGSBaseAlias *apBase) {
        BGSRefAlias *palias = 0;
        if (apBase && (apBase->QType() == Type || apBase->QType() == CollType))
            palias = static_cast<BGSRefAlias *>(apBase);
        return palias;
    }
    void ApplyToRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, bool abRecalc) const;
    void RemoveFromRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetLinkedRef(BGSKeyword *apKeyword) const;
    virtual bool Load(TESFile *apFile);
    virtual void InitItem(TESForm *apOwner);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QForcedRef() const { return eFillType == FORCED ? reinterpret_cast<const ForcedFillData *>(&FillData)->hForcedRef : BSPointerHandle<TESObjectREFR>(); }
    unsigned int QForcedFromAlias() const { return eFillType == FROMALIAS ? reinterpret_cast<const FromAliasFillData *>(&FillData)->uiForcedFromAlias : uiInvalidAliasIDC; }
    BGSLocationRefType *QForcedRefType() const { return eFillType == FROMALIAS ? reinterpret_cast<const FromAliasFillData *>(&FillData)->pForcedRefType : 0; }
    unsigned int QForcedFromEvent() const { return eFillType == FROMEVENT ? static_cast<unsigned int>(reinterpret_cast<const FromEventFillData *>(&FillData)->uiForcedFromEvent) : uiInvalidAliasIDC; }
    unsigned int QFromNearAlias() const { return eFillType == NEARALIAS ? static_cast<unsigned int>(reinterpret_cast<const NearAliasFillData *>(&FillData)->uiNearAlias) : uiInvalidAliasIDC; }
    bool QFromNearAliasLinkedChildren() const { return eFillType == NEARALIAS ? reinterpret_cast<const NearAliasFillData *>(&FillData)->uiNearFillType == NearAliasFillData::LINKEDCHILDREN : false; }
    bool QFromNearAliasLinkedParents() const { return eFillType == NEARALIAS ? reinterpret_cast<const NearAliasFillData *>(&FillData)->uiNearFillType == NearAliasFillData::LINKEDPARENTS : false; }
    unsigned int QForcedEventData() const { return eFillType == FROMEVENT ? static_cast<unsigned int>(reinterpret_cast<const FromEventFillData *>(&FillData)->uiForcedEventData) : uiInvalidAliasIDC; }
    bool QRunOnAllEventRefs() const { return QForcedEventData() == 0x7FFFFFFF; }
    TESBoundObject *QCreateObject() const { return eFillType == CREATED ? reinterpret_cast<const CreatedFillData *>(&FillData)->pCreateObject : 0; }
    unsigned int QCreateAtAliasRaw() const { return eFillType == CREATED ? static_cast<unsigned int>(reinterpret_cast<const CreatedFillData *>(&FillData)->uiCreateAtAlias) : uiInvalidAliasIDC; }
    unsigned int QCreateAtAlias() const { return eFillType == CREATED ? static_cast<unsigned int>(reinterpret_cast<const CreatedFillData *>(&FillData)->uiCreateAtAlias) & ~CREATE_IN : uiInvalidAliasIDC; }
    bool QCreateInFlag() const {
        unsigned int uicreatealias = QCreateAtAliasRaw();
        return uicreatealias != uiInvalidAliasIDC && (uicreatealias & CREATE_IN) != 0;
    }
    unsigned int QCreateLevelMod() const { return eFillType == CREATED ? static_cast<unsigned int>(reinterpret_cast<const CreatedFillData *>(&FillData)->uiCreateLevelMod) : 0; }
    virtual TESQuest *QExternalQuest() const { return eFillType == FROMEXTERNAL ? reinterpret_cast<const FromExternalFillData *>(&FillData)->pExternalQuest : 0; }
    virtual void ClearExternalQuest() {
        if (eFillType == FROMEXTERNAL)
            reinterpret_cast<FromExternalFillData *>(&FillData)->pExternalQuest = 0;
    }
    unsigned int QExternalAlias() const { return eFillType == FROMEXTERNAL ? static_cast<unsigned int>(reinterpret_cast<const FromExternalFillData *>(&FillData)->uiExternalAlias) : uiInvalidAliasIDC; }
    TESNPC *QUniqueActor() const { return eFillType == UNIQUEACTOR ? reinterpret_cast<const UniqueActorFillData *>(&FillData)->pUniqueActor : 0; }
    unsigned int QClosestToAlias() const { return eFillType == CONDITIONS ? static_cast<unsigned int>(reinterpret_cast<const ConditionalFillData *>(&FillData)->uiClosestAliasID) : uiInvalidAliasIDC; }
    TESCondition *QAliasConditions() const { return pConditions; }
    virtual const BSFixedString &QType() const { return Type; }
    bool HasKeyword(const BGSKeyword *apKeyword) const {
        BGSKeywordForm *pKeywordData = 0;
        AllKeywordDataMap.GetAt(this, pKeywordData);
        return pKeywordData ? pKeywordData->HasKeyword(apKeyword, 0) : false;
    }
    const BSTArray<TESPackage *, BSTArrayHeapAllocator> *QAliasPackageArray() const {
        BSTArray<TESPackage *, BSTArrayHeapAllocator> *pPackageA = 0;
        AllPackageArraysMap.GetAt(this, pPackageA);
        return pPackageA;
    }
    const BSTArray<SpellItem *, BSTArrayHeapAllocator> *QAliasSpellArray() const {
        BSTArray<SpellItem *, BSTArrayHeapAllocator> *pSpellA = 0;
        AllSpellArraysMap.GetAt(this, pSpellA);
        return pSpellA;
    }
    BGSMessage *QDisplayName() const {
        BGSMessage *pDisplayName = 0;
        AllDisplayNamesMap.GetAt(this, pDisplayName);
        return pDisplayName;
    }
    const BGSOverridePackCollection *QAliasOverridePackageData() const {
        BGSOverridePackCollection *pPackData = 0;
        AllOverridePacksMap.GetAt(this, pPackData);
        return pPackData;
    }
    const BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSTArrayHeapAllocator> *QLinkedAliasArray() const {
        BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSTArrayHeapAllocator> *pLinkedAliasA = 0;
        AllLinkedAliasAMap.GetAt(this, pLinkedAliasA);
        return pLinkedAliasA;
    }
    TESLevItem *GetDeathItem() const;
    BGSVoiceType *GetForcedVoiceType() const;
    virtual void UpdateFromExternalAlias() const;
    virtual BGSBaseAlias *GetLinkedAlias() const;
protected:
    void SetDeathItem(TESLevItem *apItem);
    void SetForcedVoiceType(BGSVoiceType *apVoice);
    const BGSRefAlias::ForcedFillData *QForcedFillData() const {
        return eFillType == FORCED ? reinterpret_cast<const ForcedFillData *>(&FillData) : 0;
    }
    BGSRefAlias::ForcedFillData *QForcedFillData() { return eFillType == FORCED ? reinterpret_cast<ForcedFillData *>(&FillData) : 0; }
    const BGSRefAlias::FromAliasFillData *QFromAliasFillData() const {
        return eFillType == FROMALIAS ? reinterpret_cast<const FromAliasFillData *>(&FillData) : 0;
    }
    BGSRefAlias::FromAliasFillData *QFromAliasFillData() { return eFillType == FROMALIAS ? reinterpret_cast<FromAliasFillData *>(&FillData) : 0; }
    const BGSRefAlias::NearAliasFillData *QNearAliasFillData() const {
        return eFillType == NEARALIAS ? reinterpret_cast<const NearAliasFillData *>(&FillData) : 0;
    }
    BGSRefAlias::NearAliasFillData *QNearAliasFillData() { return eFillType == NEARALIAS ? reinterpret_cast<NearAliasFillData *>(&FillData) : 0; }
    const BGSRefAlias::FromEventFillData *QFromEventFillData() const {
        return eFillType == FROMEVENT ? reinterpret_cast<const FromEventFillData *>(&FillData) : 0;
    }
    BGSRefAlias::FromEventFillData *QFromEventFillData() { return eFillType == FROMEVENT ? reinterpret_cast<FromEventFillData *>(&FillData) : 0; }
    const BGSRefAlias::CreatedFillData *QCreatedFillData() const {
        return eFillType == CREATED ? reinterpret_cast<const CreatedFillData *>(&FillData) : 0;
    }
    BGSRefAlias::CreatedFillData *QCreatedFillData() { return eFillType == CREATED ? reinterpret_cast<CreatedFillData *>(&FillData) : 0; }
    const BGSRefAlias::FromExternalFillData *QFromExternalFillData() const {
        return eFillType == FROMEXTERNAL ? reinterpret_cast<const FromExternalFillData *>(&FillData) : 0;
    }
    BGSRefAlias::FromExternalFillData *QFromExternalFillData() { return eFillType == FROMEXTERNAL ? reinterpret_cast<FromExternalFillData *>(&FillData) : 0; }
    const BGSRefAlias::UniqueActorFillData *QUniqueActorFillData() const {
        return eFillType == UNIQUEACTOR ? reinterpret_cast<const UniqueActorFillData *>(&FillData) : 0;
    }
    BGSRefAlias::UniqueActorFillData *QUniqueActorFillData() { return eFillType == UNIQUEACTOR ? reinterpret_cast<UniqueActorFillData *>(&FillData) : 0; }
    const BGSRefAlias::ConditionalFillData *QConditionalFillData() const {
        return eFillType == CONDITIONS ? reinterpret_cast<const ConditionalFillData *>(&FillData) : 0;
    }
    BGSRefAlias::ConditionalFillData *QConditionalFillData() { return eFillType == CONDITIONS ? reinterpret_cast<ConditionalFillData *>(&FillData) : 0; }
public:
    // Calls arFunctor(keyword, reference) for the aliases that this one is linked to.
    template <class Functor>
    BSContainer::ForEachResult ForEachLinkedRef(const Functor &arFunctor) const {
        const BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSTArrayHeapAllocator> *pLinkedAliasA = QLinkedAliasArray();
        if (pLinkedAliasA) {
            return pLinkedAliasA->ForEach([&](const BSTTuple<BGSKeyword *, unsigned int> &arLinkedAlias) -> BSContainer::ForEachResult {
                return arFunctor(arLinkedAlias.First, QOwningQuest()->GetAliasedRef(arLinkedAlias.Second));
            });
        }
        return BSContainer::Continue;
    }

    template <class Functor>
    void ForEachKeyword(const Functor &arFunc) const {
        BGSKeywordForm *pKeywordData = 0;
        AllKeywordDataMap.GetAt(this, pKeywordData);
        if (pKeywordData)
            pKeywordData->ForEachKeyword(arFunc);
    }
public:
    static const unsigned int uiTypeID = 161;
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
    BGSRefAlias::GenericFillData FillData;
    TESCondition *pConditions;
};
