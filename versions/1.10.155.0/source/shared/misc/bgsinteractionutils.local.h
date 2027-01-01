#pragma once
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bssystem/bsfixedstring.h"
#include "shared/animation/animationeventlookupsingleton.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"
#include "shared/tesforms/character/tesnpcdef.h"

class BGSKeyword;
class BSFurnitureMarker;
class IKeywordFormBase;
class InteractionCombatDataCollectFunctor;
class TESIdleForm;
class TESObjectREFR;
class TESRace;
struct CollectQualifyingIdlesHelperData;
struct CollectQualifyingSubgraphsHelperData;
struct ImportantEventData;
struct SubGraphData;
struct SubgraphIdentifier;
template <class T, int U> class BSTSmallArray;
template <class T> class BSScrapArray;
namespace InteractionUtils { struct InteractionCombatData; struct MarkerData; }

struct CollectQualifyingSubgraphsHelperData {
    CollectQualifyingSubgraphsHelperData(const SubgraphIdentifier & arIdentifier, const BSTSmallArray<const BGSKeyword *, 1> & arActorKeywordA, unsigned int auiMatchedKeywords);
    BSScrapArray<const BGSKeyword *> ActorKeywordA;  // 0x0
    SubgraphIdentifier Identifier;  // 0x20
    unsigned int uiMatchedKeywords;  // 0x28
};

struct CollectQualifyingIdlesHelperData {
    CollectQualifyingIdlesHelperData(const CollectQualifyingIdlesHelperData &);
    CollectQualifyingIdlesHelperData(const TESIdleForm & arIdleFormC, const BSFixedString & arGraphForIdentifierC, const BSFixedString & arDynamicAnimationFilenameC, const SubgraphIdentifier & arIdentifierC);
    CollectQualifyingIdlesHelperData & operator=(const CollectQualifyingIdlesHelperData &);
    const SubgraphIdentifier IdentifierC;  // 0x0
    const BSFixedString GraphForIdentifierC;  // 0x8
    const BSFixedString DynamicAnimationFilenameC;  // 0x10
    const TESIdleForm & rIdleFormC;  // 0x18
};

namespace `anonymous-namespace' {

class CollectQualifyingSubgraphsFunctor : public IRaceSubGraphDataFunctor {
    CollectQualifyingSubgraphsFunctor(const `anonymous-namespace'::CollectQualifyingSubgraphsFunctor &);
public:
    CollectQualifyingSubgraphsFunctor(const IKeywordFormBase *, const BSScrapArray<const IKeywordFormBase *> &, BSScrapArray<SubgraphIdentifier> &);
    bool QSuccess() const;
    void CollateData();
private:
    virtual BSContainer::ForEachResult ForEachOperator(const SubGraphData &);
    `anonymous-namespace'::CollectQualifyingSubgraphsFunctor & operator=(const `anonymous-namespace'::CollectQualifyingSubgraphsFunctor &);
    const IKeywordFormBase * pActor;  // 0x8
    BSScrapArray<const BGSKeyword *> ActorKeywordA;  // 0x10
    const BSScrapArray<const IKeywordFormBase *> & rTargetA;  // 0x30
    BSScrapArray<SubgraphIdentifier> & rSubGraphA;  // 0x38
    BSScrapArray<CollectQualifyingSubgraphsHelperData> CollectedData;  // 0x40
    unsigned int uiMaxActorKeywordMatch;  // 0x60
    bool bSuccess;  // 0x64
};

}  // namespace `anonymous-namespace'

class InteractionCombatDataCollectFunctor : public IAnimationEventDataForEachFunctor {
    InteractionCombatDataCollectFunctor(const InteractionCombatDataCollectFunctor &);
public:
    InteractionCombatDataCollectFunctor(const SubgraphIdentifier & arIdentifier, BSScrapArray<InteractionUtils::InteractionCombatData> & arCombatData);
    bool QSuccess() const;
private:
    virtual BSContainer::ForEachResult AnimationEventDataOperator(const ImportantEventData & arEventData);
    InteractionCombatDataCollectFunctor & operator=(const InteractionCombatDataCollectFunctor &);
    SubgraphIdentifier Identifier;  // 0x8
    BSScrapArray<InteractionUtils::InteractionCombatData> & rCombatData;  // 0x10
    bool bSuccess;  // 0x18
};

namespace `anonymous-namespace' {

struct CollectMarkerDataFunctor {
    CollectMarkerDataFunctor(const `anonymous-namespace'::CollectMarkerDataFunctor &);
    CollectMarkerDataFunctor(const TESObjectREFR &, const TESRace &, SEX, bool, bool, bool, TESObjectREFR &, BSScrapArray<InteractionUtils::MarkerData> &);
    BSContainer::ForEachResult operator()(unsigned int, const BSFurnitureMarker &);
    `anonymous-namespace'::CollectMarkerDataFunctor & operator=(const `anonymous-namespace'::CollectMarkerDataFunctor &);
    const TESObjectREFR & rInteractingRef;  // 0x0
    TESObjectREFR & rInteractionRef;  // 0x8
    const TESRace & rInteractingRace;  // 0x10
    SEX InteractingSex;  // 0x18
    BSScrapArray<InteractionUtils::MarkerData> & rMarkerDataA;  // 0x20
    bool bQueryFirst;  // 0x28
    bool bCollideWithPlayer;  // 0x29
    bool bEntering;  // 0x2a
};

}  // namespace `anonymous-namespace'
