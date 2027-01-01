#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>

// @f4 0x140225240
// BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection,PowerUtils::GridConnection,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>,BSTScatterTableHeapAll   bstscattertable.h:1505
namespace f4m_140225250 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int lambda_5067e6c8_op_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = lambda_5067e6c8_op_call(*context, iterator.current);
    }
}
}   // namespace f4m_140225250

// @f4 0x1402257a0
// BGSListForm::ForEachInList<<lambda_2d05d3c4a723e7b941bfcf93fc91bcfe> >   bgslistform.h:75
namespace f4m_1402257b0 {
struct ArrayElement_1402257b0;
struct Visitor_1402257b0;

int lambda_2d05d3c4_op_call(Visitor_1402257b0* a_visitor, ArrayElement_1402257b0* a_element);

// An array of pointers: the heap block (data, capacity) and the count. begin() and end() are null when it is empty.
struct PointerArray_1402257b0
{
	BSTArrayHeapAllocator m_block;   // 00
	uint32_t m_size;                 // 10

	ArrayElement_1402257b0** begin() { if (!m_size) return 0; return static_cast<ArrayElement_1402257b0**>(m_block.data); }
	ArrayElement_1402257b0** end() { if (!m_size) return 0; return static_cast<ArrayElement_1402257b0**>(m_block.data) + m_size; }
};

struct ArrayOwner_1402257b0
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	PointerArray_1402257b0 m_elements;   // 20

	void BGSListForm_ForEachInList_2(Visitor_1402257b0* a_visitor);
};

// Offers every element to the visitor (lambda_2d05d3c4_op_call) in order, stopping at the first one it declines.
void ArrayOwner_1402257b0::BGSListForm_ForEachInList_2(Visitor_1402257b0* a_visitor)
{
	ArrayElement_1402257b0** it = m_elements.begin();
	ArrayElement_1402257b0** last = m_elements.end();
	for (; it != last; ++it)
	{
		if (!lambda_2d05d3c4_op_call(a_visitor, *it))
			break;
	}
}
}   // namespace f4m_1402257b0

// @f4 0x140225800
// BGSListForm::ForEachInList<<lambda_428201676923e80b0b5b9949378bdb12> >   bgslistform.h:75
namespace f4m_140225810 {
struct Item {
    uint8_t pad0[0x1a];
    uint8_t type;
};

struct Context {
    void* first;
    void** second;
};

class ItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Item** begin() const { return empty() ? 0 : static_cast<Item**>(data); }
    Item** end() const { return empty() ? 0 : static_cast<Item**>(data) + size; }
};

class Holder {
public:
    void Run(Context* ctx);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ItemArray items;
};

void lambda_4835b2d0_op_call(void* a, void* b, void* c, void* d, void* e);

void Holder::Run(Context* ctx)
{
    for (Item* item : items) {
        void* target = *ctx->second;
        if (item->type == 4) {
            lambda_4835b2d0_op_call(ctx->first, target, item, target, 0);
        } else {
            lambda_4835b2d0_op_call(ctx->first, target, 0, target, item);
        }
    }
}
}   // namespace f4m_140225810

// @f4 0x140225890
// BGSListForm::ForEachInList<<lambda_73129c84541bfde391f8dbef643cbd40> >   bgslistform.h:75
namespace f4m_1402258a0 {
struct ArrayElement_1402258a0;
struct Visitor_1402258a0;

int lambda_73129c84_op_call(Visitor_1402258a0* a_visitor, ArrayElement_1402258a0* a_element);

// An array of pointers: the heap block (data, capacity) and the count. begin() and end() are null when it is empty.
struct PointerArray_1402258a0
{
	BSTArrayHeapAllocator m_block;   // 00
	uint32_t m_size;                 // 10

	ArrayElement_1402258a0** begin() { if (!m_size) return 0; return static_cast<ArrayElement_1402258a0**>(m_block.data); }
	ArrayElement_1402258a0** end() { if (!m_size) return 0; return static_cast<ArrayElement_1402258a0**>(m_block.data) + m_size; }
};

struct ArrayOwner_1402258a0
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	PointerArray_1402258a0 m_elements;   // 20

	void BGSListForm_ForEachInList_3(Visitor_1402258a0* a_visitor);
};

// Offers every element to the visitor (lambda_73129c84_op_call) in order, stopping at the first one it declines.
void ArrayOwner_1402258a0::BGSListForm_ForEachInList_3(Visitor_1402258a0* a_visitor)
{
	ArrayElement_1402258a0** it = m_elements.begin();
	ArrayElement_1402258a0** last = m_elements.end();
	for (; it != last; ++it)
	{
		if (!lambda_73129c84_op_call(a_visitor, *it))
			break;
	}
}
}   // namespace f4m_1402258a0

// @f4 0x1402258f0
// BGSListForm::ForEachInList<<lambda_eeac59fc95e047ad7113a02aac088787> >   bgslistform.h:75
namespace f4m_140225900 {
struct Form_140225900
{
    char pad00[0x1a];
    uint8_t type;       // 0x1a
};

struct Target_140225900
{
    bool BGSMaterialType_IsDescendant(Form_140225900* form);
};

struct Closure_140225900
{
    bool* result;                   // 0x00
    Target_140225900** target;      // 0x08
};

struct Owner_140225900
{
    char pad00[0x20];
    Form_140225900** data;          // 0x20
    uint32_t capacity;              // 0x28
    uint32_t pad2c;
    uint32_t size;                  // 0x30

    Form_140225900** begin() { return size == 0 ? 0 : data; }
    Form_140225900** end() { return size == 0 ? 0 : data + size; }

    void BGSListForm_ForEachInList_4(Closure_140225900* c);
};

void Owner_140225900::BGSListForm_ForEachInList_4(Closure_140225900* c)
{
    Form_140225900** it = begin();
    Form_140225900** last = end();
    for (; it != last; ++it)
    {
        Form_140225900* form = *it;
        Form_140225900* typed = form && form->type == 0x66 ? form : 0;
        *c->result = (*c->target)->BGSMaterialType_IsDescendant(typed);
        if (*c->result != 0)
            break;
    }
}
}   // namespace f4m_140225900

// @f4 0x140225c20
// ExtraDataList::ForEachLinkedRefChild<<lambda_19e96a0f0eceded34c4a8ab1fc739e09> >   extradatalist.h:1210
namespace f4m_140225c30 {
struct Form;
struct FormVisitor;

struct ReadLock
{
    uint32_t writerThread;
    uint32_t readers;
};

void BSReadWriteLock_LockForRead(ReadLock* lock);
void BSReadWriteLock_UnlockRead(ReadLock* lock);

struct ReadAccess
{
    ReadLock* lock;

    explicit ReadAccess(ReadLock& source) : lock(&source) { BSReadWriteLock_LockForRead(lock); }
    void Release() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

struct FormEntry
{
    Form* form;
    uint32_t value;
    uint32_t flags;
};

struct ExtraFormList
{
    void* operations;
    void* next;
    uint8_t type;
    uint32_t flags;
    uint32_t capacityFlags;
    uint32_t allocatorState;
    union
    {
        FormEntry inlineEntry;
        FormEntry* heapEntries;
    };
    uint32_t count;

    FormEntry* Storage()
    {
        return capacityFlags & 0x80000000u ? &inlineEntry : heapEntries;
    }

    FormEntry* Begin()
    {
        FormEntry* entry;
        if (!count)
            entry = 0;
        else
            entry = Storage();
        return entry;
    }

    FormEntry* GetIterator(uint32_t index)
    {
        FormEntry* iterator = 0;
        if (count)
            iterator = Storage() + index;
        return iterator;
    }
};

struct ExtraDataList
{
    void* first;
    void* lastLink;
    const uint8_t* presence;
};

struct ExtraDataOwner
{
    void* operations;
    ExtraDataList extra;
    ReadLock lock;
};

ExtraFormList* BaseExtraList_GetExtraData(ExtraDataList* list, uint8_t type);
int lambda_19e96a0f_op_call(FormVisitor* visitor, const uint32_t* value);

void ExtraDataList_ForEachLinkedRefChild_2(ExtraDataOwner* owner, FormVisitor* visitor, Form* form)
{
    ReadAccess access(owner->lock);
    ExtraFormList* list = BaseExtraList_GetExtraData(&owner->extra, 0x51);
    access.Release();

    if (list)
    {
        FormEntry* entry = list->Begin();
        FormEntry* end = list->GetIterator(list->count);
        for (; entry != end; ++entry)
        {
            if (entry->form == form)
            {
                const uint32_t value = entry->value;
                if (lambda_19e96a0f_op_call(visitor, &value) != 1)
                    break;
            }
        }
    }
}
}   // namespace f4m_140225c30
