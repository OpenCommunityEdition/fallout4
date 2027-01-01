#pragma once
#include "havok/source/common/base/thread/task/hktask.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/hknptypes.h"

class hkStringBuf;
class hknpBody;
class hknpConstraint;
class hknpMotion;
class hknpSolverData;
class hknpWorld;
struct hknpBodyId;
struct hknpBodyQualityId;
struct hknpConstraintIdDiscriminant;
struct hknpEvent;
struct hknpEventHandlerInput;
struct hknpMaterialId;
struct hknpMotionId;
struct hknpMotionPropertiesId;
struct hknpStepInput;
struct hknpWorldCinfo;
template <class T, int U, class V> struct hkHandle;

class hknpWorldEx : public hknpWorld {
public:
    hknpBodyId _allocateBody();
    hknpMotionId _allocateMotion();
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> _allocateConstraint();
    void _attachBodyToMotion(hknpBodyId, hknpBody &, hknpMotionId, hknpMotion &);
    void _detachBodyFromMotion(hknpBody *, const hknpBodyId, hknpMotion *);
    void _checkConsistencyOfActiveBodies();
    void handleConstraintActivationMode(hknpConstraint *, hknpActivationMode::Enum);
    void removeActiveMotionIfNoAddedBodies(hknpMotionId);
    void preCollide(const hknpStepInput &);
    void postCollide(hknpSolverData *);
    void preSolve(hknpSolverData *);
    void postSolve(hknpSolverData *);
    void removeBodiesWhichLeftTheBroadPhase(const hknpEventHandlerInput &, const hknpEvent &);
    void freezeBodiesWhichLeftTheBroadPhase(const hknpEventHandlerInput &, const hknpEvent &);
    void onMaterialAddedSignal(hknpMaterialId);
    void onMaterialModifiedSignal(hknpMaterialId);
    void onMaterialRemovedSignal(hknpMaterialId);
    void onMotionPropertiesAddedSignal(hknpMotionPropertiesId);
    void onMotionPropertiesRemovedSignal(hknpMotionPropertiesId);
    void onQualityModifiedSignal(hknpBodyQualityId);
private:
    hknpWorldEx(hknpWorldCinfo &);
};

class hknpPostCollideTask : public hkTask {
public:
    virtual void process();
    virtual void getName(hkStringBuf &, hkStringBuf *) const;
    const hknpWorld * m_world;  // 0x10
    hknpSolverData * m_solverData;  // 0x18
};

class hknpPostSolveTask : public hkTask {
public:
    virtual void process();
    virtual void getName(hkStringBuf &, hkStringBuf *) const;
    const hknpWorld * m_world;  // 0x10
    hknpSolverData * m_solverData;  // 0x18
};
