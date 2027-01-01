#include <windows.h>
#include "bscore/bsassert.h"
#include "bscore/bscoremessage.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsmain/bstexturedb.local.h"
#include "bsmain/bstexturestreamer.h"
#include "bsmain/bstexturestreamertypes.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourceutil.h"
#include "bssystem/bsarchive.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

namespace BSTextureDB { BSResource::ErrorCode StreamerRequestHelper(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > &arHandle, const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> &arDesc, const char *apName, bool abForceSRGB, unsigned int auiMinLOD, unsigned int auiPriority, bool aAllowDegrade); }
namespace BSTextureStreamer { BSResource::ErrorCode WaitForStreamedHandle(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > &); }
namespace BSTextureDB { extern int iMaxTexturesToPurge; }
#undef BS_FILE
#define BS_FILE "BSTextureDB.cpp"
bool operator!=(const BSFixedString &, const char *);
namespace BSTextureDB { extern __declspec(thread) bool bForceRelease; }
namespace BSTextureDB { BSResource::ErrorCode StreamerRequest(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> > &, const char *, bool, unsigned int, unsigned int, bool); }

BSTextureDB::NameContext::NameContext(const char *apNameText) : BSResource::NameContext(apNameText, "textures\\") {
}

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

bool IsNameCubeMap(const char *apName) {
    return strstr(const_cast<char *>(apName), "_e.dd") != 0;
}

unsigned int GetTextureRefCount(const BSGraphics::Texture *apTexture) {
    return apTexture->uiRefCount;
}

bool DBTraits::IsReleasable(const BSResource::ID &arID, const NiPointer<NiTexture> &arPointer) {
    return bForceRelease || !arPointer || (arPointer->GetRefCount() == 1 && (!arPointer->QRendererTexture() ||
        arPointer->QRendererTexture()->uiRefCount == 1));
}

void DBTraits::Destroy(NiPointer<NiTexture> &arpTexture) {
    AutoMemContext memContext(MC_GB_TEXTURE, true, BS_FILE, 156);
    arpTexture = 0;
}

bool CanDegrade() {
    return BSResource::EntryDB<DBTraits>::QInstance().QCachedSize() != 0;
}

bool GetTexture(const BSFileEntry *apName, NiPointer<NiTexture> &arTexture) {
    BSASSERT(273, false, "Depracted call");
    arTexture = 0;
    return false;
}

void PurgeUnusedTextures(bool abFullFlush) {
    BSResource::EntryDB<DBTraits>::QInstance().FlushReleases(abFullFlush);
}

int GetMaxTexturesToPurge() {
    return iMaxTexturesToPurge;
}

void SetMaxTexturesToPurge(int aiMaxTexturesToPurge) {
    iMaxTexturesToPurge = aiMaxTexturesToPurge;
}

BSResource::ErrorCode StreamerRequest(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,
    BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
    BSResource::EntryDB<DBTraits> > &arHandle, const BSResource::ID &arID, bool abForceSRGB, unsigned int auiMinLOD,
    unsigned int auiPriority, bool aAllowDegrade) {
    BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> desc;
    BSResource::ErrorCode ec = BSResource::EC_NOT_EXIST;
    if (BSTextureStreamer::GetDesc(arID, desc))
        ec = StreamerRequestHelper(arHandle, desc, 0, abForceSRGB, auiMinLOD, auiPriority, aAllowDegrade);
    return ec;
}

QueuedHandles::~QueuedHandles() {}

void QueuedHandles::OnErrorImpl(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,
                                BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
                                BSResource::EntryDB<DBTraits> > &arRHandleType, const BSFixedString &arFixedString,
                                BSResource::ErrorCode aeErrorCode) {
    if (bWarnOnError)
        BSWARNING(WARN_TEXTURES, "TEXTURES: Could not load texture %s\n", arFixedString != 0 ? arFixedString.QString() : "(null)");
}

}  // namespace BSTextureDB

bool BSTextureDB::QueuedHandles::GetDescription(char *apDescription, unsigned int aiSize) const {
    BSsprintf(apDescription, aiSize, "Queued %u queued Textures.", QRequestedHandles().QSize());
    return true;
}

namespace BSTextureDB {

bool QueuedHandles::TryCompleteTask() {
    return RunRequeueOrPoll();
}

BSResource::ErrorCode WaitForStreamed(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,
                                      BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
                                      BSResource::EntryDB<DBTraits> > &arHandle) {
    return BSTextureStreamer::WaitForStreamedHandle(arHandle);
}

BSResource::ErrorCode RequestStreamerPrefetch(const char *apNameText,
                                              BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,
                                              BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
                                              BSResource::EntryDB<DBTraits> > &aResult, bool abIsCubeMap, unsigned int auiLoadLevel,
                                              unsigned int auiPriority, bool abIsSRGB, bool aAllowDegrade) {
    return StreamerRequest(aResult, apNameText, abIsSRGB, auiLoadLevel, auiPriority, aAllowDegrade);
}

unsigned int Degrade(unsigned int auiValue) {
    return 0;
}

}  // namespace BSTextureDB
