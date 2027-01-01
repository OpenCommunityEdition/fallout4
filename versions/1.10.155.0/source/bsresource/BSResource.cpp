#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsresource/bsresource.h"
#include "bsresource/bsresource.local.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourcelocation.h"

namespace BSResource { const char *SkipPrefix(const char *, const char *, const RemapTable &); }
namespace BSResource { extern bool AllowRuntimeStreamCreation; }

namespace BSResource {

ArchiveRegisteredEvent::~ArchiveRegisteredEvent() {}

}  // namespace BSResource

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

void GlobalLocations::Register(Location *apLocation, unsigned int auiPriority) {
    FlushPendingMounts();
    Insert(apLocation, auiPriority);
}

LocationTree::LocationTree(Location *apLhs, Location *apRhs) : pLhs(apLhs), pRhs(apRhs) {}

LocationTree::~LocationTree() {}

GlobalPaths::~GlobalPaths() {}

void GlobalPaths::SetRootLocation(Location *apLocation) {
    pRootLocation = apLocation;
}

DevNull::NullStream::~NullStream() {}

ErrorCode DevNull::NullStream::DoOpen() {
    return EC_NONE;
}

ErrorCode DevNull::NullStream::DoRead(void *apBuffer, unsigned __int64 aiValue, unsigned __int64 &arValue) const {
    arValue = 0;
    return EC_NONE;
}

ErrorCode DevNull::NullStream::DoSeek(__int64 aiValue, SeekMode aeSeekMode, unsigned __int64 &arValue) const {
    arValue = 0;
    return EC_NONE;
}

ErrorCode DevNull::NullStream::DoWrite(const void *apBuffer, unsigned __int64 aiValue, unsigned __int64 &arValue) const {
    arValue = 0;
    return EC_NONE;
}

void DevNull::NullStream::DoClose() {}

DevNull::~DevNull() {}

ErrorCode DevNull::DoMount() {
    return EC_NONE;
}

void DevNull::DoUnmount() {}

ErrorCode DevNull::DoTraversePrefix(const char *apString, LocationTraverser &arLocationTraverser) {
    return EC_NOT_EXIST;
}

ExtensionToDB::~ExtensionToDB() {}

EventSources::~EventSources() {}

}}  // namespace BSResource

namespace BSResource {

void SetAllowRuntimeStreamCreation(bool aAllow) {
    AllowRuntimeStreamCreation = aAllow;
}

void UnregisterLocation(Location *apLocation) {
    GlobalLocations::QInstance().Unregister(apLocation);
}

bool GetDBForExtension(unsigned int auiExt, IEntryDB *&arpResult) {
    return ExtensionToDB::QInstance().GetDB(auiExt, arpResult);
}

bool UnregisterDBExtension(unsigned int auiExt, IEntryDB *&arpDB) {
    return ExtensionToDB::QInstance().Unregister(auiExt, arpDB);
}

void RegisterNameFoundEventSink(BSTEventSink<NameFoundEvent> *apSink) {
    EventSources::QInstance().NameFoundEventSource.RegisterSink(apSink);
}

void UnregisterNameFoundEventSink(BSTEventSink<NameFoundEvent> *apSink) {
    EventSources::QInstance().NameFoundEventSource.UnregisterSink(apSink);
}

void Update() {
    GlobalLocations::QInstance().FlushPendingMounts();
}

const char *SkipPrefix(const char *apNameText, const char *apPrefix) {
    return SkipPrefix(apNameText, apPrefix, BSTSingletonImplicit<RemapTable>::QInstance());
}

}  // namespace BSResource

void UnitTestBSResource() {}
