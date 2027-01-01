#include "f4_common.h"
#include <vector>
#include <string.h>
#include <algorithm>


// 1.10.163: 0x142648820
namespace f4m_142648820 {
// Logging switches and the category tag the string code reports under.
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern const uint8_t DAT_1430383c0;
extern const char DAT_14303b180[];

void FUN_142577820(int level, const void* category, const char* message, ...);

// A wide string with room for 49 characters in place; longer contents move to a heap block.
struct FixedString49
{
    wchar_t* heapBegin;
    wchar_t* unk08;
    wchar_t* heapEnd;
    size_t length;
    wchar_t buffer[0x31];

    // Whether messages of this level are written.
    static bool ShouldLog(int level)
    {
        return DAT_1465a22c8 != 0 && DAT_1438b09d4 <= level && DAT_1438b09d8 >= 0;
    }

    size_t HeapCapacity() const
    {
        return heapEnd - heapBegin;
    }

    size_t MaxLength() const
    {
        size_t capacity = HeapCapacity();
        return capacity ? capacity - 1 : 0x31 - 1;
    }
};

// The heap-growth routine is shared by every string size; it is declared on the FixedString128 layout, whose header
// fields this string shares.
struct FixedString128;
void FUN_142610b40(FixedString128* string, size_t capacity);

// Appends count characters from source.
void FUN_142648820(FixedString49* string, const wchar_t* source, size_t count)
{
    if (source)
    {
        if (count)
        {
            size_t newLength = string->length + count;
            bool onHeap = string->HeapCapacity() != 0;
            if (!onHeap && newLength <= string->MaxLength())
            {
                if (string->MaxLength() < newLength && FixedString49::ShouldLog(4))
                    FUN_142577820(4, &DAT_1430383c0, "Source is bigger than available space on buffer");
                size_t available = string->MaxLength() - string->length;
                size_t copied = std::min(available, count);
                memcpy(string->buffer + string->length, source, copied * sizeof(wchar_t));
                string->length += copied;
                string->buffer[string->length] = 0;
            }
            else
            {
                FUN_142610b40(reinterpret_cast<FixedString128*>(string), newLength + 1);
                if (!onHeap)
                {
                    if (FixedString49::ShouldLog(4))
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
    else if (count && FixedString49::ShouldLog(4))
    {
        return FUN_142577820(4, &DAT_1430383c0, "Appending FixedString with nullptr");
    }
}
}   // namespace f4m_142648820

// 1.10.163: 0x142648db0
namespace f4m_142648db0 {
struct WideTextBuffer
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    std::vector<wchar_t> heap;
    size_t length;
    wchar_t buffer[32];

    const wchar_t* GetText() const;
};

// src: PC_PDB_2019 0x142648db0
const wchar_t* WideTextBuffer::GetText() const
{
    if (heap.capacity() > 0)
        return &heap[0];
    return buffer;
}
}   // namespace f4m_142648db0

// 1.10.163: 0x142648dd0
namespace f4m_142648dd0 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr30(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x30;
}
}   // namespace f4m_142648dd0

// 1.10.163: 0x142648df0
namespace f4m_142648df0 {
// Reasoned: the last index of a 16-bit array (begin at 0x00, end at 0x10), or 0x30 when empty.
struct FUN_142648df0_Array
{
    int64_t FUN_142648df0() const;

    uint16_t* begin; // 0x00
    uint64_t  unk08;
    uint16_t* end;   // 0x10
};

int64_t FUN_142648df0_Array::FUN_142648df0() const
{
    int64_t count = end - begin;
    if (count)
        return count - 1;
    return 0x30;
}
}   // namespace f4m_142648df0

// 1.10.163: 0x142648e70
namespace f4m_142648e70 {
struct GUID
{
    uint32_t data1;
    uint16_t data2;
    uint16_t data3;
    uint8_t data4[8];
};

extern "C" __declspec(dllimport) long __stdcall CoCreateInstance(const GUID& clsid, void* outer, unsigned long context,
                                                                 const GUID& iid, void** object);
extern "C" __declspec(dllimport) long __stdcall CoSetProxyBlanket(void* proxy, unsigned long authnService,
                                                                  unsigned long authzService, wchar_t* serverName,
                                                                  unsigned long authnLevel, unsigned long impLevel,
                                                                  void* authInfo, unsigned long capabilities);

struct IWbemServices;

struct IWbemLocator
{
    virtual long QueryInterface(const GUID& iid, void** object);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual long ConnectServer(wchar_t* networkResource, wchar_t* user, wchar_t* password, wchar_t* locale,
                               long securityFlags, wchar_t* authority, void* context, IWbemServices** services);
};

struct WmiQuery
{
    void* unk00;
    IWbemLocator* locator;
    IWbemServices* services;
};

extern const GUID DAT_14306ecf0;
extern const GUID DAT_14306ed50;
extern const wchar_t DAT_143058718[];
extern void (*DAT_1465a34c0)(void* memory);

wchar_t* FUN_142648d00(WmiQuery* query, const wchar_t* text);

unsigned char FUN_142648e70(WmiQuery* query)
{
    if (CoCreateInstance(DAT_14306ecf0, 0, 1, DAT_14306ed50, (void**)&query->locator) < 0 || !query->locator)
        return false;

    wchar_t* path = FUN_142648d00(query, DAT_143058718);
    long result = query->locator->ConnectServer(path, 0, 0, 0, 0, 0, 0, &query->services);
    DAT_1465a34c0(path - 2);
    if (result < 0 || !query->services)
        return false;

    return CoSetProxyBlanket(query->services, 10, 0, 0, 3, 3, 0, 0) >= 0;
}
}   // namespace f4m_142648e70
