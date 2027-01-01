#pragma once
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstevent.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"

struct BSTObjectArenaHeapAlloc;
struct SubgraphIdentifier;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace BSResource { namespace Archive2 { class RegisteredEvent; }}

namespace {

class AnimationFileListener : public BSTSingletonSDM<AnimationFileListener, BSTSingletonSDMOpStaticBuffer>, protected BSTEventSink<BSResource::Archive2::RegisteredEvent> {
public:
    AnimationFileListener();
    virtual ~AnimationFileListener();
    void RetrieveAnimationOffsetSubgraphsWithFiles(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32> &);
    void RetrieveSpeedInfoSubgraphsWithFiles(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32> &);
    void RetrieveStanceInfoSubgraphsWithFiles(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32> &);
private:
    virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::RegisteredEvent &, BSTEventSource<BSResource::Archive2::RegisteredEvent> *);
    BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32> AnimationOffsetSubgraphsWithFileA;  // 0x10
    BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32> SpeedInfoSubgraphsWithFileA;  // 0x48
    BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32> StanceSubgraphsWithFileA;  // 0x80
};

}  // namespace
