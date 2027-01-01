#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include <ctype.h>

// @f4 0x141a18df0
// hkbInternal::hks::dlmalloc::sys_trim   hks_dlmalloc.cpp:3089
namespace f4m_141a18e00 {
namespace hkbInternal
{
    namespace hks
    {
        namespace dlmalloc
        {
            // src: dlmalloc 2.8.4 (malloc_segment; offsets from the game code)
            struct malloc_segment
            {
                char* base;               // 0x00
                size_t size;              // 0x08
                malloc_segment* next;     // 0x10
                unsigned int sflags;      // 0x18
            };

            // src: dlmalloc 2.8.4 (malloc_state, the fields this function uses; offsets from the game code)
            struct malloc_state
            {
                char cData00[0x10];
                size_t topsize;           // 0x10
                char cData18[0x28 - 0x18];
                char* top;                // 0x28
                size_t trim_check;        // 0x30
                char cData38[0x358 - 0x38];
                size_t footprint;         // 0x358
                char cData360[0x370 - 0x360];
                malloc_segment seg;       // 0x370
            };

            // src: dlmalloc 2.8.4 (malloc_params)
            struct malloc_params
            {
                volatile size_t magic;    // 0x00 (volatile as declared in malloc-2.8.4.c:2477)
                size_t page_size;         // 0x08
                size_t granularity;       // 0x10
                size_t mmap_threshold;    // 0x18
                size_t trim_threshold;    // 0x20
            };

            int hks_unmap(malloc_state* m, void* ptr, size_t size);
            size_t release_unused_segments(malloc_state* m);
        }
    }
}

using hkbInternal::hks::dlmalloc::malloc_state;
using hkbInternal::hks::dlmalloc::malloc_segment;

extern hkbInternal::hks::dlmalloc::malloc_params mparams_f;   // hkbInternal::hks::dlmalloc::mparams (file-static)

int hks_dlmalloc_init_mparams();   // hkbInternal::hks::dlmalloc::init_mparams (file-static)
void hks_dlmalloc_init_top(malloc_state* m, char* p, size_t psize);   // hkbInternal::hks::dlmalloc::init_top (file-static)

// hkbInternal::hks::dlmalloc::segment_holding (file-static): the segment that holds an address, or 0.
static malloc_segment* hks_dlmalloc_segment_holding(malloc_state* m, char* addr)
{
    malloc_segment* sp = &m->seg;
    for (;;)
    {
        if (addr >= sp->base && addr < sp->base + sp->size)
            return sp;
        if ((sp = sp->next) == 0)
            return 0;
    }
}

// hkbInternal::hks::dlmalloc::has_segment_link (file-static): whether a segment holds the list's own link (then it cannot be released).
static int hks_dlmalloc_has_segment_link(malloc_state* m, malloc_segment* ss)
{
    malloc_segment* sp = &m->seg;
    for (;;)
    {
        if ((char*)sp >= ss->base && (char*)sp < ss->base + ss->size)
            return 1;
        if ((sp = sp->next) == 0)
            return 0;
    }
}

// hkbInternal::hks::dlmalloc::sys_trim (dlmalloc's): gives unused memory at the top back to the system. It is
// file-static in the game, so it carries no decorated name and keeps its placeholder name here.
// src: PC_PDB_2019 0x141a18e00
int hks_dlmalloc_sys_trim(malloc_state* m, size_t pad)
{
    size_t released = 0;
    (void)(mparams_f.magic != 0 || hks_dlmalloc_init_mparams());
    if (pad < (size_t)-128 && m->top != 0)
    {
        pad += 0x48;
        if (m->topsize > pad)
        {
            size_t unit = mparams_f.granularity;
            size_t extra = ((m->topsize - pad + (unit - 1)) / unit - 1) * unit;
            malloc_segment* sp = hks_dlmalloc_segment_holding(m, m->top);
            if (!(sp->sflags & 8))
            {
                if (sp->sflags & 1)
                {
                    if (sp->size >= extra && !hks_dlmalloc_has_segment_link(m, sp))
                    {
                        size_t newsize = sp->size - extra;
                        if (hkbInternal::hks::dlmalloc::hks_unmap(m, sp->base + newsize, extra) == 0)
                            released = extra;
                    }
                }
                if (released != 0)
                {
                    sp->size -= released;
                    m->footprint -= released;
                    hks_dlmalloc_init_top(m, m->top, m->topsize - released);
                }
            }
        }
        released += hkbInternal::hks::dlmalloc::release_unused_segments(m);
        if (released == 0 && m->topsize > m->trim_check)
            m->trim_check = (size_t)-1;
    }
    return (released != 0) ? 1 : 0;
}
}   // namespace f4m_141a18e00

// @f4 0x141a1c630
// hkbInternal::hks::HashTable::insertNewKey   table.cpp:1078
namespace f4m_141a1c640 {
namespace hkbInternal
{
// src: PC_PDB_2019 hkbInternal::HksValue
union HksValue
{
    float number;
    void* ptr;
};

// src: PC_PDB_2019 hkbInternal::HksObject
struct HksObject
{
    unsigned int t;
    HksValue v;
};

struct lua_State;

namespace hks
{
// src: PC_PDB_2019 hkbInternal::hks::GenericChunkHeader
class GenericChunkHeader
{
  public:
    uint64_t m_flags;
    uint64_t m_next;
};

// src: PC_PDB_2019 hkbInternal::hks::GarbageCollector
class GarbageCollector
{
  public:
    void saveTableValue(const HksObject* apValue);
    void clearTableValue();
    void writeBarrier(const GenericChunkHeader* apChunk, const HksObject* apObject);
    void barrier(const GenericChunkHeader* apChunk, const HksObject* apObject)
    {
        if (m_phase == 1)
            writeBarrier(apChunk, apObject);
    }

    char m_header[0x60];
    int m_phase;
};

// src: PC_PDB_2019 hkbInternal::hks::HksGlobal
struct HksGlobal
{
    char m_header[0x58];
    GarbageCollector m_collector;
};

unsigned int HASH_HKS_OBJECT(unsigned int auiMask, const HksObject* apObject);
}
}

inline int HksTypeOf(hkbInternal::HksObject aObject) { return aObject.t & 0xf; }

// Hashes an integer key.
static unsigned int hkbInternal_hks_HASH_INTEGER(unsigned int auiMask, int aiValue)
{
    return auiMask & aiValue;
}

// Hashes a number key by its integer value.
static unsigned int hkbInternal_hks_HASH_NUMBER(unsigned int auiMask, float afValue)
{
    return hkbInternal_hks_HASH_INTEGER(auiMask, static_cast<int>(afValue));
}

// Hashes a reference key by address.
static unsigned int hkbInternal_hks_GENERIC_HASH(unsigned int auiMask, const void* apValue)
{
    return static_cast<unsigned int>(reinterpret_cast<uint64_t>(apValue) >> 3) * 0x9e3779b1 & auiMask;
}

// Hashes a string key by address.
static unsigned int hkbInternal_hks_STRING_HASH(unsigned int auiMask, const void* apValue)
{
    uint64_t p = reinterpret_cast<uint64_t>(apValue);
    return static_cast<unsigned int>((((p >> 3) ^ p) >> 5 ^ p) & auiMask);
}

// src: PC_PDB_2019 hkbInternal::hks::HASH_HKS_OBJECT
unsigned int hkbInternal::hks::HASH_HKS_OBJECT(unsigned int auiMask, const HksObject* apObject)
{
    switch (apObject->t & 0xf)
    {
    case 3:
        return hkbInternal_hks_HASH_NUMBER(auiMask, apObject->v.number);
    case 4:
        return hkbInternal_hks_STRING_HASH(auiMask, apObject->v.ptr);
    default:
        return hkbInternal_hks_GENERIC_HASH(auiMask, apObject->v.ptr);
    }
}

// Hashes a key held by value.
static unsigned int hkbInternal_hks_HASH_HKS_REGISTER(unsigned int auiMask, hkbInternal::HksObject aObject)
{
    switch (HksTypeOf(aObject))
    {
    case 3:
        return hkbInternal_hks_HASH_NUMBER(auiMask, aObject.v.number);
    case 4:
        return hkbInternal_hks_STRING_HASH(auiMask, aObject.v.ptr);
    default:
        return hkbInternal_hks_GENERIC_HASH(auiMask, aObject.v.ptr);
    }
}

namespace hkbInternal
{
namespace hks
{

struct Metatable;

// src: PC_PDB_2019 hkbInternal::hks::HashTable
class HashTable : public GenericChunkHeader
{
  public:
    // src: PC_PDB_2019 hkbInternal::hks::HashTable::Node
    class Node
    {
      public:
        HksObject m_key;
        HksObject m_value;
    };

  protected:
    Node* insertNewKey(lua_State* s, const HksObject* key, const HksObject* value, int& arrayPos);
    Node* findFreePlace();
    void doRehash(lua_State* s, const HksObject* key);

    // The collision chain and the insertion-order links are kept in three pointer arrays laid out in front of the hash
    // part, from the nearest: the chain, the previous node and the next node.
    Node* getNextNodeInChain(const Node* apNode) { return *(reinterpret_cast<Node**>(m_hashPart) - ((apNode - m_hashPart) + 1)); }
    void setNextNodeInChain(const Node* apNode, Node* apNext) { *(reinterpret_cast<Node**>(m_hashPart) - ((apNode - m_hashPart) + 1)) = apNext; }
    Node* getPrevIterNode(const Node* apNode) { return (reinterpret_cast<Node**>(m_hashPart) - ((m_mask + 1) + (apNode - m_hashPart)))[-1]; }
    void setPrevIterNode(const Node* apNode, Node* apPrev) { (reinterpret_cast<Node**>(m_hashPart) - ((m_mask + 1) + (apNode - m_hashPart)))[-1] = apPrev; }
    Node* getNextIterNode(const Node* apNode) { return (reinterpret_cast<Node**>(m_hashPart) - ((m_mask * 2 + 2) + (apNode - m_hashPart)))[-1]; }
    void setNextIterNode(const Node* apNode, Node* apNext) { (reinterpret_cast<Node**>(m_hashPart) - ((m_mask * 2 + 2) + (apNode - m_hashPart)))[-1] = apNext; }

  public:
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

// src: PC_PDB_2019 hkbInternal::lua_State
struct lua_State
{
    char m_header[0x10];
    hks::HksGlobal* m_global;
};
}

using namespace hkbInternal;
using namespace hkbInternal::hks;

// The shared nil value.
extern HksObject hkbInternal_hks_NilValue;

// src: PC_PDB_2019 hkbInternal::hks::HashTable::insertNewKey
HashTable::Node* HashTable::insertNewKey(lua_State* s, const HksObject* key, const HksObject* value, int& arrayPos)
{
    for (;;)
    {
        // Q14: the hash part is read once for the main position and again for the test below.
        Node* hashPart = m_hashPart;
        Node* mp = hashPart ? &hashPart[HASH_HKS_OBJECT(m_mask, key)] : 0;
        if (!m_hashPart || HksTypeOf(mp->m_key) != 0)
        {
            Node* n = findFreePlace();
            if (!n)
            {
                s->m_global->m_collector.saveTableValue(value);
                doRehash(s, key);
                s->m_global->m_collector.clearTableValue();
                if ((key->t & 0xf) == 3)
                {
                    int k = static_cast<int>(key->v.number);
                    if (static_cast<float>(k) == key->v.number && k > 0 && static_cast<unsigned int>(k - 1) < m_arraySize)
                    {
                        arrayPos = k - 1;
                        return 0;
                    }
                }
                continue;
            }

            Node* othern = &m_hashPart[hkbInternal_hks_HASH_HKS_REGISTER(m_mask, mp->m_key)];
            if (othern != mp)
            {
                while (getNextNodeInChain(othern) != mp)
                    othern = getNextNodeInChain(othern);
                setNextNodeInChain(othern, n);
                *n = *mp;
                setNextNodeInChain(n, getNextNodeInChain(mp));

                Node* pPrev = getPrevIterNode(mp);
                Node* pNext = getNextIterNode(mp);
                setPrevIterNode(n, pPrev);
                setNextIterNode(n, pNext);
                if (pPrev)
                    setNextIterNode(pPrev, n);
                if (pNext)
                    setPrevIterNode(pNext, n);
                if (m_lastNode == mp)
                    m_lastNode = n;
                setPrevIterNode(mp, 0);
                setNextIterNode(mp, 0);

                if (n < mp && HksTypeOf(n->m_value) != 0)
                {
                    HksObject key_object = n->m_key;
                    HksObject val_object = n->m_value;
                    s->m_global->m_collector.barrier(this, &key_object);
                    s->m_global->m_collector.barrier(this, &val_object);
                }
                setNextNodeInChain(mp, 0);
                mp->m_value = hkbInternal_hks_NilValue;
            }
            else
            {
                setNextNodeInChain(n, getNextNodeInChain(mp));
                setNextNodeInChain(mp, n);
                mp = n;
            }
        }

        // Q14: the key is copied through a local.
        HksObject newKey = *key;
        mp->m_key = newKey;
        if (m_lastNode)
        {
            setPrevIterNode(mp, m_lastNode);
            setNextIterNode(m_lastNode, mp);
        }
        m_lastNode = mp;
        return mp;
    }
}
}   // namespace f4m_141a1c640

// @f4 0x141a1ca90
// hkbInternal::hks::HashTable::doRehash   table.cpp:1320
namespace f4m_141a1caa0 {
// src: reasoned name (hks log2 table: ceil(log2(x + 1)) of one byte)
extern const unsigned char s_log_2[256];

namespace hkbInternal
{
// src: PC_PDB_2019 (hkbInternal::HksObject, 16 bytes: the type tag and the value)
struct HksObject
{
    unsigned int t;
    union
    {
        void* ptr;
        float number;
        int boolean;
        unsigned __int64 native;
    } v;
};

namespace hks
{
// src: reasoned name (the low four bits of the tag are the basic type)
enum
{
    TNIL = 0,
    TNUMBER = 3
};

// src: reasoned name (basic type of a value, read from a copy)
// Q14: the object is taken by value: the game copies all 16 bytes (movups) before reading the tag.
inline unsigned int getBasicType(HksObject obj)
{
    return obj.t & 0xf;
}

struct Metatable;
struct HashTable;
struct HksGlobal;

// src: PC_PDB_2019 (hkbInternal::hks::ChunkHeader)
struct ChunkHeader
{
    unsigned __int64 m_flags;
    ChunkHeader* m_next;
};

// src: PC_PDB_2019 name (hkbInternal::hks::GarbageCollector); only the phase is laid out
class GarbageCollector
{
public:
    void tableRehashBarrier(HashTable* t);

    unsigned char unknown000[0x60];
    int m_gcPhase;   // +0x60 (reasoned name: 1 while tables are being marked)
};

// src: reasoned layout (the global state holds the collector at +0x58)
struct HksGlobal
{
    unsigned char unknown000[0x58];
    GarbageCollector m_collector;
};
}

// src: PC_PDB_2019 name (hkbInternal::lua_State); only the global pointer is laid out
struct lua_State : public hks::ChunkHeader
{
    hks::HksGlobal* m_global;   // +0x10
};

namespace hks
{
// src: PC_PDB_2019 (hkbInternal::hks::HashTable, 0x48)
struct HashTable : public ChunkHeader
{
    // src: reasoned name (a hash node: key, then value)
    struct Node
    {
        HksObject m_key;
        HksObject m_value;
    };

    bool isUsedForReffing(lua_State* s) const;

protected:
    void doRehash(lua_State* s, const HksObject* key);
    void resize(lua_State* s, unsigned int arraySize, unsigned int hashSize);
    unsigned int computeNewArraySize(unsigned int* const slicedIntCount, unsigned int& arraySize);
    inline unsigned int countArrayKeys(unsigned int* const slicedIntCount);
    inline void countHashKeys(unsigned int* const slicedIntCount, unsigned int& pintKeyCount, unsigned int& pkeyCount);

public:
    Metatable* m_meta;          // 0x10
    unsigned int m_version;     // 0x18
    unsigned int m_mask;        // 0x1c
    Node* m_hashPart;           // 0x20
    HksObject* m_arrayPart;     // 0x28
    unsigned int m_arraySize;   // 0x30
    Node* m_freeNode;           // 0x38
    Node* m_lastNode;           // 0x40
};

// src: reasoned name (hks toIntIndex 0x141a36d30: the array index a number key stands for, else -1; matches the kept copy)
// @f4-second-body 0x141a36d30
static int hkbInternal_hks_toIntIndex(const HksObject* key)
{
    if ((key->t & 0xf) == TNUMBER)
    {
        int k = static_cast<int>(key->v.number);
        if (static_cast<float>(k) == key->v.number)
            return k;
    }
    return -1;
}

// src: reasoned name (ceil(log2(x)) through the byte table, as Lua's ceillog2)
inline unsigned int ceilLog2(unsigned int x)
{
    x--;
    int l = 0;
    while (x >= 256)
    {
        l += 8;
        x >>= 8;
    }
    return l + s_log_2[x];
}

// src: PC_PDB_2019 name hkbInternal::hks::updateIntegerCounts (0x141a36da0); a function of this unit, defined with its
// body (matches the kept copy) so the caller sees its register use; named by address because the checker refuses a
// second non-inline definition under the map name
// Q14: file static: only then does VS2012 use its register footprint at the call in countHashKeys as the game's code
// does (an external definition under the map name leaves 41 rows)
// @f4-second-body 0x141a36da0
static bool hkbInternal_hks_updateIntegerCounts(const HksObject* key, int* slicedIntCount)
{
    int k = hkbInternal_hks_toIntIndex(key);
    if (k > 0 && k <= 0x1000000)
    {
        slicedIntCount[ceilLog2(k)]++;
        return true;
    }
    return false;
}

// src: PC_PDB_2019 name (HashTable::countArrayKeys, kept copy 0x141a4d590): Lua's numusearray
inline unsigned int HashTable::countArrayKeys(unsigned int* const slicedIntCount)
{
    unsigned int arrayKeyCount = 0;
    unsigned int i = 1;
    unsigned int lg = 0;
    for (unsigned int ttlg = 1; lg < 24; ++lg, ttlg *= 2)
    {
        unsigned int lc = 0;
        unsigned int lim = ttlg;
        if (lim > m_arraySize)
        {
            lim = m_arraySize;
            if (i > lim)
                break;
        }
        for (; i <= lim; ++i)
        {
            if (getBasicType(m_arrayPart[i - 1]) != TNIL)
                ++lc;
        }
        slicedIntCount[lg] += lc;
        arrayKeyCount += lc;
    }
    return arrayKeyCount;
}

// src: PC_PDB_2019 name (HashTable::countHashKeys, kept copy 0x141a4d630; body as its verified source)
inline void HashTable::countHashKeys(unsigned int* const slicedIntCount, unsigned int& pintKeyCount, unsigned int& pkeyCount)
{
    unsigned int keyCount = 0;
    unsigned int intKeyCount = 0;
    unsigned int i = m_mask + 1;
    // Q14: the node is indexed at each use (as in the verified kept copy)
    while (i--)
    {
        if (getBasicType(m_hashPart[i].m_value) != TNIL)
        {
            if (getBasicType(m_hashPart[i].m_key) == TNUMBER)
            {
                HksObject object = m_hashPart[i].m_key;
                // the PDB declares the counts unsigned here and int in updateIntegerCounts
                if (hkbInternal_hks_updateIntegerCounts(&object, reinterpret_cast<int*>(slicedIntCount)))
                    ++intKeyCount;
            }
            ++keyCount;
        }
    }
    pintKeyCount = intKeyCount;
    pkeyCount = keyCount;
}

// @f4-second-body 0x141a1cfc0
unsigned int HashTable::computeNewArraySize(unsigned int* const slicedIntCount, unsigned int& arraySize)
{
    unsigned int a = 0;
    unsigned int na = 0;
    unsigned int n = 0;
    unsigned int i;
    unsigned int twotoi;
    for (i = 0, twotoi = 1; twotoi / 2 < arraySize; i++, twotoi *= 2)
    {
        if (slicedIntCount[i] > 0)
        {
            a += slicedIntCount[i];
            if (a > twotoi / 2)
            {
                n = twotoi;
                na = a;
            }
        }
        if (a == arraySize)
            break;
    }
    arraySize = n;
    return na;
}

// src: PC_PDB_2019 0x141a1caa0
void HashTable::doRehash(lua_State* s, const HksObject* key)
{
    if (!isUsedForReffing(s))
    {
        unsigned int slicedIntCount[25];
        memset(slicedIntCount, 0, sizeof(slicedIntCount));
        unsigned int arraySize = countArrayKeys(slicedIntCount);
        unsigned int totalKeys = arraySize;
        unsigned int intKeyCount;
        unsigned int keyCount;
        countHashKeys(slicedIntCount, intKeyCount, keyCount);
        arraySize += intKeyCount;
        totalKeys += keyCount;
        if (hkbInternal_hks_updateIntegerCounts(key, reinterpret_cast<int*>(slicedIntCount)))
            ++arraySize;
        ++totalKeys;
        const unsigned int newArraySize = computeNewArraySize(slicedIntCount, arraySize);
        resize(s, arraySize, totalKeys - newArraySize);
    }
    else
    {
        resize(s, m_arraySize, m_mask + 2);
    }
    GarbageCollector& gc = s->m_global->m_collector;
    if (gc.m_gcPhase == 1)
        gc.tableRehashBarrier(this);
}
}
}
}   // namespace f4m_141a1caa0

// @f4 0x141a36d90
// hkbInternal::hks::updateIntegerCounts   table.cpp:224
namespace f4m_141a36da0 {
extern const unsigned char s_log_2[256];   // hks log2 table: ceil(log2(x + 1)) of one byte

namespace hkbInternal
{
namespace hks
{
class InternString;
class HashTable;
}

struct HksObject
{
    unsigned int t;
    union Value
    {
        void* ptr;
        hks::InternString* str;
        hks::HashTable* table;
        float number;
        bool boolean;
    } v;
};

namespace hks
{
enum
{
    TNUMBER = 3
};

// hkbInternal::hks toIntIndex (0x141a36d30): the array index a number key stands for, else -1
static int hkbInternal_hks_toIntIndex(const HksObject* key)
{
    if ((key->t & 0xf) == TNUMBER)
    {
        int k = static_cast<int>(key->v.number);
        if (static_cast<float>(k) == key->v.number)
            return k;
    }
    return -1;
}

inline unsigned int ceilLog2(unsigned int x)
{
    x--;
    int l = 0;
    while (x >= 256)
    {
        l += 8;
        x >>= 8;
    }
    return l + s_log_2[x];
}

// src: PC_PDB_2019 0x141a36da0
bool updateIntegerCounts(const HksObject* key, int* slicedIntCount)
{
    int k = hkbInternal_hks_toIntIndex(key);
    if (0 < k && k <= 0x1000000)
    {
        slicedIntCount[ceilLog2(k)]++;
        return true;
    }
    return false;
}
}
}
}   // namespace f4m_141a36da0

// @f4 0x141a3a250
// hkbInternal::hks::debug_inspect   lib-debug.cpp:733
namespace f4m_141a3a260 {

extern const char DAT_142ce31d8[];
extern const char DAT_142c9d260[];
extern const char DAT_142c4bb83[];
extern const char DAT_142c50118[];
extern const char DAT_142dfb6bc[];
extern const char DAT_142c4c18c[];
extern const char DAT_142c4c16c[];
extern const char DAT_142c55330[];

namespace hkbInternal
{
	struct lua_State;

	struct hksInstruction
	{
		unsigned int code;
	};

	namespace hks
	{
		struct HashTable;
		struct HksClosure;
		struct Method;
		struct HkStack;
	}

	union HksValue
	{
		hks::HksClosure* closure;
		hks::HashTable* table;
		void* ptr;
		float number;
		unsigned int native;
		int boolean;
	};

	struct HksObject
	{
		unsigned int t;
		HksValue v;
	};

	namespace hks
	{
		struct ApiStack
		{
			HksObject* top;
			HksObject* base;
			HksObject* alloc_top;
			HksObject* bottom;
		};

		class CallStack
		{
		public:
			struct ActivationRecord;

			ActivationRecord* m_records;
			ActivationRecord* m_lastrecord;
			ActivationRecord* m_current;
			const hksInstruction* m_current_lua_pc;
			const hksInstruction* m_hook_return_addr;
			int m_hook_level;

			void growApiStack(lua_State* s, int extra);
		};

		struct ChunkHeader
		{
			uint64_t m_header0;
			uint64_t m_header8;
		};

		struct Method : public ChunkHeader
		{
			template <class T> struct Array
			{
				unsigned int size;
				T* data;
			};

			struct DebugInfo
			{
				unsigned int line_defined;
				unsigned int last_line_defined;
				Array<unsigned int> lineInfo;
			};

			unsigned short num_upvals;
			unsigned short m_numRegisters;
			unsigned char num_params;
			unsigned char m_flags;
			Array<const hksInstruction> instructions;
			Array<HksObject> constants;
			Array<Method*> children;
			DebugInfo* m_debug;
		};

		struct HksClosure : public ChunkHeader
		{
			Method* m_method;
		};

		struct HksOpcodeDesc
		{
			int unk00;
			int opMode;
			int flag;
			int modeB;
			int modeC;
			int unk14;
			const char* name;
			uint64_t unk20;
			uint64_t unk28;
		};
	}

	struct lua_State : public hks::ChunkHeader
	{
		uint64_t unk10;
		hks::CallStack m_callStack;
		hks::ApiStack m_apistack;
		uint64_t unk68;
		uint64_t unk70;
		hks::HashTable* m_global;
	};

	void hksi_luaL_checktype(lua_State* s, int narg, int t);
	int hksi_luaL_error(lua_State* s, const char* fmt, ...);
	const char* hksi_luaL_optlstring(lua_State* s, int narg, const char* def, unsigned __int64* len);
	void hksi_lua_createtable(lua_State* s, int narr, int nrec);
	void hks_obj_rawseti(lua_State* s, const HksObject* tbl, int key, const HksObject* value);
	void hksi_lua_call(lua_State* s, int nargs, int nresults);
	void hksi_hksL_checktable(lua_State* s, int narg);
	void hksi_lua_pushlstring(lua_State* s, const char* str, unsigned __int64 len);
	const char* hksi_lua_pushfstring(lua_State* s, const char* fmt, ...);
	void hksi_lua_concat(lua_State* s, int n);
	void hksi_lua_setfield(lua_State* s, int idx, const char* k);
	void hksi_hks_pushnamedcclosure(lua_State* s, int (*func)(lua_State*), int n, const char* functionName, int treatClosureAsFuncForProf);

	// hkbInternal::hks_obj_topointer
	const void* hkbInternal_hks_obj_topointer(const HksObject* obj);

	namespace hks
	{
		HksClosure* createHksClosure(lua_State* s, Method* method, HashTable* globals);
		void inspectPrintRK(lua_State* s, HkStack* m, unsigned int v, unsigned __int64* sc);
		int debug_inspect(lua_State* s);
	}
}

extern const char DAT_142df36e0[];
extern const char DAT_142db89f4[];

namespace hkbInternal
{
	namespace hks
	{
		struct InternString
		{
			uint64_t m_header0;
			uint64_t m_lengthbits;
			uint32_t m_hash;
			char m_data[4];
		};
	}

	const char* hks_obj_tolstring(lua_State* s, HksObject* o, unsigned __int64* len);
}

// Q14: stand-in body of the same-unit callee that prints one constant
void hkbInternal_hks_inspectPrintConstant(hkbInternal::lua_State* s, hkbInternal::HksObject k, unsigned __int64* sc)
{
	using namespace hkbInternal;
	unsigned int type = k.t & 0xf;
	if (type == 0)
	{
		hksi_lua_pushlstring(s, DAT_142df36e0, 3);
		++*sc;
	}
	else if (type == 3)
	{
		HksObject* top = s->m_apistack.top;
		top->v.native = k.v.native;
		top->t = 3;
		s->m_apistack.top = top + 1;
		if (top >= s->m_apistack.base)
			hks_obj_tolstring(s, top, 0);
		++*sc;
	}
	else if (type == 4)
	{
		hks::InternString* str = (hks::InternString*)k.v.ptr;
		if ((str->m_lengthbits & 0x3fffffffffffffffull) <= 8)
		{
			hksi_lua_pushfstring(s, "'%s'", str->m_data);
			++*sc;
		}
		else
		{
			hksi_lua_pushlstring(s, DAT_142db89f4, 1);
			++*sc;
			hksi_lua_pushlstring(s, ((hks::InternString*)k.v.ptr)->m_data, 8);
			++*sc;
			hksi_lua_pushlstring(s, "...'", 4);
			++*sc;
		}
	}
	else if (type == 1)
	{
		if (k.v.boolean)
			hksi_lua_pushlstring(s, "true", 4);
		else
			hksi_lua_pushlstring(s, "false", 5);
		++*sc;
	}
	else if (type == 2)
	{
		hksi_lua_pushfstring(s, "LightUserData: %x", k.v.ptr);
	}
}

// Q14: stand-in body of the same-unit callee hkbInternal::hks::inspectPrintKBx
void hkbInternal_hks_inspectPrintKBx(hkbInternal::lua_State* s, hkbInternal::hks::Method* m, unsigned int v, unsigned __int64* sc)
{
	hkbInternal::hksi_lua_pushfstring(s, ", K(%d)#", v);
	++*sc;
	hkbInternal_hks_inspectPrintConstant(s, m->constants.data[v], sc);
}

namespace hkbInternal { namespace hks {
	struct HkStack : public ChunkHeader
	{
		uint64_t unk10;
		uint64_t unk18;
		uint64_t unk20;
		uint64_t unk28;
		HksObject* constants;
	};

	// Q14: stand-in body of the same-unit callee
	void inspectPrintRK(lua_State* s, HkStack* m, unsigned int v, unsigned __int64* sc)
	{
		hksi_lua_pushlstring(s, ", ", 2);
		++*sc;
		if (v >= 0x100)
		{
			hksi_lua_pushfstring(s, "K(%d)#", v & 0xff);
			++*sc;
			hkbInternal_hks_inspectPrintConstant(s, m->constants[v & 0xff], sc);
		}
		else
		{
			hksi_lua_pushfstring(s, "R(%d)", v);
			++*sc;
		}
	}
}}

extern const hkbInternal::hks::HksOpcodeDesc hkbInternal_hks_s_opcodeDesc[];

namespace hkbInternal { namespace hks {

	// Q14: instruction field accessors of the script VM; each field is read as a 16-bit value
	static inline unsigned short getOpcode(const hksInstruction* pc) { return (unsigned short)((pc->code >> 25) & 0x7f); }
	static inline unsigned short getArgA(const hksInstruction* pc) { return (unsigned short)(pc->code & 0xff); }
	static inline unsigned short getArgB(const hksInstruction* pc) { return (unsigned short)((pc->code >> 17) & 0xff); }
	static inline unsigned short getArgB9(const hksInstruction* pc) { return (unsigned short)((pc->code >> 17) & 0x1ff); }
	static inline unsigned short getArgC(const hksInstruction* pc) { return (unsigned short)((pc->code >> 8) & 0xff); }
	static inline unsigned short getArgC9(const hksInstruction* pc) { return (unsigned short)((pc->code >> 8) & 0x1ff); }
	static inline unsigned int getArgBx(const hksInstruction* pc) { return (pc->code >> 8) & 0x1ffff; }

	// Q14: stand-ins for the interpreter's inline stack helpers
	static inline void pushnil(lua_State* s)
	{
		HksObject* top = s->m_apistack.top;
		top->t = 0;
		s->m_apistack.top = top + 1;
	}

	static inline void pushstring(lua_State* s, const char* str)
	{
		if (str == 0)
			pushnil(s);
		else
			hksi_lua_pushlstring(s, str, strlen(str));
	}

	static inline void pushnumber(lua_State* s, unsigned int n)
	{
		HksObject* top = s->m_apistack.top;
		top->t = 3;
		top->v.number = (float)n;
		s->m_apistack.top = top + 1;
	}

	static inline void pushobject(lua_State* s, const HksObject& o)
	{
		HksObject* top = s->m_apistack.top;
		*top = o;
		s->m_apistack.top = top + 1;
	}

	static inline void rawseti(lua_State* s, int n)
	{
		HksObject* top = s->m_apistack.top;
		hks_obj_rawseti(s, top - 2, n, top - 1);
		--s->m_apistack.top;
	}

	// src: PC_PDB_2019 0x141a3a260
	int debug_inspect(lua_State* s)
	{
		hksi_luaL_checktype(s, 1, 6);
		if (s->m_apistack.base >= s->m_apistack.top || (s->m_apistack.base->t & 0xf) != 9)
			hksi_luaL_error(s, "Lua closure expected.");
		if (s->m_apistack.top + 50 > s->m_apistack.alloc_top)
			s->m_callStack.growApiStack(s, 50);
		HksClosure* cl = s->m_apistack.base >= s->m_apistack.top ? 0 : (HksClosure*)hkbInternal_hks_obj_topointer(s->m_apistack.base);
		Method* m = cl->m_method;
		const char* opts = hksi_luaL_optlstring(s, 2, DAT_142ce31d8, 0);
		{
			HksObject* t = s->m_apistack.top;
			HksObject* newtop = s->m_apistack.base + 2;
			while (t < newtop)
			{
				t->t = 0;
				++t;
			}
			s->m_apistack.top = newtop;
		}
		hksi_lua_createtable(s, 0, 0);
		for (int optIndex = 0; opts[optIndex]; ++optIndex)
		{
			switch (opts[optIndex])
			{
			case 'r':
			{
				HksObject funcObj;
				funcObj.v.closure = createHksClosure(s, m, s->m_global);
				funcObj.t = 9;
				pushobject(s, funcObj);
				hksi_lua_setfield(s, 3, DAT_142c9d260);
				break;
			}
			case 'l':
				if (m->m_debug)
				{
					hksi_lua_createtable(s, m->m_debug->lineInfo.size, 0);
					for (unsigned __int64 i = 0; i < m->m_debug->lineInfo.size; ++i)
					{
						pushnumber(s, m->m_debug->lineInfo.data[i]);
						rawseti(s, (int)i + 1);
					}
				}
				else
				{
					hksi_lua_createtable(s, 0, 0);
				}
				hksi_lua_setfield(s, 3, "lineinfo");
				break;
			case 'c':
				hksi_lua_createtable(s, 0, 0);
				for (unsigned __int64 i = 0; i < m->children.size; ++i)
				{
					hksi_hks_pushnamedcclosure(s, debug_inspect, 0, "debug_inspect", 0);
					HksObject funcObj;
					funcObj.v.closure = createHksClosure(s, m->children.data[i], s->m_global);
					funcObj.t = 9;
					pushobject(s, funcObj);
					pushobject(s, s->m_apistack.base[1]);
					hksi_lua_call(s, 2, 1);
					hksi_hksL_checktable(s, -1);
					rawseti(s, (int)i);
				}
				hksi_lua_setfield(s, 3, "children");
				break;
			case 'b':
			case 'd':
			{
				if (opts[optIndex] == 'b')
					hksi_lua_createtable(s, 0, 0);
				else
					hksi_lua_pushlstring(s, DAT_142c4bb83, 0);
				for (const hksInstruction* pc = m->instructions.data; (unsigned __int64)(pc - m->instructions.data) < m->instructions.size; ++pc)
				{
					size_t op = getOpcode(pc);
					const HksOpcodeDesc* info = &hkbInternal_hks_s_opcodeDesc[op];
					if (info->opMode == 0 && (info->modeB == 2 || info->modeB == 4))
						pushstring(s, hkbInternal_hks_s_opcodeDesc[op & ~1].name);
					else
						pushstring(s, info->name);
					hksi_lua_pushlstring(s, DAT_142c50118, 1);
					unsigned __int64 sc = 2;
					if (info->flag)
					{
						hksi_lua_pushlstring(s, DAT_142dfb6bc, 2);
						sc = 3;
					}
					hksi_lua_pushfstring(s, DAT_142c4c18c, getArgA(pc));
					++sc;
					if (info->flag)
					{
						hksi_lua_pushlstring(s, DAT_142c4c16c, 1);
						++sc;
					}
					if (info->opMode == 0)
					{
						if (info->modeB == 1)
						{
							hksi_lua_pushfstring(s, ", %d", getArgB(pc));
							++sc;
						}
						else if (info->modeB == 2)
						{
							hksi_lua_pushfstring(s, ", %d", getArgB9(pc));
							++sc;
						}
						else if (info->modeB == 3)
						{
							hksi_lua_pushfstring(s, ", R(%d)", getArgB(pc));
							++sc;
						}
						else if (info->modeB == 4)
							inspectPrintRK(s, (HkStack*)m, getArgB9(pc), &sc);
						else if (info->modeB == 5)
							inspectPrintRK(s, (HkStack*)m, ((pc->code & 0x1fe0000) | (1u << 25)) >> 17, &sc);

						if (info->modeC == 1)
						{
							hksi_lua_pushfstring(s, ", %d", getArgC(pc));
							++sc;
						}
						else if (info->modeC == 2)
						{
							hksi_lua_pushfstring(s, ", %d", getArgC9(pc));
							++sc;
						}
						else if (info->modeC == 3)
						{
							hksi_lua_pushfstring(s, ", R(%d)", getArgC(pc));
							++sc;
						}
						else if (info->modeC == 4)
							inspectPrintRK(s, (HkStack*)m, getArgC9(pc), &sc);
						else if (info->modeC == 5)
							inspectPrintRK(s, (HkStack*)m, (getArgC(pc)) | (1u << 8), &sc);
					}
					else if (info->opMode == 1)
					{
						if (info->modeB == 5)
							hkbInternal_hks_inspectPrintKBx(s, m, getArgBx(pc), &sc);
						else if (info->modeB != 0)
						{
							hksi_lua_pushfstring(s, ", %d", getArgBx(pc));
							++sc;
						}
					}
					else if (info->modeB != 0)
					{
						hksi_lua_pushfstring(s, ", %d", (getArgBx(pc)) - 0xffff);
						++sc;
					}
					if (opts[optIndex] == 'd')
					{
						hksi_lua_pushlstring(s, DAT_142c55330, 1);
						++sc;
					}
					hksi_lua_concat(s, (int)sc);
					if (opts[optIndex] == 'b')
						rawseti(s, (int)(pc - m->instructions.data) + 1);
					else
						hksi_lua_concat(s, 2);
				}
				if (opts[optIndex] == 'b')
					hksi_lua_setfield(s, 3, "bytecode");
				else
					hksi_lua_setfield(s, 3, "disassembly");
				break;
			}
			}
		}
		return 1;
	}
}}
}   // namespace f4m_141a3a260

// @f4 0x141a4d620
// hkbInternal::hks::HashTable::countHashKeys   table.cpp:1522
namespace f4m_141a4d630 {
// src: reasoned name (hks log2 table: ceil(log2(x + 1)) of one byte)
extern const unsigned char s_log_2[256];

namespace hkbInternal
{
// src: PC_PDB_2019 (hkbInternal::HksObject, 16 bytes: the type tag and the value)
struct HksObject
{
    unsigned int t;
    union
    {
        void* ptr;
        float number;
        int boolean;
        unsigned __int64 native;
    } v;
};

namespace hks
{
// src: reasoned name (the low four bits of the tag are the basic type)
enum
{
    TNIL = 0,
    TNUMBER = 3
};

// src: reasoned name (basic type of a value, read from a copy)
// Q14: the object is taken by value: the game copies all 16 bytes (movups) before reading the tag.
inline unsigned int getBasicType(HksObject obj)
{
    return obj.t & 0xf;
}

struct Metatable;

// src: PC_PDB_2019 (hkbInternal::hks::ChunkHeader)
struct ChunkHeader
{
    unsigned __int64 m_flags;
    ChunkHeader* m_next;
};

// src: PC_PDB_2019 (hkbInternal::hks::HashTable, 0x48)
struct HashTable : public ChunkHeader
{
    // src: reasoned name (a hash node: key, then value)
    struct Node
    {
        HksObject m_key;
        HksObject m_value;
    };

protected:
    void countHashKeys(unsigned int* const slicedIntCount, unsigned int& pintKeyCount, unsigned int& pkeyCount);

public:
    Metatable* m_meta;          // 0x10
    unsigned int m_version;     // 0x18
    unsigned int m_mask;        // 0x1c
    Node* m_hashPart;           // 0x20
    HksObject* m_arrayPart;     // 0x28
    unsigned int m_arraySize;   // 0x30
    Node* m_freeNode;           // 0x38
    Node* m_lastNode;           // 0x40
};

// src: reasoned name (hks toIntIndex 0x141a36d30: the array index a number key stands for, else -1; matches the kept copy)
static int hkbInternal_hks_toIntIndex(const HksObject* key)
{
    if ((key->t & 0xf) == TNUMBER)
    {
        int k = static_cast<int>(key->v.number);
        if (static_cast<float>(k) == key->v.number)
            return k;
    }
    return -1;
}

// src: reasoned name (ceil(log2(x)) through the byte table, as Lua's ceillog2)
inline unsigned int ceilLog2(unsigned int x)
{
    x--;
    int l = 0;
    while (x >= 256)
    {
        l += 8;
        x >>= 8;
    }
    return l + s_log_2[x];
}

// src: PC_PDB_2019 name hkbInternal::hks::updateIntegerCounts (0x141a36da0, ?updateIntegerCounts@hks@hkbInternal@@YA_NPEBUHksObject@2@PEAH@Z);
// a function of this unit, defined with its body (matches the kept copy) so the caller sees its register use;
// named by address because the checker refuses a second non-inline definition under the map name
static bool hkbInternal_hks_updateIntegerCounts(const HksObject* key, int* slicedIntCount)
{
    int k = hkbInternal_hks_toIntIndex(key);
    if (k > 0 && k <= 0x1000000)
    {
        slicedIntCount[ceilLog2(k)]++;
        return true;
    }
    return false;
}

// src: PC_PDB_2019 0x141a4d630
void HashTable::countHashKeys(unsigned int* const slicedIntCount, unsigned int& pintKeyCount, unsigned int& pkeyCount)
{
    unsigned int keyCount = 0;
    unsigned int intKeyCount = 0;
    unsigned int i = m_mask + 1;
    // Q14: the node is indexed at each use (a Node* local takes rcx for the node and keeps slicedIntCount in rdx)
    while (i--)
    {
        if (getBasicType(m_hashPart[i].m_value) != TNIL)
        {
            if (getBasicType(m_hashPart[i].m_key) == TNUMBER)
            {
                HksObject object = m_hashPart[i].m_key;
                // the PDB declares the counts unsigned here and int in updateIntegerCounts
                if (hkbInternal_hks_updateIntegerCounts(&object, reinterpret_cast<int*>(slicedIntCount)))
                    ++intKeyCount;
            }
            ++keyCount;
        }
    }
    pintKeyCount = intKeyCount;
    pkeyCount = keyCount;
}
}
}
}   // namespace f4m_141a4d630
