#include "f4_common.h"
#include <string.h>
#include <algorithm>

// @f4 0x14260d220
// ?Append@?$FixedString@_W$0PNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEB_W_K@Z
namespace f4m_14260d230 {
// Logging switches and the category tag the string code reports under.
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const uint8_t DAT_1430383c0;
extern const char DAT_14303b180[];

void bnet_Logger_Log(int level, const void* category, const char* message, ...);

// A wide string with room for 4048 characters in place; longer contents move to a heap block.
struct FixedString4048
{
    wchar_t* heapBegin;
    wchar_t* unk08;
    wchar_t* heapEnd;
    size_t length;
    wchar_t buffer[0xfd0];

    // Whether messages of this level are written.
    static bool ShouldLog(int level)
    {
        return bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= level && bnet_Logger_s_maxDetail >= 0;
    }

    size_t HeapCapacity() const
    {
        return heapEnd - heapBegin;
    }

    size_t MaxLength() const
    {
        size_t capacity = HeapCapacity();
        return capacity ? capacity - 1 : 0xfd0 - 1;
    }
};

// The heap-growth routine is shared by every string size; it is declared on the FixedString48 layout, whose header
// fields this string shares.
struct FixedString48;
void std_vector_resize(FixedString48* string, size_t capacity);

// Appends count characters from source.
void detail_FixedString_Append(FixedString4048* string, const wchar_t* source, size_t count)
{
    if (source)
    {
        if (count)
        {
            size_t newLength = string->length + count;
            bool onHeap = string->HeapCapacity() != 0;
            if (!onHeap && newLength <= string->MaxLength())
            {
                if (string->MaxLength() < newLength && FixedString4048::ShouldLog(4))
                    bnet_Logger_Log(4, &DAT_1430383c0, "Source is bigger than available space on buffer");
                size_t available = string->MaxLength() - string->length;
                size_t copied = std::min(available, count);
                memcpy(string->buffer + string->length, source, copied * sizeof(wchar_t));
                string->length += copied;
                string->buffer[string->length] = 0;
            }
            else
            {
                std_vector_resize(reinterpret_cast<FixedString48*>(string), newLength + 1);
                if (!onHeap)
                {
                    if (FixedString4048::ShouldLog(4))
                        bnet_Logger_Log(4, &DAT_1430383c0, DAT_14303b180);
                    memcpy(string->heapBegin, string->buffer, (string->length + 1) * sizeof(wchar_t));
                    string->buffer[0] = 0;
                }
                memcpy(string->heapBegin + string->length, source, count * sizeof(wchar_t));
                string->heapBegin[newLength] = 0;
                string->length = newLength;
            }
        }
    }
    else if (count && FixedString4048::ShouldLog(4))
    {
        return bnet_Logger_Log(4, &DAT_1430383c0, "Appending FixedString with nullptr");
    }
}
}   // namespace f4m_14260d230
