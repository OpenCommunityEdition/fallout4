#pragma once
#include "gamebryo/corelibs/nimain/nibacktofrontaccumulator.h"

class BSGeometry;
class NiAlphaAccumulator;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiVisibleArray;

class NiAlphaAccumulator : public NiBackToFrontAccumulator {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiAlphaAccumulator *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiAlphaAccumulator();
    virtual ~NiAlphaAccumulator();
    void SetObserveNoSortHint(bool);
    bool GetObserveNoSortHint() const;
    void SetSortByClosestPoint(bool);
    bool GetSortByClosestPoint() const;
    void SetInterfaceSort(bool);
    virtual void RegisterObjectArray(NiVisibleArray &kArray);
    virtual bool RegisterObject(BSGeometry *apGeometry);
    static const NiRTTI ms_RTTI;
protected:
    bool m_bObserveNoSortHint;
    bool m_bSortByClosestPoint;
    bool m_bInterfaceSort;
};

#include "gamebryo/corelibs/nimain/nialphaaccumulator.inl"
