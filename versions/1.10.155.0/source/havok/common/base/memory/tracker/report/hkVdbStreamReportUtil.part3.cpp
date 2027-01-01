#include "f4_common.h"
#include "havok_base.h"

// @f4 0x141a9d910
// _writeModuleInfo   hkvdbstreamreportutil.cpp:16
namespace f4m_141a9d920 {
extern uint64_t hkOstream_op_shift_left(uint64_t, uint64_t);

void writeModuleInfo(uint64_t argument1,uint64_t argument2)
{
  uint64_t value1;

  value1 = hkOstream_op_shift_left((uint64_t)(argument2), (uint64_t)("Module( str=r\'\'\'"));
  value1 = hkOstream_op_shift_left((uint64_t)(value1), (uint64_t)(argument1));
  hkOstream_op_shift_left((uint64_t)(value1), (uint64_t)("\'\'\' )\n"));
  return;
}
}   // namespace f4m_141a9d920

// @f4 0x141a9d950
// _writeStackTrace   hkvdbstreamreportutil.cpp:32
namespace f4m_141a9d960 {
struct Inner_141a9d960 {
    void** array;            
};

struct Context_141a9d960 {
    void* builder;           
    Inner_141a9d960* inner;  
    int32_t index;           
};

struct StringRange_141a9d960 {
    char* begin;             
    char* end;               
};

extern char DAT_142e04f38;
extern char DAT_142e04f48;
extern char DAT_142e04f54;

int hkString_lastIndexOf(char* buffer, uint8_t radix, void** values, int64_t index);
void* hkOstream_op_shift_left(void* builder, const char* text);
void* hkOstream_op_shift_left_2(void* builder, void* item);
void* op_shift_left(void* builder, const StringRange_141a9d960* range);

void writeStackTrace(char* text, Context_141a9d960* context)
{
    void** values = context->inner->array;
    int64_t index = context->index;
    void* item = values[index];

    int length = hkString_lastIndexOf(text, 10, values, index);

    StringRange_141a9d960 range;
    range.begin = text;
    range.end = text + length;

    void* builder = hkOstream_op_shift_left(context->builder, &DAT_142e04f38);
    builder = hkOstream_op_shift_left_2(builder, item);
    builder = hkOstream_op_shift_left(builder, &DAT_142e04f48);
    builder = op_shift_left(builder, &range);
    hkOstream_op_shift_left(builder, &DAT_142e04f54);

    ++context->index;
}
}   // namespace f4m_141a9d960

// @f4 0x141a9d9f0
// _writeMemorySystemStats   hkvdbstreamreportutil.cpp:42
namespace f4m_141a9da00 {
extern const char DAT_142e04f74[];

class hkOstream
{
public:
    hkOstream& operator<<(const char* text);
    int write(const char* buf, int nbytes);
};

class hkTrackerScanSnapshot
{
public:
    const char* getMemorySystemStatistics() const;
};

const char* hkString_strChr(const char* s, int c);   // hkString::strRchr

// src: PC_PDB_2019 0x141a9da00
void _writeMemorySystemStats(const hkTrackerScanSnapshot* scanSnapshot, hkOstream* stream)
{
    const char* stats = scanSnapshot->getMemorySystemStatistics();
    if (stats)
    {
        const char* eol = hkString_strChr(stats, '\n');
        while (eol)
        {
            *stream << "Statistics( str='";
            stream->write(stats, (int)(eol - stats));
            *stream << DAT_142e04f74;
            stats = eol + 1;
            eol = hkString_strChr(stats, '\n');
        }
    }
}
}   // namespace f4m_141a9da00
