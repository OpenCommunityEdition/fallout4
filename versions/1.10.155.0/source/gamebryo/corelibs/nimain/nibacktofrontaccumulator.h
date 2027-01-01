#pragma once
#include "gamebryo/corelibs/nimain/niaccumulator.h"
#include "gamebryo/corelibs/nimain/nitpointerlist.h"

class BSGeometry;
class NiBackToFrontAccumulator;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiVisibleArray;

class NiBackToFrontAccumulator : public NiAccumulator {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiBackToFrontAccumulator * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    NiBackToFrontAccumulator();
    virtual ~NiBackToFrontAccumulator();
    virtual void RegisterObjectArray(NiVisibleArray & kArray);
    virtual void FinishAccumulating();
protected:
    void SortObjectsByDepth(int l, int r);
    float ChoosePivot(int l, int r) const;
public:
    static const NiRTTI ms_RTTI;
protected:
    NiTPointerList<BSGeometry *> m_kItems;  // 0x18
    int m_iNumItems;  // 0x30
    int m_iMaxItems;  // 0x34
    BSGeometry ** m_ppkItems;  // 0x38
    float * m_pfDepths;  // 0x40
    int m_iCurrItem;  // 0x48
};
