#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include <new>
#include "BSFixedString.h"


// 1.10.163: 0x1427a0a00
namespace f4m_1427a0a00 {
extern "C" int FUN_1427a1d80(void* a, void** b);
extern "C" int FUN_14279df40(void* a, void* b);

struct Cls_1427a0a00 {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

extern "C" void FUN_1427a0a00(Cls_1427a0a00* self, void* value)
{
    uint8_t* rsi = self->unk10;
    void* local = value;
    if (rsi == nullptr) {
        return;
    }
    uint32_t edi = *reinterpret_cast<uint32_t*>(rsi + 0x68);
    if (edi == 0) {
        return;
    }
    uint8_t* rbx = rsi + 0x30;
    ptrdiff_t off = rsi - rbx;
    do {
        void* rcx = *reinterpret_cast<void**>(rbx);
        if (rcx != nullptr) {
            if (FUN_1427a1d80(rcx, &local) != 1) {
                return;
            }
        }
        if (FUN_14279df40(local, rbx + off) != 1) {
            return;
        }
        rbx += 8;
        --edi;
    } while (edi != 0);
    void* rcx = *reinterpret_cast<void**>(rbx);
    if (rcx != nullptr) {
        FUN_1427a1d80(rcx, &local);
    }
}
}   // namespace f4m_1427a0a00

// 1.10.163: 0x1427a0b80
namespace f4m_1427a0b80 {
struct VisitedItema0b80;

// The visitor call for one element; it returns 1 to go on.
int FUN_14279f0d0(void* a_visitor, VisitedItema0b80** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArraya0b80
{
	void*               unk00;       // 00
	VisitedItema0b80**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItema0b80** begin() { return empty() ? 0 : m_data; }
	VisitedItema0b80** end() { return empty() ? 0 : m_data + m_size; }

	int FUN_1427a0b80(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArraya0b80::FUN_1427a0b80(void* a_visitor)
{
	int result = 1;
	for (VisitedItema0b80*& item : *this) {
		result = FUN_14279f0d0(a_visitor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace f4m_1427a0b80

// 1.10.163: 0x1427a0c70
namespace f4m_1427a0c70 {
class Item;

class ItemVisitor
{
public:
    uint32_t FUN_14279dc20(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t FUN_1427a0c70(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_1427a0c70(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->FUN_14279dc20(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1427a0c70
