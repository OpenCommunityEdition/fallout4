#include "bscore/bstevent.h"
#include "bsresource/bsresourcecachedrive.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcelocation.h"
#include "bssystem/bsfixedstring.h"
#include "game/misc/appresourcecaching.local.h"
#include "shared/fileio/tesdatahandler.h"
#ifdef BETAVERSION
#include "bsmain/xinisetting.h"
#endif

namespace BSResource { void GetCacheDrive(CacheDrive *&); }

namespace AppResourceCaching {

#ifdef BETAVERSION
SettingT<INISettingCollection> bAppShowFileCachingOutput("bShowFileCachingOutput:General", false);
#endif

}  // namespace AppResourceCaching

namespace AppResourceCaching { namespace {

BSResource::ID FullDir("*");
BSResource::ID ArchiveExt(".bsa");
BSResource::ID ESMExt(".esm");

CacheESMOp::CacheESMOp(const BSFixedString &arPath, BSResource::Location &arSource) : BSResource::CacheDrive::Op(arPath, arSource) {}

CacheESMOp::~CacheESMOp() {}

void CacheESMOp::OnValid(BSResource::CacheDrive &arCacheDrive) {}

void CacheESMOp::OnComplete(BSResource::CacheDrive &arCacheDrive) {}

BSEventNotifyControl Manager::ProcessEvent(const TESDataHandlerPostBuildFileListEvent &arDataHandlerPostBuildFileListEvent,
                                           BSTEventSource<TESDataHandlerPostBuildFileListEvent> *apTEventSource) {
    return Continue;
}

void CacheESMOp::NotifyCached() const {}

}}  // namespace AppResourceCaching

namespace AppResourceCaching {

void Flush() {
    Manager::QInstance().FlushTask(0xFFFFFFFF);
}

void FlushAndWaitPriority(unsigned int auiPriority) {
    Manager::QInstance().FlushTask(auiPriority);
}

void Pause() {
    BSResource::CacheDrive *pCacheDrive;
    BSResource::GetCacheDrive(pCacheDrive);
    pCacheDrive->Pause(false);
}

void Resume() {
    BSResource::CacheDrive *pCacheDrive;
    BSResource::GetCacheDrive(pCacheDrive);
    pCacheDrive->Resume();
}

void Exit() {
    BSResource::CacheDrive *pCacheDrive;
    BSResource::GetCacheDrive(pCacheDrive);
    pCacheDrive->Exit();
}

}  // namespace AppResourceCaching
