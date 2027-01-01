#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkheightfieldshape.h"
#include "bshavokmigration/bhkplaneshape.h"
#include "bshavokmigration/bhkserializable.h"
#include "bshavokmigration/bhkshape.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"

#undef BS_FILE
#define BS_FILE "bhkPlaneShape.cpp"

NiImplementRTTI(bhkPlaneShape, bhkHeightFieldShape);

bhkPlaneShape::~bhkPlaneShape() {
    Kill();
    --iCount;
}

NiObject *bhkPlaneShape::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 65);
    return new bhkPlaneShape;
}

namespace CreateNS_bhkPlaneShape {

NiObject *Create() {
    return bhkPlaneShape::CreateObject();
}

}  // namespace CreateNS_bhkPlaneShape

NiObject *bhkPlaneShape::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 77);
    bhkPlaneShape *pobj = new bhkPlaneShape;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

hkSerializableCinfo &bhkPlaneShape::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 122);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkPlaneShapeCinfo), __alignof(hkPlaneShapeCinfo));
        pInfo = new (pscrapMem) hkPlaneShapeCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkPlaneShapeCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkPlaneShape::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 144);
    if (abCreated && pInfo) {
        hkPlaneShapeCinfo *pcinfo = static_cast<hkPlaneShapeCinfo *>(pInfo);
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void bhkPlaneShape::SaveBinary(NiStream &arStream) {
    bhkShape::SaveBinary(arStream);
}

bool bhkPlaneShape::WriteCInfo(NiStream &arStream) {
    bhkSerializable::WriteCInfo(arStream);
    return false;
}
