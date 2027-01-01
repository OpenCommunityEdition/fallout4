#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <smmintrin.h>
#include <emmintrin.h>
#include <math.h>
#include <cmath>
#include <pshpack1.h>
#include <poppack.h>

// @f4 0x141a0b070
// hkbInternal::hks_obj_lessthan   hksobject.cpp:91
namespace f4m_141a0b080 {
namespace hkbInternal {

struct lua_State;

namespace hks {
struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
struct StructInst;
struct InternString;
}  // namespace hks

union HksValue {
	float number;
	hks::cclosure* cClosure;
	hks::HksClosure* closure;
	hks::UserData* userData;
	hks::HashTable* table;
	hks::StructInst* tstruct;
	hks::InternString* str;
	lua_State* thread;
	void* ptr;
	unsigned int native;
	int boolean;
};

struct HksObject {
	unsigned int t;
	HksValue v;
};

// Relational operators the script runtime resolves through metamethods.
enum HksRelOp {
	M_LT = 0xE  // src: reasoned, "<"
};

HksObject* hkbInternal_hks_getrelhandler(HksObject* result, lua_State* s, const HksObject* a, const HksObject* b, int op,
						 const char* name);
HksObject hkbInternal_hks_call_meta_two(lua_State* s, const HksObject* func, const HksObject* a, const HksObject* b);
int hkbInternal_hks_compareString(const char* a, const char* b);
int hks_obj_lessthan(lua_State* s, const HksObject* a, const HksObject* b);

}  // namespace hkbInternal

extern const unsigned char DAT_142c4c178[];

// src: PC_PDB_2019 0x141a0b080
// Orders two script values: numbers and strings directly, everything else
// through the relational handler the value's metatable supplies.
int hkbInternal::hks_obj_lessthan(hkbInternal::lua_State* s, const hkbInternal::HksObject* a,
								  const hkbInternal::HksObject* b)
{
	using namespace hkbInternal;

	unsigned int type = a->t & 0xF;
	if (type != (b->t & 0xF) || type == 0)
		return 0;

	switch (type) {
	case 3:
		return a->v.number < b->v.number;
	case 4:
		return hkbInternal_hks_compareString((const char*)a->v.str, (const char*)b->v.str) < 0;
	}

	HksObject relHandler;
	__declspec(align(16)) HksObject func;
	memcpy(&func, hkbInternal_hks_getrelhandler(&relHandler, s, a, b, M_LT, (const char*)DAT_142c4c178), sizeof(func));
	HksObject value = hkbInternal_hks_call_meta_two(s, &func, a, b);
	return (value.t & 0xF) != 0 && ((value.t & 0xF) != 1 || value.v.native != 0);
}
}   // namespace f4m_141a0b080

// @f4 0x141a0b1a0
// hkbInternal::hks_obj_equal   hksobject.cpp:122
namespace f4m_141a0b1b0 {
namespace hkbInternal
{
struct lua_State;

union HksValue
{
    void* ptr;
    int b;
    float n;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

enum
{
    TNIL = 0,
    TBOOLEAN = 1,
    TNUMBER = 3,
    TYPE_MASK = 15
};

namespace hks
{
enum Metamethod { MM_EQ = 13 };
HksObject getcomphandler(lua_State* s, const HksObject* a, const HksObject* b, Metamethod method);
HksObject call_meta_two(lua_State* s, HksObject handler, const HksObject* a, const HksObject* b);
}

// Inferred name for the by-value nil test.
static inline bool isNil(HksObject obj)
{
    return (obj.t & TYPE_MASK) == TNIL;
}

// src: PC_PDB_2019 0x141a0b1b0
int hks_obj_equal(lua_State* s, const HksObject* a, const HksObject* b)
{
    int equal = 0;
    unsigned int type = a->t & TYPE_MASK;
    if (type == (b->t & TYPE_MASK))
    {
        switch (type)
        {
        case TNIL:
            equal = 1;
            break;
        case TBOOLEAN:
            equal = a->v.b == b->v.b;
            break;
        case TNUMBER:
            equal = a->v.n == b->v.n;
            break;
        default:
            equal = a->v.ptr == b->v.ptr;
        }
    }
    if (equal)
        return 1;

    const HksObject handler = hks::getcomphandler(s, a, b, hks::MM_EQ);
    if (isNil(handler))
        return 0;

    HksObject result = hks::call_meta_two(s, handler, a, b);
    unsigned int resultType = result.t & TYPE_MASK;
    return resultType != TNIL && (resultType != TBOOLEAN || result.v.b);
}
}
}   // namespace f4m_141a0b1b0

// @f4 0x141a0b290
// hkbInternal::hks_obj_rawequal   hksobject.cpp:144
namespace f4m_141a0b2a0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hks_obj_rawequal@hkbInternal@@YAHPEAUlua_State@1@PEBUHksObject@1@1@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal {
	int hks_obj_rawequal(hkbInternal::lua_State * s, hkbInternal::HksObject const * a, hkbInternal::HksObject const * b);
}
// ref: Lua 5.1.5 lapi.c lua_rawequal / luaO_rawequalObj (MIT), the base of Havok Script
namespace hkbInternal {
int hks_obj_rawequal(lua_State* s, const HksObject* a, const HksObject* b)
{
    int result;
    unsigned int ta = a->t & 0xf;
    if (ta != (b->t & 0xf))
        result = 0;
    else
    {
        switch (ta)
        {
        case 0:
            result = 1;
            break;
        case 1:
            result = a->v.boolean == b->v.boolean;
            break;
        case 3:
            if (a->v.number == b->v.number)
                result = 1;
            else
                result = 0;
            break;
        default:
            result = a->v.ptr == b->v.ptr;
            break;
        }
    }
    return result;
}
}
}   // namespace f4m_141a0b2a0

// @f4 0x141a0f6d0
// hkbInternal::luaL_checknumber   vm-aux.cpp:342
namespace f4m_141a0f6e0 {
float hkbInternal_hksi_lua_tonumber(void* self, int index);
int hkbInternal_hksi_lua_isnumber(void* self, int index);
void hkbInternal_luaL_typerror(void* self, int index, const char* name);

float hkbInternal_luaL_checknumber(void* self, int index)
{
    float value = hkbInternal_hksi_lua_tonumber(self, index);
    if (value == 0.0f)
    {
        if (hkbInternal_hksi_lua_isnumber(self, index) == 0)
            hkbInternal_luaL_typerror(self, index, "number");
    }
    return value;
}
}   // namespace f4m_141a0f6e0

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

// @f4 0x141a1b950
// hkbInternal::hks::HashTable::insertNumber   table.cpp:407
namespace f4m_141a1b960 {

namespace hkbInternal {
union HksValue { float number; uint64_t bits; };
struct HksObject { unsigned int t; HksValue v; };
struct lua_State;
namespace hks {
class GenericChunkHeader { public: uint64_t m_flags; };
struct ChunkHeader : GenericChunkHeader { ChunkHeader* m_next; };
struct ChunkList { ChunkHeader m_head; };
struct MemoryManager {
    void* m_allocator;
    void* m_allocatorUd;
    int m_chunkColor;
    uint64_t m_used;
    uint64_t m_highwatermark;
    ChunkList m_allocationList;
    ChunkList m_sweepList;
    ChunkHeader* m_lastKeptChunk;
    lua_State* m_state;
};
struct HksGcWeights {
    int m_removeString, m_finalizeUserdataNoMM, m_finalizeUserdataGcMM;
    int m_cleanCoroutine, m_removeWeak, m_markObject, m_traverseString;
    int m_traverseUserdata, m_traverseCoroutine, m_traverseWeakTable;
    int m_freeChunk, m_sweepTraverse;
};
class GarbageCollector {
public:
    int m_target, m_stepsLeft, m_stepLimit;
    HksGcWeights m_costs;
    int m_unit;
    void* m_jumpPoint;
    lua_State* m_mainState;
    lua_State* m_finalizerState;
    MemoryManager* m_memory;
    int m_phase;
    void writeBarrier(const GenericChunkHeader* to, const HksObject* from);
};
struct HksGlobal { MemoryManager m_memory; GarbageCollector m_collector; };
class HashTable : public ChunkHeader {
    void insert(lua_State* s, const HksObject* key, const HksObject* value);
public:
    void* m_meta;
    unsigned int m_version, m_mask;
    void* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    void insertNumber(lua_State* s, float key, const HksObject* value);
};
}
struct lua_State : hks::ChunkHeader { hks::HksGlobal* m_global; };

// src: PC_PDB_2019 0x141a1b960
void hks::HashTable::insertNumber(lua_State* s, float key, const HksObject* value)
{
    int index = (int)key;
    if ((float)index == key && index > 0) {
        --index;
        if ((unsigned int)index < m_arraySize) {
            m_arrayPart[(unsigned int)index] = *value;
            hks::GarbageCollector& collector = s->m_global->m_collector;
            if (collector.m_phase == 1)
                collector.writeBarrier(this, value);
            return;
        }
    }
    HksObject keyObj;
    keyObj.t = 3;
    keyObj.v.number = key;
    insert(s, &keyObj, value);
    hks::GarbageCollector& collector = s->m_global->m_collector;
    if (collector.m_phase == 1)
        collector.writeBarrier(this, value);
}
}
}   // namespace f4m_141a1b960

// @f4 0x141a1c3e0
// hkbInternal::hks::HashTable::findKeyPosition   table.cpp:1237
namespace f4m_141a1c3f0 {
namespace hkbInternal
{
namespace hks
{
    class InternString;
    struct Metatable;

    // src: Reasoned layout for the allocation header.
    class ChunkHeader
    {
        ChunkHeader* m_next;
        uintptr_t m_gcFlags;
    };
}

// src: Reasoned names for the value stored under each object tag.
enum HksObjectType
{
    HKS_TNIL = 0,
    HKS_TBOOLEAN = 1,
    HKS_TNUMBER = 3,
    HKS_TSTRING = 4,
    HKS_TYPE_MASK = 15
};

// src: PC_PDB_2019 0x141a1c3f0
union HksValue
{
    unsigned int boolean;
    float number;
    hks::InternString* string;
    uintptr_t bits;
};

// src: PC_PDB_2019 0x141a1c3f0
struct HksObject
{
    unsigned int t;
    HksValue v;
};

// src: Reasoned names for the tagged value accessors.
inline HksObjectType getType(HksObject object)
{
    return static_cast<HksObjectType>(object.t & HKS_TYPE_MASK);
}

inline HksObjectType getType(const HksObject* object)
{
    return static_cast<HksObjectType>(object->t & HKS_TYPE_MASK);
}

inline float getNumber(HksObject object) { return object.v.number; }
inline unsigned int getBoolean(HksObject object) { return object.v.boolean; }
inline uintptr_t getBits(HksObject object) { return object.v.bits; }

namespace hks
{
    // src: PC_PDB_2019 0x141a1c3f0
    struct HashTable : ChunkHeader
    {
        class Node
        {
        public:
            HksObject m_key;
            HksObject m_value;
        };

        Metatable* m_meta;
        unsigned int m_version;
        unsigned int m_mask;
        Node* m_hashPart;
        HksObject* m_arrayPart;
        unsigned int m_arraySize;
        Node* m_freeNode;
        Node* m_lastNode;

    protected:
        Node* findKeyPosition(const HksObject* key) const;
        Node* findKeyIntegerPosition(int key) const; // src: PC_PDB_2019 0x141a1c540
        Node* findKeyStringPosition(InternString* const key) const; // src: PC_PDB_2019 0x141a1c5c0
    };

    unsigned int HASH_HKS_OBJECT(unsigned int mask, const HksObject* key); // src: PC_PDB_2019 0x141a36ea0

    // src: Reasoned name for raw key equality.
    inline int equalKeyValues(const HksObject* left, const HksObject* right)
    {
        if (getType(*left) != getType(*right))
            return 0;

        switch (getType(*left))
        {
        case HKS_TNIL:
            return 1;
        case HKS_TBOOLEAN:
            return getBoolean(*left) == getBoolean(*right);
        case HKS_TNUMBER:
            return getNumber(*left) == getNumber(*right);
        default:
            return getBits(*left) == getBits(*right);
        }
    }
}
}

// src: PC_PDB_2019 0x141a1c3f0
hkbInternal::hks::HashTable::Node* hkbInternal::hks::HashTable::findKeyPosition(const HksObject* key) const
{
    const HashTable* table = this;
    unsigned int mask = table->m_mask;
    if (mask + 1 == 0)
        return nullptr;

    switch (getType(key))
    {
    case HKS_TNIL:
        return nullptr;
    case HKS_TNUMBER:
    {
        int integer = static_cast<int>(key->v.number);
        if (static_cast<float>(integer) == key->v.number)
            return table->findKeyIntegerPosition(integer);
        break;
    }
    case HKS_TSTRING:
        return table->findKeyStringPosition(key->v.string);
    }

    Node* nodes = table->m_hashPart;
    Node* node = nodes + HASH_HKS_OBJECT(mask, key);
    do
    {
        if (equalKeyValues(&node->m_key, key))
            return node;

        // Collision links are stored in reverse order before the nodes.
        ptrdiff_t index = node - nodes;
        node = reinterpret_cast<Node**>(nodes)[-1 - index];
    } while (node);
    return nullptr;
}
}   // namespace f4m_141a1c3f0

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

// @f4 0x141a1d300
// hkbInternal::hks::HashTable::tableInsert   table.cpp:1633
namespace f4m_141a1d310 {
namespace hkbInternal {

struct HksValue
{
    union {
        float n;
        void* p;
    };
};

struct HksObject
{
    uint32_t t;
    HksValue v;
};

struct lua_State;

namespace hks {

class GenericChunkHeader { public: void* a; void* b; };
struct ChunkHeader : GenericChunkHeader {};

struct GarbageCollector
{
    void writeBarrier(const GenericChunkHeader* chunk, const HksObject* obj);
    bool isMarking() const { return m_state == 1; }
    char pad[0x60];
    unsigned int m_state;
};

struct HksGlobal
{
    char pad[0x58];
    GarbageCollector m_collector;
};

struct HashTable : ChunkHeader
{
    struct Node;
    void tableInsert(lua_State* s, const HksObject* key, const HksObject* value);
private:
    void insert(lua_State* s, const HksObject* key, const HksObject* value);
public:
    void* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;
};

}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
};

namespace hks {

// src: PC_PDB_2019 0x141a1d310
void HashTable::tableInsert(lua_State* s, const HksObject* key, const HksObject* value)
{
    if ((key->t & 0xf) == 3)
    {
        int index = (int)key->v.n;
        if ((float)index == key->v.n && index > 0 && (unsigned int)--index < m_arraySize)
        {
            m_arrayPart[(unsigned int)index] = *value;
            { GarbageCollector* gc = &s->m_global->m_collector; if (gc->isMarking()) gc->writeBarrier(this, value); }
            return;
        }
    }
    insert(s, key, value);
    { GarbageCollector* gc = &s->m_global->m_collector; if (gc->isMarking()) gc->writeBarrier(this, value); }
}

}
}
}   // namespace f4m_141a1d310

// @f4 0x141a2a1b0
// hkbInternal::hks::CodeGenerator::constantFold   compilersdcodegenerator.cpp:2306
namespace f4m_141a2a1c0 {
namespace hkbInternal {
namespace hks {

// Opcode labels describe their observed arithmetic operations.
enum Opcode {
    Add = 0x28, Subtract = 0x2a, Multiply = 0x2c, Divide = 0x2e,
    Modulo = 0x30, Power = 0x32, Negate = 0x35, Unsupported37 = 0x37
};

class CodeGenerator {
protected:
    enum ExpressionKind : int;
    class ExpDescription {
    public:
        ExpressionKind m_kind;
        __declspec(align(8)) union {
            float number; // Numeric alternative, name inferred.
        } m_data;
    };
    int isNumeralExpression(const ExpDescription& expression) const;
    int constantFold(Opcode op, ExpDescription& e1, ExpDescription& e2);
};

// src: PC_PDB_2019 0x141a2a1c0
int CodeGenerator::constantFold(Opcode op, ExpDescription& e1, ExpDescription& e2)
{
    if (!isNumeralExpression(e1) || !isNumeralExpression(e2))
        return 0;

    float left = e1.m_data.number;
    float right = e2.m_data.number;
    float result = 0.0f;
    switch (op) {
    case Add:
        result = left + right;
        break;
    case Subtract:
        result = left - right;
        break;
    case Multiply:
        result = left * right;
        break;
    case Divide:
        if (right == 0.0f)
            return 0;
        result = left / right;
        break;
    case Modulo:
        if (right == 0.0f)
            return 0;
        result = left - floorf(left / right) * right;
        break;
    case Power:
        result = powf(left, right);
        break;
    case Negate:
        result = -left;
        break;
    case Unsupported37:
        return 0;
    }
    e1.m_data.number = result;
    return 1;
}

}
}
}   // namespace f4m_141a2a1c0

// @f4 0x141a2b470
// hkbInternal::hks::CodeGenerator::setJumpTarget   compilersdcodegenerator.cpp:2229
namespace f4m_141a2b480 {
// src: PC_PDB_2019 0x141a2b480
extern const float DAT_142c4c1a0;
extern const char DAT_142df82b0[];
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
  void setJumpTarget(unsigned int pc, int destination);
protected:
  unsigned int& getTopFunInst(unsigned int pc) const;
  void signalError(const char* msg);
};
void CodeGenerator::setJumpTarget(unsigned int pc, int destination)
{
  unsigned int& inst = getTopFunInst(pc);
  int offset = destination - pc - 1;
  if (std::fabs((float)offset) > DAT_142c4c1a0)
    signalError(DAT_142df82b0);
  inst = (inst & 0xfe0000ff) | ((unsigned int)(((unsigned long long)(unsigned int)(offset + 0xffff) << 8)) & 0x1ffff00);
}
}
}
}   // namespace f4m_141a2b480

// @f4 0x141a36750
// hkbInternal::hks::MemoryAllocationsByType::print   memoryallocationsbytype.cpp:23
namespace f4m_141a36760 {
// Display names of the chunk allocation types, indexed like the counters below.
extern const char* ChunkAllocationNames[23];

namespace hkbInternal {
struct lua_State;
struct HksFile;
typedef void* (*lua_Alloc)(void* userData, void* block, size_t oldSize, size_t newSize);
lua_Alloc hksi_lua_getallocf(lua_State* L, void** userData);
HksFile* hksf_fopen(const char* name, const char* mode, lua_Alloc allocator, void* userData);
int hksf_fprintf(HksFile* file, const char* format, ...);
int hksf_fclose(HksFile* file, bool flush);

namespace hks {
struct Visitor {
    void* m_link;
    void* m_owner;
    void* m_extra;
};

class MemoryAllocationsByType : public Visitor {
public:
    unsigned __int64 m_bytes[23];
    unsigned __int64 m_count[23];

private:
    void print(lua_State* L, const char* filename);
};

// src: PC_PDB_2019 0x141a36760
// Writes the per-type allocation table and the total to a text file.
void MemoryAllocationsByType::print(lua_State* L, const char* filename)
{
    void* allocatorUD;
    lua_Alloc allocator = hksi_lua_getallocf(L, &allocatorUD);
    HksFile* file = hksf_fopen(filename, "w", allocator, allocatorUD);
    if (!file) {
        return;
    }
    unsigned __int64 total = 0;
    for (int i = 0; i < 23; ++i) {
        total += m_bytes[i];
    }
    hksf_fprintf(file, "[   count | total bytes | percent ]\n");
    for (int i = 0; i < 23; ++i) {
        unsigned int bytes = (unsigned int)m_bytes[i];
        hksf_fprintf(file, "[ %7lu | %11lu |   %5.2f ] %s\n", (unsigned int)m_count[i], bytes,
                     (double)bytes / (double)total * 100.0, ChunkAllocationNames[i]);
    }
    hksf_fprintf(file, "%5.2fkb live data in heap\n", (double)total / 1024.0);
    hksf_fclose(file, true);
}
}
}
}   // namespace f4m_141a36760

// @f4 0x141a36d20
// hkbInternal::hks::toIntIndex   table.cpp:190
namespace f4m_141a36d30 {
struct Value_141a36d30
{
    uint32_t type;   
    uint32_t unk04;
    float value;     
};

int hkbInternal_hks_toIntIndex(const Value_141a36d30* v)
{
    if ((v->type & 0xf) != 3)
        return -1;

    int truncated = (int)v->value;
    float back = (float)truncated;
    if (back == v->value)
        return truncated;

    return -1;
}
}   // namespace f4m_141a36d30

// @f4 0x141a3c840
// hkbInternal::hks::math_abs   lib-math.cpp:43
namespace f4m_141a3c850 {
// src: PC_PDB_2019 0x141a3c850
struct TValue { int type; int pad; float n; int pad2; };
struct lua_State { char pad[0x48]; TValue* top; };
float hkbInternal_luaL_checknumber(lua_State* L, int idx);
int hkbInternal_hks_math_abs(lua_State* L) {
    float x = hkbInternal_luaL_checknumber(L, 1);
    TValue* t = L->top;
    t->type = 3;
    t->n = fabsf(x);
    L->top = t + 1;
    return 1;
}
}   // namespace f4m_141a3c850
