#include "bshavokmigration/bhkaction.h"
#include "bshavokmigration/bhkserializable.h"
#include "bshavokmigration/bhkunaryaction.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiImplementRTTI(bhkUnaryAction, bhkAction);

bhkUnaryAction::~bhkUnaryAction() {
    Kill();
    --iCount;
}

bool bhkUnaryAction::RegisterStreamables(NiStream &arStream) {
    return bhkSerializable::RegisterStreamables(arStream);
}

void hkUnaryActionCinfo::WriteCInfo(NiStream &arStream) const {
    hkActionCinfo::WriteCInfo(arStream);
    unsigned int uitmp = 0;
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
}

bool bhkUnaryAction::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    hkUnaryActionCinfo &cinfo = static_cast<hkUnaryActionCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}
