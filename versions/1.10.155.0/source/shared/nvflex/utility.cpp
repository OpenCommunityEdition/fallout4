#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace NVFlex {

bool getHullEdges2dRightTurn(const NiPoint3 &v0, const NiPoint3 &v1, const NiPoint3 &v2) {
    return (v1.y - v0.y) * (v2.x - v0.x) - (v2.y - v0.y) * (v1.x - v0.x) > 0.0f;
}

}  // namespace NVFlex
