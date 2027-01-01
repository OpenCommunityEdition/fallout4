#include <string.h>
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

namespace CreateNS_BSGeometrySegmentData {

NiObject *Create() {
    return BSGeometrySegmentData::CreateObject();
}

}  // namespace CreateNS_BSGeometrySegmentData

bool BSGeometrySegmentData::IsSubSegmentCuttable(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const {
    BSGeometrySegmentSharedData * pGeometrySegmentSharedData = spSharedData.GetPtr();
    if (pGeometrySegmentSharedData) {
        const char * r0 = pGeometrySegmentSharedData->QSegmentsEnabledData().GetSegmentBoneName((static_cast<unsigned char>(auiSegmentIndex) << 8 | static_cast<unsigned char>(auiSubSegmentIndex)) << 8);
        return r0 != BSGeometrySegmentFlagData::SegmentBoneDisabledC;
    }
    return true;
}

void BSGeometrySegmentData::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
}

bool BSGeometrySegmentData::RegisterStreamables(NiStream &kStream) {
    return NiObject::RegisterStreamables(kStream);
}

bool BSGeometrySegmentData::IsEqual(NiObject *pkObject) {
    return NiObject::IsEqual(pkObject);
}

void BSGeometrySegmentData::ClearDrawData() {
    memset(pSegmentDrawData, 0, static_cast<unsigned __int64>(uiTotalNumSegments) * 8);
    uiNumDraws = 0;
}

void BSGeometrySegmentData::MergeOverlappingDraws() {
    if (uiNumDraws <= 1)
        return;
    for (unsigned int uidrawIndex = uiNumDraws - 1; uidrawIndex > 0; --uidrawIndex) {
        unsigned int uicurrentStartPrimitive = pSegmentDrawData[uidrawIndex].uiStartIndex / 3;
        BSGeometrySegmentData::DrawData * pPrev = &pSegmentDrawData[uidrawIndex - 1];
        unsigned int uiprevEndPrimitive = pSegmentDrawData[uidrawIndex - 1].uiStartIndex / 3 + pPrev->uiNumPrimitives;
        if (uiprevEndPrimitive < uicurrentStartPrimitive)
            continue;
        unsigned int uicurrentEndPrimitive = uicurrentStartPrimitive + pSegmentDrawData[uidrawIndex].uiNumPrimitives;
        unsigned int start = pPrev->uiStartIndex < pSegmentDrawData[uidrawIndex].uiStartIndex ? pPrev->uiStartIndex : pSegmentDrawData[uidrawIndex].uiStartIndex;
        unsigned int end = uiprevEndPrimitive > uicurrentEndPrimitive ? uiprevEndPrimitive : uicurrentEndPrimitive;
        pPrev->uiStartIndex = start;
        pPrev->uiNumPrimitives = end - start / 3;
        uiNumDraws--;
    }
}
