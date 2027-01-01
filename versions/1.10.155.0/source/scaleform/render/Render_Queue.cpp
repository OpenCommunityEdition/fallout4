#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/render/render_queue.h"

namespace Scaleform { namespace Render {

RenderQueue::RenderQueue() : QueueSize(0), pQueue(0), QueueHead(0), QueueTail(0), HeadReserved(false) {}

RenderQueue::~RenderQueue() {
    if (pQueue) {
        Memory::pGlobalHeap->Free(pQueue);
        pQueue = 0;
    }
}

void RenderQueue::Shutdown() {
    if (pQueue) {
        Memory::pGlobalHeap->Free(pQueue);
        pQueue = 0;
    }
}

RenderQueueProcessor::~RenderQueueProcessor() {}

}}  // namespace Scaleform::Render
