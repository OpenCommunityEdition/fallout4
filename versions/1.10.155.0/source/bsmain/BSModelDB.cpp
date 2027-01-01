#include "bscore/bscoretypes.h"
#include "bsmain/bsmodeldb.local.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

namespace BSModelDB {

SettingT<INISettingCollection> bForbidNifErrorMarkers("bForbidNifErrorMarkers:General", false);

}  // namespace BSModelDB

namespace BSModelDB { namespace {

OutputModelInfoFunctor::OutputModelInfoFunctor(NiBinaryStream *apStream, unsigned int auiMinReferences) : pStream(apStream), uiMinReferences(auiMinReferences) {}

OutputModelInfoFunctor::~OutputModelInfoFunctor() {}

}}  // namespace BSModelDB

namespace BSModelDB {

BSContainer::ForEachResult OnShutdownFunctor::operator()(const BSResource::ID &arID, const BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> > &arRHandleType) const {
    return BSContainer::Continue;
}

}  // namespace BSModelDB
