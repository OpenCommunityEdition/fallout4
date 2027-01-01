// @f4 0x141f34c40
// hkcdPlanarGeometryPrimitives::Plane::Plane   hkcdplanargeometryprimitives.cpp:16
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141f34c50
hkcdPlanarGeometryPrimitives::Plane::Plane(hkFinishLoadedObjectFlag flag) {
    if (flag.m_finishing) computeApproxEquation();
}
