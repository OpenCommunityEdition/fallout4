#include "bscore/bsassert.h"
#include "bscore/bscoremessage.h"
#include "bshavokmigration/bhkrefobject.h"
#include "bshavokmigration/bhkserializable.h"
#include "bshavokmigration/bhkshape.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiImplementRTTI(bhkShape, bhkRefObject);

bhkShape::~bhkShape() {
    Kill();
    --iCount;
}

void bhkShape::LinkObject(NiStream &arStream) {
    bhkSerializable::LinkObject(arStream);
}

bool bhkShape::RegisterStreamables(NiStream &arStream) {
    return bhkSerializable::RegisterStreamables(arStream);
}

void bhkShape::CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData) {
    bhkSerializable::CopyMembers(apDest, arCloneData);
    static_cast<bhkShape *>(apDest)->uiMaterialCRC = uiMaterialCRC;
}

bool bhkShape::GetMaterialName(unsigned int aeType, BSFixedString &arName) {
    if (pfGetMaterialNameCallback)
        return pfGetMaterialNameCallback(aeType, arName);
    BSWARNING(WARN_HAVOK, "bhkShape::GetMaterialName() callback function is nullptr! ");
    return false;
}

void hkShapeCinfo::WriteCInfo(NiStream &arStream) const {
    NiStreamSaveBinary(arStream, *this);
}
