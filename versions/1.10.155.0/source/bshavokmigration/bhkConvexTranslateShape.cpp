#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkconvexshape.h"
#include "bshavokmigration/bhkconvextranslateshape.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/niviewerstrings.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/physics2012/collide/shape/convex/convextranslate/hkpconvextranslateshape.h"

#undef BS_FILE
#define BS_FILE "bhkConvexTranslateShape.cpp"

NiImplementRTTI(bhkConvexTranslateShape, bhkConvexShape);

void hkConvexTranslateShapeCinfo::Scale(float afScale) {
    m_translation.mul4(hkSimdFloat32(afScale));
}

bhkConvexTranslateShape::~bhkConvexTranslateShape() {
    Kill();
    --iCount;
}

void bhkConvexTranslateShape::CopyCinfo(hkConvexTranslateShapeCinfo &arInfo) {
    bhkConvexShape::CopyCinfo(arInfo);
    arInfo.m_childShape = GetChildhkShape();
    GetTranslation(arInfo.m_translation);
}

NiObject *bhkConvexTranslateShape::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 62);
    return new bhkConvexTranslateShape;
}

namespace CreateNS_bhkConvexTranslateShape {

NiObject *Create() {
    return bhkConvexTranslateShape::CreateObject();
}

}  // namespace CreateNS_bhkConvexTranslateShape

NiObject *bhkConvexTranslateShape::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 74);
    bhkConvexTranslateShape *pobj = new bhkConvexTranslateShape;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

void bhkConvexTranslateShape::CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData) {
    hkConvexTranslateShapeCinfo &cinfo = GetCinfo();
    bhkShape *pshape = bhkShape::Getbhk(cinfo.m_childShape);
    float fscale = arCloneData.QScaleU();

    bool bclone = false;
    if (fscale != 1.0f) {
        cinfo.Scale(fscale);
        bclone = true;
    } else if (pshape && !pshape->CanShare(arCloneData)) {
        bclone = true;
    }

    if (bclone) {
        bhkShape *pclone = static_cast<bhkShape *>(pshape->CreateClone(arCloneData));
        cinfo.m_childShape = static_cast<hkpConvexShape *>(pclone->Gethk());
    }

    bhkConvexShape::CopyMembers(apDest, arCloneData);
}

void bhkConvexTranslateShape::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 158);
    if (abCreated && pInfo) {
        hkConvexTranslateShapeCinfo *pcinfo = static_cast<hkConvexTranslateShapeCinfo *>(pInfo);
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void bhkConvexTranslateShape::Init(const hkSerializableCinfo &arInfo) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 177);
    const hkConvexTranslateShapeCinfo &info = static_cast<const hkConvexTranslateShapeCinfo &>(arInfo);
    hkpConvexTranslateShape *po = new hkpConvexTranslateShape(info.m_childShape, info.m_translation);
    SethkObject(po);
    po->removeReference();
    PostInit(arInfo);

    bhkShape *pshape = GetChildShape();
    if (pshape)
        uiMaterialCRC = pshape->QMaterial();
}

void bhkConvexTranslateShape::LoadBinary(NiStream &arStream) {
    arStream.ReadLinkID();
    bhkConvexShape::LoadBinary(arStream);
    GetCinfo().m_childShape = 0;

    if (arStream.m_BSStreamHeader.uiVersion < 47)
        GetCinfo().Scale(bhkMigrationConvert::fHkScaleConversionSC);
}

void bhkConvexTranslateShape::SaveBinary(NiStream &arStream) {
    bhkShape *pshape = GetChildShape();
    arStream.SaveLinkID(pshape);
    bhkConvexShape::SaveBinary(arStream);
}

void bhkConvexTranslateShape::LinkObject(NiStream &arStream) {
    hkConvexTranslateShapeCinfo &cinfo = GetCinfo();
    bhkShape *pshape = static_cast<bhkShape *>(arStream.GetObjectFromLinkID());
    cinfo.m_childShape = pshape ? static_cast<hkpConvexShape *>(pshape->Gethk()) : 0;
    bhkConvexShape::LinkObject(arStream);
}

bool bhkConvexTranslateShape::RegisterStreamables(NiStream &arStream) {
    bhkShape *pshape = GetChildShape();
    if (pshape)
        pshape->RegisterStreamables(arStream);
    return bhkConvexShape::RegisterStreamables(arStream);
}

void bhkConvexTranslateShape::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 297);
    bhkConvexShape::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));

    NiPoint3 nit;
    HK2NIMIGRATION(nit, GethkTranslation());
    apStrings->Add(nit.GetViewerString("Trans"));

    bhkShape *ps = GetChildShape();
    if (ps)
        ps->GetViewerStrings(apStrings);
}

void bhkConvexTranslateShape::AddbhkShapeRef() {
    bhkShape *pshape = GetChildShape();
    if (pshape)
        pshape->IncRefCount();
}

void bhkConvexTranslateShape::RembhkShapeRef() {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 334);
    bhkShape *pshape = GetChildShape();
    if (pshape)
        pshape->DecRefCount();
}

void bhkConvexTranslateShape::Link(bool abAttach) {
    if (abAttach)
        AddbhkShapeRef();
    else
        RembhkShapeRef();
    bhkConvexShape::Link(abAttach);
}

bool bhkConvexTranslateShape::CanShare(NiCloningProcess &arCloneData) const {
    bool bshare = bhkShape::CanShare(arCloneData);
    if (bshare) {
        bhkShape *pshape = GetChildShape();
        if (pshape)
            bshare = pshape->CanShare(arCloneData);
    }
    return bshare;
}

void bhkConvexTranslateShape::BuildDisplayGeometry(NiNode *apNode, const NiColor &arDefColor) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 387);
    hkVector4f trn;
    GetTranslation(trn);
    NiPoint3 nit;
    HK2NIMIGRATION(nit, trn);
    NiNode *pnode = new NiNode;
    pnode->SetName(BSFixedString("bhkConvexTranslateShape"));
    apNode->AttachChild(pnode, true);
    pnode->SetTranslate(nit);

    bhkShape *ps = GetChildShape();
    if (ps)
        ps->BuildDisplayGeometry(pnode, arDefColor);
}

void hkConvexTranslateShapeCinfo::WriteCInfo(NiStream &arStream) const {
    hkConvexShapeCinfo::WriteCInfo(arStream);
    unsigned int uitmp = 0;
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), m_translation);
}

bool bhkConvexTranslateShape::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    hkConvexTranslateShapeCinfo &cinfo = static_cast<hkConvexTranslateShapeCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}
