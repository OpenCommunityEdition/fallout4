#include "f4_common.h"


// 1.10.163: 0x1425a7430
namespace f4m_1425a7430 {
// FUN_1425a7430: 289 bytes.
// src: reasoned -- logger helper in the f4blk_1425a0000_gs.cpp unit.

extern "C" {
    extern void* DAT_1465a22c8;
    extern char const DAT_143041e40[];
    size_t FUN_14259b740(char const* text);
    void FUN_1425a75e0(void* dst, char const* text, size_t length);
    char* FUN_1425a7700(int level);
    void FUN_1425a7960(void* dst, char const* format, wchar_t const* a, wchar_t const* b);
    void FUN_1425a7d40(int level, int severity, wchar_t const* text, size_t length,
                       void* arg5, void* arg6);
}

typedef struct {
    void* m_ptr;
    size_t m_length;
    wchar_t m_buffer[40];
} FixedString;

typedef struct {
    FixedString first;
    FixedString second;
    FixedString joined;
    char reserved[128];
} LogStrings;

// src: reasoned
void FUN_1425a7430(int level, int severity, char const* text, void* arg5, void* arg6)
{
    LogStrings ls;

    if (DAT_1465a22c8 == 0)
        return;

    ls.first.m_length = 0;
    ls.first.m_buffer[0] = 0;
    FUN_1425a75e0(&ls.first, text, FUN_14259b740(text) + 1);

    char* levelName = FUN_1425a7700(level);
    ls.second.m_length = 0;
    ls.second.m_buffer[0] = 0;
    FUN_1425a75e0(&ls.second, levelName, FUN_14259b740(levelName) + 1);

    ls.joined.m_length = 0;
    ls.joined.m_buffer[0] = 0;
    FUN_1425a7960(&ls.joined, DAT_143041e40, ls.first.m_buffer, ls.second.m_buffer);

    FUN_1425a7d40(level, severity, ls.joined.m_buffer, ls.joined.m_length, arg5, arg6);
}
}   // namespace f4m_1425a7430

// 1.10.163: 0x1425a75e0
namespace f4m_1425a75e0 {
// src: PC_PDB_2019 (callee symbols and argument roles)

struct Output_1425a75e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
};

struct FixedString_1425a71c0
{
    uint64_t unk00;
    uint64_t unk08;
    char buffer[0x28];

    void Append(const char* src, uint64_t len);
};

namespace bnet
{
enum LoggerSeverity
{
    LOG_SEV_NONE = 0,
    LOG_SEV_ERROR = 4
};

class BdkMemoryLogT;

class Logger
{
public:
    template <class T>
    static void Log(LoggerSeverity severity, const char* format, ...);
};
}

extern "C" uint64_t DAT_1465a22c8;
extern "C" int DAT_1438b09d4;
extern "C" int DAT_1438b09d8;
extern "C" char DAT_143041ea0[];
extern "C" char DAT_143041e60[];
extern "C" char DAT_143041ee0[];

uint64_t Convert(wchar_t* out, uint64_t capacity, const char* src, uint64_t len);
extern "C" void FUN_1425a7a00(Output_1425a75e0* output, uint64_t value);

static void ReportFailure(int64_t result, const char* shortFormat, const char* buffer)
{
    if (DAT_1438b09d8 >= 1)
        bnet::Logger::Log<bnet::BdkMemoryLogT>((bnet::LoggerSeverity)(result + 6),
            DAT_143041e60, buffer);
    else
        bnet::Logger::Log<bnet::BdkMemoryLogT>((bnet::LoggerSeverity)(result + 6),
            shortFormat);
}

void FUN_1425a75e0(Output_1425a75e0* output, const char* source, uint64_t length)
{
    output->unk08 = 0;
    output->unk10 = 0;

    if (length == 0)
        return;

    FixedString_1425a71c0 context;
    context.unk08 = 0;
    context.buffer[0] = 0;
    context.Append(source, length);

    uint64_t value = Convert(nullptr, 0, context.buffer, length);
    if (value == -1)
    {
        if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 5)
            ReportFailure(value, DAT_143041ea0, context.buffer);
    }
    else
    {
        FUN_1425a7a00(output, value);
        uint64_t next = Convert((wchar_t*)&output->unk10, value + 1, context.buffer, length);
        if (next == -1)
        {
            if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 5)
                ReportFailure(next, DAT_143041ee0, context.buffer);
        }
    }
}
}   // namespace f4m_1425a75e0
