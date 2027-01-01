#pragma once
#include "gamebryo/corelibs/nimain/niobject.h"

class BSGeometry;
class NiAccumulator;
class NiBound;
class NiCamera;
class NiCloningProcess;
class NiRTTI;
class NiStream;
class NiVisibleArray;

class NiAccumulator : public NiObject {
public:
    virtual void StartAccumulating(const NiCamera *pkCamera);
    virtual void FinishAccumulating();
    virtual void RegisterObjectArray(NiVisibleArray &) = 0;
    virtual void StartGroupingAlphas(const NiBound &, bool) {}
    virtual void StopGroupingAlphas() {}
    virtual bool RegisterObject(BSGeometry *) { return false; }
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiAccumulator *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    virtual ~NiAccumulator() {}
    NiAccumulator();
    bool IsAccumulating() const;
    void SetCamera(NiCamera *apCamera) { m_pkCamera = apCamera; }
    static const NiRTTI ms_RTTI;
protected:
    const NiCamera *m_pkCamera;
};
