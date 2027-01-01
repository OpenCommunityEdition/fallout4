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
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & arCloneData);
    void CopyMembers(BSLagBoneController * pDest, NiCloningProcess & arCloneData);
    virtual void LoadBinary(NiStream & arStream);
    virtual void LinkObject(NiStream & arStream);
    virtual bool RegisterStreamables(NiStream & arStream);
    virtual void SaveBinary(NiStream & arStream);
    virtual bool IsEqual(NiObject * apObject);
    static NiObject * CreateObject();
    BSLagBoneController();
    void SetLinVelocity(float afVelocity);
    void SetRotVelocity(float afVelocity);
    void SetLocalPosition(const NiPoint3 & arPos);
    void SetLocalRotation(const NiQuaternion & arRot);
    void SetMaxDistance(float afMax);
    float QLinVelocity() const;
    float QRotVelocity() const;
    const NiPoint3 & QLocalPosition() const;
    const NiQuaternion & QLocalRotation() const;
    float QMaxDistance() const;
    float GetMaxDistanceSqr() const;
    virtual void Update(NiUpdateData & arUpdateData);
    virtual bool TargetIsRequiredType() const;
    virtual void SetTarget(NiObjectNET * apTarget);
protected:
    void CheckMoved(const NiTransform &, const NiPoint3 &);
    void SetTargetLocalData();
public:
    static const NiRTTI ms_RTTI;
protected:
    NiQuaternion LocalRotation;  // 0x48
    NiPoint3 LocalPosition;  // 0x58
    float fLinVelocity;  // 0x64
    float fRotVelocity;  // 0x68
    float fMaxDistance;  // 0x6c
};
