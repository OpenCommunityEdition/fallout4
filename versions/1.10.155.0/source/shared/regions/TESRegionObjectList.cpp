#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x140295a60
// TESRegionObjectList::TESRegionObjectList   tesregionobjectlist.cpp:21
namespace f4m_140295a70 {
struct SimpleListHead { SimpleListHead() : head(0), tail(0) {} void* head; void* tail; };
class TESRegionObjectList : public SimpleListHead { public: TESRegionObjectList(bool owns); virtual ~TESRegionObjectList(); bool ownsObjects; uint32_t count; };
TESRegionObjectList::TESRegionObjectList(bool owns) : ownsObjects(owns), count(0) {}
}   // namespace f4m_140295a70

// @f4 0x140295a90
// TESRegionObjectList::~TESRegionObjectList   tesregionobjectlist.cpp:29
namespace f4m_140295aa0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8_Object k8;
};

extern void* DAT_142c6a548[];
void TESRegionObjectList_Clear();
void BSSimpleList_dtor(void*);

void TESRegionObjectList_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c6a548;
	TESRegionObjectList_Clear();
	BSSimpleList_dtor(&apThis->k8);
}
}   // namespace f4m_140295aa0

// @f4 0x140295ac0
// TESRegionObjectList::Add   tesregionobjectlist.cpp:41
namespace f4m_140295ad0 {
// Appends an item to a singly linked list whose first node is embedded in the owner; the first item fills the
// embedded node, later ones get a 16-byte node from the engine heap. Counts the items added.
// src: reasoned name unknown; kept as the placeholder.

extern uint8_t DAT_1438cc980[];   // the engine heap
extern int32_t DAT_1438cce00;     // its initialisation state (2 = ready)

void MemoryManager_UpdateInitState(void* heap, int32_t* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

struct ListNode140295ad0 {
    ListNode140295ad0(void* item) : item(item), next(0) {}

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void*) {}

    void* item;
    ListNode140295ad0* next;
};

struct ListOwner140295ad0 {
    void* unk00;
    ListNode140295ad0 head;
    uint32_t unk18;
    uint32_t count;
};

bool TESRegionObjectList_Add(ListOwner140295ad0* owner, void* item)
{
    if (!item)
        return false;

    ListNode140295ad0* last = &owner->head;
    while (last->next)
        last = last->next;

    if (last->item)
        last->next = new ListNode140295ad0(item);
    else
        last->item = item;
    ++owner->count;
    return true;
}
}   // namespace f4m_140295ad0

// @f4 0x140295b80
// TESRegionObjectList::RemoveTOL   tesregionobjectlist.cpp:58
namespace f4m_140295b90 {
// An object the list may own; its first virtual function destroys it.
struct ListItem {
    virtual void Destroy(uint32_t flags);
};

// A node of a singly linked list whose first node is stored in place.
struct ItemList {
    void BSSimpleList_Remove(ListItem* const& item, void* unknown1, void* unknown2);

    ListItem* item;
    ItemList* next;
};

struct ItemOwner {
    bool TESRegionObjectList_RemoveTOL(ListItem* item);

    void* unk00;
    ItemList items;
    bool ownsItems;
    uint32_t count;
};

// Removes the item from the list, destroying it when the list owns its items. Returns whether it was found.
bool ItemOwner::TESRegionObjectList_RemoveTOL(ListItem* item)
{
    if (item) {
        ListItem* target = item;
        for (ItemList* node = &items; node; node = node->next) {
            if (node->item == target) {
                items.BSSimpleList_Remove(item, 0, 0);
                --count;
                if (ownsItems) {
                    target->Destroy(1);
                }
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140295b90

// @f4 0x140295c00
// TESRegionObjectList::Clear   tesregionobjectlist.cpp:74
namespace f4m_140295c10 {
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

struct TESRegionObject
{
    virtual ~TESRegionObject() {}
};

struct BSSimpleList_TESRegionObject
{
    TESRegionObject* m_item;                  // src: PDB 1.10.155
    BSSimpleList_TESRegionObject* m_pkNext;   // src: PDB 1.10.155
};

struct TESRegionObjectList
{
    void* vftable;                                       // +0
    TESRegionObject* m_item;                             // +8   // src: PDB 1.10.155
    BSSimpleList_TESRegionObject* m_pkNext;             // +0x10 // src: PDB 1.10.155
    bool bOwnsTESRegionObjectMemory;                     // +0x18 // src: PDB 1.10.155
    unsigned int iCount;                                 // +0x1c // src: PDB 1.10.155
};

extern void BSSimpleList_RemoveAll(BSSimpleList_TESRegionObject* a, void* b, void* c);
extern void MemoryManager_Deallocate(unsigned char* a, void* b, bool c);
extern void MemoryManager_UpdateInitState(unsigned char* a, unsigned int* b);

// TESRegionObjectList::Clear  // src: PDB 1.10.155
void TESRegionObjectList_Clear(TESRegionObjectList* self)
{
    TESRegionObject* item = self->m_item;
    if (item != nullptr)
    {
        do
        {
            BSSimpleList_TESRegionObject* next = self->m_pkNext;
            if (next != nullptr)
            {
                self->m_pkNext = next->m_pkNext;
                self->m_item = next->m_item;
                next->m_pkNext = nullptr;
                BSSimpleList_RemoveAll(next, nullptr, nullptr);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(DAT_1438cc980, next, false);
            }
            else
            {
                self->m_item = nullptr;
            }
            if (self->bOwnsTESRegionObjectMemory && item != nullptr)
                delete item;
            item = self->m_item;
        } while (item != nullptr);
        self->iCount = 0;
    }
    else
    {
        self->iCount = 0;
    }
}
}   // namespace f4m_140295c10

// @f4 0x140295e20
// TESRegionObjectList::IsInListTOL   tesregionobjectlist.cpp:190
namespace f4m_140295e30 {
class TESLandTexture : public TESForm
{
};

struct Entry;
struct EntryGroup;

struct EntryNode
{
    Entry* item;
    EntryNode* next;

    bool Contains(const Entry* entry) const
    {
        for (const EntryNode* node = this; node; node = node->next)
        {
            if (node->item == entry)
                return true;
        }
        return false;
    }
};

struct Entry
{
    virtual ~Entry();
    virtual void Unk01();
    virtual void* Unk02();

    TESForm* form;      // 08
    uint64_t unk10;     // 10
    uint64_t unk18;     // 18
    uint64_t unk20;     // 20
    uint64_t unk28;     // 28
    uint64_t unk30;     // 30
    uint64_t unk38;     // 38
    EntryGroup* group;  // 40
};

struct EntryGroupBase
{
    virtual ~EntryGroupBase();
};

struct EntryGroup : public EntryGroupBase, public EntryNode
{
    bool TESRegionObjectList_IsInListTOL(Entry* item, bool includeAll, bool includeLandTextures);
};

// Searches the group and, when asked, the groups of its entries for the given entry.
bool EntryGroup::TESRegionObjectList_IsInListTOL(Entry* item, bool includeAll, bool includeLandTextures)
{
    if (!item)
        return false;
    if (Contains(item))
        return true;
    if (includeAll || includeLandTextures)
    {
        for (const EntryNode* node = this; node && node->item; node = node->next)
        {
            bool search = includeAll;
            if (!search && includeLandTextures && node->item->Unk02() && node->item->form)
                search = dynamic_cast<TESLandTexture*>(node->item->form) != NULL;
            if (search)
            {
                EntryGroup* group = node->item->group;
                if (group->TESRegionObjectList_IsInListTOL(item, includeAll, includeLandTextures))
                    return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140295e30

// @f4 0x140295f20
// TESRegionObjectList::FindByFormID   tesregionobjectlist.cpp:225
namespace f4m_140295f30 {
struct List_140295f30;

struct Form_140295f30 {
    uint8_t unk00[0x14];          
    uint32_t formId;              
};

struct Item_140295f30 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual Form_140295f30* unk10() = 0;

    uint8_t unk08Bytes[0x38];     
    List_140295f30* unk40;        
};

struct Object_140295f30 {
    Item_140295f30* item;         
    Object_140295f30* next;        
};

struct List_140295f30 {
    void* unk00;                  
    Object_140295f30 head;         
};

static inline Object_140295f30* HeadFor_140295f30(List_140295f30* list)
{
    if (list == 0)
        return 0;
    return &list->head;
}

void* TESRegionObjectList_FindByFormID(List_140295f30* list, uint32_t id)
{
    if (id == 0)
        return 0;

    for (Object_140295f30* entry = HeadFor_140295f30(list); entry != 0; entry = entry->next)
    {
        if (entry->item == 0)
            break;

        if (entry->item->unk10() != 0)
        {
            Form_140295f30* form = entry->item->unk10();
            if (form->formId == id)
                return entry->item;
        }

        List_140295f30* context = entry->item->unk40;
        void* result = TESRegionObjectList_FindByFormID(context, id);
        if (result != 0)
            return result;
    }

    return 0;
}
}   // namespace f4m_140295f30

// @f4 0x140295fb0
// TESRegionObjectList::Copy   tesregionobjectlist.cpp:252
namespace f4m_140295fc0 {
// addr: 0x140295fc0
// src: PC_PDB_2019 0x140295fc0
// src: public symbol name, PC_PDB_2019 0x140295fc0

// TESRegionObject
class TESRegionObject_140295fc0
{
public:
    virtual ~TESRegionObject_140295fc0();

    // Copy
    TESRegionObject_140295fc0* TESRegionObject_Copy(bool abCopyChildren, TESRegionObject_140295fc0* apParent) const;
};

// BSSimpleList<TESRegionObject*>
struct BSSimpleList_140295fc0
{
    TESRegionObject_140295fc0* m_item;
    BSSimpleList_140295fc0* m_pkNext;

    BSSimpleList_140295fc0()
    {
        m_item = 0;
        m_pkNext = 0;
    }
};

extern "C"
{
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    void* MemoryManager_Allocate(char* cbuffer, unsigned long long size, unsigned int align, bool unk);
    extern uint32_t DAT_1438cce00;
    extern char DAT_1438cc980[];
}

inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
}

// TESRegionObjectList
class TESRegionObjectList : public BSSimpleList_140295fc0
{
public:
    TESRegionObjectList(bool abOwns)
        : bOwnsTESRegionObjectMemory(abOwns)
        , iCount(0)
    {
    }

    virtual ~TESRegionObjectList();

    // Copy
    TESRegionObjectList* TESRegionObjectList_Copy(TESRegionObjectList* apCopyInto);
    // Add
    bool TESRegionObjectList_Add(TESRegionObject_140295fc0* apObject);

    bool bOwnsTESRegionObjectMemory;  // 0x18
    unsigned int iCount;              // 0x1C
};

TESRegionObjectList* TESRegionObjectList::TESRegionObjectList_Copy(TESRegionObjectList* apCopyInto)
{
    BSSimpleList_140295fc0* pNode = this ? static_cast<BSSimpleList_140295fc0*>(this) : 0;
    TESRegionObjectList* pList = apCopyInto;
    if (!pList)
        pList = new TESRegionObjectList(bOwnsTESRegionObjectMemory);
    for (; pNode && pNode->m_item; pNode = pNode->m_pkNext)
    {
        TESRegionObject_140295fc0* pObject = pNode->m_item;
        if (pList->bOwnsTESRegionObjectMemory)
        {
            TESRegionObject_140295fc0* pCopy = pObject->TESRegionObject_Copy(true, 0);
            if (!pList->TESRegionObjectList_Add(pCopy) && pCopy)
                delete pCopy;
        }
        else
        {
            pList->TESRegionObjectList_Add(pObject);
        }
    }
    return pList;
}
}   // namespace f4m_140295fc0

// @f4 0x1402960b0
// TESRegionObjectList::CheckForZeroRadius   tesregionobjectlist.cpp:278
namespace f4m_1402960c0 {
class TESBoundObject : public TESForm {};

struct RegionObjectList;

struct RegionObject
{
    void* vtable;
    TESForm* form;
    float density;
    uint8_t clustering;
    uint8_t minimumSlope;
    uint8_t maximumSlope;
    uint8_t placementFlags;
    uint16_t radiusRelativeToParent;
    uint16_t radius;
    float minimumHeight;
    float maximumHeight;
    float sink;
    float sinkVariance;
    float sizeVariance;
    uint16_t angleVarianceX;
    uint16_t angleVarianceY;
    uint16_t angleVarianceZ;
    uint32_t vertexColor;
    RegionObjectList* children;
    RegionObject* parent;
};

struct RegionObjectNode
{
    RegionObject* object;
    RegionObjectNode* next;
};

struct RegionObjectList
{
    void* vtable;
    RegionObjectNode head;
};

RegionObject* TESRegionObjectList_CheckForZeroRadius(const RegionObjectList* objects, const RegionObject* parent)
{
    const RegionObjectNode* node = objects ? &objects->head : 0;
    while (node)
    {
        RegionObject* object = node->object;
        if (!object)
            break;

        if (object->form && dynamic_cast<TESBoundObject*>(object->form))
        {
            if (object->radius == 0 ||
                (parent && parent->form && dynamic_cast<TESBoundObject*>(parent->form) &&
                 object->radiusRelativeToParent == 0))
            {
                return object;
            }
        }

        if (object->children)
        {
            RegionObject* match = TESRegionObjectList_CheckForZeroRadius(object->children, object);
            if (match)
                return match;
        }
        node = node->next;
    }
    return 0;
}
}   // namespace f4m_1402960c0

// @f4 0x1402961c0
// BSSimpleList<TESRegionObject *>::~BSSimpleList<TESRegionObject *>   bssimplelist.inl:40
namespace f4m_1402961d0 {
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
}   // namespace f4m_1402961d0

// @f4 0x140296260
// BSSimpleList<TESRegionObject *>::`scalar deleting destructor'
namespace f4m_140296270 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140296270 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls140296270* BSSimpleList_scalar_deleting_destructor(int flags);
};

Cls140296270* Cls140296270::BSSimpleList_scalar_deleting_destructor(int flags)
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
}   // namespace f4m_140296270

// @f4 0x1402962c0
// TESRegionObjectList::`scalar deleting destructor'
namespace f4m_1402962d0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);

// Stand-in for the member; its destructor is BSSimpleList_dtor.
class Member_FUN_1402961d0
{
public:
    ~Member_FUN_1402961d0() throw();

    char data[0x18];
};

// src: RTTI
class TESRegionObjectList
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
    }

    virtual ~TESRegionObjectList() throw()
    {
        TESRegionObjectList_Clear();
    }

    void TESRegionObjectList_Clear() throw();
    void* TESRegionObjectList_scalar_deleting_destructor(uint32_t flags);

    Member_FUN_1402961d0 objects;   // 0x08
};

void* TESRegionObjectList::TESRegionObjectList_scalar_deleting_destructor(uint32_t flags)
{
    this->TESRegionObjectList::~TESRegionObjectList();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1402962d0

// @f4 0x140296330
// BSSimpleList<TESRegionObject *>::AddTail   bssimplelist.inl:237
namespace f4m_140296340 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode140296340 {
    explicit ListNode140296340(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode140296340* next;  // 08

    void BSSimpleList_AddTail(void* const& value, ListNode140296340* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode140296340::BSSimpleList_AddTail(void* const& value, ListNode140296340* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode140296340* node = this;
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
        void* memory = MemoryManager_Allocate(DAT_1438cc980, sizeof(ListNode140296340), 0, false);
        node->next = memory ? new (memory) ListNode140296340(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_140296340

// @f4 0x140296420
// TESRegionObject::IsFormBoundObject   tesregionobject.h:271
namespace f4m_140296430 {
struct TESForm;

// The game's own type descriptors: TESBoundObject (the target) and TESForm (the source).
extern "C" const unsigned char DAT_1436cecb8[];
extern "C" const unsigned char DAT_1436cb140[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* from,
                               const void* to, int flags);

// Something the game keeps a TESForm pointer in; the function only ever reads the form.
struct FormHolder_140296430
{
    void* unk0;
    TESForm* form;
};

// True when the form this holder points at is a TESBoundObject.
bool TESRegionObject_IsFormBoundObject(FormHolder_140296430* a_self)
{
    TESForm* form = a_self->form;
    bool found = false;
    if (form) {
        found = RTDynamicCast(form, 0, (const void*)DAT_1436cb140,
                             (const void*)DAT_1436cecb8, 0) != nullptr;
    }
    return found;
}
}   // namespace f4m_140296430

// @f4 0x140296460
// TESRegionObject::IsFormLandTexture   tesregionobject.h:270
namespace f4m_140296470 {
struct TESForm;

// The game's own type descriptors: TESLandTexture (the target) and TESForm (the source).
extern "C" const unsigned char DAT_1436df928[];
extern "C" const unsigned char DAT_1436cb140[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* from,
                               const void* to, int flags);

// Something the game keeps a TESForm pointer in; the function only ever reads the form.
struct FormHolder_140296470
{
    void* unk0;
    TESForm* form;
};

// True when the form this holder points at is a TESLandTexture.
bool TESRegionObject_IsFormLandTexture(FormHolder_140296470* a_self)
{
    TESForm* form = a_self->form;
    bool found = false;
    if (form) {
        found = RTDynamicCast(form, 0, (const void*)DAT_1436cb140,
                             (const void*)DAT_1436df928, 0) != nullptr;
    }
    return found;
}
}   // namespace f4m_140296470

// @f4 0x1402964c0
// BSSimpleList<TESRegionObject *>::Remove   bssimplelist.inl:125
namespace f4m_1402964d0 {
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
}   // namespace f4m_1402964d0

// @f4 0x1402965f0
// BSSimpleList<TESRegionObject *>::RemoveAll   bssimplelist.inl:19
namespace f4m_140296600 {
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
}   // namespace f4m_140296600

// @f4 0x1402966c0
// BSSimpleList<TESRegionObject *>::RemoveHead   bssimplelist.inl:190
namespace f4m_1402966d0 {
struct ListNode
{
    void* value;
    ListNode* next;
};

struct MemoryManager;

typedef void (*DisposeNode)(ListNode* node, void* context);

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSSimpleList_RemoveAll(ListNode* node, DisposeNode dispose, void* context);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSSimpleList_RemoveHead(ListNode* head, DisposeNode dispose, void* context)
{
    ListNode* next = head->next;
    if (next)
    {
        head->next = next->next;
        head->value = next->value;
        next->next = 0;
        if (dispose)
        {
            return dispose(next, context);
        }

        BSSimpleList_RemoveAll(next, 0, 0);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return MemoryManager_Deallocate(&DAT_1438cc980, next, false);
    }
    head->value = 0;
}
}   // namespace f4m_1402966d0
