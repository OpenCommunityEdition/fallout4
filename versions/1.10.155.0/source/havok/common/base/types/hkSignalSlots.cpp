#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>

// @f4 0x1416a5240
// hkSignal::unsubscribeAll   hksignalslots.cpp:81
namespace f4m_1416a5250 {
struct TaggedLink_1416a5250
{
    uintptr_t full;                       
};

struct Node_1416a5250
{
    virtual void unk00(int flags) = 0;    
    TaggedLink_1416a5250 link;            
    uintptr_t key;                        
};

struct Container_1416a5250
{
    TaggedLink_1416a5250 head;            
};

void hkSignal_unsubscribeAll(Container_1416a5250* obj, uintptr_t key)
{
    TaggedLink_1416a5250* incoming = &obj->head;
    Node_1416a5250* node = (Node_1416a5250*)(obj->head.full & ~(uintptr_t)3);
    if (node == 0)
        return;

    while (node != 0)
    {
        uintptr_t link = node->link.full;
        Node_1416a5250* next = (Node_1416a5250*)(link & ~(uintptr_t)3);
        if (node->key == key)
        {
            if ((obj->head.full & 3) != 0)
            {
                node->link.full = (link & ~(uintptr_t)2) | 1;
                incoming = &node->link;
            }
            else
            {
                incoming->full = (uintptr_t)next | ((uint32_t)incoming->full & 3);
                node->unk00(1);
            }
        }
        else
        {
            incoming = &node->link;
        }
        node = next;
    }
}
}   // namespace f4m_1416a5250

// @f4 0x1416a52d0
// hkSignal::unsubscribeInternal   hksignalslots.cpp:110
namespace f4m_1416a52e0 {
// Havok 2014.1 hkPtrAndInt.h
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
	public:
		__forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(hkClearBits(m_ptrAndInt, MASK)); }
		__forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
		__forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<hkUlong>(e) | getInt(); }
		__forceinline void setInt(ITYPE p) { m_ptrAndInt = reinterpret_cast<hkUlong>(getPtr()) | static_cast<hkUlong>(p); }

	private:
		hkUlong m_ptrAndInt;
};

// Havok 2014.1 hkSignalSlots.h
struct hkSlot
{
	typedef hkPtrAndInt<hkSlot> SlotList;

	__forceinline virtual ~hkSlot() {}
	__forceinline void unsubscribe() { m_next.setInt(1); }
	__forceinline hkSlot* getNext() const { return m_next.getPtr(); }
	virtual hkBool32 matchMethod(const void* methodData, int methodLength) const = 0;

	mutable SlotList m_next;
	void* m_object;
};

struct hkSignal
{
	typedef hkPtrAndInt<hkSlot> SlotList;

	__forceinline hkSlot* getSlots() const { return m_slots.getPtr(); }
	hkBool unsubscribeInternal(void* object, const void* method, int length);

	mutable SlotList m_slots;
};

// src: PC_PDB_2019 0x1416a52e0
hkBool hkSignal::unsubscribeInternal(void* object, const void* method, int length)
{
	SlotList* prev = &m_slots;
	for (hkSlot* slot = getSlots(); slot; slot = slot->getNext())
	{
		if (slot->m_object == object && slot->matchMethod(method, length))
		{
			if (m_slots.getInt())
			{
				slot->unsubscribe();
			}
			else
			{
				prev->setPtr(slot->getNext());
				delete slot;
			}
			return true;
		}
		prev = &slot->m_next;
	}
	return false;
}
}   // namespace f4m_1416a52e0

// @f4 0x1416a53a0
// hkSignal::find   hksignalslots.cpp:136
namespace f4m_1416a53b0 {
struct TaggedNode_1416a53b0;

struct NodeVTable_1416a53b0 {
    void* unk00;
    int (*unk08)(TaggedNode_1416a53b0* node, void* key, uint32_t flags);
};

struct TaggedNode_1416a53b0 {
    NodeVTable_1416a53b0* vtable;
    uintptr_t next;
    void* key;
};

struct TaggedList_1416a53b0 {
    uintptr_t head;
};

TaggedNode_1416a53b0* hkSignal_find(TaggedList_1416a53b0* list, void* key, void* context, uint32_t flags)
{
    TaggedNode_1416a53b0* node = (TaggedNode_1416a53b0*)(list->head & ~(uintptr_t)3);
    while (node != nullptr) {
        if (node->key == key && (node->next & 3) == 0) {
            if (node->vtable->unk08(node, context, flags) != 0) {
                return node;
            }
        }
        node = (TaggedNode_1416a53b0*)(node->next & ~(uintptr_t)3);
    }
    return nullptr;
}
}   // namespace f4m_1416a53b0

// @f4 0x1416a5420
// hkSignal::printReport   hksignalslots.cpp:181
namespace f4m_1416a5430 {
extern uint8_t DAT_142c4c16c[];
extern uint8_t DAT_142c4c178[];
extern uint8_t DAT_142cbbfc0[];
extern uint8_t DAT_142dc07f0[];
extern uint8_t DAT_142dc07f4[];
extern uint8_t DAT_142dc07f8[];
void hkErrStream_ctor(uint64_t, uint64_t, uint64_t);
uint64_t hkOstream_op_shift_left(uint64_t, uint64_t);
uint64_t hkOstream_op_shift_left_2(uint64_t, uint64_t);
void hkError_messageReport(uint64_t, uint64_t, uint64_t, uint64_t);
void hkErrStream_dtor(uint64_t);

void hkSignal_printReport(uint64_t *argument1)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [32];
  uint8_t value4 [512];
  
  hkErrStream_ctor((uint64_t)(value3),(uint64_t)(value4),(uint64_t)(0x200));
  value2 = hkOstream_op_shift_left((uint64_t)(value3),(uint64_t)(DAT_142c4c178));
  value2 = hkOstream_op_shift_left((uint64_t)(value2),(uint64_t)(DAT_142cbbfc0));
  value2 = hkOstream_op_shift_left((uint64_t)(value2),(uint64_t)(DAT_142dc07f0));
  value2 = hkOstream_op_shift_left_2((uint64_t)(value2),(uint64_t)(argument1));
  hkOstream_op_shift_left((uint64_t)(value2),(uint64_t)(DAT_142c4c16c));
  hkError_messageReport((uint64_t)(0),(uint64_t)(value4),(uint64_t)(0),(uint64_t)(0));
  hkErrStream_dtor((uint64_t)(value3));
  for (value1 = *argument1; value1 = value1 & 0xfffffffffffffffc, value1 != 0;
      value1 = *(uint64_t *)(value1 + 8)) {
    if ((*(uint8_t *)(value1 + 8) & 3) == 0) {
      hkErrStream_ctor((uint64_t)(value3),(uint64_t)(value4),(uint64_t)(0x200));
      value2 = hkOstream_op_shift_left((uint64_t)(value3),(uint64_t)(DAT_142dc07f4));
      value2 = hkOstream_op_shift_left((uint64_t)(value2),(uint64_t)(DAT_142cbbfc0));
      value2 = hkOstream_op_shift_left((uint64_t)(value2),(uint64_t)(DAT_142dc07f8));
      value2 = hkOstream_op_shift_left_2((uint64_t)(value2),(uint64_t)(value1));
      hkOstream_op_shift_left((uint64_t)(value2),(uint64_t)(DAT_142c4c16c));
      hkError_messageReport((uint64_t)(0),(uint64_t)(value4),(uint64_t)(0),(uint64_t)(0));
      hkErrStream_dtor((uint64_t)(value3));
    }
  }
  return;
}
}   // namespace f4m_1416a5430

// @f4 0x1416a5570
// hkSignal::destroy   hksignalslots.cpp:149
namespace f4m_1416a5580 {
// Reads the current flag.  src: reasoned name
extern "C" void* hkBaseSystem_isInitialized(void* aOut);

// Applies the update.  src: reasoned name
extern "C" void hkSignal_reset(void* aSelf);

// Applies the update when the flag is set.
// src: reasoned name
void hkSignal_destroy(void* self)
{
    {
        unsigned char local;
        unsigned char* flag = (unsigned char*)hkBaseSystem_isInitialized(&local);
        if (*flag == 0)
            return;
    }
    hkSignal_reset(self);
}
}   // namespace f4m_1416a5580

// @f4 0x1416a55b0
// hkSignal::reset   hksignalslots.cpp:165
namespace f4m_1416a55c0 {
struct hkSlot
{
    virtual ~hkSlot();
    uintptr_t m_next;       // hkPtrAndInt<hkSlot, unsigned int, 3>

    hkSlot* getNext() const { return (hkSlot*)(m_next & ~(uintptr_t)3); }
};

struct hkSignal
{
    uintptr_t m_slots;

    void reset();
};

// src: PC_PDB_2019 0x1416a55c0
void hkSignal::reset()
{
    hkSlot* slot = (hkSlot*)(m_slots & ~(uintptr_t)3);
    if (slot)
    {
        hkSlot* next = slot->getNext();
        while (slot)
        {
            delete slot;
            slot = next;
            next = next ? next->getNext() : 0;
        }
        m_slots = (uintptr_t)slot;
    }
}
}   // namespace f4m_1416a55c0
