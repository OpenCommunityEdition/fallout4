#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/facegen/bsfacegendb.h"

namespace BSFaceGenDB {

BaseData::~BaseData() {}

const BSFixedString &BaseData::QName() const {
    return Name;
}

}  // namespace BSFaceGenDB

namespace BSFaceGenDB { namespace {

BSResource::ID TriID(".tri");
BSResource::ID FgID(".fg");

}}  // namespace BSFaceGenDB

namespace BSFaceGenDB { namespace TRI {

void QueuedHandles::OnErrorImpl(const BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<TriData, BSTSmartPointerIntrusiveRefCount>,
                                BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
                                BSResource::EntryDB<DBTraits> > &arRHandleType, const BSFixedString &arFixedString,
                                BSResource::ErrorCode aeErrorCode) {}

}}  // namespace BSFaceGenDB::TRI

namespace BSFaceGenDB { namespace FG {

bool DBTraits::IsReleasable(const BSResource::ID &arID, const BSTSmartPointer<CoordData,
                            BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) {
    return true;
}

CoordData::~CoordData() {}

}}  // namespace BSFaceGenDB::FG

namespace BSFaceGenDB {

void FlushReleases(bool abAllBuckets) {
    BSResource::EntryDB<TRI::DBTraits>::QInstance().FlushReleases(abAllBuckets);
    BSResource::EntryDB<FG::DBTraits>::QInstance().FlushReleases(abAllBuckets);
}

}  // namespace BSFaceGenDB
