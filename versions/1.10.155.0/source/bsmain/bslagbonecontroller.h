#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

class BSLagBoneController;
class NiCloningProcess;
class NiObject;
class NiObjectNET;
class NiRTTI;
class NiStream;
class NiTransform;
class NiUpdateData;

class BSLagBoneController : public NiTimeController {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    void CopyMembers(BSLagBoneController *pDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    static NiObject *CreateObject();
    BSLagBoneController();
    void SetLinVelocity(float afVelocity) { fLinVelocity = afVelocity; }
    void SetRotVelocity(float afVelocity);
    void SetLocalPosition(const NiPoint3 &arPos) {
        LocalPosition.x = arPos.x;
        LocalPosition.y = arPos.y;
        LocalPosition.z = arPos.z;
    }
    void SetLocalRotation(const NiQuaternion &arRot) {
        LocalRotation.m_fW = arRot.m_fW;
        LocalRotation.m_fX = arRot.m_fX;
        LocalRotation.m_fY = arRot.m_fY;
        LocalRotation.m_fZ = arRot.m_fZ;
    }
    void SetMaxDistance(float afMax) { fMaxDistance = afMax; }
    float QLinVelocity() const { return fLinVelocity; }
    float QRotVelocity() const { return fRotVelocity; }
    const NiPoint3 & QLocalPosition() const { return LocalPosition; }
    const NiQuaternion & QLocalRotation() const { return LocalRotation; }
    float QMaxDistance() const { return fMaxDistance; }
    float GetMaxDistanceSqr() const { return fMaxDistance * fMaxDistance; }
    virtual void Update(NiUpdateData &arUpdateData);
    virtual bool TargetIsRequiredType() const;
    virtual void SetTarget(NiObjectNET *apTarget);
protected:
    void CheckMoved(const NiTransform &, const NiPoint3 &);
    void SetTargetLocalData();
public:
    static const NiRTTI ms_RTTI;
protected:
    NiQuaternion LocalRotation;
    NiPoint3 LocalPosition;
    float fLinVelocity;
    float fRotVelocity;
    float fMaxDistance;
};
