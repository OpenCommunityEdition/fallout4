#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <memory>
#include <algorithm>
#include <string.h>
#include <cstdint>

// @f4 0x1425bfa00
// bnet::_impl::_detail::FixedString<char,1024,1,1,bnet::_impl::StdAllocator<char> >::Append   fixedstring.h:573
namespace f4m_1425bfa10 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern uint8_t DAT_1430383c0;
extern const char DAT_14303b180[];

void bnet_Logger_Log(int level, void* category, const char* message);
void std_vector_resize(void* string, size_t capacity);

struct FixedString {
    char* heapBegin;
    char* field_08;
    char* heapEnd;
    size_t length;
    char buffer[0x400];

    size_t HeapSize() { return heapEnd - heapBegin; }
    bool IsHeap() { return HeapSize() != 0; }
    size_t Capacity() { return HeapSize() != 0 ? HeapSize() - 1 : 0x3ff; }
};

static inline void LogWarning(const char* message)
{
    if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log(4, &DAT_1430383c0, message);
    }
}

void detail_FixedString_Append(FixedString* string, const char* source, size_t count)
{
    if (source) {
        if (count != 0) {
            size_t newLength = string->length + count;
            bool heap = string->IsHeap();
            if (!heap && newLength <= string->Capacity()) {
                if (string->Capacity() < newLength) {
                    LogWarning("Source is bigger than available space on buffer");
                }
                size_t available = string->Capacity() - string->length;
                size_t copied = std::min(available, count);
                memcpy(string->buffer + string->length, source, copied);
                string->length += copied;
                string->buffer[string->length] = 0;
            } else {
                std_vector_resize(string, newLength + 1);
                if (!heap) {
                    LogWarning(DAT_14303b180);
                    memcpy(string->heapBegin, string->buffer, string->length + 1);
                    string->buffer[0] = 0;
                }
                memcpy(string->heapBegin + string->length, source, count);
                string->heapBegin[newLength] = 0;
                string->length = newLength;
            }
        }
    } else if (count != 0) {
        LogWarning("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1425bfa10
