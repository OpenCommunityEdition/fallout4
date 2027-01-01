#include "bshavokmigration/bhkconvexshape.h"
#include "bshavokmigration/bhkshape.h"
#include "bshavokmigration/bhksphererepshape.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiImplementRTTI(bhkConvexShape, bhkSphereRepShape);

void hkConvexShapeCinfo::Scale(float afScale) {
    m_radius = afScale * m_radius;
}

bhkConvexShape::~bhkConvexShape() {
    Kill();
    --iCount;
}

void bhkConvexShape::SaveBinary(NiStream &arStream) {
    bhkShape::SaveBinary(arStream);
}

void hkConvexShapeCinfo::WriteCInfo(NiStream &arStream) const {
    hkShapeCinfo::WriteCInfo(arStream);
    NiStreamSaveBinary(arStream.Ostr(), m_radius);
}
