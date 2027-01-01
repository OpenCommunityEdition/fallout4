#include "bsmain/bsmaterialdb.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsshader/bsshaderdata.h"
#include "bssystem/bsfixedstring.h"

namespace BSMaterialDB {

NameContext::~NameContext() {}

bool DBTraits::IsReleasable(const BSResource::ID &arID, BSShaderData *const &arShaderDataconst) {
    return true;
}

QueuedHandles::~QueuedHandles() {}

void QueuedHandles::OnErrorImpl(const BSResource::RHandleType<BSResource::Entry<BSShaderData *,
                                BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
                                BSResource::EntryDB<DBTraits> > &arRHandleType, const BSFixedString &arFixedString,
                                BSResource::ErrorCode aeErrorCode) {}

}  // namespace BSMaterialDB
