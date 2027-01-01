#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bsmain/bsinstancetrishape.h"
#include "bsmain/bsmultistreaminstancetrishape.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/irendererresourcemanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"

BSMultiStreamInstanceTriShape::InstanceGroup::~InstanceGroup() {
    IRendererResourceManager::pInstance->DecRefVertexBuffer(pVertexStream);
}

BSMultiStreamInstanceTriShape::BSMultiStreamInstanceTriShape() : uiNumTrianglesPerInstance(0), uiMaxInstancesPerGroup(0), fMaxFar(0.0f),
                                                             pfInstanceDataBuffer(0), uiCurrentGroupInstanceCount(0),
                                                             uiCurrentGroupFloatsPerInstance(0), uiActiveGroupCount(0) {
    ucType = 10;
}

void BSMultiStreamInstanceTriShape::CopyMembers(BSMultiStreamInstanceTriShape *pkDest, NiCloningProcess &kCloning) {
    BSTriShape::CopyMembers(pkDest, kCloning);
    pkDest->uiNumTrianglesPerInstance = uiNumTrianglesPerInstance;
    pkDest->uiMaxInstancesPerGroup = uiMaxInstancesPerGroup;
    pkDest->fMaxFar = fMaxFar;
}

void BSMultiStreamInstanceTriShape::BeginAddingInstances(unsigned int auiFloatsPerInstance) {
    uiCurrentGroupFloatsPerInstance = auiFloatsPerInstance;
    uiCurrentGroupInstanceCount = 0;
    pfInstanceDataBuffer = static_cast<unsigned short *>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(0x40000, 8));
}
