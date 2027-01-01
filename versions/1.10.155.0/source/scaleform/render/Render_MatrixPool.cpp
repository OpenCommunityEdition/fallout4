#include "scaleform/kernel/sf_list.h"
#include "scaleform/render/render_matrixpool.h"
#include "scaleform/render/render_matrixpool.local.h"

namespace Scaleform { namespace Render { namespace MatrixPoolImpl {

unsigned __int64 DataPage::GetDataSize() {
    return 4064;
}

void DataPage::Init(MatrixPool *apMatrixPool) {
    pPool = apMatrixPool;
    FreeTail = 4064;
    FreeMiddle = 0;
}

EntryHandleTable::~EntryHandleTable() {}

bool MatrixPool::MemorySqueeze(MatrixPool::SqueezeType aeSqueezeType) {
    if (aeSqueezeType != Squeeze_Force && FreedSpace < AllocatedSpace * 3 >> 5)
        return false;
    if (aeSqueezeType == Squeeze_Incremental && pSqueezePage &&
        squeezeMemoryRange(pSqueezePage, DataPages.GetFirst()->pPrev, Squeeze_Incremental))
        return true;
    return squeezeMemoryRange(DataPages.GetFirst(), DataPages.GetFirst()->pPrev, aeSqueezeType);
}

}}}  // namespace Scaleform::Render::MatrixPoolImpl
