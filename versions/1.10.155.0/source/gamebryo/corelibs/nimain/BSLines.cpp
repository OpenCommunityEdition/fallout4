#include <string.h>
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bslines.h"
#include "gamebryo/corelibs/nimain/irendererresourcemanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"

BSLines::BSLines(void *apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount,
    unsigned int auiLineCount) : BSGeometry(apRendererData, auiVertexDesc) {
    usLineCount = auiLineCount;
    usVertexCount = auiVertexCount;
    ucType = 12;
}

BSLines::BSLines() {
    ucType = 12;
    memset(&usLineCount, 0, 4);
}

BSLines::~BSLines() {
    void *ptr = QRendererData();
    if (ptr) {
        IRendererResourceManager *mgr = IRendererResourceManager::pInstance;
        mgr->DecRefLines(ptr);
        SetRendererData(0);
    }
}

void BSLines::CopyMembers(BSLines *pkDest, NiCloningProcess &kCloning) {
    BSGeometry::CopyMembers(pkDest, kCloning);
    if (pkDest->QRendererData())
        IRendererResourceManager::pInstance->DecRefLines(pkDest->QRendererData());
    if (QRendererData())
        IRendererResourceManager::pInstance->IncRefLines(QRendererData());
    pkDest->SetRendererData(QRendererData());
    pkDest->usLineCount = usLineCount;
    pkDest->usVertexCount = usVertexCount;
}
