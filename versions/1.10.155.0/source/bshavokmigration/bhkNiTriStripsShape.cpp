#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "bshavokmigration/bhknitristripsshape.h"
#include "bshavokmigration/bhknitristripsshape.local.h"
#include "bshavokmigration/bhkrefobject.h"
#include "bshavokmigration/bhkshape.h"
#include "bshavokmigration/bhkshapecollection.h"
#include "bshavokmigration/hknitristripsshape.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/nitrishape.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/common/base/object/hkbaseobject.h"
#include "havok/common/base/object/hkreferencedobject.h"

#undef BS_FILE
#define BS_FILE "bhkNiTriStripsShape.cpp"

NiImplementRTTI(bhkNiTriStripsShape, bhkShapeCollection);

bhkNiTriStripsShape::~bhkNiTriStripsShape() {
    Kill();
    --iCount;
}

void bhkNiTriStripsShape::CopyCinfo(hkNiTriStripsShapeCinfo &arInfo) {
    bhkShape::CopyCinfo(arInfo);
    if (phkObject) {
        static_cast<hkNiTriStripsShape *>(phkObject)->CopyCinfo(arInfo);
    } else {
        arInfo.Scale.fX = 1.0f;
        arInfo.Scale.fY = 1.0f;
        arInfo.Scale.fZ = 1.0f;
    }
}

NiObject *bhkNiTriStripsShape::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 68);
    return new bhkNiTriStripsShape;
}

namespace CreateNS_bhkNiTriStripsShape {

NiObject *Create() {
    return bhkNiTriStripsShape::CreateObject();
}

}  // namespace CreateNS_bhkNiTriStripsShape

NiObject *bhkNiTriStripsShape::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 80);
    bhkNiTriStripsShape *pobj = new bhkNiTriStripsShape;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

namespace {

AddObjectFunctor::AddObjectFunctor(bhkNiTriStripsShape &arAddTo, int aiFilter, const BSFixedString &arParentName) : rAddToShape(arAddTo),
                                   iFilter(aiFilter), bWasAdded(false), ParentName(arParentName) {}

bool AddObjectFunctor::QWasAdded() const {
    return bWasAdded;
}

}  // namespace

void bhkNiTriStripsShape::Add(NiTriShape *apShape, int aiFilter) {}

void bhkNiTriStripsShape::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 713);
    if (abCreated && pInfo) {
        hkNiTriStripsShapeCinfo *pcinfo = static_cast<hkNiTriStripsShapeCinfo *>(pInfo);
        pcinfo->~hkNiTriStripsShapeCinfo();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void hkNiTriStripsShapeCinfo::WriteCInfo(NiStream &arStream) const {
    hkShapeCinfo::WriteCInfo(arStream);
    NiStreamSaveBinary(arStream, m_radius);
    int iValue = 0;
    NiStreamSaveBinary(arStream, iValue);
    NiStreamSaveBinary(arStream, iValue);
    NiStreamSaveBinary(arStream, iValue);
    NiStreamSaveBinary(arStream, iValue);
    NiStreamSaveBinary(arStream, iValue);
    unsigned int uiGrowBy = pShapesA.GetGrowBy();
    NiStreamSaveBinary(arStream, uiGrowBy);
    NiStreamSaveBinary(arStream, Scale);
}

bool bhkNiTriStripsShape::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    hkNiTriStripsShapeCinfo &cinfo = static_cast<hkNiTriStripsShapeCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}

bool bhkNiTriStripsShape::CanShare(NiCloningProcess &arCloneData) const {
    return bhkShape::CanShare(arCloneData);
}
