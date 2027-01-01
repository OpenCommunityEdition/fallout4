#pragma once
#include "gamebryo/corelibs/nimain/ninode.h"

class BSNiNode;
class NiCloningProcess;
class NiObject;
class NiRTTI;

class BSNiNode : public NiNode {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & arCloneData);
    void CopyMembers(BSNiNode * pDest, NiCloningProcess & arCloneData);
    BSNiNode(NiNode * apNode, bool abKeepChildren);
    BSNiNode();
    virtual ~BSNiNode();
protected:
    static void SetNewName(NiNode * apNode, const char * apAppend);
public:
    static const NiRTTI ms_RTTI;
};
