#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"
#include <intrin.h>


// 1.10.163: 0x142712310
namespace f4m_142712310 {
int FUN_1427120a0(void* visitor, void** item);

struct ItemList_142712310
{
    void* unknown00;            // 0x00
    void** data;                // 0x08
    uint32_t capacity;          // 0x10
    uint32_t pad14;
    uint32_t size;              // 0x18

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

// Visits every item; stops at the first result other than 1 and returns it.
int FUN_142712310(ItemList_142712310* list, void* visitor)
{
    void** it = list->begin();
    void** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = FUN_1427120a0(visitor, it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_142712310

// 1.10.163: 0x142712380
namespace f4m_142712380 {
struct VisitedItem12380;

// The visitor call for one element; it returns 1 to go on.
int FUN_142711ef0(void* a_visitor, VisitedItem12380** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArray12380
{
	void*               unk00;       // 00
	VisitedItem12380**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItem12380** begin() { return empty() ? 0 : m_data; }
	VisitedItem12380** end() { return empty() ? 0 : m_data + m_size; }

	int FUN_142712380(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArray12380::FUN_142712380(void* a_visitor)
{
	int result = 1;
	for (VisitedItem12380*& item : *this) {
		result = FUN_142711ef0(a_visitor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace f4m_142712380
