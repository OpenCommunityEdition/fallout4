#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <memory>
#include <utility>
#include <xutility>
#include <algorithm>
#include <xmemory>
#include <vector>


// 1.10.163: 0x142687330
namespace f4m_142687330 {
extern "C" void (__fastcall* DAT_1465a34c0)(void* p);

struct _142687330_Item {
    void* a;
    void* b;
    void* c;
    uint8_t tail[0x28];
};

// src: reasoned name
void __fastcall DestroyRange_142687330(_142687330_Item* first, _142687330_Item* last) {
    for (_142687330_Item* it = first; it != last; ++it) {
        if (it && it->a) {
            DAT_1465a34c0(it->a);
            it->a = 0;
            it->b = 0;
            it->c = 0;
        }
    }
}
}   // namespace f4m_142687330

// 1.10.163: 0x142687390
namespace f4m_142687390 {
extern "C" void (__fastcall* DAT_1465a34c0)(void* p);

struct _142687390_Item {
    void* a;
    void* b;
    void* c;
    uint8_t tail[0x28];
};

// src: reasoned name
void __fastcall DestroyRange_142687390(_142687390_Item* first, _142687390_Item* last) {
    for (_142687390_Item* it = first; it != last; ++it) {
        if (it && it->a) {
            DAT_1465a34c0(it->a);
            it->a = 0;
            it->b = 0;
            it->c = 0;
        }
    }
}
}   // namespace f4m_142687390

// 1.10.163: 0x142687770
namespace f4m_142687770 {
extern void (*DAT_1465a34c0)(void*);

struct DynamicCharacters {
    char* first;
    char* last;
    char* limit;

    void Release() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
    DynamicCharacters& operator=(DynamicCharacters&& source) {
        if (this != &source) {
            Release();
            first = source.first;
            last = source.last;
            limit = source.limit;
            source.first = nullptr;
            source.last = nullptr;
            source.limit = nullptr;
        }
        return *this;
    }
};
struct DynFixedString_142689220 {
    DynamicCharacters heap;
    size_t length;
    char local[32];
    void Append(const char*, size_t);
    size_t Capacity() const { return heap.limit - heap.first; }
    const char* Data() const { return Capacity() ? heap.first : local; }
    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    DynFixedString_142689220& operator=(DynFixedString_142689220&& source) {
        Clear();
        if (source.Capacity()) {
            heap = std::move(source.heap);
            length = source.length;
        } else {
            Append(source.Data(), source.length);
        }
        source.Clear();
        return *this;
    }
};
typedef DynFixedString_142689220 String;
static_assert(sizeof(String) == 64, "fixed string stride");

// src: the bound append helper and the forward traversal of consecutive string objects.
String* FUN_142687770(String* first, String* last, String* destination)
{
    for (; first != last; ++first, ++destination)
        *destination = std::move(*first);
    return destination;
}
}   // namespace f4m_142687770
