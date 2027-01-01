#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsshader/bspackedcombinedgeomdataextra.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

#undef BS_FILE
#define BS_FILE "BSPackedCombinedGeomDataExtra.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;
const unsigned int MIN_ALIGNMENT = 16;
inline unsigned int GetPadding(unsigned int aNbPrimitives, unsigned int aAlignment) {
    return ((aNbPrimitives - 1) / aAlignment + 1) * aAlignment - aNbPrimitives;
}

const BSFixedString BSPackedCombinedGeomDataExtra::TagS("PCD");

namespace {

unsigned int CalcNumberOfAlignedPrimitivePerShape(unsigned int aNbPrimitives, unsigned int aPrimitiveAlignment) {
    return aPrimitiveAlignment * ((aNbPrimitives - 1) / aPrimitiveAlignment + 1);
}

unsigned int GetBestAlignmentForNbPrimitive(unsigned int aNbPrimitives) {
    unsigned int alignment = MIN_ALIGNMENT;
    unsigned int currentPadding = GetPadding(aNbPrimitives, alignment);
    do {
        alignment *= 2;
    } while (GetPadding(aNbPrimitives, alignment) <= currentPadding);
    return alignment / 2;
}

}  // namespace

NiObject *BSPackedCombinedGeomDataExtra::CreateObject() {
    AutoMemContext memContext(MC_GB_SYSTEM, true, BS_FILE, 1361);
    return new BSPackedCombinedGeomDataExtra;
}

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

BSPackedCombinedSharedGeomDataExtra::~BSPackedCombinedSharedGeomDataExtra() {
    delete[] pGeomDataIDA;
}

NiObject *BSPackedCombinedSharedGeomDataExtra::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 1637);
    return new BSPackedCombinedSharedGeomDataExtra;
}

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
