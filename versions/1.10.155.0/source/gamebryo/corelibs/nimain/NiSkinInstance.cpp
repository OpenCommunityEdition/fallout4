#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niskindata.h"
#include "gamebryo/corelibs/nimain/niskininstance.h"
#include "gamebryo/corelibs/nimain/niskininstance.local.h"
#include "gamebryo/corelibs/nimain/niskinpartition.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

void NiSkinInstance::CopyMembers(NiSkinInstance *pkDest, NiCloningProcess &kCloning) {
    NiObject::CopyMembers(pkDest, kCloning);
    pkDest->m_spSkinData = m_spSkinData;
    pkDest->m_spSkinPartition = m_spSkinPartition;
}

namespace CreateNS_NiSkinInstance {

NiObject *Create() {
    return NiSkinInstance::CreateObject();
}

}  // namespace CreateNS_NiSkinInstance

void NiSkinInstance::LoadBinary(NiStream &kStream) {
    NiObject::LoadBinary(kStream);
    kStream.ReadLinkID();
    kStream.ReadLinkID();
    kStream.ReadLinkID();
    kStream.ReadMultipleLinkIDs();
}

void NiSkinInstance::PostLinkObject(NiStream &) {
}

bool NiSkinInstance::RegisterStreamables(NiStream &kStream) {
    if (!NiObject::RegisterStreamables(kStream))
        return false;
    m_spSkinData->RegisterStreamables(kStream);
    if (m_spSkinPartition)
        m_spSkinPartition->RegisterStreamables(kStream);
    m_pkRootParent->RegisterStreamables(kStream);
    unsigned int uiBoneCount = m_spSkinData->GetBoneCount();
    for (unsigned int j = 0; j < uiBoneCount; ++j)
        m_ppkBones[j]->RegisterStreamables(kStream);
    return true;
}

void NiSkinInstance::SaveBinary(NiStream &kStream) {
    NiObject::SaveBinary(kStream);
    kStream.SaveLinkID(m_spSkinData);
    kStream.SaveLinkID(m_spSkinPartition);
    kStream.SaveLinkID(m_pkRootParent);
    unsigned int uiBoneCount = m_spSkinData->GetBoneCount();
    NiStreamSaveBinary(kStream, uiBoneCount);
    for (unsigned int i = 0; i < uiBoneCount; ++i)
        kStream.SaveLinkID(m_ppkBones[i]);
}

bool NiSkinInstance::IsEqual(NiObject *pkObject) {
    if (!NiObject::IsEqual(pkObject))
        return false;
    if (!m_spSkinData->IsEqual(static_cast<NiSkinInstance *>(pkObject)->m_spSkinData))
        return false;
    if (m_spSkinPartition && !m_spSkinPartition->IsEqual(static_cast<NiSkinInstance *>(pkObject)->m_spSkinPartition))
        return false;
    if (!m_spSkinPartition && static_cast<NiSkinInstance *>(pkObject)->m_spSkinPartition)
        return false;
    return true;
}

NiAVObject *NiSkinInstance::GetLowestCommonAncestor(NiAVObject *pkBone, NiAVObject *pkRoot) const {
    while (pkRoot) {
        NiAVObject *pkSearch = pkBone;
        if (pkBone) {
            do {
                if (pkSearch == pkRoot)
                    return pkSearch;
                pkSearch = pkSearch->GetParent();
            } while (pkSearch);
        }
        pkRoot = pkRoot->GetParent();
    }
    return 0;
}

namespace {

FindFlattenedBoneReferenceFromWorldPointer::FindFlattenedBoneReferenceFromWorldPointer(const NiTransform *apWorldTransform,
                                                                                       const NiAVObject *apFromChild,
                                                                                       BSFlattenedBoneRef &arOutBoneRef) :
                                                                                       pWorldTransform(apWorldTransform),
                                                                                       pFromChild(apFromChild), rOutBoneRef(arOutBoneRef) {}

}  // namespace

bool NiSkinInstance::GetGlobalVB() const {
    if (m_spSkinPartition)
        return m_spSkinPartition->GetGlobalVB();
    return false;
}

void NiSkinInstance::UseGlobalVB(bool abTF) {
    NiSkinPartition *pSkinPartition = m_spSkinPartition;
    if (pSkinPartition)
        pSkinPartition->UseGlobalVB(abTF);
}
