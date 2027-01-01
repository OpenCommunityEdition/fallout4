#include <string.h>
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "bshavok/bsconnectpoint.h"
#include "bshavok/bsconnectpoint.local.h"
#include "bsshader/bsfadenode.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#ifdef BETAVERSION
#include "bshavok/bsconnectpointprocess.local.h"
#endif

namespace BSConnectPoint {

ConnectPointName::ConnectPointName(const BSFixedString &arName) {
    Init(arName);
}

}  // namespace BSConnectPoint

BSConnectPoint::ConnectPointName::ConnectPointName(const BSFixedString &arName, const char *apSuffix) {
    Init(arName);
    if (apSuffix) {
        char *psuffix = SuffixA;
        char *pend = &psuffix[128];
        const char *s = apSuffix;
        while (*s && psuffix < pend) {
            char c = *s++;
            *psuffix++ = c;
        }
        *psuffix = '\0';
    }
}

namespace BSConnectPoint {

#ifdef BETAVERSION
NiNode *ConnectPointFinder::QRoot() const {
    return spRoot;
}

bool ConnectPointFinder::QFound() const {
    return ParentA.QSize() != 0 || ChildA.QSize() != 0;
}
#endif

}  // namespace BSConnectPoint

const char *BSConnectPoint::ConnectPointName::QBaseName() const {
    return BaseNameA;
}

namespace BSConnectPoint {

const char *ConnectPointName::QSuffix() const {
    return SuffixA;
}

void ConnectPointName::SetSuffix(const char *apSuffix) {
    char *psuffix = SuffixA;
    char *pend = psuffix + sizeof(SuffixA);
    if (apSuffix) {
        while (*apSuffix && psuffix < pend)
            *psuffix++ = *apSuffix++;
    }
    *psuffix = 0;
}

bool ConnectPointName::BaseEqual(const ConnectPointName &arSrc) const { return strcmp(BaseNameA, arSrc.BaseNameA) == 0; }

}  // namespace BSConnectPoint

bool BSConnectPoint::ConnectPointName::operator==(const BSConnectPoint::ConnectPointName &arSrc) const {
    bool bequal = true;
    if (SuffixA[0] && arSrc.SuffixA[0])
        bequal = !BSstricmp(SuffixA, arSrc.SuffixA);
    if (bequal && !BSstrcmp(BaseNameA, arSrc.BaseNameA))
        return true;
    return false;
}

BSFixedString BSConnectPoint::ConnectPointName::GetFullName(const char *apPrefix, const char *apExtraBase) {
    BSStringT<char, 256, FixedLengthMemoryManagementPol> builder;
    if (apPrefix)
        builder += apPrefix;
    builder += BaseNameA;
    if (apExtraBase)
        builder += apExtraBase;
    builder += "|";
    builder += SuffixA;
    return BSFixedString(builder.QString());
}

namespace BSConnectPoint {

const BSFixedString Children::TagS("CPT");

NiObject *Children::CreateClone(NiCloningProcess &arCloningProcess) {
    return this;
}

void Children::CopyMembers(Children *apChildren, NiCloningProcess &arCloningProcess) {}

}  // namespace BSConnectPoint

void BSConnectPoint::Children::LinkObject(NiStream &arStream) {
    NiExtraData::LinkObject(arStream);
    if (arStream.m_BSStreamHeader.uiVersion - 106 <= 8) {
        for (unsigned int i = 0; i < ChildA.QSize(); ++i)
            arStream.GetObjectFromLinkID();
    }
}

namespace BSConnectPoint {

#ifdef BETAVERSION
void Children::CheckSkin(NiAVObject *apObject) {}
#endif

bool Children::RegisterStreamables(NiStream &arStream) {
    return NiExtraData::RegisterStreamables(arStream);
}

bool Children::IsEqual(NiObject *apObject) {
    return NiExtraData::IsEqual(apObject);
}

}  // namespace BSConnectPoint

NiObject *BSConnectPoint::Children::CreateObject() {
    Children *pf = new Children;
    pf->SetName(BSFixedString::QEmptyString());
    return pf;
}

namespace BSConnectPoint { namespace CreateNS_Children {

NiObject *Create() {
    return Children::CreateObject();
}

}}  // namespace BSConnectPoint::CreateNS_Children

namespace BSConnectPoint {

bool GetNewName(const BSFixedString &arOldName, const char *apSuffix, BSFixedString &arDest) {
    bool bres = false;
    if (apSuffix && *apSuffix) {
        const char *pfoundSuffix = arOldName.QString();
        const char *poldName = static_cast<const char *>(strrchr(pfoundSuffix, 124));
        if (poldName && poldName[1] == '0') {
            __int64 prefixLen = poldName - pfoundSuffix + 1;
            unsigned __int64 len = BSstrlen(apSuffix);
            bres = static_cast<unsigned __int64>(prefixLen + 1 + len) < 256;
            if (bres) {
                char newNameA[256];
                BSstrncpy(newNameA, pfoundSuffix, prefixLen);
                BSstrncpy(&newNameA[prefixLen], apSuffix, len);
                arDest = BSFixedString(newNameA);
            }
        } else {
            bres = false;
        }
    }
    if (!bres)
        arDest = arOldName;
    return bres;
}

Parent::Parent() : Rot(NiQuaternion::IDENTITY), Pos(NiPoint3::ZERO), fScale(1.0f) {}

Parent::Parent(const Parent &arSource) {
    ParentName = arSource.ParentName;
    Name = arSource.Name;
    Rot = arSource.Rot;
    Pos = arSource.Pos;
    fScale = arSource.fScale;
}

}  // namespace BSConnectPoint

void BSConnectPoint::Parent::LoadBinary(NiStream &arStream) {
    if (arStream.m_BSStreamHeader.uiVersion < 115) {
        if (arStream.m_BSStreamHeader.uiVersion >= 106)
            arStream.ReadLinkID();
        arStream.LoadCStringAsFixedString(Name);
        Rot.LoadBinary(arStream);
        Pos.LoadBinary(arStream);
        NiStreamLoadBinary(arStream, fScale);
        arStream.LoadCStringAsFixedString(ParentName);
    } else {
        arStream.LoadCStringAsFixedString(ParentName);
        arStream.LoadCStringAsFixedString(Name);
        Rot.LoadBinary(arStream);
        Pos.LoadBinary(arStream);
        NiStreamLoadBinary(arStream, fScale);
    }
}

namespace BSConnectPoint {

void Parent::LinkObject(NiStream &arStream) {
    if (arStream.m_BSStreamHeader.uiVersion - 106 <= 8)
        arStream.GetObjectFromLinkID();
}

}  // namespace BSConnectPoint

namespace BSConnectPoint { namespace {

NiNode *FindRoot(NiAVObject *apObject) {
    BSFadeNode *pFadeNode = 0;
    while (apObject) {
        pFadeNode = apObject->IsFadeNode();
        if (pFadeNode)
            break;
        NiNode *pfn = apObject->GetParent();
        if (pfn) {
            apObject = pfn;
            continue;
        }
        pFadeNode = static_cast<BSFadeNode *>(apObject->IsNode());
        if (!pFadeNode)
            continue;
        break;
    }
    return pFadeNode;
}

}}  // namespace BSConnectPoint

namespace BSConnectPoint {

const BSFixedString Parents::TagS("CPA");

Parents::Parents() : NiExtraData(TagS) {}

NiObject *Parents::CreateClone(NiCloningProcess &arCloningProcess) {
    return this;
}

void Parents::CopyMembers(Parents *apParents, NiCloningProcess &arCloningProcess) {}

bool Parents::RegisterStreamables(NiStream &arStream) {
    return NiExtraData::RegisterStreamables(arStream);
}

bool Parents::IsEqual(NiObject *apObject) {
    return NiExtraData::IsEqual(apObject);
}

}  // namespace BSConnectPoint

NiObject *BSConnectPoint::Parents::CreateObject() {
    Parents *pf = new Parents;
    pf->SetName(BSFixedString::QEmptyString());
    return pf;
}

namespace BSConnectPoint { namespace CreateNS_Parents {

NiObject *Create() {
    return Parents::CreateObject();
}

}}  // namespace BSConnectPoint::CreateNS_Parents

namespace BSConnectPoint {

const BSFixedString ChildOrigin::TagS("ChildOrigin");

NiObject *ChildOrigin::CreateClone(NiCloningProcess &arCloningProcess) {
    return this;
}

void ChildOrigin::CopyMembers(ChildOrigin *apChildOrigin, NiCloningProcess &arCloningProcess) {}

}  // namespace BSConnectPoint
