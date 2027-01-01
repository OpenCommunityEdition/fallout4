#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkboxshape.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/niviewerstrings.h"
#include "havok/physics2012/collide/shape/convex/box/hkpboxshape.h"

#undef BS_FILE
#define BS_FILE "bhkBoxShape.cpp"

NiImplementRTTI(bhkBoxShape, bhkConvexShape);

void hkBoxShapeCinfo::Scale(float afScale) {
    m_halfExtents.mul4(afScale);
}

bhkBoxShape::~bhkBoxShape() {
    Kill();
    --iCount;
}

void bhkBoxShape::CopyCinfo(hkBoxShapeCinfo &arInfo) {
    bhkConvexShape::CopyCinfo(arInfo);
    arInfo.m_halfExtents = GethkHalfExtents();
}

NiObject *bhkBoxShape::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 58);
    return new bhkBoxShape;
}

namespace CreateNS_bhkBoxShape {

NiObject *Create() {
    return bhkBoxShape::CreateObject();
}

}  // namespace CreateNS_bhkBoxShape

NiObject *bhkBoxShape::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 71);
    bhkBoxShape *pobj = new bhkBoxShape;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

void bhkBoxShape::CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData) {
    hkBoxShapeCinfo &cinfo = GetCinfo();
    float fscale = arCloneData.QScaleU();
    cinfo.Scale(fscale);
    bhkConvexShape::CopyMembers(apDest, arCloneData);
}

void bhkBoxShape::LoadBinary(NiStream &arStream) {
    bhkConvexShape::LoadBinary(arStream);
    if (arStream.m_BSStreamHeader.uiVersion < 47) {
        hkBoxShapeCinfo &cinfo = GetCinfo();
        cinfo.Scale(bhkMigrationConvert::fHkScaleConversionSC);
    }
}

void bhkBoxShape::SaveBinary(NiStream &arStream) {
    bhkConvexShape::SaveBinary(arStream);
}

hkSerializableCinfo &bhkBoxShape::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 169);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkBoxShapeCinfo), 16);
        pInfo = new (pscrapMem) hkBoxShapeCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkBoxShapeCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkBoxShape::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 190);
    if (abCreated && pInfo) {
        hkBoxShapeCinfo *pcinfo = static_cast<hkBoxShapeCinfo *>(pInfo);
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void bhkBoxShape::Init(const hkSerializableCinfo &arInfo) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 209);
    const hkBoxShapeCinfo &info = static_cast<const hkBoxShapeCinfo &>(arInfo);
    hkVector4f hkv;
    hkpBoxShape *po = new hkpBoxShape(info.m_halfExtents.ToHK(hkv), info.m_radius);
    SethkObject(po);
    po->removeReference();
    PostInit(arInfo);
}

void bhkBoxShape::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 229);
    bhkConvexShape::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    apStrings->Add(GetHalfExtents().GetViewerString("Half Extent"));
}

void bhkBoxShape::BuildDisplayGeometry(NiNode *apNode, const NiColor &arDefColor) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 249);
    const NiColor *pclr = &arDefColor;
    if (eDebugDisplayTypeS != DDT_LAYER) {
        NiColor tempClr;
        GetMaterialColor(uiMaterialCRC, tempClr);
        pclr = &tempClr;
    }
    NiNode *pav = new NiNode;
    if (pav) {
        static BSFixedString dbgGeomNameSC("bhkBoxShape");
        pav->SetName(dbgGeomNameSC);
        apNode->AttachChild(pav, true);
    }
}
