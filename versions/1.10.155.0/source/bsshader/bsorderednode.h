#pragma once
#include "bsmain/bsninode.h"
#include "gamebryo/corelibs/nimain/nibound.h"

class BSOrderedNode;
class NiCloningProcess;
class NiCullingProcess;
class NiNode;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;

class BSOrderedNode : public BSNiNode {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSOrderedNode * apDest, NiCloningProcess & arCloneData);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    BSOrderedNode(NiNode * apNode, NiBound * apStaticBound);
    BSOrderedNode();
    virtual ~BSOrderedNode();
    virtual void OnVisible(NiCullingProcess & arCuller);
    virtual void UpdateDownwardPass(NiUpdateData & arUpdateData, unsigned int auFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData & arUpdateData, unsigned int auFlags);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
protected:
    void UpdateOrderedBound();
public:
    static const NiRTTI ms_RTTI;
protected:
    NiBound StaticBound;  // 0x140
    bool bHasStaticBound;  // 0x150
};
