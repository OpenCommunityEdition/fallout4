#pragma once
#include "scaleform/render/render_meshcache.h"
#include "scaleform/render/render_primitive.h"

namespace Scaleform { namespace Render { class HAL; class RenderQueue; class RenderQueueItem; class RenderQueueProcessor; struct RQEmitBuffer; struct RQPrepareBuffer; }}

namespace Scaleform {

namespace Render {

class RenderQueue {
public:
    class Iterator {
    public:
        Iterator(const Scaleform::Render::RenderQueue::Iterator &);
        Iterator(Scaleform::Render::RenderQueue *apRenderQueue, unsigned int auiValue) : pQueue(apRenderQueue), QueuePos(auiValue) {}
        void operator=(const Scaleform::Render::RenderQueue::Iterator &arIterator) {
            pQueue = arIterator.pQueue;
            QueuePos = arIterator.QueuePos;
        }
        bool operator==(const Scaleform::Render::RenderQueue::Iterator &) const;
        bool operator!=(const Scaleform::Render::RenderQueue::Iterator &arIterator) const { return QueuePos != arIterator.QueuePos; }
            friend class RenderQueue;
        void operator++() {
            QueuePos++;
            QueuePos = QueuePos == pQueue->QueueSize ? 0 : QueuePos;
        }
        Scaleform::Render::RenderQueueItem * GetItem() const { return &pQueue->pQueue[QueuePos]; }
        bool IsAtTail() const;
        bool IsAtHead() const;
    private:
        Scaleform::Render::RenderQueue * pQueue;  // 0x0
        unsigned int QueuePos;  // 0x8
    };
    RenderQueue();
    ~RenderQueue();
    bool Initialize(unsigned __int64);
    void Shutdown();
    Scaleform::Render::RenderQueueItem * ReserveHead();
    void AdvanceHead() {
        QueueHead++;
        QueueHead = QueueHead == QueueSize ? 0 : QueueHead;
        HeadReserved = false;
    }
    Scaleform::Render::RenderQueueItem * GetTailItem() { return &pQueue[QueueTail]; }
    void AdvanceTail();
    Iterator GetHead() { return Iterator(this, QueueHead); }
    Iterator GetTail() { return Iterator(this, QueueTail); }
private:
    unsigned int QueueSize;  // 0x0
    Scaleform::Render::RenderQueueItem * pQueue;  // 0x8
    unsigned int QueueHead;  // 0x10
    unsigned int QueueTail;  // 0x14
    bool HeadReserved;  // 0x18
};

struct RQPrepareBuffer {
    bool IsProcessing(void *apBuffer) const { return apBuffer == pItem; }
    void StartProcessing(void *apBuffer) { pItem = apBuffer; }
    void ClearItem() { pItem = 0; }
    void * GetItem() const { return pItem; }
private:
    void * pItem;  // 0x0
};

struct RQEmitBuffer {
    bool IsEmitting(void *apBuffer) const { return apBuffer == pItem; }
    void StartEmitting(void *apBuffer) { pItem = apBuffer; }
    void ClearItem() { pItem = 0; }
    void * GetItem() const { return pItem; }
private:
    void * pItem;  // 0x0
};

class RenderQueueProcessor {
public:
    enum QueueProcessMode {
        QPM_Any,
        QPM_One,
        QPM_All,
    };
    enum QueueProcessFilter {
        QPF_All,
        QPF_CacheableOnly,
    };
    RenderQueueProcessor(Scaleform::Render::RenderQueue &, Scaleform::Render::HAL *);
    ~RenderQueueProcessor();
    Scaleform::Render::HAL * GetHAL() const { return pHAL; }
    MeshCache *GetMeshCache() const { return (MeshCache *)Caches.GetCache(Cache_Mesh); }
    void BeginFrame();
    void Flush();
    void ProcessQueue(Scaleform::Render::RenderQueueProcessor::QueueProcessMode);
    Scaleform::Render::RenderQueueProcessor::QueueProcessFilter GetQueuePrepareFilter() const { return QueuePrepareFilter; }
    void SetQueuePrepareFilter(Scaleform::Render::RenderQueueProcessor::QueueProcessFilter aeQueueProcessFilter) {
        QueuePrepareFilter = aeQueueProcessFilter;
    }
    Scaleform::Render::RenderQueueProcessor::QueueProcessFilter GetQueueEmitFilter() const { return QueueEmitFilter; }
    void SetQueueEmitFilter(Scaleform::Render::RenderQueueProcessor::QueueProcessFilter aeQueueProcessFilter) {
        QueueEmitFilter = aeQueueProcessFilter;
    }
    Scaleform::Render::RQPrepareBuffer * GetPrepareItemBuffer() { return &PrepareItemBuffer; }
    Scaleform::Render::RQEmitBuffer * GetEmitItemBuffer() { return &EmitItemBuffer; }
    Scaleform::Render::RQCacheInterface & GetQueueCachesRef() { return Caches; }
private:
    void drawProcessedPrimitives();
    void resetBufferItems() {
        PrepareItemBuffer.ClearItem();
        EmitItemBuffer.ClearItem();
    }
    void operator=(const Scaleform::Render::RenderQueueProcessor &);
    Scaleform::Render::HAL * pHAL;  // 0x0
    Scaleform::Render::RQCacheInterface Caches;  // 0x8
    Scaleform::Render::RenderQueue & Queue;  // 0x20
    Scaleform::Render::MeshCache::QueueMode QueueMode;  // 0x28
    Scaleform::Render::RenderQueueProcessor::QueueProcessFilter QueuePrepareFilter;  // 0x2c
    Scaleform::Render::RenderQueueProcessor::QueueProcessFilter QueueEmitFilter;  // 0x30
    Scaleform::Render::RenderQueue::Iterator CurrentItem;  // 0x38
    union {
        Scaleform::Render::RQPrepareBuffer PrepareItemBuffer;  // 0x48
        unsigned char PrepareItemBufferBytes[192];  // 0x48
    };
    union {
        Scaleform::Render::RQEmitBuffer EmitItemBuffer;  // 0x108
        unsigned char EmitItemBufferBytes[64];  // 0x108
    };
};

}  // namespace Render

}  // namespace Scaleform
