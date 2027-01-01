#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "shared/facegen/bsfacegendb.h"
#include "shared/facegen/bsfacegendb.local.h"
#include "shared/misc/bgsgrassmanager.local.h"

namespace BSFaceGenDB {

BaseData::~BaseData() {}

const BSFixedString &BaseData::QName() const {
    return Name;
}

}  // namespace BSFaceGenDB

namespace BSFaceGenDB { namespace {

NameContext::~NameContext() {}

OutputDataInfoFunctor::OutputDataInfoFunctor(NiBinaryStream *apStream) : pStream(apStream) {}

OutputDataInfoFunctor::~OutputDataInfoFunctor() {}

}}  // namespace BSFaceGenDB
