#include "f4_common.h"
#include <chrono>
#include <new>


// 1.10.163: 0x1426da050
namespace f4m_1426da050 {
// Small owning string with a 64-byte inline buffer, released through the allocator's free hook.
extern void (*DAT_1465a34c0)(void*);

struct JsonMessage
{
    char* m_begin;
    char* m_cur;
    char* m_end;
    size_t m_cap;
    char m_buf[64];

    JsonMessage() : m_begin(0), m_end(0), m_cap(0)
    {
        m_buf[0] = 0;
        m_cur = 0;
    }
    ~JsonMessage()
    {
        if (m_begin)
            DAT_1465a34c0(m_begin);
    }
    const char* c_str() const { return m_end != m_begin ? m_begin : m_buf; }
};

JsonMessage& FUN_1426c5b90(JsonMessage& message, const char* format, const char* arg);
int FUN_14269f8a0(void* json, const char* key, int* value);

struct JsonErrorSink
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void Error(const char* message);
};

struct JsonReader
{
    JsonErrorSink* m_errors;
    void* m_json;

    std::chrono::system_clock::time_point FUN_1426da050(const char* key);
};

// Reads a number of seconds from the JSON object and returns that long from now.
std::chrono::system_clock::time_point JsonReader::FUN_1426da050(const char* key)
{
    int seconds;
    if (FUN_14269f8a0(m_json, key, &seconds) == 0)
        return std::chrono::system_clock::now() + std::chrono::seconds(seconds);

    m_errors->Error(FUN_1426c5b90(JsonMessage(), "\"%s\" not found in Json", key).c_str());
    return std::chrono::system_clock::time_point();
}
}   // namespace f4m_1426da050
