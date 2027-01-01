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
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiAlphaAccumulator * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    NiAlphaAccumulator();
    virtual ~NiAlphaAccumulator();
    void SetObserveNoSortHint(bool);
    bool GetObserveNoSortHint() const;
    void SetSortByClosestPoint(bool);
    bool GetSortByClosestPoint() const;
    void SetInterfaceSort(bool);
    virtual void RegisterObjectArray(NiVisibleArray & kArray);
    virtual bool RegisterObject(BSGeometry * apGeometry);
    static const NiRTTI ms_RTTI;
protected:
    bool m_bObserveNoSortHint;  // 0x50
    bool m_bSortByClosestPoint;  // 0x51
    bool m_bInterfaceSort;  // 0x52
};
