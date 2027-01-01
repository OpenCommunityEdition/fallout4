#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkconvexshape.h"
#include "bshavokmigration/bhkconvextransformshape.h"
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
#include "havok/physics2012/collide/shape/convex/convextransform/hkpconvextransformshape.h"

#undef BS_FILE
#define BS_FILE "bhkConvexTransformShape.cpp"

NiImplementRTTI(bhkConvexTransformShape, bhkConvexShape);

void hkConvexTransformShapeCinfo::Scale(float afScale) {
    m_transform.getTranslation().mul4(hkSimdFloat32(afScale));
}

bhkConvexTransformShape::~bhkConvexTransformShape() {
    Kill();
    --iCount;
}

void bhkConvexTransformShape::CopyCinfo(hkConvexTransformShapeCinfo &arInfo) {
    bhkConvexShape::CopyCinfo(arInfo);
    arInfo.m_childShape = GetChildhkShape();
    GetTransform(arInfo.m_transform);
}

NiObject *bhkConvexTransformShape::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 62);
    return new bhkConvexTransformShape;
}

namespace CreateNS_bhkConvexTransformShape {

NiObject *Create() {
    return bhkConvexTransformShape::CreateObject();
}

}  // namespace CreateNS_bhkConvexTransformShape

NiObject *bhkConvexTransformShape::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 74);
    bhkConvexTransformShape *pobj = new bhkConvexTransformShape;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

void bhkConvexTransformShape::CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData) {
    hkConvexTransformShapeCinfo &cinfo = GetCinfo();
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

hkSerializableCinfo &bhkConvexTransformShape::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 136);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkConvexTransformShapeCinfo), __alignof(hkConvexTransformShapeCinfo));
        pInfo = new (pscrapMem) hkConvexTransformShapeCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkConvexTransformShapeCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkConvexTransformShape::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 158);
    if (abCreated && pInfo) {
        hkConvexTransformShapeCinfo *pcinfo = static_cast<hkConvexTransformShapeCinfo *>(pInfo);
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void bhkConvexTransformShape::Init(const hkSerializableCinfo &arInfo) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 177);
    const hkConvexTransformShapeCinfo &info = static_cast<const hkConvexTransformShapeCinfo &>(arInfo);
    hkpConvexTransformShape *po = new hkpConvexTransformShape(info.m_childShape, info.m_transform);
    SethkObject(po);
    po->removeReference();
    PostInit(arInfo);

    bhkShape *pshape = GetChildShape();
    if (pshape)
        uiMaterialCRC = pshape->QMaterial();
}

void bhkConvexTransformShape::LoadBinary(NiStream &arStream) {
    arStream.ReadLinkID();
    bhkConvexShape::LoadBinary(arStream);
    GetCinfo().m_childShape = 0;

    if (arStream.m_BSStreamHeader.uiVersion < 47)
        GetCinfo().Scale(bhkMigrationConvert::fHkScaleConversionSC);
}

void bhkConvexTransformShape::SaveBinary(NiStream &arStream) {
    bhkShape *pshape = GetChildShape();
    arStream.SaveLinkID(pshape);
    bhkConvexShape::SaveBinary(arStream);
}

void bhkConvexTransformShape::LinkObject(NiStream &arStream) {
    hkConvexTransformShapeCinfo &cinfo = GetCinfo();
    bhkShape *pshape = static_cast<bhkShape *>(arStream.GetObjectFromLinkID());
    cinfo.m_childShape = pshape ? static_cast<hkpConvexShape *>(pshape->Gethk()) : 0;
    bhkConvexShape::LinkObject(arStream);
}

bool bhkConvexTransformShape::RegisterStreamables(NiStream &arStream) {
    bhkShape *pshape = GetChildShape();
    if (pshape)
        pshape->RegisterStreamables(arStream);
    return bhkConvexShape::RegisterStreamables(arStream);
}

void bhkConvexTransformShape::AddbhkShapeRef() {
    bhkShape *pshape = GetChildShape();
    if (pshape)
        pshape->IncRefCount();
}

void bhkConvexTransformShape::RembhkShapeRef() {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 337);
    bhkShape *pshape = GetChildShape();
    if (pshape)
        pshape->DecRefCount();
}

void bhkConvexTransformShape::Link(bool abAttach) {
    if (abAttach)
        AddbhkShapeRef();
    else
        RembhkShapeRef();
    bhkConvexShape::Link(abAttach);
}

bool bhkConvexTransformShape::CanShare(NiCloningProcess &arCloneData) const {
    bool bshare = bhkShape::CanShare(arCloneData);
    if (bshare) {
        bhkShape *pshape = GetChildShape();
        if (pshape)
            bshare = pshape->CanShare(arCloneData);
    }
    return bshare;
}

void bhkConvexTransformShape::BuildDisplayGeometry(NiNode *apNode, const NiColor &arDefColor) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 390);
    hkTransformf trn;
    GetTransform(trn);
    NiTransform nit;
    HK2NIMIGRATION(nit, trn);
    NiNode *pnode = new NiNode;
    pnode->SetName(BSFixedString("bhkConvexTransformShape"));
    apNode->AttachChild(pnode, true);
    pnode->SetTranslate(nit.m_Translate);
    pnode->SetRotate(nit.m_Rotate);

    bhkShape *ps = GetChildShape();
    if (ps)
        ps->BuildDisplayGeometry(pnode, arDefColor);
}

void hkConvexTransformShapeCinfo::WriteCInfo(NiStream &arStream) const {
    hkConvexShapeCinfo::WriteCInfo(arStream);
    unsigned int uitmp = 0;
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), m_transform);
}

bool bhkConvexTransformShape::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    hkConvexTransformShapeCinfo &cinfo = static_cast<hkConvexTransformShapeCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}
