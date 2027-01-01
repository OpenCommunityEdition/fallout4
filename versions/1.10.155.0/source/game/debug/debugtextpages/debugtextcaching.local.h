#pragma once
#include "bscore/bstevent.h"
#include "bsresource/bsresourcecachedrive.h"
#include "bssystem/bsfixedstring.h"

namespace {

struct CachedFileData {
    CachedFileData(const BSFixedString &arFileName, float afPercent, const BSFixedString &arCacheDrive);
    CachedFileData();
    BSFixedString FileName;
    BSFixedString CacheDrive;
    float fPercent;
};

class DebugTextCacheEventSink : public BSTEventSink<BSResource::CacheEvent> {
public:
    DebugTextCacheEventSink();
    virtual ~DebugTextCacheEventSink();
    virtual BSEventNotifyControl ProcessEvent(const BSResource::CacheEvent &, BSTEventSource<BSResource::CacheEvent> *);
};

}  // namespace
