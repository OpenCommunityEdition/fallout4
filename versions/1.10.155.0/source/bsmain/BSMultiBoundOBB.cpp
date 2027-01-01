#include "bsmain/bsmultiboundaabb.h"
#include "bsmain/bsmultiboundobb.h"
#include "bsmain/bsmultiboundshape.h"
#include "gamebryo/corelibs/nimain/nistream.h"

BSMultiBoundOBB::BSMultiBoundOBB() {}

void BSMultiBoundOBB::LoadBinary(NiStream &arStream) {
    BSMultiBoundAABB::LoadBinary(arStream);
    Axis.LoadBinary(arStream);
}

void BSMultiBoundOBB::LinkObject(NiStream &arStream) {
    BSMultiBoundAABB::LinkObject(arStream);
}

void BSMultiBoundOBB::SaveBinary(NiStream &arStream) {
    BSMultiBoundAABB::SaveBinary(arStream);
    Axis.SaveBinary(arStream);
}

BSMultiBoundShape::BSMBShapeType BSMultiBoundOBB::QType() const {
    return BSMultiBoundShape::BS_SHAPE_OBB;
}
