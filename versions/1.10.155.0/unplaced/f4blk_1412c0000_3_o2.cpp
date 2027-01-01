#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <type_traits>
#include <string.h>


// 1.10.163: 0x1412c32b0
namespace f4m_1412c32b0 {
struct Form { char pad[0x1a]; unsigned char formType; };
struct Data { char pad[0x10]; int count; };
struct Entry { Form* form; void* extra; };
extern void* DAT_145aa4388;
Data* FUN_140154b60(Form*, unsigned int);
bool FUN_1412c1e00(void*, void*, Entry*, Data*);
struct Caps { unsigned char* result; void** a; };
struct EntryArray {
    Entry* data; char pad[8]; unsigned int size;
    int FUN_1412c32b0(Caps* caps);
};
int EntryArray::FUN_1412c32b0(Caps* caps) {
    Entry* it = size == 0 ? 0 : data;
    Entry* end = size == 0 ? 0 : data + size;
    int r = 1;
    if (it != end) {
    do {
        *caps->result = it->form->formType == 0x2b;
        if (*caps->result) {
            Data* d = FUN_140154b60(it->form, 0x41505041);
            if (d && d->count) {
                int ok = FUN_1412c1e00(*caps->a, DAT_145aa4388, it, d);
                *caps->result = (unsigned char)ok;
            } else {
                *caps->result = false;
            }
        }
        r = !*caps->result;
        if (r != 1) break;
        ++it;
    } while (it != end);
    }
    return r;
}
}   // namespace f4m_1412c32b0

// 1.10.163: 0x1412c3390
namespace f4m_1412c3390 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1412c3390 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1412c3390* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1412c3390* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1412c3390 {
    explicit ReadLockGuard1412c3390(ReadWriteLock1412c3390* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1412c3390() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1412c3390* lock;
};

struct Collection1412c3390 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1412c3390 lock;  // 78

    void FUN_1412c3390(void* argument);
};
// Work on the items with `argument`.
void FUN_1412c32b0(void* items, void* argument) throw();

// Run FUN_1412c32b0 on the items under the read lock.
void Collection1412c3390::FUN_1412c3390(void* argument)
{
    ReadLockGuard1412c3390 guard(&lock);
    FUN_1412c32b0(items, argument);
}
}   // namespace f4m_1412c3390

// 1.10.163: 0x1412c33e0
namespace f4m_1412c33e0 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_1412c2490(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_1412c33e0(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_1412c2490(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1412c33e0

// 1.10.163: 0x1412c3450
namespace f4m_1412c3450 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1412c3450 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1412c3450* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1412c3450* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1412c3450 {
    explicit ReadLockGuard1412c3450(ReadWriteLock1412c3450* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1412c3450() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1412c3450* lock;
};

struct Collection1412c3450 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1412c3450 lock;  // 78

    void FUN_1412c3450(void* argument);
};
// Work on the items with `argument`.
void FUN_1412c33e0(void* items, void* argument) throw();

// Run FUN_1412c33e0 on the items under the read lock.
void Collection1412c3450::FUN_1412c3450(void* argument)
{
    ReadLockGuard1412c3450 guard(&lock);
    FUN_1412c33e0(items, argument);
}
}   // namespace f4m_1412c3450

// 1.10.163: 0x1412c34a0
namespace f4m_1412c34a0 {
struct VisitedItemc34a0;

// The visitor call for one element; it returns 1 to go on.
int FUN_1412c2580(void* a_visitor, VisitedItemc34a0** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArrayc34a0
{
	void*               unk00;       // 00
	VisitedItemc34a0**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItemc34a0** begin() { return empty() ? 0 : m_data; }
	VisitedItemc34a0** end() { return empty() ? 0 : m_data + m_size; }

	int FUN_1412c34a0(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArrayc34a0::FUN_1412c34a0(void* a_visitor)
{
	int result = 1;
	for (VisitedItemc34a0*& item : *this) {
		result = FUN_1412c2580(a_visitor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace f4m_1412c34a0
