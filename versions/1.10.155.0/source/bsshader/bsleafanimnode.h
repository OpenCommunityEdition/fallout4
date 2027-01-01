#pragma once
#include "bsshader/bsfadenode.h"

class BSLeafAnimNode;
class NiCloningProcess;
class NiCullingProcess;
class NiNode;
class NiObject;
class NiRTTI;
class NiStream;

class BSLeafAnimNode : public BSFadeNode {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & arCloneData);
    void CopyMembers(BSLeafAnimNode * pDest, NiCloningProcess & arCloneData);
    virtual void LoadBinary(NiStream & arStream);
    virtual void LinkObject(NiStream & arStream);
    virtual bool RegisterStreamables(NiStream & arStream);
    virtual void SaveBinary(NiStream & arStream);
    virtual bool IsEqual(NiObject * apObject);
    static NiObject * CreateObject();
    BSLeafAnimNode(NiNode * apNode);
    BSLeafAnimNode();
    virtual ~BSLeafAnimNode();
    virtual void OnVisible(NiCullingProcess & arCuller);
    virtual BSLeafAnimNode * IsLeafAnimNode();
    virtual const BSLeafAnimNode * IsLeafAnimNode() const;
    float GetAdjustedAmplitude() const;
    float QReferenceAmplitude() const;
    void SetReferenceAmplitude(float afAmplitude);
    void SetFrequency(float afFrequency);
    float QFrequency() const;
    float QRunningTime() const;
    static void SetWindNoise(float afNoise);
    float QPreviousTimer() const;
    void SetPreviousTimer(float afPreviousTimer);
    void Add(float afTime);
    static const NiRTTI ms_RTTI;
protected:
    static float fWindNoise;
public:
    float fSqrDistanceToCamera;  // 0x1c0
protected:
    float fLeafAmplitudeRefr;  // 0x1c4
    float fLeafFrequency;  // 0x1c8
    float fRunningTime;  // 0x1cc
    float fPreviousTimer;  // 0x1d0
};
