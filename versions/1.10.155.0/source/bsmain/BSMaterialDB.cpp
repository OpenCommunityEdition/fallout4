#include "bscore/bsassert.h"
#include "bscore/bscoremessage.h"
#include "bscore/memorymanager.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourceutil.h"
#include "bsshader/bsshaderdata.h"
#include "bsshader/bsshadertextureset.h"
#include "bssystem/bsfixedstring.h"

bool operator!=(const BSFixedString &, const char *);

BSMaterialDB::NameContext::NameContext(const char *apNameText) : BSResource::NameContext(apNameText, "materials\\") {
}

namespace BSMaterialDB {

NameContext::~NameContext() {}

}  // namespace BSMaterialDB

void BSMaterialDB::DBTraits::Destroy(BSShaderData *&arpMaterialData) {
    if (arpMaterialData) {
        delete arpMaterialData;
        arpMaterialData = 0;
        return;
    }
    arpMaterialData = 0;
}

namespace BSMaterialDB {

bool DBTraits::IsReleasable(const BSResource::ID &arID, BSShaderData *const &arShaderDataconst) {
    return true;
}

const BSResource::ID MaterialIDBGSM(".bgsm");
const BSResource::ID MaterialIDBGEM(".bgem");

QueuedHandles::~QueuedHandles() {}

void QueuedHandles::OnErrorImpl(const BSResource::RHandleType<BSResource::Entry<BSShaderData *,
                                BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
                                BSResource::EntryDB<DBTraits> > &arRHandleType, const BSFixedString &arFixedString,
                                BSResource::ErrorCode aeErrorCode) {
    if (bWarnOnError)
        BSWARNING(WARN_TEXTURES, "TEXTURES: Could not load material %s\n", arFixedString != 0 ? arFixedString.QString() : "(null)");
}

}  // namespace BSMaterialDB
