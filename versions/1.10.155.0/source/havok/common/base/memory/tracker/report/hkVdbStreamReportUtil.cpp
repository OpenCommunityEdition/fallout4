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

// @f4 0x141a9db30
// hkPointerMap<hkTrackerScanSnapshot::Block const *,int,hkContainerHeapAllocator>::~hkPointerMap<hkTrackerScanSnapshot::Block const *,int,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_141a9db40 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_141a9db40

// @f4 0x141a9db60
// hkPointerMap<hkTrackerTypeTreeNode const *,int,hkContainerHeapAllocator>::~hkPointerMap<hkTrackerTypeTreeNode const *,int,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_141a9db70 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor_2(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_141a9db70

// @f4 0x141a9dbe0
// hkPointerMap<hkTrackerTypeTreeNode const *,int,hkContainerHeapAllocator>::get   hkpointermap.h:191
namespace f4m_141a9dbf0 {
typedef unsigned __int64 hkUlong;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    bool operator==(hkResultEnum e) const { return m_enum == e; }

    hkResultEnum m_enum;
};

struct hkContainerHeapAllocator;

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkResult get(KEY key, VAL* out) const;

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x141a9dbf0
    hkResult get(K key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

class hkTrackerTypeTreeNode;

typedef const hkTrackerTypeTreeNode* ConstNodePtr;

template hkResult hkPointerMap<ConstNodePtr, int, hkContainerHeapAllocator>::get(ConstNodePtr key, int* out) const;
}   // namespace f4m_141a9dbf0
