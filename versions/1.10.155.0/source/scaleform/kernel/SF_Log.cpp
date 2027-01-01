#include "f4_common.h"
#include <stdarg.h>
#include <new>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1421af8e0
// Scaleform::Log::~Log   sf_log.cpp:41
namespace f4m_1421af8f0 {
// src: PC_PDB_2019 0x1421af8f0
namespace Scaleform {
class Log;
extern "C" Log* volatile Scaleform_SF_GlobalLog;
extern "C" void Scaleform_RefCountImplCore_dtor(Log*);
class Log { public: virtual ~Log(); };
Log::~Log() { if (this == Scaleform_SF_GlobalLog) Scaleform_SF_GlobalLog = 0; Scaleform_RefCountImplCore_dtor(this); }
}
}   // namespace f4m_1421af8f0

// @f4 0x1421af910
// Scaleform::Log::DefaultLogMessageVarg   sf_log.cpp:86
namespace f4m_1421af920 {
// Empty stub: returns immediately without touching any state.
void Scaleform_Log_DefaultLogMessageVarg() {
}
}   // namespace f4m_1421af920

// @f4 0x1421af920
// Scaleform::Log::FormatLog   sf_log.cpp:65
#pragma push_macro("_TRUNCATE")
namespace f4m_1421af930 {
// The C runtime's strcpy_s and strcat_s, linked statically into the game.
int strcpy_s_f(char* dest, size_t destSize, const char* src);
int strcat_s_f(char* dest, size_t destSize, const char* src);
extern "C" int __cdecl _vsnprintf_s(char* buffer, size_t sizeOfBuffer, size_t count, const char* format, va_list argptr);

#define _TRUNCATE ((size_t)-1)

// The newline string.
extern const char DAT_142c55330[];

namespace Scaleform {

typedef size_t UPInt;
typedef __int64 SPInt;

inline char* SFstrcpy(char* dest, UPInt destsize, const char* src)
{
    strcpy_s_f(dest, destsize, src);
    return dest;
}

inline char* SFstrcat(char* dest, UPInt destsize, const char* src)
{
    strcat_s_f(dest, destsize, src);
    return dest;
}

inline int SFvsprintf(char* dest, UPInt destsize, const char* format, va_list argList)
{
    return _vsnprintf_s(dest, destsize, _TRUNCATE, format, argList);
}

enum LogMessageType {
    LogMessage_Text = 0x00000,
    LogMessage_Warning = 0x20000,
    LogMessage_Error = 0x30000,
    LogMessage_Assert = 0x40000,
    LogMessage_Report = 0x50000,
    LogMessage_Mask = 0xf0000
};

struct LogMessageId {
    LogMessageId(const LogMessageId& other) : Id(other.Id) {}

    LogMessageType GetMessageType() const { return static_cast<LogMessageType>(Id & LogMessage_Mask); }

    int Id;
};

class Log {
public:
    static void FormatLog(char* buffer, unsigned bufferSize, LogMessageId messageId, const char* fmt, va_list argList);
};

// Formats a log message into the buffer: a type prefix, the formatted text, and a newline for non-text messages.
// src: PC_PDB_2019 0x1421af930
void Log::FormatLog(char* buffer, unsigned bufferSize, LogMessageId messageId, const char* fmt, va_list argList)
{
    UPInt prefixLength = 0;
    switch (messageId.GetMessageType()) {
    case LogMessage_Text:
    case LogMessage_Report:
        buffer[0] = 0;
        break;
    case LogMessage_Warning:
        SFstrcpy(buffer, bufferSize, "Warning: ");
        prefixLength = 9;
        break;
    case LogMessage_Error:
        SFstrcpy(buffer, bufferSize, "Error: ");
        prefixLength = 7;
        break;
    case LogMessage_Assert:
        SFstrcpy(buffer, bufferSize, "Assert: ");
        prefixLength = 8;
        break;
    }

    char* textBuffer = buffer + prefixLength;
    UPInt textBufferSize = bufferSize - prefixLength;
    textBuffer[0] = 0;
    SPInt textLength;
    int result = SFvsprintf(textBuffer, textBufferSize, fmt, argList);
    if (result == -1) {
        textBuffer[textBufferSize - 1] = 0;
        textLength = textBufferSize - 1;
    } else {
        textLength = result;
    }

    if (messageId.GetMessageType() != LogMessage_Text) {
        if (prefixLength + textLength < bufferSize - 1)
            SFstrcat(buffer, bufferSize, DAT_142c55330);
    }
}

} // namespace Scaleform
}   // namespace f4m_1421af930
#pragma pop_macro("_TRUNCATE")

// @f4 0x1421afa40
// Scaleform::Log::GetDefaultLog   sf_log.cpp:125
namespace f4m_1421afa50 {
struct DefaultLogStorage
{
    uint64_t words[2];
};

extern DefaultLogStorage defaultLog_f;
extern unsigned int DAT_14657e460;
extern "C" int atexit_f(void (*cleanup)());
void GetDefaultLog_2_destroy_defaultLog();

namespace Scaleform {

class RefCountImplCore
{
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();

private:
    volatile int RefCount;
};

template <class T, int Stat>
class RefCountBase : public RefCountImplCore
{
};

class Log : public RefCountBase<Log, 2>
{
public:
    virtual ~Log();
    static Log* GetDefaultLog();
};

// src: PC_PDB_2019 0x1421afa50
Log* Log::GetDefaultLog()
{
    if ((DAT_14657e460 & 1) == 0) {
        DAT_14657e460 |= 1;
        new (&defaultLog_f) Log;
        atexit_f(GetDefaultLog_2_destroy_defaultLog);
    }
    return reinterpret_cast<Log*>(&defaultLog_f);
}

}
}   // namespace f4m_1421afa50

// @f4 0x1421afaa0
// Scaleform::Log::GetGlobalLog   sf_log.cpp:116
namespace f4m_1421afab0 {
extern void* Scaleform_SF_GlobalLog;

void* Scaleform_Log_GetGlobalLog()
{
    return Scaleform_SF_GlobalLog;
}
}   // namespace f4m_1421afab0

// @f4 0x1421afab0
// Scaleform::LogMessageId::GetMessageType   sf_log.h:117
namespace f4m_1421afac0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


int Scaleform_LogMessageId_GetMessageType(Object* apArg1)
{
    return apArg1->m0 & 0xf0000;
}
}   // namespace f4m_1421afac0

// @f4 0x1421afac0
// Scaleform::Log::LogMessageById   sf_log.cpp:56
namespace f4m_1421afad0 {
// src: PC_PDB_2019 0x1421afad0
// Logs a message by id, forwarding the variable arguments to the virtual logger.

struct LogMessageId
{
    unsigned int value;
};

struct Log
{
    virtual void v00();
    virtual void logById(const LogMessageId* id, const char* pfmt, va_list args);
    void Scaleform_Log_LogMessageById(const LogMessageId* id, const char* pfmt, ...);
};

void Log::Scaleform_Log_LogMessageById(const LogMessageId* id, const char* pfmt, ...)
{
    va_list args;
    va_start(args, pfmt);
    LogMessageId local = *id;
    this->logById(&local, pfmt, args);
}
}   // namespace f4m_1421afad0

// @f4 0x1421afaf0
// Scaleform::Log::LogMessageVarg   sf_log.cpp:51
namespace f4m_1421afb00 {
// Empty stub: returns immediately without touching any state.
void Scaleform_Log_LogMessageVarg() {
}
}   // namespace f4m_1421afb00

// @f4 0x1421afb00
// Scaleform::SFstrcat   sf_std.h:167
namespace f4m_1421afb10 {
void strcat_s_f(void*);

void* Scaleform_SFstrcat(void* apArg1)
{
    strcat_s_f(apArg1);
    return apArg1;
}
}   // namespace f4m_1421afb10

// @f4 0x1421afb20
// Scaleform::SFvsprintf   sf_std.h:316
namespace f4m_1421afb30 {
extern "C" int _vsnprintf_s(char* buffer, uint64_t size, uint64_t count, char const* format, char* args);

uint64_t Scaleform_SFvsprintf(char* buffer, uint64_t count, char const* format, char* args)
{
    buffer[0] = 0;
    int result = _vsnprintf_s(buffer, count, (uint64_t)-1, format, args);
    if (result == -1)
    {
        buffer[count - 1] = 0;
        return count - 1;
    }
    return (uint64_t)(int64_t)result;
}
}   // namespace f4m_1421afb30

// @f4 0x142c016b0
// `Scaleform::Log::GetDefaultLog'::`2'::`dynamic atexit destructor for 'defaultLog''
namespace f4m_142c016c0 {
namespace Scaleform {

class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();
};
class Log : public RefCountImplCore
{
public:
    virtual ~Log();
};

}
extern Scaleform::Log* volatile Scaleform_SF_GlobalLog;      // the global log
extern Scaleform::Log defaultLog_f;

inline Scaleform::Log::~Log()
{
    // The global log must not point to a destroyed object.
    if (this == Scaleform_SF_GlobalLog)
        Scaleform_SF_GlobalLog = 0;
}

// Exit-time destructor of the default log.
void GetDefaultLog_2_destroy_defaultLog()
{
    defaultLog_f.Log::~Log();
}
}   // namespace f4m_142c016c0
