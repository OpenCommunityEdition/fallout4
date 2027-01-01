#include "bscore/bsspinlock.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "gamebryo/corelibs/nimain/bsdynamictrishape.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/irendererresourcemanager.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

namespace BSGraphics { extern BSGraphics::Renderer gRenderer; }
void _NiFree(void *);
namespace BSGraphics { extern Renderer gRenderer; }

BSDynamicTriShape::~BSDynamicTriShape() {
    if (pDynamicData)
        _NiFree(pDynamicData);
    if (QRendererData()) {
        IRendererResourceManager::pInstance->DecRefDynamicTriShape(QRendererData());
        SetRendererData(0);
    }
    BSGraphics::gRenderer.CleanupDynamicTriShapeData(DynamicData);
}

void *BSDynamicTriShape::LockDynamicData() {
    DynamicDataAccessSpinLock.Lock(0);
    return pDynamicData;
}

const void *BSDynamicTriShape::LockDynamicDataForRead() {
    DynamicDataAccessSpinLock.Lock(0);
    return pDynamicData;
}

void BSDynamicTriShape::UnlockDynamicData() {
    DynamicDataAccessSpinLock.Unlock();
}

void BSDynamicTriShape::SetDynamicDataSize(unsigned int auiDynamicDataSize) {
    if (auiDynamicDataSize == uiDynamicDataSize)
        return;
    _NiFree(pDynamicData);
    void *mem = _NiMalloc(auiDynamicDataSize);
    pDynamicData = mem;
    uiDynamicDataSize = auiDynamicDataSize;
    BSGraphics::gRenderer.CleanupDynamicTriShapeData(DynamicData);
    BSGraphics::gRenderer.BuildDynamicTriShapeData(DynamicData, uiDynamicDataSize);
}

namespace CreateNS_BSDynamicTriShape {

NiObject *Create() {
    return BSDynamicTriShape::CreateObject();
}

}  // namespace CreateNS_BSDynamicTriShape

void BSDynamicTriShape::LinkObject(NiStream &kStream) {
    BSTriShape::LinkObject(kStream);
}

bool BSDynamicTriShape::RegisterStreamables(NiStream &kStream) {
    return BSTriShape::RegisterStreamables(kStream);
}

void BSDynamicTriShape::SaveBinary(NiStream &kStream) {
    BSTriShape::SaveBinary(kStream);
    NiBinaryStream *s = &kStream.Ostr();
    s->Write(&uiDynamicDataSize, 4);
}

bool BSDynamicTriShape::IsEqual(NiObject *pkObject) {
    return false;
}
