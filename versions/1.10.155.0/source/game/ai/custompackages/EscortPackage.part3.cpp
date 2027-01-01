#include "f4_common.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "BSTArray.h"

// @f4 0x140f533b0
// EscortActorPackageData::~EscortActorPackageData   escortpackage.cpp:40
namespace f4m_140f533c0 {
struct MemoryManager;
struct ActorPackageData;
struct EscortActorLink;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSSimpleList_dtor(EscortActorLink* link) throw();
void ActorPackageData_dtor(ActorPackageData* data) throw();
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned) throw();

struct EscortActorLink
{
    uint32_t actorHandle;
    EscortActorLink* next;

    ~EscortActorLink() throw() { BSSimpleList_dtor(this); }
};

inline void ReleaseActorLink(EscortActorLink* link) throw()
{
    if (link)
    {
        link->~EscortActorLink();
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, link, false);
    }
}

struct EscortActorList
{
    EscortActorLink head;

    __forceinline ~EscortActorList() throw()
    {
        EscortActorLink* const empty = 0;
        if (head.next != empty)
        {
            EscortActorLink* next;
            do
            {
                next = head.next->next;
                head.next->next = empty;
                ReleaseActorLink(head.next);
                head.next = next;
            }
            while (next != empty);
        }
        head.actorHandle = 0;
    }
};

struct __declspec(novtable) ActorPackageData
{
    virtual ~ActorPackageData() throw() { ActorPackageData_dtor(this); }

    void* package;
    void* owner;
    uint64_t runtimeState;
};

struct EscortActorPackageData : ActorPackageData
{
    EscortActorList actors;

    __forceinline ~EscortActorPackageData() throw() {}
    void EscortActorPackageData_dtor();
};

void EscortActorPackageData::EscortActorPackageData_dtor()
{
    this->EscortActorPackageData::~EscortActorPackageData();
}
}   // namespace f4m_140f533c0

// @f4 0x140f53470
// EscortActorPackageData::Init   escortpackage.cpp:104
namespace f4m_140f53480 {
struct SourceForm;
void* TESPackage_GetEscortPackageData(SourceForm* source);

struct LinkId {
    __forceinline LinkId(const uint32_t& value) : value(value) {}

    uint32_t value;
};

struct LinkData {
    __forceinline LinkData(const uint32_t& id, SourceForm* source) : id(id), source(source) {}

    LinkId id;
    SourceForm* source;
};

struct FormLink {
    void EscortActorPackageData_Init(const uint32_t& id, SourceForm* source);

    uint64_t unk00;
    LinkData data;
    void* resolved;
};

// Initialises the link and resolves its source.
void FormLink::EscortActorPackageData_Init(const uint32_t& id, SourceForm* source) {
    data.LinkData::LinkData(id, source);
    resolved = TESPackage_GetEscortPackageData(source);
}
}   // namespace f4m_140f53480

// @f4 0x140f534a0
// EscortActorPackageData::AddEscortedActor   escortpackage.cpp:46
namespace f4m_140f534b0 {
// src: PC_PDB_2019 0x140f534b0

class Actor;
class EscortedActorNode;

// The engine's heap: Allocate is the instance entry point the game's objects use.
class MemoryManager
{
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abUnknown);
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);

    friend class EscortedActorNode;
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    unsigned int m_uiHandle;

    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRHS) : m_uiHandle(arRHS.m_uiHandle) {}
};

template <class T, class TUntyped>
class BSPointerHandle : public TUntyped
{
public:
    BSPointerHandle() : TUntyped() {}
    BSPointerHandle(const BSPointerHandle& arRHS) : TUntyped(arRHS) {}
};

class ActorPackageData
{
public:
    unsigned int m_uiFormID;
    unsigned int m_uiFlags;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSSimpleList<ActorHandle> ActorHandleList;

// A node of the escorted list: the item it carries, then the link.
class EscortedActorNode
{
public:
    ActorHandle m_item;
    ActorHandleList* m_pkNext;

    explicit EscortedActorNode(const ActorHandle& arItem) : m_item(arItem), m_pkNext(0) {}

    static void* operator new(size_t auiSize)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);

        return DAT_1438cc980.Allocate(auiSize, 0, false);
    }
};

class EscortActorPackageData : public ActorPackageData
{
public:
    ActorHandle hActor;
    void* pPackage;
    const void* pPackageData;
    ActorHandleList EscortedActors;

    void AddEscortedActor(ActorHandle ahActor);
};

void EscortActorPackageData::AddEscortedActor(ActorHandle ahActor)
{
    ActorHandleList* const pHead = &EscortedActors;
    ActorHandleList* pList = pHead;
    while (pList)
    {
        if (pList->m_item.m_uiHandle == ahActor.m_uiHandle)
            return;

        pList = pList->m_pkNext;
    }

    if (!ahActor.m_uiHandle)
        return;

    if (!pHead->m_item.m_uiHandle)
    {
        pHead->m_item = ahActor;
        return;
    }

    EscortedActorNode* pNode = new EscortedActorNode(pHead->m_item);
    pNode->m_pkNext = pHead->m_pkNext;
    pHead->m_pkNext = reinterpret_cast<ActorHandleList*>(pNode);
    pHead->m_item = ahActor;
}
}   // namespace f4m_140f534b0
