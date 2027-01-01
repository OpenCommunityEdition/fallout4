#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niskininstance.h"
#include "gamebryo/corelibs/nimain/nistream.h"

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
