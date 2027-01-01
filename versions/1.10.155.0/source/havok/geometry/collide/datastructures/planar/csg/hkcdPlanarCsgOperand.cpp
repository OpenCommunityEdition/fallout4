#include "havok/geometry/collide/datastructures/planar/csg/hkcdplanarcsgoperand.local.h"

namespace hkcdOperandImpl {

bool SrcPoly::less(const SrcPoly &arSrcPoly, const SrcPoly &arSrcPoly2) {
    return arSrcPoly.m_uid < arSrcPoly2.m_uid;
}

}  // namespace hkcdOperandImpl
