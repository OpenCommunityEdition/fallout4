#include "bshavok/bsclothextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"

namespace CreateNS_BSClothExtraData {

NiObject *Create() {
    return BSClothExtraData::CreateObject();
}

}  // namespace CreateNS_BSClothExtraData
