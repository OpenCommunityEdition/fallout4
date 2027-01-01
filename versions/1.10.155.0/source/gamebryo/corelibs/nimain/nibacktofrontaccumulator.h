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
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiBackToFrontAccumulator *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiBackToFrontAccumulator();
    virtual ~NiBackToFrontAccumulator();
    virtual void RegisterObjectArray(NiVisibleArray &kArray);
    virtual void FinishAccumulating();
protected:
    void SortObjectsByDepth(int l, int r);
    float ChoosePivot(int l, int r) const;
public:
    static const NiRTTI ms_RTTI;
protected:
    NiTPointerList<BSGeometry *> m_kItems;
    int m_iNumItems;
    int m_iMaxItems;
    BSGeometry **m_ppkItems;
    float *m_pfDepths;
    int m_iCurrItem;
};
