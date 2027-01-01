#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include <time.h>
#include <windows.h>
#include "Setting.h"
#include <stdlib.h>
#include "NiRefObject.h"
#include "BSSimpleList.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <atomic>
#include "BSScrapArray.h"
#include <cstdint>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140d4cf50
// BSTCommonScrapHeapMessageQueue<BSPackedTask>::DoTryPush   bstmessagequeue.h:630
namespace f4m_140d4cf60 {
extern "C" void* ScrapHeap_Allocate(void* self, uint32_t size, uint32_t align);
extern "C" void* memset_f(void* dst, int val, size_t size);

struct Cls_140d4cf60 {
    uint8_t unk00[0x10];
    void* unk10;
    void* unk18;
    void* unk20;
};

struct Node_140d4cf60 {
    Node_140d4cf60* next;
    uint8_t data[0x80];
};

extern "C" bool BSTCommonScrapHeapMessageQueue_DoTryPush(Cls_140d4cf60* self, const void* src)
{
    Node_140d4cf60* node = static_cast<Node_140d4cf60*>(ScrapHeap_Allocate(self->unk10, 0x88, 8));
    if (node != nullptr) {
        node->next = nullptr;
        memset_f(node->data, 0, 0x80);
    }
    memcpy(node->data, src, 0x80);
    if (self->unk18 == nullptr) {
        self->unk20 = &self->unk18;
    }
    void** tail = static_cast<void**>(self->unk20);
    *tail = node;
    node->next = nullptr;
    self->unk20 = node;
    return true;
}
}   // namespace f4m_140d4cf60
