#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142976900
// BSDynamicLines::CopyMembers   bsdynamiclines.cpp:143
namespace f4m_142976910 {
class BSDynamicLines;
class BSGeometry;
class NiCloningProcess;
void * NiMalloc(unsigned __int64);
void NiFree(void *);
class BSDynamicLines {
public:
    void CopyMembers(BSDynamicLines * pkDest, NiCloningProcess & kCloning);
};
class BSGeometry {
public:
    void CopyMembers(BSGeometry *, NiCloningProcess &);
};

extern int64_t * IRendererResourceManager_pInstance;

uint8_t BSGeometry_SetRendererData(uint8_t *, uint64_t);

// src: PC_PDB_2019 0x142976910
void BSDynamicLines::CopyMembers(BSDynamicLines * pkDest, NiCloningProcess & kCloning)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)pkDest;
    uint8_t * a2 = (uint8_t *)&kCloning;
    uint32_t v1;
    uint8_t *v2;

    ((BSGeometry *)((uint8_t *)self))->CopyMembers((BSGeometry *)((uint8_t *)a1), *(NiCloningProcess *)(a2));
    if (*(int64_t *)(a1 + 0x148) != 0) {
        (*(void (**)(int64_t *, int64_t))(*IRendererResourceManager_pInstance + 0x58))(IRendererResourceManager_pInstance,*(int64_t *)(a1 + 0x148));
    }
    if (*(int64_t *)(self + 0x148) != 0) {
        (*(void (**)(int64_t *, int64_t))(*IRendererResourceManager_pInstance + 0x50))(IRendererResourceManager_pInstance,*(int64_t *)(self + 0x148));
    }
    BSGeometry_SetRendererData(a1,*(uint64_t *)(self + 0x148));
    *(uint16_t *)(a1 + 0x160) = *(uint16_t *)(self + 0x160);
    *(uint16_t *)(a1 + 0x162) = *(uint16_t *)(self + 0x162);
    v1 = *(uint32_t *)(self + 0x170);
    if (v1 != *(uint32_t *)(a1 + 0x170)) {
        NiFree((void *)(*(uint8_t **)(a1 + 0x180)));
        v2 = ((uint8_t *)(NiMalloc((uint64_t)v1)));
        *(uint8_t **)(a1 + 0x180) = v2;
    }
    *(uint32_t *)(a1 + 0x170) = v1;

    memcpy_s(*(uint8_t **)(a1 + 0x180),(uint64_t)*(uint32_t *)(self + 0x170),*(uint8_t **)(self + 0x180), (uint64_t)*(uint32_t *)(self + 0x170));
    return;
}
}   // namespace f4m_142976910
