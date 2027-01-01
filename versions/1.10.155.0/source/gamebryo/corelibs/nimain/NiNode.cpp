#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

void NiNode::AttachChild(NiAVObject *pkChild, bool bFirstAvail) {
    if (!pkChild)
        return;
    pkChild->IncRefCount();
    pkChild->AttachParent(this);
    if (bFirstAvail)
        m_kChildren.AddFirstEmpty(NiPointer<NiAVObject>(pkChild));
    else
        m_kChildren.Add(NiPointer<NiAVObject>(pkChild));
    pkChild->DecRefCount();
}

void NiNode::UpdateTransforms(NiUpdateData &arData) {
    NiAVObject::UpdateTransforms(arData);
    for (unsigned int i = 0; i < GetArrayCount(); ++i) {
        NiAVObject *pchild = m_kChildren.GetAt(i);
        if (pchild)
            pchild->UpdateTransforms(arData);
    }
}

void NiNode::UpdateControllers(NiUpdateData &arData) {
    UpdateObjectControllers(arData);
    unsigned int isize = m_kChildren.GetSize();
    for (unsigned int i = 0; i < isize; ++i) {
        NiAVObject *pkChild = m_kChildren.GetAt(i);
        if (pkChild)
            pkChild->UpdateControllers(arData);
    }
}

void NiNode::UpdateUpwardPass(NiUpdateData &arData) {
    NiNode *pParent = GetParent();
    UpdateWorldBound();
    if (pParent)
        pParent->UpdateUpwardPass(arData);
}

NiAVObject *NiNode::GetObjectByName(const BSFixedString &kName) {
    NiAVObject *pkObject = NiAVObject::GetObjectByName(kName);
    if (pkObject)
        return pkObject;
    for (unsigned int i = 0; i < m_kChildren.GetSize(); ++i) {
        NiAVObject *pkChild = m_kChildren.GetAt(i);
        if (pkChild) {
            NiAVObject *pAVObject = pkChild->GetObjectByName(kName);
            if (pAVObject)
                return pAVObject;
        }
    }
    return 0;
}

void NiNode::CopyMembers(NiNode *pkDest, NiCloningProcess &kCloning) {
    NiAVObject::CopyMembers(pkDest, kCloning);
    pkDest->m_kChildren.SetSize(m_kChildren.GetSize());
    for (unsigned int i = 0; i < m_kChildren.GetSize(); ++i) {
        NiAVObject *pkChild = m_kChildren.GetAt(i);
        if (pkChild) {
            NiAVObject *pkClone = static_cast<NiAVObject *>(pkChild->CreateClone(kCloning));
            pkDest->SetAt(i, pkClone);
        }
    }
}

namespace CreateNS_NiNode {

NiObject *Create() {
    return NiNode::CreateObject();
}

}  // namespace CreateNS_NiNode

void NiNode::LoadBinary(NiStream &kStream) {
    NiAVObject::LoadBinary(kStream);
    kStream.ReadMultipleLinkIDs();
    if (kStream.m_BSStreamHeader.uiVersion < 107)
        kStream.ReadMultipleLinkIDs();
    SetPickOff(false);
}

void NiNode::LinkObject(NiStream &kStream) {
    NiAVObject::LinkObject(kStream);
    unsigned int uiSize = kStream.GetNumberOfLinkIDs();
    if (uiSize) {
        m_kChildren.SetSize(uiSize);
        for (unsigned int i = 0; i < uiSize; ++i) {
            NiAVObject *pkChild = static_cast<NiAVObject *>(kStream.GetObjectFromLinkID());
            SetAt(i, pkChild);
        }
    }
    if (kStream.m_BSStreamHeader.uiVersion < 107) {
        for (unsigned int skipped = kStream.GetNumberOfLinkIDs(); skipped; --skipped)
            kStream.GetObjectFromLinkID();
    }
}

bool NiNode::RegisterStreamables(NiStream &kStream) {
    if (!NiAVObject::RegisterStreamables(kStream))
        return false;
    for (unsigned int i = 0; i < m_kChildren.GetSize(); ++i) {
        NiAVObject *pkChild = m_kChildren.GetAt(i);
        if (pkChild)
            pkChild->RegisterStreamables(kStream);
    }
    return true;
}

void NiNode::SaveBinary(NiStream &kStream) {
    NiAVObject::SaveBinary(kStream);
    unsigned int uiChildrenSize = m_kChildren.GetSize();
    NiStreamSaveBinary(kStream, uiChildrenSize);
    for (unsigned int i = 0; i < uiChildrenSize; ++i)
        kStream.SaveLinkID(m_kChildren.GetAt(i));
}

void NiNode::PerformOp(PerformOpFunc &arOperation) {
    if (!arOperation(this))
        return;
    unsigned short count = GetArrayCount();
    for (unsigned int iarraycount = 0; iarraycount < count; ++iarraycount) {
        NiAVObject *pchild = m_kChildren.GetAt(iarraycount);
        if (pchild)
            pchild->PerformOp(arOperation);
    }
}
