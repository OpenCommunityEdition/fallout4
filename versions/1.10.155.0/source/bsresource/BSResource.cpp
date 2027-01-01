#include "bsresource/bsresource.local.h"
#include "bsresource/bsresourcelocation.h"

namespace BSResource { namespace {

DeleteFunctor::DeleteFunctor() {}

DeleteFunctor::~DeleteFunctor() {}

GetInfoFunctor::GetInfoFunctor(Info &arResult, LocationTraverser *apTraverser) : rResult(arResult), pTraverser(apTraverser) {}

GetInfoFunctor::~GetInfoFunctor() {}

GetInfoLocationFunctor::GetInfoLocationFunctor(Info &arResult, Location *&arpLocation) : rResult(arResult), rpLocation(arpLocation) {}

GetInfoLocationFunctor::~GetInfoLocationFunctor() {}

RegisterFoundStreamTraverser::RegisterFoundStreamTraverser(const ID &arID) : rID(arID) {}

TraversePrefixFunctor::TraversePrefixFunctor(LocationTraverser &arTraverser) : rTraverser(arTraverser) {}

TraversePrefixFunctor::~TraversePrefixFunctor() {}

GlobalLocations::Entry::Entry() : pNext(0), pLocation(0), uiPriority(0xFFFFFFFF) {}

LocationTree::LocationTree(Location *apLhs, Location *apRhs) : pLhs(apLhs), pRhs(apRhs) {}

void GlobalPaths::SetRootLocation(Location *apLocation) {
    pRootLocation = apLocation;
}

DevNull::NullStream::~NullStream() {}

}}  // namespace BSResource

namespace BSResource {

bool GetDBForExtension(unsigned int auiExt, IEntryDB *&arpResult) {
    return ExtensionToDB::QInstance().GetDB(auiExt, arpResult);
}

}  // namespace BSResource
