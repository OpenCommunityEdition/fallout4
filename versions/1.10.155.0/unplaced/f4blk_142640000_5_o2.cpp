#include "f4_common.h"
#include <string.h>
#include <algorithm>
#include <assert.h>
#include <new>


// 1.10.163: 0x142645050
namespace f4m_142645050 {
// Logging switches and the category tag the string code reports under.
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern const uint8_t DAT_1430383c0;
extern const char DAT_14303b180[];

void FUN_142577820(int level, const void* category, const char* message, ...);

// Whether messages of this level are written.
inline bool ShouldLog(int level)
{
    return DAT_1465a22c8 != 0 && DAT_1438b09d4 <= level && DAT_1438b09d8 >= 0;
}

// A wide string with room for 128 characters in place; longer contents move to a heap block.
struct FixedString128
{
    wchar_t* heapBegin;
    wchar_t* unk08;
    wchar_t* heapEnd;
    size_t length;
    wchar_t buffer[0x80];

    size_t HeapCapacity() const
    {
        return heapEnd - heapBegin;
    }

    size_t MaxLength() const
    {
        size_t capacity = HeapCapacity();
        return capacity ? capacity - 1 : 0x80 - 1;
    }
};

void FUN_142610b40(FixedString128* string, size_t capacity);

// Appends count characters from source.
void FUN_142645050(FixedString128* string, const wchar_t* source, size_t count)
{
    if (source)
    {
        if (count)
        {
            size_t newLength = string->length + count;
            bool onHeap = string->HeapCapacity() != 0;
            if (!onHeap && newLength <= string->MaxLength())
            {
                if (string->MaxLength() < newLength && ShouldLog(4))
                    FUN_142577820(4, &DAT_1430383c0, "Source is bigger than available space on buffer");
                size_t available = string->MaxLength() - string->length;
                size_t copied = std::min(available, count);
                memcpy(string->buffer + string->length, source, copied * sizeof(wchar_t));
                string->length += copied;
                string->buffer[string->length] = 0;
            }
            else
            {
                FUN_142610b40(string, newLength + 1);
                if (!onHeap)
                {
                    if (ShouldLog(4))
                        FUN_142577820(4, &DAT_1430383c0, DAT_14303b180);
                    memcpy(string->heapBegin, string->buffer, (string->length + 1) * sizeof(wchar_t));
                    string->buffer[0] = 0;
                }
                memcpy(string->heapBegin + string->length, source, count * sizeof(wchar_t));
                string->heapBegin[newLength] = 0;
                string->length = newLength;
            }
        }
    }
    else if (count && ShouldLog(4))
    {
        return FUN_142577820(4, &DAT_1430383c0, "Appending FixedString with nullptr");
    }
}
}   // namespace f4m_142645050

// 1.10.163: 0x142645d70
namespace f4m_142645d70 {
struct FUN_142645d70_Object;
void FUN_1425f5a30(FUN_142645d70_Object* object); // releases a reference

// Reasoned: a smart pointer's release (destructor).
struct FUN_142645d70_Ptr
{
    FUN_142645d70_Object* object;
    void FUN_142645d70();
};

void FUN_142645d70_Ptr::FUN_142645d70()
{
    if (object)
        FUN_1425f5a30(object);
}
}   // namespace f4m_142645d70

// 1.10.163: 0x142645d80
namespace f4m_142645d80 {
// An optional 32-bit value.
struct FUN_142645d80_Optional
{
    uint32_t value;   // 0x00
    bool     engaged; // 0x04
};

// Reasoned: whether a value differs from an optional (an empty optional differs from everything).
bool FUN_142645d80(const uint32_t* value, const FUN_142645d80_Optional* optional)
{
    if (optional->engaged)
        return *value != optional->value;
    return true;
}
}   // namespace f4m_142645d80
