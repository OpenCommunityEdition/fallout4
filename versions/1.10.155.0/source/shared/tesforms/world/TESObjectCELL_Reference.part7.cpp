// @f4 0x1403eae30
// std::unique_ptr<`anonymous namespace'::QueuedNodeAttaches,std::default_delete<`anonymous namespace'::QueuedNodeAttaches> >::_Delete   memory:1442
#include <memory>
#include <intrin.h>

class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);
extern void BSTObjectArena_dtor(void*);

class NiNode {
public:
    virtual ~NiNode();
    virtual void DeleteThis();
    long refCount;
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }
};

namespace {
class QueuedNodeAttaches {
    NiNode* node;
    void* context;
    struct AttachQueue {
        void* data;
    } attaches;
public:
    ~QueuedNodeAttaches() throw()
    {
        BSTObjectArena_dtor(&attaches);
        if (node)
            node->DecRefCount();
    }
    void operator delete(void* storage)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
    }
};
}

// src: PC_PDB_2019 0x1403eae40
template void std::unique_ptr<QueuedNodeAttaches>::_Delete();
