#include <intrin.h>
#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"
#include "bsmain/bsfurnituremarker.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

namespace BSFurnitureMarkerUtils { extern BSFixedString FurnitureAnimationFilterNames[5]; }

namespace BSFurnitureMarkerUtils {

BSFixedString FurnitureAnimationFilterNames[5];

void InitSDM() {
    FurnitureAnimationFilterNames[0] << "Front";
    FurnitureAnimationFilterNames[1] << "Rear";
    FurnitureAnimationFilterNames[2] << "Right";
    FurnitureAnimationFilterNames[3] << "Left";
    FurnitureAnimationFilterNames[4] << "Other";
}

FurnitureAnimationFilterTypes GetFurnitureAnimationFilterTypeFromString(const BSFixedString &arString) {
    unsigned int index;
    for (index = 0; index < 5; ++index) {
        if (FurnitureAnimationFilterNames[index] == arString)
            break;
    }
    unsigned int uiValue = 0;
    if (index < 5)
        uiValue = 1 << index;
    return static_cast<FurnitureAnimationFilterTypes>(uiValue);
}

const BSFixedString &GetFurnitureAnimationFilterName(FurnitureAnimationFilterTypes aeFilterType) {
    unsigned int index = 5;
    unsigned int uiValue = 0;
    unsigned int filter = 1;
    do {
        if (filter == aeFilterType)
            break;
        filter = _rotl(filter, 1);
        ++uiValue;
    } while (uiValue < index);
    if (uiValue < index)
        return FurnitureAnimationFilterNames[uiValue];
    return BSFixedString::QEmptyString();
}

}  // namespace BSFurnitureMarkerUtils

const BSFixedString BSFurnitureMarkerNode::TagS("FRN");

BSFurnitureMarkerNode::BSFurnitureMarkerNode() {
    SetName(TagS);
}

BSFurnitureMarkerNode::~BSFurnitureMarkerNode() {}

NiObject *BSFurnitureMarkerNode::CreateClone(NiCloningProcess &arCloningProcess) {
    return this;
}

void BSFurnitureMarkerNode::LinkObject(NiStream &aStream) {
    NiExtraData::LinkObject(aStream);
}

bool BSFurnitureMarkerNode::RegisterStreamables(NiStream &aStream) {
    return NiExtraData::RegisterStreamables(aStream);
}

bool BSFurnitureMarkerNode::IsEqual(NiObject *apObject) {
    return NiExtraData::IsEqual(apObject);
}

NiObject *BSFurnitureMarkerNode::CreateObject() {
    BSFurnitureMarkerNode *pmarkerNode = new BSFurnitureMarkerNode;
    pmarkerNode->SetName(BSFixedString::QEmptyString());
    return pmarkerNode;
}

void BSFurnitureMarkerNode::AddMarker(const BSFurnitureMarker &aMarker) {
    MarkersA.Add(aMarker);
}

const BSFurnitureMarker &BSFurnitureMarkerNode::GetMarker(unsigned int auiMarker) const {
    return MarkersA[auiMarker];
}

void BSFurnitureMarker::LoadBinary(NiStream &aStream) {
    Position.LoadBinary(aStream);
    NiStreamLoadBinary(aStream, Heading);
    int iValue = 0;
    NiStreamLoadBinary(aStream, iValue);
}
