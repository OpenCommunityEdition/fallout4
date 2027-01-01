#pragma once
#include <float.h>
#include <limits.h>
#include "bscore/bscrc32.h"
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#ifdef BETAVERSION
class CombatNavmeshSearchNode;
class CombatPathingDebugData;
struct BSFastNavmeshEdgeHandle;
template <class T, class U> class AStarNode;
#endif

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSPathingAvoidNode;
class BSPathingLocation;
class BSPathingRequest;
class BSPathingSolution;
class BSPathingStart;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class CombatNavmeshSearch;
class CombatPathBuilder;
class CombatPathingGoalPolicyMultiGoal;
class CombatPathingGoalPolicyStandard;
class CombatPathingLocationWeightedGoal;
class CombatPathingRequest;
class CombatPathingSearchPolicyStandard;
struct BSFastNavmeshTriLocation;
struct BSNavmeshEdgeHandle;
struct BSNavmeshTriLocation;
template <class T, class U> struct BSTTuple;
namespace CombatMathUtilities { class GenericShape; }

namespace CombatPathBuilderUtilities {
template <class Request> unsigned int GetBuilderType(Request *apRequest);
template <class Request>
CombatPathBuilder *CreateBuilder(Request *apRequest, const BSTSmartPointer<BSPathingSolution> &arspSolution);
}

// The locations that a path may use. A shape can also be there only to be preferred.
class CombatPathingSearchArea : public CombatObject, public CombatMathUtilities::ShapeCollection {
public:
    enum { PREFERRED_SHAPE = -128 };

    CombatPathingSearchArea() {}
    CombatPathingSearchArea(const CombatMathUtilities::GenericShape &arShape) { AddShape(arShape); }

    bool CheckLocation(const NiPoint3 &arLocation) const {
        CombatMathUtilities::Point point(arLocation);
        return ForEachShape([&](const CombatMathUtilities::Shape &arShape) -> BSContainer::ForEachResult {
            return arShape.QFlag(PREFERRED_SHAPE) || CombatMathUtilities::CheckIntersection(arShape,
                                 point) != arShape.QFlag(CombatMathUtilities::Shape::NEGATIVE)
                       ? BSContainer::Continue
                       : BSContainer::Stop;
        }) == BSContainer::Continue;
    }

    bool CheckLocation(const NiPoint3 &arLocation, float afRadius) const {
        CombatMathUtilities::Sphere sphere(arLocation, afRadius);
        return ForEachShape([&](const CombatMathUtilities::Shape &arShape) -> BSContainer::ForEachResult {
            return arShape.QFlag(PREFERRED_SHAPE) || CombatMathUtilities::CheckIntersection(arShape,
                                 sphere) != arShape.QFlag(CombatMathUtilities::Shape::NEGATIVE)
                       ? BSContainer::Continue
                       : BSContainer::Stop;
        }) == BSContainer::Continue;
    }

    bool CheckPreferredLocation(const NiPoint3 &arLocation, float afRadius) const {
        CombatMathUtilities::Sphere sphere(arLocation, afRadius);
        return ForEachShape([&](const CombatMathUtilities::Shape &arShape) -> BSContainer::ForEachResult {
            return !arShape.QFlag(PREFERRED_SHAPE) || CombatMathUtilities::CheckIntersection(arShape,
                                  sphere) == arShape.QFlag(CombatMathUtilities::Shape::NEGATIVE)
                       ? BSContainer::Continue
                       : BSContainer::Stop;
        }) == BSContainer::Stop;
    }

    CombatPathingSearchArea *Clone() const {
        CombatPathingSearchArea *pclone = new CombatPathingSearchArea;
        CopyTo(*pclone);
        return pclone;
    }

    virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathingSearchArea");
        return uiclassType;
    }
};

class CombatPathingRequest : public BSPathingRequest {
public:
    enum FLAGS {
        FINISHED = 1,
        BUILT,
        CURVED_PATH = 0x10000,
        DISABLE_STRAIGHT_PATH = 0x20000,
        DISABLE_SMOOTHING = 0x40000,
        DISABLE_UPDATING = 0x80000,
        FACE_DESTINATION = 0x100000,
        CHILD_PATH = 0x200000,
        DISABLE_ALTERNATE_PATH_START = 0x400000,
        RESTRICT_TO_LOADED_AREA = 0x800000,
        SEARCH_TYPE_OFFSET = 30,
        SEARCH_TYPE_MASK = 3,
        PARAM_MASK = -65536,
    };
    enum SEARCH_TYPE {
        SEARCH_NORMAL,
        SEARCH_TUNNEL,
        SEARCH_TUNNEL_RESTRICTED,
        SEARCH_TUNNEL_EXIT,
        SEARCH_TYPE_COUNT,
    };
    virtual bool SetupSearch(CombatNavmeshSearch *);
    virtual bool StartSearch(CombatNavmeshSearch *);
    virtual bool FinishSearch(CombatNavmeshSearch *);
    virtual void FinishedPath(const BSTSmartPointer<BSPathingSolution> &arspPath);
    virtual void FinishedSearch(CombatNavmeshSearch *apSearch);
    virtual void FinishedBuilding(CombatPathBuilder *apPathBuilder);
    virtual unsigned int GetBuilderType() const;
    virtual CombatPathBuilder *CreateBuilder(const BSTSmartPointer<BSPathingSolution> &);
    virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    bool QFlags(int aFlags) const { return Flags.CheckAll(aFlags); }
    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }
#ifdef BETAVERSION
    const NiPointer<CombatPathingDebugData> &QDebugData() const { return spDebugData; }
#endif
    CombatPathingRequest();
    virtual ~CombatPathingRequest();
    virtual bool UpdateRequest();
    bool QUpdating() const { return QFlag(BUILT); }
    bool QRepathing() const { return QUpdating() && QFlag(FINISHED); }
    bool QRebuilding() const { return QUpdating() && !QFlag(FINISHED); }
    float GetTargetHeight() const { return fTargetHeight; }
    void SetTargetHeight(float afValue) { fTargetHeight = afValue; }
    SEARCH_TYPE QSearchType() const { return static_cast<SEARCH_TYPE>(Flags.GetValue(SEARCH_TYPE_OFFSET, SEARCH_TYPE_MASK)); }
    void SetSearchType(SEARCH_TYPE aeSearchType) { Flags.SetValue(SEARCH_TYPE_OFFSET, SEARCH_TYPE_MASK, aeSearchType); }
    float QSearchRadius() const { return fSearchRadius; }
    void SetSearchRadius(float afRadius) { fSearchRadius = afRadius; }
    float QSearchDistance() const { return fSearchDistance; }
    void SetSearchDistance(float afDistance) { fSearchDistance = afDistance; }
    void SetActor(BSPointerHandle<Actor> ahActor) { hActor = ahActor; }
    BSPointerHandle<Actor> QActor() const { return hActor; }
    void AddAvoidNode(const BSPathingAvoidNode &arAvoidNode);
    float GetSpeed() const;
    virtual void CopyTo(BSPathingRequest *apRequest) const;
    static unsigned int GenerateClassType(const char *apString) {
        unsigned int uicrc = 0;
        BSCRC32::GenerateCRC(uicrc, apString);
        return uicrc;
    }
    void SetUpdatingPath(const BSTSmartPointer<BSPathingSolution> &arspPath);
    const BSTSmartPointer<BSPathingSolution> &QUpdatingPath() const { return spUpdatingPath; }
    bool CheckLocation(const NiPoint3 &arLocation) const {
        return !spSearchArea || spSearchArea->CheckLocation(arLocation, GetActorRadius());
    }
    bool CheckLocationBlocked(const NiPoint3 &arLocation, float afRadius) const;
    bool CheckGoalLocation(const NiPoint3 &arLocation, float afGoalRadius) const {
        return CheckLocation(arLocation) && !CheckLocationBlocked(arLocation, afGoalRadius);
    }
    bool CheckLocationPreferred(const NiPoint3 &arLocation) const {
        return spSearchArea && spSearchArea->CheckPreferredLocation(arLocation, GetActorRadius());
    }
    void AddAlternatePathStart(const BSPathingStart &arPathStart);
    void AddAlternatePathStarts(const BSTArray<BSPathingStart> &arPathStartArray);
    void AddSearchArea(const CombatPathingSearchArea *apSearchArea, unsigned short ausSearchAreaID);
    void AddSearchArea(const CombatMathUtilities::GenericShape &arShape, unsigned short ausSearchAreaID, bool abAddUnique);
    void AddPreferredSearchArea(const CombatMathUtilities::GenericShape &arShape, unsigned short ausSearchAreaID, bool abAddUnique);
    void RemoveSearchAreas(unsigned short ausSearchAreaID);
    void SetSearchArea(CombatPathingSearchArea *apSearchArea) { spSearchArea = apSearchArea; }
    const NiPointer<CombatPathingSearchArea> &QSearchArea() const { return spSearchArea; }
    virtual void Write(BSPathingStreamWrite &arStream) const;
    virtual void Read(BSPathingStreamRead &arStream);
protected:
    BSPointerHandle<Actor> hActor;
    CombatFlagsT<int> Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSTSmartPointer<BSPathingSolution> spUpdatingPath;
#ifdef BETAVERSION
    NiPointer<CombatPathingDebugData> spDebugData;
#endif
};

class CombatPathingRequestStandard : public CombatPathingRequest {
public:
    typedef CombatPathingGoalPolicyStandard GoalPolicy;
    typedef CombatPathingSearchPolicyStandard SearchPolicy;
    virtual unsigned int GetBuilderType() const { return CombatPathBuilderUtilities::GetBuilderType(this); }
    virtual CombatPathBuilder *CreateBuilder(const BSTSmartPointer<BSPathingSolution> &arspSolution) {
        return CombatPathBuilderUtilities::CreateBuilder(this, arspSolution);
    }
    virtual unsigned int GetType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingRequestStandard");
        return uiclassType;
    }
};

class CombatPathingRequestAdapter : public CombatPathingRequest {
public:
    CombatPathingRequestAdapter() {}
    CombatPathingRequestAdapter(BSPathingRequest *apRequest) {
        spRequest = BSTSmartPointer<BSPathingRequest>(apRequest);
        spRequest->BSPathingRequest::CopyTo(this);
    }
    BSPathingRequest *GetAdaptedRequest() { return spRequest.GetPtr(); }
    virtual void CopyTo(BSPathingRequest *apRequest) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingRequestAdapter");
        return uiclassType;
    }
    virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
protected:
    BSTSmartPointer<BSPathingRequest> spRequest;
};

class CombatPathingLocationGoal {
public:
    CombatPathingLocationGoal() : fRadius(0.0f) {}
    CombatPathingLocationGoal(const BSPathingLocation &arLocation, float afRadius) : Location(arLocation), fRadius(afRadius) {}
    BSPathingLocation Location;
    float fRadius;
};

class CombatPathingLocationWeightedGoal : public CombatPathingLocationGoal {
public:
    CombatPathingLocationWeightedGoal() : fCost(0.0f) {}
    CombatPathingLocationWeightedGoal(const BSPathingLocation &arLocation, float afRadius, float afCost)
        : CombatPathingLocationGoal(arLocation, afRadius), fCost(afCost) {}
    float fCost;
};

class CombatPathingRequestMultiGoal : public CombatPathingRequest {
public:
    typedef CombatPathingGoalPolicyMultiGoal GoalPolicy;
    typedef CombatPathingSearchPolicyStandard SearchPolicy;
    CombatPathingRequestMultiGoal() : uiChosenGoal(UINT_MAX) {}
    void AddGoal(const BSPathingLocation &arPathingLocation, float afRadius, float afCost) {
        GoalArray.Add(arPathingLocation, afRadius, afCost);
    }
    void SetGoalCost(unsigned int auiIndex, float afCost) { GoalArray[auiIndex].fCost = afCost; }
    unsigned int QChosenGoal() const { return uiChosenGoal; }
    virtual bool SetupSearch(CombatNavmeshSearch *apSearch);
    virtual bool StartSearch(CombatNavmeshSearch *apSearch);
    virtual bool FinishSearch(CombatNavmeshSearch *apSearch);
    virtual unsigned int GetBuilderType() const;
    virtual CombatPathBuilder *CreateBuilder(const BSTSmartPointer<BSPathingSolution> &arspSolution);
    virtual void CopyTo(BSPathingRequest *apRequest) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingRequestMultiGoal");
        return uiclassType;
    }
    virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
protected:
    BSTArray<CombatPathingLocationWeightedGoal> GoalArray;
    BSTArray<BSFastNavmeshTriLocation> GoalLocationArray;
    unsigned int uiChosenGoal;
};

class CombatPathingRequestBuilder {
public:
    bool BuildPath(const BSTSmartPointer<CombatPathingRequest> &arspRequest, const BSTSmartPointer<BSPathingSolution> &arspSolution) const;
};

class CombatPathingDebugData : public CombatObject {
public:
    struct PathData {
        BSTArray<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>> TriangleArray;
        BSTArray<BSNavmeshTriLocation> TrianglePathArray;
        BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char> >> GoalArray;
        BSTArray<BSNavmeshEdgeHandle> InvalidEdgeArray;
        BSTSmartPointer<BSPathingSolution> spPath;
    };
    typedef BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation> TriangleData;
    typedef BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char> > GoalData;
    CombatPathingDebugData(const BSFixedString &arName = BSFixedString::QEmptyString());
    virtual ~CombatPathingDebugData();
    virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathingDebugData");
        return uiclassType;
    }

#ifdef BETAVERSION
    void AddPathData();
    void AddNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> &arNode, unsigned int auiResult);
    void SetTrianglePath(const BSTArray<CombatNavmeshSearchNode> &arTriangleArray);
    void SetInvalidEdgeArray(const BSTArray<BSFastNavmeshEdgeHandle> &arLinkArray);
    void SetPath(const BSTSmartPointer<BSPathingSolution> &arspPath, const BSPathingRequest *apRequest);
    void SetRequest(CombatPathingRequest &arRequest);
    void Clear();

    unsigned int QPathDataCount() const { return PathDataArray.QSize(); }
    const BSTArray<TriangleData> &QTriangleArray(unsigned int auiIndex) const { return PathDataArray[auiIndex]->TriangleArray; }
    const BSTArray<GoalData> &QGoalArray(unsigned int auiIndex) const { return PathDataArray[auiIndex]->GoalArray; }
    const BSTArray<BSNavmeshTriLocation> &QTrianglePathArray(unsigned int auiIndex) const { return PathDataArray[auiIndex]->TrianglePathArray; }
    const BSTArray<BSNavmeshEdgeHandle> &QInvalidEdgeArray(unsigned int auiIndex) const { return PathDataArray[auiIndex]->InvalidEdgeArray; }
    const BSTSmartPointer<BSPathingSolution> &QPath(unsigned int auiIndex) const { return PathDataArray[auiIndex]->spPath; }
    const BSTSmartPointer<CombatPathingRequest> &QRequest() const { return spRequest; }
    const BSFixedString &QName() const { return Name; }
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }
#endif

protected:
    BSTArray<CombatPathingDebugData::PathData *> PathDataArray;
    BSTSmartPointer<CombatPathingRequest> spRequest;
    CombatFlagsT<int> Flags;
    BSFixedString Name;
#ifdef BETAVERSION
public:
    bool QFlags(int) const;
#endif
};

#include "game/ai/combat/combatpathbuilder.h"
