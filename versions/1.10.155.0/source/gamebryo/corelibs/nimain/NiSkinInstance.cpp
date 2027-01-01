#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niskindata.h"
#include "gamebryo/corelibs/nimain/niskininstance.h"
#include "gamebryo/corelibs/nimain/niskininstance.local.h"
#include "gamebryo/corelibs/nimain/niskinpartition.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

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

void NiSkinInstance::GetBoneToRootParentTransform(NiTransform &kTransform, unsigned int uiBone) const {
    NiAVObject *pkBone = m_ppkBones[uiBone];
    NiAVObject *pkAncestor;
    if (!m_pkRootParent) {
        pkAncestor = 0;
    } else {
        pkAncestor = pkBone;
        while (pkAncestor) {
            if (pkAncestor == m_pkRootParent)
                goto done;
            pkAncestor = pkAncestor->GetParent();
        }
        pkAncestor = GetLowestCommonAncestor(pkBone, m_pkRootParent->GetParent());
    }
done:
    GetBoneToRPHelper(pkBone, pkAncestor, kTransform);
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
