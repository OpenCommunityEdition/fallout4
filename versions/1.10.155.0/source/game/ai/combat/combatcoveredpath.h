#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#ifdef BETAVERSION
class CombatCoveredPathDebugData;
class CombatDebugText;
#endif

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSPathingLocation;
class BSPathingRequest;
class BSPathingSolution;
class BSTArrayHeapAllocator;
class CombatAimController;
class CombatCoverLocation;
class CombatCoverSearch;
class CombatCoverSearchDebugData;
class CombatCoverSearchResult;
class CombatCoveredPathParameters;
class CombatNavmeshSearch;
class CombatPath;
class CombatPathBuilder;
class CombatPathingGoalPolicyCovered;
class CombatPathingRequest;
class CombatPathingRequestCovered;
class CombatPathingSearchPolicyStandard;
class CombatSuppressiveFireBehavior;
class CombatSuppressiveFireRequest;
class NiPoint3;
template <class T, class U> struct BSTTuple;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class CombatFlagsT;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class CombatCoveredPath : public CombatPath {
public:
    enum FLAGS {
        DISABLE = 0x400,
        INVESTIGATE = 0x800,
        STAND = 0x1000,
        IN_COVER = 0x2000,
        DERIVED_FLAG_START = 0x400,
    };
    CombatCoveredPath(Actor * apActor, CombatFlagsT<__int64> aParameters);
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void SetSpeed(float aeSpeed);
    virtual void SetSpeed(CombatPath::SPEED aeSpeed);
    virtual void SetAccelerationDecelerationMult(float afAccelerationMult, float afDecelerationMult);
    virtual bool GetPathDestination(BSPathingLocation & arDestination) const;
    virtual bool GetPathDistance(float & arfPathDistance) const;
    virtual bool CheckFinalPathSegment() const;
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText & arDebugText) const;
#endif
    const NiPointer<CombatPath> & QCoveredPath() const { return spCoveredPath; }
    void ProcessEvent(CombatSuppressiveFireRequest & arRequest);
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatCoveredPath");
        return uiclassType;
    }
protected:
    void UpdateCover();
    void UpdateCoveredPath();
    void UpdateQueuedPath();
    bool CreateCoveredPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspPath);
    bool StartCoveredPath();
    bool StartQueuedPath();
    void BeginPath();
    void Repath();
    void RetryPath();
    void LeaveCoverLocation();
    bool ShouldPeek(Actor * apActor) const;
    NiPoint3 CalculateAimLocation(const NiPoint3 & arLocation) const;
    bool RequestSuppressiveFire(NiPointer<CombatSuppressiveFireBehavior> & arspBehavior) const;
    void SetStates(CombatPath::STATE aeState, CombatPath::STATE aeInternalState);
    CombatPath::STATE QInternalState() const { return eInternalState; }
    bool IsInCover() const;
    CombatPath::STATE eInternalState;  // 0x40
    NiPointer<CombatPath> spCoveredPath;  // 0x48
    NiPointer<CombatCoverLocation> spCoverLocation;  // 0x50
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;  // 0x58
    NiPointer<CombatAimController> spAimController;  // 0x60
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;  // 0x68
    AITimer CoverTimer;  // 0x70
};

class CombatCoveredPathParameters {
public:
    CombatCoveredPathParameters() : fAdvanceDistance(0.0f), fStopDistance(0.0f), fActorHeading(0.0f), uiCoverKey(0) {}
    CombatCoveredPathParameters(float afAdvanceDistance, float afStopDistance, float afActorHeading, unsigned int auiCoverKey)
        : fAdvanceDistance(afAdvanceDistance), fStopDistance(afStopDistance), fActorHeading(afActorHeading), uiCoverKey(auiCoverKey) {}
    float QAdvanceDistance() const { return fAdvanceDistance; }
    float QStopDistance() const { return fStopDistance; }
    float QActorHeading() const { return fActorHeading; }
    unsigned int QCoverKey() const { return uiCoverKey; }
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    float fAdvanceDistance;  // 0x0
    float fStopDistance;  // 0x4
    float fActorHeading;  // 0x8
    unsigned int uiCoverKey;  // 0xc
};

class CombatPathRequestCovered : public CombatPathRequest<CombatPathingRequestCovered> {
public:
    CombatPathRequestCovered(CombatCoverSearch * apCoverSearch, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspPath, const CombatCoveredPathParameters & arParameters);
    CombatPathRequestCovered();
    void SetupRequest(CombatPath *);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    static const char *GetRequestType() { return "CoveredPath"; }

    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CoveredPath");
        return uiclassType;
    }
protected:
    NiPointer<CombatCoverSearch> spCoverSearch;  // 0x8
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;  // 0x10
    CombatCoveredPathParameters Parameters;  // 0x18
};

class CombatPathingRequestCovered : public CombatPathingRequest {
public:
    typedef CombatPathingGoalPolicyCovered GoalPolicy;
    typedef CombatPathingSearchPolicyStandard SearchPolicy;
    CombatPathingRequestCovered();
    virtual CombatPathBuilder * CreateBuilder(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspSolution);
    virtual bool SetupSearch(CombatNavmeshSearch * apSearch);
    virtual void FinishedSearch(CombatNavmeshSearch * apSearch);
    virtual void FinishedBuilding(CombatPathBuilder * apPathBuilder);
    void SetData(CombatCoverSearch * apCoverSearch, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspPath, const CombatCoveredPathParameters & arParameters);
    const NiPointer<CombatCoverSearch> & QCoverSearch() const { return spCoverSearch; }
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & QPath() const { return spPath; }
    const CombatCoveredPathParameters & QParameters() const { return Parameters; }
    void SetPathNode(unsigned int auiPathNode) { uiPathNode = auiPathNode; }
    unsigned int QPathNode() const { return uiPathNode; }
    virtual void CopyTo(BSPathingRequest * apRequest) const;
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingRequestCovered");
        return uiclassType;
    }
protected:
    NiPointer<CombatCoverSearch> spCoverSearch;  // 0x168
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;  // 0x170
    CombatCoveredPathParameters Parameters;  // 0x178
    unsigned int uiPathNode;  // 0x188
#ifdef BETAVERSION
    NiPointer<CombatCoveredPathDebugData> spCoveredPathDebugData;  // 0x1a0
#endif
};

class CombatPathBuilderCovered : public CombatPathBuilder {
public:
    CombatPathBuilderCovered(const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspSolution);
protected:
    virtual void BuildPathStep();
    virtual CombatNavmeshSearch * CreateNavmeshSearch();
};

class CombatCoveredPathDebugData : public CombatObject {
public:
    typedef BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> > CoverSearchData;
    CombatCoveredPathDebugData(const BSFixedString & arName = BSFixedString::QEmptyString());
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatCoveredPathDebugData");
        return uiclassType;
    }

#ifdef BETAVERSION
    void AddCoverSearchData(unsigned int auiPathIndex, CombatCoverSearchDebugData *apCoverSearchDebugData);
    bool GetFailed() const;
    void SetPath(const BSTSmartPointer<BSPathingSolution> &arspPath) { spPath = arspPath; }
    unsigned int QCoverSearchDataCount() const { return CoverSearchDataArray.QSize(); }
    const NiPointer<CombatCoverSearchDebugData> &QCoverSearchDebugData(unsigned int auiIndex) const { return CoverSearchDataArray.GetAt(auiIndex).Second; }
    unsigned int QCoverSearchDataPathIndex(unsigned int auiIndex) const { return CoverSearchDataArray.GetAt(auiIndex).First; }
    const BSFixedString &QName() const { return Name; }
#endif

protected:
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;  // 0x10
    BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> >, BSTArrayHeapAllocator> CoverSearchDataArray;  // 0x18
    BSFixedString Name;  // 0x30
#ifdef BETAVERSION
public:
    const BSTSmartPointer<BSPathingSolution> &QPath() const;
#endif
};
