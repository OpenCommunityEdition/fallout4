#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <wchar.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <memory>
#include "BSExtraData.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdlib.h>
#include "BSSpinLock.h"
#include <stdarg.h>
#include <stdio.h>

// @f4 0x140044900
// InitActionI::SaveGame   extrainitactions.cpp:33
namespace f4m_140044900 {
// addr: 0x140044900
// src: reasoned name, PC_PDB_2019 0x140044900, init action save writer

struct SaveBufferLayout_140044900
{
    void* pVTable;           // +0x00
    char* pBuffer;           // +0x08
    uint32_t uiCapacity;     // +0x10
    uint32_t uiPosition;     // +0x14
};

class BGSSaveGameBuffer : public SaveBufferLayout_140044900
{
public:
    template <class T>
    void Put(T aValue, uint32_t auiSize)
    {
        uint32_t uiNewPos = uiPosition + auiSize;
        if (uiNewPos > uiCapacity)
            ExpandBuffer(uiNewPos);
        *reinterpret_cast<T*>(pBuffer + uiPosition) = aValue;
        uiPosition = uiNewPos;
    }

    void SaveData(const void* apData, uint32_t auiSize, uint32_t auiType, uint32_t auiMeta)
    {
        if (auiSize == 4)
            Put(*static_cast<const uint32_t*>(apData), auiSize);
        else
            SaveDataEndian(apData, auiSize, auiType, auiMeta);
    }

    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiType, uint32_t auiMeta);

protected:
    void ExpandBuffer(uint32_t auiSize);
};

class InitActionI_140044900 {
public:
    virtual ~InitActionI_140044900();
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void InitActionI_SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void v4();
    virtual void v5();
    virtual uint32_t GetType() const;
};

// Writes the action type so it can be rebuilt on load.
void InitActionI_140044900::InitActionI_SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    uint32_t type = GetType();
    apSaveGameBuffer->SaveData(&type, sizeof(type), 1, 0);
}
}   // namespace f4m_140044900

// @f4 0x140044960
// InitActionI::OnFinishLoadGame   extrainitactions.cpp:122
namespace f4m_140044960 {
// Does nothing (an empty override or callback).
void InitActionI_OnFinishLoadGame()
{
}
}   // namespace f4m_140044960

// @f4 0x140044a40
// InitActionI::Prepend   extrainitactions.cpp:77
namespace f4m_140044a40 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    virtual void vf0(int);
};

void InitActionI_Append(Object2*, void*, void*);

void InitActionI_Prepend(Object2* apArg1, Object* apArg2)
{
    void* value = apArg1->m0;
    apArg1->m0 = apArg2->m0;
    apArg2->m0 = 0;
    {
        void* tmp;
        tmp = value;
        InitActionI_Append(apArg1, &tmp, value);
    }
    if (apArg2->m0 != 0)
    {
        apArg2->m0->vf0(1);
        return;
    }
}
}   // namespace f4m_140044a40

// @f4 0x140044a90
// InitActionI::Remove   extrainitactions.cpp:89
namespace f4m_140044a90 {
struct Node_140044a90 {
    char pad[8];
    char payload[8];
};

struct List_140044a90 {
    Node_140044a90* head;
};

List_140044a90* std_unique_ptr_op_assign(List_140044a90* list, void* payload);
List_140044a90* InitActionI_ForEach(Node_140044a90* head, Node_140044a90*** where);

void InitActionI_Remove(List_140044a90* self, Node_140044a90* node)
{
    Node_140044a90* head = self->head;
    if (head && node) {
        if (node == head) {
            std_unique_ptr_op_assign(self, node->payload);
        } else {
            Node_140044a90** p = &node;
            InitActionI_ForEach(head, &p);
        }
    }
}
}   // namespace f4m_140044a90

// @f4 0x140044ae0
// ExtraInitActions::~ExtraInitActions   extrainitactions.cpp:131
namespace f4m_140044ae0 {
extern "C" char DAT_142c4be60[];
extern "C" char DAT_142c4bdf0[];
struct S { void* vtbl; char pad[0x10]; void* f18; };
void ExtraInitActions_dtor(S* self) {
    self->vtbl = DAT_142c4be60;
    void* p = self->f18;
    if (p) {
        void** vt = *(void***)p;
        ((void(*)(void*, int))vt[0])(p, 1);
        self->f18 = nullptr;
    }
    void* q = self->f18;
    if (q) {
        void** vt = *(void***)q;
        ((void(*)(void*, int))vt[0])(q, 1);
    }
    self->vtbl = DAT_142c4bdf0;
}
}   // namespace f4m_140044ae0

// @f4 0x140044b40
// ExtraInitActions::Find   extrainitactions.cpp:141
namespace f4m_140044b40 {
class Node_140044b40;
struct NodePtr_140044b40
{
    Node_140044b40* p;
    operator Node_140044b40*() const { return p; }
};

class Node_140044b40
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual uint32_t V6();

    NodePtr_140044b40 next;             // 0x08
};

class List_140044b40
{
public:
    Node_140044b40* ExtraInitActions_Find(uint32_t id);

    char pad00[0x18];
    NodePtr_140044b40 head;             // 0x18
};

Node_140044b40* List_140044b40::ExtraInitActions_Find(uint32_t id)
{
    Node_140044b40* result = 0;
    for (Node_140044b40* node = head; node; node = node->next)
    {
        if (node->V6() == id)
        {
            result = node;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140044b40

// @f4 0x140044b90
// ExtraInitActions::Append   extrainitactions.cpp:163
namespace f4m_140044b90 {
// src: RTTI (InitActionI, the base of BGSConveyorBelt::ConveyorBelt and the other queued init actions)
class InitActionI
{
public:
    virtual ~InitActionI();

    std::unique_ptr<InitActionI> next;  // 08 the following action in the queue
};

// Appends an action (and anything chained behind it) at the tail of a queue.
void InitActionI_Append(std::unique_ptr<InitActionI>* queue, std::unique_ptr<InitActionI> action) throw();

// The object that keeps the pending init actions (one is found per form by the caller).
class InitActionQueue
{
public:
    void AddAction(std::unique_ptr<InitActionI> action) throw();

    char header[0x18];                     // 00 not used here
    std::unique_ptr<InitActionI> actions;  // 18
};

// src: reasoned name (takes ownership of the action and appends it to the queue at +0x18; callers pass newly built
// BGSConveyorBelt::ConveyorBelt init actions)
void InitActionQueue::AddAction(std::unique_ptr<InitActionI> action)
{
    InitActionI_Append(&actions, std::move(action));
}
}   // namespace f4m_140044b90

// @f4 0x140044be0
// ExtraInitActions::Prepend   extrainitactions.cpp:171
namespace f4m_140044be0 {
// The pointer assignment helper.  src: traced callee
extern "C" void InitActionI_Append(void* a, void* b);

// The object's virtual table; slot 0 releases it.  src: reasoned name
struct VTable {
    void (*m_pMethod0)(void* self, int a2);   // +0x00
};

// The object.  src: reasoned name
struct Obj {
    VTable* m_pVTable;   // +0x00
};

// The owner.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x18];
    Obj* m_pField18;   // +0x18
};

// Moves the pointer in and releases the replaced one.  src: reasoned name
void ExtraInitActions_Prepend(Self* self, Obj** a2)
{
    Obj* v = *a2;
    *a2 = 0;

    {
        Obj* old = self->m_pField18;
        self->m_pField18 = v;
        InitActionI_Append(&self->m_pField18, &old);
    }

    if (*a2)
    {
        (*a2)->m_pVTable->m_pMethod0(*a2, 1);
    }
}
}   // namespace f4m_140044be0

// @f4 0x140044c40
// ExtraInitActions::Remove   extrainitactions.cpp:180
namespace f4m_140044c40 {
struct InitActionI;
void InitActionI_ForEach(InitActionI*, void*);
void std_unique_ptr_op_assign(void*, void*);
struct UniquePtr {
    InitActionI* p;
    UniquePtr& operator=(UniquePtr&& o) { std_unique_ptr_op_assign(this, &o); return *this; }
};
struct InitActionI { uint64_t pad; UniquePtr upNext; void ForEach(void* fn) { InitActionI_ForEach(this, fn); } };
struct ExtraInitActions { uint8_t pad[0x18]; UniquePtr upHead; bool Remove(InitActionI*); };
struct Closure { InitActionI** pp; };
bool ExtraInitActions::Remove(InitActionI* action) {
    InitActionI* spill = action;
    InitActionI* cur = upHead.p;
    if (cur && spill) {
        if (spill == cur) upHead = static_cast<UniquePtr&&>(spill->upNext);
        else {
            Closure c; c.pp = &spill;
            cur->ForEach(&c);
        }
    }
    return upHead.p == nullptr;
}
}   // namespace f4m_140044c40

// @f4 0x140044cb0
// ExtraInitActions::RemoveAction   extrainitactions.cpp:226
namespace f4m_140044cb0 {
// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;            // 00
    volatile uint32_t uiLockCount;      // 04
};

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (EXTRA_DATA_TYPE)
enum EXTRA_DATA_TYPE
{
    kInitActions = 0x16
};

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;
    void RemoveExtra(BSExtraData* apExtra, bool abDelete);

    BSExtraData* pHead;     // 00
    BSExtraData** ppTail;   // 08
    unsigned char* pFlags;  // 10
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void* __vftable;                // 00
    BaseExtraList kExtraData;       // 08
    BSReadWriteLock kExtraRWLock;   // 20
};

// src: PC_PDB_2019 (TESObjectREFR, reduced to the extra list)
class TESObjectREFR
{
public:
    char unk00[0x100];
    ExtraDataList* spExtraList;     // 100 (BSTSmartPointer<ExtraDataList>)
};

// src: PC_PDB_2019 (InitActionI)
class InitActionI
{
public:
    virtual ~InitActionI();

    template <class T>
    void ForEach(const T& arFunctor);

    std::unique_ptr<InitActionI> upNext;    // 08
};

// src: PC_PDB_2019 (UnlinkInitActionFunc)
struct UnlinkInitActionFunc
{
    InitActionI*& rpAction;
};

// src: PC_PDB_2019 (ExtraInitActions)
class ExtraInitActions : public BSExtraData
{
public:
    static void RemoveAction(TESObjectREFR& arReference, InitActionI* apAction) throw();

    std::unique_ptr<InitActionI> upHead;    // 18
};

// src: PC_PDB_2019 0x140044cb0
// Unlinks the action from the reference's init action chain; drops the extra data once the chain is empty.
void ExtraInitActions::RemoveAction(TESObjectREFR& arReference, InitActionI* apAction) throw()
{
    ExtraInitActions* pExtra;
    {
        ExtraDataList* pList = arReference.spExtraList;
        BSAutoReadLock kLock(&pList->kExtraRWLock);
        pExtra = static_cast<ExtraInitActions*>(pList->kExtraData.GetExtraData(kInitActions));
    }
    if (pExtra)
    {
        InitActionI* pAction = apAction;
        if (pExtra->upHead && pAction)
        {
            if (pAction == pExtra->upHead.get())
            {
                pExtra->upHead = std::move(pAction->upNext);
            }
            else
            {
                UnlinkInitActionFunc kFunc = { pAction };
                pExtra->upHead->ForEach(kFunc);
            }
        }
        if (!pExtra->upHead)
        {
            ExtraDataList* pList = arReference.spExtraList;
            BSAutoWriteLock kLock(&pList->kExtraRWLock);
            pList->kExtraData.RemoveExtra(pExtra, true);
        }
    }
}
}   // namespace f4m_140044cb0

// @f4 0x140044eb0
// ExtraInitActions::SaveGame   extrainitactions.cpp:190
namespace f4m_140044eb0 {
class TESObjectREFR;
class BGSLoadFormBuffer;
class ExtraInitActions;

void BGSSaveGameBuffer_ExpandBuffer(void* apThis, unsigned int auiMinSize);

// src: PDB 1.10.155
struct BGSSaveLoadBuffer
{
    char* pBuffer;   // 00
};

// src: PDB 1.10.155
struct BGSSaveGameBuffer
{
    void** __vftable;              // 00
    BGSSaveLoadBuffer Buffer;      // 08
    unsigned int iBufferSize;      // 10
    unsigned int iBufferPosition;  // 14

    template <class T>
    void SaveSimpleData(T aData, unsigned int& rPosition)
    {
        rPosition = iBufferPosition + sizeof(T);
        if (rPosition > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(this, rPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = rPosition;
    }

    void SaveData(const int* apData, unsigned int auiSize, unsigned int aUnusedMetaData, unsigned int& rPosition)
    {
        if (auiSize == sizeof(int))
            SaveSimpleData(*apData, rPosition);
        else
            SaveDataEndian(apData, auiSize, sizeof(int), aUnusedMetaData);
    }

    void SaveDataEndian(const void*, unsigned int, unsigned int, unsigned int);
};

// src: PDB 1.10.155
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 - the table order of InitActionI_vtbl
class InitActionI
{
public:
    virtual ~InitActionI();                                                             // slot 0
    virtual unsigned int OnInit(TESObjectREFR* apRef);                                   // slot 1
    virtual unsigned int OnDetach(TESObjectREFR* apRef);                                 // slot 2
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);                          // slot 3
    virtual void LoadGame(BGSLoadFormBuffer* apLoadBuffer, ExtraInitActions* apParent);   // slot 4

    std::unique_ptr<InitActionI> upNext;   // 08
};

// src: PDB 1.10.155
class ExtraInitActions : public BSExtraData
{
public:
    std::unique_ptr<InitActionI> upHead;   // 18

    // src: PC_PDB_2019 0x140044eb0
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// Saves the action count, then asks every action to save itself.
void ExtraInitActions::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    int count;
    InitActionI* pAction = upHead.get();
    {
        int numActions = 0;
        for (; pAction != nullptr; pAction = pAction->upNext.get())
            ++numActions;
        count = numActions;
    }

    unsigned int uiPosition;
    apSaveGameBuffer->SaveData(&count, sizeof(count), 0, uiPosition);

    if (count != 0)
    {
        auto saveGame = [&apSaveGameBuffer](InitActionI* apAction) { apAction->SaveGame(apSaveGameBuffer); };
        for (pAction = upHead.get(); pAction != nullptr; pAction = pAction->upNext.get())
            saveGame(pAction);
    }
}
}   // namespace f4m_140044eb0

// @f4 0x140044f50
// ExtraInitActions::LoadGame   extrainitactions.cpp:208
namespace f4m_140044f50 {
class TESObjectREFR;
class BGSSaveFormBuffer;
class ExtraInitActions;

class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiEndianSize);
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer {};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned int auiKey, unsigned int auiStart);
}

class InitActionI
{
public:
    virtual ~InitActionI();
    virtual unsigned int OnInit(TESObjectREFR& arRef) = 0;
    virtual unsigned int OnDetach(TESObjectREFR& arRef) = 0;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, ExtraInitActions& arExtra);

protected:
    static void Append(std::unique_ptr<InitActionI>& arupHead, std::unique_ptr<InitActionI> aupAction);
    friend class ExtraInitActions;
};

template<class T> struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

template<class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// Fixed-capacity hash map of creators keyed by type id.
template<class K, class V, unsigned int N>
class BSTStaticHashMapBase
{
public:
    struct Entry
    {
        K key;
        V value;
        Entry* pNext;
    };

    const Entry* Find(const K& akKey) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, akKey, 0);
        const Entry* found = 0;
        if (pTable) {
            const Entry* entry = &pTable[(uiSize - 1) & crc];
            if (entry && entry->pNext) {
                do {
                    if (entry->key == akKey) {
                        found = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }

    bool GetAt(const K& akKey, V& arValue) const
    {
        const Entry* entry = Find(akKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }

    uint32_t uiUnknown00;   // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    Entry entries[N];       // fixed-capacity table storage
    Entry* pTable;
};

template<class K, class C, int N, template<class> class S>
class BSTFactoryManager : public S<BSTFactoryManager<K, C, N, S> >
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    BSTStaticHashMapBase<K, const C*, N> creators;
};

class ExtraInitActions : public BSExtraData
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    std::unique_ptr<InitActionI> upHead;
};

// src: PC_PDB_2019 0x140044f50
void ExtraInitActions::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    typedef IBSTCreator<InitActionI> Creator;
    typedef BSTFactoryManager<unsigned int, Creator, 16, BSTSingletonImplicit> Factory;

    unsigned int count = 0;
    apLoadGameBuffer->LoadDataEndian(&count, 4, 4);
    for (unsigned int i = 0; i < count; ++i) {
        unsigned int type = 0;
        apLoadGameBuffer->LoadDataEndian(&type, 4, 4);
        InitActionI* action = 0;
        const Creator* creator;
        if (Factory::QInstance().creators.GetAt(type, creator) && creator)
            action = creator->Create();
        action->LoadGame(apLoadGameBuffer, *this);
        InitActionI::Append(upHead, std::unique_ptr<InitActionI>(action));
    }
}
}   // namespace f4m_140044f50

// @f4 0x1400450a0
// <lambda_71855aa17081447a3c899923ebc14e69>::operator()   extrainitactions.h:136
namespace f4m_1400450a0 {
bool lambda_71855aa1_op_call(void* a, void* b) {
    void** vt = *(void***)b;
    void* self = b;
    void* arg = *(void**)a;
    ((void(*)(void*, void*))vt[1])(self, arg);
    return true;
}
}   // namespace f4m_1400450a0

// @f4 0x1400450d0
// <lambda_6bf93371a3307db5e96e41440222ddd8>::operator()   extrainitactions.h:139
namespace f4m_1400450d0 {
bool lambda_6bf93371_op_call(void* a, void* b) {
    void** vt = *(void***)b;
    void* self = b;
    void* arg = *(void**)a;
    ((void(*)(void*, void*))vt[2])(self, arg);
    return true;
}
}   // namespace f4m_1400450d0

// @f4 0x140045100
// <lambda_1cdaeed71a447a8cd94674ff182d89ce>::operator()   extrainitactions.h:150
namespace f4m_140045100 {
bool lambda_1cdaeed7_op_call(void* a, void* b) {
    void** vt = *(void***)b;
    void* self = b;
    void* arg = *(void**)a;
    ((void(*)(void*, void*))vt[5])(self, arg);
    return true;
}
}   // namespace f4m_140045100

// @f4 0x140045130
// <lambda_0d0705f6f07f702c9b3c9fc8c11bbfa0>::operator()   extrainitactions.cpp:56
namespace f4m_140045130 {
// A reference-counted object: the vtable slot 0 deletes it, the count is at +0x08.
// src: reasoned name
class RefObject {
public:
    virtual void Delete(uint32_t uiFlags);   // +0x00
    long m_iRefCount;                        // +0x08
};

// An owning pointer: the release happens on destruction.  src: reasoned name
class NiPointer {
public:
    NiPointer() throw() : m_pObject(NULL) {}

    ~NiPointer() throw()
    {
        if (m_pObject != NULL)
            m_pObject->Delete(1);
    }

    NiPointer& operator=(NiPointer& other) throw()
    {
        if (this != &other)
        {
            RefObject* pOld = m_pObject;
            RefObject* pNew = other.m_pObject;
            other.m_pObject = NULL;
            if (pNew != pOld)
            {
                if (pOld != NULL)
                    pOld->Delete(1);
                m_pObject = pNew;
            }
        }
        return *this;
    }

    RefObject* m_pObject;   // +0x00
};

// The source holder: the slot the pointer is taken from.  src: reasoned name
struct SourceHolder {
    NiPointer* m_pSlot0;   // +0x00
};

// The destination holder: the pointer slot at +0x08.  src: reasoned name
struct DestHolder {
    uint8_t m_pad00[0x08];
    NiPointer m_sp8;   // +0x08
};

// Moves the source pointer into the destination slot when it is still empty.
// src: reasoned name
bool lambda_0d0705f6_op_call(SourceHolder* pSource, DestHolder* pDest)
{
    if (pDest->m_sp8.m_pObject == NULL)
    {
        NiPointer temp;
        temp.m_pObject = pSource->m_pSlot0->m_pObject;
        pSource->m_pSlot0->m_pObject = NULL;
        pDest->m_sp8 = temp;
        return false;
    }

    return true;
}
}   // namespace f4m_140045130

// @f4 0x1400451d0
// <lambda_660a9935da7ee59c931ef15bc27cf143>::operator()   extrainitactions.cpp:102
namespace f4m_1400451d0 {
// src: PC_PDB_2019 0x1400451d0
// A node of the ExtraInitActions action list. Each node owns the next one.
class InitActionI
{
public:
    virtual ~InitActionI();

    std::unique_ptr<InitActionI> m_next;  // +0x08
};

// Stand-in for the closure the original source built as a lambda. It held a
// reference to the pointer that owns the action being looked for, and when it
// met the node owning that action it unlinked the action from the list.
class InitActionMatcher
{
public:
    bool lambda_660a9935_op_call(InitActionI* arTest);

private:
    std::unique_ptr<InitActionI>* m_action;
};

bool InitActionMatcher::lambda_660a9935_op_call(InitActionI* arTest)
{
    if (arTest->m_next.get() == m_action->get())
    {
        std::unique_ptr<InitActionI> unlinked = std::move((*m_action)->m_next);
        arTest->m_next = std::move(unlinked);
        return false;
    }

    return true;
}
}   // namespace f4m_1400451d0

// @f4 0x140045280
// <lambda_363e0d7d48d3762d3d24b1239ed6a38f>::operator()   extrainitactions.cpp:147
namespace f4m_140045280 {
struct B {
    void** vtbl;
};

struct A {
    void* p;
    void** out;
};

bool lambda_363e0d7d_op_call(A* a, B* b)
{
    uint32_t v = ((uint32_t (*)(B*))b->vtbl[6])(b);
    if (v == *(uint32_t*)a->p)
        *a->out = b;
    return *a->out == nullptr;
}
}   // namespace f4m_140045280

// @f4 0x1400452e0
// <lambda_6acc13bde7eb201c2ca4a9e163d44ffc>::operator()   extrainitactions.cpp:197
namespace f4m_1400452e0 {
struct I {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(void*);
};
struct Holder { void* ptr; };
extern void FUN_unused();

bool lambda_6acc13bd_op_call(Holder* a, I* b)
{
    void* x = **(void***)a;
    b->vf3(x);
    return true;
}
}   // namespace f4m_1400452e0

// @f4 0x140045320
// <lambda_b222343cd9b76c235926351ee8b83aaf>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140045320 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_b222343c_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140045320

// @f4 0x1400453a0
// <lambda_bb11393c216e809a9d41aaaa96fa24a9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1400453a0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_bb11393c_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400453a0

// @f4 0x140045430
// <lambda_d1e6bd9868c5614f657784f2c81fb85a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140045430 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d1e6bd98_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140045430

// @f4 0x140045480
// <lambda_d1e6bd9868c5614f657784f2c81fb85a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140045480 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d1e6bd98(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140045480

// @f4 0x140045500
// <lambda_17289d9e3de81e59d7efb1b4d562d68d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140045500 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_17289d9e_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140045500

// @f4 0x140045520
// <lambda_17289d9e3de81e59d7efb1b4d562d68d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140045520 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_17289d9e(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140045520

// @f4 0x1400455e0
// InitActionI::ForEach<<lambda_363e0d7d48d3762d3d24b1239ed6a38f> >   extrainitactions.h:77
namespace f4m_1400455e0 {
struct I {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual uint32_t f6();
    I* next;
};
struct H { void* keyholder; I** out; };

void InitActionI_ForEach_2(I* self, H* arg)
{
    while (self) {
        uint32_t v = self->f6();
        uint32_t key = *(uint32_t*)arg->keyholder;
        if (v == key)
            *arg->out = self;
        if (*arg->out != nullptr)
            break;
        self = self->next;
    }
}
}   // namespace f4m_1400455e0

// @f4 0x1400456d0
// InitActionI::ForEach<<lambda_6acc13bde7eb201c2ca4a9e163d44ffc> >   extrainitactions.h:77
namespace f4m_1400456d0 {
// Walks a singly linked chain of listeners starting at a_first and hands each one the payload a_event points to.

struct EventPayload
{
	void* data;  // 00
};

struct ChainedListener
{
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Notify(void* a_data);

	ChainedListener* next;  // 08
};

void InitActionI_ForEach_3(ChainedListener* a_first, EventPayload** a_event)
{
	for (ChainedListener* listener = a_first; listener; listener = listener->next)
		listener->Notify((*a_event)->data);
}
}   // namespace f4m_1400456d0

// @f4 0x140045720
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned i   bstscattertable.h:342
namespace f4m_140045720 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140045720

// @f4 0x140045790
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned int   bstscattertable.h:962
namespace f4m_140045790 {
struct MapEntry_140045790 {
    void* key;       
    void* value;     
    MapEntry_140045790* next;  
};

struct HashMapWithCallbacks_140045790 {
    uint8_t unk0000[0x198];  
    MapEntry_140045790* buckets;       
};

struct ExtendedMap_140045790 {
    uint32_t unk00;     
    uint32_t count;     
    uint32_t unk08;     
    uint32_t unk0c;     
    uint32_t unk10;     
    uint32_t unk14;     
    uint8_t unk18[0x180];  
    MapEntry_140045790* buckets;     
};

typedef void (*EntryCallback_140045790)(MapEntry_140045790* entry, void** value);

void BSTScatterTableBase_KillTable(ExtendedMap_140045790* map, EntryCallback_140045790 callback, bool freeBuckets)
{
    MapEntry_140045790* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_140045790

// @f4 0x140045a90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned int   bstscattertable.h:1024
namespace f4m_140045a90 {
struct Entry_140045a90
{
    uint64_t key;                     // 0x00
    char value[0x8];                  // 0x08
    Entry_140045a90* next;            // 0x10: null when the slot is empty
};

struct Table_140045a90
{
    uint32_t pad000;
    uint32_t capacity;                // 0x04
    uint32_t free;                    // 0x08
    uint32_t grow;                    // 0x0C
    char pad010[0x198 - 0x10];
    Entry_140045a90* entries;         // 0x198
};

void BSTScatterTableKernel_NoOpFunctor(Entry_140045a90* entry, void* value);

// Destroys every used entry and resets the table to empty.
void BSTScatterTableBase_dtor(Table_140045a90* table)
{
    Entry_140045a90* entry = table->entries;
    if (entry)
    {
        uint32_t count = table->capacity;
        while (count--)
        {
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor(entry, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        table->capacity = 0;
        table->free = 0;
        table->entries = 0;
    }
    else
    {
        table->capacity = 0;
        table->free = 0;
    }
    table->grow = 0;
}
}   // namespace f4m_140045a90

// @f4 0x140045b90
// std::unique_ptr<InitActionI,std::default_delete<InitActionI> >::operator=   memory:1381
namespace f4m_140045b90 {
struct I { virtual void vf0(uint32_t); };
struct S { I* ptr; };

S* std_unique_ptr_op_assign(S* self, S* other)
{
    if (self != other) {
        I* p = other->ptr;
        other->ptr = nullptr;
        I* q = self->ptr;
        if (p != q) {
            if (q)
                q->vf0(1);
            self->ptr = p;
        }
    }
    return self;
}
}   // namespace f4m_140045b90

// @f4 0x140045be0
// std::unique_ptr<InitActionI,std::default_delete<InitActionI> >::operator=   memory:1310
namespace f4m_140045be0 {
struct I { virtual void vf0(uint32_t); };
struct S { I* obj; };

S* std_unique_ptr_op_assign_2(S* self)
{
    if (self->obj) {
        self->obj->vf0(1);
        self->obj = nullptr;
    }
    return self;
}
}   // namespace f4m_140045be0

// @f4 0x140045c60
// BSTScatterTableEntry<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140045c60 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, IBSTCreator<InitActionI>*>: one slot of the hash table.
struct UintIBSTCreatorInitActionIEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorInitActionIEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorInitActionIEntry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintIBSTCreatorInitActionIEntry* UintIBSTCreatorInitActionIEntry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140045c60

// @f4 0x140045cb0
// ExtraInitActions::`scalar deleting destructor'
namespace f4m_140045cb0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

inline void ReleaseMemory(void* object)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}

class BSExtraData
{
public:
    virtual ~BSExtraData() throw() {}
    BSExtraData* next;
    uint8_t type;
    uint32_t flags;
};

struct InitActionList
{
    virtual ~InitActionList() throw();
};

struct OwnedInitActions
{
    InitActionList* actions;

    void Reset()
    {
        if (actions)
        {
            delete actions;
            actions = 0;
        }
    }

    __forceinline ~OwnedInitActions() throw()
    {
        delete actions;
    }
};

class ExtraInitActions : public BSExtraData
{
public:
    __forceinline virtual ~ExtraInitActions() throw()
    {
        initialActions.Reset();
    }

    ExtraInitActions* ExtraInitActions_scalar_deleting_destructor(uint32_t flags);

private:
    OwnedInitActions initialActions;
};

ExtraInitActions* ExtraInitActions::ExtraInitActions_scalar_deleting_destructor(uint32_t flags)
{
    this->ExtraInitActions::~ExtraInitActions();
    if (flags & 1)
    {
        ReleaseMemory(this);
    }
    return this;
}
}   // namespace f4m_140045cb0

// @f4 0x140045d70
// BSTCreateFactoryManager<unsigned int,InitActionI,16>::Create   bstcreatefactory.h:79
namespace f4m_140045d70 {
class BSFixedString;
class FactoryManager_140045d70;

class FactoryCreator_140045d70
{
public:
    virtual ~FactoryCreator_140045d70();
    virtual void* Create();
};

FactoryManager_140045d70* BSTSingletonImplicit_QInstance();
FactoryCreator_140045d70* BSTFactoryManager_GetFactory(FactoryManager_140045d70* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_140045d70(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_140045d70* creator = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_140045d70

// @f4 0x140045de0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned i   bstscattertable.h:301
namespace f4m_140045de0 {
// One entry of the hash map: key, value, chain link.
struct Entry140045de0 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry140045de0* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable140045de0 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry140045de0* sentinel;   // 10 (end of chain)

    Entry140045de0* BSTScatterTableKernel_GetAt_2(Entry140045de0* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry140045de0* ScatterTable140045de0::BSTScatterTableKernel_GetAt_2(Entry140045de0* entries, uint32_t hash, const uint32_t& key)
{
    Entry140045de0* result = NULL;
    if (entries != NULL)
    {
        Entry140045de0* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140045de0

// @f4 0x140045e40
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned int   bstscattertable.h:1133
namespace f4m_140045e40 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_140045e40 { uint32_t key; void* value; Entry_140045e40* next; };

struct Table_140045e40 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140045e40* sentinel;
    uint8_t pad18[0x180];
    Entry_140045e40* entries;

    __forceinline Entry_140045e40* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_140045e40* result = 0;
        if (entries) {
            Entry_140045e40* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table get: copies the mapped value out when the key is present)
bool ScatterTableGet_140045e40(Table_140045e40* table, const uint32_t& key, void*& value)
{
    Entry_140045e40* entry = table->find(key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_140045e40

// @f4 0x140045f40
// BSTFactoryManager<unsigned int,IBSTCreator<InitActionI>,16,BSTSingletonImplicit>::GetFactory   bstfactory.h:124
namespace f4m_140045f40 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_140045f40 { uint32_t key; void* value; Entry_140045f40* next; };

struct Table_140045f40 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140045f40* sentinel;
    uint8_t pad18[0x180];
    Entry_140045f40* entries;

    __forceinline Entry_140045f40* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_140045f40* result = 0;
        if (entries) {
            Entry_140045f40* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140045f40 {
    uint8_t pad0[0x8];
    Table_140045f40 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140045f40(Owner_140045f40* table, const uint32_t& key)
{
    void* value = 0;
    Entry_140045f40* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140045f40

// @f4 0x140046000
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<InitActionI> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned i   bstscattertable.h:148
namespace f4m_140046000 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140046000

// @f4 0x140046010
// ExtraInitActions::QEmpty   extrainitactions.h:129
namespace f4m_140046010 {
class NiRefObject {
public:
    bool ExtraInitActions_QEmpty();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::ExtraInitActions_QEmpty()
{
    return reference == 0;
}
}   // namespace f4m_140046010

// @f4 0x140046020
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<InitActionI>,16,BSTSingletonImplicit> >::QInstance   bstsingleton.h:412
namespace f4m_140046020 {
// src: PC_PDB_2019 0x140046020
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<InitActionI>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class InitActionI;
// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_1436cdea4;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_1436cdea4), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<InitActionI>, 16, BSTSingletonImplicit> InitActionFactory;

extern unsigned int DAT_1458ceea8;
extern uint32_t DAT_1458cf058;
extern InitActionFactory DAT_1458ceeb0;
void QInstance_10_destroy_instance();

template <>
InitActionFactory& BSTSingletonImplicit<InitActionFactory>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_1458ceea8;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_1458ceea8, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_1458ceea8;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_1458cf058 & 1))
    {
        DAT_1458cf058 |= 1;
        new (&DAT_1458ceeb0) InitActionFactory;
        atexit(QInstance_10_destroy_instance);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_1458ceea8 = 2;
    }
    return DAT_1458ceeb0;
}
}   // namespace f4m_140046020

// @f4 0x140046150
// ExtraDataList::RemoveExtra   extradatalist.h:858
namespace f4m_140046150 {
// src: PC_PDB_2019 0x140046150
struct BSReadWriteLock
{
    void LockForWrite() throw();
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140046150
{
    explicit BSAutoWriteLock_140046150(BSReadWriteLock* l) throw() : lock(l) { lock->LockForWrite(); }
    ~BSAutoWriteLock_140046150() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class BSExtraData;

struct BaseExtraList
{
    void RemoveExtra(BSExtraData* extra, bool deleteIt) throw();

    char data[0x18];
};

class ExtraDataList
{
public:
    void RemoveExtra(BSExtraData* extra, bool deleteIt);

    char pad00[8];
    BaseExtraList extraData;        // 0x08
    BSReadWriteLock extraLock;      // 0x20
};

void ExtraDataList::RemoveExtra(BSExtraData* extra, bool deleteIt)
{
    BSAutoWriteLock_140046150 guard(&extraLock);
    extraData.RemoveExtra(extra, deleteIt);
}
}   // namespace f4m_140046150

// @f4 0x140046280
// std::unique_ptr<InitActionI,std::default_delete<InitActionI> >::reset   memory:1432
namespace f4m_140046280 {
struct VirtualObject
{
    virtual void unknown000(int value);
};

void std_unique_ptr_reset(VirtualObject** target, VirtualObject* object)
{
    VirtualObject* previous = *target;
    if (object != previous)
    {
        if (previous != NULL)
            previous->unknown000(1);
        *target = object;
    }
}
}   // namespace f4m_140046280

// @f4 0x1429a2750
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429a2760 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429a2760

// @f4 0x1429a2760
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429a2770 {
void destroy_MaxKeyValue_2();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_2()
{
    return atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429a2770

// @f4 0x1429a2770
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429a2780 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429a2780

// @f4 0x142b52730
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b52740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b52740

// @f4 0x142b52740
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b52750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b52750

// @f4 0x142b52750
// `BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<InitActionI>,16,BSTSingletonImplicit> >::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142b52760 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceeb8;
void BSTScatterTableBase_dtor(void *object);

void QInstance_10_destroy_instance() { BSTScatterTableBase_dtor(&DAT_1458ceeb8); }
}   // namespace f4m_142b52760
