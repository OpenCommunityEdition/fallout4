#include "f4_common.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x140f53650
// EscortActorPackageData::GetNumEscortedActorsOfType   escortpackage.cpp:61
namespace f4m_140f53660 {
class Actor;
class MemoryManager;
class TESBoundObject;
class TESObjectREFR;
extern bool BSPointerHandleManagerInterface_GetSmartPointer(void * aHandle, void * spSmartPointerOut);
extern bool Actor_IsFollowing(Actor *self, class Actor * apLeader);
extern void BSSimpleList_RemoveAll(void *self, void * apDeallocateFn, void * apArg);
extern void MemoryManager_UpdateInitState(char * apInstanceBuffer, unsigned int * apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager *self, void * apMem, bool abAlignmentRequired);
extern bool BSPointerHandleManagerInterface_GetSmartPointer_2(const void * aHandle, void * spSmartPointerOut);
extern bool TESObjectREFR_GetIsOfType(TESObjectREFR *self, class TESBoundObject * apObj);

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
    void DecRefCount() {
        long remaining = _InterlockedDecrement(&refCount);
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};
class TESObjectREFR {
public:
    char formHeader[16];
    unsigned int iFormFlags;
    char formTail[12];
    BSHandleRefObject handleRef;
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
};
class Actor : public TESObjectREFR {};
template<class T> struct NiPointer {
    T* ptr;
    explicit NiPointer(T* actor) : ptr(actor) {}
    ~NiPointer() { if (ptr) ptr->handleRef.DecRefCount(); }
};
struct ActorHandle {
    unsigned int value;
    ActorHandle(const ActorHandle& rhs) : value(rhs.value) {}
};
static inline Actor* Resolve(ActorHandle& handle) {
    Actor* actor = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&handle, &actor);
    return actor;
}
static inline Actor* Resolve(const ActorHandle& handle) {
    Actor* actor = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&handle, &actor);
    return actor;
}
typedef BSSimpleList<ActorHandle> ActorList;
static inline void DestroyNode(ActorList* node) {
    node->m_pkNext = 0;
    BSSimpleList_RemoveAll(node, 0, 0);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager*>(DAT_1438cc980), node, false);
}
class TESPackage;
class TESEscortPackageData;
class EscortActorPackageData {
    void* vtable;
    ActorHandle hActor;
    TESPackage* pPackage;
    const TESEscortPackageData* pPackageData;
    ActorList EscortedActors;
public:
    int GetNumEscortedActorsOfType(Actor* apEscorter, TESBoundObject* apType);
};

// src: PC_PDB_2019 0x140f53660
int EscortActorPackageData::GetNumEscortedActorsOfType(Actor* apEscorter, TESBoundObject* apType)
{
    ActorList* const head = &EscortedActors;
    ActorList* node = head;
    while (node) {
        ActorHandle currentHandle = node->m_item;
        node = node->m_pkNext;
        ActorHandle hactor(currentHandle);
        NiPointer<Actor> spActor(Resolve(hactor));
        if (spActor.ptr && (spActor.ptr->IsDeleted() || !Actor_IsFollowing(spActor.ptr, apEscorter))) {
            if (hactor.value) {
                ActorList* next = head->m_pkNext;
                if (next || head->m_item.value) {
                    ActorList* current = &EscortedActors;
                    ActorList* previous = current;
                    for (; current; current = current->m_pkNext) {
                        if (current->m_item.value == hactor.value) {
                            if (current == head) {
                                if (next) {
                                    head->m_pkNext = next->m_pkNext;
                                    head->m_item = next->m_item;
                                    DestroyNode(next);
                                } else {
                                    head->m_item.value = 0;
                                }
                            } else {
                                previous->m_pkNext = current->m_pkNext;
                                DestroyNode(current);
                            }
                            break;
                        }
                        previous = current;
                    }
                }
            }
            if (head->m_pkNext || head->m_item.value)
                node = head;
        }
    }
    int count = 0;
    for (node = head; node; node = node->m_pkNext) {
        NiPointer<Actor> spactor(Resolve(static_cast<const ActorHandle&>(node->m_item)));
        if (spactor.ptr && TESObjectREFR_GetIsOfType(spactor.ptr, apType))
            ++count;
    }
    return count;
}
}   // namespace f4m_140f53660
