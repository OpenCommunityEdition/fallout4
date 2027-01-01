#pragma once
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bssystem/bsfixedstring.h"

class BGSAnimationSubGraphDataSingleton;
class BGSKeyword;
class BSFixedString;
class BSTArrayHeapAllocator;
class IKeywordFormBase;
class IRaceSubGraphDataFunctor;
class RaceSubGraphData;
struct BSTObjectArenaScrapAlloc;
struct SubGraphData;
struct SubgraphIdentifier;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSScrapArray;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BGSAnimationSubGraphDataSingleton : public BSTSingletonSDM<BGSAnimationSubGraphDataSingleton, BSTSingletonSDMOpStaticBuffer> {
public:
    enum Role {
        SGR_MT,
        SGR_WEAPON,
        SGR_FURNITURE,
        SGR_IDLE,
        SGR_PIPBOY,
        SGR_COUNT,
    };
    BGSAnimationSubGraphDataSingleton();
    ~BGSAnimationSubGraphDataSingleton();
    bool AddSubGraphData(const unsigned int aOwningRaceFormIDC, const unsigned int aAddingRaceFormIDC, const BGSAnimationSubGraphDataSingleton::Role & areRole, const BSScrapArray<const BGSKeyword *> & arActorKeywordA, const BSScrapArray<const BGSKeyword *> & arTargetKeywordA, bool abFirst, const BSFixedString & arGraphName, const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & arAnimationPathA);
    void RemoveSubGraphData(const unsigned int aRaceFormID, const unsigned int aAddingRaceFormIDC, const SubGraphData & arSubGraphData);
    bool AddMatchedRace(unsigned int auiRaceFormID, unsigned int auiRaceToMatch);
    void ClearSubGraphData(const unsigned int aRaceFormIDC);
    void InitializeSubGraphData();
    bool GetMatchedSubGraphData(unsigned int auiRaceFormID, const BGSAnimationSubGraphDataSingleton::Role & areRole, const IKeywordFormBase & arRefr, const BSScrapArray<const IKeywordFormBase *> & arTargetA, bool abFirst, SubgraphIdentifier & arIdentifier, BSFixedString & arGraphName, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & arAnimationPathA) const;
    bool HasSubgraphData(unsigned int auiRaceFormID, const BGSAnimationSubGraphDataSingleton::Role & areRole, bool abFirst);
    bool HasSubgraphData(unsigned int auiRaceFormID, const BGSAnimationSubGraphDataSingleton::Role & areRole, const IKeywordFormBase & arRefr, const BSScrapArray<const IKeywordFormBase *> & arTargetA, bool abFirst);
    bool RetrieveSubGraphData(unsigned int auiRaceFormID, const SubgraphIdentifier & arIdentifier, SubGraphData & arSubgraphData) const;
    bool RetrieveSubGraphData(unsigned int auiRaceFormID, const SubgraphIdentifier & arIdentifier, BSFixedString & arGraphName, BSScrapArray<BSFixedString> & arAnimationPathA) const;
    bool RetrieveSubGraphData(unsigned int auiRaceFormID, const SubgraphIdentifier & arIdentifier, BSFixedString & arGraphName, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & arAnimationPathA) const;
    void ForEachDataOfRace(unsigned int auiRaceFormID, const BGSAnimationSubGraphDataSingleton::Role & areRole, bool abFirst, IRaceSubGraphDataFunctor & arFunctor) const;
    void ForEachDataOfRace(unsigned int aRaceFormID, unsigned int aAddedRaceFilterID, IRaceSubGraphDataFunctor & arFunctor) const;
    void ForEachDataOfRace(unsigned int auiRaceFormID, IRaceSubGraphDataFunctor & arFunctor) const;
private:
    unsigned int GetOrCreateSubGraphIndex(unsigned int auiRaceFormID, bool abShouldAddToMap);
    void RemoveRaceSubGraphDataUse(unsigned int auiIndex, unsigned int auiRaceFormID);
    const SubGraphData * RetrieveSubGraphDataHelper(unsigned int auiRaceFormID, const SubgraphIdentifier & arIdentifier) const;
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> RaceToSubGraphDataIndexMap;  // 0x8
    BSTArray<RaceSubGraphData, BSTArrayHeapAllocator> RaceSubGraphDataA;  // 0x38
    mutable BSReadWriteLock DataLock;  // 0x50
#ifdef BETAVERSION
public:
    void RemapSubgraphData(const unsigned int aOriginalRaceFormID, const unsigned int aNewRaceFormID);
#endif
};

struct SubGraphData {
    SubGraphData(const BGSAnimationSubGraphDataSingleton::Role & areRole, const BSScrapArray<const BGSKeyword *> & arActorKeywordA, const BSScrapArray<const BGSKeyword *> & arTargetKeywordA, const BSFixedString & arGraphName, const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & arAnimationPathA);
    SubGraphData(const SubGraphData & arCopy);
    SubGraphData();
    SubGraphData & operator=(const SubGraphData & arCopyData);
    SubgraphIdentifier Identifier;  // 0x0
    BSTSmallArray<const BGSKeyword *, 1> ActorKeywordA;  // 0x8
    BSTSmallArray<const BGSKeyword *, 1> TargetKeywordA;  // 0x20
    BSTSmallArray<BSFixedString, 1> AnimationPathA;  // 0x38
    BGSAnimationSubGraphDataSingleton::Role eRole;  // 0x50
    BSFixedString GraphName;  // 0x58
    unsigned int uiRank;  // 0x60
    unsigned int uiOrder;  // 0x64
    unsigned short OwnedRaceIndex;  // 0x68
    bool bFirst;  // 0x6a
};

class IRaceSubGraphDataFunctor {
    virtual BSContainer::ForEachResult ForEachOperator(const SubGraphData &) = 0;
    IRaceSubGraphDataFunctor(const IRaceSubGraphDataFunctor &);
public:
    IRaceSubGraphDataFunctor() {}
    BSContainer::ForEachResult operator()(const SubGraphData & arSubGraphData) { return ForEachOperator(arSubGraphData); }
private:
    IRaceSubGraphDataFunctor & operator=(const IRaceSubGraphDataFunctor &);
};
