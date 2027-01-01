#include <intrin.h>
#include <string.h>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.h"
#include "bscore/scrapheap.h"
#include "bsmain/bsnitrishapeconstructor.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/irendererresourcemanager.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nishadeproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

BSNiTriShapeConstructor::BSNiTriShapeConstructor(NiNode *apParent) : spParentNode(apParent), pVertexArray(0), pColorArray(0),
    pIndicesArray(0), uiVertexCount(0), uiIndicesCount(0) {
    pVertexArray = static_cast<NiPoint3 *>(MemoryManager::Instance().Allocate(786420));
    NiColorA *block = static_cast<NiColorA *>(MemoryManager::Instance().Allocate(1048560));
    if (block) {
        int count = 65534;
        float *cursor = &block->b;
        do {
            --count;
            cursor[-2] = 0.0f;
            cursor[-1] = 0.0f;
            *cursor = 0.0f;
            cursor[1] = 0.0f;
            cursor += 4;
        } while (count >= 0);
    } else {
        block = 0;
    }
    pColorArray = block;
    pIndicesArray = new unsigned short[196605];
}

void BSNiTriShapeConstructor::AddTriangles(unsigned int auiVertexCount, unsigned int auiIndicesCount, const NiPoint3 *apVertexArray,
    const NiColorA *apColorArray, const unsigned short *apIndicesArray) {
    if (uiVertexCount + auiVertexCount > 65535 || uiIndicesCount + auiIndicesCount > 196605)
        Flush();
    ourMemcpy(&pVertexArray[uiVertexCount], apVertexArray, static_cast<unsigned __int64>(auiVertexCount) * 12);
    ourMemcpy(&pColorArray[uiVertexCount], apColorArray, static_cast<unsigned __int64>(auiVertexCount) * 16);
    ourMemcpy(&pIndicesArray[uiIndicesCount], apIndicesArray, static_cast<unsigned __int64>(auiIndicesCount) * 2);
    for (unsigned int i = 0; i < auiIndicesCount; ++i)
        pIndicesArray[uiIndicesCount + i] += static_cast<unsigned short>(uiVertexCount);
    uiVertexCount += auiVertexCount;
    uiIndicesCount += auiIndicesCount;
}

void BSNiTriShapeConstructor::AddTriangles(const BSScrapArray<NiPoint3> &arVertexArray, const BSScrapArray<NiColorA> &arColorArray,
    const BSScrapArray<unsigned short> &arIndicesArray) {
    if (uiVertexCount + arVertexArray.QSize() > 65535 || arIndicesArray.QSize() + uiIndicesCount > 196605)
        Flush();
    for (unsigned int i = 0; i < arIndicesArray.QSize(); ++i) {
        unsigned short idx = arIndicesArray[i] + uiVertexCount;
        pIndicesArray[uiIndicesCount++] = idx;
    }
    for (unsigned int j = 0; j < arVertexArray.QSize(); ++j) {
        pVertexArray[uiVertexCount] = arVertexArray[j];
        pColorArray[uiVertexCount] = arColorArray[j];
        ++uiVertexCount;
    }
}

void BSNiTriShapeConstructor::Flush() {
    if (uiVertexCount > 0 && uiIndicesCount > 0) {
        ScrapHeap *pscrapheap = MemoryManager::Instance().GetThreadScrapHeap();
        void *positions = pscrapheap->Allocate(static_cast<unsigned __int64>(uiVertexCount) * 12, 8);
        void *colors = pscrapheap->Allocate(static_cast<unsigned __int64>(uiVertexCount) * 16, 8);
        void *indices = pscrapheap->Allocate(static_cast<unsigned __int64>(uiIndicesCount) * 2, 8);
        ourMemcpy(positions, pVertexArray, static_cast<unsigned __int64>(uiVertexCount) * 12);
        ourMemcpy(colors, pColorArray, static_cast<unsigned __int64>(uiVertexCount) * 16);
        ourMemcpy(indices, pIndicesArray, static_cast<unsigned __int64>(uiIndicesCount) * 2);
        BSGeometry *shape = IRendererResourceManager::pInstance->CreateTriShape(uiIndicesCount / 3,
            static_cast<unsigned short *>(indices), uiVertexCount, static_cast<NiPoint3 *>(positions), 0, 0, 0, 0, 0,
            static_cast<NiColorA *>(colors), 0, 0, 0, 0, 0, false);
        shape->AttachProperty(IRendererResourceManager::pInstance->CreateDefaultEffectShaderProperty(false, false));
        spParentNode->AttachChild(shape, true);
        uiVertexCount = 0;
        uiIndicesCount = 0;
        pscrapheap->Deallocate(indices);
        pscrapheap->Deallocate(colors);
        pscrapheap->Deallocate(positions);
    }
}
