// @f4 0x140cd3120
// `anonymous namespace'::InitialLoadListener::ProcessEvent   radiomanager.cpp:722
#include "f4_common.h"

namespace RadioManager { void Reset(bool); }
uint64_t InitialLoadListener_ProcessEvent(uint64_t a1,int *a2);

extern uint8_t DAT_1437896c0;
extern uint8_t DAT_1437896d0;
extern int64_t pPlayer;
extern __declspec(thread) uint32_t etMemContextS;
uint8_t Workshop_RegisterForItemDestroyed(uint8_t * *);
void BSTEventSource_RegisterSink(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
uint64_t InitialLoadListener_ProcessEvent(uint64_t a1,int *a2)
{

    MemoryContextScope ctx0(0x2f);
    if (*a2 == 2) {
        ::RadioManager::Reset(false);
        BSTEventSource_RegisterSink((uint8_t *)(pPlayer + 0x4c8), (uint8_t *)&DAT_1437896c0);
        Workshop_RegisterForItemDestroyed((uint8_t **)(&DAT_1437896d0));
    }
    return 0;
}
