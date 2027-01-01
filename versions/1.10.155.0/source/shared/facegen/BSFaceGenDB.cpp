#include "bssystem/bsfixedstring.h"
#include "shared/facegen/bsfacegendb.h"

namespace BSFaceGenDB {

BaseData::~BaseData() {}

const BSFixedString &BaseData::QName() const {
    return Name;
}

}  // namespace BSFaceGenDB
