#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkpackednitristripsshape.h"
#include "bshavokmigration/bhkshape.h"
#include "bshavokmigration/bhkshapecollection.h"
#include "bshavokmigration/hknitristripsshape.h"
#include "bshavokmigration/hkpackednitristripsshape.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/physics2012/collide/shape/compound/collection/hkpshapecollection.h"
#include "havok/physics2012/collide/shape/hkpshape.h"
#include "havok/physics2012/collide/shape/hkpshapebase.h"

#undef BS_FILE
#define BS_FILE "bhkPackedNiTriStripsShape.cpp"

NiImplementRTTI(bhkPackedNiTriStripsShape, bhkShapeCollection);

bhkPackedNiTriStripsShape::~bhkPackedNiTriStripsShape() {
    Kill();
    --iCount;
}

NiObject *bhkPackedNiTriStripsShape::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 70);
    return new bhkPackedNiTriStripsShape;
}

namespace CreateNS_bhkPackedNiTriStripsShape {

NiObject *Create() {
    return bhkPackedNiTriStripsShape::CreateObject();
}

}  // namespace CreateNS_bhkPackedNiTriStripsShape

NiObject *bhkPackedNiTriStripsShape::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 82);
    bhkPackedNiTriStripsShape *pobj = new bhkPackedNiTriStripsShape;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

hkSerializableCinfo &bhkPackedNiTriStripsShape::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 124);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkPackedNiTriStripsShapeCinfo), __alignof(hkPackedNiTriStripsShapeCinfo));
        pInfo = new (pscrapMem) hkPackedNiTriStripsShapeCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkPackedNiTriStripsShapeCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkPackedNiTriStripsShape::Init(const hkNiTriStripsShapeCinfo &arInfo) {
    AutoMemContext memContext(MC_HAVOK_SHAPE, true, BS_FILE, 164);
    hkPackedNiTriStripsShape *pPackedNiTriStripsShape = new hkPackedNiTriStripsShape(arInfo);
    SethkObject(pPackedNiTriStripsShape);
    pPackedNiTriStripsShape->removeReference();
    PostInit(arInfo);
}

void bhkPackedNiTriStripsShape::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 535);
    if (abCreated && pInfo) {
        hkPackedNiTriStripsShapeCinfo *pcinfo = static_cast<hkPackedNiTriStripsShapeCinfo *>(pInfo);
        pcinfo->~hkPackedNiTriStripsShapeCinfo();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

bool bhkPackedNiTriStripsShape::CanShare(NiCloningProcess &arCloneData) const {
    return bhkShape::CanShare(arCloneData);
}

void hkPackedNiTriStripsShapeCinfo::WriteCInfo(NiStream &arStream) const {
    hkShapeCinfo::WriteCInfo(arStream);
    unsigned int uitmp = 0;
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), fRadius);
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), vScale);
}

bool bhkPackedNiTriStripsShape::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    hkPackedNiTriStripsShapeCinfo &cinfo = static_cast<hkPackedNiTriStripsShapeCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}
