#pragma once
#include "bspathfinding/bspathinglocation.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/pathing/pathingrequest.h"

class BSPathingLocation;
class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IValidateGoalFunctor;
class PathingRequestClosePoint;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class IValidateGoalFunctor : public BSIntrusiveRefCounted {
public:
    virtual ~IValidateGoalFunctor() {}
    virtual bool ValidateGoalCandidate(const BSPathingLocation &, const BSPathingLocation &) const = 0;
};

class PathingRequestClosePoint : public PathingRequest {
public:
    PathingRequestClosePoint(const PathingRequestClosePoint & aRequest);
    PathingRequestClosePoint();
    virtual void CopyTo(BSPathingRequest * apDest) const;
    void SetMinDistance(float afDistance) { fMinDistance = afDistance; }
    void SetMaxDistance(float afDistance) { fMaxDistance = afDistance; }
    void SetPreferredTrisOnly(bool abPreferredTrisOnly) {
        bPreferredTrisOnly = abPreferredTrisOnly;
        if (abPreferredTrisOnly)
            NonPreferredTrisOnly = false;
    }
    void SetNonPreferredTrisOnly(bool aNonPreferredTrisOnly) {
        NonPreferredTrisOnly = aNonPreferredTrisOnly;
        if (aNonPreferredTrisOnly)
            bPreferredTrisOnly = false;
    }
    void SetMinDistanceLocation(const BSPathingLocation &arLoc) { MinDistLoc = arLoc; }
    void SetStochasticGoalSearch(bool abStochastic) { bStochastic = abStochastic; }
    void SetSucceeded(bool abSucceeded) { bSucceeded = abSucceeded; }
#ifdef BETAVERSION
    void IncPointsTried() { ++iPointsTried; }
    unsigned int QPointsTried() const { return iPointsTried; }
#endif
    void SetValidateGoalFunctor(const BSTSmartPointer<IValidateGoalFunctor, BSTSmartPointerIntrusiveRefCount> &aspFunctor) {
        spValidGoalFunc = aspFunctor;
    }
    float GetMinDistance() const { return fMinDistance; }
    float GetMaxDistance() const { return fMaxDistance; }
    bool GetPreferredTrisOnly() const { return bPreferredTrisOnly; }
    bool GetNonPreferredTrisOnly() const { return NonPreferredTrisOnly; }
    const BSPathingLocation & GetMinDistLoc() const { return MinDistLoc; }
    bool QStochasticGoalSearch() const { return bStochastic; }
    bool QSucceeded() const { return bSucceeded; }
    bool ValidateGoal(const BSPathingLocation & arOrigin, const BSPathingLocation & arPotentialGoal);
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
protected:
    const PathingRequestClosePoint & operator=(const PathingRequestClosePoint &);
#ifdef BETAVERSION
    unsigned int iPointsTried;  // 0x148
#endif
    BSTSmartPointer<IValidateGoalFunctor, BSTSmartPointerIntrusiveRefCount> spValidGoalFunc;  // 0x140
    BSPathingLocation MinDistLoc;  // 0x148
    float fMinDistance;  // 0x178
    float fMaxDistance;  // 0x17c
    bool bPreferredTrisOnly;  // 0x180
    bool NonPreferredTrisOnly;  // 0x181
    bool bStochastic;  // 0x182
    bool bSucceeded;  // 0x183
};
