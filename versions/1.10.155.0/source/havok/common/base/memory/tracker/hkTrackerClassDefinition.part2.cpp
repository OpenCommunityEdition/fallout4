#include "f4_common.h"
#include <new>
#include <limits.h>
#include <stdint.h>

// @f4 0x141ac7940
// hkTrackerTypeInit::registerTypes   hktrackerclassdefinition.cpp:22
namespace f4m_141ac7950 {
// A node of the singly linked list at hkTrackerTypeInit_s_initLinkedList.
struct ListNode141ac7950 {
    void* item;               // 00
    ListNode141ac7950* next;  // 08
};
extern ListNode141ac7950* hkTrackerTypeInit_s_initLinkedList;

// A visitor; slot 6 is called for every item.
struct Visitor141ac7950 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Visit(void* item);
};

// Call `visitor` for every item of the global list.
void hkTrackerTypeInit_registerTypes(Visitor141ac7950* visitor)
{
    for (ListNode141ac7950* node = hkTrackerTypeInit_s_initLinkedList; node != NULL; node = node->next)
    {
        visitor->Visit(node->item);
    }
}
}   // namespace f4m_141ac7950
