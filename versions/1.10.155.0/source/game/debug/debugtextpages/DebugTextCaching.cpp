#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/memorycontexttracker.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/idebugtext.h"
#include "bsresource/bsresourcecachedrive.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/debugtextpages/debugtextcaching.h"
#include "game/debug/debugtextpages/debugtextcaching.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace BSResource { BSTEventSource<BSResource::CacheEvent> *QCacheEventSource(); }
#undef BS_FILE
#define BS_FILE "Debug\\DebugTextPages\\DebugTextCaching.cpp"
extern SettingT<INISettingCollection> bEnableFileCaching;
BSTArray<CachedFileData> CachedFileDataA;
BSSpinLock CachedFileDataLock;
bool bCachingPaused;
DebugTextCacheEventSink CacheEventSink;
namespace BSResource { BSTEventSource<CacheEvent> *QCacheEventSource(); }

namespace {

CachedFileData::CachedFileData(const BSFixedString &arFileName, float afPercent, const BSFixedString &arCacheDrive) : FileName(arFileName),
                               CacheDrive(arCacheDrive), fPercent(afPercent) {}

DebugTextCacheEventSink::DebugTextCacheEventSink() {
}

DebugTextCacheEventSink::~DebugTextCacheEventSink() {
    BSResource::QCacheEventSource()->UnregisterSink(this);
}

}  // namespace

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextCaching, "Caching")

DebugTextCaching::DebugTextCaching(TESObjectREFR *) {
}

int DebugTextCaching::GetNumSubPages() {
    return 1;
}

void DebugTextCaching::RegisterForCachingEvents() {
    AutoMemContext tempMemContext(MC_DEBUG_SYSTEM, true, BS_FILE, 162);
    BSResource::QCacheEventSource()->RegisterSink(&CacheEventSink);
}

void DebugTextCaching::UnregisterForCachingEvents() {
    BSResource::QCacheEventSource()->UnregisterSink(&CacheEventSink);
}
