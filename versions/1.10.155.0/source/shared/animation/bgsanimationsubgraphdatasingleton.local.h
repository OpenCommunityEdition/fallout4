#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"

class BGSKeyword;
class BSFixedString;
class BSTArrayHeapAllocator;
class IKeywordFormBase;
class IRaceSubGraphDataFunctor;
class RaceSubGraphData;
class SubGraphDataArray;
struct BSTObjectArenaScrapAlloc;
struct SubGraphData;
struct SubgraphIdentifier;
template <class T, class U, int V> class BSTObjectArena;
template <class T> class BSScrapArray;

class SubGraphDataArray : public BSTArray<SubGraphData, BSTArrayHeapAllocator> {
public:
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorKeywordCountStartIndexA;  // 0x18
};

class RaceSubGraphData {
    RaceSubGraphData(const RaceSubGraphData & aOwnedRace);
public:
    RaceSubGraphData(unsigned int aOwnedRace);
    ~RaceSubGraphData();
    bool AddData(const unsigned int aAddingRaceFormIDC, const BGSAnimationSubGraphDataSingleton::Role & areRole, const BSScrapArray<const BGSKeyword *> & arActorKeywordA, const BSScrapArray<const BGSKeyword *> & arTargetKeywordA, bool abFirst, const BSFixedString & arGraphName, const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & arAnimationPathA);
    void RemoveData(const unsigned int aAddingRaceFormIDC, const SubGraphData & arData);
    void RemoveDataForRace(const unsigned int aAddingRaceFormToRemoveIDC);
    void InitializeData();
    const SubGraphDataArray & GetSubGraphDataArray(BGSAnimationSubGraphDataSingleton::Role aeRole, bool abFirst) const;
    SubGraphDataArray & GetSubGraphDataArray(BGSAnimationSubGraphDataSingleton::Role aeRole, bool abFirst);
    bool GetBestMatch(const BGSAnimationSubGraphDataSingleton::Role & areRole, const IKeywordFormBase & arActor, const BSScrapArray<const IKeywordFormBase *> & arTargetA, bool abFirst, SubgraphIdentifier & arIdentifier, BSFixedString & arGraphName, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & arAnimationPathA) const;
    bool HasSubGraphData(const BGSAnimationSubGraphDataSingleton::Role & areRole, bool abFirst) const;
    bool HasSubGraphData(const BGSAnimationSubGraphDataSingleton::Role & areRole, const IKeywordFormBase & arActor, const BSScrapArray<const IKeywordFormBase *> & arTargetA, bool abFirst) const;
    const SubGraphData * RetrieveDataFromIdentifier(const SubgraphIdentifier & arIdentifier) const;
    void ForEachData(BGSAnimationSubGraphDataSingleton::Role aeRole, bool abFirst, IRaceSubGraphDataFunctor & arFunctor) const;
    void ForEachData(unsigned int aAddedRaceFilterID, IRaceSubGraphDataFunctor & arFunctor) const;
    void ForEachData(IRaceSubGraphDataFunctor & arFunctor) const;
    unsigned int QOwnedRace() const;
    void SetOwnedRace(const unsigned int aOwnerRaceC);
    unsigned short GetOrCreateAddingRaceIndex(const unsigned int aAddingRaceIDC);
    bool QInUse() const;
    void IncrementUseCount();
    void DecrementUseCount();
private:
    RaceSubGraphData & operator=(const RaceSubGraphData &);
    SubGraphDataArray SubGraphDataArrayA[10];  // 0x0
    BSTSmallArray<unsigned int, 2> OwnedRaceA;  // 0x1e0
    unsigned char ucUseCount;  // 0x1f8
#ifdef BETAVERSION
public:
    void RemapSubgraphData(const unsigned int aOriginalRaceFormID, const unsigned int aNewRaceFormID);
#endif
};

namespace {

enum RANK {
    RANK_GENDER = 1,
    RANK_ARCHETYPE,
};

}  // namespace
