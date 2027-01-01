#pragma once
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
class BSTArrayHeapAllocator;
class CombatNavmeshSearch;
class CombatPathBuilder;
class CombatPathingGoalPolicyMultiGoal;
class CombatPathingGoalPolicyStandard;
class CombatPathingLocationWeightedGoal;
class CombatPathingRequest;
class CombatPathingSearchArea;
class CombatPathingSearchPolicyStandard;
class NiPoint3;
struct BSFastNavmeshTriLocation;
struct BSNavmeshEdgeHandle;
struct BSNavmeshTriLocation;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTTuple;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace CombatMathUtilities { class GenericShape; }

class CombatPathingSearchArea : public CombatObject, public CombatMathUtilities::ShapeCollection {
public:
    CombatPathingSearchArea(const CombatMathUtilities::GenericShape & arShape);
    CombatPathingSearchArea();
    bool CheckLocation(const NiPoint3 & arLocation, float afRadius) const;
    bool CheckLocation(const NiPoint3 & arLocation) const;
    bool CheckPreferredLocation(const NiPoint3 & arLocation, float afRadius) const;
    CombatPathingSearchArea * Clone() const;
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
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
    virtual void FinishedPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspPath);
    virtual void FinishedSearch(CombatNavmeshSearch * apSearch);
    virtual void FinishedBuilding(CombatPathBuilder * apPathBuilder);
    virtual unsigned int GetBuilderType() const;
    virtual CombatPathBuilder * CreateBuilder(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    bool QFlag(int aFlags) const;
    bool QFlags(int) const;
    void SetFlag(int aFlags, bool abValue);
    CombatPathingRequest();
    virtual ~CombatPathingRequest();
    virtual bool UpdateRequest();
    bool QUpdating() const;
    bool QRepathing() const;
    bool QRebuilding() const;
    float GetTargetHeight() const { return fTargetHeight; }
    void SetTargetHeight(float afValue) { fTargetHeight = afValue; }
    CombatPathingRequest::SEARCH_TYPE QSearchType() const;
    void SetSearchType(CombatPathingRequest::SEARCH_TYPE aeSearchType);
    float QSearchRadius() const { return fSearchRadius; }
    void SetSearchRadius(float afRadius) { fSearchRadius = afRadius; }
    float QSearchDistance() const { return fSearchDistance; }
    void SetSearchDistance(float afDistance) { fSearchDistance = afDistance; }
    void SetActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QActor() const;
    void AddAvoidNode(const BSPathingAvoidNode & arAvoidNode);
    float GetSpeed() const;
    virtual void CopyTo(BSPathingRequest * apRequest) const;
    static unsigned int GenerateClassType(const char * apString);
    void SetUpdatingPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspPath);
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & QUpdatingPath() const { return spUpdatingPath; }
    bool CheckLocation(const NiPoint3 & arLocation) const;
    bool CheckLocationBlocked(const NiPoint3 & arLocation, float afRadius) const;
    bool CheckGoalLocation(const NiPoint3 & arLocation, float afGoalRadius) const;
    bool CheckLocationPreferred(const NiPoint3 & arLocation) const;
    void AddAlternatePathStart(const BSPathingStart & arPathStart);
    void AddAlternatePathStarts(const BSTArray<BSPathingStart, BSTArrayHeapAllocator> & arPathStartArray);
    void AddSearchArea(const CombatPathingSearchArea * apSearchArea, unsigned short ausSearchAreaID);
    void AddSearchArea(const CombatMathUtilities::GenericShape & arShape, unsigned short ausSearchAreaID, bool abAddUnique);
    void AddPreferredSearchArea(const CombatMathUtilities::GenericShape & arShape, unsigned short ausSearchAreaID, bool abAddUnique);
    void RemoveSearchAreas(unsigned short ausSearchAreaID);
    void SetSearchArea(CombatPathingSearchArea * apSearchArea);
    const NiPointer<CombatPathingSearchArea> & QSearchArea() const { return spSearchArea; }
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
protected:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x140
    CombatFlagsT<int> Flags;  // 0x144
    float fTargetHeight;  // 0x148
    float fSearchRadius;  // 0x14c
    float fSearchDistance;  // 0x150
    NiPointer<CombatPathingSearchArea> spSearchArea;  // 0x158
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spUpdatingPath;  // 0x160
};

class CombatPathingRequestStandard : public CombatPathingRequest {
public:
    typedef CombatPathingGoalPolicyStandard GoalPolicy;
    typedef CombatPathingSearchPolicyStandard SearchPolicy;
    virtual unsigned int GetBuilderType() const;
    virtual CombatPathBuilder * CreateBuilder(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspSolution);
    virtual unsigned int GetType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingRequestStandard");
        return uiclassType;
    }
};

class CombatPathingRequestAdapter : public CombatPathingRequest {
public:
    CombatPathingRequestAdapter(BSPathingRequest * apRequest);
    CombatPathingRequestAdapter();
    BSPathingRequest * GetAdaptedRequest();
    virtual void CopyTo(BSPathingRequest * apRequest) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingRequestAdapter");
        return uiclassType;
    }
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0x168
};

class CombatPathingLocationGoal {
public:
    CombatPathingLocationGoal(const BSPathingLocation & arLocation, float afRadius);
    CombatPathingLocationGoal();
    BSPathingLocation Location;  // 0x0
    float fRadius;  // 0x30
};

class CombatPathingLocationWeightedGoal : public CombatPathingLocationGoal {
public:
    CombatPathingLocationWeightedGoal(const BSPathingLocation & arLocation, float afRadius, float afCost);
    CombatPathingLocationWeightedGoal();
    float fCost;  // 0x38
};

class CombatPathingRequestMultiGoal : public CombatPathingRequest {
public:
    typedef CombatPathingGoalPolicyMultiGoal GoalPolicy;
    typedef CombatPathingSearchPolicyStandard SearchPolicy;
    CombatPathingRequestMultiGoal();
    void AddGoal(const BSPathingLocation & arPathingLocation, float afRadius, float afCost);
    void SetGoalCost(unsigned int auiIndex, float afCost);
    unsigned int QChosenGoal() const { return uiChosenGoal; }
    virtual bool SetupSearch(CombatNavmeshSearch * apSearch);
    virtual bool StartSearch(CombatNavmeshSearch * apSearch);
    virtual bool FinishSearch(CombatNavmeshSearch * apSearch);
    virtual unsigned int GetBuilderType() const;
    virtual CombatPathBuilder * CreateBuilder(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspSolution);
    virtual void CopyTo(BSPathingRequest * apRequest) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingRequestMultiGoal");
        return uiclassType;
    }
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator> GoalArray;  // 0x168
    BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator> GoalLocationArray;  // 0x180
    unsigned int uiChosenGoal;  // 0x198
};

class CombatPathingRequestBuilder {
public:
    bool BuildPath(const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspSolution) const;
};

class CombatPathingDebugData : public CombatObject {
public:
    struct PathData {
        BSTArray<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTArrayHeapAllocator> TriangleArray;  // 0x0
        BSTArray<BSNavmeshTriLocation, BSTArrayHeapAllocator> TrianglePathArray;  // 0x18
        BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char> >, BSTArrayHeapAllocator> GoalArray;  // 0x30
        BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator> InvalidEdgeArray;  // 0x48
        BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;  // 0x60
    };
    typedef BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation> TriangleData;
    typedef BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char> > GoalData;
    CombatPathingDebugData(const BSFixedString & arName);
    virtual ~CombatPathingDebugData();
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
protected:
    BSTArray<CombatPathingDebugData::PathData *, BSTArrayHeapAllocator> PathDataArray;  // 0x10
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0x28
    CombatFlagsT<int> Flags;  // 0x30
    BSFixedString Name;  // 0x38
};
