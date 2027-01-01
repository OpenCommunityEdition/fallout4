#include "f4_common.h"
#include <algorithm>
#include <vector>


// 1.10.163: 0x142639110
namespace f4m_142639110 {
namespace bnet
{
    // bnet's free hook (set at startup).
    extern void (*DAT_1465a34c0)(void* apMemory);
}

// The pointers of a string's storage (a vector in the original).
struct TextStorage
{
    TextStorage() : first(0), last(0), limit(0) {}
    ~TextStorage()
    {
        if (first)
        {
            bnet::DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }
    void clear() { last = first; }

    char* first;
    char* last;
    char* limit;
};

// A number formatted as text: bnet::_impl::FixedString<128, 1, 1, StdAllocator<char>>.
class NumberText
{
public:
    NumberText() : m_length(0)
    {
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
    }
    const char* c_str() const
    {
        return m_dynamicBuffer.limit - m_dynamicBuffer.first != 0 ? m_dynamicBuffer.first : m_buffer;
    }
    uint64_t length() const { return m_length; }

private:
    TextStorage m_dynamicBuffer;
    uint64_t m_length;
    char m_buffer[128];
};

// bnet::_impl::FixedString<1024, 1, 1, StdAllocator<char>>, named after its destructor.
class FUN_1425bdb50
{
public:
    FUN_1425bdb50() : m_length(0)
    {
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
    }
    ~FUN_1425bdb50();

    FUN_1425bdb50& operator=(const char* text)
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
        FUN_1425bf9a0(text);
        return *this;
    }
    FUN_1425bdb50& operator+=(const NumberText& number)
    {
        FUN_1425bfa10(number.c_str(), number.length());
        return *this;
    }

private:
    // Append text, and append a number of characters.
    void FUN_1425bf9a0(const char* text);
    void FUN_1425bfa10(const char* text, uint64_t count);

    TextStorage m_dynamicBuffer;
    uint64_t m_length;
    char m_buffer[1024];
};
typedef FUN_1425bdb50 FixedString1024;

// The request path prefix "/ugc-notification/get?count=".
extern const char* DAT_1438b89e8;

// Formats into a string (printf style) and returns it.
NumberText& FUN_14262b1f0(NumberText& text, const char* format, ...);

namespace bnet
{
class UgcListNotificationRequest
{
private:
    static FixedString1024 GetQuery(int count);
};
}

// src: PDB 1.10.155 0x142639110
FixedString1024 bnet::UgcListNotificationRequest::GetQuery(int count)
{
    FixedString1024 query;
    NumberText number;
    FUN_14262b1f0(number, "%d", count);
    query = DAT_1438b89e8;
    query += number;
    return query;
}
}   // namespace f4m_142639110
