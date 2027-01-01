#include "bshavokmigration/bhkphantom.h"
#include "bshavokmigration/bhkshapephantom.h"
#include "bshavokmigration/bhkworldobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiImplementRTTI(bhkShapePhantom, bhkPhantom);

bhkShapePhantom::~bhkShapePhantom() {
    Kill();
    --iCount;
}

void hkShapePhantomCinfo::WriteCInfo(NiStream &arStream) const {
    hkWorldObjectCinfo::WriteCInfo(arStream);
    unsigned __int64 uitemp = 0;
    NiStreamSaveBinary(arStream.Ostr(), uitemp);
    NiStreamSaveBinary(arStream.Ostr(), m_transform);
}

bool bhkShapePhantom::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    hkShapePhantomCinfo &cinfo = static_cast<hkShapePhantomCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}
