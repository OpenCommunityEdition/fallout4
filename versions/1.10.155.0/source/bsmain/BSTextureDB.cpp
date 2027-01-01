#include "bscore/bscoretypes.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/bstexturedb.h"
#include "bsmain/bstexturedb.local.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

namespace BSTextureStreamer { BSResource::ErrorCode WaitForStreamedHandle(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > &); }
namespace BSTextureDB { extern int iMaxTexturesToPurge; }
extern MEM_CONTEXT etMemContextS;

namespace BSTextureDB {

NameContext::~NameContext() {}

}  // namespace BSTextureDB

namespace BSTextureDB { namespace {

BSContainer::ForEachResult OnShutdownFunctor::operator()(const BSResource::ID &arID,
                                                       const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,
                                                       BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
                                                       BSResource::EntryDB<DBTraits> > &arRHandleType) const {
    return BSContainer::Continue;
}

}}  // namespace BSTextureDB

namespace BSTextureDB {

void DBTraits::Destroy(NiPointer<NiTexture> &arpTexture) {
    AutoMemContext memContext(MC_GB_TEXTURE, true, __FILE__, __LINE__);
    arpTexture = 0;
}

bool CanDegrade() {
    return BSResource::EntryDB<DBTraits>::QInstance().QCachedSize() != 0;
}

int GetMaxTexturesToPurge() {
    return iMaxTexturesToPurge;
}

void SetMaxTexturesToPurge(int aiMaxTexturesToPurge) {
    iMaxTexturesToPurge = aiMaxTexturesToPurge;
}

void QueuedHandles::OnErrorImpl(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,
                                BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
                                BSResource::EntryDB<DBTraits> > &arRHandleType, const BSFixedString &arFixedString,
                                BSResource::ErrorCode aeErrorCode) {}

bool QueuedHandles::TryCompleteTask() {
    return RunRequeueOrPoll();
}

BSResource::ErrorCode WaitForStreamed(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,
                                      BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
                                      BSResource::EntryDB<DBTraits> > &arHandle) {
    return BSTextureStreamer::WaitForStreamedHandle(arHandle);
}

unsigned int Degrade(unsigned int auiValue) {
    return 0;
}

}  // namespace BSTextureDB
