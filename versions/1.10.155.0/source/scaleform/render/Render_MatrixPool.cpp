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

}}}  // namespace Scaleform::Render::MatrixPoolImpl
