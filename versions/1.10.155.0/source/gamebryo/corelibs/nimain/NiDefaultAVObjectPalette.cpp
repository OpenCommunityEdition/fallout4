#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niavobjectpalette.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nidefaultavobjectpalette.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

void RecurseAndAddObjectsToPalette(NiAVObject *apObj3D, NiDefaultAVObjectPalette *apPalette);
void RecurseAndRemoveObjectsFromPalette(NiAVObject *apObj3D, NiDefaultAVObjectPalette *apPalette);

void NiDefaultAVObjectPalette::CopyMembers(NiDefaultAVObjectPalette *pDest, NiCloningProcess &kCloning) {
    NiAVObjectPalette::CopyMembers(pDest, kCloning);
}

namespace CreateNS_NiDefaultAVObjectPalette {

NiObject *Create() {
    return NiDefaultAVObjectPalette::CreateObject();
}

}  // namespace CreateNS_NiDefaultAVObjectPalette

void NiDefaultAVObjectPalette::LoadBinary(NiStream &stream) {
    NiAVObjectPalette::LoadBinary(stream);
    m_pkScene = static_cast<NiAVObject *>(stream.ResolveLinkID());
    unsigned int uiCount = 0;
    NiStreamLoadBinary(stream, uiCount);
    while (uiCount) {
        --uiCount;
        BSFixedString fixed;
        stream.LoadCStringAsFixedString(fixed);
        NiAVObject *pkObj = static_cast<NiAVObject *>(stream.ResolveLinkID());
        if (fixed != BSFixedString::QEmptyString() && pkObj)
            SetAVObject(fixed, pkObj);
    }
}

bool NiDefaultAVObjectPalette::RegisterStreamables(NiStream &stream) {
    return NiAVObjectPalette::RegisterStreamables(stream);
}

void RecurseAndAddObjectsToPalette(NiAVObject *apObj3D, NiDefaultAVObjectPalette *apPalette) {
    if (!apObj3D)
        return;
    if (!apPalette)
        return;
    if (apObj3D->GetName().QString())
        apPalette->SetAVObject(apObj3D->GetName(), apObj3D);
    NiNode *pnode = apObj3D->IsNode();
    if (pnode) {
        unsigned int i = 0;
        unsigned int count = pnode->GetArrayCount();
        while (i < count) {
            RecurseAndAddObjectsToPalette(pnode->GetAt(i), apPalette);
            ++i;
            count = pnode->GetArrayCount();
        }
    }
}

void RecurseAndRemoveObjectsFromPalette(NiAVObject *apObj3D, NiDefaultAVObjectPalette *apPalette) {
    if (apObj3D && apPalette) {
        if (apObj3D->GetName().QString())
            apPalette->SetAVObject(apObj3D->GetName(), 0);
        NiNode *pnode = apObj3D->IsNode();
        if (pnode) {
            for (unsigned int i = 0; i < pnode->GetArrayCount(); ++i)
                RecurseAndRemoveObjectsFromPalette(pnode->GetAt(i), apPalette);
        }
    }
}

unsigned int NiDefaultAVObjectPalette::GetObjectCount() {
    return m_kHash.QSize();
}
