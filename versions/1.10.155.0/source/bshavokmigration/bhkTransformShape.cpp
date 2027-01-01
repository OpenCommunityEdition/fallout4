#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "bshavokmigration/bhkshape.h"
#include "bshavokmigration/bhktransformshape.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/niviewerstrings.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/physics2012/collide/shape/misc/transform/hkptransformshape.h"

#undef BS_FILE
#define BS_FILE "bhkTransformShape.cpp"

NiImplementRTTI(bhkTransformShape, bhkShape);

void hkTransformShapeCinfo::Scale(float afScale) {
    m_transform.Trans.mul4(afScale);
}

bhkTransformShape::~bhkTransformShape() {
    Kill();
    --iCount;
}

void bhkTransformShape::CopyCinfo(hkTransformShapeCinfo &arInfo) {
    bhkShape::CopyCinfo(arInfo);
    arInfo.m_childShape = GetChildhkShape();
    hkTransformf trans;
    GetTransform(trans);
    arInfo.m_transform = trans;
}

NiObject *bhkTransformShape::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 65);
    return new bhkTransformShape;
}

namespace CreateNS_bhkTransformShape {

NiObject *Create() {
    return bhkTransformShape::CreateObject();
}

}  // namespace CreateNS_bhkTransformShape

NiObject *bhkTransformShape::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 77);
    bhkTransformShape *pobj = new bhkTransformShape;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

void bhkTransformShape::CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData) {
    hkTransformShapeCinfo &cinfo = GetCinfo();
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
        cinfo.m_childShape = (pclone->Gethk());
    }

    bhkShape::CopyMembers(apDest, arCloneData);
}

void bhkTransformShape::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 161);
    if (abCreated && pInfo) {
        hkTransformShapeCinfo *pcinfo = static_cast<hkTransformShapeCinfo *>(pInfo);
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void bhkTransformShape::Init(const hkSerializableCinfo &arInfo) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 180);
    const hkTransformShapeCinfo &info = static_cast<const hkTransformShapeCinfo &>(arInfo);
    hkTransformf trans;
    hkpTransformShape *po = new hkpTransformShape(info.m_childShape, info.m_transform.ToHK(trans));
    SethkObject(po);
    po->removeReference();
    PostInit(arInfo);

    bhkShape *pshape = GetChildShape();
    if (pshape)
        uiMaterialCRC = pshape->QMaterial();
}

void bhkTransformShape::LoadBinary(NiStream &arStream) {
    arStream.ReadLinkID();
    bhkShape::LoadBinary(arStream);
    hkTransformShapeCinfo &cinfo = GetCinfo();
    cinfo.m_childShape = 0;

    if (arStream.m_BSStreamHeader.uiVersion < 47)
        GetCinfo().Scale(bhkMigrationConvert::fHkScaleConversionSC);
    if (arStream.m_BSStreamHeader.uiVersion < 50)
        cinfo.m_transform.Rot.Renormalize();
}

void bhkTransformShape::SaveBinary(NiStream &arStream) {
    bhkShape *pshape = GetChildShape();
    arStream.SaveLinkID(pshape);

    // The pointer means nothing in the file.
    hkTransformShapeCinfo &cinfo = GetCinfo();
    cinfo.m_childShape = 0;
    bhkShape::SaveBinary(arStream);
    cinfo.m_childShape = 0;
}

bool bhkTransformShape::RegisterStreamables(NiStream &arStream) {
    bhkShape *pshape = GetChildShape();
    if (pshape)
        pshape->RegisterStreamables(arStream);
    return bhkShape::RegisterStreamables(arStream);
}

void bhkTransformShape::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 325);
    bhkShape::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));

    NiTransform nit;
    HK2NIMIGRATION(nit, GethkTransform());
    apStrings->Add(nit.m_Translate.GetViewerString("Trans"));
    apStrings->Add(nit.m_Rotate.GetViewerString("Rot"));

    bhkShape *ps = GetChildShape();
    if (ps)
        ps->GetViewerStrings(apStrings);
}

void bhkTransformShape::AddbhkShapeRef() {
    bhkShape *pshape = GetChildShape();
    if (pshape)
        pshape->IncRefCount();
}

void bhkTransformShape::RembhkShapeRef() {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 363);
    bhkShape *pshape = GetChildShape();
    if (pshape)
        pshape->DecRefCount();
}

void bhkTransformShape::Link(bool abAttach) {
    if (abAttach)
        AddbhkShapeRef();
    else
        RembhkShapeRef();
    bhkShape::Link(abAttach);
}

bool bhkTransformShape::CanShare(NiCloningProcess &arCloneData) const {
    bool bshare = bhkShape::CanShare(arCloneData);
    if (bshare) {
        bhkShape *pshape = GetChildShape();
        if (pshape)
            bshare = pshape->CanShare(arCloneData);
    }
    return bshare;
}

void bhkTransformShape::BuildDisplayGeometry(NiNode *apNode, const NiColor &arDefColor) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 416);
    hkTransformf trn;
    GetTransform(trn);
    NiTransform nit;
    HK2NIMIGRATION(nit, trn);
    NiNode *pnode = new NiNode;
    pnode->SetName(BSFixedString("bhkTransformShape"));
    apNode->AttachChild(pnode, true);
    pnode->SetTranslate(nit.m_Translate);
    pnode->SetRotate(nit.m_Rotate);

    bhkShape *ps = GetChildShape();
    if (ps)
        ps->BuildDisplayGeometry(pnode, arDefColor);
}

void hkTransformShapeCinfo::WriteCInfo(NiStream &arStream) const {
    hkShapeCinfo::WriteCInfo(arStream);
    unsigned int uitmp = 0;
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), m_transform);
}

bool bhkTransformShape::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    hkTransformShapeCinfo &cinfo = static_cast<hkTransformShapeCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}
