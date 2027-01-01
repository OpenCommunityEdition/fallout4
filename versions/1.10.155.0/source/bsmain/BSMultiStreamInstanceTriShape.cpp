#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bsmain/bsinstancetrishape.h"
#include "bsmain/bsiostream.h"
#include "bsmain/bsmultistreaminstancetrishape.h"
#include "bsmain/bstiostream.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/irendererresourcemanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

#undef BS_FILE
#define BS_FILE "BSMultiStreamInstanceTriShape.cpp"

NiObject *BSMultiStreamInstanceTriShape::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 34);
    BSMultiStreamInstanceTriShape *pkObject = new BSMultiStreamInstanceTriShape;
    BSTriShape::CopyMembers(pkObject, kCloning);
    pkObject->uiNumTrianglesPerInstance = uiNumTrianglesPerInstance;
    pkObject->uiMaxInstancesPerGroup = uiMaxInstancesPerGroup;
    pkObject->fMaxFar = fMaxFar;
    return pkObject;
}

BSMultiStreamInstanceTriShape::InstanceGroup::InstanceGroup(const NiPoint3 &arCenter, const NiPoint3 &arHalfExtends, bool abVisible,
    unsigned int auiNumTriangles, unsigned int auiInstanceCount, BSIStream *apIStream,
    unsigned int auiFloatsPerInstance) : Bound(arCenter, arHalfExtends) {
    uiNumTriangles = auiNumTriangles;
    uiInstanceCount = auiInstanceCount;
    bVisible = abVisible;
    bHidden = false;
    unsigned int uisize = static_cast<unsigned __int64>(auiInstanceCount * auiFloatsPerInstance) * 2;
    void *pbuf = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(0x40000, 8);
    apIStream->Read(pbuf, uisize);
    pVertexStream = IRendererResourceManager::pInstance->CreateVertexBuffer(uisize, pbuf, 0, 0);
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pbuf);
}

BSMultiStreamInstanceTriShape::InstanceGroup::~InstanceGroup() {
    IRendererResourceManager::pInstance->DecRefVertexBuffer(pVertexStream);
}

BSMultiStreamInstanceTriShape::BSMultiStreamInstanceTriShape(BSTriShape *apTriShape,
    unsigned int auiMaxInstances) : uiNumTrianglesPerInstance(0), uiMaxInstancesPerGroup(0), fMaxFar(0.0f), pfInstanceDataBuffer(0),
    uiCurrentGroupInstanceCount(0), uiCurrentGroupFloatsPerInstance(0), uiActiveGroupCount(0) {
    NiCloningProcess kclone;
    apTriShape->CopyMembers(this, kclone);
    SetVertexDesc(GetVertexDesc() | 0x8000000000000080);
    ucType = 10;
    uiMaxInstancesPerGroup = IRendererResourceManager::pInstance->UpdateIndexBufferForInstancing(this, auiMaxInstances);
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

bool BSMultiStreamInstanceTriShape::GetIsAddingInstances() const {
    return pfInstanceDataBuffer != 0;
}

unsigned int BSMultiStreamInstanceTriShape::GetVisibleGroupsTriangleCount() const {
    unsigned int uitotal = 0;
    for (unsigned int i = 0; i < GroupsA.QSize(); ++i) {
        if (GroupsA[i] && GroupsA[i]->bVisible)
            uitotal += GroupsA[i]->uiNumTriangles;
    }
    return uitotal;
}
