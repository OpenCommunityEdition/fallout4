#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternals.h"

extern hkClass hknpCompressedMeshShapeTreeDataRunDataClass;
extern hkClass hknpCompressedMeshShapeTreeDataRunClass;
extern hkClass hknpCompressedMeshShapeTreeClass;
extern hkClass hknpCompressedMeshShapeDataClass;
extern hkClass hknpCompressedMeshShapeInternalsKeyMaskClass;

const hkClass &hknpCompressedMeshShapeData::staticClass() {
    return hknpCompressedMeshShapeDataClass;
}

const hkClass &hknpCompressedMeshShapeInternals::KeyMask::staticClass() {
    return hknpCompressedMeshShapeInternalsKeyMaskClass;
}

const hkClass &hknpCompressedMeshShapeTree::staticClass() {
    return hknpCompressedMeshShapeTreeClass;
}

const hkClass &hknpCompressedMeshShapeTreeDataRun::staticClass() {
    return hknpCompressedMeshShapeTreeDataRunClass;
}

const hkClass &hknpCompressedMeshShapeTreeDataRunData::staticClass() {
    return hknpCompressedMeshShapeTreeDataRunDataClass;
}
