#pragma once
#include "bsmain/bsninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiAVObject;
class NiCloningProcess;
class NiNode;
class NiObject;
class NiRTTI;
namespace NVFlex { class DebrisInstanceManager; class DebrisNode; }

namespace NVFlex {

class DebrisNode : public BSNiNode {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & cloneData);
    void CopyMembers(NVFlex::DebrisNode * dest, NiCloningProcess & cloneData);
    DebrisNode(NiNode * node);
    DebrisNode();
    virtual ~DebrisNode();
    void AttachRigidBody(NiAVObject * node);
    void DetachRigidBody(NiAVObject * node);
    static const NiRTTI ms_RTTI;
private:
    NiPointer<NVFlex::DebrisInstanceManager> m_instanceManager;  // 0x140
};

}  // namespace NVFlex
