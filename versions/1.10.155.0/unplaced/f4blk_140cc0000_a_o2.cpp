#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <xmmintrin.h>
#include <new>


// 1.10.163: 0x140cca120
namespace f4m_140cca120 {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int FUN_140cc6e50(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int FUN_140cca120(Table* table, void* visitor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = FUN_140cc6e50(visitor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace f4m_140cca120

// 1.10.163: 0x140cca1d0
namespace f4m_140cca1d0 {
// One 24-byte slot of the entry array. A null link marks a free slot.
struct VisitEntry {
    uint64_t kind;
    void*    payload;
    uint64_t link;
};

struct VisitArray {
    uint32_t objectId;
    uint32_t count;
    uint64_t reserved[3];
    VisitEntry* entries;
};

int FUN_140cc79a0(void* context, void* out, void* payload);

static bool IsEmpty(const VisitEntry* cur, const VisitEntry* end)
{
    return cur < end && cur->link == 0;
}

int FUN_140cca1d0(VisitArray* list, void* context)
{
    VisitEntry* it = 0;
    VisitEntry* last = 0;

    if (list->entries != 0)
    {
        it = list->entries;
        last = list->entries + list->count;

        while (IsEmpty(it, last))
            ++it;
    }

    VisitEntry* end = list->entries != 0 ? list->entries + list->count : 0;

    int result = 1;
    while (it != end && result == 1)
    {
        uint64_t out;
        result = FUN_140cc79a0(context, &out, it->payload);

        do
        {
            ++it;
        } while (it < last && it->link == 0);
    }

    return result;
}
}   // namespace f4m_140cca1d0

// 1.10.163: 0x140cca270
namespace f4m_140cca270 {
// src: PC_PDB_2019 0x140cca270

struct Entry_140cca270 {
    uint64_t key;
    void* val;
    Entry_140cca270* next;
};

struct Iter_140cca270 {
    Entry_140cca270* cur;
    Entry_140cca270* end;

    Iter_140cca270(Entry_140cca270* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table_140cca270 {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry_140cca270* entries;

    Iter_140cca270 Begin() const {
        return Iter_140cca270(entries, cap);
    }

    Entry_140cca270* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Visitor_140cca270 {
    void** f00;
    void** out;
};

extern "C" bool __fastcall FUN_140cc3a70(void* v, void* arg);

void FUN_140cca270(Table_140cca270* table, Visitor_140cca270* vis) {
    Iter_140cca270 it = table->Begin();
    Entry_140cca270* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        void* v = it.cur->val;
        if (FUN_140cc3a70(v, *vis->f00)) {
            *vis->out = v;
        }
        cont = (*vis->out == 0);
        it.Advance();
    }
}
}   // namespace f4m_140cca270

// 1.10.163: 0x140cca340
namespace f4m_140cca340 {
// One 24-byte slot of the entry array. A null link marks a free slot.
struct VisitEntry {
    uint64_t kind;
    void*    payload;
    uint64_t link;
};

struct VisitArray {
    uint32_t objectId;
    uint32_t count;
    uint64_t reserved[3];
    VisitEntry* entries;
};

int FUN_140cc4c30(void* context, void* out, void* payload);

static bool IsEmpty(const VisitEntry* cur, const VisitEntry* end)
{
    return cur < end && cur->link == 0;
}

int FUN_140cca340(VisitArray* list, void* context)
{
    VisitEntry* it = 0;
    VisitEntry* last = 0;

    if (list->entries != 0)
    {
        it = list->entries;
        last = list->entries + list->count;

        while (IsEmpty(it, last))
            ++it;
    }

    VisitEntry* end = list->entries != 0 ? list->entries + list->count : 0;

    int result = 1;
    while (it != end && result == 1)
    {
        uint64_t out;
        result = FUN_140cc4c30(context, &out, it->payload);

        do
        {
            ++it;
        } while (it < last && it->link == 0);
    }

    return result;
}
}   // namespace f4m_140cca340

// 1.10.163: 0x140cca3e0
namespace f4m_140cca3e0 {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int FUN_140cc5860(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int FUN_140cca3e0(Table* table, void* visitor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = FUN_140cc5860(visitor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace f4m_140cca3e0

// 1.10.163: 0x140cca490
namespace f4m_140cca490 {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int FUN_140cc4e40(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int FUN_140cca490(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = FUN_140cc4e40(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace f4m_140cca490

// 1.10.163: 0x140cca530
namespace f4m_140cca530 {
struct TableValue;

struct ValueOwner
{
    bool FUN_140cc3a70(TableValue* value);
    bool FUN_140cc4f00(TableValue* value);
};

struct TableEntry
{
    uint64_t key;        // 00
    TableValue* value;   // 08
    TableEntry* next;    // 10
};

struct ChangeVisitor
{
    ValueOwner* owner;  // 00
    bool* changed;      // 08

    void operator()(TableValue* value) const
    {
        if (owner->FUN_140cc3a70(value))
            *changed = owner->FUN_140cc4f00(value) || *changed;
    }
};

struct ValueTable
{
    struct iterator
    {
        TableEntry* entry;
        TableEntry* last;

        iterator() : entry(0), last(0) {}
        // Advances to the first occupied entry.
        void SkipEmpty()
        {
            bool found = false;
            while (!found && entry < last)
            {
                if (entry->next)
                    found = true;
                else
                    ++entry;
            }
        }
        explicit iterator(TableEntry* end) : entry(end), last(end) {}
        iterator& operator++()
        {
            do
                ++entry;
            while (entry < last && !entry->next);
            return *this;
        }
        bool operator!=(const iterator& other) const { return entry != other.entry; }
        TableEntry& operator*() const { return *entry; }
    };

    uint32_t unk00;          // 00
    uint32_t capacity;       // 04
    uint8_t unk08[0x18];     // 08
    TableEntry* entries;     // 20

    iterator begin()
    {
        iterator it;
        if (entries)
        {
            it.entry = entries;
            it.last = entries + capacity;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() { return iterator(entries ? entries + capacity : 0); }

    void FUN_140cca530(const ChangeVisitor& visitor);
};

// Runs the visitor on the value of every occupied entry.
void ValueTable::FUN_140cca530(const ChangeVisitor& visitor)
{
    for (TableEntry& entry : *this)
        visitor(entry.value);
}
}   // namespace f4m_140cca530

// 1.10.163: 0x140cca610
namespace f4m_140cca610 {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int FUN_140cc87b0(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int FUN_140cca610(Table* table, void* visitor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = FUN_140cc87b0(visitor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace f4m_140cca610

// 1.10.163: 0x140cca6c0
namespace f4m_140cca6c0 {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int FUN_140cc7e40(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int FUN_140cca6c0(Table* table, void* visitor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = FUN_140cc7e40(visitor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace f4m_140cca6c0

// 1.10.163: 0x140cca770
namespace f4m_140cca770 {
// addr: 0x140cca770
// src: reasoned from PC_PDB_2019 0x140cca770

class BSScrapArrayAllocator;

struct ReceiveEntry_140cca770
{   static bool IsUnused(const ReceiveEntry_140cca770* cur, const ReceiveEntry_140cca770* last) { return cur < last && cur->link == nullptr; }
    void* reserved;
    void* receiver;
    void* link;
};

struct ReceiveQueue_140cca770 {
    uint8_t reserved0[4];
    uint32_t count;
    uint8_t reserved1[0x18];
    ReceiveEntry_140cca770* entries;
};

struct ReceiverPtrArray_140cca770 {
    void* reserved;
    void* data;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase base;
};

struct ReceiveContext_140cca770 {
    void* query;
    ReceiverPtrArray_140cca770* receivers;
};

extern char DAT_142c496c8[];

bool FUN_140cc3a70(void* receiver, void* query);

void FUN_140cca770(ReceiveQueue_140cca770* queue, ReceiveContext_140cca770* context)
{
    ReceiveEntry_140cca770* begin = queue->entries;
    ReceiveEntry_140cca770* end = nullptr;
    ReceiveEntry_140cca770* it = nullptr;
    ReceiveEntry_140cca770* scanEnd = nullptr;
    if (begin) {
        it = begin;
        scanEnd = begin + queue->count;
        while (ReceiveEntry_140cca770::IsUnused(it, scanEnd))
            ++it;
    }
    if (queue->entries)
        end = queue->entries + queue->count;
    while (it != end) {
        void* receiver = it->receiver;
        if (FUN_140cc3a70(receiver, context->query)) {
            ReceiverPtrArray_140cca770* array = context->receivers;
            uint32_t cap = array->capacity;
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(array));
            uint32_t index = array->base.AddUninitialized(functor, cap, sizeof(void*));
            *reinterpret_cast<void**>(&functor) = DAT_142c496c8;
            if (index != 0xFFFFFFFF) {
                void** slot = static_cast<void**>(array->data) + index;
                if (slot)
                    *slot = receiver;
            }
        }
        do {
            ++it;
        } while (it < scanEnd && it->link == nullptr);
    }
}
}   // namespace f4m_140cca770

// 1.10.163: 0x140cca880
namespace f4m_140cca880 {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int FUN_140cc5ba0(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int FUN_140cca880(Table* table, void* visitor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = FUN_140cc5ba0(visitor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace f4m_140cca880

// 1.10.163: 0x140cca930
namespace f4m_140cca930 {
// One 24-byte slot of the entry array. A null link marks a free slot.
struct VisitEntry {
    uint64_t kind;
    void*    payload;
    uint64_t link;
};

struct VisitArray {
    uint32_t objectId;
    uint32_t count;
    uint64_t reserved[3];
    VisitEntry* entries;
};

int FUN_140cc7f30(void* context, void* out, void* payload);

static bool IsEmpty(const VisitEntry* cur, const VisitEntry* end)
{
    return cur < end && cur->link == 0;
}

int FUN_140cca930(VisitArray* list, void* context)
{
    VisitEntry* it = 0;
    VisitEntry* last = 0;

    if (list->entries != 0)
    {
        it = list->entries;
        last = list->entries + list->count;

        while (IsEmpty(it, last))
            ++it;
    }

    VisitEntry* end = list->entries != 0 ? list->entries + list->count : 0;

    int result = 1;
    while (it != end && result == 1)
    {
        uint64_t out;
        result = FUN_140cc7f30(context, &out, it->payload);

        do
        {
            ++it;
        } while (it < last && it->link == 0);
    }

    return result;
}
}   // namespace f4m_140cca930

// 1.10.163: 0x140cca9d0
namespace f4m_140cca9d0 {
struct EntryValue {
    float data[4];
};

struct InnerMap;

struct InnerEntry {
    int key;
    EntryValue value;
    InnerEntry* next;
};

struct OuterEntry {
    uint64_t key;
    InnerMap* value;
    OuterEntry* next;
};

template <class Entry>
static bool IsEmptySlot(const Entry* cur, const Entry* last)
{
    return cur < last && cur->next == 0;
}

template <class Entry>
class SlotIterator {
public:
    SlotIterator(Entry* cur, Entry* last) : m_cur(cur), m_last(last) {}
    bool operator!=(const SlotIterator& other) const { return m_cur != other.m_cur; }
    Entry& operator*() const { return *m_cur; }
    SlotIterator& operator++()
    {
        do {
            ++m_cur;
        } while (IsEmptySlot(m_cur, m_last));
        return *this;
    }
    Entry* m_cur;
    Entry* m_last;
};

template <class Entry>
struct HashMap {
    uint8_t pad00[4];
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;

    SlotIterator<Entry> begin()
    {
        Entry* first = 0;
        Entry* last = 0;
        if (entries) {
            first = entries;
            last = entries + capacity;
            while (IsEmptySlot(first, last))
                ++first;
        }
        return SlotIterator<Entry>(first, last);
    }
    SlotIterator<Entry> end()
    {
        Entry* last;
        if (entries)
            last = entries + capacity;
        else
            last = 0;
        return SlotIterator<Entry>(last, last);
    }
};

struct InnerMap {
    uint8_t pad00[8];
    HashMap<InnerEntry> map;
};

struct VisitorState {
    void* pFirst;
    void* pSecond;
};

struct InnerVisitor {
    void* pFirst;
    void* pSecond;
    InnerMap** ppInner;
};

int FUN_140cc5040(const InnerVisitor& aVisitor, int& arKey, __m128 aValue);

void FUN_140cca9d0(HashMap<OuterEntry>& arMap, const VisitorState& arState)
{
    for (OuterEntry& rOuter : arMap) {
        InnerMap* pInner = rOuter.value;
        InnerVisitor visitor = { arState.pFirst, arState.pSecond, &pInner };
        SlotIterator<InnerEntry> it = pInner->map.begin();
        SlotIterator<InnerEntry> last = pInner->map.end();
        int eResult = 1;
        for (; it != last; ++it) {
            if (eResult != 1)
                break;
            int iKey = (*it).key;
            eResult = FUN_140cc5040(visitor, iKey, _mm_loadu_ps((*it).value.data));
        }
    }
}
}   // namespace f4m_140cca9d0

// 1.10.163: 0x140ccab50
namespace f4m_140ccab50 {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int FUN_140cc8c50(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int FUN_140ccab50(Table* table, void* visitor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = FUN_140cc8c50(visitor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace f4m_140ccab50
