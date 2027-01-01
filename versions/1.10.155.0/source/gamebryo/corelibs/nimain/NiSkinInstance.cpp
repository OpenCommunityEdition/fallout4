#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niskininstance.h"
#include "gamebryo/corelibs/nimain/niskininstance.local.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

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

void NiSkinInstance::PostLinkObject(NiStream &__formal) {
}

NiAVObject * NiSkinInstance::GetLowestCommonAncestor(NiAVObject *pkBone, NiAVObject *pkRoot) const {
    while (pkRoot) {
        NiAVObject * pkSearch = pkBone;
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

FindFlattenedBoneReferenceFromWorldPointer::FindFlattenedBoneReferenceFromWorldPointer(const NiTransform *apWorldTransform, const NiAVObject *apFromChild, BSFlattenedBoneRef &arOutBoneRef) : pWorldTransform(apWorldTransform), pFromChild(apFromChild), rOutBoneRef(arOutBoneRef) {}

}  // namespace
