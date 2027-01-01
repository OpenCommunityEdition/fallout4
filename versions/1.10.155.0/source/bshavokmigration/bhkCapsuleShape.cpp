#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkcapsuleshape.h"
#include "bshavokmigration/bhkconvexshape.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/physics2012/collide/shape/convex/hkpconvexshape.h"
#include "havok/physics2012/collide/shape/heightfield/hkpsphererepshape.h"
#include "havok/physics2012/collide/shape/hkpshape.h"
#include "havok/physics2012/collide/shape/hkpshapebase.h"
#include "havok/source/physics2012/collide/shape/convex/capsule/hkpcapsuleshape.h"

#undef BS_FILE
#define BS_FILE "bhkCapsuleShape.cpp"

NiImplementRTTI(bhkCapsuleShape, bhkConvexShape);

bhkCapsuleShape::~bhkCapsuleShape() {
    Kill();
    --iCount;
}

NiObject *bhkCapsuleShape::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 82);
    return new bhkCapsuleShape;
}

namespace CreateNS_bhkCapsuleShape {

NiObject *Create() {
    return bhkCapsuleShape::CreateObject();
}

}  // namespace CreateNS_bhkCapsuleShape

NiObject *bhkCapsuleShape::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 94);
    bhkCapsuleShape *pobj = new bhkCapsuleShape;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

hkSerializableCinfo &bhkCapsuleShape::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 140);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkCapsuleShapeCinfo), __alignof(hkCapsuleShapeCinfo));
        pInfo = new (pscrapMem) hkCapsuleShapeCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkCapsuleShapeCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkCapsuleShape::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 161);
    if (abCreated && pInfo) {
        hkCapsuleShapeCinfo *pcinfo = static_cast<hkCapsuleShapeCinfo *>(pInfo);
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void bhkCapsuleShape::Init(const hkVector4f &arTop, const hkVector4f &arBottom, float afRad) {
    AutoMemContext memContext(MC_HAVOK_SHAPE, true, BS_FILE, 196);
    hkpCapsuleShape *pCapsuleShape = new hkpCapsuleShape(arTop, arBottom, afRad);
    SethkObject(pCapsuleShape);
    pCapsuleShape->removeReference();
}

void bhkCapsuleShape::SaveBinary(NiStream &arStream) {
    bhkConvexShape::SaveBinary(arStream);
}
