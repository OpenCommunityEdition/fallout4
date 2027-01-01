#include "bscore/bstarray.h"
#include "bsmain/bsfurnituremarker.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

namespace BSFurnitureMarkerUtils { extern BSFixedString FurnitureAnimationFilterNames[5]; }

namespace BSFurnitureMarkerUtils {

void InitSDM() {
    FurnitureAnimationFilterNames[0] << "Front";
    FurnitureAnimationFilterNames[1] << "Rear";
    FurnitureAnimationFilterNames[2] << "Right";
    FurnitureAnimationFilterNames[3] << "Left";
    FurnitureAnimationFilterNames[4] << "Other";
}

}  // namespace BSFurnitureMarkerUtils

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
