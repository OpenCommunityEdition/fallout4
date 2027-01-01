#include "bshavokmigration/bhkbvtreeshape.h"
#include "bshavokmigration/bhkshape.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiImplementRTTI(bhkBvTreeShape, bhkShape);

bhkBvTreeShape::~bhkBvTreeShape() {
    Kill();
    --iCount;
}

void hkBvTreeShapeCinfo::WriteCInfo(NiStream &arStream) const {
    hkShapeCinfo::WriteCInfo(arStream);
    unsigned int uitmp = 0;
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
}

bool bhkBvTreeShape::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    hkBvTreeShapeCinfo &cinfo = static_cast<hkBvTreeShapeCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}
