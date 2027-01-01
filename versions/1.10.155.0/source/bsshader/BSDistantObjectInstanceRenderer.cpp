#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bsdistantobjectinstancedatablock.h"
#include "bsshader/bsdistantobjectinstancerenderer.h"
#include "bsshader/bsrenderpass.h"
#include "bsshader/bsshader.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shaders/bslightingshadermaterial.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

namespace BSGraphics { extern BSGraphics::Renderer gRenderer; }
namespace BSGraphics { extern Renderer gRenderer; }

BSDistantObjectInstanceRenderer::InstanceBlock *BSDistantObjectInstanceRenderer::FindBlock(unsigned int auiHandle) {
    for (InstancedGeom &rgeom : ObjectTypes) {
        for (unsigned int i = 0; i < rgeom.Blocks.QSize(); ++i) {
            if (rgeom.Blocks[i].uiHandle == auiHandle)
                return &rgeom.Blocks[i];
        }
    }
    return nullptr;
}

void BSDistantObjectInstanceRenderer::RemoveBlock(unsigned int auiHandle) {
    for (InstancedGeom &rInstancedGeom : ObjectTypes) {
        int index = -1;
        for (unsigned int i = 0; i < rInstancedGeom.Blocks.QSize(); ++i) {
            if (rInstancedGeom.Blocks[i].uiHandle == auiHandle)
                index = i;
        }
        if (index != -1) {
            BSGraphics::gRenderer.DecRef(rInstancedGeom.Blocks[index].pTransforms);
            BSGraphics::gRenderer.DecRef(rInstancedGeom.Blocks[index].pVisibility);
            delete[] rInstancedGeom.Blocks[index].pIDs;
            rInstancedGeom.Blocks.Remove(index, 1);
            --uiGeomCount;
            return;
        }
    }
}

void BSDistantObjectInstanceRenderer::UnCullBlock(unsigned int auiHandle) {
    for (InstancedGeom &rInstancedGeom : ObjectTypes) {
        InstancedGeom *it = &rInstancedGeom;
        for (unsigned int i = 0; i < it->Blocks.QSize(); ++i) {
            if (it->Blocks[i].uiHandle == auiHandle) {
                InstanceBlock *pblock = &it->Blocks[i];
                if (pblock) {
                    pblock->State = NORMAL;
                    pblock->uiActiveInstanceCount = 0;
                }
                return;
            }
        }
    }
}

void BSDistantObjectInstanceRenderer::Render() {
    if (bEnabled) {
        BSShader *pshader = BSShaderManager::GetShader(4);
        if (pshader->SetupTechnique(pPass->uiPassEnum)) {
            pshader->SetupMaterial(pMaterial);
            for (InstancedGeom &rInstancedGeom : ObjectTypes) {
                BSGeometry *geom = rInstancedGeom.spGeom;
                geom->SetWorldTranslate(WorldOffset);
                geom->SetWorldRotate(WorldRotate);
                pPass->pGeometry = geom;
                pPass->pShaderProperty = static_cast<BSShaderProperty *>(rInstancedGeom.spGeom->QProperty(1));
                pshader->SetupGeometry(pPass);
                for (InstanceBlock &rInstanceBlock : rInstancedGeom.Blocks) {
                    if (rInstanceBlock.uiActiveInstanceCount > 0 && rInstanceBlock.State != CULLED) {
                        BSGraphics::gRenderer.VSSetStructuredBufferSR(6, rInstanceBlock.pTransforms);
                        BSGraphics::gRenderer.VSSetStructuredBufferSR(7, rInstanceBlock.pVisibility);
                        unsigned int triangles = rInstancedGeom.spGeom->QTriangleCount();
                        BSGraphics::TriShape *data = static_cast<BSGraphics::TriShape *>(rInstancedGeom.spGeom->QRendererData());
                        BSGraphics::gRenderer.DrawInstancedTriShape(data, 0, triangles, rInstanceBlock.uiActiveInstanceCount,
                            rInstancedGeom.spGeom->GetVertexDesc(), 0);
                    }
                }
            }
        } else {
            return;
        }
    } else {
        return;
    }
}

BSGraphics::StructuredBuffer *BSDistantObjectInstanceRenderer::CreateTransformBuffer(BSDistantObjectInstanceDataBlock *apInstanceData) {
    return BSGraphics::gRenderer.CreateStructuredBuffer(32, apInstanceData->QInstanceCount(), true, false, apInstanceData->QInstanceData(),
        false, false);
}

BSGraphics::StructuredBuffer *BSDistantObjectInstanceRenderer::CreateVisibilityBuffer(BSDistantObjectInstanceDataBlock *apInstanceData) {
    unsigned int i = apInstanceData->QInstanceCount();
    MemoryManager *memory = &MemoryManager::Instance();
    unsigned __int64 bytes = static_cast<unsigned __int64>(i) * 4;
    unsigned int *pbuf = static_cast<unsigned int *>(memory->GetThreadScrapHeap()->Allocate(bytes, 8));
    for (unsigned int index = 0; index < apInstanceData->QInstanceCount(); ++index)
        pbuf[index] = index;
    BSGraphics::StructuredBuffer *presult = BSGraphics::gRenderer.CreateStructuredBuffer(4, apInstanceData->QInstanceCount(), true,
        true, pbuf, false, false);
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pbuf);
    return presult;
}
