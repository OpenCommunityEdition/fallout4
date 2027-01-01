#pragma once
#include "bscore/bstevent.h"
#include "bsmusic/bsimusictype.h"

class BSIMusicType;
struct BSMusicEvent;
template <class T> class BSTEventSource;

namespace `anonymous-namespace' {

struct NoMusic : public BSIMusicType {
    NoMusic();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool);
};

struct TrackPriorityCompareFunctor {
    bool operator()(const BSIMusicType *, const BSIMusicType *);
};

class MusicEventSink : public BSTEventSink<BSMusicEvent> {
    virtual BSEventNotifyControl ProcessEvent(const BSMusicEvent &, BSTEventSource<BSMusicEvent> *);
};

}  // namespace `anonymous-namespace'
