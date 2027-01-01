#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/niswitchnode.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

void NiSwitchNode::OnVisible(NiCullingProcess &kCuller) {
    int index = m_iIndex;
    if (index < 0)
        return;
    NiAVObject *pkChild = m_kChildren.GetAt(index);
    if (!pkChild)
        return;
    if (m_kChildRevID.GetAt(index) != m_uiRevID) {
        m_kChildRevID.SetAt(index, m_uiRevID);
        NiUpdateData UpdateData(m_fSavedTime, m_uFlags & 2 ? true : false);
        pkChild->UpdateDownwardPass(UpdateData, 0);
    }
    pkChild->Cull(kCuller);
}

namespace CreateNS_NiSwitchNode {

NiObject *Create() {
    return NiSwitchNode::CreateObject();
}

}  // namespace CreateNS_NiSwitchNode

void NiSwitchNode::LoadBinary(NiStream &kStream) {
    NiNode::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_uFlags);
    NiStreamLoadBinary(kStream, m_iIndex);
    m_uFlags.SetBit(true, 2);
}

void NiSwitchNode::LinkObject(NiStream &kStream) {
    NiNode::LinkObject(kStream);
}

bool NiSwitchNode::RegisterStreamables(NiStream &kStream) {
    return NiNode::RegisterStreamables(kStream);
}

void NiSwitchNode::SaveBinary(NiStream &kStream) {
    NiNode::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uFlags);
    NiStreamSaveBinary(kStream, m_iIndex);
}

bool NiSwitchNode::IsEqual(NiObject *pkObject) {
    if (NiNode::IsEqual(pkObject)) {
        if (m_iIndex == static_cast<NiSwitchNode *>(pkObject)->m_iIndex
            && !((static_cast<NiSwitchNode *>(pkObject)->m_uFlags ^ m_uFlags) & 1))
            return true;
    }
    return false;
}
