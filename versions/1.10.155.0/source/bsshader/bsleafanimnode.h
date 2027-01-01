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
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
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
    virtual BSLeafAnimNode * IsLeafAnimNode() { return this; }
    virtual const BSLeafAnimNode * IsLeafAnimNode() const { return this; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    float GetAdjustedAmplitude() const;
    float QReferenceAmplitude() const { return fLeafAmplitudeRefr; }
    void SetReferenceAmplitude(float afAmplitude) { fLeafAmplitudeRefr = afAmplitude; }
    void SetFrequency(float afFrequency) { fLeafFrequency = afFrequency; }
    float QFrequency() const { return fLeafFrequency; }
    float QRunningTime() const { return fRunningTime; }
    static void SetWindNoise(float afNoise) { fWindNoise = afNoise; }
    float QPreviousTimer() const { return fPreviousTimer; }
    void SetPreviousTimer(float afPreviousTimer) { fPreviousTimer = afPreviousTimer; }
    void Add(float afTime) { fRunningTime = afTime + fRunningTime; }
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
