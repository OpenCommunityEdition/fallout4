#include "bsshader/bslodmultiindextrishape.h"

unsigned int BSLODMultiIndexTriShape::GetRenderableTris(unsigned int auiLODMode) {
    return GetNumPrimitivesAtLodMode(auiLODMode, 0);
}
