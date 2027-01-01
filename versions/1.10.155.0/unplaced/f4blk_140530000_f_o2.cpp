#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <type_traits>
#include "TESForm.h"


// 1.10.163: 0x14053f000
namespace f4m_14053f000 {
struct VisitedItem3f000;

// The visitor call for one element; it returns 1 to go on.
int FUN_140539240(void* a_visitor, VisitedItem3f000** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArray3f000
{
	void*               unk00;       // 00
	VisitedItem3f000**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItem3f000** begin() { return empty() ? 0 : m_data; }
	VisitedItem3f000** end() { return empty() ? 0 : m_data + m_size; }

	int FUN_14053f000(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArray3f000::FUN_14053f000(void* a_visitor)
{
	int result = 1;
	for (VisitedItem3f000*& item : *this) {
		result = FUN_140539240(a_visitor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace f4m_14053f000

// 1.10.163: 0x14053f070
namespace f4m_14053f070 {
int FUN_1405353a0(void* visitor, void* item);

struct ItemList_14053f070
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

// Visits every item; stops at the first result other than 1 and returns it.
int FUN_14053f070(ItemList_14053f070* list, void* visitor)
{
    void** it = list->begin();
    void** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = FUN_1405353a0(visitor, *it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14053f070
