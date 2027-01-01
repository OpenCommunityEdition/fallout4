#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1407feea0
// AnimationSystemUtils::TESModelAndAnimationHandles::DoOnCollectionFinished   animationsystemfileloadutils.cpp:107
namespace f4m_1407feeb0 {
class NiAVObject;
extern void BSFixedString_ctor(BSFixedString*);
extern void BSFixedString_dtor(BSFixedString*);
extern const char* BSFixedString_QString(const BSFixedString*);
class LocalFixedString : public BSFixedString {
public:
    LocalFixedString() { BSFixedString_ctor(this); }
    ~LocalFixedString() { BSFixedString_dtor(this); }
};
enum IO_TASK_PRIORITY {};
class QueuedFile {
public:
    virtual ~QueuedFile();
    uint64_t iKey;
    char schedulingLinks[0x20];
    long iRefCount;
    char collectionState[0x88-0x34];
    void QueueMe();
};
namespace BShkbHkxDB {
class QueuedHandles : public QueuedFile {
public:
    char animationRequests[0xe0-sizeof(QueuedFile)];
    QueuedHandles(IO_TASK_PRIORITY, QueuedFile*);
    void SetCallback(void*, void (*)(void*));
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
};
}
template<class T> class BSAutoQueuedResourceCollection {
public:
    T* handles;
    QueuedFile* parent;
    IO_TASK_PRIORITY priority;
    BSAutoQueuedResourceCollection(QueuedFile* file, IO_TASK_PRIORITY p)
        : handles(0), parent(file), priority(p) {}
    virtual ~BSAutoQueuedResourceCollection() {
        if (handles) {
            handles->QueueMe();
            T* queued = handles;
            if (queued) {
                long refs = _InterlockedDecrement(&queued->iRefCount);
                if (!refs) delete queued;
            }
        }
    }
    T* operator->() {
        if (!handles) {
            T* fresh = new T(priority, parent);
            if (fresh != handles) {
                T* old = handles;
                if (fresh) _InterlockedIncrement(&fresh->iRefCount);
                handles = fresh;
                if (old) {
                    long refs = _InterlockedDecrement(&old->iRefCount);
                    if (!refs) delete old;
                }
            }
        }
        return handles;
    }
};
class NiAVObject {};
class NiNode : public NiAVObject {};
template<class T> class NiPointer {
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
};
namespace TESModelDB {
struct Resource {
    char NameID[12];
    volatile unsigned Ctrl;
    char streamAndArguments[16];
    NiPointer<NiNode> Data;
    bool IsLoaded() const {
        unsigned state = Ctrl & 0x70000000;
        return state == 0x30000000 || state == 0x40000000;
    }
};
class TESQueuedHandles : public QueuedFile {
public:
    struct HandleEntry { Resource* model; char requestData[16]; };
    unsigned capacity : 31;
    unsigned localStorage : 1;
    union { HandleEntry local[2]; HandleEntry* heap; };
    unsigned count;
    char requestState[12];
    __forceinline HandleEntry* Entries() { return localStorage ? local : heap; }
};
}
namespace AnimationSystemUtils {
bool RetrieveBehaviorGraphDataFrom3D(const NiAVObject&, const char*, BSFixedString&);
bool QueueAnimationsForProject(const char*, BSAutoQueuedResourceCollection<BShkbHkxDB::QueuedHandles>&, BSFixedString&);
class TESModelAndAnimationHandles : public TESModelDB::TESQueuedHandles {
    void* pArg;
    void (*pCallback)(void*);
    protected:
    virtual void DoOnCollectionFinished();
};

// src: PC_PDB_2019 0x1407feeb0
void TESModelAndAnimationHandles::DoOnCollectionFinished() {
    BSAutoQueuedResourceCollection<BShkbHkxDB::QueuedHandles> handleQueue(this, static_cast<IO_TASK_PRIORITY>(iKey >> 56));
    LocalFixedString behaviorGraphProjectPath, projectName;
    bool queued = false;
    for (unsigned i = 0; i < count; ++i) {
        TESModelDB::Resource* resource = Entries()[i].model;
        if (resource && resource->IsLoaded() && Entries()[i].model->Data &&
            RetrieveBehaviorGraphDataFrom3D(*Entries()[i].model->Data, 0, behaviorGraphProjectPath)) {
            queued = QueueAnimationsForProject(BSFixedString_QString(&behaviorGraphProjectPath), handleQueue, projectName) || queued;
        }
    }
    if (queued) handleQueue->SetCallback(pArg, pCallback);
    else if (pCallback && pArg) pCallback(pArg);
}
}
}   // namespace f4m_1407feeb0
