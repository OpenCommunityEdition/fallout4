#include "f4_common.h"


// @f4 0x1425a7370
// ?Log@Logger@bnet@@CAXW4LoggerSeverity@2@W4LoggerChannel@2@PEBD2PEAD@Z
namespace f4m_1425a7380 {
// src: reasoned (bnet log level names "None".."Critical")
const char* bnet_ToString(int level);
// src: reasoned (bnet log output: level, category, prefix text, prefix length, format, arguments)
void bnet_Logger_vLog(int level, int category, const char* prefix, unsigned __int64 prefixLength, const char* format, char* args);

extern void* bnet_Logger_s_logFct;    // log callback installed by the client

// src: reasoned (small printf-formatted text buffer, 100 chars)
struct LogPrefixBuffer
{
    LogPrefixBuffer() : m_length(0) { m_text[0] = 0; }

    LogPrefixBuffer& detail_FixedString_format(const char* format, ...);

    const char* m_overflow;          // 00 (not used here)
    unsigned __int64 m_length;       // 08
    char m_text[100];                // 10
};

// src: reasoned (the format string "%s Log (%s): " builds the prefix "<source> Log (<level>): ")
void LogWithSourcePrefix(int level, int category, const char* source, const char* format, char* args)
{
    if (bnet_Logger_s_logFct)
    {
        LogPrefixBuffer prefix;
        prefix.detail_FixedString_format("%s Log (%s): ", source, bnet_ToString(level));
        bnet_Logger_vLog(level, category, prefix.m_text, prefix.m_length, format, args);
    }
}
}   // namespace f4m_1425a7380

// @f4 0x1425a7ac0
// ?sLog@Logger@bnet@@CAXW4LoggerSeverity@2@W4LoggerChannel@2@PEB_W@Z
namespace f4m_1425a7ad0 {
// bnet_Logger_sLog: 101 bytes.
// src: reasoned

extern "C" {
    extern void (*bnet_Logger_s_logFct)(int, int, const char*);
    size_t impl_StringUtil_WCharToChar(char* dst, size_t dst_size, const wchar_t* src, size_t max);
}

// src: reasoned
void bnet_Logger_sLog(int a1, int a2, const wchar_t* a3)
{
    char buffer[2048];
    impl_StringUtil_WCharToChar(buffer, 2048, a3, 2048);
    bnet_Logger_s_logFct(a1, a2, buffer);
}
}   // namespace f4m_1425a7ad0

// @f4 0x1425a7c60
// ?vLog@Logger@bnet@@CAXW4LoggerSeverity@2@W4LoggerChannel@2@PEBD_K2PEAD@Z
namespace f4m_1425a7c70 {
// src: REASONED

// The two helpers below build a line of text: the first sizes/fills the leading part of the buffer, the
// second appends the caller's part. Neither is named in the shared symbols, so they keep their address
// names. The sink is a function pointer reached through global storage.
void impl_StringUtil_SafeCopy(const void* source, char* buffer, size_t size, size_t used);
int impl_StringUtil_vsnprintf(char* buffer, size_t size, const void* first, const void* second);
extern void (*bnet_Logger_s_logFct)(int first, int second, const char* text);

void bnet_Logger_vLog(int first, int second, const void* source, size_t used, const void* firstArg,
                   const void* secondArg)
{
    char buffer[0x800];

    impl_StringUtil_SafeCopy(source, buffer, 0x800, used);
    int appended = impl_StringUtil_vsnprintf(buffer + used, 0x800 - used, firstArg, secondArg);

    size_t end = used + appended;
    if (end > 0x7fe)
        end = 0x7fe;

    buffer[end] = '\n';
    buffer[end + 1] = '\0';

    bnet_Logger_s_logFct(first, second, buffer);
}
}   // namespace f4m_1425a7c70

// @f4 0x1425a7d30
// ?vLog@Logger@bnet@@CAXW4LoggerSeverity@2@W4LoggerChannel@2@PEB_W_K2PEAD@Z
namespace f4m_1425a7d40 {
void impl_StringUtil_SafeCopy_2(const void* source, wchar_t* dest, size_t capacity);
int impl_StringUtil_vsnwprintf(wchar_t* dest, size_t capacity, const void* format, void* args);
void impl_StringUtil_WCharToChar(char* dest, size_t destCapacity, const wchar_t* source, size_t sourceCapacity);

typedef void (*LogCallback)(int, int, const char*);
extern LogCallback bnet_Logger_s_logFct;

void bnet_Logger_vLog_2(int category, int level, const void* source, size_t prefixLength, const void* format, void* args)
{
    wchar_t wideBuffer[0x800];
    char narrowBuffer[0x800];

    impl_StringUtil_SafeCopy_2(source, wideBuffer, 0x800);
    int written = impl_StringUtil_vsnwprintf(wideBuffer + prefixLength, 0x800 - prefixLength, format, args);
    size_t length = prefixLength + written;
    if (length > 0x7fe)
        length = 0x7fe;
    wideBuffer[length] = L'\n';
    wideBuffer[length + 1] = L'\0';
    impl_StringUtil_WCharToChar(narrowBuffer, 0x800, wideBuffer, 0x800);
    bnet_Logger_s_logFct(category, level, narrowBuffer);
}
}   // namespace f4m_1425a7d40
