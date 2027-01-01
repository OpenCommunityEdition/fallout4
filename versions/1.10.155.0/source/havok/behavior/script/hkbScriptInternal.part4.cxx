#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <smmintrin.h>
#include <emmintrin.h>
#include <math.h>
#include <cmath>
#include <pshpack1.h>
#include <poppack.h>

// @f4 0x141a13570
// hkbInternal::hks_calculateFrequency   hkstimers.cpp:13
namespace f4m_141a13580 {
union LARGE_INTEGER {
  __int64 QuadPart;
};
extern "C" __declspec(dllimport) int __stdcall
QueryPerformanceCounter(LARGE_INTEGER *);
extern "C" __declspec(dllimport) int __stdcall
QueryPerformanceFrequency(LARGE_INTEGER *);
extern double hks_perf_freq;
extern int isa_available;
static inline unsigned __int64 counterTicks() {
  LARGE_INTEGER stamp;
  QueryPerformanceCounter(&stamp);
  return stamp.QuadPart;
}
static inline __int64 counterFrequency() {
  LARGE_INTEGER rate;
  QueryPerformanceFrequency(&rate);
  return rate.QuadPart;
}
namespace hkbInternal {
// src: PC_PDB_2019 0x141a13580
double hks_calculateFrequency() {
  if (hks_perf_freq != 0)
    return hks_perf_freq;
  int tmp[255];
  unsigned sum = 0;
  int i = 0;
  if (isa_available >= 2) {
    __m128i ramp = _mm_set_epi32(3, 2, 1, 0);
    __m128i scale = _mm_set1_epi32(255);
    int *p = tmp;
    for (; i < 252; i += 4, p += 4) {
      __m128i v = _mm_set1_epi32(i);
      v = _mm_add_epi32(v, ramp);
      v = _mm_mullo_epi32(v, scale);
      _mm_storeu_si128(reinterpret_cast<__m128i *>(p), v);
    }
  }
  __int64 idx = i;
  if (i < 255) {
    int val = i * 255;
    do {
      tmp[idx] = val;
      val += 255;
      ++idx;
    } while (val < 255 * 255);
  }
  for (int j = 0; j < 255; ++j)
    sum += tmp[j];
  LARGE_INTEGER now;
  QueryPerformanceCounter(&now);
  unsigned __int64 startTicks = counterTicks();
  unsigned __int64 cycles = __rdtsc();
  QueryPerformanceCounter(&now);
  while (static_cast<unsigned __int64>(now.QuadPart - startTicks) < 10) {
    for (int j = 0; j < 1000000; ++j)
      sum += tmp[((j + 10) * sum) % 255];
    QueryPerformanceCounter(&now);
  }
  unsigned __int64 endCycles = __rdtsc();
  QueryPerformanceCounter(&now);
  tmp[sum % 255] = 0;
  __int64 rate = counterFrequency();
  unsigned __int64 ticks = now.QuadPart - startTicks;
  return hks_perf_freq = (endCycles - cycles) / (double(ticks) / rate) * 0.001;
}
} // namespace hkbInternal
}   // namespace f4m_141a13580

// @f4 0x141a1cca0
// hkbInternal::hks::HashTable::resize   table.cpp:1378
namespace f4m_141a1ccb0 {
// src: PC_PDB_2019 names and layouts for the table, state, and callees.
namespace hkbInternal
{
struct lua_State;

enum HksObjectType
{
    TANY = -2,
    TNONE = -1,
    TNIL = 0,
    TBOOLEAN = 1,
    TLIGHTUSERDATA = 2,
    TNUMBER = 3,
    TSTRING = 4,
    TTABLE = 5,
    TFUNCTION = 6,
    TUSERDATA = 7,
    TTHREAD = 8,
    TIFUNCTION = 9,
    TCFUNCTION = 10,
    TUI64 = 11,
    TSTRUCT = 12,
    NUM_TYPE_OBJECTS = 14
};

// src: Reasoned names for the tagged value and its numeric payload.
struct HksObject
{
    union
    {
        uint64_t m_tagBits;
        unsigned int m_typeAndFlags;
    };
    union
    {
        uint64_t m_bits;
        float m_number;
    };


};

// src: Reasoned name for decoding the tag in a VM register.
inline HksObjectType getRegisterType(const HksObject& object)
{
    const __m128 value = _mm_loadu_ps(reinterpret_cast<const float*>(&object));
    const int tag = _mm_cvtsi128_si32(_mm_castps_si128(value));
    return static_cast<HksObjectType>(tag & 0xf);
}

int hksi_luaL_error(lua_State* s, const char* format, ...);

namespace hks
{
struct Metatable;

// src: Reasoned names for the table storage allocation classes.
enum AllocTypes
{
    Alloc_Table_Hdr = 0,
    Alloc_Table_Hash = 1,
    Alloc_Table_Array = 2,
    Alloc_CClosure = 3,
    Alloc_Closure = 4,
    Alloc_IFunction_Hdr = 5,
    Alloc_IFunction_Constants = 6,
    Alloc_IFunction_Debug_LineInfo = 7,
    Alloc_IFunction_Debug_LocalInfo = 8,
    Alloc_IFunction_Debug_UpvalInfo = 9,
    Alloc_IFunction_Instructions = 10,
    Alloc_IFunction_Children = 11,
    Alloc_ByteCodeReader_Data = 12,
    Alloc_CharacterBuffer = 13,
    Alloc_State = 14,
    Alloc_State_APIStack = 15,
    Alloc_State_CallStack = 0x10,
    Alloc_State_Globals = 0x11,
    Alloc_Upvalue = 0x12,
    Alloc_Struct_Proto_List = 0x13,
    Alloc_Struct_Instance = 0x14,
    Alloc_Serialize_MemBuffer = 0x15,
    Alloc_Serialize_StringReader = 0x16,
    Alloc_GC_VisitStack = 0x17,
    Alloc_GC_WeakStack = 0x18,
    Alloc_GC_GreyStack = 0x19,
    Alloc_GC_GreyStack_RemarkStack = 0x1a,
    Alloc_UserData = 0x1b,
    Alloc_String = 0x1c,
    Alloc_String_Table = 0x1d,
    Alloc_String_Pinner = 0x1e,
    Alloc_Script_Profiler = 0x20,
    Alloc_Dynamic_Buffer = 0x21,
    Alloc_Bytecode_Optimizer = 0x22,
    Alloc_Compiler_Preprocessor = 0x23,
    Alloc_Compiler_Func_Object = 0x24,
    Alloc_IFunction_DebugInfo = 0x25
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x8)
class GenericChunkHeader
{
    uint64_t m_flags;
};

// src: PDB 1.10.155 (base, members at their offsets, the size, 0x10)
class ChunkHeader : public GenericChunkHeader
{
    ChunkHeader* m_next;
};

// src: PDB 1.10.155 (methods release, parameter names, the size, 0x58, gaps named by their offset)
class MemoryManager
{
public:
    void release(void* unused, const unsigned __int64 size, AllocTypes AllocType);

    unsigned char unknown000[0x58];
};

// src: PDB 1.10.155 (the members used, at their offsets, the size, 0x5a8, gaps named by their offset)
struct HksGlobal
{
    MemoryManager m_memory;
    unsigned char unknown058[0x550];
};

void* getMemoryNoHeader(lua_State* s, unsigned __int64 size, AllocTypes type);

// src: PDB 1.10.155 (base, members and methods at their offsets, the size, 0x48)
struct HashTable : ChunkHeader
{
    class Node
    {
    public:
        HksObject m_key;
        HksObject m_value;
    };

    static unsigned __int64 getHashPartBytes(unsigned int count);
    static void* hashNodesToAllocation(Node* nodes, unsigned int count);

protected:
    void resize(lua_State* s, unsigned int arraySize, unsigned int hashPartElements);
    void growArray(lua_State* s, unsigned int arraySize);
    Node* hashPartAllocationToNodes(void* allocation) const;
    Node* insertNewKey(lua_State* s, const HksObject* key, const HksObject* value, int& inserted);

private:
    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;
};
}

// src: PDB 1.10.155 (base, the members used, at their offsets, the size, 0xe8, gaps named by their offset)
struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    unsigned char unknown018[0xd0];
};
}

// power-of-two sizing table bytes
extern const unsigned char s_log_2[256];

// src: Reasoned name for the base-two sizing lookup.
static inline unsigned int getHashPartLog2(unsigned int count)
{
    int shift = 0;
    while (count >= 256)
    {
        count >>= 8;
        shift += 8;
    }
    return s_log_2[count] + static_cast<unsigned int>(shift);
}

// src: PC_PDB_2019 0x141a1ccb0
void hkbInternal::hks::HashTable::resize(lua_State* s, unsigned int arraySize, unsigned int hashPartElements)
{
    HashTable* __restrict table = this; // Q14: restrict alias for the array stores, kept for the bytes. Without it the function grows from 765 to 769 bytes.
    const unsigned int oldHashSize = m_mask + 1;
    Node* oldHashPart = m_hashPart;
    const unsigned int oldArraySize = m_arraySize;

    if (arraySize > oldArraySize)
        growArray(s, arraySize);

    if (hashPartElements == 0)
    {
        m_hashPart = nullptr;
        m_mask = ~0u;
        {
            unsigned char* p = reinterpret_cast<unsigned char*>(&m_freeNode);
            *p++ = 0; *p++ = 0; *p++ = 0; *p++ = 0;
            *p++ = 0; *p++ = 0; *p++ = 0; *p++ = 0;
        }
    }
    else
    {
        const unsigned int hashBits = getHashPartLog2(hashPartElements - 1);
        const unsigned int hashSize = 1u << hashBits;
        const unsigned __int64 hashBytes = getHashPartBytes(hashSize);
        if (hashBits > 24)
            hksi_luaL_error(s, "Table overflow (hash part too big)");

        void* allocation = getMemoryNoHeader(s, hashBytes, Alloc_Table_Hash);
        memset(allocation, 0, hashBytes);
        const unsigned int mask = hashSize - 1;
        m_mask = mask;
        m_hashPart = hashPartAllocationToNodes(allocation);
        m_freeNode = m_hashPart + (mask + 1);
    }

    m_lastNode = nullptr;

    if (arraySize < oldArraySize)
    {
        HksObject* oldArrayPart = m_arrayPart;
        const size_t arrayBytes = arraySize * sizeof(HksObject);
        m_arrayPart = static_cast<HksObject*>(getMemoryNoHeader(s, arrayBytes, Alloc_Table_Array));
        m_arraySize = arraySize;
        memset(m_arrayPart, 0, arrayBytes);
        memcpy(m_arrayPart, oldArrayPart, arrayBytes);

        HksObject* element = oldArrayPart + arraySize;
        for (; arraySize < oldArraySize; ++arraySize, ++element)
        {
            if (getRegisterType(*element) != TNIL)
            {
                const uint64_t tag = element->m_tagBits;
                const uint64_t payload = element->m_bits;
                HksObject key;
                key.m_number = static_cast<float>(arraySize + 1);
                key.m_typeAndFlags = TNUMBER;
                int inserted;
                HksObject& value = insertNewKey(s, &key, nullptr, inserted)->m_value;
                value.m_tagBits = tag;
                value.m_bits = payload;
            }
        }
        s->m_global->m_memory.release(oldArrayPart, oldArraySize * sizeof(HksObject), Alloc_Table_Array);
    }

    const int lastHashIndex = static_cast<int>(oldHashSize - 1);
    ptrdiff_t hashIndex = lastHashIndex;
    if (hashIndex >= 0)
    {
        Node* entry = oldHashPart + hashIndex;
        for (; hashIndex >= 0; --entry, --hashIndex)
        {
            const Node& node = *entry;
            if (getRegisterType(node.m_value) == TNIL)
                continue;

            if (getRegisterType(node.m_key) == TNUMBER)
            {
                const float number = node.m_key.m_number;
                const int integerKey = static_cast<int>(number);
                if (static_cast<float>(integerKey) == number && integerKey > 0)
                {
                    const unsigned int newArrayIndex = static_cast<unsigned int>(integerKey - 1);
                    if (newArrayIndex < m_arraySize)
                    {
                        table->m_arrayPart[newArrayIndex].m_tagBits = node.m_value.m_tagBits;
                        table->m_arrayPart[newArrayIndex].m_bits = node.m_value.m_bits;
                        continue;
                    }
                }
            }

            HksObject kk;
            kk.m_tagBits = node.m_key.m_tagBits;
            kk.m_bits = node.m_key.m_bits;
            int inserted;
            HksObject& value = insertNewKey(s, &kk, nullptr, inserted)->m_value;
            value.m_tagBits = node.m_value.m_tagBits;
            value.m_bits = node.m_value.m_bits;
        }
    }

    if (oldHashSize != 0)
    {
        const unsigned __int64 oldHashBytes = getHashPartBytes(oldHashSize);
        void* oldAllocation = hashNodesToAllocation(oldHashPart, oldHashSize);
        s->m_global->m_memory.release(oldAllocation, oldHashBytes, Alloc_Table_Hash);
    }
}
}   // namespace f4m_141a1ccb0
