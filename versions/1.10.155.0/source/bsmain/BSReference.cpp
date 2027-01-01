#include <string.h>
#include <windows.h>
#include "bscore/bsstring.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/bsreference.h"
#include "bsmain/bsstream.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

void BSReference::SetName(const char *apName) {
    char *old = pName;
    delete[] old;
    pName = 0;
    if (apName) {
        unsigned __int64 uinameLen = BSstrlen(apName);
        pName = new char[uinameLen + 1];
        if (pName)
            BSstrcpy(pName, uinameLen + 1, apName);
    }
}

NiObject *BSReference::CreateObject() {
    return new BSReference;
}

namespace CreateNS_BSReference {

NiObject *Create() {
    return BSReference::CreateObject();
}

}  // namespace CreateNS_BSReference

void BSReference::LoadBinary(NiStream &arStream) {
    NiObject::LoadBinary(arStream);
    arStream.LoadCString(pName);
    NiObjectNET *pobj = static_cast<BSStream &>(arStream).GetObjectReference(pName);
    if (pobj)
        arStream.ChangeObject(pobj);
}

void BSReference::LinkObject(NiStream &arStream) {}

bool BSReference::RegisterStreamables(NiStream &arStream) {
    return true;
}

void BSReference::SaveBinary(NiStream &arStream) {
    NiObject::SaveBinary(arStream);
    arStream.SaveCString(pName);
}

bool BSReference::IsEqual(NiObject *apObject) {
    if (NiObject::IsEqual(apObject) && pName && static_cast<BSReference *>(apObject)->pName)
        return _stricmp(pName, static_cast<BSReference *>(apObject)->pName) == 0;
    return false;
}

NiObject *BSNodeReferences::CreateObject() {
    return new BSNodeReferences;
}

namespace CreateNS_BSNodeReferences {

NiObject *Create() {
    return BSNodeReferences::CreateObject();
}

}  // namespace CreateNS_BSNodeReferences

void BSNodeReferences::LoadBinary(NiStream &arStream) {
    NiObject::LoadBinary(arStream);
    arStream.ReadMultipleLinkIDs();
}

void BSNodeReferences::LinkObject(NiStream &arStream) {
    NiObject::LinkObject(arStream);
    unsigned int iIDs = arStream.GetNumberOfLinkIDs();
    if (iIDs) {
        RefNodeA.SetSize(iIDs);
        unsigned int pairs = iIDs >> 1;
        if (pairs) {
            unsigned __int64 pairCount = pairs;
            do {
                NiNode *pparent = static_cast<NiNode *>(arStream.GetObjectFromLinkID());
                NiAVObject *pchild = static_cast<NiAVObject *>(arStream.GetObjectFromLinkID());
                if (pparent && pchild)
                    pparent->AttachChild(pchild, false);
            } while (--pairCount);
        }
    }
}

bool BSNodeReferences::RegisterStreamables(NiStream &arStream) {
    return NiObject::RegisterStreamables(arStream);
}

void BSNodeReferences::SaveBinary(NiStream &arStream) {
    NiObject::SaveBinary(arStream);
    unsigned int iIDs = RefNodeA.GetEffectiveSize();
    NiStreamSaveBinary(arStream, iIDs * 2);
    for (unsigned int i = 0; i < iIDs; ++i) {
        NiAVObject *pchild = RefNodeA.GetAt(i);
        if (pchild) {
            arStream.SaveLinkID(pchild->GetParent());
            arStream.SaveLinkID(pchild);
        }
    }
}

bool BSNodeReferences::IsEqual(NiObject *apObject) {
    return false;
}

bool BSNodeReferences::AddParentRef(BSStream &arStream, NiObject *apObject) {
    if (apObject) {
        NiObject *child = apObject->IsKindOf(&NiAVObject::ms_RTTI) ? apObject : 0;
        if (child) {
            const NiNode *pparent = static_cast<NiAVObject *>(child)->GetParent();
            if (pparent && arStream.GetObjectReference(const_cast<NiNode *>(pparent)->GetName().QString())) {
                RefNodeA.Add(*reinterpret_cast<NiAVObject * const *>(&child));
                return true;
            }
        }
    }
    return false;
}
