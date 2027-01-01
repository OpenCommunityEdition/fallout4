#include "f4_common.h"
#include "NiRefObject.h"
#include <stddef.h>
#include <string.h>
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BaseFormComponent.h"
#include "BSFaceGenAnimationData.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <limits.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <vector>

// @f4 0x140692d20
// FR2MatrixVTC<float>::FR2MatrixVTC<float>   matrixvt.hpp:83
namespace f4m_140692d30 {
extern __declspec(thread) uint32_t etMemContextS;
void std_vector_resize(uint8_t *, uint64_t);


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
uint8_t * FR2MatrixVTC_ctor(uint8_t *self,uint8_t *a1)
{

    *(uint64_t *)self = 0;
    *(uint64_t *)(self + 8) = 0;
    *(uint64_t *)(self + 0x10) = 0;
    *(uint32_t *)(self + 0x18) = *(uint32_t *)(a1 + 0x18);
    *(uint32_t *)(self + 0x1c) = *(uint32_t *)(a1 + 0x1c);
    MemoryContextScope ctx0(0x4d);
    std_vector_resize((uint8_t *)self, (uint64_t)(uint32_t)(*(int *)(self + 0x1c) * *(int *)(self + 0x18)));
    if (((*(int64_t *)(self + 8) - *(int64_t *)self & 0xfffffffffffffffcU) != 0) && ((*(int64_t *)(a1 + 8) - *(int64_t *)a1 & 0xfffffffffffffffcU) != 0)) {
        memcpy((void *)(*(int64_t *)self),(const void *)(*(int64_t *)a1), (uint64_t)(uint32_t)(*(int *)(self + 0x1c) * *(int *)(self + 0x18)) << 2);
    }
    return self;
}
}   // namespace f4m_140692d30

// @f4 0x140692de0
// FR2MatrixVTC<float>::FR2MatrixVTC<float>   matrixvt.hpp:90
namespace f4m_140692df0 {
struct GridStorage {
  GridStorage(uint32_t columns, uint32_t rows);
  std::vector<uint32_t> cells;
  uint32_t columns;
  uint32_t rows;
};
extern void std_vector_resize(GridStorage *grid, uint64_t count);
// src: reasoned construction of a rectangular grid and its cell storage.
GridStorage::GridStorage(uint32_t columnCount, uint32_t rowCount)
    : columns(columnCount), rows(rowCount) {
  std_vector_resize(this, columnCount * rowCount);
}
}   // namespace f4m_140692df0
