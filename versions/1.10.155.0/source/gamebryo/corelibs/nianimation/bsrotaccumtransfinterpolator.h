#pragma once
#include "gamebryo/corelibs/nianimation/nitransforminterpolator.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"

class BSRotAccumTransfInterpolator;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiQuatTransform;
class NiRTTI;
class NiStream;

class BSRotAccumTransfInterpolator : public NiTransformInterpolator {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual void LoadBinary(NiStream & arStream);
    virtual void LinkObject(NiStream & arStream);
    virtual bool RegisterStreamables(NiStream & arStream);
    virtual void SaveBinary(NiStream & arStream);
    virtual bool IsEqual(NiObject * apObject);
    static NiObject * CreateObject();
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSRotAccumTransfInterpolator * pkDest, NiCloningProcess & kCloning);
    BSRotAccumTransfInterpolator(NiTransformInterpolator * apTransInterp);
    BSRotAccumTransfInterpolator();
    virtual ~BSRotAccumTransfInterpolator();
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiQuaternion & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiColorA & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiPoint3 & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, float & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, bool & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiQuatTransform & kValue);
    static const NiRTTI ms_RTTI;
protected:
    NiQuaternion PrevKeyRot;  // 0x48
};
