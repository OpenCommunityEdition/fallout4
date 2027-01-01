#include <string.h>
#include "bscore/bsthashmap.h"
#include "bspathfinding/bsnavmeshprimitives.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

namespace CreateNS_BSGeometrySegmentData {

NiObject *Create() {
    return BSGeometrySegmentData::CreateObject();
}

}  // namespace CreateNS_BSGeometrySegmentData

const BSFixedString BSGeometrySegmentFlagData::SegmentBoneDefaultC("Generic");
const BSFixedString BSGeometrySegmentFlagData::SegmentBoneDisabledC("Disabled");

BSGeometrySegmentData::BSGeometrySegmentData(unsigned int auiNumSegments, unsigned int auiTotalPrimitives) : pSegments(0),
                                             pSegmentDrawData(0), uiSegToZeroMap(0) {
    Init(auiNumSegments, auiTotalPrimitives);
}

BSGeometrySegmentData::BSGeometrySegmentData() {
    pSegments = 0;
    pSegmentDrawData = 0;
    uiSegToZeroMap = 0;
    Init(0, 0);
}

bool BSGeometrySegmentData::IsSubSegmentCuttable(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const {
    BSGeometrySegmentSharedData *pGeometrySegmentSharedData = spSharedData.GetPtr();
    if (pGeometrySegmentSharedData)
        return pGeometrySegmentSharedData->QSegmentsEnabledData().GetSegmentBoneName((static_cast<unsigned char>(auiSegmentIndex) << 8 | static_cast<unsigned char>(auiSubSegmentIndex)) << 8) != BSGeometrySegmentFlagData::SegmentBoneDisabledC;
    return true;
}

void BSGeometrySegmentData::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
}

bool BSGeometrySegmentData::RegisterStreamables(NiStream &kStream) {
    return NiObject::RegisterStreamables(kStream);
}

void BSGeometrySegmentData::SaveBinary(NiStream &kStream) {
    RemoveEmptySubSegments();
    NiObject::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, uiTotalNumPrimitives);
    NiStreamSaveBinary(kStream, uiNumSegments);
    NiStreamSaveBinary(kStream, uiTotalNumSegments);
    for (unsigned int uiarrayIndex = 0; uiarrayIndex < uiTotalNumSegments; ++uiarrayIndex) {
        Segment *pSegment = &pSegments[uiarrayIndex];
        kStream.Ostr().Write(pSegment, 4);
        NiStreamSaveBinary(kStream, pSegment->uiNumPrimitives);
        NiStreamSaveBinary(kStream, pSegment->uiParentArrayIndex);
        NiStreamSaveBinary(kStream, pSegment->uiChildCount);
    }
    if (spSharedData.GetPtr())
        spSharedData->SaveBinary(kStream);
}

bool BSGeometrySegmentData::IsEqual(NiObject *pkObject) {
    return NiObject::IsEqual(pkObject);
}

void BSGeometrySegmentData::CopyMembers(BSGeometrySegmentData *pkDest, NiCloningProcess &kCloning) {
    NiObject::CopyMembers(pkDest, kCloning);
    pkDest->CopyFrom(*this);
}

void BSGeometrySegmentData::ClearDrawData() {
    ourMemset(pSegmentDrawData, 0, static_cast<unsigned __int64>(uiTotalNumSegments) * 8);
    uiNumDraws = 0;
}

void BSGeometrySegmentData::MergeOverlappingDraws() {
    if (uiNumDraws <= 1)
        return;
    for (unsigned int uidrawIndex = uiNumDraws - 1; uidrawIndex > 0; --uidrawIndex) {
        unsigned int uicurrentStartPrimitive = pSegmentDrawData[uidrawIndex].uiStartIndex / 3;
        BSGeometrySegmentData::DrawData *pPrev = &pSegmentDrawData[uidrawIndex - 1];
        unsigned int uiprevEndPrimitive = pSegmentDrawData[uidrawIndex - 1].uiStartIndex / 3 + pPrev->uiNumPrimitives;
        if (uiprevEndPrimitive < uicurrentStartPrimitive)
            continue;
        unsigned int uicurrentEndPrimitive = uicurrentStartPrimitive + pSegmentDrawData[uidrawIndex].uiNumPrimitives;
        unsigned int start = BSMIN(pPrev->uiStartIndex, pSegmentDrawData[uidrawIndex].uiStartIndex);
        unsigned int end = BSMAX(uiprevEndPrimitive, uicurrentEndPrimitive);
        pPrev->uiStartIndex = start;
        pPrev->uiNumPrimitives = end - start / 3;
        uiNumDraws--;
    }
}

void BSGeometrySegmentData::AddSegmentToDrawDataIfEnabled(unsigned int auiArrayIndex) {
    if (pSegments[auiArrayIndex].QEnabled() && pSegments[auiArrayIndex].uiNumPrimitives) {
        AddRangeToDrawData(pSegments[auiArrayIndex].uiStartIndex, pSegments[auiArrayIndex].uiNumPrimitives);
        return;
    }
    unsigned int uichildCount = pSegments[auiArrayIndex].uiChildCount;
    if (uichildCount) {
        unsigned int uistartChildArrayIndex = auiArrayIndex + 1;
        unsigned int uiendChildArrayIndex = uistartChildArrayIndex + uichildCount;
        for (unsigned int uichildArrayIndex = uistartChildArrayIndex; uichildArrayIndex < uiendChildArrayIndex; ++uichildArrayIndex)
            AddSegmentToDrawDataIfEnabled(uichildArrayIndex);
    }
}

BSGeometrySegmentFlagData &BSGeometrySegmentFlagData::operator=(const BSGeometrySegmentFlagData &arOther) {
    BaseBoneName = arOther.BaseBoneName;
    arOther.SegmentDeltas.CopyTo(SegmentDeltas);
    return *this;
}

bool BSGeometrySegmentSharedData::IsValid() const {
    if (uiNumSegments >= uiTotalNumSegments)
        return false;
    for (unsigned int k = 0; k < uiNumSegments; ++k) {
        if (pSegmentStarts[k] >= uiTotalNumSegments)
            return false;
    }
    for (unsigned int m = 0; m < uiTotalNumSegments; ++m) {
        if (pPerSegmentSharedData[m].uiUserIndex >= 255)
            return false;
    }
    return true;
}
