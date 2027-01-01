#include "bsshader/bspackedcombinedgeomdataextra.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

namespace {

unsigned int CalcNumberOfAlignedPrimitivePerShape(unsigned int aNbPrimitives, unsigned int aPrimitiveAlignment) {
    return aPrimitiveAlignment * ((aNbPrimitives - 1) / aPrimitiveAlignment + 1);
}

}  // namespace

namespace CreateNS_BSPackedCombinedGeomDataExtra {

NiObject *Create() {
    return BSPackedCombinedGeomDataExtra::CreateObject();
}

}  // namespace CreateNS_BSPackedCombinedGeomDataExtra

void BSPackedCombinedGeomDataExtra::LinkObject(NiStream &arStream) {}

bool BSPackedCombinedGeomDataExtra::RegisterStreamables(NiStream &arStream) {
    return NiExtraData::RegisterStreamables(arStream);
}

bool BSPackedCombinedGeomDataExtra::IsEqual(NiObject *apObject) {
    return false;
}

BSPackedCombinedSharedGeomDataExtra::BSPackedCombinedSharedGeomDataExtra() : pGeomDataIDA(0) {}

namespace CreateNS_BSPackedCombinedSharedGeomDataExtra {

NiObject *Create() {
    return BSPackedCombinedSharedGeomDataExtra::CreateObject();
}

}  // namespace CreateNS_BSPackedCombinedSharedGeomDataExtra

void BSPackedCombinedSharedGeomDataExtra::LinkObject(NiStream &arStream) {}

bool BSPackedCombinedSharedGeomDataExtra::RegisterStreamables(NiStream &arStream) {
    return NiExtraData::RegisterStreamables(arStream);
}

bool BSPackedCombinedSharedGeomDataExtra::IsEqual(NiObject *apObject) {
    return false;
}
