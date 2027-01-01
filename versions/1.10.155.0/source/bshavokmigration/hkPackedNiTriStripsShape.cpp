#include <xmmintrin.h>
#include "bscore/memorycontexttracker.h"
#include "bshavokmigration/hkpackednitristripsshape.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"

NiImplementRTTI(hkPackedNiTriStripsData, NiObject);

bool hkPackedNiTriStripsData::RegisterStreamables(NiStream &arStream) {
    return NiObject::RegisterStreamables(arStream);
}

NiObject *hkPackedNiTriStripsData::CreateObject() {
    return new hkPackedNiTriStripsData;
}

namespace CreateNS_hkPackedNiTriStripsData {

NiObject *Create() {
    return hkPackedNiTriStripsData::CreateObject();
}

}  // namespace CreateNS_hkPackedNiTriStripsData

void hkPackedNiTriStripsData::LinkObject(NiStream &arStream) {}

bool hkPackedNiTriStripsData::IsEqual(NiObject *apObject) {
    return apObject == this;
}

void hkPackedNiTriStripsShape::CopyCinfo(hkPackedNiTriStripsShapeCinfo &arInfo) const {
    arInfo.fRadius = fRadius;
    arInfo.vScale = vScale;
    arInfo.spData = spTriStripsData;
}

hkPackedNiTriStripsShape::~hkPackedNiTriStripsShape() {
    spTriStripsData = 0;
}

hkcdShapeType::ShapeTypeEnum hkPackedNiTriStripsShape::getType() const {
    return hkcdShapeType::TRIANGLE_COLLECTION;
}
