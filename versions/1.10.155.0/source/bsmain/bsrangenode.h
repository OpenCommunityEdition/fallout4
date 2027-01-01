#pragma once
#include "bsmain/bsninode.h"

class BSRangeNode;
class NiCloningProcess;
class NiNode;
class NiObject;
class NiRTTI;
class NiStream;

class BSRangeNode : public BSNiNode {
public:
    typedef void (*VISIBILITYCHANGEDFUNC)(NiNode *, bool);
    virtual void ParseNameForRanges();
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & arCloneData);
    void CopyMembers(BSRangeNode * pDest, NiCloningProcess & arCloneData);
    virtual void LoadBinary(NiStream & arStream);
    virtual void LinkObject(NiStream & arStream);
    virtual bool RegisterStreamables(NiStream & arStream);
    virtual void SaveBinary(NiStream & arStream);
    virtual bool IsEqual(NiObject * apObject);
    static NiObject * CreateObject();
    BSRangeNode(NiNode * apNode);
    BSRangeNode();
    unsigned char QMin() { return cMin; }
    unsigned char QMax() { return cMax; }
    unsigned char QCurrent() { return cCurrent; }
    bool QEnabled();
    void SetMin(unsigned char acVal) { cMin = acVal; }
    void SetMax(unsigned char acVal) { cMax = acVal; }
    bool SetCurrent(unsigned char acVal);
    static void (*QVisibilityChangedCB())(NiNode *, bool);
    static void SetVisibilityChangedCB(void (*apVisibilityChangedCB)(NiNode *, bool));
    static const NiRTTI ms_RTTI;
protected:
    static void (*pVisibilityChangedCB)(NiNode *, bool);
    bool bEnabled;  // 0x140
    unsigned char cCurrent;  // 0x141
    unsigned char cMin;  // 0x142
    unsigned char cMax;  // 0x143
};
