#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <string.h>

// @f4 0x140291540
// TESRegionGrassObjectList::TESRegionGrassObjectList   tesregiongrassobjectlist.cpp:23
namespace f4m_140291550 {
struct SimpleListHead { SimpleListHead() : head(0), tail(0) {} void* head; void* tail; };
class TESRegionGrassObjectList : public SimpleListHead { public: TESRegionGrassObjectList(bool owns); virtual ~TESRegionGrassObjectList(); bool ownsObjects; uint32_t count; };
TESRegionGrassObjectList::TESRegionGrassObjectList(bool owns) : ownsObjects(owns), count(0) {}
}   // namespace f4m_140291550

// @f4 0x140291570
// TESRegionGrassObjectList::~TESRegionGrassObjectList   tesregiongrassobjectlist.cpp:31
namespace f4m_140291580 {
// Fallout4.exe 1.10.163 x64: TESRegionGrassObjectList::~TESRegionGrassObjectList (src: PDB 1.10.155)
// Located at 0x140291580, 38 bytes.
extern const unsigned char DAT_142c6a418[];

extern void TESRegionGrassObjectList_Clear(void* this_);
extern void BSSimpleList_dtor(void* this_);

void TESRegionGrassObjectList_dtor(void* this_) {
    // this->__vftable = (TESRegionGrassObjectList_vtbl *)&TESRegionGrassObjectList::`vftable';
    *(void**)this_ = (void*)DAT_142c6a418;
    // TESRegionGrassObjectList::Clear(this);
    TESRegionGrassObjectList_Clear(this_);
    // BSSimpleList<TESRegionGrassObject *>::~BSSimpleList(&this->BSSimpleList<TESRegionGrassObject *>);
    // tail call: jumps directly to the base destructor
    BSSimpleList_dtor((char*)this_ + 8);
}
}   // namespace f4m_140291580

// @f4 0x1402915a0
// TESRegionGrassObjectList::Add   tesregiongrassobjectlist.cpp:43
namespace f4m_1402915b0 {
void TESRegionGrassObjectList_AddTailSimple();

uint8_t TESRegionGrassObjectList_Add(int64_t argument1,int64_t argument2)



{

  int64_t *destination1;

  

  if (argument2 != 0) {

    destination1 = (int64_t *)(argument1 + 8);

    while( true ) {

      if (destination1 == (int64_t *)0x0) {

        TESRegionGrassObjectList_AddTailSimple();

        return static_cast<uint8_t>(1);

      }

      if (*destination1 == argument2) break;

      destination1 = (int64_t *)destination1[1];

    }

  }

  return static_cast<uint8_t>(0);

}
}   // namespace f4m_1402915b0

// @f4 0x1402915e0
// TESRegionGrassObjectList::AddTailSimple   tesregiongrassobjectlist.cpp:59
namespace f4m_1402915f0 {
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct Node {void* object;Node* next;Node(void* value):object(value),next(0){}};
struct List {void* field0;Node head;int field18;unsigned int count;void TESRegionGrassObjectList_AddTailSimple(void*);};
void List::TESRegionGrassObjectList_AddTailSimple(void* value){if(value){Node* tail=&head;while(tail->next)tail=tail->next;if(tail->object){if(DAT_1438cce00!=2)MemoryManager_UpdateInitState(&DAT_1438cc980,&DAT_1438cce00);void* storage=DAT_1438cc980.Allocate(sizeof(Node),0,false);Node* node=storage?new(storage)Node(value):0;tail->next=node;}else tail->object=value;}++count;}
}   // namespace f4m_1402915f0

// @f4 0x1402916b0
// TESRegionGrassObjectList::RemoveTOL   tesregiongrassobjectlist.cpp:70
namespace f4m_1402916c0 {
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager {
public:
  static MemoryManager &GetSingleton() {
    if (DAT_1438cce00 != 2)
      UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager *>(DAT_1438cc980);
  }
  void Deallocate(void *mem, bool alignmentRequired) throw();

protected:
  static void UpdateInitState(char *storage, unsigned *state) throw();
};

class TESForm {
public:
  virtual ~TESForm();
  char formFields[0xc];
  unsigned formID;
};

class TESRegionGrassObject {
public:
  virtual ~TESRegionGrassObject();
  virtual void Unk01();
  virtual TESForm *GetObject() const;
  virtual TESForm *GetParent() const;
};

template <> class BSSimpleList<TESRegionGrassObject *> {
public:
  TESRegionGrassObject *m_item;
  BSSimpleList<TESRegionGrassObject *> *m_pkNext;
  ~BSSimpleList() throw() { RemoveAll(0, 0); }
  static void operator delete(void *mem) {
    MemoryManager::GetSingleton().Deallocate(mem, false);
  }
  void RemoveAll(void (*apDeallocateFn)(BSSimpleList<TESRegionGrassObject *> *, void *),
                 void *apArg) throw();
  __forceinline void Remove(TESRegionGrassObject *const &item) {
    if (!m_pkNext && !m_item)
      return;
    BSSimpleList *node = this;
    BSSimpleList *prev = this;
    for (; node; node = node->m_pkNext) {
      if (node->m_item == item) {
        if (node == this) {
          if (m_pkNext) {
            BSSimpleList *next = m_pkNext;
            m_pkNext = next->m_pkNext;
            m_item = next->m_item;
            next->m_pkNext = 0;
            delete next;
          } else
            m_item = 0;
        } else {
          prev->m_pkNext = node->m_pkNext;
          node->m_pkNext = 0;
          delete node;
        }
        return;
      }
      prev = node;
    }
  }
};

class TESRegionGrassObjectList : public BSSimpleList<TESRegionGrassObject *> {
public:
  virtual ~TESRegionGrassObjectList();
  bool bOwnsTESRegionGrassObjectMemory;
  unsigned iCount;
  TESRegionGrassObject *Find(unsigned aiFind, int aiParentFind) throw();
  bool RemoveTOL(TESRegionGrassObject *apObject);
};

// src: PC_PDB_2019 0x1402916c0
bool TESRegionGrassObjectList::RemoveTOL(TESRegionGrassObject *apObject) {
  if (!apObject)
    return false;
  if (apObject->GetObject()) {
    TESRegionGrassObject *pFound =
        Find(apObject->GetObject()->formID,
             apObject->GetParent() ? apObject->GetParent()->formID : -1);
    if (pFound) {
      Remove(pFound);
      --iCount;
      if (bOwnsTESRegionGrassObjectMemory)
        delete pFound;
      return true;
    }
  }
  return false;
}
}   // namespace f4m_1402916c0

// @f4 0x140291860
// TESRegionGrassObjectList::RemoveTOL   tesregiongrassobjectlist.cpp:96
namespace f4m_140291870 {
extern "C" void* TESRegionGrassObjectList_Find(void* param);
extern "C" void TESRegionGrassObjectList_RemoveTOL(void* param, void* param2);

void TESRegionGrassObjectList_RemoveTOL_2(void* param)
{
    void* result = TESRegionGrassObjectList_Find(param);
    TESRegionGrassObjectList_RemoveTOL(param, result);
}
}   // namespace f4m_140291870

// @f4 0x140291890
// TESRegionGrassObjectList::Clear   tesregiongrassobjectlist.cpp:103
namespace f4m_1402918a0 {
// TESRegionGrassObjectList_Clear: empties a queue: pops each item in turn (the next node's item becomes the front, the node is handed
// to BSSimpleList_RemoveAll and given back to the heap) and deletes the popped item when the queue owns its items; the count
// is 0 afterwards. The queue, its nodes and items are private stand-ins in own words; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager DAT_1438cc980;   // the main heap
extern int32_t DAT_1438cce00;         // its initialization state
void MemoryManager_UpdateInitState(MemoryManager* heap, int32_t* state);   // initializes the heap

inline void FreeMemory(void* pointer)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(pointer, false);
}

struct QueueItem
{
    virtual ~QueueItem();
};

struct QueueNode
{
    void BSSimpleList_RemoveAll(void* first, void* second);

    QueueItem* item;
    QueueNode* next;
};

struct ItemQueue
{
    void TESRegionGrassObjectList_Clear();

    // Moves the next node's item to the front and lets go of the node.
    void PopFront()
    {
        QueueNode* node = nodes;
        if (node)
        {
            nodes = node->next;
            front = node->item;
            node->next = 0;
            node->BSSimpleList_RemoveAll(0, 0);
            FreeMemory(node);
        }
        else
        {
            front = 0;
        }
    }

    uint8_t unknown00[0x8];
    QueueItem* front;
    QueueNode* nodes;
    bool ownsItems;
    uint8_t unknown19[0x3];
    uint32_t count;
};

void ItemQueue::TESRegionGrassObjectList_Clear()
{
    QueueItem* item = front;
    while (item)
    {
        PopFront();
        if (ownsItems)
            delete item;
        item = front;
    }
    count = 0;
}
}   // namespace f4m_1402918a0

// @f4 0x140291980
// TESRegionGrassObjectList::Find   tesregiongrassobjectlist.cpp:132
namespace f4m_140291990 {
// Reference: saved FNV tesregiongrassobjectlist.cpp required/optional ID lookup. Target node/object class identities unknown; x64 layouts inferred from saved assembly.
struct Identified {void* field0;void* field8;unsigned field10;int id;};
struct Object {virtual void slot0();virtual void slot1();virtual Identified* First();virtual Identified* Second();};
struct Node {Object* object;Node* next;Object*& Get(){return object;}Node* Next(){return next;}};
struct List {void* field0;Node head;Object* TESRegionGrassObjectList_Find(int,int);};
Object* List::TESRegionGrassObjectList_Find(int required,int optional){Node* it=(char*)this!=0?&head:0;Object* result=0;while(it!=0 && it->Get()!=0){Object* object=it->Get();if(object->First()->id==required && ((optional>=0 && object->Second()!=0 && object->Second()->id==optional)||(optional<0 && object->Second()==0))){result=object;break;}it=it->Next();}return result;}
}   // namespace f4m_140291990

// @f4 0x140291a30
// TESRegionGrassObjectList::Copy   tesregiongrassobjectlist.cpp:161
namespace f4m_140291a40 {
// src: PC_PDB_2019 class and Copy. Four virtual methods precede Copy after the destructor.
class TESRegionGrassObject {
public:
    virtual ~TESRegionGrassObject();
    virtual void UnidentifiedVirtual1();
    virtual void UnidentifiedVirtual2();
    virtual void UnidentifiedVirtual3();
    virtual void UnidentifiedVirtual4();
    virtual TESRegionGrassObject* Copy(TESRegionGrassObject* apCopyInto) const;
};

// src: Reasoned name for the list's node type.
typedef BSSimpleList<TESRegionGrassObject*> GrassObjectNode;

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

// src: PC_PDB_2019 allocation declarations.
class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);

public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

// src: PC_PDB_2019 class layout and members.
class TESRegionGrassObjectList : public GrassObjectNode {
public:
    explicit TESRegionGrassObjectList(bool ownsObjectMemory)
        : GrassObjectNode([]() -> GrassObjectNode {
              GrassObjectNode head = {nullptr, nullptr};
              return head;
          }()),
          iCount(0)
    {
        bOwnsTESRegionGrassObjectMemory = ownsObjectMemory;
    }

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory);

    virtual ~TESRegionGrassObjectList();
    void AddTailSimple(TESRegionGrassObject* grassObject);
    TESRegionGrassObjectList* Copy(TESRegionGrassObjectList* apCopyInto);

private:
    // src: Reasoned name for locating the node that holds an object.
    const GrassObjectNode* FindNode(TESRegionGrassObject* grassObject) const
    {
        const GrassObjectNode* node = this;
        while (node && node->m_item != grassObject) {
            node = node->m_pkNext;
        }
        return node;
    }

    bool bOwnsTESRegionGrassObjectMemory;
    unsigned int iCount;
};

// src: PC_PDB_2019 0x140291a40
TESRegionGrassObjectList* TESRegionGrassObjectList::Copy(TESRegionGrassObjectList* apCopyInto)
{
    GrassObjectNode* node = this;
    TESRegionGrassObjectList* destination =
        apCopyInto ? apCopyInto : new TESRegionGrassObjectList(bOwnsTESRegionGrassObjectMemory);

    for (; node; node = node->m_pkNext) {
        TESRegionGrassObject* const& grassObject = node->m_item;
        if (!grassObject) {
            break;
        }

        if (destination->bOwnsTESRegionGrassObjectMemory) {
            TESRegionGrassObject* copy = grassObject->Copy(nullptr);
            if (copy && !destination->FindNode(copy)) {
                destination->AddTailSimple(copy);
            } else {
                delete copy;
            }
        } else if (!destination->FindNode(grassObject)) {
            destination->AddTailSimple(grassObject);
        }
    }
    return destination;
}
}   // namespace f4m_140291a40

// @f4 0x140291b60
// TESRegionGrassObjectList::MergeLists   tesregiongrassobjectlist.cpp:189
namespace f4m_140291b70 {
struct Sample;
struct SampleData;

struct SampleProvider
{
    virtual void Destroy(uint32_t flags);
    virtual void Reset();
    virtual SampleData* GetData();
    virtual bool IsReady() const;
    virtual uint32_t GetSampleCount() const;
    virtual Sample* GetSample(uint32_t index);
};

template <class T>
struct ListNode
{
    T* value;
    ListNode* next;
};

struct SampleSources
{
    uint64_t listState;
    ListNode<SampleProvider> providers;
};

struct SampleSet
{
    uint64_t listState;
    ListNode<Sample> samples;

    void TESRegionGrassObjectList_MergeLists(float lower, SampleSources* source, float upper);
};

void TESRegionGrassObjectList_AddTailSimple(SampleSet* set, Sample* sample);

template <class T>
bool Contains(const ListNode<T>* node, T* value)
{
    while (node)
    {
        if (node->value == value)
            return true;
        node = node->next;
    }
    return false;
}

void SampleSet::TESRegionGrassObjectList_MergeLists(float lower, SampleSources* source, float upper)
{
    if (lower > 1.0f)
        lower *= 0.01f;
    if (upper > 1.0f)
        upper *= 0.01f;

    if (!source || !(lower >= 0.0f) || lower > 1.0f || !(upper >= 0.0f) || upper > 1.0f)
        return;

    ListNode<SampleProvider>* node = &source->providers;
    while (node)
    {
        SampleProvider* provider = node->value;
        if (!provider)
            break;
        if (provider->GetData())
        {
            Sample* sample = node->value->GetSample(0);
            if (sample && !Contains(&samples, sample))
                TESRegionGrassObjectList_AddTailSimple(this, sample);
        }
        node = node->next;
    }
}
}   // namespace f4m_140291b70

// @f4 0x140291c40
// BSSimpleList<TESRegionGrassObject *>::~BSSimpleList<TESRegionGrassObject *>   bssimplelist.inl:40
namespace f4m_140291c50 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_dtor(node);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_140291c50

// @f4 0x140291ce0
// BSSimpleList<TESRegionGrassObject *>::`scalar deleting destructor'
namespace f4m_140291cf0 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140291cf0 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls140291cf0* BSSimpleList_scalar_deleting_destructor(int flags);
};

Cls140291cf0* Cls140291cf0::BSSimpleList_scalar_deleting_destructor(int flags)
{
    BSSimpleList_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140291cf0

// @f4 0x140291d40
// TESRegionGrassObjectList::`scalar deleting destructor'
namespace f4m_140291d50 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
};
extern void* DAT_142c6a418[];
void TESRegionGrassObjectList_Clear(Object* apThis);
void BSSimpleList_dtor(void* apThis);

Object* TESRegionGrassObjectList_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142c6a418;
	TESRegionGrassObjectList_Clear(apThis);
	BSSimpleList_dtor(&apThis->k8);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140291d50

// @f4 0x140291db0
// BSSimpleList<TESRegionGrassObject *>::AddTail   bssimplelist.inl:237
namespace f4m_140291dc0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode140291dc0 {
    explicit ListNode140291dc0(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode140291dc0* next;  // 08

    void BSSimpleList_AddTail(void* const& value, ListNode140291dc0* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode140291dc0::BSSimpleList_AddTail(void* const& value, ListNode140291dc0* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode140291dc0* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(DAT_1438cc980, sizeof(ListNode140291dc0), 0, false);
        node->next = memory ? new (memory) ListNode140291dc0(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_140291dc0

// @f4 0x140291ee0
// BSSimpleList<TESRegionGrassObject *>::Remove   bssimplelist.inl:125
namespace f4m_140291ef0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_Remove(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                BSSimpleList_RemoveAll(second, 0);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            BSSimpleList_RemoveAll(node, 0);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_140291ef0

// @f4 0x140292010
// BSSimpleList<TESRegionGrassObject *>::RemoveAll   bssimplelist.inl:19
namespace f4m_140292020 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSSimpleList_RemoveAll(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace f4m_140292020

// @f4 0x1402920e0
// BSSimpleList<TESRegionGrassObject *>::RemoveHead   bssimplelist.inl:190
namespace f4m_1402920f0 {
struct Node { void* f0; Node* f8; };
struct List { void* f0; Node* f8; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSSimpleList_RemoveAll(Node* node, int a2, int a3);
// Unlinks the head node, invoking the callback or else destroying and caching it.
void BSSimpleList_RemoveHead(List* list, void (*cb)(Node*, void*), void* arg3)
{
    Node* node = list->f8;
    if (node) {
        list->f8 = node->f8;
        list->f0 = node->f0;
        node->f8 = 0;
        if (cb) {
            cb(node, arg3);
            return;
        }
        BSSimpleList_RemoveAll(node, 0, 0);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
    } else {
        list->f0 = 0;
    }
}
}   // namespace f4m_1402920f0
