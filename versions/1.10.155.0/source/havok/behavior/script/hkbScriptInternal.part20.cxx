#include "f4_common.h"
#include <intrin.h>
#include <stdarg.h>
#include "hkPlanarPrelude.h"
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <cstring>
#include <stdint.h>
#include <windows.h>
#include <setjmp.h>
#include <string.h>
#include <limits.h>
#include "MemoryManager.h"
#include <new>
#include <atomic>
#include <pshpack1.h>
#include <poppack.h>
#include <share.h>
#include <ctype.h>
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <locale.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <type_traits>
#include <utility>
#include <time.h>
#include <errno.h>

// @f4 0x141a02c80
// hkbLuaInterpreterCheck   hkbscriptinternal.cxx:69
namespace f4m_141a02c90 {
namespace hkbInternal {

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

struct lua_State;

namespace hks {
struct cclosure;
struct HksClosure;
struct HksGlobal;
struct HashTable;
struct InternString;
struct Metatable;
struct StructInst;
struct UpValue;
struct UserData;
}

union HksValue
{
    hks::cclosure* cClosure;
    hks::HksClosure* closure;
    hks::UserData* userData;
    hks::HashTable* table;
    hks::StructInst* tstruct;
    hks::InternString* str;
    lua_State* thread;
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

namespace hks {

struct GenericChunkHeader
{
    unsigned __int64 m_flags;
};

struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader* m_next;
};

struct UserData : ChunkHeader
{
    HashTable* m_env;
    Metatable* m_meta;
    char m_data[8];
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

struct CallStack
{
    struct ActivationRecord;

    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const void* m_current_lua_pc;
    const void* m_hook_return_addr;
    int m_hook_level;
};

}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
    HksObject globals;
};

void hksi_lua_pushlstring(lua_State* s, const char* str, unsigned __int64 len);
HksObject hks_obj_getfield(lua_State* s, const HksObject object, const HksObject key);
int hksi_lua_error(lua_State* s);

}

namespace hkbLuaBase {

struct LuaOptions
{
    const char* m_functionName;
    const void* m_skeleton;
    const void* m_context;
    const void* m_handleEvent;
    void* m_generatorOutput;
    void* m_spatialQueryInterface;
    float m_timestep;
    int m_functionRef;
    unsigned int m_interpreterMagic;
};

}

static inline int isTopUserdata(hkbInternal::lua_State* s)
{
    const hkbInternal::HksObject* obj = s->m_apistack.top - 1;
    if (obj < s->m_apistack.base)
        return 0;
    unsigned int type = obj->t & 0xf;
    return type == hkbInternal::TUSERDATA || type == hkbInternal::TLIGHTUSERDATA;
}

static inline void* toTopUserdata(hkbInternal::lua_State* s)
{
    const hkbInternal::HksObject* obj = s->m_apistack.top - 1;
    if (obj < s->m_apistack.base)
        return 0;
    unsigned int type = obj->t & 0xf;
    if (type == hkbInternal::TUSERDATA)
        return obj->v.userData->m_data;
    if (type == hkbInternal::TLIGHTUSERDATA)
        return obj->v.ptr;
    return 0;
}

// src: PC_PDB_2019 0x141a02c90
void hkbLuaInterpreterCheck(hkbInternal::lua_State* s)
{
    using namespace hkbInternal;

    // Inlined hksi_lua_getglobal(s, "hkbSelf")
    HksObject globals = s->globals;
    hksi_lua_pushlstring(s, "hkbSelf", sizeof("hkbSelf") - 1);
    HksObject value = hks_obj_getfield(s, globals, *(s->m_apistack.top - 1));

    // Q14: __restrict on the popped stack pointer preserves the pop/push arithmetic in rax
    HksObject* __restrict popped = s->m_apistack.top;
    s->m_apistack.top = popped - 1;
    HksObject* dst = s->m_apistack.top;
    *dst = value;
    s->m_apistack.top = dst + 1;

    if (!isTopUserdata(s) || static_cast<const hkbLuaBase::LuaOptions*>(toTopUserdata(s))->m_interpreterMagic != 0x7344ee80u)
    {
        hksi_lua_pushlstring(s, "Cannot execute Lua here", sizeof("Cannot execute Lua here") - 1);
        hksi_lua_error(s);
    }

    --s->m_apistack.top;
}
}   // namespace f4m_141a02c90

// @f4 0x141a036b0
// hkbInternal::hksi_lua_concat   vm-core.cpp:1340
namespace f4m_141a036c0 {
// Havok Script (hks) API: lua_concat, as Lua 5.1's lapi.c (luaV_concat's loop inlined, hks style).
namespace hkbInternal
{
    struct lua_State;
    struct hksInstruction;

    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        void* v;
    };

    namespace hks
    {
        class InternString;

        enum Metamethod
        {
            HKS_TM_CONCAT = 9
        };

        class StringTable
        {
        public:
            InternString* internHashed(lua_State* L, const char* str, size_t len, unsigned int hash);
        };

        class CallStack
        {
        public:
            void growApiStack(lua_State* L, int extra);
        };

        void callBinaryHandler(lua_State* L, const HksObject* p1, const HksObject* p2, Metamethod event,
                               const char* opName, const hksInstruction* pc);
    }

    struct HksGlobal
    {
        uint8_t pad0000[0x1a8];
        hks::StringTable m_stringTable;   // 0x1a8
    };

    struct lua_State
    {
        uint8_t pad0000[0x10];
        HksGlobal* m_global;          // 0x10
        hks::CallStack m_callStack;   // 0x18
        uint8_t pad0019[0x2f];
        HksObject* m_top;             // 0x48
        HksObject* m_base;            // 0x50
        HksObject* m_stackEnd;        // 0x58
    };

    enum
    {
        LUA_TNUMBER = 3,
        LUA_TSTRING = 4
    };

    int concatenateStrings(lua_State* L, int total);

    extern const char DAT_142c4bb83[];   // ""
    extern const char DAT_142d20040[];   // the concatenation operator's name

    __forceinline bool hks_obj_tostringable(const HksObject* o)
    {
        unsigned int t = o->t & 0xf;
        return t == LUA_TNUMBER || t == LUA_TSTRING;
    }

    // src: PC_PDB_2019 0x141a036c0
    void hksi_lua_concat(lua_State* L, int n)
    {
        if (n < 0)
            return;
        if (n == 0)
        {
            // push the empty string
            hks::InternString* s = L->m_global->m_stringTable.internHashed(L, DAT_142c4bb83, 0, 0x6b6f7265);
            L->m_top->v = s;
            L->m_top->t = LUA_TSTRING;
            ++L->m_top;
            return;
        }
        if (n == 1)
            return;
        do
        {
            if (L->m_top + 3 > L->m_stackEnd)
                L->m_callStack.growApiStack(L, 3);
            HksObject* __restrict top = L->m_top;
            const HksObject* o1 = top - 2;
            const HksObject* o2 = top - 1;
            uint32_t t2 = o2->t & 0xf;
            if (hks_obj_tostringable(o1) && (t2 == LUA_TSTRING || t2 == LUA_TNUMBER))
                n -= concatenateStrings(L, n) - 1;
            else
            {
                hks::callBinaryHandler(L, o1, o2, hks::HKS_TM_CONCAT, DAT_142d20040, 0);
                // the result is pushed above the operands: move it below them and drop them
                top = L->m_top;
                HksObject c = *(top + (-1));
                top[-1] = top[-2];
                top[-2] = top[-3];
                top[-3] = c;
                --n;
                L->m_top -= 2;
            }
        } while (n > 1);
    }
}
}   // namespace f4m_141a036c0

// @f4 0x141a05a80
// hkbInternal::hksi_hks_combine   vm-core.cpp:1926
namespace f4m_141a05a90 {
namespace hkbInternal {
struct lua_State;
namespace hks {
struct HksClosure;
class InternString;
struct HashTable;
enum AllocTypes {
    MethodAllocation = 5,
    InstructionAllocation = 10,
    ChildAllocation = 11,
    DebugAllocation = 37
};
void *getMemoryNoHeader(lua_State *, size_t, AllocTypes);
void *getMemoryNoSweep(lua_State *, size_t, AllocTypes);
class StringTable {
  public:
    InternString *internHashed(lua_State *, const char *, size_t, unsigned);
};
struct GlobalState {
    char allocatorAndCollectors[0x1a8];
    StringTable stringTable;
};
struct GCHeader {
    void *next;
    size_t markAndSize;
};
template <class T> struct Array {
    struct Header { unsigned size, reserved; } header;
    T *data;
};
struct DebugInfo {
    unsigned lineDefined, lastLineDefined;
    Array<unsigned> lineInfo;
    Array<InternString *> upvalInfo;
    InternString *source, *name;
    Array<void *> localInfo;
};
struct Method;
struct HksObject {
    enum Type { Closure = 9 } type;
    HksClosure *closure;
};
struct MethodData {
    struct Signature {
        unsigned short num_upvals, m_numRegisters;
        unsigned char num_params, m_flags;
        unsigned short reserved;
    } signature;
    Array<unsigned> instructions;
    Array<HksObject> constants;
    Array<Method *> children;
    DebugInfo *m_debug;
};
struct Method : GCHeader {
    MethodData body;
    void copyBody(const MethodData &other) {
        body.signature = other.signature;
        body.instructions.header = other.instructions.header;
        body.instructions.data = other.instructions.data;
        body.constants.header = other.constants.header;
        body.constants.data = other.constants.data;
        body.children.header = other.children.header;
        body.children.data = other.children.data;
        body.m_debug = other.m_debug;
    }
};
struct HksClosure : GCHeader {
    Method *m_method;
};
HksClosure *createHksClosure(lua_State *, Method *, HashTable *);
enum Opcode { OpCall = 2, OpReturn = 9, OpClosure = 66 };

inline unsigned mixBlock(unsigned a, unsigned &b, unsigned &c, const unsigned char *p) {
    const unsigned *w = reinterpret_cast<const unsigned *>(p);
    a += w[0];
    b += w[1];
    c += w[2];
    a -= c;
    a ^= _rotl(c, 4);
    c += b;
    b -= a;
    b ^= _rotl(a, 6);
    a += c;
    c -= b;
    c ^= _rotl(b, 8);
    b += a;
    a -= c;
    a ^= _rotl(c, 16);
    c += b;
    b -= a;
    b ^= _rotr(a, 13);
    a += c;
    c -= b;
    c ^= _rotl(b, 4);
    b += a;
    return a;
}

__forceinline unsigned hashString(const char *s, size_t length) {
    const unsigned char *p = reinterpret_cast<const unsigned char *>(s);
    unsigned a, b, c;
    a = b = c = 0x6b6f7265U + static_cast<unsigned>(length);
    size_t remaining = length < 31 ? length : 31;
    if (remaining > 12) {
        a = mixBlock(a, b, c, p);
        remaining -= 12;
        p += 12;
    }
    if (remaining > 12) {
        a = mixBlock(a, b, c, p);
        remaining -= 12;
        p += 12;
    }
    const unsigned *w = reinterpret_cast<const unsigned *>(p);
    switch (remaining) {
    case 12:
        c += w[2];
        // The full tail adds its last word before sharing the eight-byte case.
        goto TailPair;
    case 11:
        c += unsigned(p[10]) << 8;
    case 10:
        c += unsigned(p[9]) << 16;
    case 9:
        c += unsigned(p[8]) << 24;
    case 8:
    TailPair:
        b += w[1];
        a += w[0];
        break;
    case 7:
        b += unsigned(p[6]) << 8;
    case 6:
        b += unsigned(p[5]) << 16;
    case 5:
        b += unsigned(p[4]) << 24;
    case 4:
        a += w[0];
        break;
    case 3:
        a += unsigned(p[2]) << 8;
    case 2:
        a += unsigned(p[1]) << 16;
    case 1:
        a += unsigned(p[0]) << 24;
        break;
    case 0:
        return c;
    }
    c ^= b;
    c -= _rotl(b, 14);
    a ^= c;
    a -= _rotl(c, 11);
    b ^= a;
    b -= _rotr(a, 7);
    c ^= b;
    c -= _rotl(b, 16);
    a ^= c;
    a -= _rotl(c, 4);
    b ^= a;
    b -= _rotl(a, 14);
    c ^= b;
    c -= _rotr(b, 8);
    return c;
}

} // namespace hks
struct lua_State {
    hks::GCHeader header;
    hks::GlobalState *global;
    char callStack[0x30];
    hks::HksObject *top;
    char stackState[0x28];
    hks::HashTable *globals;
};

// src: PC_PDB_2019 0x141a05a90
void hksi_hks_combine(lua_State *state, int count, const char *source) {
    using namespace hks;

    Method scratch;
    memset(&scratch.body, 0, sizeof(scratch.body));
    MethodData &method = scratch.body;
    method.children.header.size = count;
    method.children.data = static_cast<Method **>(
        getMemoryNoHeader(state, method.children.header.size * sizeof(Method *), ChildAllocation));
    method.instructions.header.size = count * 2 + 1;
    method.instructions.data = static_cast<unsigned *>(getMemoryNoHeader(
        state, sizeof(unsigned) * method.instructions.header.size, InstructionAllocation));
    method.signature.m_numRegisters = 2;

    HksObject *inputs = state->top - count;
    for (int i = 0; i < count; ++i) {
        method.children.data[i] = inputs[i].closure->m_method;
        method.instructions.data[2 * i] = (unsigned(OpClosure) << 25) | (unsigned(i) << 8);
        (method.instructions.data + 2 * i)[1] = (unsigned(OpCall) << 25) | (1u << 17) | (1u << 8);
    }
    method.instructions.data[2 * count] = (unsigned(OpReturn) << 25) | (1u << 17);

    HksClosure *closure = createHksClosure(state, &scratch, state->globals);
    HksObject combined;
    combined.type = HksObject::Closure;
    combined.closure = closure;
    HksObject *slot = state->top;
    *slot = combined;
    state->top = slot + 1;

    Method *stored =
        static_cast<Method *>(getMemoryNoSweep(state, sizeof(Method), MethodAllocation));
    stored->copyBody(method);
    closure->m_method = stored;

    if (source) {
        DebugInfo *info =
            static_cast<DebugInfo *>(getMemoryNoHeader(state, sizeof(DebugInfo), DebugAllocation));
        memset(info, 0, sizeof(*info));
        stored->body.m_debug = info;

        size_t length = strlen(source);
        StringTable &strings = state->global->stringTable;
        unsigned hash = hashString(source, length);
        InternString *name = strings.internHashed(state, source, length, hash);
        stored->body.m_debug->source = name;

        // The method name uses just the first nine characters of this label.
        const char *label = "(*combine*)";
        stored->body.m_debug->name =
            state->global->stringTable.internHashed(state, label, 9, hashString(label, 9));
    }
}
} // namespace hkbInternal
}   // namespace f4m_141a05a90

// @f4 0x141a07690
// hkbInternal::hks::CallStack::growApiStack   callstack.cpp:54
namespace f4m_141a076a0 {
namespace hkbInternal {

struct HksObject {
    uint64_t t;
    uint64_t v;
};

struct lua_State;

namespace hks {

enum AllocTypes {
    ALLOC_API_STACK = 0x0F
};

extern "C" void* hkbInternal_hks_getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);
extern "C" void hks_MemoryManager_release(void* self, void* ptr, size_t size, AllocTypes type);
extern "C" void* memcpy_f(void* dst, const void* src, size_t size);
extern "C" void* memset_f(void* dst, int value, size_t size);

struct HksGlobal {
    uint8_t pad00[0x10];
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    union { HksObject* alloc_top; HksObject* volatile vol_alloc_top; };
    HksObject* bottom;
};

struct UpValue {
    uint8_t pad00[0x20];
    HksObject* m_value;
    UpValue* m_next;
};

class CallStack {
public:
    struct ActivationRecord {
        HksObject* m_base;
        uint64_t field08;
        uint64_t field10;
    };

    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const void* m_current_lua_pc;
    const void* m_hook_return_addr;
    int m_hook_level;

    void growApiStack(lua_State* s, int extra);
};

}

struct lua_State {
    uint8_t pad00[0x10];
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
};

namespace hks {

// src: PC_PDB_2019 0x141a076a0
void CallStack::growApiStack(lua_State* s, int extra) {
    int newCount = static_cast<int>((s->m_apistack.alloc_top - s->m_apistack.bottom) * 2 + 5) + extra;
    size_t newBytes = static_cast<size_t>(static_cast<int64_t>(newCount)) * sizeof(HksObject);
    HksObject* newStack = static_cast<HksObject*>(hkbInternal_hks_getMemoryNoHeader(s, newBytes, ALLOC_API_STACK));

    if (s->m_apistack.top + extra <= s->m_apistack.alloc_top) {
        hks_MemoryManager_release(s->m_global, newStack, newBytes, ALLOC_API_STACK);
        return;
    }

    HksObject* oldBottom = s->m_apistack.bottom;
    int baseOffset = static_cast<int>(s->m_apistack.base - oldBottom);
    int topOffset = static_cast<int>(s->m_apistack.top - oldBottom);
    unsigned int oldBytes = (oldBottom == NULL)
        ? 0
        : static_cast<unsigned int>((static_cast<int>(s->m_apistack.vol_alloc_top - oldBottom) + 5) * sizeof(HksObject));

    memcpy_f(newStack, oldBottom, oldBytes);
    memset_f(reinterpret_cast<char*>(newStack) + oldBytes, 0, newBytes - oldBytes);

    for (ptrdiff_t i = static_cast<int>(m_current - m_records); i > -1; --i) {
        m_records[i].m_base = newStack + (m_records[i].m_base - oldBottom);
    }

    for (UpValue* uv = s->pending; uv != NULL; uv = uv->m_next) {
        uv->m_value = newStack + static_cast<int>(uv->m_value - oldBottom);
    }

    s->m_apistack.bottom = newStack;
    s->m_apistack.alloc_top = newStack + (static_cast<int64_t>(newCount) - 5);
    s->m_apistack.base = newStack + baseOffset;
    s->m_apistack.top = newStack + topOffset;
    hks_MemoryManager_release(s->m_global, oldBottom, oldBytes, ALLOC_API_STACK);
}

}
}
}   // namespace f4m_141a076a0

// @f4 0x141a08dd0
// hkbInternal::hks::GarbageCollector::markStruct_common   garbagecollector.cpp:958
namespace f4m_141a08de0 {
// src: PC_PDB_2019 0x141a08de0 (function name, parameter names)

namespace hkbInternal
{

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

struct lua_State;

namespace hks
{

class InternString;
struct HashTable;
struct HksClosure;
struct UserData;
struct cclosure;
class StructInst;
class StructProto;
class StructSlot;

} // namespace hks

// src: PDB 1.10.155 (union, the size, 0x8)
union HksValue
{
    hks::cclosure* cClosure;
    hks::HksClosure* closure;
    hks::UserData* userData;
    hks::HashTable* table;
    hks::StructInst* tstruct;
    hks::InternString* str;
    lua_State* thread;
    void* ptr;
    float number;
    unsigned int native;
    int boolean;
};

// src: PDB 1.10.155 (struct, members at their offsets, the size, 0x10)
struct HksObject
{
    unsigned int t;
    unsigned int unknown004;
    HksValue v;
};

namespace hks
{

enum StructSlotType
{
    HKS_SLOT_NORMAL = 0,
    HKS_SLOT_META = 1,
    HKS_SLOT_BACKING = 2,
    HKS_SLOT_PADDING = 3
};

// src: PDB 1.10.155 (class, member, the size, 0x8)
class GenericChunkHeader
{
public:
    unsigned __int64 m_flags;
};

// src: PDB 1.10.155 (class, base, member, the size, 0x10)
class ChunkHeader : public GenericChunkHeader
{
public:
    ChunkHeader* m_next;
};

// src: PDB 1.10.155 (class, members at their offsets, the size, 0x18)
class StructSlot
{
public:
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    unsigned char unknown00b;
    StructSlotType m_specialSlot;
    unsigned char m_slotIndex;
    unsigned char m_slotPosIndex;
    unsigned char unknown012[6];
};

// src: PDB 1.10.155 (class, members at their offsets, the size, 0x38)
class StructProto
{
public:
    StructSlot* getSlotMaleable(unsigned int index);

    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    unsigned short unknown016;
    InternString* m_name;
    StructSlot m_slots[1];
};

// src: PDB 1.10.155 (class, base, members at their offsets, the size, 0x20)
class StructInst : public ChunkHeader
{
public:
    const StructProto* getProto() const { return reinterpret_cast<const StructProto*>(m_slotStorage[1].ptr); }
    HksObjectType getValueTypePosOffset(const unsigned int offset) const
    {
        unsigned __int64 slot = offset & 7;
        unsigned __int64 index = static_cast<unsigned __int64>(offset) & 0xfffffffffffffff8ULL;
        return static_cast<HksObjectType>(reinterpret_cast<const unsigned char*>(m_slotStorage + index)[slot]);
    }
    HksValue getValuePosOffset(const unsigned int offset) const { return m_slotStorage[offset]; }

    HksValue m_slotStorage[2];
};

// src: PDB 1.10.155 (struct, member, the size, 0x8)
struct VisitData_Header
{
    VisitData_Header* m_prev;
};

// src: PDB 1.10.155 (struct, member, the size, 0x4)
struct ResumeData_Header
{
    HksObjectType m_type;
    unsigned int unknown004;
};

// src: PDB 1.10.155 (struct, members at their offsets, the size, 0x18)
struct ResumeData_StructInst
{
    ResumeData_Header h;
    StructInst* m_struct;
    unsigned int m_slotIndex;
    unsigned int unknown014;
};

// src: PDB 1.10.155 (struct, base member and data member, the size, 0x20)
struct VisitData_StructInst
{
    VisitData_Header h2;
    ResumeData_StructInst m_data;
};

// src: PDB 1.10.155 (class, the size, 0x150)
class GarbageCollector
{
private:
    void markTRegister(HksObject obj, VisitData_Header* prev, unsigned __int64 depthCount);
    void markStruct_extend(StructInst* t, VisitData_Header* prev, unsigned __int64 depthCount);
    void markTable_extend(HashTable* t, VisitData_Header* prev, unsigned __int64 depthCount);
    void markStruct_common(StructInst* t, VisitData_StructInst* visitData, unsigned __int64 depthCount);

    unsigned char unknown000[0x150];
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a08de0
void hkbInternal::hks::GarbageCollector::markStruct_common(StructInst* t, VisitData_StructInst* visitData,
                                                           unsigned __int64 depthCount)
{
    const StructProto* proto = t->getProto();
    unsigned __int64 slotsSize = proto->m_slotsSize;
    unsigned int slotIndex = visitData->m_data.m_slotIndex;
    while (slotIndex < slotsSize)
    {
        const StructSlot* slot = &proto->m_slots[slotIndex];
        if (slot->m_specialSlot == HKS_SLOT_NORMAL)
        {
            if (t->getValueTypePosOffset(slot->m_slotPosIndex) != TNIL)
            {
                HksObject obj;
                obj.t = t->getValueTypePosOffset(slot->m_slotPosIndex) & 0xf;
                obj.v = t->getValuePosOffset(slot->m_slotPosIndex);
                markTRegister(obj, &visitData->h2, depthCount - 1);
            }
        }
        else if (slot->m_specialSlot == HKS_SLOT_META)
        {
            void* ptr = t->m_slotStorage[2].ptr;
            if (ptr)
            {
                if (reinterpret_cast<unsigned __int64>(ptr) & 1)
                    markStruct_extend(reinterpret_cast<StructInst*>(reinterpret_cast<unsigned __int64>(ptr) & ~1ULL),
                                      &visitData->h2, depthCount - 1);
                else
                    markTable_extend(static_cast<HashTable*>(ptr), &visitData->h2, depthCount - 1);
            }
        }
        else if (slot->m_specialSlot == HKS_SLOT_BACKING)
        {
            HashTable* table = t->m_slotStorage[slot->m_slotPosIndex].table;
            if (table)
                markTable_extend(table, &visitData->h2, depthCount - 1);
        }
        visitData->m_data.m_slotIndex = ++slotIndex;
    }
}
}   // namespace f4m_141a08de0

// @f4 0x141a0ad30
// hkbInternal::hks_obj_tolstring   hksobject.cpp:26
#pragma push_macro("hks_final")
#pragma push_macro("hks_mix")
#pragma push_macro("hks_rot")
namespace f4m_141a0ad40 {
extern const char DAT_142df6650[];

namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString
        {
        public:
            uint8_t pad00[8];
            uint64_t m_lengthbits;
            uint32_t m_hash;
            char m_data[1];

            uint64_t getLength() const { return m_lengthbits & 0x3fffffffffffffffULL; }
            const char* getData() const { return m_data; }
        };

        unsigned int hashString(const char* str, uint64_t length);

        class StringTable
        {
        public:
            InternString* internHashed(lua_State* s, const char* str, uint64_t len, unsigned int hash);
            InternString* intern(lua_State* s, const char* str, uint64_t len);
        };

        class HksGlobal
        {
        public:
            uint8_t pad000[0x1a8];
            StringTable m_stringTable;
        };
    }

    union HksValue
    {
        float number;
        hks::InternString* str;
    };

    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct lua_State
    {
        uint8_t pad00[0x10];
        hks::HksGlobal* m_global;
    };

    int hkss_stringPrint(char* buffer, uint64_t size, const char* format, ...);

#define hks_rot(x, k) (((x) << (k)) | ((x) >> (32 - (k))))

#define hks_mix(a, b, c) { a -= c; a ^= hks_rot(c, 4); c += b; b -= a; b ^= hks_rot(a, 6); a += c; c -= b; c ^= hks_rot(b, 8); b += a; a -= c; a ^= hks_rot(c, 16); c += b; b -= a; b ^= hks_rot(a, 19); a += c; c -= b; c ^= hks_rot(b, 4); b += a; }

#define hks_final(a, b, c) { c ^= b; c -= hks_rot(b, 14); a ^= c; a -= hks_rot(c, 11); b ^= a; b -= hks_rot(a, 25); c ^= b; c -= hks_rot(b, 16); a ^= c; a -= hks_rot(c, 4); b ^= a; b -= hks_rot(a, 14); c ^= b; c -= hks_rot(b, 24); }

    __forceinline unsigned int hks::hashString(const char* str, uint64_t length)
    {
        unsigned int a, b, c;
        a = b = c = 0x6b6f7265 + (unsigned int)length;
        uint64_t remaining = length < 31 ? length : 31;
        const unsigned int* k = (const unsigned int*)str;
        if (remaining > 12)
        {
            a += k[0];
            b += k[1];
            c += k[2];
            hks_mix(a, b, c);
            remaining -= 12;
            k += 3;
            if (remaining > 12)
            {
                a += k[0];
                b += k[1];
                c += k[2];
                hks_mix(a, b, c);
                remaining -= 12;
                k += 3;
            }
        }
        const unsigned char* k8 = (const unsigned char*)k;
        switch (remaining)
        {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += ((unsigned int)k8[10]) << 8;
        case 10: c += ((unsigned int)k8[9]) << 16;
        case 9:  c += ((unsigned int)k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += ((unsigned int)k8[6]) << 8;
        case 6:  b += ((unsigned int)k8[5]) << 16;
        case 5:  b += ((unsigned int)k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += ((unsigned int)k8[2]) << 8;
        case 2:  a += ((unsigned int)k8[1]) << 16;
        case 1:  a += ((unsigned int)k8[0]) << 24; break;
        case 0:  return c;
        }
        hks_final(a, b, c);
        return c;
    }

    __forceinline hks::InternString* hks::StringTable::intern(lua_State* s, const char* str, uint64_t len)
    {
        return internHashed(s, str, len, hashString(str, len));
    }

    // src: PC_PDB_2019 0x141a0ad40
    const char* hks_obj_tolstring(lua_State* s, HksObject* obj, uint64_t* len)
    {
        int type = obj->t & 0xf;
        switch (type)
        {
        case 3:
        {
            char buff[256];
            uint64_t l = hkss_stringPrint(buff, sizeof(buff), DAT_142df6650, (double)obj->v.number);
            hks::InternString* str = s->m_global->m_stringTable.intern(s, buff, l);
            if (len)
                *len = str->getLength();
            obj->v.str = str;
            obj->t = 4;
            return str->getData();
        }
        case 4:
        {
            hks::InternString* str = obj->v.str;
            if (len)
                *len = str->getLength();
            return str->getData();
        }
        default:
            if (len)
                *len = 0;
            return 0;
        }
    }
}
}   // namespace f4m_141a0ad40
#pragma pop_macro("hks_final")
#pragma pop_macro("hks_mix")
#pragma pop_macro("hks_rot")

// @f4 0x141a0b350
// hkbInternal::hks_obj_setfenv   hksobject.cpp:192
namespace f4m_141a0b360 {
struct Node_141a0b360 {
    uint8_t unk00[0x10];
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20[0x50];
    uint64_t unk70;
    uint64_t unk78;
};

struct Context_141a0b360 {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

struct Event_141a0b360 {
    uint32_t type;
    uint8_t unk04[4];
    Node_141a0b360* node;
};

struct Payload_141a0b360 {
    uint64_t unk00;
    uint64_t unk08;
};

void hks_GarbageCollector_writeBarrier(void* lock, Node_141a0b360* node);

int hkbInternal_hks_obj_setfenv(Context_141a0b360* context, Event_141a0b360* event, Payload_141a0b360* payload)
{
    uint32_t type = event->type & 0xf;

    if (type == 9) {
        event->node->unk18 = payload->unk08;
        void* lock = context->unk10 + 0x58;
        if (*(uint32_t*)((uint8_t*)lock + 0x60) == 1)
            hks_GarbageCollector_writeBarrier(lock, event->node);
        return 1;
    }
    if (type == 8) {
        Node_141a0b360* node = event->node;
        node->unk70 = payload->unk00;
        node->unk78 = payload->unk08;
        void* lock = context->unk10 + 0x58;
        if (*(uint32_t*)((uint8_t*)lock + 0x60) == 1)
            hks_GarbageCollector_writeBarrier(lock, event->node);
        return 1;
    }
    if (type == 7) {
        Node_141a0b360* node = event->node;
        node->unk10 = payload->unk08;
        void* lock = context->unk10 + 0x58;
        if (*(uint32_t*)((uint8_t*)lock + 0x60) == 1)
            hks_GarbageCollector_writeBarrier(lock, node);
        return 1;
    }
    if (type == 0xa) {
        event->node->unk18 = payload->unk08;
        void* lock = context->unk10 + 0x58;
        if (*(uint32_t*)((uint8_t*)lock + 0x60) == 1)
            hks_GarbageCollector_writeBarrier(lock, event->node);
        return 1;
    }
    return 0;
}
}   // namespace f4m_141a0b360

// @f4 0x141a0b670
// hkbInternal::hks_obj_getfield   hksobject.cpp:273
namespace f4m_141a0b680 {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
struct StructInst;
struct InternString;
}

struct hksInstruction;

// src: PC_PDB_2019 hkbInternal::HksValue
union HksValue
{
    hks::cclosure* cClosure;
    hks::HksClosure* closure;
    hks::UserData* userData;
    hks::HashTable* table;
    hks::StructInst* tstruct;
    hks::InternString* str;
    lua_State* thread;
    void* ptr;
    float number;
    unsigned int native;
    int boolean;
};

// src: PC_PDB_2019 hkbInternal::HksObject
struct HksObject
{
    unsigned int t;
    HksValue v;
};

// src: PC_PDB_2019 hkbInternal::HksObjectType (values as the code tests them: the low nibble of HksObject::t)
enum HksObjectType
{
    HKS_NIL = 0x0,
    HKS_TABLE = 0x5,
    HKS_STRUCT = 0xc
};

namespace hks
{

// src: PC_PDB_2019 hkbInternal::hks::HashTable (fields as 0x141a1baa0 reads them)
struct HashTable
{
    unsigned int unk00[7];
    unsigned int m_mask;
    struct HashEntry
    {
        HksObject key;
        HksObject value;
    };
    HashEntry* m_entries;
    HksObject getByString(HksObject key) const;
};

extern const HksObject hkbInternal_hks_NilValue;

// src: reasoned from 0x141a36e80 (hkbInternal::hks pointer hash: folded twice, then masked)
unsigned int hkbInternal_hks_STRING_HASH(unsigned long long mask, const void* pointer)
{
    unsigned long long h = (unsigned long long)pointer;
    h ^= h >> 3;
    h ^= h >> 5;
    return (unsigned int)(h & mask);
}

// The table lookup is carried in this file: the target compiles to the game's bytes only when the compiler can see the
// whole body of this call (hash included), because then it keeps the by-value arguments of the inlined helper in their
// parameter homes after the call. Reconstructed from the function's code; not compared.
// src: PC_PDB_2019 0x141a1baa0
// @f4-second-body 0x141a1baa0
HksObject HashTable::getByString(HksObject key) const
{
    const HashEntry* entries = m_entries;
    if (entries == NULL)
        return hkbInternal_hks_NilValue;
    const unsigned int mask = m_mask;
    const void* pointer = key.v.ptr;
    const unsigned int hash = hkbInternal_hks_STRING_HASH(mask, pointer);
    const unsigned int type = key.t & 0xf;
    const HashEntry* entry = entries + hash;
    while (entry != NULL)
    {
        HksObject entryKey;
        entryKey.t = entry->key.t;
        entryKey.v = entry->key.v;
        if ((entryKey.t & 0xf) == type)
        {
            bool same;
            switch (type)
            {
            case HKS_TABLE:
            case HKS_STRUCT:
                same = entryKey.v.ptr == pointer;
                break;
            case HKS_NIL:
                same = true;
                break;
            default:
                same = entryKey.v.native == key.v.native && entryKey.v.ptr == pointer;
                break;
            }
            if (same)
            {
                HksObject value;
                value.t = entry->value.t;
                value.v = entry->value.v;
                return value;
            }
        }
        // the link to the next entry of the bucket is kept in front of the entry array, one slot per entry
        const unsigned long long index = (unsigned long long)(entry - entries);
        const HashEntry* const* links = (const HashEntry* const*)entries;
        entry = *(links - index - 1);
    }
    return hkbInternal_hks_NilValue;
}

// src: PC_PDB_2019 hkbInternal::hks::StructInst
struct StructInst
{
    // Q14: noalias on the struct lookup: only with it do the key and table copies of the inlined helper share one
    // slot each, as in the game
    __declspec(noalias) HksObject getByString(HksObject key) const;
};

HksObject gettable_event_string_outofline_table(lua_State* s, HksObject table, HksObject key, const hksInstruction* instr, unsigned int loopCount);
HksObject gettable_event_string_outofline_struct(lua_State* s, HksObject table, HksObject key, const hksInstruction* instr, unsigned int loopCount);
HksObject gettable_event_string_outofline_other(lua_State* s, HksObject table, HksObject key, const hksInstruction* instr, unsigned int loopCount);

// src: reasoned (type tag tests on a copy of the object)
__forceinline bool hksIsTable(HksObject o)
{
    return (o.t & 0xf) == HKS_TABLE;
}

__forceinline bool hksIsStruct(HksObject o)
{
    return (o.t & 0xf) == HKS_STRUCT;
}

// Q14: the container pointer is taken from a copy of the object (the game loads the whole object for it)
__forceinline HashTable* hksTableOf(HksObject o)
{
    return o.v.table;
}

__forceinline StructInst* hksStructOf(HksObject o)
{
    return o.v.tstruct;
}

// src: PC_PDB_2019 0x141a50b40 hkbInternal::hks::gettable_event_string
__forceinline HksObject gettable_event_string(lua_State* s, HksObject table, HksObject key, const hksInstruction* pc, unsigned int count)
{
    if (hksIsTable(table))
    {
        // Q14: the found value's scope ends before the slow path
        {
            HksObject result = hksTableOf(table)->getByString(key);
            if ((result.t & 0xf) != HKS_NIL)
                return result;
        }
        return gettable_event_string_outofline_table(s, table, key, pc, count);
    }
    if (hksIsStruct(table))
    {
        // Q14: the found value's scope ends before the slow path
        {
            HksObject result = hksStructOf(table)->getByString(key);
            if ((result.t & 0xf) != HKS_NIL)
                return result;
        }
        return gettable_event_string_outofline_struct(s, table, key, pc, count);
    }
    return gettable_event_string_outofline_other(s, table, key, pc, count);
}
}

// src: PC_PDB_2019 0x141a0b680
HksObject hks_obj_getfield(lua_State* s, HksObject table, HksObject key)
{
    return hks::gettable_event_string(s, table, key, NULL, 0x20);
}
}
}   // namespace f4m_141a0b680

// @f4 0x141a0bb50
// hkbInternal::hks_obj_gc_write_barrier   hksobject.cpp:566
namespace f4m_141a0bb60 {
struct Inner_141a0bb60
{
    char pad00[0x60];
    int unk60;
};

struct Outer_141a0bb60
{
    char pad00[0x10];
    char* unk10;
};

void hks_GarbageCollector_writeBarrier(void* arg);

void hkbInternal_hks_obj_gc_write_barrier(Outer_141a0bb60* outer)
{
    Inner_141a0bb60* inner = (Inner_141a0bb60*)(outer->unk10 + 0x58);
    if (inner->unk60 == 1)
        hks_GarbageCollector_writeBarrier(inner);
}
}   // namespace f4m_141a0bb60

// @f4 0x141a0bc20
// hkbInternal::hks_obj_rawsetslot_outofline   hksobject_struct.cpp:83
namespace f4m_141a0bc30 {
namespace hkbInternal {
struct lua_State;
namespace hks {
class InternString;
class StructInst;
class StructProto;
class GenericChunkHeader {
public:
    unsigned __int64 m_flags;
};
class ChunkHeader : public GenericChunkHeader {
public:
    ChunkHeader* m_next;
};
}
union HksValue {
    hks::StructInst* structure;
    hks::StructProto* proto;
    unsigned char tags[8];
};
struct HksObject {
    unsigned int t;
    HksValue v;
};
namespace hks {
class StructSlot {
public:
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    int m_specialSlot;
    unsigned char m_slotIndex, m_slotPosIndex;
};
class StructProto {
public:
    size_t m_slotsSize;
    int m_hasMeta, m_hasBacking, m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    StructSlot m_slots[1];

    const StructSlot* findSlot(InternString* name) const {
        for (size_t i = 0; i < m_slotsSize; ++i) {
            if (m_slots[i].m_name == name)
                return &m_slots[i];
        }
        return 0;
    }
};
class StructInst : public ChunkHeader {
public:
    // The allocation appends slot groups after the two header slots.
    HksValue m_slotStorage[2];
    StructProto* proto() const { return m_slotStorage[1].proto; }
    void set(const StructSlot* slot, const HksObject* value) {
        const unsigned int pos = slot->m_slotPosIndex;
        m_slotStorage[pos & ~size_t(7)].tags[pos % 8] = value->t & 15;
        m_slotStorage[slot->m_slotPosIndex] = value->v;
    }
};
class GarbageCollector {
public:
    unsigned char collectorData[0x60];
    int m_phase;
    void writeBarrier(const GenericChunkHeader*, const HksObject*);
};
struct HksGlobal {
    unsigned char memoryManager[0x58];
    GarbageCollector m_collector;
};
namespace StructUtil {
void throwTypeError(lua_State*, const StructSlot*, const HksObject*, const char*, ...);
}
}
struct lua_State {
    hks::ChunkHeader m_header;
    hks::HksGlobal* m_global;
    unsigned char callStack[0x30];
    struct ApiStack { HksObject* top; HksObject* base; HksObject* allocTop; HksObject* bottom; } m_apistack;
};
extern const char DAT_142dfab70[47]; // Error text for assignment to a missing slot.
void hksi_lua_pushlstring(lua_State*, const char*, size_t);
int hksi_lua_error(lua_State*);

// src: PC_PDB_2019 0x141a0bc30
void hks_obj_rawsetslot_outofline(lua_State* s, hks::StructInst* st, hks::InternString* iname)
{
    const hks::StructSlot* slot = st->proto()->findSlot(iname);
    if (!slot) {
        hksi_lua_pushlstring(s, DAT_142dfab70, sizeof(DAT_142dfab70) - 1);
        hksi_lua_error(s);
        return;
    }

    const HksObject* top = s->m_apistack.top;
    const HksObject* value = top - 1;
    unsigned int type = top[-1].t & 15;
    if (type && slot->m_type &&
        (type != slot->m_type ||
         (slot->m_type == 12 && value->v.structure->proto()->m_protoIndex != slot->m_protoIndex))) {
        hks::StructUtil::throwTypeError(s, slot, value, "Assignment check in hks_rawsetslot failed:");
    }
    st->set(slot, value);
    hks::GarbageCollector& gc = s->m_global->m_collector;
    if (gc.m_phase == 1)
        gc.writeBarrier(st, value);
}
}
}   // namespace f4m_141a0bc30

// @f4 0x141a0c310
// hkbInternal::hks::StructProto::isEqualForLoading   hksstruct.cpp:922
namespace f4m_141a0c320 {
extern const char *hkbInternal_hks_s_compilerTypeName[];

namespace hkbInternal {
struct lua_State;
const char *hksi_lua_pushfstring(lua_State *, const char *, ...);
namespace hks {
class InternString {
  public:
    void *m_next;
    size_t m_lengthbits;
    unsigned m_hash;
    char m_data[30];
};
class StructSlot {
  public:
    InternString *m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    int m_specialSlot;
    unsigned char m_slotIndex, m_slotPosIndex;
    const char *getUserFriendlyName() const;
};
class StructProto {
  public:
    size_t m_slotsSize;
    int m_hasMeta, m_hasBacking, m_isForward;
    unsigned short m_protoIndex;
    InternString *m_name;
    StructSlot m_slots[1];
    static InternString *getLoadedSlotName(lua_State *, int, const StructSlot *);
    static int isEqualForLoading(lua_State *, int, const StructProto *, const StructProto *);
};
namespace StructUtil {
const StructProto *findProto(lua_State *, unsigned);
}
// src: PC_PDB_2019 0x141a0c320
int StructProto::isEqualForLoading(lua_State *s, int storagePlace, const StructProto *vmProto,
                                   const StructProto *loadedProto) {
    if (!vmProto)
        return 1;
    if (vmProto->m_slotsSize != loadedProto->m_slotsSize) {
        hksi_lua_pushfstring(s,
                             "Conflict when loading structure prototype '%s': %i slots in the "
                             "loaded version, but %i slots in the VM",
                             vmProto->m_name->m_data, loadedProto->m_slotsSize - 3,
                             vmProto->m_slotsSize - 3);
        return 0;
    }
    if (vmProto->m_hasMeta != loadedProto->m_hasMeta) {
        hksi_lua_pushfstring(s,
                             "Conflict when loading structure prototype '%s': meta slot exists in "
                             "the %s, but not in the %s",
                             vmProto->m_name->m_data, vmProto->m_hasMeta ? "VM" : "loaded version",
                             vmProto->m_hasMeta ? "loaded version" : "VM");
        return 0;
    }
    if (vmProto->m_hasBacking != loadedProto->m_hasBacking) {
        hksi_lua_pushfstring(s,
                             "Conflict when loading structure prototype '%s': proxytable option "
                             "defined in the %s, but not in the %s",
                             vmProto->m_name->m_data,
                             vmProto->m_hasBacking ? "VM" : "loaded version",
                             vmProto->m_hasBacking ? "loaded version" : "VM");
        return 0;
    }
    for (size_t i = 0; i < vmProto->m_slotsSize; ++i) {
        const StructSlot &vm = vmProto->m_slots[i], &loaded = loadedProto->m_slots[i];
        if (vm.m_name != loaded.m_name) {
            hksi_lua_pushfstring(s,
                                 "Conflict when loading structure prototype '%s': name or slot "
                                 "order conflict; VM slot is '%s', loaded slot is '%s'",
                                 vmProto->m_name->m_data, vm.getUserFriendlyName(),
                                 loaded.getUserFriendlyName());
            return 0;
        }
        if (vm.m_type != loaded.m_type) {
            const char *loadedType, *vmType;
            if (!loaded.m_type) {
                loadedType = vmType = hkbInternal_hks_s_compilerTypeName[0];
            } else {
                loadedType = loaded.m_type != 12
                                 ? hkbInternal_hks_s_compilerTypeName[loaded.m_type + 2]
                                 : getLoadedSlotName(s, storagePlace, &loaded)->m_data;
                vmType = hkbInternal_hks_s_compilerTypeName[0];
            }
            if (vm.m_type)
                vmType = vm.m_type != 12
                             ? hkbInternal_hks_s_compilerTypeName[vm.m_type + 2]
                             : StructUtil::findProto(s, vm.m_protoIndex)->m_name->m_data;
            hksi_lua_pushfstring(
                s,
                "Conflict when loading structure prototype '%s': slot '%s' defined with type '%s' "
                "in the VM, but with type '%s' in the loaded version",
                vmProto->m_name->m_data, vm.getUserFriendlyName(), vmType, loadedType);
            return 0;
        }
        if (vm.m_specialSlot != loaded.m_specialSlot) {
            hksi_lua_pushfstring(
                s,
                "Conflict when loading structure prototype '%s': slot '%s' differs in internal "
                "definition. Are you using a different Havok Script VM package?",
                vmProto->m_name->m_data, vm.getUserFriendlyName());
            return 0;
        }
        if (vm.m_slotPosIndex != loaded.m_slotPosIndex) {
            hksi_lua_pushfstring(
                s,
                "Conflict when loading structure prototype '%s': structure layout differs on slot "
                "'%s'. Are you using a different Havok Script VM package?",
                vmProto->m_name->m_data, vm.getUserFriendlyName());
            return 0;
        }
        if (vm.m_type == 12) {
            InternString *vmName = StructUtil::findProto(s, vm.m_protoIndex)->m_name;
            InternString *loadedName = getLoadedSlotName(s, storagePlace, &loaded);
            if (vmName != loadedName) {
                hksi_lua_pushfstring(s,
                                     "Conflict when loading structure prototype '%s': slot '%s' "
                                     "listed as containing structure '%s' in the VM, and structure "
                                     "'%s' in the loaded version.",
                                     vmProto->m_name->m_data, vm.getUserFriendlyName(),
                                     vmName->m_data, loadedName->m_data);
                return 0;
            }
        }
    }
    return 1;
}
}
}
}   // namespace f4m_141a0c320

// @f4 0x141a0e380
// hkbInternal::hks::StructUtil::throwTypeError   hksstruct.cpp:1268
namespace f4m_141a0e390 {
extern "C" __int64 hks_StructUtil_findProto_2(__int64, uint32_t);
extern "C" int hks_StructUtil_throwTypeError_2(__int64, int, __int64, int, __int64, __int64, __int64);

__forceinline void Help_1(__int64 slot, __int64& proto1, __int64 state)
{
    uint32_t arg = *(uint16_t*)((char*)slot + 8);
    proto1 = hks_StructUtil_findProto_2(state, arg);
}

static inline void Help_2(uint8_t& valueType, __int64& slot, __int64& proto1, __int64& state, uint32_t& slotType, __int64& proto2, __int64& fmt, va_list& args)
{
    if ((valueType & valueType) == 12)
    {
        Help_1(slot, proto1, state);
    }
    hks_StructUtil_throwTypeError_2(state, valueType, proto1, (int)slotType, proto2, fmt, (__int64)args);
}

static __forceinline void Help_3(va_list& args)
{
    va_end(args);
}

void hks_StructUtil_throwTypeError(__int64 state, __int64 slot, __int64 object, __int64 format, ...)
{
    __int64 fmt;
    fmt = format;
    va_list args;
    va_start(args, format);
    {
      uint32_t slotType = *(uint32_t*)object & 0xf;

      __int64 proto2;
      __int64 proto = 0;
      if (slotType == 12)
      {
          __int64 holder = *(__int64*)((char*)object + 8);
          proto2 = *(__int64*)((char*)holder + 0x18);
      }
      else
      {
          proto2 = proto;
      }
      auto t1 = (char*)slot;
      uint8_t valueType = *(uint8_t*)(t1 + 0xa);
      Help_2(valueType, slot, (proto), state, slotType, proto2, fmt, args);
    }
    Help_3(args);
}
}   // namespace f4m_141a0e390

// @f4 0x141a0ea00
// hkbInternal::luaopen_string   lib-string.cpp:806
namespace f4m_141a0ea10 {
// Havok Script (hks) string library: luaopen_string, as Lua 5.1's lstrlib.c, with hks's precompiled
// string.format pattern and its stack inlines.
namespace hkbInternal
{
    struct lua_State;
    typedef int (*lua_CFunction)(lua_State* L);

    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        void* v;
    };

    struct luaL_Reg
    {
        const char* name;
        lua_CFunction func;
    };

    struct lua_State
    {
        uint8_t pad0000[0x48];
        HksObject* m_top;    // 0x48
        HksObject* m_base;   // 0x50
    };

    namespace hks
    {
        struct rg_state;
        rg_state* parse_pattern(lua_State* L, const char* pattern, size_t len, int flags, char* error);
    }

    void hksL_register(lua_State* L, const char* libname, const luaL_Reg* l, int nup);
    void hksi_lua_pushlstring(lua_State* L, const char* s, size_t l);
    void hks_pushcclosure(lua_State* L, lua_CFunction fn, int n, const char* name, int treatAsStatic, int unk);
    void hks_obj_settable(lua_State* L, const HksObject* t, const HksObject* k, const HksObject* v);
    int hks_obj_setmetatable(lua_State* L, const HksObject* obj, const HksObject* mt);
    void lua_createtable(lua_State* L, int narr, int nrec);
}

extern const hkbInternal::luaL_Reg string_functions[];   // strlib
extern const char* s_pattern;                     // the pattern string.format scans its format strings with
int hkbInternal_hks_string_format(hkbInternal::lua_State* L);         // str_format

namespace hkbInternal
{
    __forceinline void hksi_lua_pushvalue(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        *top = top[idx];
        L->m_top = top + 1;
    }

    // t[k] = v for t at idx, k and v the two top values; pops k and v
    __forceinline void hksi_lua_settable(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        hks_obj_settable(L, top + idx, top - 2, top - 1);
        L->m_top -= 2;
    }

    __forceinline void hksi_lua_setmetatable(lua_State* L, int objindex)
    {
        HksObject* const& top = L->m_top;
        const HksObject* obj = top + objindex;
        if (obj >= L->m_base)
        {
            hks_obj_setmetatable(L, obj, L->m_top - 1);
            L->m_top -= 1;
        }
    }

    __forceinline void hksi_lua_pop(lua_State* L, int n)
    {
        L->m_top -= n;
    }

    __forceinline void createmetatable(lua_State* L)
    {
        hksi_lua_pushlstring(L, "__index", sizeof("__index") - 1);
        lua_createtable(L, 0, 1);   // create metatable for strings
        hksi_lua_pushvalue(L, -2);   // a dummy string
        hksi_lua_pushvalue(L, -4);   // string library...
        hksi_lua_settable(L, -3);   // ...is the __index metamethod
        hksi_lua_setmetatable(L, -2);   // set the string metatable
        hksi_lua_pop(L, 1);   // pop dummy string
    }

    // src: PC_PDB_2019 0x141a0ea10
    int luaopen_string(lua_State* L)
    {
        hksL_register(L, "string", string_functions, 1);
        hksi_lua_pushlstring(L, "format", sizeof("format") - 1);
        hks::parse_pattern(L, s_pattern, strlen(s_pattern), 0, 0);   // precompiled format pattern, the upvalue
        hks_pushcclosure(L, hkbInternal_hks_string_format, 1, "string.format", 1, 0);
        hksi_lua_settable(L, -3);   // string.format
        createmetatable(L);
        return 1;
    }
}
}   // namespace f4m_141a0ea10

// @f4 0x141a0ecd0
// hkbInternal::luaopen_package   lib-package.cpp:511
namespace f4m_141a0ece0 {
// src: PC_PDB_2019 0x141a0ece0 hkbInternal::luaopen_package
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
struct lua_State;
typedef int (*lua_CFunction)(lua_State*);
struct luaL_Reg { const char* name; lua_CFunction func; };
namespace hks {
struct ChunkHeader { char pad[0x10]; };
struct HksGlobal;
struct CallStack { char pad[0x30]; };
struct ApiStack { HksObject* top; HksObject* base; HksObject* alloc_top; HksObject* bottom; };
}
struct lua_State : hks::ChunkHeader {
  hks::HksGlobal* m_global;
  hks::CallStack m_callStack;
  hks::ApiStack m_apistack;
  void* pending;
  HksObject globals;
  HksObject m_cEnv;
};
void hksL_register(lua_State* s, const char* libname, const luaL_Reg* l, int nup);
void hks_pushcclosure(lua_State* s, lua_CFunction fn, int n, const char* name, int a, int b);
void hks_obj_rawseti(lua_State* s, const HksObject* t, int n, const HksObject* v);
void hks_obj_rawset(lua_State* s, const HksObject* t, const HksObject* k, const HksObject* v);
void hksi_lua_setfield(lua_State* s, int idx, const char* k);
const char* luaL_findtable(lua_State* s, int idx, const char* fname, int szhint);
HksObject hks_obj_newlstringhashed(lua_State* s, const char* str, unsigned long long l, unsigned int hash);
}
int hkbInternal_lua_createtable(hkbInternal::lua_State* s, int narr, int nrec);
extern const hkbInternal::luaL_Reg pkg_gbl_fxns[];
extern const hkbInternal::luaL_Reg pkgs_fnregs[];
extern const hkbInternal::luaL_Reg pkg_loaders[];
namespace hkbInternal {
static inline void PushString(lua_State* s, const char* str, unsigned long long l, unsigned int h)
{
  HksObject o = hks_obj_newlstringhashed(s, str, l, h);
  HksObject* t = s->m_apistack.top;
  *t = o;
  s->m_apistack.top = t + 1;
}
int luaopen_package(lua_State* s)
{
  HksObject* t = s->m_apistack.top;
  *t = s->globals;
  s->m_apistack.top = t + 1;
  hksL_register(s, 0, pkg_gbl_fxns, 1);
  s->m_apistack.top -= 1;
  hksL_register(s, "package", pkgs_fnregs, 1);
  hkbInternal_lua_createtable(s, 4, 0);
  for (int i = 0; pkg_loaders[i].func; i++) {
    hks_pushcclosure(s, pkg_loaders[i].func, 0, pkg_loaders[i].name, 1, 0);
    hks_obj_rawseti(s, s->m_apistack.top - 2, i + 1, s->m_apistack.top - 1);
    s->m_apistack.top -= 1;
  }
  hksi_lua_setfield(s, -2, "loaders");
  luaL_findtable(s, -10000, "_LOADED", 2);
  hksi_lua_setfield(s, -2, "loaded");
  PushString(s, "preload", 7, 0x4f73d2f3);
  hkbInternal_lua_createtable(s, 0, 1);
  hks_obj_rawset(s, s->m_apistack.top - 3, s->m_apistack.top - 2, s->m_apistack.top - 1);
  s->m_apistack.top -= 2;
  PushString(s, "path", 4, 0x3658f3c4);
  PushString(s, ".\\?.lua;!\\?.lua;!\\init.lua;", 0x1b, 0x36f295cb);
  hks_obj_rawset(s, s->m_apistack.top - 3, s->m_apistack.top - 2, s->m_apistack.top - 1);
  s->m_apistack.top -= 2;
  PushString(s, "cpath", 5, 0xc7ffc163);
  PushString(s, ".\\?.dll;!\\?.dll;!\\loadall.dll;", 0x1e, 0x4bde614a);
  hks_obj_rawset(s, s->m_apistack.top - 3, s->m_apistack.top - 2, s->m_apistack.top - 1);
  s->m_apistack.top -= 2;
  return 1;
}
}
}   // namespace f4m_141a0ece0

// @f4 0x141a0f2a0
// hkbInternal::hksi_luaL_addvalue   vm-aux.cpp:161
namespace f4m_141a0f2b0 {
namespace hkbInternal {

struct HksObject {
    uint64_t t;
    uint64_t v;
};

struct ApiStackStub {
    HksObject* top;
    HksObject* base;
    uint8_t unk10[0x10];
};

struct lua_State {
    uint8_t unk00[0x48];
    ApiStackStub m_apistack;     // +0x48
    uint8_t unk68[0xe8 - 0x68];
};

struct luaL_Buffer {
    char* p;
    int lvl;
    lua_State* L;
    char buffer[512];
};

const char* hks_obj_tolstring(lua_State* L, HksObject* obj, size_t* len);
struct HksBuffer;
void hksi_bufferToStack(HksBuffer* B);
void hksi_luaL_addlstring(luaL_Buffer* B, const char* s, size_t l);

__forceinline const char* lua_tolstring(lua_State* L, size_t* len)
{
    HksObject* o = L->m_apistack.top - 1;
    if (o < L->m_apistack.base)
        return 0;
    return hks_obj_tolstring(L, o, len);
}

__forceinline int lua_gettop(lua_State* L)
{
    return (int)(L->m_apistack.top - L->m_apistack.base);
}

__forceinline void lua_insert(lua_State* L, int idx)
{
    HksObject* top = L->m_apistack.top;
    int c = idx > 0 ? lua_gettop(L) - idx + 1 : -idx;
    __int64 count = c;
    HksObject value = top[-1];
    for (__int64 i = 1; i < count; ++i)
        top[-i] = top[-i - 1];
    top[-count] = value;
    L->m_apistack.top = top;
}

__forceinline void lua_remove(lua_State* L, int idx)
{
    HksObject* top = L->m_apistack.top;
    int r = idx;
    if (idx > 0)
        r = idx - (int)(top - L->m_apistack.base) - 1;
    __int64 rel = r;
    if (rel < 0) {
        for (__int64 i = rel; i < 0; ++i)
            top[i] = top[i + 1];
    }
    L->m_apistack.top = top - 1;
}

// src: PC_PDB_2019 0x141a0f2b0
void hksi_luaL_addvalue(luaL_Buffer* buffer)
{
    size_t length;
    const char* s = lua_tolstring(buffer->L, &length);
    size_t room = (size_t)(buffer->buffer + 512 - buffer->p);
    size_t remaining = length;
    size_t n = room > remaining ? remaining : room;
    if (n) {
        memcpy(buffer->p, s, n);
        buffer->p += n;
        s += n;
        remaining -= n;
    }
    if (remaining == 0) {
        buffer->L->m_apistack.top--;
        return;
    }
    int idx = lua_gettop(buffer->L) - buffer->lvl - 1;
    lua_insert(buffer->L, idx);
    hksi_bufferToStack((HksBuffer*)buffer);
    hksi_luaL_addlstring(buffer, s, remaining);
    lua_remove(buffer->L, idx);
}

}
}   // namespace f4m_141a0f2b0

// @f4 0x141a0f8c0
// hkbInternal::luaL_checkudata   vm-aux.cpp:445
namespace f4m_141a0f8d0 {
// Havok Script (hks) auxiliary library: luaL_checkudata, as Lua 5.1's lauxlib.c, with the hks stack inlines.
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        void* v;
    };

    struct lua_State
    {
        uint8_t pad0000[0x48];
        HksObject* m_top;     // 0x48
        HksObject* m_base;    // 0x50
    };

    int hksi_lua_isuserdata(lua_State* L, int idx);
    int hksi_lua_getmetatable(lua_State* L, int idx);
    void* hksi_lua_touserdata(lua_State* L, int idx);
    void luaL_getmetatable(lua_State* L, const char* tname);
    int luaL_typerror(lua_State* L, int narg, const char* tname);
    int hks_obj_rawequal(lua_State* L, const HksObject* t1, const HksObject* t2);

    inline const HksObject* hks_stackslot(lua_State* L, int idx, int& invalid)
    {
        const HksObject* o = L->m_top + idx;
        if (o >= L->m_base)
        {
            invalid = 0;
            return o;
        }
        invalid = 1;
        return 0;
    }

    inline int hksi_lua_rawequal(lua_State* L, int idx1, int idx2)
    {
        int bad1, bad2;
        const HksObject* o1 = hks_stackslot(L, idx1, bad1);
        const HksObject* o2 = hks_stackslot(L, idx2, bad2);
        int result = 0;
        if (!bad1 && !bad2)
            result = hks_obj_rawequal(L, o1, o2);
        return result;
    }

    inline void hksi_lua_pop(lua_State* L, int n)
    {
        L->m_top -= n;
    }

    // src: PC_PDB_2019 0x141a0f8d0
    void* luaL_checkudata(lua_State* L, int ud, const char* tname)
    {
        if (hksi_lua_isuserdata(L, ud))
        {
            if (hksi_lua_getmetatable(L, ud))   // does it have a metatable?
            {
                luaL_getmetatable(L, tname);   // get correct metatable
                HksObject* top = L->m_top;
                int equal = hksi_lua_rawequal(L, -1, -2);
                L->m_top = top - 2;   // remove both metatables
                if (equal)   // does it have the correct mt?
                    return hksi_lua_touserdata(L, ud);
            }
        }
        luaL_typerror(L, ud, tname);   // else error
        return 0;   // to avoid warnings
    }
}
}   // namespace f4m_141a0f8d0

// @f4 0x141a0feb0
// hkbInternal::luaL_newmetatable   vm-aux.cpp:864
namespace f4m_141a0fec0 {
namespace hkbInternal
{
struct lua_State;


struct HksObject
{
    unsigned int typeTag;   
    union
    {
        void* ptr;
        float number;
        bool boolean;
    } v;              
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


struct HksGlobal
{
    char unk000[0x1c8];
    HksObject m_registry;   
};
}


struct lua_State
{
    char unk00[0x10];            
    hks::HksGlobal* m_global;    
    char unk18[0x30];            
    hks::ApiStack m_apistack;    
    char unk68[0xe8 - 0x68];
};

void hksi_lua_pushlstring(lua_State* s, const char* str, unsigned __int64 len);
void hksi_lua_setfield(lua_State* s, int index, const char* k);
HksObject hks_obj_getfield(lua_State* s, HksObject t, HksObject k);
void lua_createtable(lua_State* s, int narr, int nrec);

int luaL_newmetatable(lua_State* s, const char* tname);
}


int hkbInternal::luaL_newmetatable(lua_State* s, const char* tname)
{
    
    HksObject registry = s->m_global->m_registry;
    if (!tname)
    {
        hks::ApiStack& a = s->m_apistack;
        HksObject* slot = a.top;
        slot->typeTag = 0;
        a.top = slot + 1;
    }
    else
        hksi_lua_pushlstring(s, tname, strlen(tname));
    HksObject result = hks_obj_getfield(s, registry, s->m_apistack.top[-1]);
    HksObject* top = s->m_apistack.top;
    s->m_apistack.top = top - 1;
    top--;
    *top++ = result;
    s->m_apistack.top = top;

    
    HksObject* value = s->m_apistack.top - 1;
    if (value < s->m_apistack.base || (value->typeTag & 0xf) != 0)
        return 0;
    s->m_apistack.top = value;

    lua_createtable(s, 0, 0);
    HksObject* newTop = s->m_apistack.top;
    newTop[0] = newTop[-1];
    s->m_apistack.top = newTop + 1;
    hksi_lua_setfield(s, -10000, tname);
    return 1;
}
}   // namespace f4m_141a0fec0

// @f4 0x141a10bf0
// hkbInternal::hksL_tostring   vm-aux.cpp:1409
namespace f4m_141a10c00 {
extern const char DAT_142c937ec[];
extern const char DAT_142c937f4[];
extern const char DAT_142c9c200[];
extern const unsigned char DAT_142df36e0[3];
extern const char DAT_142dfbfc8[];
extern const char DAT_142dfbfd8[];

namespace hkbInternal
{
    struct HksObject;
    struct lua_State;
    struct lua_Debug;

    namespace hks
    {
        struct HksGlobal;
        struct UpValue;
        struct CallSite;
        struct InternString;

        struct CallStack
        {
            unsigned __int64 unknown_00;
            unsigned __int64 unknown_08;
            unsigned __int64 unknown_10;
            unsigned __int64 unknown_18;
            unsigned __int64 unknown_20;
            unsigned __int64 unknown_28;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        struct DebugHook
        {
            void (*m_callback)(lua_State*, lua_Debug*);
            int m_mask;
            int m_count;
            int m_counter;
            bool m_inuse;
            const void* m_prevPC;
        };
    }

    union HksValue
    {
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

    struct lua_State
    {
        unsigned __int64 unknown_00;
        unsigned __int64 unknown_08;
        hks::HksGlobal* m_global;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
        hks::UpValue* pending;
        HksObject globals;
        HksObject m_cEnv;
        hks::CallSite* m_callsites;
        int m_numberOfCCalls;
        int unknown_9c;
        void* m_context;
        hks::InternString* m_name;
        lua_State* m_next;
        lua_State* m_nextStateStack;
        int m_status;
        int m_error;
        hks::DebugHook m_debugHook;
    };

    void hksL_tostring(lua_State* s, int index);
    int hksi_lua_type(lua_State* s, int index);
    HksObject hks_obj_newlstringhashed(lua_State* s, const char* text, unsigned __int64 length, unsigned int hash);
    void hksi_lua_pushlstring(lua_State* s, const char* text, unsigned __int64 length);
    void hksi_lua_pushvalue(lua_State* s, int index);
    int hksi_lua_toboolean(lua_State* s, int index);
    const void* hksi_lua_topointer(lua_State* s, int index);
    const char* hks_obj_tolstring(lua_State* s, HksObject* value, unsigned __int64* length);
    const char* lua_typename(lua_State* s, int type);
    const char* lua_pushfstring(lua_State* s, const char* format, ...);

    __forceinline void push_lstring_hashed(lua_State* s, const char* str, unsigned __int64 len, unsigned int hash)
    {
        HksObject val = hks_obj_newlstringhashed(s, str, len, hash);
        HksObject* top = s->m_apistack.top;
        *top = val;
        s->m_apistack.top = top + 1;
    }
}

void hkbInternal::hksL_tostring(hkbInternal::lua_State* s, int index) // src: PC_PDB_2019 0x141a10c00
{
    using namespace hkbInternal;
    int type = hksi_lua_type(s, index);
    switch (type)
    {
    case -1:
        push_lstring_hashed(s, DAT_142c9c200, 4, 0x8D0E7465u);
        return;
    case 0:
    {
        const unsigned char* k = DAT_142df36e0;
        unsigned int len = 3;
        unsigned int a = 0x6B6F7268u;
        unsigned int b = 0x6B6F7268u;
        unsigned int c = 0x6B6F7268u;
        switch (len)
        {
        case 3: a += static_cast<unsigned int>(k[2]) << 8;
        case 2: a += static_cast<unsigned int>(k[1]) << 16;
        case 1: a += static_cast<unsigned int>(k[0]) << 24;
        }
        c ^= b; c -= _rotl(b, 14);
        a ^= c; a -= _rotl(c, 11);
        b ^= a; b -= _rotr(a, 7);
        c ^= b; c -= _rotl(b, 16);
        a ^= c; a -= _rotl(c, 4);
        b ^= a; b -= _rotl(a, 14);
        c ^= b; c -= _rotr(b, 8);
        push_lstring_hashed(s, reinterpret_cast<const char*>(DAT_142df36e0), 3, c);
        return;
    }
    case 1:
    {
        unsigned __int64 length;
        const char* text = hksi_lua_toboolean(s, index) ? DAT_142c937f4 : DAT_142c937ec;
        if (text == nullptr)
        {
            HksObject* top = s->m_apistack.top;
            top->t = 0;
            s->m_apistack.top = top + 1;
            return;
        }
        length = strlen(text);
        hksi_lua_pushlstring(s, text, length);
        return;
    }
    case 3:
        hksi_lua_pushvalue(s, index);
        {
            HksObject* top = s->m_apistack.top - 1;
            if (top >= s->m_apistack.base)
            {
                hks_obj_tolstring(s, top, nullptr);
            }
        }
        return;
    case 4:
        hksi_lua_pushvalue(s, index);
        return;
    case 11:
        lua_pushfstring(s, DAT_142dfbfc8, 0, 0);
        return;
    default:
    {
        const void* value = hksi_lua_topointer(s, index);
        const char* typeName = lua_typename(s, type);
        lua_pushfstring(s, DAT_142dfbfd8, typeName, value);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        return;
    }
    }
}
}   // namespace f4m_141a10c00

// @f4 0x141a114a0
// hkbInternal::hks::DebugInstance::CFunctionCall   debuginstance.cpp:297
namespace f4m_141a114b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    int m20; // +0x20
};

void hks_DebugInstance_SaveStateForDebugging(Object*, void*, void*);
void hks_DebugInstance_RestoreStateAfterDebugging(Object*, void*);
void hks_DebugInstance_SteppingCallHandler(Object*, void*, void*, void*);
int hks_Debugger_OnCFunctionCall(void*, Object*, void*);
void hks_Debugger_OnPaused(void*, Object*);

void hks_DebugInstance_CFunctionCall(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1->m20 == 0)
    {
        hks_DebugInstance_SteppingCallHandler(apArg1, apArg2, apArg3, apArg4);
        void* value = apArg1->m18;
        ++apArg1->m20;
        apArg1->m8 = apArg2;
        if ((hks_Debugger_OnCFunctionCall(value, apArg1, apArg4)) != 0)
        {
            hks_DebugInstance_SaveStateForDebugging(apArg1, apArg2, apArg3);
            hks_Debugger_OnPaused(apArg1->m18, apArg1);
            hks_DebugInstance_RestoreStateAfterDebugging(apArg1, apArg2);
        }
        --apArg1->m20;
        apArg1->m8 = 0;
    }
}
}   // namespace f4m_141a114b0

// @f4 0x141a12c20
// hkbInternal::hks::Debugger::OnPaused   debugger.cpp:248
namespace f4m_141a12c30 {
// Havok Script (hks) debugger: the private hook the interpreter calls when a state paused. The hks types are not in
// the shared headers yet; the stand-ins below carry the offsets the code needs.

namespace hkbInternal
{
struct hksInstruction;
struct lua_State;

// Debug information about one active function (filled by hksi_lua_getinfo).
struct lua_Debug
{
    int event;                 // 0x00
    const char* name;          // 0x08
    const char* namewhat;      // 0x10
    const char* what;          // 0x18
    const char* source;        // 0x20
    int currentline;           // 0x28
    int nups;                  // 0x2C
    int nparams;               // 0x30
    int ishksfunc;             // 0x34
    int linedefined;           // 0x38
    int lastlinedefined;       // 0x3C
    char short_src[512];       // 0x40
    int callstack_level;       // 0x240
    int is_tail_call;          // 0x244
};

int hksi_lua_getstack(lua_State* s, int level, lua_Debug* ar);
int hksi_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar);

namespace hks
{
class Debugger;
class DebugInstance;

// The interpreter's call stack: 24-byte records from m_records up to m_current.
class CallStack
{
public:
    struct ActivationRecord
    {
        void* m_base;
        const hksInstruction* m_returnAddress;
        int m_tailCallDepth;
        int m_numVarargs;
    };

    const hksInstruction* getPC(lua_State* s, int level) const;
    ptrdiff_t getLevel() const { return m_current - m_records; }

    ActivationRecord* m_records;   // 0x00
    ActivationRecord* m_last;      // 0x08
    ActivationRecord* m_current;   // 0x10
};
}

struct lua_State
{
    char m_pad0[0x18];
    hks::CallStack m_callStack;    // 0x18
};

namespace hks
{
class DebugInstance
{
public:
    int m_savedObjects;            // 0x00
    int m_keepAliveObjects;        // 0x04
    lua_State* m_activeState;      // 0x08
    lua_State* m_mainState;        // 0x10
    Debugger* m_owner;             // 0x18
};

class Debugger
{
public:
    enum CallBackActions { CALLBACK_CONTINUE };

    virtual ~Debugger();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual CallBackActions OnPausedCallback(DebugInstance* instance, const char* source, int line);  // 0x38
    virtual void unk48();
    virtual void unk50();
    virtual CallBackActions OnException(DebugInstance* instance, const char* source, int line, int errorCode, const char* errorMessage);  // 0x58

    const hksInstruction* m_entryPC;   // 0x08

private:
    void HandleCallBackAction(DebugInstance* instance, CallBackActions action);
    void OnPaused(DebugInstance* instance);
};

// Records the entry pc for the duration of a callback if none is recorded yet; Restore() clears it again.
// Q14: the scope is closed by an explicit Restore() call: a destructor would need an exception frame here.
class Debugger_manageEntryPC
{
public:
    Debugger_manageEntryPC(Debugger* debugger, lua_State* s);
    void Restore();
    Debugger* m_debugger;
};

Debugger_manageEntryPC::Debugger_manageEntryPC(Debugger* debugger, lua_State* s)
{
    if (!debugger->m_entryPC)
    {
        m_debugger = debugger;
        const hksInstruction* pc = 0;
        // Q14: the level is kept as a 64-bit value and cut to int where it is used; an int variable
        // puts the call-stack difference in another register.
        ptrdiff_t level = s->m_callStack.getLevel();
        if ((int)level >= 0)
            pc = s->m_callStack.getPC(s, (int)level);
        debugger->m_entryPC = pc == 0 ? (const hksInstruction*)-1 : pc;
    }
    else
    {
        m_debugger = 0;
    }
}

void Debugger_manageEntryPC::Restore()
{
    if (m_debugger)
        m_debugger->m_entryPC = 0;
}

// src: PC_PDB_2019 0x141a12c30
void Debugger::OnPaused(DebugInstance* instance)
{
    lua_State* s = instance->m_activeState;
    // Q14: the scope is handed the member expression, not the local.
    Debugger_manageEntryPC scope(this, instance->m_activeState);
    lua_Debug record;
    hksi_lua_getstack(s, 0, &record);
    hksi_lua_getinfo(s, "nSlu", &record);
    HandleCallBackAction(instance, OnPausedCallback(instance, record.short_src, record.currentline));
    scope.Restore();
}
}
}
}   // namespace f4m_141a12c30

// @f4 0x141a12d10
// hkbInternal::hks::Debugger::OnStepping   debugger.cpp:98
namespace f4m_141a12d20 {
// Havok Script (hks) debugger: private hook invoked by the interpreter while stepping.
// The hks types are not in the shared headers yet; the stand-ins below carry the offsets the code needs.

namespace hkbInternal
{
struct hksInstruction;
struct lua_State;

// Debug information about one active function (filled by hksi_lua_getinfo).
struct lua_Debug
{
    int event;                 // 0x00
    const char* name;          // 0x08
    const char* namewhat;      // 0x10
    const char* what;          // 0x18
    const char* source;        // 0x20
    int currentline;           // 0x28
    int nups;                  // 0x2C
    int nparams;               // 0x30
    int ishksfunc;             // 0x34
    int linedefined;           // 0x38
    int lastlinedefined;       // 0x3C
    char short_src[512];       // 0x40
    int callstack_level;       // 0x240
    int is_tail_call;          // 0x244
};

int hksi_lua_getstack(lua_State* s, int level, lua_Debug* ar);
int hksi_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar);

namespace hks
{
class Debugger;
class DebugInstance;

// The interpreter's call stack: 24-byte records from m_records up to m_current.
class CallStack
{
public:
    struct ActivationRecord
    {
        void* m_base;
        const hksInstruction* m_returnAddress;
        int m_tailCallDepth;
        int m_numVarargs;
    };

    const hksInstruction* getPC(lua_State* s, int level) const;
    ptrdiff_t getLevel() const { return m_current - m_records; }

    ActivationRecord* m_records;   // 0x00
    ActivationRecord* m_last;      // 0x08
    ActivationRecord* m_current;   // 0x10
};
}

struct lua_State
{
    char m_pad0[0x18];
    hks::CallStack m_callStack;    // 0x18
};

namespace hks
{
class DebugInstance
{
public:
    int m_savedObjects;            // 0x00
    int m_keepAliveObjects;        // 0x04
    lua_State* m_activeState;      // 0x08
    lua_State* m_mainState;        // 0x10
    Debugger* m_owner;             // 0x18
};

class Debugger
{
public:
    enum CallBackActions { CALLBACK_CONTINUE };

    virtual ~Debugger();
    virtual void OnBreakpointHit();
    virtual void OnBreakpointAdded();
    virtual void OnBreakpointRemoved();
    virtual void OnDebugInstanceCreated();
    virtual void OnDebugInstanceDestroyed();
    virtual void OnStateChanged();
    virtual CallBackActions OnPausedCallback(DebugInstance* instance, const char* source, int line);    // 0x38
    virtual CallBackActions OnSteppingCallback(DebugInstance* instance, const char* source, int line);  // 0x40
    virtual void OnScriptLoaded();
    virtual void OnScriptUnloaded();
    virtual CallBackActions OnException(DebugInstance* instance, const char* source, int line, int errorCode, const char* errorMessage);  // 0x58

    const hksInstruction* m_entryPC;   // 0x08

private:
    void HandleCallBackAction(DebugInstance* instance, CallBackActions action);
    void OnStepping(DebugInstance* instance);
};

// Records the entry pc for the duration of a callback if none is recorded yet; Restore() clears it again.
// Q14: the scope is closed by an explicit Restore() call: a destructor would need an exception frame here.
class Debugger_manageEntryPC
{
public:
    Debugger_manageEntryPC(Debugger* debugger, lua_State* s);
    void Restore();
    Debugger* m_debugger;
};

Debugger_manageEntryPC::Debugger_manageEntryPC(Debugger* debugger, lua_State* s)
{
    if (!debugger->m_entryPC)
    {
        m_debugger = debugger;
        const hksInstruction* pc = 0;
        // Q14: the level is kept as a 64-bit value and cut to int where it is used; an int variable
        // puts the call-stack difference in another register.
        ptrdiff_t level = s->m_callStack.getLevel();
        if ((int)level >= 0)
            pc = s->m_callStack.getPC(s, (int)level);
        debugger->m_entryPC = pc == 0 ? (const hksInstruction*)-1 : pc;
    }
    else
    {
        m_debugger = 0;
    }
}

void Debugger_manageEntryPC::Restore()
{
    if (m_debugger)
        m_debugger->m_entryPC = 0;
}

// src: PC_PDB_2019 0x141a12d20
void Debugger::OnStepping(DebugInstance* instance)
{
    lua_State* s = instance->m_activeState;
    // Q14: the scope is handed the member expression, not the local.
    Debugger_manageEntryPC scope(this, instance->m_activeState);
    lua_Debug record;
    hksi_lua_getstack(s, 0, &record);
    hksi_lua_getinfo(s, "nSlu", &record);
    HandleCallBackAction(instance, OnSteppingCallback(instance, record.short_src, record.currentline));
    scope.Restore();
}
}
}
}   // namespace f4m_141a12d20

// @f4 0x141a12e00
// hkbInternal::hks::Debugger::OnBreakpoint   debugger.cpp:278
namespace f4m_141a12e10 {
namespace hkbInternal {
struct lua_State;
int hksi_lua_toboolean(lua_State* state, int index);

struct hksInstruction {
	unsigned int code;
};

struct HksObject {
	unsigned int t;
	unsigned int reserved;
	unsigned __int64 value;
};

namespace hks {
struct ActivationRecord {
	HksObject* m_base;
	const hksInstruction* m_returnAddress;
	short m_tailCallDepth;
	short m_numVarargs;
	int m_numExpectedReturns;
};

struct CallStack {
	ActivationRecord* m_records;
	ActivationRecord* m_lastrecord;
	ActivationRecord* m_current;
	const hksInstruction* m_current_lua_pc;
	const hksInstruction* m_hook_return_addr;
	int m_hook_level;
	const hksInstruction* getPC(lua_State* state, int index) const;
};

struct ApiStack {
	HksObject* top;
	HksObject* base;
	HksObject* alloc_top;
	HksObject* bottom;
};
}

struct lua_State {
	unsigned char reserved[0x18];
	hks::CallStack m_callStack;
	hks::ApiStack m_apistack;
};

// src: PC_PDB_2019 0x141a526e0
inline void hksi_lua_pop(lua_State* state, int count)
{
	state->m_apistack.top -= count;
}

namespace hks {
class DebugInstance;
class Breakpoint;
class cclosure;

class Debugger {
	public:
	enum CallBackActions { ACTION_CONTINUE = 0 };

	const hksInstruction* m_entryPC;
	virtual void OnRegisterCallBack(DebugInstance* instance) = 0;
	virtual void OnUnRegisterCallBack(DebugInstance* instance) = 0;
	virtual bool OnPollCallback(DebugInstance* instance) = 0;
	virtual void OnTick(DebugInstance* instance) = 0;
	virtual void OnFileLoadCallback(DebugInstance* instance, const char* fileName) = 0;
	virtual void OnLoadNamedStringCallback(DebugInstance* instance, const char* name, unsigned __int64 length,
		const char* source, char* destination, unsigned __int64 destinationLength) = 0;
	virtual bool OnPrintCallBack(DebugInstance* instance, int value) = 0;
	virtual CallBackActions OnPausedCallBack(DebugInstance* instance, const char* fileName, int line) = 0;
	virtual CallBackActions OnSteppingCallBack(DebugInstance* instance, const char* fileName, int line) = 0;
	virtual bool OnCFunctionCallBack(DebugInstance* instance, const cclosure* function) = 0;
	virtual CallBackActions OnBreakpointCallBack(DebugInstance* instance, const Breakpoint* breakpoint) = 0;

	private:
	int OnBreakpoint(DebugInstance* instance, Breakpoint* bp);
	void HandleCallBackAction(DebugInstance* instance, CallBackActions action);
};

class DebugInstance {
	public:
	int m_savedObjects;
	int m_keepAliveObjects;
	lua_State* m_activeState;
	int Evaluate(const char* expression, int& numRets, int, int);
};

class Breakpoint {
	public:
	char m_file[512];
	char m_expression[512];
	Breakpoint* m_next;
	Breakpoint* m_nextInChain;
	lua_State* m_coroutine;
	int m_targetHitCount;
	int m_hitCount;
	int m_line;
	int m_refCount;
	int m_bpState;
	int m_hitCountExpression;
	int hitCountMatch();

	bool recordHit()
	{
		++m_hitCount;
		return hitCountMatch() != 0;
	}

	const char* expression() const
	{
		const char* condition = m_expression;
		if (!m_expression[0])
			condition = nullptr;
		return condition;
	}
};

// src: PC_PDB_2019 0x141a487c0
class Debugger_manageEntryPC {
	Debugger* debugger;

public:
	Debugger_manageEntryPC(Debugger* owner, lua_State* activeState)
	{
		if (!owner->m_entryPC) {
			debugger = owner;
			const hksInstruction* pc = nullptr;
			CallStack* callStack = &activeState->m_callStack;
			const int level = static_cast<int>(callStack->m_current - callStack->m_records);
			if (level >= 0)
				pc = callStack->getPC(activeState, level);
			owner->m_entryPC = pc == nullptr ? reinterpret_cast<const hksInstruction*>(-1LL) : pc;
		} else {
			debugger = nullptr;
		}
	}

	// Q14: Explicit cleanup keeps the default /EHsc build free of an unwind frame.
	void restore()
	{
		if (debugger)
			debugger->m_entryPC = nullptr;
	}
};

// src: PC_PDB_2019 0x141a12e10
int Debugger::OnBreakpoint(DebugInstance* instance, Breakpoint* bp)
{
	Debugger_manageEntryPC entryPC(this, instance->m_activeState);
	lua_State* coroutine = bp->m_coroutine;
	int result = 0;
	if (coroutine == nullptr || coroutine == instance->m_activeState) {
		bool shouldHit = !bp->expression();
		if (!shouldHit) {
			int status;
			int numRets;
			// Q14: Limit the output reference's lifetime to Evaluate.
			{
				int count;
				status = instance->Evaluate(bp->expression(), count, 0, 0);
				numRets = count;
			}
			if (status == 0 && numRets >= 1)
				shouldHit = hksi_lua_toboolean(instance->m_activeState, -numRets) != 0;
			hksi_lua_pop(instance->m_activeState, numRets);
		}
		if (shouldHit && bp->recordHit()) {
			CallBackActions action = OnBreakpointCallBack(instance, bp);
			HandleCallBackAction(instance, action);
			result = 1;
		}
	}
	entryPC.restore();
	return result;
}
}
}
}   // namespace f4m_141a12e10

// @f4 0x141a130a0
// hkbInternal::hks::Debugger::OnLuaAssertion   debugger.cpp:229
namespace f4m_141a130b0 {
// Havok Script (hks) debugger: the private hook the interpreter calls when a Lua assertion fails. The hks types are
// not in the shared headers yet; the stand-ins below carry the offsets the code needs.

namespace hkbInternal
{
struct hksInstruction;
struct lua_State;

// Debug information about one active function (filled by hksi_lua_getinfo).
struct lua_Debug
{
    int event;                 // 0x00
    const char* name;          // 0x08
    const char* namewhat;      // 0x10
    const char* what;          // 0x18
    const char* source;        // 0x20
    int currentline;           // 0x28
    int nups;                  // 0x2C
    int nparams;               // 0x30
    int ishksfunc;             // 0x34
    int linedefined;           // 0x38
    int lastlinedefined;       // 0x3C
    char short_src[512];       // 0x40
    int callstack_level;       // 0x240
    int is_tail_call;          // 0x244
};

int hksi_lua_getstack(lua_State* s, int level, lua_Debug* ar);
int hksi_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar);

namespace hks
{
class Debugger;
class DebugInstance;

// The interpreter's call stack: 24-byte records from m_records up to m_current.
class CallStack
{
public:
    struct ActivationRecord
    {
        void* m_base;
        const hksInstruction* m_returnAddress;
        int m_tailCallDepth;
        int m_numVarargs;
    };

    const hksInstruction* getPC(lua_State* s, int level) const;
    ptrdiff_t getLevel() const { return m_current - m_records; }

    ActivationRecord* m_records;   // 0x00
    ActivationRecord* m_last;      // 0x08
    ActivationRecord* m_current;   // 0x10
};
}

struct lua_State
{
    char m_pad0[0x18];
    hks::CallStack m_callStack;    // 0x18
};

namespace hks
{
class DebugInstance
{
public:
    int m_savedObjects;            // 0x00
    int m_keepAliveObjects;        // 0x04
    lua_State* m_activeState;      // 0x08
    lua_State* m_mainState;        // 0x10
    Debugger* m_owner;             // 0x18
};

class Debugger
{
public:
    enum CallBackActions { CALLBACK_CONTINUE };

    virtual ~Debugger();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual CallBackActions OnPausedCallback(DebugInstance* instance, const char* source, int line);  // 0x38
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual CallBackActions OnException(DebugInstance* instance, const char* source, int line, int errorCode, const char* errorMessage);  // 0x58
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual CallBackActions OnLuaAssertionCallback(DebugInstance* instance, const char* source, int line, const char* errorMessage);  // 0x78

    const hksInstruction* m_entryPC;   // 0x08

private:
    void HandleCallBackAction(DebugInstance* instance, CallBackActions action);
    void OnLuaAssertion(DebugInstance* instance, const char* errorMessage);
};

// Records the entry pc for the duration of a callback if none is recorded yet; Restore() clears it again.
// Q14: the scope is closed by an explicit Restore() call: a destructor would need an exception frame here.
class Debugger_manageEntryPC
{
public:
    Debugger_manageEntryPC(Debugger* debugger, lua_State* s);
    void Restore();
    Debugger* m_debugger;
};

Debugger_manageEntryPC::Debugger_manageEntryPC(Debugger* debugger, lua_State* s)
{
    if (!debugger->m_entryPC)
    {
        m_debugger = debugger;
        const hksInstruction* pc = 0;
        // Q14: the level is kept as a 64-bit value and cut to int where it is used; an int variable
        // puts the call-stack difference in another register.
        ptrdiff_t level = s->m_callStack.getLevel();
        if ((int)level >= 0)
            pc = s->m_callStack.getPC(s, (int)level);
        debugger->m_entryPC = pc == 0 ? (const hksInstruction*)-1 : pc;
    }
    else
    {
        m_debugger = 0;
    }
}

void Debugger_manageEntryPC::Restore()
{
    if (m_debugger)
        m_debugger->m_entryPC = 0;
}

// src: PC_PDB_2019 0x141a130b0
void Debugger::OnLuaAssertion(DebugInstance* instance, const char* errorMessage)
{
    lua_State* s = instance->m_activeState;
    // Q14: the scope is handed the member expression, not the local.
    Debugger_manageEntryPC scope(this, instance->m_activeState);
    lua_Debug record;
    hksi_lua_getstack(s, 0, &record);
    hksi_lua_getinfo(s, "nSlu", &record);
    HandleCallBackAction(instance, OnLuaAssertionCallback(instance, record.short_src, record.currentline, errorMessage));
    scope.Restore();
}
}
}
}   // namespace f4m_141a130b0

// @f4 0x141a13890
// hkbInternal::hks::createEnvironment   luastatedebuginstance.cpp:314
namespace f4m_141a138a0 {
namespace hkbInternal
{
struct HksObject
{
    unsigned int t;
    void* v;
};

struct lua_State
{
    void* header[9];
    HksObject* top;
    HksObject* base;
};

void hksi_lua_createtable(lua_State* s, int narr, int nrec);
void hksi_lua_getfenv(lua_State* s, int index);
void hksi_lua_pushvalue(lua_State* s, int index);
void hksi_hks_pushnamedcclosure(lua_State* s, int (*fn)(lua_State*), int n, const char* name, int treatAsCFunc);
void hksi_lua_setfield(lua_State* s, int index, const char* key);
int hksi_lua_setmetatable(lua_State* s, int index);

namespace hks
{
int debuggerIndexMeta(lua_State* s);
int debuggerNewIndexMeta(lua_State* s);
void createEnvironment(lua_State* s, void* stackEntry);
}
}

namespace
{
inline int GetTop(hkbInternal::lua_State* s)
{
    return static_cast<int>(s->top - s->base);
}
}

// src: PC_PDB_2019 0x141a138a0
void hkbInternal::hks::createEnvironment(lua_State* s, void* stackEntry)
{
    int functionIndex = GetTop(s) - 1;
    hksi_lua_createtable(s, 0, 0);
    int newIndexTable = GetTop(s);
    hksi_lua_createtable(s, 0, 0);
    int metaTable = GetTop(s);
    hksi_lua_createtable(s, 0, 0);
    int indexTable = GetTop(s);
    hksi_lua_getfenv(s, functionIndex);

    HksObject* slot = s->top;
    slot->v = stackEntry;
    slot->t = 2;
    s->top = slot + 1;

    hksi_lua_pushvalue(s, functionIndex);
    hksi_hks_pushnamedcclosure(s, debuggerIndexMeta, 3, "debuggerIndexMeta", 0);
    hksi_lua_setfield(s, indexTable, "__index");
    hksi_lua_setmetatable(s, metaTable);

    hksi_lua_createtable(s, 0, 0);
    int environment = GetTop(s);
    hksi_lua_pushvalue(s, metaTable);
    hksi_lua_setfield(s, environment, "__index");
    hksi_lua_pushvalue(s, metaTable);
    hksi_lua_pushvalue(s, newIndexTable);
    hksi_hks_pushnamedcclosure(s, debuggerNewIndexMeta, 2, "debuggerNewIndexMeta", 0);
    hksi_lua_setfield(s, environment, "__newindex");

    HksObject* top = s->top;
    *top = top[-1];
    s->top = top + 1;
    hksi_lua_setmetatable(s, environment);
}
}   // namespace f4m_141a138a0

// @f4 0x141a13a30
// hkbInternal::hks::runSideEffects   luastatedebuginstance.cpp:190
namespace f4m_141a13a40 {
// Havok script runtime: stack object and state.
// Field names and offsets follow the 1.10.155 PDB layout.
struct HksValue
{
    void* ptr;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

struct lua_State
{
    char reserved[0x48];
    HksObject* top;
    HksObject* base;
};

struct lua_Debug;

extern const char DAT_142df648c[];  // "KDB"

void  hkbInternal_hksi_luaL_checkstack(lua_State* s, int n, const char* message);
void  hkbInternal_hksi_lua_getfenv(lua_State* s, int functionIndex);
int   hkbInternal_hksi_lua_next(lua_State* s, int tableIndex);
const char* hkbInternal_hks_obj_tolstring(lua_State* s, HksObject* object, unsigned __int64* length);
void  hkbInternal_hksi_lua_setfield(lua_State* s, int fieldIndex, const char* name);
int   hkbInternal_hks_applyToLocals(lua_State* s, lua_Debug* stackEntry, int mode);
int   hkbInternal_hks_applyToUpValues(lua_State* s, int functionIndex, int mode);

namespace hkbInternal { namespace hks {

// src: PC_PDB_2019 0x141a13a40
void runSideEffects(lua_State* s, lua_Debug* stackEntry, int functionIndex, int NilTable, int DiffTable)
{
    hkbInternal_hksi_luaL_checkstack(s, 5, DAT_142df648c);
    hkbInternal_hksi_lua_getfenv(s, functionIndex);

    HksObject* first = s->top;
    __int64 fieldIndex = ((char*)first - (char*)s->base) >> 4;
    first->t = 0;
    s->top = first + 1;

    while (hkbInternal_hksi_lua_next(s, DiffTable) != 0)
    {
        if (hkbInternal_hks_applyToLocals(s, stackEntry, 0) == 0 && hkbInternal_hks_applyToUpValues(s, functionIndex, 0) == 0)
        {
            HksObject* key = s->top - 2;
            if (key >= s->base)
            {
                const char* name = hkbInternal_hks_obj_tolstring(s, key, nullptr);
                if (name != nullptr && strlen(name) != 0)
                {
                    HksObject* dest = s->top;
                    *dest = *(dest - 1);
                    s->top = dest + 1;
                    hkbInternal_hksi_lua_setfield(s, (int)fieldIndex, name);
                }
            }
        }
        --s->top;
    }

    HksObject* nil = s->top;
    nil->t = 0;
    s->top = nil + 1;

    while (hkbInternal_hksi_lua_next(s, NilTable) != 0)
    {
        if (hkbInternal_hks_applyToLocals(s, stackEntry, 1) == 0 && hkbInternal_hks_applyToUpValues(s, functionIndex, 1) == 0)
        {
            HksObject* key = s->top - 2;
            if (key >= s->base)
            {
                const char* name = hkbInternal_hks_obj_tolstring(s, key, nullptr);
                if (name != nullptr && strlen(name) != 0)
                {
                    HksObject* nilTop = s->top;
                    nilTop->t = 0;
                    s->top = nilTop + 1;
                    hkbInternal_hksi_lua_setfield(s, (int)fieldIndex, name);
                }
            }
        }
        --s->top;
    }
    --s->top;
}

} }
}   // namespace f4m_141a13a40

// @f4 0x141a13c30
// hkbInternal::hks::applyToLocals   luastatedebuginstance.cpp:108
namespace f4m_141a13c40 {
namespace hkbInternal
{
struct lua_Debug;

struct HksObject
{
    unsigned int t;
    void* v;
};

struct HksClosure
{
    void* header[3];
    void* env;
    void* reserved[2];
    HksObject upvalues[1];
};

struct global_State
{
    char reserved[0x1c8];
    HksObject registry;
};

struct lua_State
{
    void* header[2];
    global_State* globalState;
    void* reserved[6];
    HksObject* top;
    HksObject* base;
    void* callInfo[3];
    HksObject globals;
    HksObject env;
};

const char* hks_obj_tolstring(lua_State* s, HksObject* o, unsigned __int64* len);
const char* hksi_lua_getlocal(lua_State* s, lua_Debug* ar, int n);
const char* hksi_lua_setlocal(lua_State* s, lua_Debug* ar, int n);

namespace hks
{
int applyToLocals(lua_State* s, lua_Debug* stackEntry, int setNil);
}
}

using namespace hkbInternal;

namespace
{
const int kRegistryIndex = -10000;
const int kEnvironIndex = -10001;
const int kGlobalsIndex = -10002;

inline int GetTop(lua_State* s)
{
    return static_cast<int>(s->top - s->base);
}

inline void Pop(lua_State* s)
{
    --s->top;
}

inline const char* ToString(lua_State* s, int index)
{
    HksObject* o = s->top + index;
    if (o < s->base)
        return 0;
    return hks_obj_tolstring(s, o, 0);
}
}

// src: PC_PDB_2019 0x141a13c40
int hkbInternal::hks::applyToLocals(lua_State* s, lua_Debug* stackEntry, int setNil)
{
    int top = GetTop(s);
    const char* name = ToString(s, -2);

    int count = 0;
    for (int i = 1; hksi_lua_getlocal(s, stackEntry, i); ++i)
    {
        Pop(s);
        ++count;
    }

    const char* localName = hksi_lua_getlocal(s, stackEntry, count);
    while (count > 0)
    {
        Pop(s);
        if (strcmp(name, localName) == 0)
        {
            if (setNil)
            {
                HksObject* slot = s->top;
                slot->t = 0;
                s->top = slot + 1;
            }
            else
            {
                HksObject* o;
                if (top > kRegistryIndex)
                {
                    if (top > 0)
                        o = s->base + top - 1;
                    else
                        o = s->top + top;
                }
                else if (top == kRegistryIndex)
                    o = &s->globalState->registry;
                else if (top == kGlobalsIndex)
                    o = &s->globals;
                else if (top == kEnvironIndex)
                {
                    HksClosure* function = static_cast<HksClosure*>(s->base[-1].v);
                    void* env = function->env;
                    o = &s->env;
                    o->t = 5;
                    s->env.v = env;
                }
                else
                {
                    HksClosure* function = static_cast<HksClosure*>(s->base[-1].v);
                    o = &function->upvalues[kGlobalsIndex - top - 1];
                }
                HksObject* slot = s->top;
                *slot = *o;
                s->top = slot + 1;
            }
            hksi_lua_setlocal(s, stackEntry, count);
            return 1;
        }
        localName = hksi_lua_getlocal(s, stackEntry, --count);
    }
    return 0;
}
}   // namespace f4m_141a13c40

// @f4 0x141a13e20
// hkbInternal::hks::applyToUpValues   luastatedebuginstance.cpp:150
namespace f4m_141a13e30 {
// src: PC_PDB_2019 0x141a13e30
// hkbInternal::hks::applyToUpValues (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp): finds the upvalue of the function
// at funcIndex named by the string at stack slot -2 and sets it to the value on top of the stack (or to nil).

namespace hkbInternal
{
    struct HksTable;

    // src: hks (HksObject: type tag, then the value)
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            HksTable* table;
        } v;
    };

    namespace hks
    {
        // src: hks (HksGlobal, reduced)
        struct HksGlobal
        {
            char pad0[0x1c8];
            HksObject m_registry;   // 1c8
        };

        // src: hks (ApiStack)
        struct ApiStack
        {
            HksObject* top;     // 00
            HksObject* base;    // 08
        };

        // src: hks (cclosure, reduced)
        struct cclosure
        {
            char pad0[0x18];
            HksTable* m_env;            // 18
            char pad20[0x10];
            HksObject m_upvalues[1];    // 30
        };
    }

    // src: hks (lua_State, reduced)
    struct lua_State
    {
        char pad0[0x10];
        hks::HksGlobal* m_global;   // 10
        char pad18[0x30];
        hks::ApiStack m_apistack;   // 48
        char pad58[0x18];
        HksObject globals;          // 70
        HksObject m_cEnv;           // 80
    };

    const char* hks_obj_tolstring(lua_State* s, HksObject* obj, unsigned __int64* len);
    const char* hksi_lua_getupvalue(lua_State* s, int funcindex, int n);
    const char* hksi_lua_setupvalue(lua_State* s, int funcindex, int n);

    namespace hks
    {
        int applyToUpValues(lua_State* s, int funcIndex, int setNil)
        {
            int valueIndex = (int)(s->m_apistack.top - s->m_apistack.base);
            HksObject* nameObj = s->m_apistack.top - 2;
            const char* name = nameObj < s->m_apistack.base ? 0 : hks_obj_tolstring(s, nameObj, 0);
            int n = 1;
            const char* upName;
            while ((upName = hksi_lua_getupvalue(s, funcIndex, n)) != 0)
            {
                s->m_apistack.top -= 1;
                if (strcmp(name, upName) == 0)
                {
                    if (setNil)
                    {
                        HksObject* top = s->m_apistack.top;
                        top->t = 0;
                        s->m_apistack.top = top + 1;
                    }
                    else
                    {
                        const HksObject* o;
                        if (valueIndex > -10000)
                        {
                            if (valueIndex > 0)
                                o = s->m_apistack.base + valueIndex - 1;
                            else
                                o = s->m_apistack.top + valueIndex;
                        }
                        else if (valueIndex == -10000)
                        {
                            o = &s->m_global->m_registry;
                        }
                        else if (valueIndex == -10002)
                        {
                            o = &s->globals;
                        }
                        else if (valueIndex == -10001)
                        {
                            HksObject* env = &s->m_cEnv;
                            HksTable* pEnv = ((cclosure*)s->m_apistack.base[-1].v.ptr)->m_env;
                            env->t = 5;
                            s->m_cEnv.v.table = pEnv;
                            o = env;
                        }
                        else
                        {
                            cclosure* pFunc = (cclosure*)s->m_apistack.base[-1].v.ptr;
                            o = &pFunc->m_upvalues[-10003 - valueIndex];
                        }
                        HksObject* top = s->m_apistack.top;
                        *top = *o;
                        s->m_apistack.top = top + 1;
                    }
                    hksi_lua_setupvalue(s, funcIndex, n);
                    return 1;
                }
                ++n;
            }
            return 0;
        }
    }
}
}   // namespace f4m_141a13e30

// @f4 0x141a13fd0
// hkbInternal::hks::debuggerNewIndexMeta   luastatedebuginstance.cpp:241
namespace f4m_141a13fe0 {
namespace hkbInternal
{
namespace hks
{
struct cclosure; // src: PC_PDB_2019
}

struct HksObject // src: PC_PDB_2019
{
    enum Type
    {
        TypeMask = 0xf,
        Nil = 0,
        Number = 3
    };

    Type type;
    uint32_t typeData;
    union
    {
        float number;
        hks::cclosure* closure;
    } value;
};

namespace hks
{
struct cclosure
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    HksObject assignedValues; // src: reasoned from the table used for ordinary assignments
    HksObject nilKeys;        // src: reasoned from the table used to record nil assignments
};
}

struct lua_State // src: PC_PDB_2019
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    HksObject* top;
    HksObject* base;
};

void hks_obj_settable(lua_State* L, const HksObject* table, const HksObject* key,
                      const HksObject* value); // src: PC_PDB_2019 0x141a0b830

namespace hks
{
// src: PC_PDB_2019 0x141a13fe0
int debuggerNewIndexMeta(lua_State* L)
{
    HksObject* base = L->base;
    HksObject* top = L->top;
    const HksObject* table;
    if (&base[2] < top && (base[2].type & HksObject::TypeMask) == HksObject::Nil)
    {
        ++top;
        top[-1] = base[1];
        L->top = top;
        top = L->top + 1;
        HksObject& value = top[-1];
        value.value.number = 0.0f;
        value.type = HksObject::Number;
        base = L->base;
        L->top = top;
        table = &base[-1].value.closure->nilKeys;
    }
    else
    {
        table = &base[-1].value.closure->assignedValues;
    }

    hks_obj_settable(L, table, top - 2, top - 1);
    L->top -= 2;
    return 0;
}
}
}
}   // namespace f4m_141a13fe0

// @f4 0x141a14060
// hkbInternal::hks::debuggerIndexMeta   luastatedebuginstance.cpp:263
namespace f4m_141a14070 {
namespace hkbInternal
{
    // A Havok Script value: its type tag and its payload.
    struct HksObject
    {
        unsigned int t;
        void* v;
    };

    struct lua_Debug;

    // The script function being called: its environment table and its first upvalue.
    struct HksClosure
    {
        void* m_next;
        size_t m_size;
        void* m_function;
        void* m_name;
        size_t m_numUpvalues;
        void* m_debugInfo;
        HksObject m_env;
        HksObject m_upvalue;
    };

    struct CallStack
    {
        void* m_records;
        void* m_lastrecord;
        void* m_current;
        const void* m_current_lua_pc;
        const void* m_hook_return_addr;
        int m_hook_level;
    };

    struct ApiStack
    {
        HksObject* top;
        HksObject* base;
        HksObject* alloc_top;
        HksObject* bottom;
    };

    struct lua_State
    {
        void* m_next;
        size_t m_size;
        void* m_global;
        CallStack m_callStack;
        ApiStack m_apistack;
    };

    const char* hks_obj_tolstring(lua_State* s, HksObject* obj, size_t* len);
    HksObject hks_obj_gettable(lua_State* s, HksObject table, const HksObject* key);
    const char* lua_getlocal(lua_State* s, lua_Debug* ar, int n);
    const char* lua_getupvalue(lua_State* s, int funcindex, int n);

    namespace hks
    {
        // Type tags of the script values this function reads.
        const unsigned int TLIGHTUSERDATA = 2;
        const unsigned int TUSERDATA = 7;
        // The pseudo-index of the function whose upvalues are searched.
        const int FUNCTION_UPVALUE_INDEX = -10005;
        // Size of a full userdata's header in front of its data.
        const int USERDATA_HEADER_SIZE = 0x20;

        // __index for the debugger's evaluation environment: looks the key up among the locals, then the upvalues,
        // then the globals of the function being debugged.
        // src: PC_PDB_2019 0x141a14070
        int debuggerIndexMeta(lua_State* L)
        {
            HksObject* keyObject = L->m_apistack.base + 1;
            const char* key = keyObject >= L->m_apistack.top ? NULL : hks_obj_tolstring(L, keyObject, NULL);

            lua_Debug* ar = NULL;
            const HksClosure* closure = static_cast<const HksClosure*>((L->m_apistack.base - 1)->v);
            const unsigned int type = closure->m_upvalue.t & 0xf;
            if (type == TUSERDATA)
            {
                ar = reinterpret_cast<lua_Debug*>(static_cast<char*>(closure->m_upvalue.v) + USERDATA_HEADER_SIZE);
            }
            else if (type == TLIGHTUSERDATA)
            {
                ar = static_cast<lua_Debug*>(closure->m_upvalue.v);
            }

            const char* name;
            for (int i = 1; (name = lua_getlocal(L, ar, i)) != NULL; i++)
            {
                if (name[0] != '(' && strcmp(name, key) == 0)
                {
                    return 1;
                }
                L->m_apistack.top--;
            }

            for (int i = 1; (name = lua_getupvalue(L, FUNCTION_UPVALUE_INDEX, i)) != NULL; i++)
            {
                if (strlen(name) != 0 && strcmp(name, key) == 0)
                {
                    return 1;
                }
                L->m_apistack.top--;
            }

            const HksClosure* function = static_cast<const HksClosure*>((L->m_apistack.base - 1)->v);
            L->m_apistack.top[-1] = hks_obj_gettable(L, function->m_env, L->m_apistack.top - 1);
            return 1;
        }
    }
}
}   // namespace f4m_141a14070

// @f4 0x141a17a20
// hkbInternal::hks::dlmalloc::hks_mspace_free   hks_dlmalloc.cpp:3541
#pragma push_macro("CINUSE_BIT")
#pragma push_macro("CORRUPTION_ERROR_ACTION")
#pragma push_macro("FLAG_BITS")
#pragma push_macro("INUSE_BITS")
#pragma push_macro("MMAP_FOOT_PAD")
#pragma push_macro("NSMALLBINS")
#pragma push_macro("NTREEBINS")
#pragma push_macro("PINUSE_BIT")
#pragma push_macro("POSTACTION")
#pragma push_macro("PREACTION")
#pragma push_macro("RTCHECK")
#pragma push_macro("SIZE_T_BITSIZE")
#pragma push_macro("SIZE_T_ONE")
#pragma push_macro("SMALLBIN_SHIFT")
#pragma push_macro("TREEBIN_SHIFT")
#pragma push_macro("USAGE_ERROR_ACTION")
#pragma push_macro("chunk_minus_offset")
#pragma push_macro("chunk_plus_offset")
#pragma push_macro("chunksize")
#pragma push_macro("cinuse")
#pragma push_macro("clear_pinuse")
#pragma push_macro("clear_smallmap")
#pragma push_macro("clear_treemap")
#pragma push_macro("idx2bit")
#pragma push_macro("is_mmapped")
#pragma push_macro("is_small")
#pragma push_macro("leftshift_for_tree_index")
#pragma push_macro("mark_smallmap")
#pragma push_macro("mark_treemap")
#pragma push_macro("mem2chunk")
#pragma push_macro("ok_address")
#pragma push_macro("ok_inuse")
#pragma push_macro("ok_magic")
#pragma push_macro("ok_next")
#pragma push_macro("ok_pinuse")
#pragma push_macro("pinuse")
#pragma push_macro("set_foot")
#pragma push_macro("set_free_with_pinuse")
#pragma push_macro("set_size_and_pinuse_of_free_chunk")
#pragma push_macro("should_trim")
#pragma push_macro("small_index")
#pragma push_macro("smallbin_at")
#pragma push_macro("smallmap_is_marked")
#pragma push_macro("treebin_at")
#pragma push_macro("treemap_is_marked")
namespace f4m_141a17a30 {
// Havok Script's embedded copy of Doug Lea's dlmalloc (public domain), built
// INSECURE, without FOOTERS and without locks.
namespace hkbInternal { namespace hks { namespace dlmalloc {

typedef unsigned int bindex_t;
typedef unsigned int binmap_t;

struct malloc_chunk
{
    size_t prev_foot;
    size_t head;
    malloc_chunk* fd;
    malloc_chunk* bk;
};
typedef malloc_chunk* mchunkptr;
typedef malloc_chunk* sbinptr;

struct malloc_tree_chunk
{
    size_t prev_foot;
    size_t head;
    malloc_tree_chunk* fd;
    malloc_tree_chunk* bk;
    malloc_tree_chunk* child[2];
    malloc_tree_chunk* parent;
    bindex_t index;
};
typedef malloc_tree_chunk* tchunkptr;
typedef malloc_tree_chunk* tbinptr;

struct malloc_state
{
    binmap_t smallmap;
    binmap_t treemap;
    size_t dvsize;
    size_t topsize;
    char* least_addr;
    mchunkptr dv;
    mchunkptr top;
    size_t trim_check;
    size_t release_checks;
    size_t magic;
    mchunkptr smallbins[(32 + 1) * 2];
    tbinptr treebins[32];
    size_t footprint;
};
typedef malloc_state* mstate;

int hks_unmap(malloc_state* m, void* ptr, size_t size);
size_t release_unused_segments(malloc_state* m);
int hks_dlmalloc_sys_trim(malloc_state* m, size_t pad);

#define SIZE_T_ONE ((size_t)1)
#define SIZE_T_BITSIZE (sizeof(size_t) << 3)
#define PINUSE_BIT (SIZE_T_ONE)
#define CINUSE_BIT ((size_t)2)
#define INUSE_BITS (PINUSE_BIT | CINUSE_BIT)
#define FLAG_BITS ((size_t)7)
#define MMAP_FOOT_PAD ((size_t)0x20)
#define NSMALLBINS (32U)
#define NTREEBINS (32U)
#define SMALLBIN_SHIFT (3U)
#define TREEBIN_SHIFT (8U)

#define mem2chunk(mem) ((mchunkptr)((char*)(mem) - 0x10))
#define chunksize(p) ((p)->head & ~(FLAG_BITS))
#define cinuse(p) ((p)->head & CINUSE_BIT)
#define pinuse(p) ((p)->head & PINUSE_BIT)
#define is_mmapped(p) (((p)->head & INUSE_BITS) == 0)
#define chunk_plus_offset(p, s) ((mchunkptr)(((char*)(p)) + (s)))
#define chunk_minus_offset(p, s) ((mchunkptr)(((char*)(p)) - (s)))
#define clear_pinuse(p) ((p)->head &= ~PINUSE_BIT)
#define set_foot(p, s) (((mchunkptr)((char*)(p) + (s)))->prev_foot = (s))
#define set_size_and_pinuse_of_free_chunk(p, s) ((p)->head = (s | PINUSE_BIT), set_foot(p, s))
#define set_free_with_pinuse(p, s, n) (clear_pinuse(n), set_size_and_pinuse_of_free_chunk(p, s))

#define is_small(s) (((s) >> SMALLBIN_SHIFT) < NSMALLBINS)
#define small_index(s) (bindex_t)((s) >> SMALLBIN_SHIFT)
#define smallbin_at(M, i) ((sbinptr)((char*)&((M)->smallbins[(i) << 1])))
#define treebin_at(M, i) (&((M)->treebins[i]))
#define idx2bit(i) ((binmap_t)(1) << (i))
#define mark_smallmap(M, i) ((M)->smallmap |= idx2bit(i))
#define clear_smallmap(M, i) ((M)->smallmap &= ~idx2bit(i))
#define smallmap_is_marked(M, i) ((M)->smallmap & idx2bit(i))
#define mark_treemap(M, i) ((M)->treemap |= idx2bit(i))
#define clear_treemap(M, i) ((M)->treemap &= ~idx2bit(i))
#define treemap_is_marked(M, i) ((M)->treemap & idx2bit(i))
#define leftshift_for_tree_index(i) ((i == NTREEBINS - 1) ? 0 : ((SIZE_T_BITSIZE - SIZE_T_ONE) - (((i) >> 1) + TREEBIN_SHIFT - 2)))
#define RTCHECK(e) (1)
#define ok_address(M, a) (1)
#define ok_next(b, n) (1)
#define ok_inuse(p) (1)
#define ok_pinuse(p) (1)
#define ok_magic(M) (1)
#define PREACTION(M) (0)
#define POSTACTION(M)
#define USAGE_ERROR_ACTION(m, p) abort()
#define CORRUPTION_ERROR_ACTION(m) abort()
#define should_trim(M, s) ((s) > (M)->trim_check)

static __forceinline bindex_t compute_tree_index(size_t S)
{
    bindex_t I;
    size_t X = S >> TREEBIN_SHIFT;
    if (X == 0)
        I = 0;
    else if (X > 0xFFFF)
        I = NTREEBINS - 1;
    else {
        unsigned int K;
        _BitScanReverse((unsigned long*)&K, (unsigned long)X);
        I = (bindex_t)((K << 1) + ((S >> (K + (TREEBIN_SHIFT - 1)) & 1)));
    }
    return I;
}

static __forceinline void insert_small_chunk(mstate M, mchunkptr P, size_t S)
{
    bindex_t I = small_index(S);
    mchunkptr B = smallbin_at(M, I);
    mchunkptr F = B;
    if (!smallmap_is_marked(M, I))
        mark_smallmap(M, I);
    else if (RTCHECK(ok_address(M, B->fd)))
        F = B->fd;
    else {
        CORRUPTION_ERROR_ACTION(M);
    }
    B->fd = P;
    F->bk = P;
    P->fd = F;
    P->bk = B;
}

static __forceinline void unlink_small_chunk(mstate M, mchunkptr P, size_t S)
{
    mchunkptr F = P->fd;
    mchunkptr B = P->bk;
    bindex_t I = small_index(S);
    if (F == B)
        clear_smallmap(M, I);
    else if (RTCHECK((F == smallbin_at(M, I) || ok_address(M, F)) &&
                     (B == smallbin_at(M, I) || ok_address(M, B)))) {
        F->bk = B;
        B->fd = F;
    }
    else {
        CORRUPTION_ERROR_ACTION(M);
    }
}

static __forceinline void insert_large_chunk(mstate M, tchunkptr X, size_t S)
{
    tbinptr* H;
    bindex_t I = compute_tree_index(S);
    H = treebin_at(M, I);
    X->index = I;
    X->child[0] = X->child[1] = 0;
    if (!treemap_is_marked(M, I)) {
        mark_treemap(M, I);
        *H = X;
        X->parent = (tchunkptr)H;
        X->fd = X->bk = X;
    }
    else {
        tchunkptr T = *H;
        size_t K = S << leftshift_for_tree_index(I);
        for (;;) {
            if (chunksize(T) != S) {
                tchunkptr* C = &(T->child[(K >> (SIZE_T_BITSIZE - SIZE_T_ONE)) & 1]);
                K <<= 1;
                if (*C != 0)
                    T = *C;
                else if (RTCHECK(ok_address(M, C))) {
                    *C = X;
                    X->parent = T;
                    X->fd = X->bk = X;
                    break;
                }
                else {
                    CORRUPTION_ERROR_ACTION(M);
                    break;
                }
            }
            else {
                tchunkptr F = T->fd;
                if (RTCHECK(ok_address(M, T) && ok_address(M, F))) {
                    T->fd = F->bk = X;
                    X->fd = F;
                    X->bk = T;
                    X->parent = 0;
                    break;
                }
                else {
                    CORRUPTION_ERROR_ACTION(M);
                    break;
                }
            }
        }
    }
}

static __forceinline void unlink_large_chunk(mstate M, tchunkptr X)
{
    tchunkptr XP = X->parent;
    tchunkptr R;
    if (X->bk != X) {
        tchunkptr F = X->fd;
        R = X->bk;
        if (RTCHECK(ok_address(M, F))) {
            F->bk = R;
            R->fd = F;
        }
        else {
            CORRUPTION_ERROR_ACTION(M);
        }
    }
    else {
        tchunkptr* RP;
        if (((R = *(RP = &(X->child[1]))) != 0) ||
            ((R = *(RP = &(X->child[0]))) != 0)) {
            tchunkptr* CP;
            while ((*(CP = &(R->child[1])) != 0) ||
                   (*(CP = &(R->child[0])) != 0)) {
                R = *(RP = CP);
            }
            if (RTCHECK(ok_address(M, RP)))
                *RP = 0;
            else {
                CORRUPTION_ERROR_ACTION(M);
            }
        }
    }
    if (XP != 0) {
        tbinptr* H = treebin_at(M, X->index);
        if (X == *H) {
            if ((*H = R) == 0)
                clear_treemap(M, X->index);
        }
        else if (RTCHECK(ok_address(M, XP))) {
            if (XP->child[0] == X)
                XP->child[0] = R;
            else
                XP->child[1] = R;
        }
        else
            CORRUPTION_ERROR_ACTION(M);
        if (R != 0) {
            if (RTCHECK(ok_address(M, R))) {
                tchunkptr C0, C1;
                R->parent = XP;
                if ((C0 = X->child[0]) != 0) {
                    if (RTCHECK(ok_address(M, C0))) {
                        R->child[0] = C0;
                        C0->parent = R;
                    }
                    else
                        CORRUPTION_ERROR_ACTION(M);
                }
                if ((C1 = X->child[1]) != 0) {
                    if (RTCHECK(ok_address(M, C1))) {
                        R->child[1] = C1;
                        C1->parent = R;
                    }
                    else
                        CORRUPTION_ERROR_ACTION(M);
                }
            }
            else
                CORRUPTION_ERROR_ACTION(M);
        }
    }
}

static __forceinline void unlink_chunk(mstate M, mchunkptr P, size_t S)
{
    if (is_small(S))
        unlink_small_chunk(M, P, S);
    else {
        tchunkptr TP = (tchunkptr)(P);
        unlink_large_chunk(M, TP);
    }
}

}}}

namespace hkbInternal { namespace hks { namespace dlmalloc {

// src: PC_PDB_2019 0x141a17a30
void hks_mspace_free(void* msp, void* mem)
{
    if (mem != 0) {
        mchunkptr p = mem2chunk(mem);
        mstate fm = (mstate)msp;
        if (!ok_magic(fm)) {
            USAGE_ERROR_ACTION(fm, p);
            return;
        }
        if (!PREACTION(fm)) {
            if (RTCHECK(ok_address(fm, p) && ok_inuse(p))) {
                size_t psize = chunksize(p);
                mchunkptr next = chunk_plus_offset(p, psize);
                if (!pinuse(p)) {
                    size_t prevsize = p->prev_foot;
                    if (is_mmapped(p)) {
                        psize += prevsize + MMAP_FOOT_PAD;
                        if (hks_unmap(fm, (char*)p - prevsize, psize) == 0)
                            fm->footprint -= psize;
                        goto postaction;
                    }
                    else {
                        mchunkptr prev = chunk_minus_offset(p, prevsize);
                        psize += prevsize;
                        p = prev;
                        if (RTCHECK(ok_address(fm, prev))) {
                            if (p != fm->dv) {
                                unlink_chunk(fm, p, prevsize);
                            }
                            else if ((next->head & INUSE_BITS) == INUSE_BITS) {
                                fm->dvsize = psize;
                                set_free_with_pinuse(p, psize, next);
                                goto postaction;
                            }
                        }
                        else
                            goto erroraction;
                    }
                }

                if (RTCHECK(ok_next(p, next) && ok_pinuse(next))) {
                    if (!cinuse(next)) {
                        if (next == fm->top) {
                            size_t tsize = fm->topsize += psize;
                            fm->top = p;
                            p->head = tsize | PINUSE_BIT;
                            if (p == fm->dv) {
                                fm->dv = 0;
                                fm->dvsize = 0;
                            }
                            if (should_trim(fm, tsize))
                                hks_dlmalloc_sys_trim(fm, 0);
                            goto postaction;
                        }
                        else if (next == fm->dv) {
                            size_t dsize = fm->dvsize += psize;
                            fm->dv = p;
                            set_size_and_pinuse_of_free_chunk(p, dsize);
                            goto postaction;
                        }
                        else {
                            size_t nsize = chunksize(next);
                            psize += nsize;
                            unlink_chunk(fm, next, nsize);
                            set_size_and_pinuse_of_free_chunk(p, psize);
                            if (p == fm->dv) {
                                fm->dvsize = psize;
                                goto postaction;
                            }
                        }
                    }
                    else
                        set_free_with_pinuse(p, psize, next);

                    if (is_small(psize)) {
                        insert_small_chunk(fm, p, psize);
                    }
                    else {
                        tchunkptr tp = (tchunkptr)p;
                        insert_large_chunk(fm, tp, psize);
                        if (--fm->release_checks == 0)
                            release_unused_segments(fm);
                    }
                    goto postaction;
                }
            }
        erroraction:
            USAGE_ERROR_ACTION(fm, p);
        postaction:
            POSTACTION(fm);
        }
    }
}

}}}
}   // namespace f4m_141a17a30
#pragma pop_macro("CINUSE_BIT")
#pragma pop_macro("CORRUPTION_ERROR_ACTION")
#pragma pop_macro("FLAG_BITS")
#pragma pop_macro("INUSE_BITS")
#pragma pop_macro("MMAP_FOOT_PAD")
#pragma pop_macro("NSMALLBINS")
#pragma pop_macro("NTREEBINS")
#pragma pop_macro("PINUSE_BIT")
#pragma pop_macro("POSTACTION")
#pragma pop_macro("PREACTION")
#pragma pop_macro("RTCHECK")
#pragma pop_macro("SIZE_T_BITSIZE")
#pragma pop_macro("SIZE_T_ONE")
#pragma pop_macro("SMALLBIN_SHIFT")
#pragma pop_macro("TREEBIN_SHIFT")
#pragma pop_macro("USAGE_ERROR_ACTION")
#pragma pop_macro("chunk_minus_offset")
#pragma pop_macro("chunk_plus_offset")
#pragma pop_macro("chunksize")
#pragma pop_macro("cinuse")
#pragma pop_macro("clear_pinuse")
#pragma pop_macro("clear_smallmap")
#pragma pop_macro("clear_treemap")
#pragma pop_macro("idx2bit")
#pragma pop_macro("is_mmapped")
#pragma pop_macro("is_small")
#pragma pop_macro("leftshift_for_tree_index")
#pragma pop_macro("mark_smallmap")
#pragma pop_macro("mark_treemap")
#pragma pop_macro("mem2chunk")
#pragma pop_macro("ok_address")
#pragma pop_macro("ok_inuse")
#pragma pop_macro("ok_magic")
#pragma pop_macro("ok_next")
#pragma pop_macro("ok_pinuse")
#pragma pop_macro("pinuse")
#pragma pop_macro("set_foot")
#pragma pop_macro("set_free_with_pinuse")
#pragma pop_macro("set_size_and_pinuse_of_free_chunk")
#pragma pop_macro("should_trim")
#pragma pop_macro("small_index")
#pragma pop_macro("smallbin_at")
#pragma pop_macro("smallmap_is_marked")
#pragma pop_macro("treebin_at")
#pragma pop_macro("treemap_is_marked")

// @f4 0x141a18020
// hkbInternal::hks::dlmalloc::has_segment_link   hks_dlmalloc.cpp:1655
namespace f4m_141a18030 {
struct RangeNode_141a18030
{
    uint64_t unk00;
    uint64_t unk08;
    RangeNode_141a18030* next;
};

struct RangeQuery_141a18030
{
    uint64_t start;
    uint64_t length;
};

int hks_dlmalloc_has_segment_link(RangeNode_141a18030* node, RangeQuery_141a18030* query)
{
    uint64_t start = query->start;
    RangeNode_141a18030* current = (RangeNode_141a18030*)((char*)node + 0x370);

    for (;;)
    {
        if ((uint64_t)current >= start)
        {
            uint64_t end = query->length + start;
            if ((uint64_t)current < end)
                return 1;
        }

        current = current->next;
        if (current == 0)
            return 0;
    }
}
}   // namespace f4m_141a18030

// @f4 0x141a18ad0
// hkbInternal::hks::dlmalloc::release_unused_segments   hks_dlmalloc.cpp:3042
namespace f4m_141a18ae0 {
namespace hkbInternal {
namespace hks {
namespace dlmalloc {

struct malloc_chunk {
    size_t prev_foot;
    size_t head;
    malloc_chunk* fd;
    malloc_chunk* bk;
};

struct malloc_tree_chunk {
    size_t prev_foot;
    size_t head;
    malloc_tree_chunk* fd;
    malloc_tree_chunk* bk;
    malloc_tree_chunk* child[2];
    malloc_tree_chunk* parent;
    uint32_t index;
};

struct malloc_segment {
    char* base;
    size_t size;
    malloc_segment* next;
    uint32_t sflags;
};

struct malloc_state {
    uint32_t smallmap;
    uint32_t treemap;
    size_t dvsize;
    size_t topsize;
    char* least_addr;
    malloc_chunk* dv;
    malloc_chunk* top;
    size_t trim_check;
    size_t release_checks;
    size_t magic;
    malloc_chunk* smallbins[66];
    malloc_tree_chunk* treebins[32];
    size_t footprint;
    size_t max_footprint;
    uint32_t mflags;
    malloc_segment seg;
};

int hks_unmap(malloc_state* m, void* ptr, size_t size);

static inline uint32_t compute_tree_index(size_t S) {
    size_t X = S >> 8;
    if (X == 0) {
        return 0;
    } else if (X > 0xffff) {
        return 31;
    } else {
        unsigned long K;
        _BitScanReverse(&K, static_cast<unsigned long>(X));
        return static_cast<uint32_t>((K << 1) + ((S >> (K + 7)) & 1));
    }
}

// src: PC_PDB_2019 0x141a18ae0
size_t release_unused_segments(malloc_state* m) {
    size_t released = 0;
    int nsegs = 0;
    malloc_segment* pred = &m->seg;
    malloc_segment* sp = pred->next;
    while (sp != 0) {
        char* base = sp->base;
        size_t size = sp->size;
        malloc_segment* next = sp->next;
        ++nsegs;
        if ((sp->sflags & 1) != 0 && (sp->sflags & 8) == 0) {
            size_t align = (reinterpret_cast<size_t>(base) & 7) == 0
                ? 0
                : ((8 - (reinterpret_cast<size_t>(base) & 7)) & 7);
            malloc_chunk* p = reinterpret_cast<malloc_chunk*>(base + align);
            size_t psize = p->head & ~static_cast<size_t>(7);
            if ((p->head & 3) == 1 && reinterpret_cast<char*>(p) + psize >= base + size - 0x48) {
                malloc_tree_chunk* tp = reinterpret_cast<malloc_tree_chunk*>(p);
                if (p == m->dv) {
                    m->dv = 0;
                    m->dvsize = 0;
                } else {
                    malloc_tree_chunk* xp = tp->parent;
                    malloc_tree_chunk* r;
                    if (tp->bk != tp) {
                        malloc_tree_chunk* f = tp->fd;
                        r = tp->bk;
                        f->bk = r;
                        r->fd = f;
                    } else {
                        malloc_tree_chunk** rp;
                        if ((r = *(rp = &(tp->child[1]))) != 0 || (r = *(rp = &(tp->child[0]))) != 0) {
                            malloc_tree_chunk** cp;
                            while ((*(cp = &(r->child[1])) != 0) || (*(cp = &(r->child[0])) != 0)) {
                                r = *(rp = cp);
                            }
                            *rp = 0;
                        }
                    }
                    if (xp != 0) {
                        malloc_tree_chunk** h = &m->treebins[tp->index];
                        if (tp == *h) {
                            if ((*h = r) == 0) {
                                m->treemap &= ~(1u << tp->index);
                            }
                        } else {
                            if (xp->child[0] == tp) {
                                xp->child[0] = r;
                            } else {
                                xp->child[1] = r;
                            }
                        }
                        if (r != 0) {
                            r->parent = xp;
                            malloc_tree_chunk* c0;
                            malloc_tree_chunk* c1;
                            if ((c0 = tp->child[0]) != 0) {
                                r->child[0] = c0;
                                c0->parent = r;
                            }
                            if ((c1 = tp->child[1]) != 0) {
                                r->child[1] = c1;
                                c1->parent = r;
                            }
                        }
                    }
                }
                if (hks_unmap(m, base, size) == 0) {
                    released += size;
                    m->footprint -= size;
                    sp = pred;
                    sp->next = next;
                } else {
                    uint32_t idx = compute_tree_index(psize);
                    tp->index = idx;
                    tp->child[0] = tp->child[1] = 0;
                    malloc_tree_chunk** h = &m->treebins[idx];
                    if ((m->treemap & (1u << idx)) == 0) {
                        m->treemap |= (1u << idx);
                        *h = tp;
                        tp->parent = reinterpret_cast<malloc_tree_chunk*>(h);
                        tp->fd = tp->bk = tp;
                    } else {
                        malloc_tree_chunk* t = *h;
                        size_t k = psize << ((idx == 31) ? 0 : (static_cast<size_t>(63) - ((idx >> 1) + 6)));
                        for (;;) {
                            if ((t->head & ~static_cast<size_t>(7)) != psize) {
                                malloc_tree_chunk** c = &(t->child[(k >> 63) & 1]);
                                k <<= 1;
                                if (*c != 0) {
                                    t = *c;
                                } else {
                                    *c = tp;
                                    tp->parent = t;
                                    tp->fd = tp->bk = tp;
                                    break;
                                }
                            } else {
                                malloc_tree_chunk* f = t->fd;
                                t->fd = f->bk = tp;
                                tp->fd = f;
                                tp->bk = t;
                                tp->parent = 0;
                                break;
                            }
                        }
                    }
                }
            }
        }
        pred = sp;
        sp = next;
    }
    m->release_checks = (nsegs > 0xfff) ? nsegs : 0xfff;
    return released;
}

}  // namespace dlmalloc
}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a18ae0

// @f4 0x141a1a320
// hkbInternal::hks::BytecodeReader::readFunction   bytecodereader.cpp:501
namespace f4m_141a1a330 {
extern int BytecodeReader_Reader_readInt(void *, int &);
namespace hkbInternal {
struct lua_State;
struct HksCompilerSettings {
  char config[24];
  int sharing;
};
namespace hks {
class InternString;
enum AllocTypes {
  MethodAllocation = 5,
  InstructionAllocation = 10,
  ChildAllocation = 11
};
void *getMemoryNoHeader(lua_State *, size_t, AllocTypes);
void *getMemoryNoSweep(lua_State *, size_t, AllocTypes);
struct Method {
  struct DebugInfo {
    char lineData[40];
    InternString *source;
  };
  template <class T> struct Array {
    unsigned size;
    T *data;
  };
  char gcHeader[16];
  unsigned short num_upvals, m_numRegisters;
  unsigned char num_params, m_flags;
  Array<const unsigned> instructions;
  Array<void *> constants;
  Array<Method *> children;
  DebugInfo *m_debug;
  static void *operator new(size_t n, lua_State *state) {
    Method *fun =
        static_cast<Method *>(getMemoryNoSweep(state, n, MethodAllocation));
    memset(&fun->num_upvals, 0, sizeof(Method) - sizeof(fun->gcHeader));
    return fun;
  }
};
class BytecodeReader {
  class Reader {
    char streamState[88];
    friend class BytecodeReader;

  protected:
    int readByte(unsigned char &);
    int readSize(size_t &);
    int readVars(char *, size_t, size_t);
    void readAlignmentBytes();
    void *getNextReadPos();
    template <int Mode> int readBytes(char *, size_t);
  };
  lua_State *m_state;
  BytecodeReader *m_next;
  Reader m_reader;
  unsigned m_ccallDepth;
  const char *m_chunkName;
  Method *m_method;
  const HksCompilerSettings *m_compilerSettings;

protected:
  void signalError(const char *);
  int readConstants(Method *);
  int readDebug(Method::DebugInfo **, InternString *);
  int readFunction(Method *, InternString *);
};
// src: PC_PDB_2019 0x141a1a330
int BytecodeReader::readFunction(Method *fun, InternString *parent_name) {
  if (++m_ccallDepth > 128) {
    signalError("code too deep");
    return 0;
  }
  int success;
  {
    int tempVal = 0;
    success = BytecodeReader_Reader_readInt(&m_reader, tempVal) != 0;
    fun->num_upvals = static_cast<unsigned short>(tempVal);
    success = success && BytecodeReader_Reader_readInt(&m_reader, tempVal);
    fun->num_params = static_cast<unsigned char>(tempVal);
    success = success && m_reader.readByte(fun->m_flags);
    if (m_compilerSettings->sharing == 1)
      fun->m_flags |= 8;
    else if (m_compilerSettings->sharing == 2)
      fun->m_flags |= 24;
    success = success && BytecodeReader_Reader_readInt(&m_reader, tempVal);
    fun->m_numRegisters = static_cast<unsigned short>(tempVal);
  }
  {
    size_t sz = 0;
    success = success && m_reader.readSize(sz);
    fun->instructions.size = static_cast<unsigned>(sz);
  }
  fun->instructions.data = 0;
  if (success && fun->instructions.size) {
    if (m_compilerSettings->sharing == 0) {
      fun->instructions.data = static_cast<unsigned *>(getMemoryNoHeader(
          m_state, size_t(fun->instructions.size) * sizeof(unsigned),
          InstructionAllocation));
      m_reader.readAlignmentBytes();
      success =
          success &&
          m_reader.readVars(reinterpret_cast<char *>(
                                const_cast<unsigned *>(fun->instructions.data)),
                            size_t(fun->instructions.size) * sizeof(unsigned),
                            sizeof(unsigned)) != 0;
    } else if (m_compilerSettings->sharing == 1) {
      m_reader.readAlignmentBytes();
      const unsigned *inBytecode =
          static_cast<unsigned *>(m_reader.getNextReadPos());
      success =
          success && m_reader.readBytes<0>(0, size_t(fun->instructions.size) *
                                                  sizeof(unsigned)) != 0;
      if (success)
        fun->instructions.data = inBytecode;
      success = success && fun->instructions.data;
    } else if (m_compilerSettings->sharing == 2) {
      size_t lsz = 0;
      success = success && m_reader.readSize(lsz) != 0;
      if (success)
        fun->instructions.data = reinterpret_cast<const unsigned *>(lsz);
      success = success && fun->instructions.data;
    }
  }
  success = success && readConstants(fun);
  {
    int hasDebug;
    BytecodeReader_Reader_readInt(&m_reader, hasDebug);
    if (hasDebug)
      success = success && readDebug(&fun->m_debug, parent_name);
  }
  {
    int numChildren = 0;
    success = success && BytecodeReader_Reader_readInt(&m_reader, numChildren);
    if (success && numChildren > 0) {
      size_t bytes = sizeof(Method *) * numChildren;
      fun->children.data = static_cast<Method **>(
          getMemoryNoHeader(m_state, bytes, ChildAllocation));
      memset(fun->children.data, 0, bytes);
      for (int i = 0; success && i < numChildren; ++i) {
        Method *child = new (m_state) Method;
        fun->children.data[i] = child;
        fun->children.size = i + 1;
        success = success &&
                  readFunction(child, !fun->m_debug ? 0 : fun->m_debug->source);
      }
    }
  }
  --m_ccallDepth;
  return success;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a1a330

// @f4 0x141a1ae50
// hkbInternal::hks::BytecodeReader::Reader::readVars   bytecodereader.cpp:170
namespace f4m_141a1ae60 {
namespace hkbInternal { namespace hks {

class BytecodeReader
{
public:
    class Reader
    {
    protected:
        enum StreamState { };

        int readVars(char* destination, unsigned __int64 byteCount, unsigned __int64 varSize);
        template <int N>
        int readBytes(char* destination, unsigned __int64 byteCount);
        void signalError(const char* message);

        BytecodeReader* m_owner;                    // +0
        void*           m_state;                    // +8
        void*           m_reader;                   // +16
        void*           m_readerData;               // +24
        unsigned __int64 m_bytesRemaining;          // +32
        const char*     m_bufferPos;                // +40
        StreamState     m_streamState;              // +48
        int             m_endianSwap;               // +52
        unsigned int    m_sizeTSize;                // +56
        char*           m_stringbuffer;             // +64
        unsigned __int64 m_stringbuffersize;        // +72
        unsigned __int64 m_offset;                  // +80
    };
};

}}

extern const char DAT_142df67c0[];

// src: PC_PDB_2019 0x141a1ae60
int hkbInternal::hks::BytecodeReader::Reader::readVars(char* destination, unsigned __int64 byteCount, unsigned __int64 varSize)
{
    int result = 0;

    if (readBytes<1>(destination, byteCount)) {
        if (m_endianSwap != 0) {
            uint8_t* p = reinterpret_cast<uint8_t*>(destination);

            switch (varSize) {
            case 1:
                result = 1;
                break;
            case 2:
                if (byteCount != 0) {
                    unsigned __int64 count = (byteCount - 1) / 2 + 1;
                    do {
                        uint8_t tmp = p[0];
                        p[0] = p[1];
                        p[1] = tmp;
                        p += 2;
                    } while (--count);
                }
                result = 1;
                break;
            case 4:
                if (byteCount != 0) {
                    uint8_t* q = p + 1;
                    unsigned __int64 count = (byteCount - 1) / 4 + 1;
                    do {
                        uint8_t tmp = q[-1];
                        q[-1] = q[2];
                        q[2] = tmp;
                        tmp = q[0];
                        q[0] = q[1];
                        q[1] = tmp;
                        q += 4;
                    } while (--count);
                }
                result = 1;
                break;
            case 8:
                if (byteCount != 0) {
                    uint8_t* q = p + 1;
                    byteCount = (byteCount - 1) / 8 + 1;
                    do {
                        uint8_t tmp = q[-1];
                        q[-1] = q[6];
                        q[6] = tmp;
                        tmp = q[0];
                        q[0] = q[5];
                        q[5] = tmp;
                        tmp = q[1];
                        q[1] = q[4];
                        q[4] = tmp;
                        tmp = q[2];
                        q[2] = q[3];
                        q[3] = tmp;
                        q += 8;
                    } while (--byteCount);
                }
                result = 1;
                break;
            default:
                signalError(DAT_142df67c0);
                result = 0;
                break;
            }
        } else {
            result = 1;
        }
    }

    return result;
}
}   // namespace f4m_141a1ae60

// @f4 0x141a1b550
// hkbInternal::hks::HashTable::Create   table.cpp:1580
namespace f4m_141a1b560 {
// src: PC_PDB_2019 0x141a1b560

extern "C" const unsigned char s_log_2[];

namespace hkbInternal {

struct HksObject {
    uint64_t m_raw[2];
};

namespace hks {
struct ChunkHeader {
    uint64_t m_header[2];
};
struct HksGlobal {
    char m_pad[0x1c4];
    unsigned int m_tableVersion;
};
struct Metatable;
}

struct lua_State : hks::ChunkHeader {
    hks::HksGlobal* m_global;
};

namespace hks {

class HashTable : ChunkHeader {
public:
    class Node {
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

    static HashTable* Create(lua_State* s, unsigned int arraySize, unsigned int hashSize);
    static uint64_t getHashPartBytes(unsigned int hashSize);

protected:
    Node* hashPartAllocationToNodes(void* allocation) const;
};

void getTableMemory(lua_State* s, uint64_t tableBytes, uint64_t hashPartBytes,
                    uint64_t arrayPartBytes, void** allocations);

HashTable* HashTable::Create(lua_State* s, unsigned int arraySize, unsigned int hashSize)
{
    unsigned int nodeCount;
    if (hashSize != 0) {
        unsigned int v = hashSize - 1;
        unsigned int lg = 0;
        while (v >= 0x100) {
            v >>= 8;
            lg += 8;
        }
        nodeCount = 1u << (s_log_2[v] + lg);
    } else {
        nodeCount = 0;
    }

    uint64_t hashPartBytes = getHashPartBytes(nodeCount);
    unsigned int arrayPartBytes = arraySize << 4;

    void* allocations[3] = { 0 };
    getTableMemory(s, 0x48, hashPartBytes, arrayPartBytes, allocations);

    HashTable* __restrict t = (HashTable*)allocations[0];
    memset(&t->m_meta, 0, 0x38);

    s->m_global->m_tableVersion += 2;
    t->m_version = s->m_global->m_tableVersion << 4;
    t->m_mask = nodeCount - 1;

    void* hashAllocation = allocations[1];
    if (hashAllocation) {
        memset(hashAllocation, 0, (size_t)hashPartBytes);
        t->m_hashPart = t->hashPartAllocationToNodes(hashAllocation);
        t->m_freeNode = t->m_hashPart + (t->m_mask + 1);
    } else {
        t->m_hashPart = 0;
        t->m_freeNode = 0;
    }

    HksObject* arrayPart = (HksObject*)allocations[2];
    t->m_lastNode = 0;
    t->m_arrayPart = arrayPart;
    if (arrayPart && arrayPartBytes)
        memset(arrayPart, 0, arrayPartBytes);

    t->m_arraySize = arraySize;
    return t;
}

}
}
}   // namespace f4m_141a1b560

// @f4 0x141a1b6e0
// hkbInternal::hks::HashTable::insert   table.cpp:440
namespace f4m_141a1b6f0 {
namespace hkbInternal {

struct HksValue {
    unsigned __int64 m_bits;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

namespace hks {

class GenericChunkHeader { public:
    unsigned __int64 m_reserved[2];
};

struct ChunkHeader : GenericChunkHeader {
};

struct GarbageCollector {
    unsigned __int64 m_reserved[12];
    unsigned int m_phase;

    void writeBarrier(GenericChunkHeader const* parent, HksObject const* child);
};

struct HksGlobal {
    unsigned __int64 m_reserved[11];
    GarbageCollector m_gc;
};

struct HashTable;

} // namespace hks

struct lua_State {
    hks::ChunkHeader m_chunkHeader;
    hks::HksGlobal* m_global;
    unsigned __int64 m_reserved[25];
};

int hksi_luaL_error(lua_State* s, char const* message, ...);

namespace hks {

struct HashTable : ChunkHeader {
    class Node { public:
        HksObject m_key;
        HksObject m_value;
    };

    void* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    unsigned int m_reserved;
    Node* m_freeNode;
    Node* m_lastNode;

protected:
    Node* findKeyPosition(HksObject const* key) const;
    Node* insertNewKey(lua_State* s, HksObject const* key, HksObject const* value, int& newArrayIndex);

private:
    void insert(lua_State* s, HksObject const* key, HksObject const* value);
};

} // namespace hks
} // namespace hkbInternal

inline bool isNilValue(hkbInternal::HksObject o) { return (o.t & 0xfu) == 0; }

// src: PC_PDB_2019 0x141a1b6f0
void hkbInternal::hks::HashTable::insert(hkbInternal::lua_State* s,
                                         hkbInternal::HksObject const* key,
                                         hkbInternal::HksObject const* value)
{
    if ((key->t & 0xfu) == 0) {
        hkbInternal::hksi_luaL_error(s, "table index is nil");
    }

    Node* node = findKeyPosition(key);
    if (node) {
        if (isNilValue(node->m_value)) {
            hkbInternal::hks::GarbageCollector* gc = &s->m_global->m_gc;
            if (gc->m_phase == 1) {
                gc->writeBarrier(this, key);
            }
        }
        HksObject const newValue = *value;
        node->m_value = newValue;
        unsigned int const v = m_version;
        m_version = (((v << 2) ^ v) & 0xffffffc0u) << 25 | ((v >> 1) & 0x7ffffff0u);
    } else {
        int newArrayIndex;
        node = insertNewKey(s, key, value, newArrayIndex);
        if (!node) {
            m_arrayPart[(unsigned int)newArrayIndex] = *value;
        } else {
            hkbInternal::hks::GarbageCollector* gc = &s->m_global->m_gc;
            if (gc->m_phase == 1) {
                gc->writeBarrier(this, key);
            }
            HksObject const newValue = *value;
            node->m_value = newValue;
        }
    }
}
}   // namespace f4m_141a1b6f0

// @f4 0x141a1b800
// hkbInternal::hks::HashTable::insertString   table.cpp:358
namespace f4m_141a1b810 {
// The script engine's interned-string hash table.

namespace hkbInternal
{
    union HksValue
    {
        void* p;
        __int64 i;
        double n;
    };

    struct HksObject
    {
        unsigned int t;  // 0x00 value type
        HksValue v;      // 0x08 value
    };

    enum HksObjectType
    {
        HKS_OBJECT_STRING = 4
    };

    struct lua_State;

    namespace hks
    {
        class GenericChunkHeader
        {
        public:
            void* m_memBlock;  // 0x00
        };

        struct ChunkHeader : GenericChunkHeader
        {
            void* m_allocator;  // 0x08
        };

        class Metatable;

        class InternString : public GenericChunkHeader
        {
        public:
            unsigned __int64 m_lengthbits;  // 0x08
            unsigned int m_hash;            // 0x10
            char m_data[30];                // 0x14
        };

        class GarbageCollector
        {
        public:
            void writeBarrier(GenericChunkHeader const* chunk, HksObject const* obj);
            unsigned char m_unused[0x60];
            int m_state;  // 0x60
        };

        struct HksGlobal
        {
            unsigned char m_unused[0x58];
            GarbageCollector m_gc;  // 0x58
        };
    }

    struct lua_State : hks::ChunkHeader
    {
        hks::HksGlobal* m_global;  // 0x10
    };

    namespace hks
    {
        class HashTable : public ChunkHeader
        {
        public:
            class Node
            {
            public:
                Node* m_next;           // 0x00
                InternString* m_key;    // 0x08
                HksObject m_value;      // 0x10
            };

            void insertString(lua_State* s, InternString* key, HksObject const* value);

            // True while the slot holds no value yet.
            static bool isEmptyObject(HksObject obj)
            {
                return (obj.t & 0x0F) == 0;
            }

            // Tells the collector about a reference the table now holds.
            static void writeBarrierFor(lua_State* s, HashTable* table, HksObject const* obj)
            {
                GarbageCollector& gc = s->m_global->m_gc;
                if (gc.m_state == 1)
                    gc.writeBarrier(table, obj);
            }

        protected:
            Node* findKeyStringPosition(InternString* const key) const;
            Node* insertNewKey(lua_State* s, HksObject const* key, HksObject const* value, int& newArrayIndex);

        public:
            Metatable* m_meta;         // 0x10
            unsigned int m_version;    // 0x18
            unsigned int m_mask;       // 0x1C
            Node* m_hashPart;          // 0x20
            HksObject* m_arrayPart;    // 0x28
            unsigned int m_arraySize;  // 0x30
            Node* m_freeNode;          // 0x38
            Node* m_lastNode;          // 0x40
        };

        // src: PC_PDB_2019 0x141a1b810
        void HashTable::insertString(lua_State* s, InternString* key, HksObject const* value)
        {
            int newArrayIndex;
            HksObject objKey;

            Node* node = findKeyStringPosition(key);
            if (node != 0)
            {
                if (isEmptyObject(node->m_value))
                {
                    HksObject keyObj;
                    keyObj.v.p = key;
                    keyObj.t = HKS_OBJECT_STRING;
                    writeBarrierFor(s, this, &keyObj);
                }
            }
            else
            {
                objKey.v.p = key;
                objKey.t = HKS_OBJECT_STRING;
                node = insertNewKey(s, &objKey, value, newArrayIndex);
                writeBarrierFor(s, this, &objKey);

                HksObject objValue = *value;
                node->m_value = objValue;
                writeBarrierFor(s, this, value);
                return;
            }

            HksObject objValue = *value;
            node->m_value = objValue;
            writeBarrierFor(s, this, value);

            unsigned int version = m_version;
            m_version = ((((version << 2) ^ version) & 0xFFFFFFC0u) << 25) | ((version >> 1) & 0x7FFFFFF0u);
        }
    }
}
}   // namespace f4m_141a1b810

// @f4 0x141a1bff0
// hkbInternal::hks::HashTable::hksNext   table.cpp:782
namespace f4m_141a1c000 {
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
    TLIGHTUSERDATA = 2,
    TNUMBER = 3
};

// src: reasoned name (basic type of a value, read from a copy)
// Q14: the object is taken by value: the game copies all 16 bytes (movups) before reading the tag.
inline unsigned int getBasicType(HksObject obj)
{
    return obj.t & 0xf;
}

// src: reasoned name (copy of a value, as Lua's setobj)
// Q14: the source is taken by value: the game copies the key through one 16-byte register (movups load and store).
inline void setobj(HksObject& dst, HksObject src)
{
    dst = src;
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

    void hksNext(HksObject& it, HksObject& key, HksObject& val) const;

    // src: reasoned name (an iterator value with the top bit clear is an array index; set, a node pointer >> 1)
    static bool isArrayIterator(unsigned __int64 pos) { return (pos & 0x8000000000000000ull) == 0; }

    // src: reasoned name (the chain links are kept below the hash part, one per node, in reverse order)
    Node* getNextNode(const Node* n) const
    {
        return *(reinterpret_cast<Node* const*>(m_hashPart) - ((n - m_hashPart) + (m_mask + 1)) - 1);
    }

    Metatable* m_meta;          // 0x10
    unsigned int m_version;     // 0x18
    unsigned int m_mask;        // 0x1c
    Node* m_hashPart;           // 0x20
    HksObject* m_arrayPart;     // 0x28
    unsigned int m_arraySize;   // 0x30
    Node* m_freeNode;           // 0x38
    Node* m_lastNode;           // 0x40
};

// src: PC_PDB_2019 0x141a1c000
void HashTable::hksNext(HksObject& it, HksObject& key, HksObject& val) const
{
    const unsigned __int64 pos = it.v.native;
    // Q14: the iterator kind is kept in a bool and both starting values chosen from it (the game materializes the
    // bool with sete before one branch).
    const bool bArray = isArrayIterator(pos);
    unsigned __int64 index = bArray ? pos & 0x7fffffffffffffffull : m_arraySize;
    Node* node = bArray ? m_lastNode : reinterpret_cast<Node*>(pos << 1);

    val.t = TNIL;
    while (index < m_arraySize || node)
    {
        if (index < m_arraySize)
        {
            if (getBasicType(m_arrayPart[static_cast<unsigned int>(index)]) != TNIL)
            {
                key.v.number = static_cast<float>(index + 1);
                key.t = TNUMBER;
                // Q14: the element is copied through a local (both halves loaded before the stores, as the game).
                const HksObject obj = m_arrayPart[static_cast<unsigned int>(index)];
                val = obj;
            }
            ++index;
        }
        else
        {
            // Q14: the value is copied through a local (both halves loaded before the stores, as the game).
            const HksObject value = node->m_value;
            val = value;
            setobj(key, node->m_key);
            node = getNextNode(node);
        }
        if ((val.t & 0xf) != TNIL)
            break;
    }

    if ((val.t & 0xf) != TNIL)
    {
        // Q14: the tag is set in each branch (the game reads m_arraySize before storing it).
        if (index < m_arraySize)
        {
            it.t = TLIGHTUSERDATA;
            it.v.native = index;
        }
        else
        {
            it.t = TLIGHTUSERDATA;
            it.v.native = (reinterpret_cast<unsigned __int64>(node) >> 1) | 0x8000000000000000ull;
        }
    }
    else
    {
        it.t = TNIL;
    }
}
}
}
}   // namespace f4m_141a1c000

// @f4 0x141a1cfb0
// hkbInternal::hks::HashTable::computeNewArraySize   table.cpp:1490
namespace f4m_141a1cfc0 {
uint32_t hks_HashTable_computeNewArraySize(uint32_t unused, const uint32_t* weights, uint32_t* count)
{
    uint32_t total = *count;
    uint32_t sum = 0;
    uint32_t bestSum = 0;
    uint32_t bestIndex = 0;
    uint32_t index = 0;
    uint32_t threshold = 1;

    if (total != 0)
    {
        do
        {
            uint32_t weight = weights[index];
            if (weight != 0)
            {
                sum += weight;
                if (sum > (threshold >> 1))
                {
                    bestIndex = threshold;
                    bestSum = sum;
                }
            }
            if (sum == total)
                break;
            threshold *= 2;
            ++index;
        } while ((threshold >> 1) < total);
    }

    *count = bestIndex;
    return bestSum;
}
}   // namespace f4m_141a1cfc0

// @f4 0x141a1e220
// hkbInternal::hks::specialize_instruction_sequence   bytecodeoptimizer.cpp:80
namespace f4m_141a1e230 {
namespace hkbInternal
{
union HksValue {
    void* ptr;
    float number;
};
struct HksObject
{
    unsigned t;
    HksValue v;
};
namespace hks
{
enum AllocTypes
{
    instructionProperties = 34
};
class MemoryManager
{
  public:
    void release(void*, size_t, AllocTypes);
};
struct HksGlobal
{
    MemoryManager m_memory;
};

struct GenericChunkHeader
{
    size_t m_flags;
};
struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader* m_next;
};
}
struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
};
namespace hks
{
enum Opcode
{
    HKS_OPCODE_GETFIELD = 0,
    HKS_OPCODE_CALL_I = 2,
    HKS_OPCODE_GETTABLE_S = 10,
    HKS_OPCODE_GETTABLE = 12,
    HKS_OPCODE_SETFIELD = 15,
    HKS_OPCODE_SETTABLE_S = 16,
    HKS_OPCODE_SETTABLE = 20,
    HKS_OPCODE_SETTABLE_BK = 21,
    HKS_OPCODE_TAILCALL_I = 22,
    HKS_OPCODE_CALL = 30,
    HKS_OPCODE_TAILCALL = 37,
    HKS_OPCODE_DATA = 76,
    HKS_OPCODE_MAX = 92
};
struct OpcodeInfo
{
    int opcode;
    int operandModes[5];
    const char* name;
    int writesResult;
    int inputMode;
    int specializedOpcode;
};
extern OpcodeInfo hkbInternal_hks_s_opcodeDesc[];
extern unsigned SET_INSN_OPCODE(unsigned op, unsigned newOpcode);
extern void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

// @f4-second-body 0x141a32290
static void hkbInternal_hks_identifyLeaders(int numInstructions, const unsigned* instructions, unsigned* iProperties)
{
    for (int i = 0; i < numInstructions; ++i)
        iProperties[i] = 0;
    for (int i = 0; i < numInstructions; ++i)
    {
        switch (static_cast<unsigned char>(instructions[i] >> 25) & 127)
        {
        case 13:
            if ((instructions[i] >> 8) & 255)
            {
                iProperties[i + 1] = 1;
                iProperties[i + 2] = 1;
            }
            break;
        case 1: case 4: case 5: case 14:
        case 56: case 57: case 58: case 59: case 61:
            iProperties[i + 1] = 1;
            iProperties[i + 2] = 1;
            break;
        case 28: case 62: case 63:
        {
            iProperties[i + 1] = 1;
            int jump = (instructions[i] >> 8) & 0x1ffff;
            int target = int(ptrdiff_t(i) + jump + 1 - 65535);
            iProperties[target] = 1;
            break;
        }
        }
    }
}

inline unsigned char opcode(unsigned word)
{
    return static_cast<unsigned char>((word >> 25) & 127);
}
inline unsigned char operandA(unsigned word)
{
    return static_cast<unsigned char>(word);
}
inline int operandB(unsigned word)
{
    return (word >> 17) & 511;
}
inline int operandC(unsigned word)
{
    return (word >> 8) & 511;
}
inline bool stringConstant(const HksObject* consts, int operand)
{
    return operand >= 256 && (consts[operand & 255].t & 15) == 4;
}

// src: PC_PDB_2019 0x141a1e230
void specialize_instruction_sequence(lua_State* s, HksObject* consts, unsigned* instructions,
                                     int numInstructions)
{
    for (unsigned i = 0; int(i) < numInstructions; ++i)
    {
        unsigned& instruction = instructions[i];
        unsigned word = instruction;
        if (opcode(word) == HKS_OPCODE_GETTABLE)
        {
            unsigned c = operandC(word);
            if (stringConstant(consts, c))
                instruction = word = (static_cast<unsigned short>(instruction) & 255u) |
                                     (unsigned(size_t(c) << 8) & 0xff00u) | (word & 0x1fe0000u) |
                                     (unsigned(HKS_OPCODE_GETFIELD) << 25);
            else
                instruction = word = SET_INSN_OPCODE(word, HKS_OPCODE_GETTABLE_S);
        }
        if (opcode(word) == HKS_OPCODE_SETTABLE || opcode(word) == HKS_OPCODE_SETTABLE_BK)
        {
            unsigned b = operandB(word);
            if (stringConstant(consts, b))
                instruction = word = (static_cast<unsigned short>(instruction) & 255u) |
                                     (unsigned(size_t(b) << 17) & 0x1fe0000u) | (word & 0x1ff00u) |
                                     (unsigned(HKS_OPCODE_SETFIELD) << 25);
            else
                instruction = word = SET_INSN_OPCODE(word, HKS_OPCODE_SETTABLE_S);
        }
        if (opcode(word) == HKS_OPCODE_CALL)
            instruction = word = SET_INSN_OPCODE(word, HKS_OPCODE_CALL_I);
        if (opcode(word) == HKS_OPCODE_TAILCALL)
            instruction = word = SET_INSN_OPCODE(word, HKS_OPCODE_TAILCALL_I);
    }

    const size_t bytes = sizeof(unsigned) * numInstructions;
    unsigned* properties = static_cast<unsigned*>(getMemoryNoHeader(s, bytes, instructionProperties));
    hkbInternal_hks_identifyLeaders(numInstructions, instructions, properties);

    for (unsigned i = 0; int(i) < numInstructions; ++i)
    {
        if (int(i) <= 0 || properties[i])
            continue;
        int previous = i - 1;
        while (opcode(instructions[previous]) == HKS_OPCODE_DATA && previous > 0)
            --previous;
        const unsigned& producer = instructions[previous];
        if (!hkbInternal_hks_s_opcodeDesc[opcode(producer)].writesResult)
            continue;
        unsigned& word = instructions[i];
        unsigned consumerOpcode = static_cast<signed char>(word >> 25) & 127;
        ptrdiff_t specialized = hkbInternal_hks_s_opcodeDesc[consumerOpcode].specializedOpcode;
        if (int(specialized) == HKS_OPCODE_MAX)
            continue;
        const OpcodeInfo& info = hkbInternal_hks_s_opcodeDesc[specialized];
        if ((info.inputMode == 1 && ((operandA(producer) ^ operandA(word)) == 0)) ||
            (info.inputMode == 2 && (((operandB(word) ^ static_cast<unsigned short>(producer)) & 255) == 0)))
            word = SET_INSN_OPCODE(word, info.opcode);
    }
    s->m_global->m_memory.release(properties, bytes, instructionProperties);
}
}
}
}   // namespace f4m_141a1e230

// @f4 0x141a1ee30
// hkbInternal::hks::CompilerLexer::getToken   compilerlexer.cpp:850
namespace f4m_141a1ee40 {
extern "C" __declspec(dllimport) int isspace(int c);
extern "C" __declspec(dllimport) int isalpha(int c);
extern "C" __declspec(dllimport) int isdigit(int c);
extern "C" __declspec(dllimport) int isalnum(int c);

extern char DAT_142df7e40;

struct CharBuffer_141a1ee40
{
    uint8_t unk00[0x20];

    void hks_HksCharacterBuffer_reset();
    void hks_HksCharacterBuffer_push(char c);
    const void* hks_HksCharacterBuffer_getBuffer();
    const void* hks_HksCharacterBuffer_getDataLen();
};

struct Reader_141a1ee40
{
    uint8_t unk00[0x40];

    int hks_CompilerReader_hasMore() const;
    char hks_CompilerReader_getNext();
    char hks_CompilerReader_peekNext() const;
    void hks_CompilerReader_skipNext();
};

struct Token_141a1ee40;

struct Reporter_141a1ee40
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(const char* message, int* code) = 0;
};

struct Token_141a1ee40
{
    int code;
    Token_141a1ee40() {}
};

struct Lexer_141a1ee40
{
    void* unk00;
    CharBuffer_141a1ee40 buffer;
    Reader_141a1ee40 reader;
    uint8_t unk68[0x20];
    Reporter_141a1ee40* unk88;
    uint8_t unk90[4];
    int32_t unk94;

    void hks_CompilerLexer_signalError(const char* message);
    void hks_CompilerLexer_skipNewline(char c);
    int hks_CompilerLexer_skipStringSeparator(char delimiter);
    void hks_CompilerLexer_readLongString(int level, int capture);
    void hks_CompilerLexer_readString(char c);
    void hks_CompilerLexer_readNumeral(Token_141a1ee40* token, char c);
    void hks_CompilerLexer_readTwoCharToken(Token_141a1ee40* token, char first, char second, int code);
    void hks_CompilerLexer_advanceAndSave();
    Token_141a1ee40 hks_CompilerLexer_getToken();
};

bool hkbInternal_hks_HighBitIsSet(char ch);
int hks_CompilerLexer_isNewline(char c);
int hks_TrivialHash_getToken(const void* a, const void* b);
void hks_CompilerToken_ctor(Token_141a1ee40* token, void* context, int code, CharBuffer_141a1ee40* buffer);

// src: PC_PDB_2019 0x141a1ee40
Token_141a1ee40 Lexer_141a1ee40::hks_CompilerLexer_getToken()
{
    Token_141a1ee40 result;
    Token_141a1ee40* token = &result;
    int errToken[4];
    char c;
    this->buffer.hks_HksCharacterBuffer_reset();
    for (;;)
    {
        if (!this->reader.hks_CompilerReader_hasMore())
        {
            token->code = 0x400024;
            break;
        }
        c = this->reader.hks_CompilerReader_getNext();
        if (hkbInternal_hks_HighBitIsSet(c) && this->unk94 == 1)
            this->hks_CompilerLexer_signalError(&DAT_142df7e40);

        switch (c)
        {
        case '\n':
        case '\r':
            this->hks_CompilerLexer_skipNewline(c);
            continue;

        case '-':
            if (!this->reader.hks_CompilerReader_hasMore() || this->reader.hks_CompilerReader_peekNext() != '-')
            {
                token->code = '-';
                return result;
            }
            this->reader.hks_CompilerReader_skipNext();
            if (this->reader.hks_CompilerReader_hasMore() && this->reader.hks_CompilerReader_peekNext() == '[')
            {
                int level = this->hks_CompilerLexer_skipStringSeparator(this->reader.hks_CompilerReader_getNext());
                if (this->reader.hks_CompilerReader_hasMore())
                    this->reader.hks_CompilerReader_skipNext();
                this->buffer.hks_HksCharacterBuffer_reset();
                if (level >= 0)
                {
                    this->hks_CompilerLexer_readLongString(level, 0);
                    this->buffer.hks_HksCharacterBuffer_reset();
                    continue;
                }
            }
            while (this->reader.hks_CompilerReader_hasMore() && !hks_CompilerLexer_isNewline(this->reader.hks_CompilerReader_peekNext()))
                this->reader.hks_CompilerReader_skipNext();
            continue;

        case '[':
        {
            int level = this->hks_CompilerLexer_skipStringSeparator('[');
            if (level < 0)
            {
                if (level == -1)
                {
                    token->code = '[';
                    return result;
                }
                errToken[0] = 0x400023;
                this->unk88->unk10("invalid long string delimiter", errToken);
                continue;
            }
            this->reader.hks_CompilerReader_skipNext();
            this->buffer.hks_HksCharacterBuffer_reset();
            this->hks_CompilerLexer_readLongString(level, 1);
            hks_CompilerToken_ctor(token, this->unk00, 0x400023, &this->buffer);
            return result;
        }

        case '=':
            this->hks_CompilerLexer_readTwoCharToken(token, '=', '=', 0x40001b);
            return result;
        case '<':
            this->hks_CompilerLexer_readTwoCharToken(token, '<', '=', 0x40001d);
            return result;
        case '>':
            this->hks_CompilerLexer_readTwoCharToken(token, '>', '=', 0x40001c);
            return result;
        case '~':
            this->hks_CompilerLexer_readTwoCharToken(token, '~', '=', 0x40001e);
            return result;

        case '"':
        case '\'':
            this->hks_CompilerLexer_readString(c);
            hks_CompilerToken_ctor(token, this->unk00, 0x400023, &this->buffer);
            return result;

        case '.':
            if (this->reader.hks_CompilerReader_hasMore() && this->reader.hks_CompilerReader_peekNext() == '.')
            {
                this->reader.hks_CompilerReader_skipNext();
                if (this->reader.hks_CompilerReader_hasMore() && this->reader.hks_CompilerReader_peekNext() == '.')
                {
                    this->reader.hks_CompilerReader_skipNext();
                    token->code = 0x40001a;
                    return result;
                }
                token->code = 0x400019;
                return result;
            }
            if (!this->reader.hks_CompilerReader_hasMore() ||
                isdigit(static_cast<unsigned char>(this->reader.hks_CompilerReader_peekNext())))
            {
                this->hks_CompilerLexer_readNumeral(token, '.');
                return result;
            }
            token->code = '.';
            return result;

        default:
            if (isspace(static_cast<unsigned char>(c)))
                continue;
            if (isalpha(static_cast<unsigned char>(c)) || c == '_')
            {
                this->buffer.hks_HksCharacterBuffer_push(c);
                while (this->reader.hks_CompilerReader_hasMore())
                {
                    if (!isalnum(static_cast<unsigned char>(this->reader.hks_CompilerReader_peekNext())) &&
                        this->reader.hks_CompilerReader_peekNext() != '_')
                        break;
                    this->hks_CompilerLexer_advanceAndSave();
                }
                const void* first = this->buffer.hks_HksCharacterBuffer_getDataLen();
                const void* second = this->buffer.hks_HksCharacterBuffer_getBuffer();
                int keyword = hks_TrivialHash_getToken(second, first);
                if (keyword > 0)
                {
                    token->code = keyword;
                    return result;
                }
                hks_CompilerToken_ctor(token, this->unk00, 0x400022, &this->buffer);
                return result;
            }
            if (isdigit(static_cast<unsigned char>(c)))
            {
                this->hks_CompilerLexer_readNumeral(token, c);
                return result;
            }
            token->code = c;
            return result;
        }
    }
    return result;
}
}   // namespace f4m_141a1ee40

// @f4 0x141a1ff90
// hkbInternal::hks::Parser::parse   compilerparser.cpp:1200
namespace f4m_141a1ffa0 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x141a1ffa0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142df8010[];
uint64_t hks_CompilerLexer_getCurrentToken(uint64_t);
void hks_CompilerLexer_readToken(uint8_t*);
void hks_CompilerLexer_readFirstToken(uint8_t*);
void hks_CompilerLexer_setTextMode(uint8_t*, int32_t);
void hks_Parser_signalError(uint8_t*, uint8_t*);
void hks_Parser_parseChunk(uint8_t*);
void hks_Parser_checkExpectedToken(uint8_t*, int32_t);

struct Vol141a1ffa0_0_uint32_t
{
    uint32_t volatile f;
};

void hks_Parser_parse(uint8_t* self)
{
    uint64_t t0;
    uint64_t r1;
    hks_CompilerLexer_readFirstToken((uint8_t*)*(uint64_t*)(self + 0x18));
    t0 = *(uint64_t*)(self + 0x18);
    r1 = hks_CompilerLexer_getCurrentToken(t0);
    if ((*(uint32_t*)((uint8_t*)(uint8_t*)r1) == 0x400026)) {
        hks_CompilerLexer_setTextMode((uint8_t*)*(uint64_t*)(self + 0x18), 1);
        hks_CompilerLexer_readToken((uint8_t*)*(uint64_t*)(self + 0x18));
    } else {
        if (((((Vol141a1ffa0_0_uint32_t*)((uint8_t*)(uint8_t*)r1))->f - 0x400025) <= 5)) {
            hks_Parser_signalError(self, DAT_142df8010);
        }
    }
    ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x20)) + 0x8))(*(uint64_t*)(self + 0x20));
    hks_Parser_parseChunk(self);
    ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x20)) + 0x10))(*(uint64_t*)(self + 0x20));
    hks_Parser_checkExpectedToken(self, 0x400024);
}
}   // namespace f4m_141a1ffa0

// @f4 0x141a264f0
// hkbInternal::hks::CodeGenerator::FunctionGenerationState::FunctionGenerationState   compilersdcodegenerator.cpp:82
namespace f4m_141a26500 {
namespace hkbInternal {

struct lua_State;

struct HksObject {
    uint8_t unk00[0x10];
};

typedef uint32_t hksInstruction;

namespace hks {

struct HashTable;
struct InternString;

struct Method {
    struct LocalInfo {
        uint8_t unk00[0x10];
    };
};

template <typename T, int StackSize, int Scale>
class HksDynamicVector {
public:
    struct Node {
        uint64_t m_bufferStorage[(sizeof(T) * StackSize + sizeof(uint64_t) - 1) / sizeof(uint64_t)];
        T* m_buffer;
        Node* m_nextNode;
        Node* m_prevNode;

        __forceinline Node()
            : m_buffer(reinterpret_cast<T*>(m_bufferStorage)), m_nextNode(0), m_prevNode(0) {}
    };

    lua_State* m_state;
    Node m_stackNode;
    Node* m_firstNode;
    Node* m_currentNode;
    T* m_bufferCurrentPlace;
    T* m_bufferNextPlace;
    unsigned int m_size;
    unsigned int m_storageSize;

    __forceinline HksDynamicVector(lua_State* s)
        : m_state(s),
          m_stackNode(),
          m_firstNode(0),
          m_currentNode(0),
          m_bufferCurrentPlace(0),
          m_bufferNextPlace(0),
          m_size(0),
          m_storageSize(0) {
        m_firstNode = &m_stackNode;
        m_currentNode = &m_stackNode;
        m_bufferNextPlace = m_firstNode->m_buffer;
        m_storageSize = StackSize;
    }
};

template <typename T, int StackSize, int Scale>
class HksDynamicDestructVector : public HksDynamicVector<T, StackSize, Scale> {
public:
    __forceinline HksDynamicDestructVector(lua_State* s)
        : HksDynamicVector<T, StackSize, Scale>(s) {}
};

class CodeGenerator {
public:
    struct BlockState {
        uint8_t unk00[0x10];
    };
    struct UpvalueDescription {
        uint8_t unk00[0x10];
    };
    struct ExpDescription {
        uint8_t unk00[0x70];
    };
    struct LoopState {
        uint8_t unk00[0x18];
    };

    class FunctionGenerationState {
    public:
        struct TypeInfo {
            uint8_t unk00[0x18];
        };
        struct ExpListEntry {
            uint8_t unk00[0x158];
        };

        lua_State* m_state;
        Method* m_method;
        HashTable* m_constantsHash;
        HksDynamicVector<HksObject, 32, 2> m_constants;
        HksDynamicDestructVector<BlockState, 16, 2> m_localBlocks;
        HksDynamicVector<hksInstruction, 256, 2> m_instructions;
        HksDynamicVector<unsigned int, 256, 2> m_debugLineNumbers;
        InternString* m_name;
        int m_listJpc;
        unsigned int m_firstFreeReg;
        unsigned int m_maxStackSize;
        HksDynamicVector<Method*, 8, 2> m_childMethods;
        HksDynamicDestructVector<Method::LocalInfo, 16, 2> m_localVarsDebugInfo;
        HksDynamicVector<unsigned short, 16, 2> m_localVars;
        unsigned int m_numActiveLocals;
        HksDynamicDestructVector<UpvalueDescription, 8, 2> m_upvalues;
        unsigned char m_flags;
        unsigned int m_lineDefined;
        unsigned int m_numParams;
        unsigned int m_lastLineDefined;
        unsigned int m_forIteratorsCount;
        int m_lastJumpTarget;
        HksDynamicVector<TypeInfo, 16, 2> m_localVarsTyping;
        HksDynamicDestructVector<ExpDescription, 4, 2> m_assignLHS;
        HksDynamicDestructVector<ExpDescription, 8, 2> m_expressionStack;
        HksDynamicDestructVector<LoopState, 4, 2> m_loopStack;
        unsigned int m_localsLHSCount;
        CodeGenerator* m_owner;
        HksDynamicDestructVector<ExpListEntry, 4, 2> m_expListStack;
        HksDynamicVector<TypeInfo, 4, 2> m_assignmentLHSTypes;

        FunctionGenerationState(lua_State* s, CodeGenerator* codeGen, InternString* name);
    };
};

// src: PC_PDB_2019 0x141a26500
CodeGenerator::FunctionGenerationState::FunctionGenerationState(
    lua_State* s, CodeGenerator* codeGen, InternString* name)
    : m_state(s),
      m_method(0),
      m_constantsHash(0),
      m_constants(m_state),
      m_localBlocks(m_state),
      m_instructions(m_state),
      m_debugLineNumbers(m_state),
      m_name(name),
      m_listJpc(-1),
      m_firstFreeReg(0),
      m_maxStackSize(2),
      m_childMethods(m_state),
      m_localVarsDebugInfo(m_state),
      m_localVars(m_state),
      m_numActiveLocals(0),
      m_upvalues(m_state),
      m_flags(0),
      m_lineDefined(0),
      m_numParams(0),
      m_lastLineDefined(0),
      m_forIteratorsCount(0),
      m_lastJumpTarget(-1),
      m_localVarsTyping(m_state),
      m_assignLHS(m_state),
      m_expressionStack(m_state),
      m_loopStack(m_state),
      m_owner(codeGen),
      m_expListStack(m_state),
      m_assignmentLHSTypes(m_state) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a26500

// @f4 0x141a277f0
// hkbInternal::hks::CodeGenerator::checkStructSlotConstruct   compilersdcodegenerator_struct.cpp:630
namespace f4m_141a27800 {
namespace hkbInternal {
struct lua_State;
namespace hks { class InternString; }
struct HksObject {
    size_t type;
    hks::InternString* string;
};
struct HksCompilerSettings { int m_emitStructCode; };
namespace hks {
class CompilerStateInterface;
enum HksValueType { Unknown = -1, Nil, String = 4, Struct = 12 };
class StructSlot {
public:
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    int valueType() const {
        int type = m_type;
        if (type == Nil)
            type = Unknown;
        return type;
    }
};
class StructProto {
public:
    size_t m_slotsSize;
    int m_hasMeta, m_hasBacking, m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    const StructSlot* findSlot(InternString*) const;
};
namespace StructUtil { const StructProto* findProto(lua_State*, unsigned); }
template<class T, int N, int G> class HksDynamicVector {
public:
    T& operator[](unsigned) const;
};
class CompilerParseAcceptor { public: virtual ~CompilerParseAcceptor(); };
class BinOperatorEnum {};
class UnOperatorEnum {};
class CodeGenerator : public CompilerParseAcceptor, BinOperatorEnum, UnOperatorEnum {
    lua_State* m_state;
    CodeGenerator* m_next;
    CompilerStateInterface* m_stateInterface;
    HksCompilerSettings m_settings;
protected:
    enum StructAssignmentType { UnresolvedAssignment = 3, DynamicAssignment = 4 };
    enum ExpressionKind { NilLiteral = 1, TrueLiteral, FalseLiteral, Constant, NumberLiteral, Call = 12, VarArg };
    class ExpDescription {
    public:
        ExpressionKind m_kind;
        union { unsigned info; __int64 storage[6]; } m_data;
        char m_exitsAndChain[40];
        int m_inferredType;
    };
    class FunctionGenerationState {
    public:
        void *m_state, *m_method, *m_constantsHash;
        HksDynamicVector<HksObject,32,2> m_constants;
    };
    class StructResolutionChain {
    public:
        struct Entry { const StructProto* m_proto; const StructSlot* m_slot; int m_isAbortOnNil; };
        int m_isConsistentTypes, m_resultType;
        const StructProto* m_resultProto;
        Entry m_storage[15];
        Entry* m_data;
        Entry* m_currentPosition;
        void append(const StructProto* proto, const StructSlot* slot) {
            Entry entry = {proto, slot, 1};
            *++m_currentPosition = entry;
        }
    };
    FunctionGenerationState& getTopFun() const;
    void signalError(const char*);
    void signalError(const char*, InternString*);
    void signalError(const char*, InternString*, InternString*);
    StructAssignmentType checkSlotAssign(InternString*, const ExpDescription&, StructResolutionChain&);
    StructAssignmentType checkStructSlotConstruct(const StructProto*, const ExpDescription&, const ExpDescription&, StructResolutionChain&);
};
extern const char DAT_142df86f0[], DAT_142df8830[], DAT_142df8890[];

// src: PC_PDB_2019 0x141a27800
CodeGenerator::StructAssignmentType CodeGenerator::checkStructSlotConstruct(
    const StructProto* proto, const ExpDescription& indexExp, const ExpDescription& valExp, StructResolutionChain& chain) {
    if (!m_settings.m_emitStructCode || !proto)
        return DynamicAssignment;
    switch (indexExp.m_kind) {
    case NilLiteral:
        signalError("Table index is nil.");
        break;
    case Constant: {
        HksObject key = getTopFun().m_constants[indexExp.m_data.info];
        if ((key.type & 15) == String) {
            const StructSlot* slot = proto->findSlot(key.string);
            if (slot) {
                chain.m_isConsistentTypes = 1;
                chain.m_resultType = slot->valueType();
                if (chain.m_resultType == Struct)
                    chain.m_resultProto = StructUtil::findProto(m_state, slot->m_protoIndex);
                chain.append(proto, slot);
                return checkSlotAssign(key.string, valExp, chain);
            }
            if (proto->m_hasBacking)
                return DynamicAssignment;
            signalError(DAT_142df86f0, key.string, proto->m_name);
            break;
        } else {
            if (proto->m_hasBacking)
                return DynamicAssignment;
            signalError(DAT_142df8830, proto->m_name);
            break;
        }
    }
    case TrueLiteral:
    case FalseLiteral:
    case NumberLiteral:
        if (proto->m_hasBacking)
            return DynamicAssignment;
        signalError(DAT_142df8890, proto->m_name);
        break;
    case Call:
    case VarArg:
        if (indexExp.m_inferredType != String && indexExp.m_inferredType != Unknown) {
            if (proto->m_hasBacking)
                return DynamicAssignment;
            signalError(DAT_142df8830, proto->m_name);
            break;
        }
        return UnresolvedAssignment;
    }
    return UnresolvedAssignment;
}
}
}
}   // namespace f4m_141a27800

// @f4 0x141a28e30
// hkbInternal::hks::CodeGenerator::closeFunction   compilersdcodegenerator.cpp:2536
namespace f4m_141a28e40 {
namespace hkbInternal {
struct lua_State;
struct hksInstruction {
  unsigned code;
};
struct HksObject {
  unsigned t;
  size_t v;
};
namespace hks {
class InternString;
struct Method {
  template <class T> struct Array {
    unsigned size;
    T *data;
  };
  struct LocalInfo {
    InternString *name;
    int start_pc, end_pc;
  };
  struct DebugInfo {
    unsigned line_defined, last_line_defined;
    Array<unsigned> lineInfo;
    Array<InternString *> upvalInfo;
    InternString *source, *name;
    Array<LocalInfo> localInfo;
  };
  char gcHeader[16];
  unsigned short num_upvals, m_numRegisters;
  unsigned char num_params, m_flags;
  Array<hksInstruction> instructions;
  Array<HksObject> constants;
  Array<Method *> children;
  DebugInfo *m_debug;
};
template <class T, unsigned N> struct HksDynamicVector {
  struct Node {
    T m_bufferStorage[N];
    T *m_buffer;
    Node *m_nextNode;
    Node *m_prevNode;
  };
  lua_State *m_state;
  Node m_stackNode;
  Node *m_firstNode, *m_currentNode;
  T *m_bufferCurrentPlace, *m_bufferNextPlace;
  unsigned m_size, m_storageSize;
  __forceinline void copyOut(T *destination) const {
    const unsigned count = m_size;
    Node *node = m_firstNode;
    unsigned i = 0;
    while (count - i > N) {
      T *out = destination + i;
      const T *in = node->m_buffer;
      for (unsigned j = 0; j < N; ++j)
        out[j] = in[j];
      node = node->m_nextNode;
      i += N;
    }
    memcpy(destination + i, node->m_buffer, (count - i) * sizeof(T));
  }
};
struct UpvalueDescription {
  InternString *m_name;
  unsigned m_index;
  int m_isLocal;
};
struct FunctionGenerationState {
  lua_State *m_state;
  Method *m_method;
  void *m_constantsHash;
  HksDynamicVector<HksObject, 32> m_constants;
  char m_localBlocks[0x3a8 - 0x260];
  HksDynamicVector<hksInstruction, 256> m_instructions;
  HksDynamicVector<unsigned, 256> m_debugLineNumbers;
  InternString *m_name;
  int m_listJpc;
  unsigned m_firstFreeReg, m_maxStackSize;
  HksDynamicVector<Method *, 8> m_childMethods;
  HksDynamicVector<Method::LocalInfo, 16> m_localVarsDebugInfo;
  char m_localVars[0xe90 - 0xe20];
  HksDynamicVector<UpvalueDescription, 8> m_upvalues;
  unsigned char m_flags;
  unsigned m_lineDefined, m_numParams, m_lastLineDefined;
};
struct CompilerStateInterface;
struct StateMethods {
  void *earlierMethods[4];
  InternString *(*source)(CompilerStateInterface *);
};
struct CompilerStateInterface {
  StateMethods *methods;
};
class CodeGenerator {
public:
  char generatorHeader[16];
  lua_State *m_state;
  void *m_next;
  CompilerStateInterface *m_stateInterface;

protected:
  void closeFunction();
};
extern void hks_CodeGenerator_removeBlockVars(void *self, unsigned int topRegister);
extern void hks_CodeGenerator_appendReturn(void *self, unsigned int firstRegister, unsigned int numReturns);
extern void *hks_CodeGenerator_getTopFun(void *self);
extern void *hkbInternal_hks_getMemory(void *s, unsigned __int64 size, int allocType);
extern void *hkbInternal_hks_getMemoryNoHeader(void *s, unsigned __int64 size, int allocType);
extern void hks_HksDynamicVector_copyOut(void *self, void *destination, unsigned __int64 destinationSize);
extern void hks_HksDynamicVector_copyOut_2(void *self, unsigned int *destination, unsigned __int64 destinationSize);
extern void hks_HksDynamicVector_copyOut_3(void *self, void *destination, unsigned __int64 destinationSize);
extern void hks_HksDynamicVector_copyOut_4(void *self, void *destination, unsigned __int64 destinationSize);
// src: PC_PDB_2019 0x141a28e40
void CodeGenerator::closeFunction() {
  hks_CodeGenerator_removeBlockVars(this, 0);
  hks_CodeGenerator_appendReturn(this, 0, 0);
  FunctionGenerationState &state = *static_cast<FunctionGenerationState *>(hks_CodeGenerator_getTopFun(this));
  Method *method = state.m_method = static_cast<Method *>(hkbInternal_hks_getMemory(m_state, sizeof(Method), 5));
  memset(&method->num_upvals, 0, sizeof(Method) - offsetof(Method, num_upvals));
  size_t debugSize = sizeof(Method::DebugInfo) + sizeof(unsigned) * size_t(state.m_debugLineNumbers.m_size) +
                     sizeof(Method::LocalInfo) * size_t(state.m_localVarsDebugInfo.m_size) +
                     sizeof(InternString *) * size_t(state.m_upvalues.m_size);
  method->m_debug = static_cast<Method::DebugInfo *>(hkbInternal_hks_getMemoryNoHeader(m_state, debugSize, 37));
  memset(method->m_debug, 0, sizeof(Method::DebugInfo));
  method->instructions.size = state.m_instructions.m_size;
  method->instructions.data = static_cast<hksInstruction *>(
      hkbInternal_hks_getMemoryNoHeader(m_state, method->instructions.size * sizeof(hksInstruction), 10));
  hks_HksDynamicVector_copyOut(&state.m_instructions, method->instructions.data, method->instructions.size);
  method->m_debug->lineInfo.size = state.m_debugLineNumbers.m_size;
  if (method->m_debug->lineInfo.size > 0) {
    method->m_debug->lineInfo.data = reinterpret_cast<unsigned *>(method->m_debug + 1);
    hks_HksDynamicVector_copyOut_2(&state.m_debugLineNumbers, method->m_debug->lineInfo.data, method->m_debug->lineInfo.size);
  }
  method->constants.size = state.m_constants.m_size;
  if (method->constants.size) {
    method->constants.data =
        static_cast<HksObject *>(hkbInternal_hks_getMemoryNoHeader(m_state, method->constants.size * sizeof(HksObject), 6));
    hks_HksDynamicVector_copyOut_3(&state.m_constants, method->constants.data, method->constants.size);
  }
  unsigned children = state.m_childMethods.m_size;
  if (children) {
    method->children.data = static_cast<Method **>(hkbInternal_hks_getMemoryNoHeader(m_state, children * sizeof(Method *), 11));
    state.m_childMethods.copyOut(method->children.data);
  }
  method->children.size = children;
  method->m_debug->localInfo.size = state.m_localVarsDebugInfo.m_size;
  if (method->m_debug->localInfo.size > 0) {
    method->m_debug->localInfo.data = reinterpret_cast<Method::LocalInfo *>(
        reinterpret_cast<unsigned *>(method->m_debug + 1) + method->m_debug->lineInfo.size);
    hks_HksDynamicVector_copyOut_4(&state.m_localVarsDebugInfo, method->m_debug->localInfo.data,
                  method->m_debug->localInfo.size);
  }
  method->num_upvals = static_cast<unsigned short>(state.m_upvalues.m_size);
  method->m_debug->upvalInfo.size = state.m_upvalues.m_size;
  if (method->m_debug->upvalInfo.size > 0) {
    method->m_debug->upvalInfo.data = reinterpret_cast<InternString **>(
        reinterpret_cast<char *>(method->m_debug + 1) + method->m_debug->lineInfo.size * sizeof(unsigned) +
        method->m_debug->localInfo.size * sizeof(Method::LocalInfo));
    if (state.m_upvalues.m_bufferCurrentPlace) {
      HksDynamicVector<UpvalueDescription, 8>::Node *node = state.m_upvalues.m_firstNode;
      UpvalueDescription *it = node->m_buffer;
      for (unsigned i = 0; it;) {
        method->m_debug->upvalInfo.data[i] = it->m_name;
        if (it == node->m_buffer + 7) {
          if (node->m_nextNode) {
            node = node->m_nextNode;
            it = node->m_buffer;
            ++i;
          } else {
            it = 0;
            node = 0;
          }
        } else {
          ++it;
          ++i;
        }
        if (it == state.m_upvalues.m_bufferNextPlace)
          break;
      }
    }
  }
  method->num_params = static_cast<unsigned char>(state.m_numParams);
  method->m_flags = state.m_flags;
  method->m_debug->name = state.m_name;
  method->m_debug->line_defined = state.m_lineDefined;
  method->m_debug->last_line_defined = state.m_lastLineDefined;
  method->m_numRegisters = static_cast<unsigned short>(state.m_maxStackSize);
  method->m_debug->source = m_stateInterface->methods->source(m_stateInterface);
}
}
}
}   // namespace f4m_141a28e40

// @f4 0x141a2aad0
// hkbInternal::hks::CodeGenerator::fixExpressionForAssignment   compilersdcodegenerator.cpp:1807
namespace f4m_141a2aae0 {
namespace hkbInternal {
namespace hks {
class StructProto;
template<class T, int Capacity, int Growth> class HksDynamicVector {
public:
    struct Node {
        T m_bufferStorage[Capacity];
        T *m_buffer;
        Node *m_nextNode, *m_prevNode;
    };
    void *m_state;
    Node m_stackNode;
    Node *m_firstNode, *m_currentNode;
    T *m_bufferCurrentPlace, *m_bufferNextPlace;
    unsigned m_size, m_storageSize;
    void decrement();
};
template<class T, int Capacity, int Growth>
class HksDynamicDestructVector : public HksDynamicVector<T, Capacity, Growth> {};

class CodeGenerator {
protected:
    class ExpDescription {
    public:
        enum Kind { VoidExpression = 0, VarArg = 15 };
        Kind m_kind;
    };
    class FunctionGenerationState {
    public:
        class TypeInfo {
        public:
            int m_type;
            const StructProto *m_proto;
            int m_isStaticType;
        };
        class ExpListEntry {
        public:
            HksDynamicVector<TypeInfo, 4, 2> m_listTyping;
            int m_hasTypeConstraints;
            HksDynamicVector<TypeInfo, 4, 2> m_typeConstraints;
        };
        char m_beforeFirstFreeReg[3140];
        unsigned m_firstFreeReg;
        char m_beforeExpListStack[6080 - 3144];
        HksDynamicDestructVector<ExpListEntry, 4, 2> m_expListStack;
    };
    ExpDescription &getTopExp() const;
    FunctionGenerationState &getTopFun() const;
    int hasMultipleReturn(const ExpDescription &) const;
    void emitTypeCheck(const FunctionGenerationState::TypeInfo &, unsigned);
    void fixReturnCount(ExpDescription &, unsigned);
    unsigned growStack(unsigned);
    void fixExpressionToNextRegister(ExpDescription &);
    void emitExpressionListEntryTyping(const ExpDescription &);
    void appendCodeNIL(unsigned, unsigned);
    int fixExpressionForAssignment(unsigned numAssignments, unsigned numExpressions);
};

// src: PC_PDB_2019 0x141a2aae0
int CodeGenerator::fixExpressionForAssignment(unsigned numAssignments, unsigned numExpressions) {
    ExpDescription &exp = getTopExp();
    int extra = int(numAssignments - numExpressions);
    if (hasMultipleReturn(exp)) {
        if (++extra < 0)
            extra = 0;
        FunctionGenerationState::ExpListEntry &entry = *getTopFun().m_expListStack.m_bufferCurrentPlace;
        if (entry.m_hasTypeConstraints) {
            HksDynamicVector<FunctionGenerationState::TypeInfo, 4, 2> &constraints = entry.m_typeConstraints;
            unsigned adjustment = 1;
            if (exp.m_kind == ExpDescription::VarArg)
                adjustment = 0;
            emitTypeCheck(*constraints.m_bufferCurrentPlace, getTopFun().m_firstFreeReg - adjustment);
            constraints.decrement();
            unsigned reg = getTopFun().m_firstFreeReg - adjustment + 1;
            fixReturnCount(exp, extra);
            if (extra > 1) {
                for (unsigned i = 0; i < unsigned(extra - 1); ++i) {
                    emitTypeCheck(*constraints.m_bufferCurrentPlace, reg++);
                    constraints.decrement();
                }
                growStack(extra - 1);
            }
        } else {
            fixReturnCount(exp, extra);
            if (extra > 1)
                growStack(extra - 1);
        }
    } else {
        if (exp.m_kind != ExpDescription::VoidExpression) {
            fixExpressionToNextRegister(exp);
            emitExpressionListEntryTyping(exp);
        }
        if (extra > 0) {
            unsigned first = getTopFun().m_firstFreeReg;
            growStack(extra);
            appendCodeNIL(first, extra);
            return 1;
        }
    }
    return 0;
}
}
}
}   // namespace f4m_141a2aae0

// @f4 0x141a2d510
// hkbInternal::hks::Preprocessor::popUnmatchedStatement   preprocessor.cpp:381
namespace f4m_141a2d520 {
namespace hkbInternal {

namespace hks {

class InternString;

enum AllocTypes
{
    Alloc_Dynamic_Buffer = 0x21
};

class MemoryManager
{
public:
    void release(void* memory, size_t size, AllocTypes type);
};

class ChunkHeader
{
public:
    uint64_t m_flags;
    ChunkHeader* m_next;
};

struct HksGlobal
{
    MemoryManager m_memory;
};

} // namespace hks

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
};

namespace hks {

class CompilerStateInterface
{
public:
    virtual ~CompilerStateInterface();
};

class CompilerLexer;

class SimpleCompilerState : public CompilerStateInterface
{
public:
    lua_State* m_state;
    CompilerLexer* m_lexer;
    InternString* m_internedSourceName;
};

class CompilerToken
{
public:
    unsigned int m_id;
    InternString* m_string;
};

class CompilerParseAcceptor
{
public:
    virtual void reservedCallback000();
    virtual void reservedCallback001();
    virtual void reservedCallback002();
    virtual void reservedCallback003();
    virtual void reservedCallback004();
    virtual void reservedCallback005();
    virtual void reservedCallback006();
    virtual void reservedCallback007();
    virtual void reservedCallback008();
    virtual void reservedCallback009();
    virtual void reservedCallback010();
    virtual void reservedCallback011();
    virtual void reservedCallback012();
    virtual void reservedCallback013();
    virtual void reservedCallback014();
    virtual void reservedCallback015();
    virtual void reservedCallback016();
    virtual void reservedCallback017();
    virtual void reservedCallback018();
    virtual void reservedCallback019();
    virtual void reservedCallback020();
    virtual void reservedCallback021();
    virtual void reservedCallback022();
    virtual void reservedCallback023();
    virtual void reservedCallback024();
    virtual void reservedCallback025();
    virtual void reservedCallback026();
    virtual void reservedCallback027();
    virtual void reservedCallback028();
    virtual void reservedCallback029();
    virtual void reservedCallback030();
    virtual void reservedCallback031();
    virtual void reservedCallback032();
    virtual void reservedCallback033();
    virtual void reservedCallback034();
    virtual void reservedCallback035();
    virtual void reservedCallback036();
    virtual void reservedCallback037();
    virtual void reservedCallback038();
    virtual void reservedCallback039();
    virtual void reservedCallback040();
    virtual void reservedCallback041();
    virtual void reservedCallback042();
    virtual void reservedCallback043();
    virtual void reservedCallback044();
    virtual void reservedCallback045();
    virtual void reservedCallback046();
    virtual void reservedCallback047();
    virtual void reservedCallback048();
    virtual void reservedCallback049();
    virtual void reservedCallback050();
    virtual void reservedCallback051();
    virtual void reservedCallback052();
    virtual void reservedCallback053();
    virtual void reservedCallback054();
    virtual void reservedCallback055();
    virtual void reservedCallback056();
    virtual void reservedCallback057();
    virtual void reservedCallback058();
    virtual void reservedCallback059();
    virtual void reservedCallback060();
    virtual void reservedCallback061();
    virtual void reservedCallback062();
    virtual void reservedCallback063();
    virtual void reservedCallback064();
    virtual void reservedCallback065();
    virtual void reservedCallback066();
    virtual void reservedCallback067();
    virtual void reservedCallback068();
    virtual void reservedCallback069();
    virtual void reservedCallback070();
    virtual void reservedCallback071();
    virtual void reservedCallback072();
    virtual void reservedCallback073();
    virtual void reservedCallback074();
    virtual void reservedCallback075();
    virtual void reservedCallback076();
    virtual void reservedCallback077();
    virtual void reservedCallback078();
    virtual void reservedCallback079();
    virtual void reservedCallback080();
    virtual void reservedCallback081();
    virtual void reservedCallback082();
    virtual void reservedCallback083();
    virtual void reservedCallback084();
    virtual void reservedCallback085();
    virtual void reservedCallback086();
    virtual void reservedCallback087();
    virtual void reservedCallback088();
    virtual void reservedCallback089();
    virtual void reservedCallback090();
    virtual void reservedCallback091();
    virtual void reservedCallback092();
    virtual void reservedCallback093();
    virtual void reservedCallback094();
    virtual void reservedCallback095();
    virtual void reservedCallback096();
    virtual void reservedCallback097();
    virtual void reservedCallback098();
    virtual void reservedCallback099();
    virtual void reservedCallback100();
    virtual void reservedCallback101();
    virtual void reservedCallback102();
    virtual void reservedCallback103();
    virtual void reservedCallback104();
    virtual void reservedCallback105();
    virtual void reservedCallback106();
    virtual void reservedCallback107();
    virtual void reservedCallback108();
    virtual void reservedCallback109();
    virtual void reservedCallback110();
    virtual void reservedCallback111();
    virtual void reservedCallback112();
    virtual void reservedCallback113();
    virtual void reservedCallback114();
    virtual void reservedCallback115();
    virtual void reservedCallback116();
    virtual void reservedCallback117();
    virtual void reservedCallback118();
    virtual void reservedCallback119();
    virtual void reservedCallback120();
    virtual void reservedCallback121();
    virtual void reservedCallback122();
    virtual void reservedCallback123();
    virtual void reservedCallback124();
    virtual void reservedCallback125();
    virtual void reservedCallback126();
    virtual void reservedCallback127();
    virtual void reservedCallback128();
    virtual void reservedCallback129();
    virtual void reservedCallback130();
    virtual void reservedCallback131();
    virtual void reservedCallback132();
    virtual void reservedCallback133();
    virtual void reservedCallback134();
    virtual void reservedCallback135();
    virtual void reservedCallback136();
    virtual void reservedCallback137();
    virtual void reservedCallback138();
    virtual void reservedCallback139();
    virtual void reservedCallback140();
    virtual void reservedCallback141();
    virtual void reservedCallback142();
    virtual void reservedCallback143();
    virtual void reservedCallback144();
    virtual void reservedCallback145();
    virtual void reservedCallback146();
    virtual CompilerStateInterface* setStateInterface(CompilerStateInterface* stateInterface);
};

template <class T, int N, int M>
class HksDynamicVector
{
public:
    struct Node
    {
        uint64_t m_bufferStorage[N * sizeof(T) / sizeof(uint64_t)];
        T* m_buffer;
        Node* m_nextNode;
        Node* m_prevNode;
    };

    class iterator
    {
    public:
        iterator(const HksDynamicVector* vector, Node* node, T* element)
            : m_vector(vector), m_node(node), m_element(element)
        {
        }

        T* get() const { return m_element; }

        T* next()
        {
            if (m_element == m_node->m_buffer + (N - 1))
            {
                m_node = m_node->m_nextNode;
                if (m_node)
                {
                    m_element = m_node->m_buffer;
                }
                else
                {
                    invalidate();
                }
            }
            else
            {
                ++m_element;
            }
            if (m_element == m_vector->m_bufferNextPlace)
                invalidate();
            return m_element;
        }

    private:
        void invalidate()
        {
            m_element = nullptr;
            m_node = nullptr;
        }

        const HksDynamicVector* m_vector;
        Node* m_node;
        T* m_element;
    };

    ~HksDynamicVector()
    {
        Node* node = m_firstNode->m_nextNode;
        while (node)
        {
            Node* nextNode = node->m_nextNode;
            m_state->m_global->m_memory.release(node, sizeof(Node), Alloc_Dynamic_Buffer);
            node = nextNode;
        }
    }

    iterator getStartIterator()
    {
        if (!m_bufferCurrentPlace)
            return iterator(this, nullptr, nullptr);
        return iterator(this, m_firstNode, m_firstNode->m_buffer);
    }

    unsigned int size() const { return m_size; }
    T& top() const { return *m_bufferCurrentPlace; }

    T& operator[](unsigned int index) const
    {
        // Q14: Compute both indices before testing the current node, with the size quotient on the left.
        const unsigned int nodeIndex = index / N;
        const unsigned int itemIndex = index % N;
        if (m_size / N == nodeIndex)
            return m_currentNode->m_buffer[itemIndex];

        Node* node = m_firstNode;
        for (unsigned int i = 0; i < nodeIndex; ++i)
            node = node->m_nextNode;
        return node->m_buffer[itemIndex];
    }

    unsigned int push(const T& value)
    {
        const unsigned int index = m_size;
        *m_bufferNextPlace = value;
        increment();
        return index;
    }

    T& increment();
    void decrement();

    void destructDecrement()
    {
        top().~T();
        decrement();
    }

    lua_State* const m_state;
    Node m_stackNode;
    Node* m_firstNode;
    Node* m_currentNode;
    T* m_bufferCurrentPlace;
    T* m_bufferNextPlace;
    unsigned int m_size;
    unsigned int m_storageSize;
};

template <class T, int N, int M>
class HksDynamicDestructVector : public HksDynamicVector<T, N, M>
{
public:
    ~HksDynamicDestructVector();
};

class Preprocessor : public CompilerParseAcceptor
{
public:
    enum ActionType
    {
        E_onStatementEnd = 0x80
    };

    struct Action
    {
        union Args
        {
            struct
            {
                int arg1;
            } ArgBool;
            struct
            {
                InternString* arg1;
            } ArgString;
            struct
            {
                InternString* arg1;
                InternString* arg2;
            } ArgStringString;
            uint64_t m_storage[2];
        };

        ActionType m_type;
        unsigned int m_currentLine;
        unsigned int m_lastLine;
        CompilerToken m_token;
        Args m_args;

        void dispatchAction(CompilerParseAcceptor* acceptor);
    };

    struct StrippableAssertMatcher
    {
        enum State
        {
            E_idle = 0
        };

        State m_state;
    };

    struct Statement
    {
        HksDynamicVector<Action, 32, 2> m_buffer;
        size_t m_skippedStatements;
        StrippableAssertMatcher m_assertMatcher;
    };

    class PreprocessorStateProxy : public SimpleCompilerState
    {
    public:
        Preprocessor* m_owner;
    };

protected:
    void popUnmatchedStatement();

    lua_State* m_state;
    CompilerStateInterface* m_stateInterface;
    CompilerParseAcceptor* m_nextAcceptor;
    PreprocessorStateProxy m_stateProxy;
    InternString** m_stripNames;
    uint64_t m_stripNamesSize;
    Action* m_currentlyDispatchingAction;
    HksDynamicDestructVector<Statement, 4, 1> m_statements;
};

static_assert(sizeof(Preprocessor) == 6664, "Preprocessor size must match the PC layout");

// src: PC_PDB_2019 0x141a2d520
void Preprocessor::popUnmatchedStatement()
{
    Statement& top = m_statements.top();
    if (m_statements.size() > 1)
    {
        Statement& parent = m_statements[m_statements.size() - 2];
        auto actions = top.m_buffer.getStartIterator();
        for (Action* action = actions.get(); action; action = actions.next())
        {
            parent.m_buffer.push(*action);
        }
        if (parent.m_buffer.top().m_type != E_onStatementEnd)
        {
            ++parent.m_skippedStatements;
        }
    }
    else
    {
        m_nextAcceptor->setStateInterface(&m_stateProxy);
        auto actions = top.m_buffer.getStartIterator();
        for (Action* action = actions.get(); action; action = actions.next())
        {
            m_currentlyDispatchingAction = action;
            action->dispatchAction(m_nextAcceptor);
        }
        m_nextAcceptor->setStateInterface(m_stateInterface);
    }
    m_statements.destructDecrement();
}

} // namespace hks

} // namespace hkbInternal
}   // namespace f4m_141a2d520

// @f4 0x141a2d760
// hkbInternal::hks::Preprocessor::onIncomingAction   preprocessor.cpp:420
namespace f4m_141a2d770 {
// src: PC_PDB_2019 0x141a2d770

namespace hkbInternal {
namespace hks {

struct InternString;
struct Statement;

extern "C" Statement* hks_HksDynamicVector_increment_9(void* vector);
extern "C" void hks_HksDynamicVector_decrement_6(void* vector);
extern "C" void* hks_HksDynamicVector_increment_10(void* vector);
extern "C" void hks_HksDynamicVector_push(void* vector, const void* action);
extern "C" void hks_HksDynamicVector_dtor(void* vector);
extern "C" unsigned int Preprocessor_StrippableAssertMatcher_match(void* matcher, Statement* stmt, InternString** names, unsigned __int64 count);
extern "C" void hks_Preprocessor_popUnmatchedStatement(void* preprocessor);

class Preprocessor {
protected:
    struct Action {
        unsigned int m_type;
        unsigned int m_currentLine;
        unsigned int m_lastLine;
        unsigned int m_reserved0c;
        unsigned __int64 m_token[2];
        unsigned __int64 m_args[2];
    };

    int onIncomingAction(Action e);

    char m_base[8];
    void* m_state;
    char m_pad010[0x38];
    InternString** m_stripNames;
    unsigned __int64 m_stripNamesSize;
    char m_pad058[8];
    char m_statements[0x1990];
    Statement* m_currentStatement;
    char m_pad19f8[8];
    unsigned int m_statementCount;
    unsigned int m_pad1a04;
};

struct BlockHeader {
    char m_storage[0x600];
    void* m_link;
    void* m_f608;
    void* m_f610;
};

struct VectorView {
    char m_pad[0x638];
    void* m_writePtr;
};

struct Statement {
    void* m_state;
    char m_storage[0x600 - 8];
    void* m_link600;
    void* m_nextBlock;
    void* m_field610;
    void* m_field618;
    void* m_field620;
    void* m_block;
    void* m_lastSlot;
    void* m_writePtr;
    union {
        unsigned __int64 m_countCap;
        struct {
            unsigned int m_count;
            unsigned int m_capacity;
        };
    };
    unsigned __int64 m_size648;
    unsigned int m_matchState;
};

int Preprocessor::onIncomingAction(Action e)
{
    unsigned int type = e.m_type;

    if (type == 0x7f) {
        Statement* stmt = hks_HksDynamicVector_increment_9(&m_statements);
        if (stmt) {
            BlockHeader* p = (BlockHeader*)((char*)stmt + 8);
            *(void**)((char*)p - 8) = m_state;
            p->m_link = p;
            void* zero = nullptr;
            p->m_f608 = zero;
            p->m_f610 = zero;
            ((VectorView*)stmt)->m_writePtr = zero;
            stmt->m_countCap = 0;
            stmt->m_lastSlot = nullptr;
            stmt->m_field620 = p;
            stmt->m_block = p;
            void* q = p->m_link;
            stmt->m_capacity = 0x20;
            stmt->m_writePtr = q;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            stmt->m_size648 = 0;
            stmt->m_matchState = 0;
        }
        Action* slot = (Action*)stmt->m_writePtr;
        *slot = e;
        hks_HksDynamicVector_increment_10(stmt);
        return 0;
    }

    if (type == 0x80) {
        if (m_statementCount <= 0)
            return 1;
        Statement* stmt = m_currentStatement;
        unsigned __int64 n = stmt->m_size648;
        if (n != 0) {
            stmt->m_size648 = n - 1;
            hks_HksDynamicVector_push(stmt, &e);
            return 0;
        }
        hks_HksDynamicVector_push(stmt, &e);
        unsigned int status = Preprocessor_StrippableAssertMatcher_match((char*)stmt + 0x650, stmt, m_stripNames, m_stripNamesSize);
        if (status <= 1) {
            hks_Preprocessor_popUnmatchedStatement(this);
        } else if (status == 2) {
            hks_HksDynamicVector_dtor(m_currentStatement);
            hks_HksDynamicVector_decrement_6(&m_statements);
        }
        return 0;
    }

    if (m_statementCount == 0)
        return 1;
    Statement* stmt = m_currentStatement;
    if (stmt->m_size648 > 0) {
        hks_HksDynamicVector_push(stmt, &e);
        return 0;
    }
    hks_HksDynamicVector_push(stmt, &e);
    unsigned int status = Preprocessor_StrippableAssertMatcher_match((char*)stmt + 0x650, stmt, m_stripNames, m_stripNamesSize);
    if ((unsigned int)(status - 1) > 1) {
        if (status == 0)
            hks_Preprocessor_popUnmatchedStatement(this);
    }
    return 0;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a2d770

// @f4 0x141a2de00
// hkbInternal::hks::vm_resume   vm-core.cpp:1558
namespace f4m_141a2de10 {
extern const char DAT_142df7bd8[];

namespace hkbInternal {

struct lua_State;
struct hksInstruction;

struct HksObject {
    uint32_t t;
    void* ptr;
};

const char* hksi_lua_typename(lua_State* s, int t);
int hksi_luaL_error(lua_State* s, const char* fmt, ...);

namespace hks {

struct HksGlobal {
    uint8_t pad00[0x1c0];
    int32_t m_vmMode;
};

#pragma pack(push, 1)
struct HksClosure {
    uint8_t pad00[0x29];
    const hksInstruction* m_code;
    uint16_t m_maxStack;
};


#pragma pack(pop)

struct cclosure {
    uint8_t pad00[0x10];
    int (*m_function)(lua_State*);
};

void vm_resume(lua_State* s, void* nargs, int, const hksInstruction*);

struct CallStack {
    struct ActivationRecord {
        HksObject* m_base;
        const hksInstruction* m_returnAddress;
        int16_t m_tailCallDepth;
        int16_t m_numVarargs;
        int32_t m_numExpectedReturns;
    };

    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    uint8_t pad18[0x18];

    void growApiStack(lua_State* s, int size);
    HksObject* functionReturn(lua_State* s, int nresults, HksObject* first, bool luaCaller, HksClosure*& cl,
                              const hksInstruction*& pc);
    int getLevel() const { return (int)(m_current - m_records); }
    template <int N> HksObject* cFunctionReturn(lua_State* s, int nresults);
    template <int N> HksObject* functionCall(lua_State* s, int nresults, HksObject* func, HksObject* top,
                                             const hksInstruction* pc);

private:
    void grow(lua_State* s);
    ActivationRecord& pushRecord(lua_State* s)
    {
        ActivationRecord* record = m_current + 1;
        if (record == m_lastrecord) {
            grow(s);
            record = m_current + 1;
        }
        m_current = record;
        return *record;
    }
    friend void vm_resume(lua_State* s, void* nargs, int, const hksInstruction*);
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

HksObject* non_function_call(lua_State* s, HksObject* func, HksObject* top);

}  // namespace hks

struct lua_State {
    uint8_t pad00[0x10];
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    uint8_t pad68[0x30];
    int m_numberOfCCalls;
    uint8_t pad9c[0x24];
    int m_status;
};

}  // namespace hkbInternal

namespace hkbInternal {
namespace hks {

inline HksObject* CallStack::functionReturn(lua_State* s, int nresults, HksObject* first, bool luaCaller,
                                            HksClosure*& cl, const hksInstruction*& pc)
{
    ActivationRecord* record = m_current;
    unsigned int available = (unsigned int)(s->m_apistack.top - first);
    unsigned int n = nresults;
    if (available < n)
        n = available;
    unsigned int wanted = record->m_numExpectedReturns;
    unsigned int count = wanted;
    if (n < wanted)
        count = n;
    HksObject* dest = s->m_apistack.base - (record->m_numVarargs + 1);
    for (unsigned int i = 0; i < count; ++i)
        dest[i] = first[i];
    HksObject* base = record->m_base;
    HksClosure* closure = luaCaller ? (HksClosure*)base[-1].ptr : 0;
    HksObject* top;
    if (wanted != (unsigned int)-1) {
        if (luaCaller)
            top = base + closure->m_maxStack + record->m_numVarargs;
        else
            top = dest + wanted;
        for (HksObject* o = dest + count; o < top; ++o)
            o->t = 0;
    } else {
        top = dest + count;
    }
    cl = closure;
    pc = record->m_returnAddress;
    s->m_apistack.base = base;
    s->m_apistack.top = top;
    m_current = record - 1;
    return base;
}

}  // namespace hks
}  // namespace hkbInternal

int hkbInternal_hks_execute(hkbInternal::lua_State* s, const hkbInternal::hksInstruction* pc, int level);
int hkbInternal_hks_execute_2(hkbInternal::lua_State* s, const hkbInternal::hksInstruction* pc, int level);
int hkbInternal_hks_execute_3(hkbInternal::lua_State* s, const hkbInternal::hksInstruction* pc, int level);

namespace hkbInternal {
namespace hks {

static const int HKS_YIELD = -234325;

// src: PC_PDB_2019 0x141a2de10
void vm_resume(lua_State* s, void* nargs, int, const hksInstruction*)
{
    int status = s->m_status;
    s->m_status = 2;
    const hksInstruction* pc;
    CallStack* callStack;
    if (status == 1) {
        HksObject* top = s->m_apistack.top;
        HksObject* func = top - ((size_t)nargs + 1);
        ptrdiff_t funcIndex = func - s->m_apistack.bottom;
        int type = func->t & 0xf;
        switch (type) {
        case 9:
            goto luaCall;
        case 10:
            goto cCall;
        }
        s->m_apistack.top = non_function_call(s, func, top);
        func = s->m_apistack.bottom + funcIndex;
        type = func->t & 0xf;
        if (type == 9)
            goto luaCall;
        if (type != 10) {
            hksi_luaL_error(s, "Attempt to call a %s value", hksi_lua_typename(s, type));
            return;
        }
    cCall:
        {
            HksObject* cTop = s->m_apistack.top;
            cclosure* closure = (cclosure*)func->ptr;
            CallStack::ActivationRecord& record = s->m_callStack.pushRecord(s);
            record.m_base = s->m_apistack.base;
            record.m_tailCallDepth = 0;
            record.m_numVarargs = 0;
            record.m_numExpectedReturns = -1;
            record.m_returnAddress = 0;
            s->m_apistack.top = cTop;
            s->m_apistack.base = func + 1;
            if ((int)(s->m_apistack.alloc_top - cTop) < 20)
                s->m_callStack.growApiStack(s, 20);
            int (*function)(lua_State*) = closure->m_function;
            if (++s->m_numberOfCCalls > 0x80)
                hksi_luaL_error(s, DAT_142df7bd8, 0x80);
            int nresults = function(s);
            --s->m_numberOfCCalls;
            if (nresults == HKS_YIELD) {
                s->m_status = 3;
                return;
            }
            s->m_callStack.cFunctionReturn<0>(s, nresults);
            s->m_status = 1;
            return;
        }
    luaCall:
        callStack = &s->m_callStack;
        pc = ((HksClosure*)func->ptr)->m_code;
        callStack->functionCall<1>(s, -1, func, s->m_apistack.top, 0);
    } else {
        callStack = &s->m_callStack;
        HksClosure* cl;
        callStack->functionReturn(s, (int)(s->m_apistack.top - s->m_apistack.base), s->m_apistack.base, true, cl, pc);
    }

    int level = callStack->getLevel();
    int nresults = 0;
    int vmMode = s->m_global->m_vmMode;
    if (vmMode == 0)
        nresults = hkbInternal_hks_execute(s, pc, level);
    else if (vmMode == 1)
        nresults = hkbInternal_hks_execute_2(s, pc, level);
    else if (vmMode == 2)
        nresults = hkbInternal_hks_execute_3(s, pc, level);
    if (nresults == HKS_YIELD) {
        s->m_status = 3;
        return;
    }

    // Q14: CallStack::functionReturn(s, nresults, top - nresults, false, ...) written out: the game inlines it here
    {
        HksObject* top = s->m_apistack.top;
        CallStack::ActivationRecord* record = callStack->m_current;
        HksObject* first = top - nresults;
        unsigned int wanted = record->m_numExpectedReturns;
        unsigned int n = nresults;
        if ((unsigned int)(top - first) < n)
            n = (unsigned int)(top - first);
        unsigned int count = wanted;
        if (n < wanted)
            count = n;
        HksObject* dest = s->m_apistack.base - (record->m_numVarargs + 1);
        for (unsigned int i = 0; i < count; ++i)
            dest[i] = first[i];
        HksObject* base = record->m_base;
        HksObject* newTop;
        if (wanted != (unsigned int)-1) {
            newTop = dest + wanted;
            for (HksObject* o = dest + count; o < newTop; ++o)
                o->t = 0;
        } else {
            newTop = dest + count;
        }
        s->m_apistack.base = base;
        s->m_apistack.top = newTop;
        callStack->m_current = record - 1;
    }
    s->m_status = 1;
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a2de10

// @f4 0x141a2e690
// hkbInternal::hks::CompilerFuncInner   compilerinterface.cpp:42
namespace f4m_141a2e6a0 {
// src: reasoned
class CompilerStateInterface {
public:
  virtual void VSlot0();
  virtual void VSlot1();
  virtual void VSlot2();
  virtual void VSlot3();
  virtual void VSlot4();
  virtual void VSlot5();
  virtual void VSlot6();
  virtual void VSlot7();
  virtual void VSlot8();
  virtual void VSlot9();
  virtual void VSlot10();
  virtual void VSlot11();
  virtual void VSlot12();
  virtual void VSlot13();
  virtual void VSlot14();
  virtual void VSlot15();
  virtual void VSlot16();
  virtual void VSlot17();
  virtual void VSlot18();
  virtual void VSlot19();
  virtual void VSlot20();
  virtual void VSlot21();
  virtual void VSlot22();
  virtual void VSlot23();
  virtual void VSlot24();
  virtual void VSlot25();
  virtual void VSlot26();
  virtual void VSlot27();
  virtual void VSlot28();
  virtual void VSlot29();
  virtual void VSlot30();
  virtual void VSlot31();
  virtual void VSlot32();
  virtual void VSlot33();
  virtual void VSlot34();
  virtual void VSlot35();
  virtual void VSlot36();
  virtual void VSlot37();
  virtual void VSlot38();
  virtual void VSlot39();
  virtual void VSlot40();
  virtual void VSlot41();
  virtual void VSlot42();
  virtual void VSlot43();
  virtual void VSlot44();
  virtual void VSlot45();
  virtual void VSlot46();
  virtual void VSlot47();
  virtual void VSlot48();
  virtual void VSlot49();
  virtual void VSlot50();
  virtual void VSlot51();
  virtual void VSlot52();
  virtual void VSlot53();
  virtual void VSlot54();
  virtual void VSlot55();
  virtual void VSlot56();
  virtual void VSlot57();
  virtual void VSlot58();
  virtual void VSlot59();
  virtual void VSlot60();
  virtual void VSlot61();
  virtual void VSlot62();
  virtual void VSlot63();
  virtual void VSlot64();
  virtual void VSlot65();
  virtual void VSlot66();
  virtual void VSlot67();
  virtual void VSlot68();
  virtual void VSlot69();
  virtual void VSlot70();
  virtual void VSlot71();
  virtual void VSlot72();
  virtual void VSlot73();
  virtual void VSlot74();
  virtual void VSlot75();
  virtual void VSlot76();
  virtual void VSlot77();
  virtual void VSlot78();
  virtual void VSlot79();
  virtual void VSlot80();
  virtual void VSlot81();
  virtual void VSlot82();
  virtual void VSlot83();
  virtual void VSlot84();
  virtual void VSlot85();
  virtual void VSlot86();
  virtual void VSlot87();
  virtual void VSlot88();
  virtual void VSlot89();
  virtual void VSlot90();
  virtual void VSlot91();
  virtual void VSlot92();
  virtual void VSlot93();
  virtual void VSlot94();
  virtual void VSlot95();
  virtual void VSlot96();
  virtual void VSlot97();
  virtual void VSlot98();
  virtual void VSlot99();
  virtual void VSlot100();
  virtual void VSlot101();
  virtual void VSlot102();
  virtual void VSlot103();
  virtual void VSlot104();
  virtual void VSlot105();
  virtual void VSlot106();
  virtual void VSlot107();
  virtual void VSlot108();
  virtual void VSlot109();
  virtual void VSlot110();
  virtual void VSlot111();
  virtual void VSlot112();
  virtual void VSlot113();
  virtual void VSlot114();
  virtual void VSlot115();
  virtual void VSlot116();
  virtual void VSlot117();
  virtual void VSlot118();
  virtual void VSlot119();
  virtual void VSlot120();
  virtual void VSlot121();
  virtual void VSlot122();
  virtual void VSlot123();
  virtual void VSlot124();
  virtual void VSlot125();
  virtual void VSlot126();
  virtual void VSlot127();
  virtual void VSlot128();
  virtual void VSlot129();
  virtual void VSlot130();
  virtual void VSlot131();
  virtual void VSlot132();
  virtual void VSlot133();
  virtual void VSlot134();
  virtual void VSlot135();
  virtual void VSlot136();
  virtual void VSlot137();
  virtual void VSlot138();
  virtual void VSlot139();
  virtual void VSlot140();
  virtual void VSlot141();
  virtual void VSlot142();
  virtual void VSlot143();
  virtual void VSlot144();
  virtual void VSlot145();
  virtual void* GetFunction();
};
struct Parser;
struct HksObject { int type; int pad; void* value; };
struct lua_State { char pad0[0x48]; HksObject* top; char pad1[0x28]; void* m_context; };
struct CompilerFuncData { Parser* parser; CompilerStateInterface* iface; };
void hks_Parser_parse(Parser* p);
void* hkbInternal_hks_createHksClosure(lua_State* L, void* fn, void* ctx);
void hkbInternal_hks_CompilerFuncInner(lua_State* L, CompilerFuncData* d)
{
  hks_Parser_parse(d->parser);
  void* fn = d->iface->GetFunction();
  void* closure = hkbInternal_hks_createHksClosure(L, fn, L->m_context);
  HksObject obj;
  obj.value = closure;
  obj.type = 9;
  HksObject* t = L->top;
  *t = obj;
  L->top = t + 1;
}
}   // namespace f4m_141a2e6a0

// @f4 0x141a2e700
// hkbInternal::hks::BytecodeLoaderFuncInner   compilerinterface.cpp:70
namespace f4m_141a2e710 {
// Minimal stand-ins for the script VM types. Layouts and field names are from the
// Havok script runtime; // src: Havok Content Tools 2012.1.0
namespace hkbInternal {

struct lua_State;

namespace hks {

struct CallStack {
    // src: PC_PDB_2019 0x141a2e710
    char reserved[0x10];
    void growApiStack(lua_State* L, int count);
};

struct Method {
    char reserved[0x10];
    uint16_t numUpvalues;
};

struct HashTable;

struct StackValue {
    uint32_t tag;
    uint32_t padding;
    uint64_t value;
};

struct HksClosure {
    char reserved0[0x10];
    Method* method;
    char reserved1[0x20];
    void* upvalues[1];
};

struct UpvalData {
    StackValue value;
    StackValue* v;
    uint64_t reserved;
};

struct Upval {
    uint64_t flags;
    uint64_t reserved;
    UpvalData data;
};

enum AllocTypes {
    ALLOC_UPVALUE = 0x12
};

struct BytecodeReader {
    int readBytecode(const char* data);
    Method* getReadMethod();
};

void* getMemoryNoSweep(lua_State* L, size_t size, AllocTypes type);
HksClosure* createHksClosure(lua_State* L, Method* method, HashTable* env);

} // namespace hks

struct GlobalState {
    char reserved[0xb8];
    uint32_t gcState;
};

struct lua_State {
    char reserved0[0x10];
    GlobalState* global;
    hks::CallStack callStack;
    char reserved1[0x20];
    hks::StackValue* top;
    char reserved2[8];
    hks::StackValue* stackLast;
    char reserved3[0x18];
    hks::HashTable* env;
};

struct BytecodeLoaderArgs {
    hks::BytecodeReader* reader;
    const char* bytecode;
};

int hksi_lua_error(lua_State* L);

namespace hks {

// src: PC_PDB_2019 0x141a2e710
void BytecodeLoaderFuncInner(lua_State* s, BytecodeLoaderArgs* arg, int /*__formal*/, void* /*o*/)
{
    if (arg->reader->readBytecode(arg->bytecode) == 0)
        hksi_lua_error(s);

    if (s->top + 1 > s->stackLast)
        s->callStack.growApiStack(s, 1);

    hks::StackValue* slot = s->top;
    slot->tag = 0;
    s->top = slot + 1;

    hks::Method* method = arg->reader->getReadMethod();
    hks::HksClosure* closure = createHksClosure(s, method, s->env);

    hks::StackValue result;
    result.tag = 9;
    result.value = reinterpret_cast<uint64_t>(closure);
    *(hks::StackValue*)(s->top - 1) = result;

    int index = 0;
    if (index >= closure->method->numUpvalues)
        return;

    void** upvalues = closure->upvalues;
    do {
        hks::Upval* up = (hks::Upval*)getMemoryNoSweep(s, sizeof(hks::Upval), hks::ALLOC_UPVALUE);
        memset(&up->data, 0, sizeof(up->data));
        if (s->global->gcState == 1)
            up->flags |= 1;
        *upvalues = up;
        up->data.v = &up->data.value;

        method = closure->method;
        uint16_t count = method->numUpvalues;
        ++index;
        ++upvalues;
        if (index >= count)
            break;
    } while (true);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a2e710

// @f4 0x141a2e810
// hkbInternal::hks::optimize_method   compilerinterface.cpp:115
namespace f4m_141a2e820 {
extern void hkbInternal_hks_specialize_instruction_sequence(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_optimize_method(uint64_t argument1,int64_t argument2)
{
  int value1;
  int64_t value2;

  hkbInternal_hks_specialize_instruction_sequence((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x30)), (uint64_t)(*(uint64_t *)(argument2 + 0x20)), (uint64_t)(*(uint32_t *)(argument2 + 0x18)));
  value1 = 0;
  if (0 < *(int *)(argument2 + 0x38)) {
    value2 = 0;
    do {
      hkbInternal_hks_optimize_method(argument1,*(uint64_t *)(*(int64_t *)(argument2 + 0x40) + value2));
      value1 = value1 + 1;
      value2 = value2 + 8;
    } while (value1 < *(int *)(argument2 + 0x38));
  }
  return;
}
}   // namespace f4m_141a2e820

// @f4 0x141a2e890
// hkbInternal::hks::CompilerFunc   compilerinterface.cpp:216
namespace f4m_141a2e8a0 {
extern const char DAT_142df7c20[];
extern const char DAT_142df7c70[];
extern const char DAT_142df7cc0[];

namespace hkbInternal {

struct lua_State;
struct hksInstruction;
struct BytecodeLoaderArgs;
typedef const char* (*LuaReader)(lua_State*, void*, size_t*); // src: reader callback signature

enum HksError {
    HKS_ERRSYNTAX = -4 // src: reasoned from the compile error paths
};

enum HksBytecodeSharingMode { // src: modding community
    HKS_BYTECODE_SHARING_OFF,
    HKS_BYTECODE_SHARING_ON,
    HKS_BYTECODE_SHARING_SECURE
};

struct HksCompilerSettings { // src: PC_PDB_2019 0x141a02dc0
    __declspec(nothrow) size_t getStripSize() const; // Q14: compilation errors are handled by the protected callback.

    std::aligned_storage<0x18, 8>::type options;
    HksBytecodeSharingMode bytecodeSharingMode;
};

int hksi_hks_error(lua_State*, HksError); // src: PC_PDB_2019 0x141a05240
void hksi_lua_pushlstring(lua_State*, const char*, size_t); // src: PC_PDB_2019 0x141a52750

namespace hks {

enum AllocTypes {
    ALLOC_COMPILER = 0x24 // src: reasoned from the compiler object allocation
};

struct Method;
class InternString;
class CompilerToken;

class MemoryManager { // src: PC_PDB_2019 0x141a064d0
public:
    void release(void*, size_t, AllocTypes);

private:
    std::aligned_storage<0x1c0, 8>::type allocatorState;
};

struct HksGlobal { // src: modding community
    MemoryManager memory;
    HksBytecodeSharingMode bytecodeSharingMode;
};

struct HksClosure { // src: modding community
    std::aligned_storage<0x10, 8>::type closureHeader;
    Method* method;
};

struct HksObject { // src: modding community
    int type;
    union {
        HksClosure* closure;
        double number;
    } value;
};

struct ApiStack { // src: modding community
    HksObject* top;
};

} // namespace hks

struct lua_State { // src: PC_PDB_2019 0x141a03210
    std::aligned_storage<0x10, 8>::type chunkHeader;
    hks::HksGlobal* global;
    std::aligned_storage<0x30, 8>::type callStack;
    hks::ApiStack apiStack;
};

namespace hks {

class LookaheadReader { // src: PC_PDB_2019 0x141a1b260
public:
    LookaheadReader(lua_State*, LuaReader, void*);
    int hasNextByte() const;
    char peekNextByte() const;
    static const char* reader(lua_State*, void*, size_t*);

private:
    lua_State* state;
    LuaReader read;
    void* userData;
    size_t consumed;

public:
    const char* buffer;
    size_t bufferSize;
};

class BytecodeReader { // src: PC_PDB_2019 0x141a198d0
public:
    __declspec(nothrow) BytecodeReader(lua_State*, LuaReader, void*, const char*, size_t, const HksCompilerSettings*); // Q14: compilation errors are handled by the protected callback.
    __declspec(nothrow) ~BytecodeReader(); // Q14: compilation errors are handled by the protected callback.

private:
    std::aligned_storage<0x90, 8>::type readerState;
};

class CompilerReader { // src: PC_PDB_2019 0x141a1e770
public:
    __declspec(nothrow) CompilerReader(lua_State*, LuaReader, void*); // Q14: compilation errors are handled by the protected callback.

private:
    lua_State* state;
    LuaReader read;
    void* userData;
    const char* current;
    const char* end;
    size_t lookahead;
};

class CompilerLexer;
class CompilerStateInterface { // src: RTTI
public:
    __declspec(nothrow) virtual ~CompilerStateInterface() {} // Q14: the compiler state uses protected callbacks.
    virtual void signalError(const char*, const CompilerToken&) = 0;
    virtual void signalError(const char*) = 0;
    virtual unsigned getCurrentLine() = 0;
    virtual InternString* getSourceName() = 0;
    virtual unsigned getLastLine() = 0;
    virtual void pushTokenText(const CompilerToken&) = 0;
    virtual CompilerLexer* getLexer() const = 0;
    virtual void setLexer(CompilerLexer*) = 0;
};

class SimpleCompilerState : public CompilerStateInterface { // src: RTTI
public:
    __declspec(nothrow) SimpleCompilerState(lua_State* s) : state(s), lexer(0), sourceName(0) {}

    void signalError(const char*, const CompilerToken&) override;
    void signalError(const char*) override;
    unsigned getCurrentLine() override;
    InternString* getSourceName() override;
    unsigned getLastLine() override;
    void pushTokenText(const CompilerToken&) override;
    CompilerLexer* getLexer() const override;
    void setLexer(CompilerLexer*) override;

private:
    lua_State* state;
    CompilerLexer* lexer;
    InternString* sourceName;
};

class HksCharacterBuffer { // src: PC_PDB_2019 0x141a1e600
public:
    __declspec(nothrow) ~HksCharacterBuffer(); // Q14: the compiler state uses protected callbacks.

private:
    lua_State* state;
    char* buffer;
    size_t length;
    size_t capacity;
};

class CompilerLexer { // src: PC_PDB_2019 0x141a1ebc0
public:
    __declspec(nothrow) CompilerLexer(lua_State*, CompilerReader, const char*, CompilerStateInterface*); // Q14: compilation errors are handled by the protected callback.

private:
    lua_State* state;
    HksCharacterBuffer tokenText;
    std::aligned_storage<0x70, 8>::type lexerState;
};

class CompilerParseAcceptor { // src: RTTI
public:
    __declspec(nothrow) virtual ~CompilerParseAcceptor(); // Q14: the compiler state uses protected callbacks.
};

class CodeGenerator : public CompilerParseAcceptor { // src: RTTI
public:
    __declspec(nothrow) CodeGenerator(lua_State*, CompilerStateInterface*, const HksCompilerSettings&); // Q14: compilation errors are handled by the protected callback.
    __declspec(nothrow) virtual ~CodeGenerator(); // Q14: the compiler state uses protected callbacks.

private:
    std::aligned_storage<0x9318, 8>::type generatorState;
};

class Preprocessor : public CompilerParseAcceptor { // src: RTTI
public:
    __declspec(nothrow) Preprocessor(lua_State*, CompilerParseAcceptor*, const HksCompilerSettings*, CompilerStateInterface*); // Q14: compilation errors are handled by the protected callback.
    __declspec(nothrow) virtual ~Preprocessor(); // Q14: the compiler state uses protected callbacks.

private:
    std::aligned_storage<0x1a00, 8>::type preprocessorState;
};

class Parser { // src: PC_PDB_2019 0x141a1ff60
public:
    __declspec(nothrow) Parser(lua_State*, CompilerLexer*, CompilerParseAcceptor*, CompilerStateInterface*); // Q14: compilation errors are handled by the protected callback.

private:
    std::aligned_storage<0x38, 8>::type parserState;
};

struct CompilerFuncArg { // src: PC_PDB_2019 0x141a484f0
    const HksCompilerSettings* settings;
    LuaReader reader;
    void* userData;
    const char* sourceName;
};

class CompilerFuncObject { // src: PC_PDB_2019 0x141a484f0
public:
    __forceinline CompilerFuncObject(lua_State* s, LookaheadReader& lookahead, CompilerFuncArg* arg)
        : reader(s, LookaheadReader::reader, &lookahead),
          state(s),
          lexer(s, reader, arg->sourceName, &state),
          generator(s, &state, *arg->settings),
          preprocessor(s, &generator, arg->settings, &state),
          acceptor(arg->settings->getStripSize() ? static_cast<CompilerParseAcceptor*>(&preprocessor) : &generator),
          parser(s, &lexer, acceptor, &state)
    {
    }

    __forceinline ~CompilerFuncObject() {}

    CompilerReader reader;
    SimpleCompilerState state;
    CompilerLexer lexer;
    CodeGenerator generator;
    Preprocessor preprocessor;
    CompilerParseAcceptor* acceptor;
    Parser parser;
};

} // namespace hks

struct BytecodeLoaderArgs { // src: PC_PDB_2019 0x141a2e710
    hks::BytecodeReader* reader;
    const char* sourceName;
};

namespace hks {

struct CompilerPasser { // src: reasoned from the protected compiler callback
    Parser* parser;
    CompilerParseAcceptor* acceptor;
};

union ProtectedCompilerArgs { // src: reasoned from the bytecode and text compilation paths
    BytecodeLoaderArgs bytecode;
    CompilerPasser source;
};

typedef void (*ProtectedFunc)(lua_State*, void*, int, const hksInstruction*);

void* getMemoryNoHeader(lua_State*, size_t, AllocTypes); // src: PC_PDB_2019 0x141a1b3a0
__declspec(nothrow) int runProtectedAndFixStack(lua_State*, ProtectedFunc, void*, int); // Q14: compilation errors are handled by the protected callback. // src: PC_PDB_2019 0x141a2e200
void BytecodeLoaderFuncInner(lua_State*, BytecodeLoaderArgs*, int, void*); // src: PC_PDB_2019 0x141a2e710
void hkbInternal_hks_CompilerFuncInner(lua_State*, void*, int, const hksInstruction*);
void hkbInternal_hks_optimize_method(lua_State*, Method*);

// src: PC_PDB_2019 0x141a2e8a0
void CompilerFunc(lua_State* s, CompilerFuncArg* arg, int, const hksInstruction*)
{
    ProtectedCompilerArgs passer;
    LookaheadReader lookahead(s, arg->reader, arg->userData);
    if (lookahead.hasNextByte() && lookahead.peekNextByte() == '\x1b') {
        const HksBytecodeSharingMode mode = s->global->bytecodeSharingMode;
        if (mode == HKS_BYTECODE_SHARING_OFF) {
            if (arg->settings->bytecodeSharingMode != HKS_BYTECODE_SHARING_OFF) {
                hksi_lua_pushlstring(s, DAT_142df7c20, 69);
                hksi_hks_error(s, HKS_ERRSYNTAX);
            }
        } else if (mode == HKS_BYTECODE_SHARING_SECURE) {
            if (arg->settings->bytecodeSharingMode != HKS_BYTECODE_SHARING_ON &&
                arg->settings->bytecodeSharingMode != HKS_BYTECODE_SHARING_SECURE) {
                hksi_lua_pushlstring(s, DAT_142df7c70, 73);
                hksi_hks_error(s, HKS_ERRSYNTAX);
            }
        }

        int status;
        {
            BytecodeReader reader(s, arg->reader, arg->userData, lookahead.buffer, lookahead.bufferSize, arg->settings);
            passer.bytecode.sourceName = arg->sourceName;
            passer.bytecode.reader = &reader;
            status = runProtectedAndFixStack(s, reinterpret_cast<ProtectedFunc>(BytecodeLoaderFuncInner), &passer.bytecode, 1);
        }
        if (status) {
            hksi_hks_error(s, static_cast<HksError>(status));
        }
        return;
    }

    if (s->global->bytecodeSharingMode == HKS_BYTECODE_SHARING_SECURE) {
        hksi_lua_pushlstring(s, DAT_142df7cc0, 48);
        hksi_hks_error(s, HKS_ERRSYNTAX);
    }

    void* memory = getMemoryNoHeader(s, sizeof(CompilerFuncObject), ALLOC_COMPILER);
    CompilerFuncObject* object = new (memory) CompilerFuncObject(s, lookahead, arg);
    passer.source.parser = &object->parser;
    passer.source.acceptor = object->acceptor;
    const int status = runProtectedAndFixStack(s, hkbInternal_hks_CompilerFuncInner, &passer.source, 1);
    object->~CompilerFuncObject();
    s->global->memory.release(memory, sizeof(CompilerFuncObject), ALLOC_COMPILER);

    if (status) {
        hksi_hks_error(s, static_cast<HksError>(status));
    } else if (s->global->bytecodeSharingMode == HKS_BYTECODE_SHARING_OFF) {
        hkbInternal_hks_optimize_method(s, s->apiStack.top[-1].value.closure->method);
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a2e8a0

// @f4 0x141a2ebf0
// hkbInternal::hks::HighBitIsSet   compilerlexer.cpp:845
namespace f4m_141a2ec00 {
uint32_t hkbInternal_hks_HighBitIsSet(uint8_t value)
{
    return ((uint32_t)(int8_t)value >> 7) & 1;
}
}   // namespace f4m_141a2ec00

// @f4 0x141a2ec30
// hkbInternal::getLuaLocal   vm-debug.cpp:169
namespace f4m_141a2ec40 {
struct LuaLocal_141a2ec40 {
    uint64_t ptr;
    int32_t low;
    int32_t high;
};

struct LuaLocalInfo_141a2ec40 {
    uint8_t pad0[0x38];
    int32_t count;
    uint8_t pad3C[0x4];
    LuaLocal_141a2ec40* data;
};

struct LuaScriptContext_141a2ec40 {
    uint8_t pad0[0x20];
    uint8_t* base;
    uint8_t pad28[0x20];
    LuaLocalInfo_141a2ec40* locals;
};

namespace hkbInternal {

// src: PC_PDB_2019 0x141a2ec40
uint64_t getLuaLocal(LuaScriptContext_141a2ec40* m, uint8_t* pc, int n)
{
    if (!pc)
        return 0;
    LuaLocalInfo_141a2ec40* info = m->locals;
    if (!info)
        return 0;
    int64_t count = info->count;
    if (n > (int32_t)count)
        return 0;
    int64_t index = (pc - m->base) >> 2;
    LuaLocal_141a2ec40* locals = info->data;
    int found = 0;
    int64_t i = found;
    if (count > 0) {
        do {
            if (n <= 0)
                break;
            if (locals[i].low <= (int32_t)index && locals[i].high >= (int32_t)index)
                --n;
            if (n == 0)
                return locals[found].ptr + 0x14;
            ++found;
            ++i;
        } while (i < count);
    }
    return 0;
}

}
}   // namespace f4m_141a2ec40

// @f4 0x141a2edb0
// hkbInternal::getFunctionName   vm-debug.cpp:235
namespace f4m_141a2edc0 {
namespace hkbInternal {
struct lua_State;
namespace hks {
struct GenericChunkHeader { unsigned long long m_flags; };
struct ChunkHeader : GenericChunkHeader { ChunkHeader *m_next; };
class InternString : public GenericChunkHeader {
public:
    unsigned long long m_lengthbits;
    unsigned m_hash;
    char m_data[30];
};
struct HksGlobal;
}
union HksValue { hks::InternString *str; };
struct HksObject {
    unsigned t;
    HksValue v;
    bool isString() const { return (t & 15) == 4; }
};
struct hksInstruction {
    unsigned code;
    static int getOpcode(unsigned code) { return static_cast<signed char>(code >> 25) & 127; }
    int opcode() const { return getOpcode(code); }
    int regA() const { return static_cast<unsigned char>(code); }
    int regB() const { return static_cast<unsigned char>(code >> 17); }
    int operandC() const { return (code >> 8) & 511; }
    int constantIndex() const { return (code >> 8) & 131071; }
};
namespace hks {
struct Method : ChunkHeader {
    template <typename T> struct Array {
        unsigned size;
        T *data;
    };
    struct LocalInfo;
    struct DebugInfo {
        unsigned line_defined, last_line_defined;
        Array<unsigned> lineInfo;
        Array<InternString *> upvalInfo;
        InternString *source, *name;
        Array<LocalInfo> localInfo;
    };
    unsigned short num_upvals, m_numRegisters;
    unsigned char num_params, m_flags;
    Array<const hksInstruction> instructions;
    Array<HksObject> constants;
    Array<Method *> children;
    DebugInfo *m_debug;
};
struct HksClosure : ChunkHeader {
    Method *m_method;
};
struct CallStack {
    const hksInstruction *getPC(lua_State *, int) const;
    int getTailCallDepth(int) const;
    bool isLua(lua_State *, int) const;
};
}
struct lua_State : hks::ChunkHeader {
    hks::HksGlobal *m_global;
    hks::CallStack m_callStack;
};
struct lua_Debug {
    int event;
    const char *name, *namewhat;
    const char *what, *source;
    int currentline, nups, nparams, ishksfunc, linedefined, lastlinedefined;
    char short_src[512];
    int callstack_level, is_tail_call;
};
}
using namespace hkbInternal;
using hkbInternal::hks::Method;
extern hks::HksClosure *hks_CallStack_getLuaFunction(hks::CallStack *, lua_State *, int);
extern const char *hkbInternal_getLuaLocal(Method *, const hksInstruction *, int);
extern const char DAT_142c4bb83[], DAT_142c9e97c[], DAT_142c9d4cc[];
namespace {
enum Opcode {
    OP_GETFIELD = 0,
    OP_CALL_I = 2,
    OP_CALL_C = 3,
    OP_EQ = 4,
    OP_EQ_BK = 5,
    OP_GETGLOBAL = 6,
    OP_MOVE = 7,
    OP_SELF = 8,
    OP_GETTABLE_S = 10,
    OP_GETTABLE_N = 11,
    OP_GETTABLE = 12,
    OP_SETFIELD = 15,
    OP_SETTABLE_S = 16,
    OP_SETTABLE_S_BK = 17,
    OP_SETTABLE_N = 18,
    OP_SETTABLE_N_BK = 19,
    OP_SETTABLE = 20,
    OP_SETTABLE_BK = 21,
    OP_TAILCALL_I = 22,
    OP_TAILCALL_C = 23,
    OP_TAILCALL_M = 24,
    OP_SETGLOBAL = 27,
    OP_CALL_M = 29,
    OP_CALL = 30,
    OP_TAILCALL = 37,
    OP_GETUPVAL = 38,
    OP_ADD = 40,
    OP_ADD_BK = 41,
    OP_SUB = 42,
    OP_SUB_BK = 43,
    OP_MUL = 44,
    OP_MUL_BK = 45,
    OP_DIV = 46,
    OP_DIV_BK = 47,
    OP_MOD = 48,
    OP_MOD_BK = 49,
    OP_POW = 50,
    OP_POW_BK = 51,
    OP_UNM = 53,
    OP_TAILCALL_I_R1 = 68,
    OP_CALL_I_R1 = 69,
    OP_GETFIELD_R1 = 73,
    OP_SETFIELD_R1 = 74,
    OP_DATA = 76,
    OP_GETFIELD_MM = 88,
    OP_GETGLOBAL_MEM = 91,
};
}

extern const char DAT_142df8a10[]; // "upvalue"
extern const char DAT_142df2644[]; // "__mul"
extern const char DAT_142df2c38[]; // "__pow"
extern const char DAT_142df89f4[]; // "__mod"
extern const char DAT_142df264c[]; // "__div"
extern const char DAT_142df2660[]; // "__newindex"
extern const char DAT_142df89e0[]; // "metamethod"
extern const char DAT_142df8a00[]; // "(*stripped)"
extern const char DAT_142df2658[]; // "__index"
extern const char DAT_142df8a28[]; // "field"
extern const char DAT_142df2634[]; // "__add"
extern const char DAT_142df262c[]; // "__unm"
extern const char DAT_142df89ec[]; // "__eq"
extern const char DAT_142df263c[]; // "__sub"
extern const char DAT_142df8a20[]; // "method"
extern const char DAT_142df8a18[]; // "global"

namespace hkbInternal {
// src: PC_PDB_2019 0x141a2edc0
void getFunctionName(lua_State *s, lua_Debug *db) {
    const int level = db->callstack_level;
    db->name = 0;
    db->namewhat = DAT_142c4bb83;
    if (level < 1 || db->is_tail_call) return;
    const hksInstruction *pc = s->m_callStack.getPC(s, level - 1);
    if (s->m_callStack.getTailCallDepth(level) || !s->m_callStack.isLua(s, level - 1) || !pc)
        return;
    hks::HksClosure *closure = hks_CallStack_getLuaFunction(&s->m_callStack, s, level - 1);
    unsigned callerCode = pc->code;
    Method *method = closure->m_method;
    HksObject *constants = method->constants.data;
    while (static_cast<unsigned char>(hksInstruction::getOpcode(callerCode)) == OP_DATA && pc > method->instructions.data)
        callerCode = (--pc)->code;
    switch (hksInstruction::getOpcode(callerCode)) {
    case OP_CALL_I: case OP_CALL_C: case OP_CALL_M: case OP_CALL:
    case OP_CALL_I_R1: case OP_TAILCALL_I: case OP_TAILCALL_C:
    case OP_TAILCALL_M: case OP_TAILCALL: case OP_TAILCALL_I_R1: {
        int reg = static_cast<unsigned char>(callerCode);
        for (--pc; pc >= method->instructions.data && pc < method->instructions.data + method->instructions.size;) {
            hksInstruction instruction = *pc--;
            int op = instruction.opcode();
            if (op == OP_DATA || instruction.regA() != reg) continue;
            switch (op) {
            case OP_CALL_I: case OP_CALL_C: case OP_CALL_M: case OP_CALL: case OP_CALL_I_R1:
                return;
            case OP_MOVE:
                reg = instruction.regB();
                if (reg >= method->m_numRegisters) break;
                db->namewhat = DAT_142c9d4cc;
                db->name = method->m_debug && method->m_debug->localInfo.size ?
                    hkbInternal_getLuaLocal(method, pc + 2, reg + 1) : DAT_142df8a00;
                return;
            case OP_GETUPVAL: {
                if (method->m_debug) {
                    db->namewhat = DAT_142df8a10;
                    Method::DebugInfo *debug = method->m_debug;
                    int upvalue = instruction.regB();
                    if (upvalue < int(debug->upvalInfo.size))
                        db->name = debug->upvalInfo.data[upvalue]->m_data;
                } else {
                    db->namewhat = DAT_142df8a10;
                    db->name = DAT_142df8a00;
                }
                return;
            }
            case OP_GETGLOBAL: case OP_GETGLOBAL_MEM: {
                HksObject &value = constants[instruction.constantIndex()];
                if (value.isString()) {
                    db->namewhat = DAT_142df8a18;
                    db->name = value.v.str->m_data;
                }
                return;
            }
            case OP_SELF: {
                db->namewhat = DAT_142df8a20;
                int key = instruction.operandC();
                if (key >= 256)
                    db->name = constants[key & 255].v.str->m_data;
                return;
            }
            case OP_GETTABLE: case OP_GETTABLE_S: {
                db->namewhat = DAT_142df8a28;
                int key = instruction.operandC();
                if (key >= 256) {
                    HksObject &value = constants[key & 255];
                    db->name = value.isString() ? value.v.str->m_data : DAT_142c9e97c;
                }
                return;
            }
            case OP_GETFIELD: case OP_GETFIELD_R1: {
                int field = static_cast<unsigned char>(instruction.code >> 8);
                HksObject &value = constants[field];
                db->namewhat = DAT_142df8a28;
                if (value.isString()) db->name = value.v.str->m_data;
                else db->name = DAT_142c9e97c;
                return;
            }
            }
        }
        break;
    }
    case OP_EQ: case OP_EQ_BK:
        db->namewhat = DAT_142df89e0;
        db->name = DAT_142df89ec;
        break;
    case OP_ADD: case OP_ADD_BK:
        db->namewhat = DAT_142df89e0;
        db->name = DAT_142df2634;
        break;
    case OP_SUB: case OP_SUB_BK:
        db->namewhat = DAT_142df89e0;
        db->name = DAT_142df263c;
        break;
    case OP_MUL: case OP_MUL_BK:
        db->namewhat = DAT_142df89e0;
        db->name = DAT_142df2644;
        break;
    case OP_DIV: case OP_DIV_BK:
        db->namewhat = DAT_142df89e0;
        db->name = DAT_142df264c;
        break;
    case OP_MOD: case OP_MOD_BK:
        db->namewhat = DAT_142df89e0;
        db->name = DAT_142df89f4;
        break;
    case OP_POW: case OP_POW_BK:
        db->namewhat = DAT_142df89e0;
        db->name = DAT_142df2c38;
        break;
    case OP_UNM:
        db->namewhat = DAT_142df89e0;
        db->name = DAT_142df262c;
        break;
    case OP_GETFIELD: case OP_GETGLOBAL: case OP_SELF: case OP_GETTABLE_S:
    case OP_GETTABLE_N: case OP_GETTABLE: case OP_GETFIELD_R1: case OP_GETFIELD_MM: case OP_GETGLOBAL_MEM:
        db->namewhat = DAT_142df89e0;
        db->name = DAT_142df2658;
        break;
    case OP_SETFIELD: case OP_SETTABLE_S: case OP_SETTABLE_S_BK: case OP_SETTABLE_N:
    case OP_SETTABLE_N_BK: case OP_SETTABLE: case OP_SETTABLE_BK: case OP_SETGLOBAL: case OP_SETFIELD_R1:
        db->namewhat = DAT_142df89e0;
        db->name = DAT_142df2660;
        break;
    }
}
}
}   // namespace f4m_141a2edc0

// @f4 0x141a2ff90
// hkbInternal::hks::getcomphandler   metatable.cpp:143
namespace f4m_141a2ffa0 {
namespace hkbInternal
{
	struct HksValue
	{
		union
		{
			int i;
			double n;
			void* ptr;
			unsigned int native;
		};
	};

	struct HksObject
	{
		unsigned int t;
		unsigned int pad;
		HksValue v;
	};

	struct lua_State;

	namespace hks
	{
		enum Metamethod
		{
			METAMETHOD_INVALID = 0
		};
	}

	// src: reasoned
	static bool hasType(HksObject obj)
	{
		return (obj.t & 0xF) != 0;
	}
}

extern hkbInternal::HksObject hkbInternal_hks_NilValue;

extern "C" hkbInternal::HksObject hkbInternal_hks_getBinaryHandler(hkbInternal::lua_State* s, hkbInternal::HksObject const* obj,
												hkbInternal::hks::Metamethod event);

namespace hkbInternal
{
	namespace hks
	{
		// src: PC_PDB_2019 0x141a2ffa0
		HksObject getcomphandler(lua_State* s, HksObject const* op1, HksObject const* op2, Metamethod event)
		{
			HksObject result;
			if (((op1->t ^ op2->t) & 0xF) != 0)
			{
				result = hkbInternal_hks_NilValue;
				return result;
			}

			HksObject handler1 = hkbInternal_hks_getBinaryHandler(s, op1, event);
			if (hasType(handler1))
			{
				HksObject handler2 = hkbInternal_hks_getBinaryHandler(s, op2, event);
				if (hasType(handler2) && ((handler1.t ^ handler2.t) & 0xF) == 0
					&& handler1.v.native == handler2.v.native)
				{
					result = handler1;
					return result;
				}
			}
			result = hkbInternal_hks_NilValue;
			return result;
		}
	}
}
}   // namespace f4m_141a2ffa0

// @f4 0x141a30420
// hkbInternal::hks::gettable_event_outofline_tail   metatable.cpp:276
namespace f4m_141a30430 {

namespace hkbInternal {
struct lua_State;
struct hksInstruction { unsigned int code; };
int hksi_luaL_error(lua_State* state, const char* message, ...);

namespace hks {
class HashTable;
class StructInst;
}

enum HksObjectType {
    TNIL = 0,
    TTABLE = 5,
    TIFUNCTION = 9,
    TCFUNCTION = 10,
    TSTRUCT = 12
};

struct HksObject {
    unsigned int t;
    union {
        hks::HashTable* table;
        hks::StructInst* instance;
    } v;
};

static inline HksObjectType getType(HksObject value) { return static_cast<HksObjectType>(value.t & 15); }
static inline hks::HashTable* getTable(HksObject value) { return value.v.table; }
static inline hks::StructInst* getStruct(HksObject value) { return value.v.instance; }

namespace hks {
class HashTable {
public:
    HksObject getValue(const HksObject* key) const;
};

class StructInst {
public:
    HksObject getValue(const HksObject* key) const;
};

class CallStack {
public:
    struct ActivationRecord;
    ActivationRecord* records;
    ActivationRecord* end;
    ActivationRecord* current;
    const hksInstruction* savedPC;
    const hksInstruction* returnPC;
    int callLevel;

    void growApiStack(lua_State* state, int count);
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* allocTop;
    HksObject* stack;
};

struct HksGlobal;
struct ChunkHeader {
    ChunkHeader* next;
    unsigned int flags;
};
}

struct lua_State : hks::ChunkHeader {
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

static_assert(sizeof(HksObject) == 16, "HksObject layout");
static_assert(offsetof(lua_State, m_apistack) == 72, "API stack offset");

namespace hks {
void vm_call_internal(lua_State* state, void* nargs, int nresults, const hksInstruction* pc);
HksObject gettable_event_outofline_table(lua_State*, HksObject, const HksObject*, const hksInstruction*, unsigned int);
HksObject gettable_event_outofline_struct(lua_State*, HksObject, const HksObject*, const hksInstruction*, unsigned int);
HksObject gettable_event_outofline_other(lua_State*, HksObject, const HksObject*, const hksInstruction*, unsigned int);

static inline bool readTable(HksObject& out, const HksObject& object, const HksObject* key)
{
    HksObject result = getTable(object)->getValue(key);
    if (getType(result) == TNIL) {
        return false;
    }
    out = result;
    return true;
}

static inline bool readStruct(HksObject& out, const HksObject& object, const HksObject* key)
{
    HksObject result = getStruct(object)->getValue(key);
    if (getType(result) == TNIL) {
        return false;
    }
    out = result;
    return true;
}

// Q14: Keep the three fallback calls in separate arms of one expression.
static inline void resolveIndex(HksObject& out, lua_State* state, HksObject object, const HksObject* key,
                                const hksInstruction* pc, unsigned int depth)
{
    getType(object) == TTABLE
        ? (readTable(out, object, key)
            ? (void)0
            : (void)(out = gettable_event_outofline_table(state, object, key, pc, depth)))
        : getType(object) == TSTRUCT
            ? (readStruct(out, object, key)
                ? (void)0
                : (void)(out = gettable_event_outofline_struct(state, object, key, pc, depth)))
            : (void)(out = gettable_event_outofline_other(state, object, key, pc, depth));
}

// src: PC_PDB_2019 0x141a30430
HksObject gettable_event_outofline_tail(lua_State* s, HksObject table, const HksObject* key,
                                        const hksInstruction* PC, HksObject h, unsigned int counter)
{
    if (getType(h) != TCFUNCTION && getType(h) != TIFUNCTION) {
        if (counter == 0)
            hksi_luaL_error(s, "loop in gettable");
        HksObject value;
        resolveIndex(value, s, h, key, PC, counter - 1);
        return value;
    }

    // Growing the API stack may invalidate the key pointer.
    const HksObject keyCopy = *key;
    if (s->m_apistack.top + 3 > s->m_apistack.allocTop)
        s->m_callStack.growApiStack(s, 3);
    HksObject* top = s->m_apistack.top;
    const HksObject methodCopy = h;

    // Q14: Copy the unaligned receiver as a whole before storing the function and key.
    __m128 receiver;
    memcpy(&receiver, &table, sizeof(receiver));
    memcpy(&top[1], &receiver, sizeof(receiver));
    top[0] = methodCopy;
    top[2] = keyCopy;
    s->m_apistack.top = top + 3;

    // The call takes two arguments, the receiver and the key, and produces one value.
    vm_call_internal(s, reinterpret_cast<void*>(2), 1, PC);
    HksObject result = s->m_apistack.top[-1];
    --s->m_apistack.top;
    return result;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a30430

// @f4 0x141a312d0
// hkbInternal::hks::settable_event_outofline   metatable.cpp:481
namespace f4m_141a312e0 {
namespace hkbInternal {
struct lua_State;
struct hksInstruction;
namespace hks {
class InternString;
class HashTable;
class StructInst;
struct UserData;
struct Metatable;
} // namespace hks
struct HksObject {
  unsigned t;
  union {
    hks::InternString *string;
    hks::HashTable *table;
    hks::StructInst *instance;
    hks::UserData *userData;
    hks::Metatable *meta;
    size_t bits;
  } v;
};
namespace hks {
enum Metamethod { NewIndex = 2 };
enum Type {
  Nil = 0,
  String = 4,
  Table = 5,
  Userdata = 7,
  LuaFunction = 9,
  CFunction = 10,
  Structure = 12
};
inline int typeOf(HksObject o) { return o.t & 15; }
class HashTable {
public:
  char objectHeader[16];
  Metatable *m_meta;
  HksObject getByString(HksObject key) const;
  HksObject getValue(const HksObject *) const;
  void tableInsert(lua_State *, const HksObject *, const HksObject *);
};
class StructInst {
public:
  char objectHeader[16];
  size_t m_slotStorage[2];
  Metatable *m_meta;
  Metatable *metatable() const { return m_meta; }
  HksObject getByString(HksObject key) const;
  HksObject getValue(const HksObject *) const;
  void insert(lua_State *, const HksObject *, const HksObject *);
};
struct UserData {
  char objectHeader[16];
  HashTable *m_env;
  Metatable *m_meta;
};
struct CallStack {
  void *m_records;
  void *m_lastrecord;
  void *m_current;
  const hksInstruction *m_current_lua_pc;
  const hksInstruction *m_hook_return_addr;
  int m_hook_level;
  void growApiStack(lua_State *, int);
};
struct ApiStack {
  HksObject *top, *base, *alloc_top, *bottom;
};
struct StaticStringCache {
  HksObject m_objects[41];
  HksObject &getStringObject(size_t index) { return m_objects[index]; }
};
struct HksGlobal {
  char memoryAndCollectors[456];
  HksObject m_registry;
  char protoListAndStates[48];
  StaticStringCache m_staticStringCache;
};
extern HksObject HKS_METATABLE_GET(const lua_State *, Metatable *, Metamethod);
extern void hkbInternal_hks_metamethodIndexError(lua_State *, int);
extern void vm_call_internal(lua_State *, void *, int, const hksInstruction *);
} // namespace hks
struct lua_State {
  char objectHeader[16];
  hks::HksGlobal *m_global;
  hks::CallStack m_callStack;
  hks::ApiStack m_apistack;
};
extern int hksi_luaL_error(lua_State *, const char *, ...);
namespace hks {
inline HashTable *asTable(HksObject o) { return o.v.table; }
inline StructInst *asStruct(HksObject o) { return o.v.instance; }
inline UserData *asUserData(HksObject o) { return o.v.userData; }
inline Metatable *getMetatable(lua_State *s, const HksObject &o) {
  const int type = typeOf(o);
  switch (type) {
  case Table:
    return asTable(o)->m_meta;
  case Userdata:
    return asUserData(o)->m_meta;
  case Structure:
    return asStruct(o)->metatable();
  default: {
    HksGlobal *global = s->m_global;
    const size_t &index = size_t(type) + 27;
    HksObject &typeName = global->m_staticStringCache.getStringObject(index);
    HksObject mt;
    mt = global->m_registry.v.table->getByString(typeName);
    const unsigned tag = mt.t & 15;
    size_t address = mt.v.bits;
    if (tag == Nil)
      address = 0;
    else if (tag == Structure)
      address |= 1;
    return reinterpret_cast<Metatable *>(address);
  }
  }
}
// src: PC_PDB_2019 0x141a312e0
void settable_event_outofline(lua_State *s, HksObject table,
                              const HksObject *key, const HksObject *value,
                              const hksInstruction *PC, unsigned counter) {
  HksObject res;
  if (typeOf(table) == Table) {
    HashTable *h = asTable(table);
    {
      HksObject existing = h->getValue(key);
      if ((existing.t & 15) != Nil) {
        h->tableInsert(s, key, value);
        return;
      }
    }
    res = HKS_METATABLE_GET(s, h->m_meta, NewIndex);
    if (typeOf(res) == Nil) {
      h->tableInsert(s, key, value);
      return;
    }
  } else if (typeOf(table) == Structure) {
    StructInst *h = asStruct(table);
    {
      HksObject existing = h->getValue(key);
      if ((existing.t & 15) != Nil) {
        h->insert(s, key, value);
        return;
      }
    }
    res = HKS_METATABLE_GET(s, h->metatable(), NewIndex);
    if (typeOf(res) == Nil) {
      h->insert(s, key, value);
      return;
    }
  } else {
    HksObject tableObject = table;
    Metatable *mt = getMetatable(s, tableObject);
    if (!mt)
      hkbInternal_hks_metamethodIndexError(s, tableObject.t & 15);
    res = HKS_METATABLE_GET(s, mt, NewIndex);
    if (typeOf(res) == Nil)
      hkbInternal_hks_metamethodIndexError(s, tableObject.t & 15);
  }
  int methodType = typeOf(res);
  if (methodType == LuaFunction || methodType == CFunction) {
    HksObject keyObj = *key;
    HksObject saved = *value;
    if (s->m_apistack.top + 4 > s->m_apistack.alloc_top)
      s->m_callStack.growApiStack(s, 4);
    HksObject *top = s->m_apistack.top;
    HksObject args[4] = {res, table, keyObj, saved};
    top[0] = args[0];
    top[1] = args[1];
    top[2] = args[2];
    top[3] = args[3];
    s->m_apistack.top = top + 4;
    vm_call_internal(s, reinterpret_cast<void *>(3), 0, PC);
  } else {
    if (!counter)
      hksi_luaL_error(s, "loop in settable");
    if (methodType == Table && !asTable(res)->m_meta)
      asTable(res)->tableInsert(s, key, value);
    else if (methodType == Structure && !asStruct(res)->metatable())
      asStruct(res)->insert(s, key, value);
    else
      settable_event_outofline(s, res, key, value, PC, counter - 1);
  }
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a312e0

// @f4 0x141a31a60
// hkbInternal::hks::settable_event_outofline_number   metatable.cpp:665
namespace f4m_141a31a70 {
namespace hkbInternal {

enum HksObjectType {
    HKS_TNIL = 0,
    HKS_TNUMBER = 3,
    HKS_TTABLE = 5,
    HKS_TUSERDATA = 7,
    HKS_TIFUNCTION = 9,
    HKS_TCFUNCTION = 10,
    HKS_TSTRUCT = 12
};

struct hksInstruction {
    unsigned int code;
};

struct lua_State;

namespace hks {
struct HashTable;
struct StructInst;
struct Metatable;
struct UserData;
enum Metamethod { HKS_METAMETHOD_INDEX = 1, HKS_METAMETHOD_NEWINDEX = 2 };
}

union HksValue {
    float number;
    void* ptr;
    hks::HashTable* table;
    hks::StructInst* structInst;
    hks::UserData* userData;
    unsigned __int64 raw;
};

struct HksObject {
    HksObject() {}
    unsigned int t;
    HksValue v;
};

int hksi_luaL_error(lua_State* s, const char* fmt, ...);

namespace hks {

struct HashTable {
    void* unk00;
    void* unk08;
    Metatable* m_meta;   // 10

    HksObject getByNumber(float key) const;
    HksObject getByString(HksObject key) const;
    void insertNumber(lua_State* s, float key, const HksObject* value);
};

struct UserData {
    void* unk00;
    void* unk08;
    void* unk10;
    Metatable* m_meta;   // 18
};

struct StructInst {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    Metatable* m_meta;   // 20
    HashTable* m_proxy;  // 28

    void insertNumber(lua_State* s, float key, const HksObject* value);
    HashTable* ensureBackTableForNumberInsert(lua_State* s, unsigned int arraySize, unsigned int hashSize, float key);
};

struct CallStack {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;

    void growApiStack(lua_State* s, int needed);
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

struct HksGlobal {
    __int64 unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    __int64 unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    __int64 unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    __int64 unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    __int64 unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    __int64 unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    __int64 unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
    __int64 unk1c0, unk1c8;
    HashTable* m_registry;   // 1d0
    __int64 unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200;
    HksObject m_strings[0x30]; // 208
};

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod m);
void vm_call_internal(lua_State* s, void* nargs, int nresults, const hksInstruction* PC);
void settable_event_outofline_number(lua_State* s, HksObject table, float key, const HksObject* value,
                                     const hksInstruction* PC, unsigned int counter);

} // namespace hks

struct lua_State {
    void* chunkHeader0;
    void* chunkHeader1;
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

} // namespace hkbInternal

extern hkbInternal::HksObject hkbInternal_hks_NilValue;
void hkbInternal_hks_metamethodIndexError(hkbInternal::lua_State* s, int type);

namespace hkbInternal {
namespace hks {

__forceinline HksObjectType getType(HksObject o) { return (HksObjectType)(o.t & 0xf); }
__forceinline bool isCFunction(HksObject o) { return getType(o) == HKS_TCFUNCTION; }
__forceinline bool isLuaFunction(HksObject o) { return getType(o) == HKS_TIFUNCTION; }
__forceinline bool isFunction(HksObject o) { return isCFunction(o) || isLuaFunction(o); }
__forceinline bool isTable(HksObject o) { return getType(o) == HKS_TTABLE; }
__forceinline bool isStruct(HksObject o) { return getType(o) == HKS_TSTRUCT; }
__forceinline bool isNil(const HksObject& o) { return (o.t & 0xf) == HKS_TNIL; }
__forceinline bool isNilVal(HksObject o) { return (o.t & 0xf) == HKS_TNIL; }
__forceinline HashTable* getTable(HksObject o) { return o.v.table; }
__forceinline StructInst* getStruct(HksObject o) { return o.v.structInst; }
__forceinline UserData* getUserData(HksObject o) { return o.v.userData; }

__forceinline HksObject getStructByNumber(StructInst* si, float key) {
    HashTable* proxy = si->m_proxy;
    if (proxy) {
        return proxy->getByNumber(key);
    }
    return hkbInternal_hks_NilValue;
}

__forceinline HksObject getTypeString(HksGlobal* g, int type) { HksObject* names = g->m_strings; return names[type + 0x1b]; }

__forceinline Metatable* getMetatable(lua_State* s, const HksObject& o) {
    int type = getType(o);
    switch (type) {
    case HKS_TTABLE:
        return getTable(o)->m_meta;
    case HKS_TUSERDATA:
        return getUserData(o)->m_meta;
    case HKS_TSTRUCT:
        return getStruct(o)->m_meta;
    default: {
        HksGlobal* g = s->m_global;
        HksObject res;
        res = g->m_registry->getByString(getTypeString(g, type));
        Metatable* mt = (Metatable*)res.v.ptr;
        int rt = res.t & 0xf;
        if (rt == HKS_TNIL)
            mt = 0;
        else if (rt == HKS_TSTRUCT)
            mt = (Metatable*)((unsigned __int64)mt | 1);
        return mt;
    }
    }
}

__forceinline HksObject makeNumber(float f) {
    HksObject o;
    o.t = HKS_TNUMBER;
    o.v.number = f;
    return o;
}

// Writes the callee and its three arguments into four consecutive stack slots.
__forceinline void pushArgs(HksObject* top, HksObject f, HksObject p1, HksObject p2, HksObject p3) {
    top[0] = f;
    top[1] = p1;
    top[2] = p2;
    top[3] = p3;
}

// The value is copied before the stack may be reallocated; it can point into the stack.
__forceinline void callMeta(lua_State* s, HksObject f, const HksObject& p1, HksObject p2, HksObject p3, const hksInstruction* PC) {
    HksObject v;
    v = p3;
    if (s->m_apistack.top + 4 > s->m_apistack.alloc_top) {
        s->m_callStack.growApiStack(s, 4);
    }
    HksObject* top = s->m_apistack.top;
    pushArgs(top, f, p1, p2, v);
    s->m_apistack.top = top + 4;
    vm_call_internal(s, reinterpret_cast<void*>(3), 0, PC);
}

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a31a70
void hkbInternal::hks::settable_event_outofline_number(hkbInternal::lua_State* s, hkbInternal::HksObject table, float key,
                                                       const hkbInternal::HksObject* value,
                                                       const hkbInternal::hksInstruction* PC, unsigned int counter)
{
    HksObject h;
    if (isTable(table)) {
        HashTable* t = getTable(table);
        {
            HksObject res = t->getByNumber(key);
            if (!isNil(res)) {
                t->insertNumber(s, key, value);
                return;
            }
        }
        h = HKS_METATABLE_GET(s, t->m_meta, HKS_METAMETHOD_NEWINDEX);
        if (isNilVal(h)) {
            t->insertNumber(s, key, value);
            return;
        }
    } else if (isStruct(table)) {
        StructInst* si = getStruct(table);
        if (isNil(getStructByNumber(si, key))) {
            h = HKS_METATABLE_GET(s, si->m_meta, HKS_METAMETHOD_NEWINDEX);
            if (isNilVal(h)) {
                si->insertNumber(s, key, value);
                return;
            }
        } else {
            si->ensureBackTableForNumberInsert(s, 0, 0, key)->insertNumber(s, key, value);
            return;
        }
    } else {
        HksObject tableObject = table;
        Metatable* mt = getMetatable(s, tableObject);
        if (!mt)
            hkbInternal_hks_metamethodIndexError(s, getType(tableObject));
        h = HKS_METATABLE_GET(s, mt, HKS_METAMETHOD_NEWINDEX);
        if (isNilVal(h))
            hkbInternal_hks_metamethodIndexError(s, getType(tableObject));
    }

    int tt = getType(h);
    if (tt != HKS_TIFUNCTION && tt != HKS_TCFUNCTION) {
        if (counter == 0) {
            hksi_luaL_error(s, "loop in settable");
        }
        if (tt == HKS_TTABLE) {
            if (!getTable(h)->m_meta) {
                getTable(h)->insertNumber(s, key, value);
                return;
            }
        } else if (tt == HKS_TSTRUCT) {
            if (!getStruct(h)->m_meta) {
                getStruct(h)->ensureBackTableForNumberInsert(s, 0, 0, key)->insertNumber(s, key, value);
                return;
            }
        }
        settable_event_outofline_number(s, h, key, value, PC, counter - 1);
        return;
    }
    callMeta(s, h, table, makeNumber(key), *value, PC);
}
}   // namespace f4m_141a31a70

// @f4 0x141a31e80
// hkbInternal::hks::specialize_getfield_for_struct   interpreter.cpp:278
namespace f4m_141a31e90 {
namespace hkbInternal
{
    typedef unsigned int hksInstruction;   // src: reasoned (SET_INSN_OPCODE takes and returns unsigned int)

    namespace hks
    {
        struct InternString;
        struct cclosure;
        struct HksClosure;
        struct UserData;
        struct HashTable;
        class StructInst;

        // src: PC_PDB_2019 hkbInternal::hks::StructSlotType (type of StructSlot::m_specialSlot; values not needed here)
        enum StructSlotType { };

        // src: PC_PDB_2019 0x141a4c450
        unsigned int SET_INSN_OPCODE(unsigned int op, unsigned int newOpcode);
    }
    struct lua_State;

    // src: PC_PDB_2019 hkbInternal::HksValue
    union HksValue
    {
        hks::cclosure* cClosure;
        hks::HksClosure* closure;
        hks::UserData* userData;
        hks::HashTable* table;
        hks::StructInst* tstruct;
        hks::InternString* str;
        lua_State* thread;
        void* ptr;
        float number;
        unsigned int native;
        int boolean;
    };

    // src: PC_PDB_2019 hkbInternal::HksObject
    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    namespace hks
    {
        // src: PC_PDB_2019 hkbInternal::hks::StructSlot
        class StructSlot
        {
        public:
            InternString* m_name;
            unsigned short m_protoIndex;
            unsigned char m_type;
            StructSlotType m_specialSlot;
            unsigned char m_slotIndex;
            unsigned char m_slotPosIndex;
        };

        // src: PC_PDB_2019 hkbInternal::hks::StructProto
        class StructProto
        {
        public:
            // src: PC_PDB_2019 0x141a4edb0 (out-of-line copy; inline here)
            const StructSlot* findSlot(const InternString* name) const
            {
                for (unsigned __int64 i = 0; i < m_slotsSize; ++i)   // src: reasoned (slot index)
                {
                    if (m_slots[i].m_name == name)
                        return &m_slots[i];
                }
                return 0;
            }

            unsigned __int64 m_slotsSize;
            int m_hasMeta;
            int m_hasBacking;
            int m_isForward;
            unsigned short m_protoIndex;
            InternString* m_name;
            StructSlot m_slots[1];
        };

        // src: PC_PDB_2019 hkbInternal::hks::GenericChunkHeader
        struct GenericChunkHeader
        {
            unsigned __int64 m_flags;
        };

        // src: PC_PDB_2019 hkbInternal::hks::ChunkHeader
        struct ChunkHeader : public GenericChunkHeader
        {
            ChunkHeader* m_next;
        };

        // src: PC_PDB_2019 hkbInternal::hks::StructInst
        class StructInst : public ChunkHeader
        {
        public:
            // src: reasoned (slot storage entry 1 holds the prototype, as StructInst::getByString reads it)
            StructProto* getProto() const { return (StructProto*)m_slotStorage[1].ptr; }

            HksValue m_slotStorage[2];
        };

        // src: reasoned (value of an object, read from a copy of it)
        static inline StructInst* getStruct(HksObject o) { return o.v.tstruct; }
        // src: reasoned (string value of an object, read from a copy of it)
        static inline InternString* getString(HksObject o) { return o.v.str; }

        // src: PC_PDB_2019 0x141a31e90
        // Rewrites a field read on a structure into the struct-slot form when the key names a slot,
        // keeping the original instruction (with its new opcode) in the third word.
        void specialize_getfield_for_struct(hksInstruction* pc, HksObject structure, HksObject key)
        {
            const StructProto* proto = getStruct(structure)->getProto();   // src: reasoned (prototype of the structure)
            unsigned short protoIndex = proto->m_protoIndex;                // src: reasoned (prototype index)
            const StructSlot* slot = proto->findSlot(getString(key));       // src: reasoned (slot named by the key)
            if (!slot)
            {
                *pc = SET_INSN_OPCODE(*pc, 0x58);
                return;
            }
            unsigned int pos = slot->m_slotPosIndex;           // src: reasoned (slot position); Q14: read before the operands, as the game orders it
            unsigned int a = (unsigned short)*pc & 0xff;       // src: reasoned (operand A); Q14: the game reads it as the low half before the whole word
            hksInstruction insn = *pc;                         // src: reasoned (original instruction)
            unsigned int c = (unsigned char)(insn >> 17);      // src: reasoned (operand C)
            pc[2] = insn;
            hksInstruction specialized = SET_INSN_OPCODE(insn, 0x58);   // src: reasoned (saved instruction with its new opcode); Q14: temporary stored after the first word
            pc[0] = (0x59u << 25) | ((unsigned int)protoIndex << 8) | c;
            pc[2] = specialized;
            pc[1] = (hksInstruction)((0x5aull << 25) | (((unsigned __int64)c << 17) & 0x3fe0000) | (((unsigned __int64)pos << 8) & 0x1ff00) | a);   // Q14: 64-bit operand shifts, as the game does them
        }
    }
}
}   // namespace f4m_141a31e90

// @f4 0x141a32280
// hkbInternal::hks::identifyLeaders   bytecodeoptimizer.cpp:19
namespace f4m_141a32290 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 0x141a32290
void identifyLeaders(int numInstructions, const uint32_t* instructions, uint32_t* iProperties)
{
    for (int i = 0; i < numInstructions; ++i)
        iProperties[i] = 0;

    for (int index = 0, pc = 0; index < numInstructions; ++pc, ++index) // Q14: Keep a separate 32-bit bytecode index.
    {
        const uint8_t opcode = static_cast<uint8_t>(instructions[index] >> 25); // Q14: Keep the opcode mask in the dispatch.
        switch (opcode & 0x7f)
        {
        case 13:
            if (((instructions[index] >> 8) & 0xff) != 0)
            {
                iProperties[index + 1] = 1;
                iProperties[index + 2] = 1;
            }
            break;
        case 1: case 4: case 5: case 14:
        case 56: case 57: case 58: case 59: case 61:
            iProperties[index + 1] = 1;
            iProperties[index + 2] = 1;
            break;
        case 28: case 62: case 63:
        {
            iProperties[index + 1] = 1;
            const int& current = pc; // Q14: Keep the program counter from widening.
            const int encodedOffset = (instructions[index] >> 8) & 0x1ffff;
            iProperties[static_cast<int64_t>(encodedOffset) + current - 0xfffe] = 1;
            break;
        }
        }
    }
}

}
}
}   // namespace f4m_141a32290

// @f4 0x141a33290
// hkbInternal::hks::Serializer::unpersistUpValue   serializer.cpp:340
#pragma push_macro("hksi_lua_pop")
namespace f4m_141a332a0 {
namespace hkbInternal {
struct lua_State;
struct HksObject {
  unsigned t;
  union {
    void *pointer;
    size_t integer;
  } v;
};
namespace hks {
class GenericChunkHeader {
public:
  size_t mark, gcLink;
};
class UpValue : public GenericChunkHeader {
public:
  HksObject m_storage;
  HksObject *loc;
  UpValue *m_next;
};
struct UserData {
  char header[32];
  char m_data[8];
};
struct HksClosure : public GenericChunkHeader {
  char closureData[0x28];
  UpValue *m_upvalues[1];
};
struct GarbageCollector {
  char collectionSettings[0x60];
  int m_phase;
  void writeBarrier(const GenericChunkHeader *, const HksObject *);
};
struct GlobalState {
  char memory[0x58];
  GarbageCollector collector;
};
} // namespace hks
struct lua_State : public hks::GenericChunkHeader {
  hks::GlobalState *m_global;
  char callStack[0x30];
  HksObject *top, *base, *allocTop, *bottom;
  hks::UpValue *pending;
};
extern void hksi_luaL_checkstack(lua_State *, int, const char *);
extern int hksi_luaL_error(lua_State *, const char *, ...);
inline void hksi_lua_settop(lua_State *L, int idx) {
  if (idx >= 0) {
    while (L->top < L->base + idx) {
      L->top->t = 0;
      ++L->top;
    }
    L->top = L->base + idx;
  } else {
    L->top += idx + 1;
  }
}
#define hksi_lua_pop(L, n) hksi_lua_settop((L), -(n) - 1)
inline void *hksi_lua_touserdata(lua_State *L, int idx) {
  HksObject *o = L->top + idx;
  if (o >= L->base) {
    if ((o->t & 15) == 7)
      return static_cast<hks::UserData *>(o->v.pointer)->m_data;
    if ((o->t & 15) == 2)
      return o->v.pointer;
  }
  return 0;
}
namespace hks {
enum AllocTypes {};
extern void *getMemoryNoSweep(lua_State *, size_t, AllocTypes);
class Serializer {
  lua_State *m_state;
  void *m_reader;
  void *m_writer;
  void *m_readerData;
  void *m_writerData;
  size_t m_reference;
  char *m_buffer;
  size_t m_bufferSize, m_bufferPos;
  void read(void *, size_t);
  void createUnpersistReference();
  void unpersistNext();
  void unpersistReference();
  UpValue *unpersistUpValue(HksClosure *, int, lua_State *);
  int readTag() {
    if (m_bufferPos + sizeof(int) <= m_bufferSize) {
      size_t pos = m_bufferPos;
      m_bufferPos += sizeof(int);
      return *reinterpret_cast<int *>(m_buffer + pos);
    }
    int tag;
    read(&tag, sizeof(tag));
    return tag;
  }
};
// src: PC_PDB_2019 0x141a332a0
UpValue *Serializer::unpersistUpValue(HksClosure *cl, int upvalueIndex,
                                      lua_State *L) {
  hksi_luaL_checkstack(m_state, 4, 0);
  const int tag = readTag();
  UpValue *up = 0;
  switch (tag) {
  case 18: {
    up = static_cast<UpValue *>(
        getMemoryNoSweep(m_state, sizeof(UpValue), static_cast<AllocTypes>(18)));
    up->m_storage.t = 0;
    up->loc = &up->m_storage;
    up->m_next = 0;
    if (m_state->m_global->collector.m_phase == 1)
      up->mark |= 1;
    if (cl)
      cl->m_upvalues[upvalueIndex] = up;
    if (L) {
      up->m_next = L->pending;
      L->pending = up;
    }
    lua_State *state = m_state;
    HksObject *slot = state->top;
    slot->v.pointer = up;
    slot->t = 2;
    state->top = slot + 1;
    createUnpersistReference();
    --m_state->top;
    unpersistNext();
    HksObject value = m_state->top[-1];
    --m_state->top;
    up->m_storage = value;
    GarbageCollector &gc = m_state->m_global->collector;
    if (gc.m_phase == 1)
      gc.writeBarrier(up, &up->m_storage);
    break;
  }
  case 14: {
    unpersistReference();
    up = static_cast<UpValue *>(hksi_lua_touserdata(m_state, -1));
    hksi_lua_pop(m_state, 1);
    if (cl) {
      cl->m_upvalues[upvalueIndex] = up;
      GarbageCollector &gc = m_state->m_global->collector;
      if (gc.m_phase == 1)
        gc.writeBarrier(cl, up->loc);
    }
    if (L) {
      up->m_next = L->pending;
      L->pending = up;
      GarbageCollector &gc = m_state->m_global->collector;
      if (gc.m_phase == 1)
        gc.writeBarrier(L, up->loc);
    }
    break;
  }
  default:
    hksi_luaL_error(m_state, "Error parsing file - unexpected tag - %d", tag);
    break;
  }
  return up;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a332a0
#pragma pop_macro("hksi_lua_pop")

// @f4 0x141a33e30
// hkbInternal::hks::Serializer::persistThread   serializer.cpp:832
#pragma push_macro("LUA_ENVIRONINDEX")
#pragma push_macro("LUA_GLOBALSINDEX")
#pragma push_macro("LUA_REGISTRYINDEX")
namespace f4m_141a33e40 {
namespace hkbInternal
{
struct lua_State;
namespace hks
{
struct HksClosure;
class UpValue;
}
enum HksError
{
    HKS_NO_ERROR = 0,
    LUA_ERRSYNTAX = -4,
    LUA_ERRFILE = -5,
    LUA_ERRRUN = -100,
    LUA_ERRMEM = -200,
    LUA_ERRERR = -300,
    HKS_THROWING_ERROR = -500,
    HKS_GC_YIELD = 1,
};
struct hksInstruction
{
    unsigned int uiUnknown00;
};
union HksValue
{
    void* ptr;
    lua_State* thread;
    hks::HksClosure* closure;
};
struct HksObject
{
    unsigned int t;
    HksValue v;
};

int hksi_luaL_error(lua_State*, const char*, ...);
const char* hksi_hks_getname(lua_State*);
void hksi_lua_pushlstring(lua_State*, const char*, size_t);

namespace hks
{
class InternString;
struct HashTable;
struct Method
{
    unsigned char unknown000[0x18];
    template <class T>
    struct Array
    {
        unsigned __int64 unknown000;
        T* m_data;
    };
    Array<const hksInstruction> instructions;
    unsigned char unknown028[0x20];
    void* m_debug;
};
class GenericChunkHeader
{
    unsigned __int64 m_flags;
};
class ChunkHeader : public GenericChunkHeader
{
    ChunkHeader* m_next;
};
struct HksClosure : public ChunkHeader
{
public:
    Method* m_method;
    HashTable* m_env;
    unsigned char m_mayHaveUpvalues;
    unsigned char unknown021[0x17];
    UpValue* m_upvalues[1];
};
class UpValue : public ChunkHeader
{
public:
    HksObject m_storage;
    HksObject* loc;
    UpValue* m_next;
};
struct HksGlobal
{
public:
    unsigned char unknown000[0x1c8];
    HksObject m_registry;
    unsigned char unknown1d8[0x5a8 - 0x1d8];
};
class CallStack
{
public:
    struct ActivationRecord
    {
        HksObject* m_base;
        const hksInstruction* m_returnAddress;
        short m_tailCallDepth;
        short m_numVarargs;
        int m_numExpectedReturns;
    };
    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const hksInstruction* m_current_lua_pc;
    const hksInstruction* m_hook_return_addr;
    int m_hook_level;

    int getLevel() const { return static_cast<int>(m_current - m_records); }
    HksClosure* hks_CallStack_getLuaFunction(lua_State*, int) const; // hkbInternal::hks::CallStack::getLuaFunction
};
struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;

    // Q14: model a counted pop using a local cursor. This updates the top once
    // and leaves the popped slots intact. Direct subtraction in the item loop
    // gives the same stack value but selects RAX instead of RCX twice.
    void pop(int count)
    {
        HksObject* cursor = top;
        for (int n = 0; n < count; ++n)
            --cursor;
        top = cursor;
    }
};
struct CallSite;

class Serializer
{
    lua_State* m_state;
    const char* (*m_reader)(lua_State*, void*, unsigned __int64*);
    int (*m_writer)(lua_State*, const void*, unsigned __int64, void*);
    void* m_readerData;
    void* m_writerData;
    unsigned __int64 m_reference;
    const char* m_buffer;
    unsigned __int64 m_bufferSize;
    unsigned __int64 m_bufferPos;

    void write(const void*, unsigned __int64);
    void persistTop();
    void persistUpValue(UpValue*);
    void persistThread();
};
}

struct lua_State : hks::ChunkHeader
{
    enum Status
    {
        NEW = 1,
        RUNNING = 2,
        YIELDED = 3,
        DEAD_ERROR = 4,
    };
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
    HksObject globals;
    HksObject m_cEnv;
    hks::CallSite* m_callsites;
    int m_numberOfCCalls;
    void* m_context;
    hks::InternString* m_name;
    lua_State* m_next;
    lua_State* m_nextStateStack;
    Status m_status;
    HksError m_error;
    unsigned char unknown0c8[0x20];
};

// @f4-second-body 0x141a56400
inline void lua_pushstring(lua_State* s, const char* str)
{
    if (str == 0)
    {
        HksObject* slot = s->m_apistack.top;
        slot->t = 0;
        s->m_apistack.top = slot + 1;
    }
    else
        hksi_lua_pushlstring(s, str, strlen(str));
}

// @f4-second-body 0x141a51320
inline void hksi_hks_obj_push(lua_State* s, const HksObject* value)
{
    HksObject* slot = s->m_apistack.top;
    *slot = *value;
    s->m_apistack.top = slot + 1;
}

#define LUA_REGISTRYINDEX (-10000)
#define LUA_ENVIRONINDEX (-10001)
#define LUA_GLOBALSINDEX (-10002)

// @f4-second-body 0x141a53f30
inline lua_State* hksi_lua_tothread(lua_State* s, int index)
{
    HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
        {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top)
                return 0;
        }
        else if (index < 0)
        {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base)
                return 0;
        }
        else
            return 0;
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->m_registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        void* env = s->m_apistack.base[-1].v.closure->m_env;
        o = &s->m_cEnv;
        s->m_cEnv.t = 5;
        s->m_cEnv.v.ptr = env;
    }
    else
    {
        const int upvalueIndex = LUA_GLOBALSINDEX - index - 1;
        hks::HksClosure* closure = s->m_apistack.base[-1].v.closure;
        o = reinterpret_cast<HksObject*>(closure) + upvalueIndex + 3;
    }
    lua_State* r;
    if ((o->t & 15) == 8)
        r = o->v.thread;
    else
        r = 0;
    return r;
}

// @f4-second-body 0x141a526e0
inline void hksi_lua_pop(lua_State* s, int count)
{
    s->m_apistack.top -= count;
}

// @f4-second-body 0x141a56110
inline void lua_pushlightuserdata(lua_State* s, void* p)
{
    HksObject* slot = s->m_apistack.top;
    slot->v.ptr = p;
    slot->t = 2;
    s->m_apistack.top = slot + 1;
}

// src: PC_PDB_2019 0x141a33e40
void hks::Serializer::persistThread()
{
    lua_State* s = m_state;
    lua_State* thread = hksi_lua_tothread(s, -1);
    if (thread == s)
        hksi_luaL_error(s, "Cannot save the current state");
    if (thread->m_status == lua_State::RUNNING)
        hksi_luaL_error(m_state, "Cannot save a running state");

    lua_pushstring(m_state, hksi_hks_getname(thread));
    persistTop();
    hksi_lua_pop(m_state, 1);

    write(&thread->m_status, 4);
    write(&thread->m_error, 4);
    write(&thread->m_numberOfCCalls, 4);

    const unsigned __int64 numStackItems = thread->m_apistack.top - thread->m_apistack.bottom;
    write(&numStackItems, 8);
    for (unsigned __int64 i = 0; i < numStackItems; ++i)
    {
        hksi_hks_obj_push(m_state, &thread->m_apistack.bottom[i]);
        persistTop();
        m_state->m_apistack.pop(1);
    }

    const int top = static_cast<int>(thread->m_apistack.top - thread->m_apistack.base);
    write(&top, 4);

    const int callstackSize = thread->m_callStack.getLevel() + 1;
    write(&callstackSize, 4);
    for (int i = 0; i <= thread->m_callStack.getLevel(); ++i)
    {
        CallStack::ActivationRecord* record = &thread->m_callStack.m_records[i];
        const hksInstruction* returnAddress = record->m_returnAddress;
        int offset;
        int base;
        if (returnAddress)
        {
            offset = static_cast<int>(returnAddress - thread->m_callStack.hks_CallStack_getLuaFunction(thread, i - 1)->m_method->instructions.m_data);
            base = static_cast<int>(record->m_base - thread->m_apistack.bottom); // Q14: keep the base calculation in both branches to preserve the instruction order.
        }
        else
        {
            offset = -1;
            base = static_cast<int>(record->m_base - thread->m_apistack.bottom);
        }
        int baseCopy = base; // Q14: write a copy so the computed base need not be address-taken.
        write(&baseCopy, 4);
        write(&offset, 4);
        write(&record->m_tailCallDepth, 2);
        write(&record->m_numVarargs, 2);
        write(&record->m_numExpectedReturns, 4);
    }

    const int fence = 0x11;
    write(&fence, 4);

    int numUpValues = 0;
    for (UpValue* uv = thread->pending; uv; uv = uv->m_next)
        ++numUpValues;
    write(&numUpValues, 4);
    for (UpValue* uv = thread->pending; uv; uv = uv->m_next)
    {
        persistUpValue(uv);
        lua_pushlightuserdata(m_state, reinterpret_cast<void*>(uv->loc - thread->m_apistack.bottom));
        persistTop();
        hksi_lua_pop(m_state, 1);
    }
    write(&fence, 4);
}
}
}   // namespace f4m_141a33e40
#pragma pop_macro("LUA_ENVIRONINDEX")
#pragma pop_macro("LUA_GLOBALSINDEX")
#pragma pop_macro("LUA_REGISTRYINDEX")

// @f4 0x141a343c0
// hkbInternal::hks::Serializer::createPersistReference   serializer.cpp:648
namespace f4m_141a343d0 {
struct Record_141a343d0 {
    uint32_t type;
    uint32_t unk04;
    uint64_t id;
};

struct Store_141a343d0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    Record_141a343d0* current;
    Record_141a343d0* limit;
};

struct Context_141a343d0 {
    Store_141a343d0* store;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t counter;
};

extern const char DAT_142df8d80[];

extern "C" void* hks_Serializer_getReference(Context_141a343d0* context);
extern "C" char* hkbInternal_hks_obj_tolstring(Store_141a343d0* store, Record_141a343d0* record, int flag);
extern "C" void hkbInternal_hksi_luaL_error(Store_141a343d0* store, const char* format, char* name);
extern "C" void hkbInternal_hks_obj_rawset(Store_141a343d0* store, Record_141a343d0* dest, Record_141a343d0* src, Record_141a343d0* srcEnd);

void hks_Serializer_createPersistReference(Context_141a343d0* context)
{
    if (hks_Serializer_getReference(context) != 0)
    {
        Store_141a343d0* store = context->store;
        Record_141a343d0* current = store->current;
        Record_141a343d0* previous = (Record_141a343d0*)((char*)current - 0x10);
        char* name = (previous < store->limit) ? 0 : hkbInternal_hks_obj_tolstring(store, previous, 0);
        hkbInternal_hksi_luaL_error(context->store, DAT_142df8d80, name);
    }

    Store_141a343d0* store = context->store;
    Record_141a343d0* current = store->current;
    current[0] = current[-1];
    store->current = current + 1;

    uint64_t counter = context->counter;
    ++counter;
    context->counter = counter;
    Store_141a343d0* store2 = context->store;
    Record_141a343d0* slot = store2->current;
    slot->id = counter;
    slot->type = 2;
    store2->current = slot + 1;

    Store_141a343d0* store3 = context->store;
    Record_141a343d0* end = store3->current;
    Record_141a343d0* limit = store3->limit;
    hkbInternal_hks_obj_rawset(store3, limit + 1, end - 2, end - 1);
    store3->current -= 2;
}
}   // namespace f4m_141a343d0

// @f4 0x141a34480
// hkbInternal::hks::Serializer::createUnpersistReference   serializer.cpp:663
namespace f4m_141a34490 {
namespace hkbInternal
{
    struct HksValue
    {
        void* p;
    };

    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct ApiStack
    {
        HksObject* top;
        HksObject* base;
    };

    struct lua_State
    {
        char pad[0x48];
        ApiStack m_apistack;
    };

    void hks_obj_rawseti(lua_State* L, const HksObject* t, int i, const HksObject* v);

    namespace hks
    {
        class Serializer
        {
        public:
            lua_State* m_state;                 // 0x00
            void* m_reader;
            void* m_writer;
            void* m_readerData;
            void* m_writerData;
            unsigned __int64 m_reference;       // 0x28
            const char* m_buffer;
            unsigned __int64 m_bufferSize;
            unsigned __int64 m_bufferPos;

            void createUnpersistReference();
        };

        // src: PC_PDB_2019 0x141a34490
        void Serializer::createUnpersistReference()
        {
            lua_State* L = m_state;
            HksObject* top = L->m_apistack.top;
            *top = top[-1];
            L->m_apistack.top = top + 1;
            unsigned __int64 ref = m_reference + 1;
            m_reference = ref;
            lua_State* L2 = m_state;
            hks_obj_rawseti(L2, L2->m_apistack.base + 1, (int)ref, L2->m_apistack.top - 1);
            L2->m_apistack.top -= 1;
        }
    }
}
}   // namespace f4m_141a34490

// @f4 0x141a34990
// hkbInternal::hks::Visitor::visit_children   heapvisitor.cpp:63
namespace f4m_141a349a0 {
namespace hkbInternal {
struct HksObject {
    unsigned t;
    union { float number; void *object; } v;
    static unsigned type(HksObject value) { return value.t & 15; }
};
namespace hks {
class StructInst;
struct HashTable {
    struct Node { HksObject m_key, m_value; };
    void *chunkHeader[2];
    uintptr_t m_meta;
    unsigned m_version, m_mask;
    Node *m_hashPart;
    HksObject *m_arrayPart;
    unsigned m_arraySize;
};
class Visitor {
    typedef void (*VisitObject)(Visitor *, HksObject &);
    struct Operations {
        void *beforeChildren[23];
        VisitObject children;
        void *beforeTarget[38];
        VisitObject target;
        void *beforePre[38];
        VisitObject pre;
        void *beforePost[38];
        VisitObject post;
    } *ops;
protected:
    template <class T> void visit_item(T *);
    __forceinline void visit_item(HksObject &item) {
        ops->target(this, item);
        ops->pre(this, item);
        ops->children(this, item);
        ops->post(this, item);
    }
    // The four indirect calls use the same visitor table, represented here by its active slots.
    void visit_children(HashTable *obj);
};

// src: PC_PDB_2019 0x141a349a0
void Visitor::visit_children(HashTable *obj) {
    for (unsigned i = 0; i < obj->m_arraySize; ++i) {
        if (HksObject::type(obj->m_arrayPart[i])) {
            HksObject key;
            key.v.number = static_cast<float>(i + 1);
            key.t = 3;
            HksObject value = obj->m_arrayPart[i];
            visit_item(key);
            visit_item(value);
        }
    }
    for (unsigned i = 0; i < obj->m_mask + 1; ++i) {
        if (HksObject::type(obj->m_hashPart[i].m_value)) {
            const HksObject &entryKey = obj->m_hashPart[i].m_key;
            HksObject key = entryKey;
            HksObject value = obj->m_hashPart[i].m_value;
            visit_item(key);
            visit_item(value);
        }
    }
    if (obj->m_meta) {
        if (obj->m_meta & 1)
            visit_item(reinterpret_cast<StructInst *>(obj->m_meta & ~uintptr_t(1)));
        else
            visit_item(reinterpret_cast<HashTable *>(obj->m_meta));
    }
}
}
}
}   // namespace f4m_141a349a0

// @f4 0x141a36d50
// hkbInternal::hks::log2ceil   table.cpp:208
namespace f4m_141a36d60 {
extern unsigned char s_log_2[];

uint32_t hkbInternal_hks_log2ceil(uint32_t value)
{
    uint32_t result = 0;
    value--;
    if (value >= 0x100)
    {
        do
        {
            value >>= 8;
            result += 8;
        } while (value >= 0x100);
    }
    return s_log_2[value] + result;
}
}   // namespace f4m_141a36d60

// @f4 0x141a36ec0
// hkbInternal::hks::HASH_HKS_REGISTER   table.cpp:297
namespace f4m_141a36ed0 {
extern "C" unsigned int hkbInternal_hks_HASH_NUMBER(float first, float second);
extern "C" unsigned int hkbInternal_hks_GENERIC_HASH(void* context, void* payload);
extern "C" unsigned int hkbInternal_hks_STRING_HASH(void* context, void* payload);

unsigned int hkbInternal_hks_HASH_HKS_REGISTER(void* context, const __m128* value)
{
    __m128 raw = _mm_loadu_ps((const float*)value);
    __m128i bits = _mm_castps_si128(raw);
    int type = _mm_cvtsi128_si32(bits) & 0xF;

    switch (type)
    {
    case 3:
        {
            float number = *(const float*)((const uint8_t*)value + 8);
            return hkbInternal_hks_HASH_NUMBER(number, number);
        }
    case 4:
        return hkbInternal_hks_STRING_HASH(context, (void*)(uintptr_t)_mm_cvtsi128_si64(_mm_srli_si128(bits, 8)));
    default:
        return hkbInternal_hks_GENERIC_HASH(context, (void*)(uintptr_t)_mm_cvtsi128_si64(_mm_srli_si128(bits, 8)));
    }
}
}   // namespace f4m_141a36ed0

// @f4 0x141a37710
// hkbInternal::hks::base_getmetatable   lib-base.cpp:180
namespace f4m_141a37720 {
namespace hkbInternal {

enum HksObjectType
{
    TANY = 0xFFFFFFFE,
    TNONE = 0xFFFFFFFF,
    TNIL = 0x0,
    TBOOLEAN = 0x1,
    TLIGHTUSERDATA = 0x2,
    TNUMBER = 0x3,
    TSTRING = 0x4,
    TTABLE = 0x5,
    TFUNCTION = 0x6,
    TUSERDATA = 0x7,
    TTHREAD = 0x8,
    TIFUNCTION = 0x9,
    TCFUNCTION = 0xA,
    TUI64 = 0xB,
    TSTRUCT = 0xC,
    NUM_TYPE_OBJECTS = 0xE
};

struct lua_State;

namespace hks {
struct cclosure;
struct HksGlobal;
struct HashTable;
struct InternString;
struct StructInst;
struct UserData;
}

union HksValue
{
    hks::cclosure *cClosure;
    hks::HashTable *table;
    hks::InternString *str;
    hks::UserData *userData;
    hks::StructInst *tstruct;
    lua_State *thread;
    void *ptr;
    float number;
    unsigned int native;
    int boolean;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {

struct ApiStack
{
    HksObject *top;
    HksObject *base;
    HksObject *alloc_top;
    HksObject *bottom;
};

struct CallStack
{
    struct ActivationRecord
    {
        HksObject *m_base;
        const void *m_returnAddress;
        __int16 m_tailCallDepth;
        __int16 m_numVarargs;
        int m_numExpectedReturns;
    };

    ActivationRecord *m_records;
    ActivationRecord *m_lastrecord;
    ActivationRecord *m_current;
    const void *m_current_lua_pc;
    const void *m_hook_return_addr;
    int m_hook_level;
};

struct GenericChunkHeader
{
    unsigned __int64 m_flags;
};

struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader *m_next;
};

}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal *m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

int hks_obj_getmetatable(lua_State *s, const HksObject *obj, HksObject *ret);
HksObject hks_obj_getfield(lua_State *s, HksObject table, HksObject key);
void luaL_checkany(lua_State *s, int narg);
void hksi_lua_pushlstring(lua_State *s, const char *str, unsigned __int64 len);

namespace hks {

// src: PC_PDB_2019 0x141a37720
int base_getmetatable(lua_State *s)
{
    luaL_checkany(s, 1);
    HksObject *base = s->m_apistack.base;
    HksObject *top = s->m_apistack.top;
    if (base < top && hks_obj_getmetatable(s, base, top))
    {
        s->m_apistack.top = top + 1;
        HksObject metatable = s->m_apistack.top[-1];
        hksi_lua_pushlstring(s, "__metatable", 11);
        HksObject value = hks_obj_getfield(s, metatable, s->m_apistack.top[-1]);
        // Q14: __restrict on the popped top pointer keeps the pop/push arithmetic in rcx
        HksObject * __restrict popped = s->m_apistack.top;
        s->m_apistack.top = popped - 1;
        HksObject *dst = s->m_apistack.top;
        *dst = value;
        s->m_apistack.top = dst + 1;
        HksObject *slot = s->m_apistack.top - 1;
        if (slot < s->m_apistack.base)
            return 1;
        if ((slot->t & 0xF) == TNIL)
        {
            s->m_apistack.top = slot;
            return 1;
        }
        return 1;
    }
    HksObject *pushed = s->m_apistack.top;
    pushed->t = TNIL;
    s->m_apistack.top = pushed + 1;
    return 1;
}

}
}
}   // namespace f4m_141a37720

// @f4 0x141a37d50
// hkbInternal::hks::base_load_reader   lib-base.cpp:329
namespace f4m_141a37d60 {
namespace hkbInternal {

struct HksObject {
	int type;
	char pad[0xc];
};

struct HksGlobal {
	char pad[0x1c8];
	HksObject registry;
};

struct lua_State {
	char pad0[0x10];
	HksGlobal* global;
	char pad1[0x30];
	HksObject* top;
	HksObject* stack;
};

struct ReaderData {
	int writeIndex;
	int readIndex;
};

void hks_obj_rawgeti(lua_State*, const HksObject*, int, HksObject*);
const char* hks_obj_tolstring(lua_State*, HksObject*, size_t*);
void hks_obj_rawseti(lua_State*, const HksObject*, int, const HksObject*);
int luaL_error(lua_State*, const char*, ...);

inline int lua_type(lua_State* L, int idx)
{
	HksObject* o = L->top + idx;
	if (o < L->stack)
		return 6;
	int t = o->type & 0xf;
	return (unsigned)(t - 9) > 1 ? t : 6;
}

inline const char* lua_tolstring(lua_State* L, int idx, size_t* len)
{
	HksObject* o = L->top + idx;
	if (o < L->stack)
		return NULL;
	return hks_obj_tolstring(L, o, len);
}

} // namespace hkbInternal

extern "C" {
void hkbInternal_luaL_checkstack(hkbInternal::lua_State*, int, const char*);
void hkbInternal_lua_call(hkbInternal::lua_State*, int, int);
}

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 0x141a37d60
const char* base_load_reader(lua_State* L, const ReaderData* data, size_t* size)
{
	hkbInternal_luaL_checkstack(L, 2, "too many nested functions");

	HksObject* top = L->top;
	hks_obj_rawgeti(L, &L->global->registry, data->readIndex, top);
	L->top = top + 1;
	hkbInternal_lua_call(L, 0, 1);

	int type = lua_type(L, -1);
	switch (type) {
	case 0:
		*size = 0;
		return NULL;
	case 4: {
		const char* str = lua_tolstring(L, -1, size);
		hks_obj_rawseti(L, &L->global->registry, data->writeIndex, L->top - 1);
		L->top -= 1;
		return str;
	}
	default:
		luaL_error(L, "reader function must return a string");
		return NULL;
	}
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a37d60

// @f4 0x141a38030
// hkbInternal::hks::base_hpairs   lib-base.cpp:455
namespace f4m_141a38040 {
namespace hkbInternal {

struct HksClosure;

union HksValue {
    HksClosure* cClosure;
    void* ptr;
    uint64_t u64;
};

struct HksObject {
    int t;
    HksValue v;
};

struct HksClosure {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    HksObject m_upvalues[1];
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
};

struct lua_State {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    ApiStack m_apistack;
};

void hksL_checktable(lua_State* s, int narg);

inline void pushobject(lua_State* s, const HksObject* obj) {
    HksObject* top = s->m_apistack.top;
    *top = *obj;
    s->m_apistack.top = top + 1;
}

inline void pushnil(lua_State* s) {
    HksObject* top = s->m_apistack.top;
    top->t = 0;
    top++;
    s->m_apistack.top = top;
    top[-1].v.ptr = 0;
}

namespace hks {

// src: PC_PDB_2019 0x141a38040
int base_hpairs(lua_State* s) {
    hksL_checktable(s, 1);
    pushobject(s, &s->m_apistack.base[-1].v.cClosure->m_upvalues[0]);
    pushobject(s, &s->m_apistack.base[0]);
    pushnil(s);
    return 3;
}

}
}
}   // namespace f4m_141a38040

// @f4 0x141a39230
// hkbInternal::hks::debug_getinfo   lib-debug.cpp:85
namespace f4m_141a39240 {
namespace hkbInternal {
struct HksObject {
    int t;
    union { void* object; float number; } v;
};
struct lua_State {
    char callState[72];
    struct ApiStack { HksObject *top, *base; } m_apistack;
};
struct lua_Debug {
    int event;
    const char *name, *namewhat, *what, *source;
    int currentline, nups, nparams, ishksfunc, linedefined, lastlinedefined;
    char short_src[512];
    int callstack_level, is_tail_call;
};

int hksi_lua_type(lua_State*, int);
lua_State* hksi_lua_tothread(lua_State*, int);
const char* luaL_optlstring(lua_State*, int, const char*, unsigned __int64*);
int hksi_lua_isnumber(lua_State*, int);
int hksi_lua_tointeger(lua_State*, int);
int lua_getstack(lua_State*, int, lua_Debug*);
int hksi_lua_isfunction(lua_State*, int);
void hksi_lua_pushvalue(lua_State*, int);
int hkss_stringPrint(char*, unsigned __int64, const char*, ...);
int lua_getinfo(lua_State*, const char*, lua_Debug*);
int luaL_error(lua_State*, const char*, ...);
int luaL_argerror(lua_State*, int, const char*);
void lua_createtable(lua_State*, int, int);
void hksi_lua_pushlstring(lua_State*, const char*, unsigned __int64);
void hksi_lua_setfield(lua_State*, int, const char*);

static inline void setTop(lua_State* s, int index) {
    if (index >= 0) {
        HksObject* end = s->m_apistack.base + index;
        for (HksObject* slot = s->m_apistack.top; slot < end; ++slot)
            slot->t = 0;
        s->m_apistack.top = end;
    } else {
        s->m_apistack.top += index + 1;
    }
}

static inline void moveResults(lua_State* from, lua_State* to, int count) {
    if (from == to) return;
    HksObject* source = from->m_apistack.top - count;
    HksObject* dest = to->m_apistack.top;
    for (ptrdiff_t i = count; i != 0; --i) *dest++ = *source++;
    to->m_apistack.top += count;
    from->m_apistack.top -= count;
}

static inline void pushNil(lua_State* s) {
    HksObject* slot = s->m_apistack.top;
    slot->t = 0;
    s->m_apistack.top = slot + 1;
}
static inline void setStringField(lua_State* s, const char* key, const char* value) {
    if (!value) pushNil(s);
    else hksi_lua_pushlstring(s, value, strlen(value));
    hksi_lua_setfield(s, -2, key);
}
static inline void setNumberField(lua_State* s, const char* key, float value) {
    HksObject* slot = s->m_apistack.top;
    slot->t = 3;
    slot->v.number = value;
    s->m_apistack.top = slot + 1;
    hksi_lua_setfield(s, -2, key);
}
}

using namespace hkbInternal;

static inline lua_State* getThread(lua_State* s, int& index) {
    lua_State* thread = s;
    index = 1;
    if (hksi_lua_type(thread, index) == 8) {
        thread = hksi_lua_tothread(thread, 1);
        index = 2;
    }
    return thread;
}

int hkbInternal_hks_debug_getinfo(lua_State* s) {
    int arg;
    lua_State* thread = getThread(s, arg);
    const char* options = luaL_optlstring(s, arg + 1, "nSluf", 0);
    setTop(s, arg);
    int previous = static_cast<int>(thread->m_apistack.top - thread->m_apistack.base);
    lua_Debug record;
    char query[16];
    if (hksi_lua_isnumber(s, arg)) {
        if (!lua_getstack(thread, hksi_lua_tointeger(s, arg), &record)) {
            pushNil(s);
            return 1;
        }
        hkss_stringPrint(query, sizeof(query), "%s", options);
    } else if (hksi_lua_isfunction(s, arg)) {
        hksi_lua_pushvalue(s, arg);
        moveResults(s, thread, 1);
        hkss_stringPrint(query, sizeof(query), ">%s", options);
    } else {
        return luaL_argerror(s, arg, "function or level expected");
    }

    for (const char* p = (query[0] == '>' ? query + 1 : query); *p; ++p) {
        switch (*p) {
        case 'L': case 'S': case 'f': case 'l': case 'n': case 'u': break;
        default: return luaL_argerror(s, arg + 2, "invalid option");
        }
    }
    if (!lua_getinfo(thread, query, &record))
        return luaL_error(s, "couldn't get debug info");
    int results = static_cast<int>(thread->m_apistack.top - thread->m_apistack.base) - previous;
    moveResults(thread, s, results);
    lua_createtable(s, 0, 0);
    for (const char* p = query; *p; ++p) {
        switch (*p) {
        case 'n':
            setStringField(s, "name", record.name);
            setStringField(s, "namewhat", record.namewhat);
            break;
        case 'S':
            setStringField(s, "source", record.source);
            setStringField(s, "short_src", record.short_src);
            setNumberField(s, "linedefined", static_cast<float>(record.linedefined));
            setNumberField(s, "lastlinedefined", static_cast<float>(record.lastlinedefined));
            setStringField(s, "what", record.what);
            break;
        case 'l': setNumberField(s, "currentline", static_cast<float>(record.currentline)); break;
        case 'u': setNumberField(s, "nups", static_cast<float>(record.nups)); break;
        case 'L': {
            HksObject* slot = s->m_apistack.top;
            *slot = slot[-2];
            s->m_apistack.top = slot + 1;
            hksi_lua_setfield(s, -2, "activelines");
            break;
        }
        case 'f':
            hksi_lua_pushvalue(s, -1 - results);
            hksi_lua_setfield(s, -2, "func");
            break;
        }
    }
    return 1;
}
}   // namespace f4m_141a39240

// @f4 0x141a39f80
// hkbInternal::hks::inspectPrintConstant   lib-debug.cpp:642
namespace f4m_141a39f90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint32_t m0;
    uint8_t pad4[0x4];
    uint64_t m8;
};

struct Object2
{
    uint64_t m8;
    uint64_t m14;
};

struct Object3
{
    uint64_t m0;
    uint64_t m8;
    uint8_t pad10[0x38];
    uint64_t m48;
    uint64_t m50;
};

struct Object4
{
    uint32_t m0;
    uint8_t pad4[0x4];
    uint32_t m8;
    uint64_t m10;
};

struct Object5
{
    uint64_t m0;
};

extern char DAT_142db89f4[];
extern char DAT_142df36e0[];

extern "C" void hkbInternal_hksi_lua_pushlstring(void*, const char*, uint64_t);
extern "C" void hkbInternal_hks_obj_tolstring(void*, void*, uint64_t*);
extern "C" void hkbInternal_hksi_lua_pushfstring(void*, const char*, ...);

void hkbInternal_hks_inspectPrintConstant(Object3* a, Object* b, uint64_t* c)
{
    uint32_t type = *(uint32_t*)b & 0xf;
    if (type == 0)
    {
        hkbInternal_hksi_lua_pushlstring(a, DAT_142df36e0, 3);
        ++*c;
        return;
    }
    if (type == 3)
    {
        uint32_t value = *(uint32_t*)((uint8_t*)b + 8);
        Object4* obj = *(Object4**)((uint8_t*)a + 0x48);
        obj->m8 = value;
        obj->m0 = 3;
        Object4* end = (Object4*)((uint8_t*)obj + 0x10);
        *(Object4**)((uint8_t*)a + 0x48) = end;
        Object4* begin = (Object4*)((uint8_t*)end - 0x10);
        if ((uint8_t*)begin >= *(uint8_t**)((uint8_t*)a + 0x50))
            hkbInternal_hks_obj_tolstring(a, begin, 0);
        ++*c;
        return;
    }
    if (type == 4)
    {
        Object2* str = *(Object2**)((uint8_t*)b + 8);
        uint64_t len = *(uint64_t*)((uint8_t*)str + 8) & 0x3fffffffffffffff;
        if (len <= 8)
        {
            hkbInternal_hksi_lua_pushfstring(a, "'%s'", (char*)b->m8 + 0x14);
            ++*c;
            return;
        }
        hkbInternal_hksi_lua_pushlstring(a, DAT_142db89f4, 1);
        ++*c;
        hkbInternal_hksi_lua_pushlstring(a, (char*)b->m8 + 0x14, 8);
        ++*c;
        hkbInternal_hksi_lua_pushlstring(a, "...'", 4);
        ++*c;
        return;
    }
    if (type == 1)
    {
        if (*(uint32_t*)((uint8_t*)b + 8) != 0)
            hkbInternal_hksi_lua_pushlstring(a, "true", 4);
        else
            hkbInternal_hksi_lua_pushlstring(a, "false", 5);
        ++*c;
        return;
    }
    if (type == 2)
    {
        hkbInternal_hksi_lua_pushfstring(a, "LightUserData: %x", *(void**)((uint8_t*)b + 8));
    }
}
}   // namespace f4m_141a39f90

// @f4 0x141a3a130
// hkbInternal::hks::inspectPrintKBx   lib-debug.cpp:708
namespace f4m_141a3a140 {
namespace hkbInternal {

struct lua_State;
const char* hksi_lua_pushfstring(lua_State* L, const char* fmt, ...);

namespace hks {

struct HksValue { uint64_t a; uint64_t b; };

struct Proto
{
    char pad00[0x30];
    HksValue* constants;        // 0x30
};

}

}

void hkbInternal_hks_inspectPrintConstant(hkbInternal::lua_State* s, hkbInternal::hks::HksValue value, uint64_t* sc);

// src: PC_PDB_2019 0x141a3a140
void hkbInternal_hks_inspectPrintKBx(hkbInternal::lua_State* s, hkbInternal::hks::Proto* m, uint32_t val, uint64_t* sc)
{
    hkbInternal::hksi_lua_pushfstring(s, ", K(%d)#", val);
    ++*sc;
    hkbInternal_hks_inspectPrintConstant(s, m->constants[val], sc);
}
}   // namespace f4m_141a3a140

// @f4 0x141a3a1a0
// hkbInternal::hks::inspectPrintRK   lib-debug.cpp:716
namespace f4m_141a3a1b0 {
namespace hkbInternal {
struct lua_State;
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
const char* hksi_lua_pushfstring(lua_State* s, const char* fmt, ...);

namespace hks {
struct HkValue { uint64_t lo; uint64_t hi; };
struct HkStack { uint8_t pad[0x30]; HkValue* values; };
}
}

extern char DAT_142ca0300[];
extern char DAT_142dfb674[];
extern char DAT_142dfb67c[];

void hkbInternal_hks_inspectPrintConstant(hkbInternal::lua_State* s, hkbInternal::hks::HkValue value, size_t* sc);

namespace hkbInternal { namespace hks {

// src: PC_PDB_2019 0x141a3a1b0
void inspectPrintRK(lua_State* s, HkStack* m, uint32_t val, size_t* sc)
{
    hksi_lua_pushlstring(s, DAT_142ca0300, 2);
    ++*sc;

    if (val >= 0x100)
    {
        hksi_lua_pushfstring(s, DAT_142dfb674, (uint8_t)val);
        ++*sc;

        hkbInternal_hks_inspectPrintConstant(s, m->values[(uint8_t)val], sc);
    }
    else
    {
        hksi_lua_pushfstring(s, DAT_142dfb67c, val);
        ++*sc;
    }
}

}}
}   // namespace f4m_141a3a1b0

// @f4 0x141a3ae20
// hkbInternal::hks::setDefaultFile   lib-io.cpp:70
namespace f4m_141a3ae30 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct lua_State;

    struct HksObject
    {
        uint32_t type;
        uint8_t unknown004[4];
        void* value;
    };

    void hks_obj_rawseti(lua_State* state, HksObject const* table, int index, HksObject const* value);
}

void hkbInternal_hks_createFileHandle(void* object, void* source, uint32_t value);

struct Allocator
{
    uint8_t unknown000[0x18];
    void* value;
};

struct Object
{
    uint8_t unknown000[0x48];
    hkbInternal::HksObject* stackTop;
    Allocator** allocators;
    uint8_t unknown058[0x80 - 0x58];
    hkbInternal::HksObject table;
};

void hkbInternal_hks_setDefaultFile(Object* object, void* source, uint32_t value, uint32_t extra)
{
    if (source != NULL)
    {
        hkbInternal_hks_createFileHandle(object, source, extra);
    }

    hkbInternal::HksObject* slot = object->stackTop;
    *slot++ = *(slot - 1);
    object->stackTop = slot;

    Allocator* allocator = object->allocators[-1];
    void* tableValue = allocator->value;
    object->table.type = 5;
    object->table.value = tableValue;

    hkbInternal::hks_obj_rawseti(
        (hkbInternal::lua_State*)object,
        &object->table,
        (int)value,
        slot - 1);

    object->stackTop -= 1;
}
}   // namespace f4m_141a3ae30

// @f4 0x141a3b2c0
// hkbInternal::hks::io_readline   lib-io.cpp:223
namespace f4m_141a3b2d0 {
namespace hkbInternal
{
union HksValue
{
    void* ptr;
    int b;
    float n;
};

struct HksObject
{
    unsigned t;
    HksValue v;
};

namespace hks
{
struct GenericChunkHeader
{
    uintptr_t flags;
};

struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader* next;
};

struct HksGlobal;

// Call stack: 0x30 bytes, not used here.
struct CallStack
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
};

struct HksFile;
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

enum { TNIL = 0 };
enum { LUAL_BUFFERSIZE = 512 };

// Size from the caller's frame; field names guessed (only the first one is used, by luaL_addsize).
struct luaL_Buffer
{
    char* p;
    uint64_t uiUnknown08;   // meaning unknown
    lua_State* L;           // guessed
    char buffer[LUAL_BUFFERSIZE];   // the line buffer handed to the reader
    uint64_t uiUnknown218;  // meaning unknown
};

void luaL_buffinit(lua_State* s, luaL_Buffer* b);                  // src: PC_PDB_2019 0x141a0f540
char* hkbInternal_luaL_prepbuffer(luaL_Buffer* b);   // luaL_prepbuffer; the stock map gives this address the name luaL_pushresult
void luaL_addsize(luaL_Buffer* b, size_t n);                       // src: PC_PDB_2019 0x141a0f260
void hkbInternal_luaL_pushresult(luaL_Buffer* b);   // luaL_pushresult (unnamed in the map)
size_t hks_obj_objlen(lua_State* s, const HksObject* o);           // src: PC_PDB_2019 0x141a0ba90

// src: PC_PDB_2019 0x141a56580 (body equal to the game out-of-line copy)
inline void lua_settop(lua_State* s, int idx)
{
    if (idx >= 0)
    {
        HksObject* newTop = s->m_apistack.base + idx;
        for (HksObject* o = s->m_apistack.top; o < newTop; o += 1)
            o->t = TNIL;
        s->m_apistack.top = newTop;
    }
    else
    {
        s->m_apistack.top += idx + 1;
    }
}

namespace hks
{
char* hkbInternal_hksf_fgets(char* buffer, int size, HksFile* f);   // reads one line from the file (fgets)

// src: PC_PDB_2019 0x141a3b2d0
int io_readline(lua_State* s, HksFile* f)
{
    luaL_Buffer b;
    luaL_buffinit(s, &b);
    char* p = hkbInternal_luaL_prepbuffer(&b);
    while (hkbInternal_hksf_fgets(p, LUAL_BUFFERSIZE, f) != 0)
    {
        size_t l = strlen(p);
        if (l >= 1 && p[l - 1] == '\n')
        {
            luaL_addsize(&b, l - 1);
            hkbInternal_luaL_pushresult(&b);
            return 0;
        }
        luaL_addsize(&b, l);
        p = hkbInternal_luaL_prepbuffer(&b);
    }
    hkbInternal_luaL_pushresult(&b);
    const HksObject* top = s->m_apistack.top - 1;
    if (top >= s->m_apistack.base && hks_obj_objlen(s, top) != 0)
        return 0;
    lua_settop(s, -2);
    HksObject* slot = (&s->m_apistack.top)[0];
    slot->t = TNIL;
    (&s->m_apistack.top)[0] = 1 + slot;
    return 1;
}
}
}
}   // namespace f4m_141a3b2d0

// @f4 0x141a3b3e0
// hkbInternal::hks::io_readnchar   lib-io.cpp:256
namespace f4m_141a3b3f0 {
// src: PC_PDB_2019 0x141a3b3f0
namespace hkbInternal {
struct lua_State;
struct HksFile;
struct luaL_Buffer { char* cursor; int level; lua_State* state; char buffer[512]; };
void luaL_buffinit(lua_State*, luaL_Buffer*);
char* hkbInternal_luaL_prepbuffer(luaL_Buffer*);
size_t hksf_fread(void*, size_t, size_t, HksFile*);
void luaL_addsize(luaL_Buffer*,size_t);
void hkbInternal_luaL_pushresult(luaL_Buffer*);
namespace hks {
void io_readnchar(lua_State* state,HksFile* file,size_t remaining) {
    size_t chunk = 512;
    size_t read;
    luaL_Buffer buffer;
    luaL_buffinit(state,&buffer);
    do {
        char* out = hkbInternal_luaL_prepbuffer(&buffer);
        chunk = chunk < remaining ? chunk : remaining;
        read = hksf_fread(out,1,chunk,file);
        luaL_addsize(&buffer,read);
        remaining -= read;
    } while (remaining && read == chunk);
    hkbInternal_luaL_pushresult(&buffer);
}
}
}
}   // namespace f4m_141a3b3f0

// @f4 0x141a3b480
// hkbInternal::hks::io_readnumber   lib-io.cpp:277
namespace f4m_141a3b490 {
struct Object;
struct Object2;

struct Object
{
    char pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    float m8; // +0x8
    uint8_t padc[4u];
    unsigned char m10; // +0x10
};

void hkbInternal_hksf_clearerr(void*) throw();
int hkbInternal_hksf_readFloat(void*, void*) throw();
void hkbInternal_hks_io_readnumber(Object* apArg1, void* apArg2)
{
    float tmp;
    hkbInternal_hksf_clearerr(apArg2);
    if (1 == hkbInternal_hksf_readFloat(apArg2, &tmp))
    {
        Object2* __restrict value = apArg1->m48;
        value->m8 = tmp;
        apArg1->m48->m0 = 3;
        apArg1->m48 = (Object2*)&value->m10;
        return;
    }
    Object2* __restrict value2 = apArg1->m48;
    apArg1->m48->m0 = 0;
    apArg1->m48 = (Object2*)&value2->m10;
    hkbInternal_hksf_clearerr(apArg2);
}
}   // namespace f4m_141a3b490

// @f4 0x141a3b500
// hkbInternal::hks::io_read_file   lib-io.cpp:295
namespace f4m_141a3b510 {
namespace hkbInternal {

struct HksFile;

struct HksObject {
    uint32_t t;
    uint32_t extra;
    uint64_t v;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
};

struct lua_State {
    uint64_t aHeader[9];
    ApiStack m_apistack;
};

void* luaL_checkudata(lua_State* s, int ud, const char* tname);
int luaL_error(lua_State* s, const char* fmt, ...);
const char* luaL_optlstring(lua_State* s, int numArg, const char* def, size_t* l);
int hksi_lua_isnumber(lua_State* s, int idx);
int hksi_lua_tointeger(lua_State* s, int idx);
int hksf_ftell(HksFile* f);
int hksf_ungetc(int c, HksFile* f);
int hksf_fgetc(HksFile* f);
size_t hks_obj_objlen(lua_State* s, const HksObject* obj);

int hkbInternal_hksf_ferror(HksFile* f);

static inline int hksi_lua_gettop(lua_State* s) {
    return static_cast<int>(s->m_apistack.top - s->m_apistack.base);
}

static inline void hksi_lua_remove(lua_State* s, int index) {
    HksObject* top = s->m_apistack.top;
    int i = index - 1 - static_cast<int>(top - s->m_apistack.base);
    for (; i < 0; ++i) {
        top[i] = top[i + 1];
    }
    s->m_apistack.top = top - 1;
}

static inline void hksi_lua_pop(lua_State* s, int n) {
    HksObject*& top = s->m_apistack.top;
    top -= n;
}

static inline void hksi_lua_pushnil(lua_State* s) {
    HksObject* top = s->m_apistack.top;
    top->t = 0;
    s->m_apistack.top = top + 1;
}

namespace hks {

void io_readnchar(lua_State* s, HksFile* f, size_t n);
void hkbInternal_hks_io_readline(lua_State* s, HksFile* f);
void hkbInternal_hks_io_readnumber(lua_State* s, HksFile* f);

// src: PC_PDB_2019 0x141a3b510
int io_read_file(lua_State* s) {
    HksFile* f = *static_cast<HksFile**>(luaL_checkudata(s, 1, "FILE*"));
    if (!f) {
        return luaL_error(s, "can't read a closed file");
    }

    hksi_lua_remove(s, 1);

    int nargs = hksi_lua_gettop(s);
    if (nargs > 0) {
        for (int i = 1; i <= nargs; ++i) {
            if (hksi_lua_isnumber(s, i)) {
                size_t n = static_cast<size_t>(static_cast<intptr_t>(hksi_lua_tointeger(s, i)));
                hksf_ungetc(hksf_ftell(f), f);
                io_readnchar(s, f, n);
                if (hksf_fgetc(f) != 0) {
                    const HksObject* topObj = s->m_apistack.top - 1;
                    if (topObj < s->m_apistack.base || hks_obj_objlen(s, topObj) == 0) {
                        hksi_lua_pop(s, 1);
                        hksi_lua_pushnil(s);
                    }
                }
            } else {
                const char* p = luaL_optlstring(s, i, "*l", 0);
                if (p[0] != '*') {
                    return luaL_error(s, "wrong argument (\"*l\", \"*a\", \"*n\", number");
                }
                if (p[1] == 'l') {
                    hkbInternal_hks_io_readline(s, f);
                } else if (p[1] == 'a') {
                    io_readnchar(s, f, static_cast<size_t>(-1));
                    if (hkbInternal_hksf_ferror(f) != 0) {
                        hksi_lua_pop(s, 1);
                        hksi_lua_pushnil(s);
                    }
                } else if (p[1] == 'n') {
                    hkbInternal_hks_io_readnumber(s, f);
                }
            }
        }
        for (int i = 1; i <= nargs; ++i) {
            hksi_lua_remove(s, 1);
        }
    } else {
        hkbInternal_hks_io_readline(s, f);
    }

    return hksi_lua_gettop(s);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a3b510

// @f4 0x141a3bb40
// hkbInternal::hks::io_input_or_output   lib-io.cpp:451
namespace f4m_141a3bb50 {
namespace hkbInternal
{
struct lua_State;
struct HksFile;

union HksValue
{
    void* ptr;
};

struct HksObject
{
    int t;
    HksValue v;
};

namespace hks
{

class GenericChunkHeader
{
    uint64_t m_flags;
};

class ChunkHeader : public GenericChunkHeader
{
    ChunkHeader* m_next;
};

struct HksGlobal;

class CallStack
{
    struct ActivationRecord;
    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const void* m_current_lua_pc;
    const void* m_hook_return_addr;
    int m_hook_level;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

void* getDefaultFile(lua_State* s, int index);
}

struct lua_State : public hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

static_assert(sizeof(HksObject) == 16, "HksObject size");
static_assert(offsetof(lua_State, m_apistack) == 0x48, "API stack");
static_assert(offsetof(hks::ApiStack, base) == 8, "API stack base");

typedef void* (*lua_Alloc)(void* ud, void* ptr, size_t osize, size_t nsize);

lua_Alloc lua_getallocf(lua_State* s, void** allocatorUD);
const char* hks_obj_tolstring(lua_State* L, HksObject* obj, size_t* len);
HksFile* hksf_fopen(const char* filename, const char* mode, lua_Alloc alloc, void* ud);
void* luaL_checkudata(lua_State* L, int narg, const char* tname);
int luaL_error(lua_State* L, const char* fmt, ...);

// src: PC_PDB_2019 hks::pushstrerror
void hkbInternal_hks_pushstrerror(lua_State* L, const char* filename);

// src: PC_PDB_2019 hks::setDefaultFile
void hkbInternal_hks_setDefaultFile(lua_State* L, HksFile* file, int index, bool isStandardFile);

namespace hks
{
// Only nonnegative stack sizes are needed here.
inline void lua_settop(lua_State* s, int count)
{
    HksObject* value = s->m_apistack.top;
    HksObject* newTop = s->m_apistack.base + count;
    for (; value < newTop; ++value)
        value->t = 0;
    s->m_apistack.top = newTop;
}

// src: PC_PDB_2019 0x141a3bb50
int io_input_or_output(lua_State* s, int index, const char* mode)
{
    ApiStack& stack = s->m_apistack;
    HksObject* base = stack.base;

    // Q14: Keep the count, type check and filename lookup as separate
    // read-only views of the stack bound, all before the allocator call.
    int argumentCount;
    {
        HksObject* const* __restrict limit = &s->m_apistack.top;
        argumentCount = static_cast<int>(*limit - base);
    }
    if (argumentCount == 0)
    {
        getDefaultFile(s, index);
        return 1;
    }

    enum { NUMBER = 3, STRING = 4 };
    HksObject* __restrict typeLimit;
    {
        const ApiStack* __restrict api = &stack;
        typeLimit = api->top;
    }
    if (base < typeLimit &&
        ((base->t & 15) == STRING || (base->t & 15) == NUMBER))
    {
        HksObject* filenameLimit;
        {
            HksObject* const* __restrict limit = &stack.top;
            filenameLimit = *limit;
        }
        void* allocatorUD;
        lua_Alloc allocator = lua_getallocf(s, &allocatorUD);
        const char* filename = base >= filenameLimit
            ? 0 : hks_obj_tolstring(s, base, 0);
        HksFile* file = hksf_fopen(filename, mode, allocator, allocatorUD);
        if (file == 0)
        {
            hkbInternal_hks_pushstrerror(s, filename);
            HksObject* errorObject = s->m_apistack.top - 2;
            const char* error = errorObject >= s->m_apistack.base
                ? hks_obj_tolstring(s, errorObject, 0) : 0;
            return luaL_error(s, error);
        }

        lua_settop(s, 0);
        hkbInternal_hks_setDefaultFile(s, file, index, 0);
        return 1;
    }

    if (luaL_checkudata(s, 1, "FILE*"))
    {
        hkbInternal_hks_setDefaultFile(s, 0, index, 0);
        lua_settop(s, 1);
        return 1;
    }

    lua_settop(s, 0);
    return luaL_error(s, "wrong # 1 argument (file handle or filename");
}
}
}

static_assert(offsetof(hkbInternal::HksObject, t) == 0, "tag");
static_assert(offsetof(hkbInternal::HksObject, v) == 8, "payload");
static_assert(offsetof(hkbInternal::hks::ApiStack, top) == 0, "stack top");
static_assert(sizeof(hkbInternal::hks::ApiStack) == 0x20, "stack bounds");
}   // namespace f4m_141a3bb50

// @f4 0x141a3bd30
// hkbInternal::hks::io_type   lib-io.cpp:501
namespace f4m_141a3bd40 {
namespace hkbInternal
{
// src: PDB 1.10.155 (object types and layout)
enum HksObjectType
{
    TNIL = 0,
    TLIGHTUSERDATA = 2,
    TUSERDATA = 7
};

namespace hks
{
struct HksGlobal;
struct HashTable;
struct Metatable;

class GenericChunkHeader
{
public:
    uint64_t m_flags;
};

class ChunkHeader : public GenericChunkHeader
{
public:
    ChunkHeader* m_next;
};

struct UserData : ChunkHeader
{
    HashTable* m_env;
    Metatable* m_meta;
    FILE* m_data; // src: reasoned from the file handle in userdata
};
}

union HksValue
{
    void* ptr;
    hks::UserData* userData;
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
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    // src: reasoned from the observed stack offset, intervening members unresolved
    uint64_t unknownStateSlotA;
    uint64_t unknownStateSlotB;
    uint64_t unknownStateSlotC;
    uint64_t unknownStateSlotD;
    uint64_t unknownStateSlotE;
    uint64_t unknownStateSlotF;
    hks::ApiStack m_apistack;
};

// src: PC_PDB_2019 0x141a0f5e0
void luaL_checkany(lua_State* s, int index);
// src: PC_PDB_2019 0x141a0fb10
void luaL_getmetatable(lua_State* s, const char* name);
// src: PC_PDB_2019 0x141a0b410
int hks_obj_getmetatable(lua_State* s, const HksObject* object, HksObject* result);
// src: PC_PDB_2019 0x141a0b2a0
int hks_obj_rawequal(lua_State* s, const HksObject* left, const HksObject* right);
// src: PC_PDB_2019 0x141a52750
void hksi_lua_pushlstring(lua_State* s, const char* text, size_t length);

// src: PC_PDB_2019 0x141a511f0
inline void* hks_obj_touserdata(const HksObject* object)
{
    unsigned int type = object->t & 0xf;
    if (type == TUSERDATA)
        return &object->v.userData->m_data;
    if (type == TLIGHTUSERDATA)
        return object->v.ptr;
    return 0;
}

// src: PC_PDB_2019 0x141a53ff0
inline void* hksi_lua_touserdata(lua_State* s, int index)
{
    const HksObject* object = s->m_apistack.base + (index - 1);
    if (object >= s->m_apistack.top)
        return 0;
    return hks_obj_touserdata(object);
}

namespace hks
{
// src: PC_PDB_2019 0x141a3bd40
int io_type(lua_State* s)
{
    luaL_checkany(s, 1);
    FILE** file = static_cast<FILE**>(hksi_lua_touserdata(s, 1));

    luaL_getmetatable(s, "FILE*");
    if (file)
    {
        const HksObject* object = s->m_apistack.base;
        HksObject* top = s->m_apistack.top;
        if (object < top && hks_obj_getmetatable(s, object, top))
        {
            HksObject* base = s->m_apistack.base;
            s->m_apistack.top = ++top;

            const HksObject* objectMetatable = top - 1;
            int missingObjectMetatable;
            if (objectMetatable >= base)
                missingObjectMetatable = 0;
            else
            {
                missingObjectMetatable = 1;
                objectMetatable = 0;
            }

            const HksObject* fileMetatable = top - 2;
            int missingFileMetatable;
            if (fileMetatable >= base)
                missingFileMetatable = 0;
            else
            {
                missingFileMetatable = 1;
                fileMetatable = 0;
            }

            if (!missingObjectMetatable && !missingFileMetatable &&
                hks_obj_rawequal(s, objectMetatable, fileMetatable))
            {
                for (; top < base; ++top)
                    top->t = TNIL;
                s->m_apistack.top = base;

                if (*file == 0)
                    hksi_lua_pushlstring(s, "closed file", sizeof("closed file") - 1);
                else
                    hksi_lua_pushlstring(s, "file", sizeof("file") - 1);
                return 1;
            }
        }
    }

    HksObject* top = s->m_apistack.top;
    HksObject* base = s->m_apistack.base;
    for (; top < base; ++top)
        top->t = TNIL;
    base->t = TNIL;
    s->m_apistack.top = base + 1;
    return 1;
}
}
}
}   // namespace f4m_141a3bd40

// @f4 0x141a3d420
// hkbInternal::hks::gettimetablefield   lib-os.cpp:357
namespace f4m_141a3d430 {
namespace hkbInternal
{

// src: Reasoned layout from the script object tag and value.
enum HksObjectType : uint32_t
{
    HKS_TNIL = 0,
    HKS_TYPE_MASK = 0xf
};

struct HksObject
{
    HksObjectType type;
    union
    {
        float number;
        void* pointer;
    } value;
};

namespace hks
{

// src: Reasoned layouts for the script state's allocation header and stacks.
struct ChunkHeader
{
    uint32_t flags;
    uint32_t size;
    ChunkHeader* next;
};

struct HksGlobal;
struct hksInstruction;

class CallStack
{
    struct ActivationRecord;

    ActivationRecord* records;
    ActivationRecord* lastRecord;
    ActivationRecord* current;
    const hksInstruction* currentLuaPC;
    const hksInstruction* hookReturnAddress;
    int hookLevel;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* allocTop;
    HksObject* bottom;

    HksObject* adjustTop(ptrdiff_t offset)
    {
        return top += offset;
    }

    void pushAt(HksObject* slot, const HksObject& value)
    {
        *slot++ = value;
        top = slot;
    }
};

}

struct lua_State
{
    hks::ChunkHeader chunkHeader;
    hks::HksGlobal* global;
    hks::CallStack callStack;
    hks::ApiStack apiStack;
};

static_assert(sizeof(HksObject) == 0x10, "Script stack entry size");
static_assert(offsetof(lua_State, apiStack) == 0x48, "Script API stack offset");

// src: PC_PDB_2019 0x141a52750
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t length);
// src: PC_PDB_2019 0x141a0b680
HksObject hks_obj_getfield(lua_State* s, HksObject table, HksObject key);
// src: PC_PDB_2019 0x141a0ac20
int hks_obj_isnumber(lua_State* s, const HksObject* object);
// src: PC_PDB_2019 0x141a0ace0
float hks_obj_tonumber(lua_State* s, const HksObject* object);
// src: PC_PDB_2019 0x141a0f9b0
int luaL_error(lua_State* s, const char* format, ...);

namespace hks
{

// src: Reasoned names for the script API's stack operations.
// Q14: Keep the availability predicate separate from the numeric check.
inline bool hasValueOnTop(lua_State* s)
{
    const HksObject* top = s->apiStack.top - 1;
    return top >= s->apiStack.base && (top->type & HKS_TYPE_MASK) != HKS_TNIL;
}

inline int isNumberOnTop(lua_State* s)
{
    const HksObject* top = s->apiStack.top - 1;
    if (!hasValueOnTop(s))
        return 0;
    return top >= s->apiStack.base ? hks_obj_isnumber(s, top) : 0;
}

inline float toNumberOnTop(lua_State* s)
{
    HksObject* top = s->apiStack.top - 1;
    if (top < s->apiStack.base)
        return 0.0f;
    return hks_obj_tonumber(s, top);
}

// src: PC_PDB_2019 0x141a3d430
int gettimetablefield(lua_State* s, const char* k, int optional, int defau)
{
    HksObject table = *s->apiStack.base;
    if (k == nullptr)
    {
        HksObject* top = s->apiStack.top;
        (top++)->type = HKS_TNIL;
        s->apiStack.top = top;
    }
    else
    {
        hksi_lua_pushlstring(s, k, strlen(k));
    }

    HksObject key = s->apiStack.top[-1];
    HksObject field = hks_obj_getfield(s, table, key);
    s->apiStack.pushAt(s->apiStack.adjustTop(-1), field);

    if (!optional && !isNumberOnTop(s))
        return luaL_error(s, "%s must be in the table", k);

    if (isNumberOnTop(s))
        defau = static_cast<int>(toNumberOnTop(s));
    --s->apiStack.top;
    return defau;
}

}
}
}   // namespace f4m_141a3d430

// @f4 0x141a3d570
// hkbInternal::hks::os_time   lib-os.cpp:377
namespace f4m_141a3d580 {
namespace hkbInternal {
struct HksObject {
  int type;
  union {
    void *pointer;
    float number;
    int boolean;
  } value;
  int truth() const {
    unsigned t = type & 15;
    return t && (t != 1 || value.boolean != 0);
  }
};
struct lua_State {
  char stateHeader[0x48];
  HksObject *top;
  HksObject *base;
  int truth(int index) {
    HksObject *p = top + index;
    if (p < base)
      return 0;
    return p->truth();
  }
};
void hksL_checktable(lua_State *, int);
void hksi_lua_pushlstring(lua_State *, const char *, size_t);
HksObject hks_obj_getfield(lua_State *, HksObject, HksObject);
int luaL_error(lua_State *, const char *, ...);
} // namespace hkbInternal
using namespace hkbInternal;
extern int hkbInternal_hks_gettimetablefield(lua_State *, const char *, int, int);

namespace hkbInternal {
namespace hks {
// src: PC_PDB_2019 0x141a3d580
int os_time(lua_State *s) {
  __time64_t result;
  if (static_cast<int>(s->top - s->base) == 0) {
    result = _time64(0);
  } else {
    struct tm time;
    hksL_checktable(s, 1);
    time.tm_year = hkbInternal_hks_gettimetablefield(s, "year", 0, 0) - 1900;
    time.tm_mon = hkbInternal_hks_gettimetablefield(s, "month", 0, 0) - 1;
    time.tm_mday = hkbInternal_hks_gettimetablefield(s, "day", 0, 0);
    time.tm_hour = hkbInternal_hks_gettimetablefield(s, "hour", 1, 0);
    time.tm_min = hkbInternal_hks_gettimetablefield(s, "min", 1, 0);
    time.tm_sec = hkbInternal_hks_gettimetablefield(s, "sec", 1, 0);
    HksObject table = *s->base;
    hksi_lua_pushlstring(s, "isdst", 5);
    HksObject field = hks_obj_getfield(s, table, s->top[-1]);
    HksObject *out = s->top;
    s->top = out - 1;
    out--;
    *out++ = field;
    s->top = out;
    HksObject *slot = s->top - 1;
    if (slot >= s->base && !(slot->type & 15))
      time.tm_isdst = -1;
    else
      time.tm_isdst = s->truth(-1);
    s->top = slot;
    result = _mktime64(&time);
    if (result == -1)
      return luaL_error(s,
                        "error in getting time for year(%d), month(%d), "
                        "day(%d), hours(%d), minute(%d), and second(%d)",
                        time.tm_year, time.tm_mon, time.tm_mday, time.tm_hour,
                        time.tm_min, time.tm_sec);
  }
  HksObject *out = s->top;
  out->type = 3;
  out->value.number = static_cast<float>(static_cast<int>(result));
  s->top = out + 1;
  return 1;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a3d580

// @f4 0x141a3d820
// hkbInternal::hks::os_setlocale   lib-os.cpp:422
namespace f4m_141a3d830 {
// src: PC_PDB_2019 0x141a3d830, hkbScriptInternal.obj
// ref: Lua 5.1.5 loslib.c os_setlocale (MIT), adapted for Havok Script (hkbInternal::hks)

namespace hkbInternal {

union HksValue
{
	void* ptr;
	float number;
	int boolean;
};

struct HksObject
{
	unsigned int t;
	HksValue v;
};

namespace hks {
struct ApiStack
{
	HksObject* top;
	HksObject* base;
	HksObject* __restrict alloc_top;
	HksObject* bottom;
};
}

struct lua_State
{
	char pad[0x48];
	hks::ApiStack m_apistack;
};

int luaL_checkoption(lua_State* s, int narg, char const * def, char const * const * const lst);
void luaL_checkany(lua_State* s, int narg);
int luaL_typerror(lua_State* s, int narg, const char* tname);
const char* hks_obj_tolstring(lua_State* s, HksObject* o, size_t* len);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

__forceinline const char* lua_tolstring(lua_State* s, int narg)
{
	HksObject* o = s->m_apistack.base + (narg - 1);
	if (o >= s->m_apistack.top)
	{
		return NULL;
	}
	return hks_obj_tolstring(s, o, NULL);
}

__forceinline const char* luaL_checkstring(lua_State* s, int narg)
{
	HksObject* o = s->m_apistack.base + (narg - 1);
	if (o >= s->m_apistack.top || ((o->t & 0xf) - 3u) > 1u)
	{
		luaL_typerror(s, narg, "string or nil");
		return NULL;
	}
	return lua_tolstring(s, narg);
}

__forceinline const char* luaL_optstring(lua_State* s, int narg, const char* def)
{
	if ((int)(s->m_apistack.top - s->m_apistack.base) == 0)
	{
		HksObject* t = s->m_apistack.top;
		t->t = 0;
		s->m_apistack.top = t + 1;
	}
	luaL_checkany(s, narg);
	HksObject* o = s->m_apistack.base + (narg - 1);
	if (o >= s->m_apistack.top)
	{
		luaL_typerror(s, narg, "string or nil");
		return def;
	}
	if ((o->t & 0xf) == 0)
	{
		return def;
	}
	return luaL_checkstring(s, narg);
}

}

extern "C" __declspec(dllimport) char* setlocale(int category, const char* locale);
extern char const * const s_os_setlocale_categorynames[];
extern const int s_os_setlocale_categories[];

namespace hkbInternal { namespace hks {

// src: PC_PDB_2019 0x141a3d830 hkbInternal::hks::os_setlocale
int os_setlocale(lua_State* s)
{
	const char* locale = NULL;
	int op = luaL_checkoption(s, 2, "all", s_os_setlocale_categorynames);
	locale = luaL_optstring(s, 1, locale);

	HksObject* t = s->m_apistack.top;
	HksObject* newTop = s->m_apistack.base;
	while (t < newTop)
	{
		t->t = 0;
		++t;
	}
	s->m_apistack.top = newTop;

	const char* res = setlocale(s_os_setlocale_categories[op], locale);
	if (res == NULL)
	{
		HksObject* t2 = s->m_apistack.top;
		t2->t = 0;
		s->m_apistack.top = t2 + 1;
	}
	else
	{
		hksi_lua_pushlstring(s, res, strlen(res));
	}
	return 1;
}

}}
}   // namespace f4m_141a3d830

// @f4 0x141a3d960
// hkbInternal::hks::getPathString   lib-package.cpp:26
namespace f4m_141a3d970 {
// Havok Script (hks) stack layouts as in the submitted siblings 0x141a3db00 / 0x141a3d580.
namespace hkbInternal {
struct HksObject {
    int t;
    union {
        void* pointer;
        double number;
        unsigned __int64 bits;
    } v;
};
struct lua_State {
    char stateHeader[72];
    HksObject *top, *base;
    char stackBounds[24];
    HksObject globals;   // 0x70
};
const char* luaL_checklstring(lua_State*, int, unsigned __int64*);
void hksi_lua_pushlstring(lua_State*, const char*, unsigned __int64);
HksObject hks_obj_getfield(lua_State*, HksObject, HksObject);
int luaL_error(lua_State*, const char*, ...);
}
using namespace hkbInternal;

// No PDB facts for this address: the package field reader of the hks package library (loadlib), written under its
// address name. The game inlines the hks getfield / type / pushstring / pop macros, so they are written out here.
const char* hkbInternal_hks_getPathString(lua_State* s, const char* fieldname)
{
    HksObject globals = s->globals;
    hksi_lua_pushlstring(s, "package", 7);
    {
        HksObject value = hks_obj_getfield(s, globals, s->top[-1]);
        HksObject* out = s->top;
        s->top = out - 1;
        out--;
        *out++ = value;
        s->top = out;
    }
    if (!(s->top - 1 >= s->base && ((s->top[-1].t & 15) == 5 || (s->top[-1].t & 15) == 12)))
        luaL_error(s, "global 'package' should be a table");
    HksObject package = s->top[-1];
    if (!fieldname) {
        HksObject* out = s->top;
        out->t = 0;
        s->top = out + 1;
    } else
        hksi_lua_pushlstring(s, fieldname, strlen(fieldname));
    {
        HksObject value = hks_obj_getfield(s, package, s->top[-1]);
        HksObject* out = s->top;
        s->top = out - 1;
        out--;
        *out++ = value;
        s->top = out;
    }
    const char* path = luaL_checklstring(s, -1, 0);
    s->top -= 2;
    return path;
}
}   // namespace f4m_141a3d970

// @f4 0x141a3daa0
// hkbInternal::hks::fileExist   lib-package.cpp:39
namespace f4m_141a3dab0 {
extern char DAT_142c4bf28;

void* hkbInternal_lua_getallocf(void* context, void** outValue);
void* hkbInternal_hksf_fopen(void* owner, void* registry, void* value, void* local);
void hkbInternal_hksf_fclose(void* object, bool flag);

int hkbInternal_hks_fileExist(void* context, void* owner)
{
    void* local;
    void* value = hkbInternal_lua_getallocf(context, &local);
    void* object = hkbInternal_hksf_fopen(owner, &DAT_142c4bf28, value, local);
    if (object != 0) {
        hkbInternal_hksf_fclose(object, true);
        return 1;
    }
    return 0;
}
}   // namespace f4m_141a3dab0

// @f4 0x141a3daf0
// hkbInternal::hks::preloader   lib-package.cpp:56
namespace f4m_141a3db00 {
namespace hkbInternal {
struct HksObject {
  int t;
  union {
    void *pointer;
    double number;
    unsigned __int64 bits;
  } v;
};
struct lua_State {
  char stateHeader[72];
  HksObject *top, *base;
  char stackBounds[24];
  HksObject globals;
};
const char *luaL_checklstring(lua_State *, int, unsigned __int64 *);
void hksi_lua_pushlstring(lua_State *, const char *, unsigned __int64);
HksObject hks_obj_getfield(lua_State *, HksObject, HksObject);
int luaL_error(lua_State *, const char *, ...);
void luaL_argcheck(lua_State *, int, int, const char *);
inline void getField(lua_State *s, HksObject table, const char *key) {
  if (!key) {
    HksObject *out = s->top;
    out->t = 0;
    s->top = out + 1;
  } else
    hksi_lua_pushlstring(s, key, strlen(key));
  HksObject value = hks_obj_getfield(s, table, s->top[-1]);
  HksObject *out = s->top;
  s->top = out - 1;
  out--;
  *out++ = value;
  s->top = out;
}
inline int type(lua_State *s) {
  return s->top - 1 >= s->base ? (s->top[-1].t & 15) : -1;
}
inline void removeSecond(lua_State *s) {
  HksObject *top = s->top;
  HksObject *item = top - 2;
  for (int i = 0; i < 2; ++i, ++item)
    *item = item[1];
  s->top = top - 1;
}
namespace hks {
// src: PC_PDB_2019 0x141a3db00
int preloader(lua_State *s) {
  const char *name = luaL_checklstring(s, 1, 0);
  getField(s, s->globals, "package");
  int t = type(s);
  if (t != 5 && t != 12)
    luaL_error(s, "global 'package' should be a table");
  getField(s, s->top[-1], "preload");
  t = type(s);
  if (t != 5 && t != 12)
    luaL_error(s, "'package.preload' must be a table");
  getField(s, s->top[-1], name);
  if (s->top - 1 >= s->base && !(s->top[-1].t & 15)) {
    s->top -= 3;
    return 0;
  }
  removeSecond(s);
  removeSecond(s);
  int callable = false;
  HksObject *function = s->top - 1;
  if (function >= s->base) {
    unsigned kind = function->t & 15u;
    callable = (kind - 9 <= 1);
  }
  luaL_argcheck(s, callable, 1, "preloader expects a function");
  return 1;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a3db00

// @f4 0x141a3dd70
// hkbInternal::hks::getNextFile   lib-package.cpp:84
namespace f4m_141a3dd80 {
// src: PC_PDB_2019 0x141a3dd80
namespace hkbInternal {
namespace hks {

size_t getNextFile(const char* sPath, char* buff, const char* name, size_t index)
{
    size_t nameLen = strlen(name);
    size_t pathLen = strlen(sPath);
    if (index >= pathLen)
    {
        return (size_t)-1;
    }

    const char* start = sPath + index;
    while (*start == ';' || *start == ' ' || *start == '\t' || *start == '\n' || *start == '\r')
    {
        ++start;
    }

    const char* p = start;
    while (*p != '\0' && *p != '?')
    {
        if (*p == ';')
        {
            size_t len = p - start;
            memcpy(buff, start, len);
            buff[len] = '\0';
            return p - sPath;
        }
        ++p;
    }

    size_t len = p - start;
    memcpy(buff, start, len);
    buff += len;
    memcpy(buff, name, nameLen);
    buff += nameLen;
    *buff = '\0';

    if (*p != '\0')
    {
        ++p;
        start = p;
        while (*p != '\0' && *p != ';')
        {
            ++p;
        }
        size_t tailLen = p - start;
        memcpy(buff, start, tailLen);
        buff[tailLen] = '\0';
    }

    return p - sPath;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a3dd80

// @f4 0x141a3dea0
// hkbInternal::hks::load_dll   lib-package.cpp:144
namespace f4m_141a3deb0 {
extern "C" __declspec(dllimport) void* __stdcall LoadLibraryA(const char* lpLibFileName);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void* hModule, const char* lpProcName);

namespace hkbInternal {
struct lua_State;
void hks_pushcclosure(lua_State* L, int (*fn)(lua_State*), int n, const char* name, int a, int b);

namespace hks {
// src: PC_PDB_2019 0x141a3deb0
int load_dll(lua_State* s, const char* filename, const char* func_name);
}
}

int hkbInternal::hks::load_dll(lua_State* s, const char* filename, const char* func_name)
{
    void* dll = LoadLibraryA(filename);
    if (dll)
    {
        void* func = GetProcAddress(dll, func_name);
        if (func)
        {
            hks_pushcclosure(s, (int (*)(lua_State*))func, 0, func_name, 0, 0);
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141a3deb0

// @f4 0x141a3df10
// hkbInternal::hks::vm_loader   lib-package.cpp:175
namespace f4m_141a3df20 {
// src: PC_PDB_2019 0x141a3df20
// hkbInternal::hks::vm_loader (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp): the package loader that looks
// the module name up along package.path and loads the first file found.

namespace hkbInternal
{
    struct HksObject
    {
        unsigned int t;
        void* v;
    };

    // src: PC_PDB_2019 (hks::ApiStack)
    struct ApiStack
    {
        HksObject* top;         // 00
        HksObject* base;        // 08
        HksObject* alloc_top;   // 10
        HksObject* bottom;      // 18
    };

    // src: PC_PDB_2019 (lua_State, reduced)
    struct lua_State
    {
        void* m_header[2];      // 00 (ChunkHeader)
        void* m_global;         // 10
        void* m_callStack[6];   // 18 (hks::CallStack)
        ApiStack m_apistack;    // 48
    };

    const char* luaL_checklstring(lua_State* s, int narg, size_t* len);
    int hkbInternal_luaL_loadfile(lua_State* s, const char* filename);   // hksi_luaL_loadstring (static in its unit)
    void replace_with_slash(char* str, char from, char to);

namespace hks
{
    extern const char DAT_142dfbb00[];   // "path"

    // Static helpers of this unit (hks::getPathString, hks::fileExist, hks::getNextFile).
    const char* hkbInternal_hks_getPathString(lua_State* s, const char* fieldName);
    int hkbInternal_hks_fileExist(lua_State* s, const char* filename);
    __int64 hkbInternal_hks_getNextFile(const char* path, char* filename, const char* name, __int64 pos);

    // src: PC_PDB_2019 0x141a3df20
    int vm_loader(lua_State* s)
    {
        char pname[256];
        char filename[256];
        const char* name = luaL_checklstring(s, 1, 0);
        const char* path = hkbInternal_hks_getPathString(s, DAT_142dfbb00);
        memcpy(pname, name, strlen(name) + 1);
        replace_with_slash(pname, '.', '\\');
        for (__int64 pos = hkbInternal_hks_getNextFile(path, filename, pname, 0); pos != -1; pos = hkbInternal_hks_getNextFile(path, filename, pname, pos))
        {
            if (hkbInternal_hks_fileExist(s, filename))
            {
                if (hkbInternal_luaL_loadfile(s, filename))
                {
                    --s->m_apistack.top;
                    return 0;
                }
                return 1;
            }
        }
        return 0;
    }
}
}
}   // namespace f4m_141a3df20

// @f4 0x141a3e010
// hkbInternal::hks::createFunctionName   lib-package.cpp:211
namespace f4m_141a3e020 {
extern char* (__cdecl* imp_strchr)(const char* s, int c);
extern const char DAT_142dfbb08[];
extern const char DAT_142c57a60[];

int hkbInternal_hkss_stringPrint(void* buf, int size, const char* fmt, const char* prefix, const char* name);
void hkbInternal_replace_with_slash(void* buf, char from, char to);

void hkbInternal_hks_createFunctionName(void* buf, const char* name)
{
    const char* base = name;
    const char* dot = imp_strchr(name, 0x2d);
    if (dot != 0)
        base = dot + 1;

    hkbInternal_hkss_stringPrint(buf, 0x100, DAT_142c57a60, DAT_142dfbb08, base);
    hkbInternal_replace_with_slash(buf, '.', '_');
}
}   // namespace f4m_141a3e020

// @f4 0x141a3e080
// hkbInternal::hks::general_c_loader   lib-package.cpp:222
namespace f4m_141a3e090 {
extern uint64_t hkbInternal_hks_getNextFile(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t hkbInternal_hks_load_dll(uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_createFunctionName(uint64_t);

uint64_t hkbInternal_hks_general_c_loader(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  int value1;
  int64_t value2;
  uint8_t buffer208 [256];
  uint8_t buffer108 [256];

  hkbInternal_hks_createFunctionName((uint64_t)(buffer108));
  value2 = hkbInternal_hks_getNextFile((uint64_t)(argument4), (uint64_t)(buffer208), (uint64_t)(argument3), (uint64_t)(0));
  while( true ) {
    if (value2 == -1) {
      return 0;
    }
    value1 = (int)hkbInternal_hks_load_dll((uint64_t)(argument1), (uint64_t)(buffer208), (uint64_t)(buffer108));
    if (value1 != 0) break;
    value2 = hkbInternal_hks_getNextFile((uint64_t)(argument4), (uint64_t)(buffer208), (uint64_t)(argument3), (uint64_t)(value2));
  }
  return 1;
}
}   // namespace f4m_141a3e090

// @f4 0x141a3e130
// hkbInternal::hks::c_loader   lib-package.cpp:243
namespace f4m_141a3e140 {
namespace hkbInternal {

struct lua_State;

const char* luaL_checklstring(lua_State* L, int narg, size_t* len);
void replace_with_slash(char* path, char from, char to);

namespace hks {

const char* hkbInternal_hks_getPathString(lua_State* s, const char* name);
int hkbInternal_hks_general_c_loader(lua_State* s, const char* name, const char* filename, const char* path);

// src: PC_PDB_2019 0x141a3e140
int c_loader(lua_State* s)
{
    const char* pname = luaL_checklstring(s, 1, 0);
    const char* cpath = hkbInternal_hks_getPathString(s, "cpath");
    char filename[0x100];
    memcpy(filename, pname, strlen(pname) + 1);
    replace_with_slash(filename, '.', 0x5c);
    return hkbInternal_hks_general_c_loader(s, pname, filename, cpath);
}

}}
}   // namespace f4m_141a3e140

// @f4 0x141a3e1d0
// hkbInternal::hks::all_in_one_name   lib-package.cpp:254
namespace f4m_141a3e1e0 {
void hkbInternal_hks_all_in_one_name(char* destination, char* source)
{
    char* dot = strchr(source, '.');
    size_t length;
    if (dot != 0) {
        length = dot - source;
    } else {
        length = strlen(source);
    }
    memcpy(destination, source, length);
    destination[length] = 0;
}
}   // namespace f4m_141a3e1e0

// @f4 0x141a3e240
// hkbInternal::hks::all_in_one_loader   lib-package.cpp:262
namespace f4m_141a3e250 {
namespace hkbInternal {
    struct lua_State;
}

void* hkbInternal_hks_getPathString(hkbInternal::lua_State*, char*);  // hkbInternal::hks::getPathString (src: PDB 1.10.155)
int hkbInternal_hks_general_c_loader(hkbInternal::lua_State*, const char*, uint8_t*, void*);  // hkbInternal::hks::general_c_loader (src: PDB 1.10.155)
void hkbInternal_hks_all_in_one_name(uint8_t*, const char*);  // hkbInternal::hks::all_in_one_name (src: PDB 1.10.155)

namespace hkbInternal { namespace hks {
    int all_in_one_loader(hkbInternal::lua_State*);
}}

namespace hkbInternal {
    // src: PC_PDB_2019 0x141a0f680
    const char* luaL_checklstring(hkbInternal::lua_State*, int, unsigned __int64*);
}

// src: PDB 1.10.155 (function name, parameter names)
int hkbInternal::hks::all_in_one_loader(hkbInternal::lua_State* s)
{
    int value;
    const char* object;
    void* entry;
    uint8_t count[256];

    object = hkbInternal::luaL_checklstring(s, 1, NULL);
    entry = hkbInternal_hks_getPathString(s, "cpath");
    hkbInternal_hks_all_in_one_name(count, object);
    value = hkbInternal_hks_general_c_loader(s, object, count, entry);
    return value;
}
}   // namespace f4m_141a3e250

// @f4 0x141a3e2c0
// hkbInternal::hks::findloader   lib-package.cpp:272
#pragma push_macro("DAT_142c4bb83")
#pragma push_macro("DAT_142dfbb20")
namespace f4m_141a3e2d0 {
namespace hkbInternal {

struct HksObject {
    unsigned int t;
    unsigned int pad;
    long long v;
};

namespace hks {
struct ApiStack {
    HksObject* m_top;
    HksObject* m_bottom;
    HksObject* m_max;
    HksObject* m_base;
};
}

struct lua_State {
    char m_header[0x18];
    char m_callStack[0x48 - 0x18];
    hks::ApiStack m_apistack;
};

const char* luaL_findtable(lua_State* s, int idx, const char* fname, int szhint);
uint64_t hks_obj_objlen(lua_State* s, const HksObject* obj);
HksObject hks_obj_newlstringhashed(lua_State* s, const char* str, uint64_t len, unsigned int hash);
void hks_obj_rawgeti(lua_State* s, const HksObject* table, int index, HksObject* out);
void hkbInternal_lua_call(lua_State* s, int nargs, int nresults);
void hkbInternal_lua_concat(lua_State* s, int n);

extern "C" char DAT_142c4bb73[0x10];
#define DAT_142c4bb83 (&DAT_142c4bb73[0x10])
extern "C" char DAT_142dfbb10[0x10];
#define DAT_142dfbb20 (&DAT_142dfbb10[0x10])

__forceinline HksObject* StackSlot(lua_State* s, int idx)
{
    return s->m_apistack.m_top + idx;
}

// src: PC_PDB_2019 0x141a3e2d0
int hkbInternal_hks_findloader(lua_State* s)
{
    luaL_findtable(s, -10002, DAT_142dfbb20, 0);
    int n;
    if (s->m_apistack.m_bottom + 2 >= s->m_apistack.m_top)
        n = 0;
    else
        n = (int)hks_obj_objlen(s, s->m_apistack.m_bottom + 2);
    HksObject msg = hks_obj_newlstringhashed(s, DAT_142c4bb83, 0, 0x6b6f7265);
    HksObject* pushed = s->m_apistack.m_top;
    *pushed = msg;
    ++pushed;
    s->m_apistack.m_top = pushed;
    for (int i = 1; i <= n; ++i) {
        HksObject* top = s->m_apistack.m_top;
        hks_obj_rawgeti(s, s->m_apistack.m_bottom + 2, i, top);
        ++top;
        s->m_apistack.m_top = top;
        *top = s->m_apistack.m_bottom[0];
        ++top;
        s->m_apistack.m_top = top;
        hkbInternal_lua_call(s, 1, 1);
        HksObject* top2 = s->m_apistack.m_top;
        HksObject* obj = top2 - 1;
        s->m_apistack.m_top = top2;
        if (obj >= s->m_apistack.m_bottom && ((obj->t & 0xf) - 9) <= 1) {
            s->m_apistack.m_bottom[2] = *obj;
            s->m_apistack.m_top = obj;
            HksObject* limit = s->m_apistack.m_bottom + 3;
            while (obj < limit) {
                obj->t = 0;
                ++obj;
            }
            s->m_apistack.m_top = limit;
            return 1;
        }
        if (obj >= s->m_apistack.m_bottom && ((obj->t & 0xf) - 3) <= 1)
            hkbInternal_lua_concat(s, 2);
        else
            s->m_apistack.m_top = obj;
    }
    return 0;
}

}
}   // namespace f4m_141a3e2d0
#pragma pop_macro("DAT_142c4bb83")
#pragma pop_macro("DAT_142dfbb20")

// @f4 0x141a3e460
// hkbInternal::hks::package_require   lib-package.cpp:312
namespace f4m_141a3e470 {
namespace hkbInternal {
struct HksObject {
  int t;
  union {
    void *pointer;
    double number;
    int boolean;
    unsigned __int64 bits;
  } v;
};
struct lua_State {
  char stateHeader[16];
  struct GlobalState {
    char state[456];
    HksObject registry;
  } *global;
  char threadState[48];
  HksObject *top, *base;
  char stackBounds[24];
  HksObject globals;
};
const char *luaL_checklstring(lua_State *, int, unsigned __int64 *);
void hksi_lua_pushlstring(lua_State *, const char *, unsigned __int64);
HksObject hks_obj_getfield(lua_State *, HksObject, HksObject);
int luaL_error(lua_State *, const char *, ...);
inline void getField(lua_State *s, HksObject table, const char *key) {
  if (!key) {
    HksObject *out = s->top;
    out->t = 0;
    s->top = out + 1;
  } else
    hksi_lua_pushlstring(s, key, strlen(key));
  HksObject value = hks_obj_getfield(s, table, s->top[-1]);
  HksObject *out = s->top;
  s->top = out - 1;
  out--;
  *out++ = value;
  s->top = out;
}
const char *hks_obj_tolstring(lua_State *, HksObject *, unsigned __int64 *);
void hksi_lua_setfield(lua_State *, int, const char *);
void hkbInternal_lua_call(lua_State *, int, int);
int hkbInternal_hks_findloader(lua_State *);
inline void pushString(lua_State *s, const char *name) {
  if (!name) {
    HksObject *out = s->top;
    out->t = 0;
    s->top = out + 1;
  } else
    hksi_lua_pushlstring(s, name, strlen(name));
}
namespace hks {
// src: PC_PDB_2019 0x141a3e470
int package_require(lua_State *s) {
  const char *name = luaL_checklstring(s, 1, 0);
  HksObject *end = s->base + 1;
  for (HksObject *p = s->top; p < end; ++p)
    p->t = 0;
  s->top = end;
  getField(s, s->global->registry, "_LOADED");
  getField(s, s->top[-1], name);
  if (s->top - 1 >= s->base && !(s->top[-1].t & 15)) {
    --s->top;
    if (!hkbInternal_hks_findloader(s)) {
      HksObject *arg = &s->top[-1];
      const char *err = arg < s->base ? 0 : hks_obj_tolstring(s, arg, 0);
      return luaL_error(s, "unable to load module \"%s\":%s", name, err);
    }
    HksObject *value = s->top;
    value->v.boolean = 1;
    value->t = 1;
    s->top = value + 1;
    hksi_lua_setfield(s, 2, name);
    pushString(s, name);
    hkbInternal_lua_call(s, 1, 1);
    HksObject *top = s->top;
    HksObject *last = top - 1;
    if (last >= s->base && !(last->t & 15)) {
      s->top = top - 1;
      {
        HksObject table = s->base[1];
        const char *key = name;
        if (!key) {
          HksObject *out = s->top;
          out->t = 0;
          s->top = out + 1;
        } else
          hksi_lua_pushlstring(s, key, strlen(key));
        HksObject value = hks_obj_getfield(s, table, s->top[-1]);
        HksObject *out = s->top;
        s->top = out - 1;
        out--;
        *out++ = value;
        s->top = out;
      }
    } else {
      HksObject *out = s->top;
      *out++ = *last;
      s->top = out;
      hksi_lua_setfield(s, 2, name);
    }
  }
  return 1;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a3e470

// @f4 0x141a3e740
// hkbInternal::hks::package_module_setfenv   lib-package.cpp:357
namespace f4m_141a3e750 {
struct StackSlot_141a3e750 {
    uint64_t tagAndPad; 
    uint64_t value;     
};

struct LuaContext_141a3e750 {
    uint8_t unk00[0x48]; 
    StackSlot_141a3e750* top; 
    StackSlot_141a3e750* base; 
};

extern const char DAT_142dfb1e4[];

int hkbInternal_lua_getstack(LuaContext_141a3e750* context, int mode, void* scratch);
int hkbInternal_lua_getinfo(LuaContext_141a3e750* context, const char* name, void* scratch);
void hkbInternal_luaL_error(LuaContext_141a3e750* context, const char* message);
void hkbInternal_hks_obj_setfenv(LuaContext_141a3e750* context, StackSlot_141a3e750* from, StackSlot_141a3e750* to);

void hkbInternal_hks_package_module_setfenv(LuaContext_141a3e750* context)
{
    uint8_t scratch[0x250];
    StackSlot_141a3e750* slot;
    StackSlot_141a3e750* top;
    StackSlot_141a3e750* newTop;
    StackSlot_141a3e750* check;

    slot = context->top - 1;
    if (slot < context->base)
        goto callPath;
    if (((uint32_t)slot->tagAndPad & 0xf) == 0xa)
        goto errorPath;

callPath:
    if (!hkbInternal_lua_getstack(context, 1, scratch))
        goto errorPath;
    if (hkbInternal_lua_getinfo(context, DAT_142dfb1e4, scratch))
        goto successPath;

errorPath:
    hkbInternal_luaL_error(context, "'module' not called from a Lua function");

successPath:
    top = context->top;
    {
        uint64_t first = (top - 2)->tagAndPad;
        newTop = top + 1;
        top->tagAndPad = first;
        uint64_t second = (top - 2)->value;
        check = newTop - 2;
        top->value = second;
    }
    context->top = newTop;
    if (check >= context->base)
        hkbInternal_hks_obj_setfenv(context, check, newTop - 1);
    context->top -= 2;
}
}   // namespace f4m_141a3e750

// @f4 0x141a3e7f0
// hkbInternal::hks::package_module   lib-package.cpp:371
namespace f4m_141a3e800 {
extern char DAT_142dfbbb8[];

namespace hkbInternal
{
struct HksObject
{
    int type;
    unsigned __int64 value;
};

namespace hks
{
struct HksGlobal
{
    unsigned char unknown000[0x1c8];
    HksObject registry;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};
}

struct lua_State
{
    unsigned char unknown000[0x10];
    hks::HksGlobal* m_global;
    unsigned char unknown018[0x30];
    hks::ApiStack m_apistack;
};

const char* luaL_checklstring(lua_State* state, int index, unsigned __int64* length);
void hksi_lua_pushlstring(lua_State* state, const char* text, unsigned __int64 length);
HksObject hks_obj_getfield(lua_State* state, HksObject table, HksObject key);
const char* luaL_findtable(lua_State* state, int index, const char* name, int hint);
int luaL_error(lua_State* state, const char* format, ...);
void hksi_lua_setfield(lua_State* state, int index, const char* name);
void hksi_lua_pushvalue(lua_State* state, int index);
void lua_call(lua_State* state, int nargs, int nresults);

void hkbInternal_hks_package_module_setfenv(lua_State* state); // hkbInternal::hks::package_module_setfenv

namespace hks
{
// Q14: pushCopy and pushObject do the same push; one goes through the stack's address and one through the state, kept for the bytes.
static __forceinline void pushCopy(lua_State* state, const HksObject& object)
{
    hks::ApiStack* stack = &state->m_apistack;
    HksObject* top = stack->top;
    *top = object;
    stack->top = top + 1;
}

// The script API's settop, inlined.
static __forceinline void setTop(lua_State* state, int index)
{
    state->m_apistack.top = (index < 0 ? state->m_apistack.top + 1 : state->m_apistack.base) + index;
}

static __forceinline void popCount(lua_State* state, int count) { setTop(state, -count - 1); }

static __forceinline void pushObject(lua_State* state, const HksObject& object)
{
    HksObject* top = state->m_apistack.top;
    *top = object;
    state->m_apistack.top = top + 1;
}

static __forceinline void getTable(lua_State* state, const HksObject& table)
{
    const HksObject value = hks_obj_getfield(state, table, state->m_apistack.top[-1]);
    popCount(state, 1);
    pushObject(state, value);
}

static __forceinline void pushString(lua_State* state, const char* text)
{
    if (!text)
    {
        HksObject* top = state->m_apistack.top;
        top->type = 0;
        state->m_apistack.top = top + 1;
    }
    else
        hksi_lua_pushlstring(state, text, strlen(text));
}

static __forceinline void pushIndex(lua_State* state, int index)
{
    const HksObject* source = state->m_apistack.top + index;
    pushCopy(state, *source);
}

// src: PC_PDB_2019 0x141a3e800
int package_module(lua_State* state)
{
    const char* name = luaL_checklstring(state, 1, 0);
    HksObject registry = state->m_global->registry;
    int count = static_cast<int>(state->m_apistack.top - state->m_apistack.base);

    hksi_lua_pushlstring(state, "_LOADED", 7);
    getTable(state, registry);
    HksObject loaded = state->m_apistack.top[-1];
    pushString(state, name);
    getTable(state, loaded);
    HksObject* slot = state->m_apistack.top - 1;
    if (slot < state->m_apistack.base || ((slot->type & 0xf) != 5 && (slot->type & 0xf) != 12))
    {
        state->m_apistack.top = slot;
        if (luaL_findtable(state, -10002, name, 3))
            return luaL_error(state, "name conflict in global table for module \"%s\"", name);
        pushIndex(state, -1);
        hksi_lua_setfield(state, -3, name);
    }

    HksObject module = state->m_apistack.top[-1];
    hksi_lua_pushlstring(state, "_NAME", 5);
    getTable(state, module);
    HksObject* nameSlot = state->m_apistack.top - 1;
    int isNil = 0;
    if (nameSlot >= state->m_apistack.base)
        isNil = (nameSlot->type & 0xf) == 0;
    state->m_apistack.top = nameSlot;
    if (isNil)
    {
        pushObject(state, state->m_apistack.base[0]);
        hksi_lua_setfield(state, -2, "_NAME");
        pushIndex(state, -1);
        hksi_lua_setfield(state, -2, DAT_142dfbbb8);
        const char* dot = strrchr(name, '.');
        if (dot == 0)
            dot = name;
        else
            ++dot;
        hksi_lua_pushlstring(state, name, dot - name);
        hksi_lua_setfield(state, -2, "_PACKAGE");
    }

    pushIndex(state, -1);
    hkbInternal_hks_package_module_setfenv(state);

    for (int i = 2; i <= count; ++i)
    {
        hksi_lua_pushvalue(state, i);
        pushObject(state, state->m_apistack.top[-2]);
        lua_call(state, 1, 0);
    }
    return 0;
}
}
}
}   // namespace f4m_141a3e800

// @f4 0x141a3eb30
// hkbInternal::hks::package_loadlib   lib-package.cpp:450
namespace f4m_141a3eb40 {
// src: PC_PDB_2019 0x141a3eb40

namespace hkbInternal {
struct lua_State;

const char* luaL_checklstring(lua_State* L, int numArg, unsigned __int64* l);
} // namespace hkbInternal

extern "C" int hkbInternal_hks_load_dll(hkbInternal::lua_State* s, const char* path, const char* init);

namespace hkbInternal {
namespace hks {

int package_loadlib(lua_State* s) {
    const char* path = luaL_checklstring(s, 1, nullptr);
    const char* init = luaL_checklstring(s, 2, nullptr);
    return hkbInternal_hks_load_dll(s, path, init);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a3eb40

// @f4 0x141a3eb80
// hkbInternal::hks::package_seeall   lib-package.cpp:457
namespace f4m_141a3eb90 {
extern unsigned char DAT_142df2658[];
void hkbInternal_lua_createtable(__int64, int, int);
int hkbInternal_hks_obj_getmetatable(__int64, __int64, __int64);
void hkbInternal_hks_obj_setmetatable(__int64, __int64, __int64);
void hkbInternal_luaL_checktype(__int64, int, int);
void hkbInternal_hksi_lua_setfield(__int64, int, __int64);

int hkbInternal_hks_package_seeall(__int64 obj)
{
    __int64 value;
    __int64 value2;
    __int64 ptr;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 ptr2;
    __int64 value6;
    unsigned int value7;
    hkbInternal_luaL_checktype(obj, 1, (unsigned int)(1 + 4));
    value = *(__int64*)((char*)obj + 0x50);
    value2 = *(__int64*)((char*)obj + 0x48);
    if ((unsigned __int64)value < (unsigned __int64)value2) {
        if ((unsigned int)hkbInternal_hks_obj_getmetatable(obj, value, value2) != 0) {
            *(__int64*)((char*)obj + 0x48) = value2 + 16;
            goto done;
        }
    }
    hkbInternal_lua_createtable(obj, 0, 0);
    ptr = *(__int64*)((char*)obj + 0x48);
    value3 = *(__int64*)((char*)ptr - 0x10);
    value4 = ptr + 16;
    *(__int64*)ptr = value3;
    *(__int64*)((char*)ptr + 8) = *(__int64*)((char*)ptr - 8);
    value5 = *(__int64*)((char*)obj + 0x50);
    *(__int64*)((char*)obj + 0x48) = value4;
    if ((unsigned __int64)value5 < (unsigned __int64)value4) {
        hkbInternal_hks_obj_setmetatable(obj, value5, value4 + -16);
        *(__int64*)((char*)obj + 0x48) += (__int64)-16;
    }
    done:
    ptr2 = *(__int64*)((char*)obj + 0x48);
    *(__int64*)ptr2 = *(__int64*)((char*)obj + 0x70);
    value6 = *(__int64*)((char*)obj + 0x78);
    value7 = -2;
    *(__int64*)((char*)ptr2 + 8) = value6;
    *(__int64*)((char*)obj + 0x48) = ptr2 + 16;
    hkbInternal_hksi_lua_setfield(obj, value7, (__int64)DAT_142df2658);
    return 0;
}
}   // namespace f4m_141a3eb90

// @f4 0x141a40000
// hkbInternal::hks::string_format   lib-string.cpp:27
namespace f4m_141a40010 {
namespace hkbInternal {

// A script value: its type tag in the low four bits, then the value.
struct HksObject {
    uint32_t t;
    union {
        float n;
        void* p;
    } v;
};

enum { LUA_TLIGHTUSERDATA = 2, LUA_TUSERDATA = 7 };

struct lua_State {
    uint8_t stateData[0x48];
    HksObject* top;
    HksObject* base;
};

// A C function's closure: its upvalues follow the header.
struct HksCClosure {
    uint8_t header[0x30];
    HksObject m_upvalues[1];
};

// A full userdata: its payload follows the header.
struct HksUserdata {
    uint8_t header[0x20];
};

enum { LUAL_BUFFERSIZE = 0x200 };

struct luaL_Buffer {
    char* p;
    int lvl;
    lua_State* L;
    char buffer[LUAL_BUFFERSIZE];
};

__declspec(noalias) const char* luaL_checklstring(lua_State* s, int narg, size_t* l);
int luaL_checkinteger(lua_State* s, int narg);
float luaL_checknumber(lua_State* s, int narg);
void luaL_argcheck(lua_State* s, int cond, int narg, const char* extramsg);
int luaL_error(lua_State* s, const char* fmt, ...);
void luaL_buffinit(lua_State* s, luaL_Buffer* b);
void luaL_addchar(luaL_Buffer* buffer, char c);
void luaL_addlstring(luaL_Buffer* buffer, const char* s, size_t len);
void luaL_addsize(luaL_Buffer* buffer, size_t n);
void hkbInternal_luaL_addstring(luaL_Buffer* buffer, const char* s);   // luaL_addstring
void hkbInternal_luaL_addvalue(luaL_Buffer* buffer);                  // luaL_addvalue
char* hkbInternal_luaL_prepbuffer(luaL_Buffer* buffer);                 // luaL_prepbuffer
void hkbInternal_luaL_pushresult(luaL_Buffer* buffer);                  // luaL_pushresult
void hksi_lua_pushvalue(lua_State* s, int index);
int hkss_stringPrint(char* destination, size_t destinationSize, const char* format, ...);

extern const char DAT_142c4bc50[];   // "\\"
extern const char DAT_142dfbcc4[];   // the escaped form of an embedded zero
extern const char DAT_142dfbcc8[];   // invalid conversion message

namespace hks {

struct rg_state;
struct RegexCapture;

__declspec(noalias) int rg_find(rg_state* state, const char* str, const size_t index, size_t len, size_t* startp, size_t* endp, RegexCapture* c);

// The first upvalue of the running C function as a userdata pointer.
inline void* upvalue_touserdata(lua_State* s)
{
    HksObject* o = &static_cast<HksCClosure*>(s->base[-1].v.p)->m_upvalues[0];
    unsigned int type = o->t & 0xf;
    if (type == LUA_TUSERDATA)
        return static_cast<HksUserdata*>(o->v.p) + 1;
    else if (type == LUA_TLIGHTUSERDATA)
        return o->v.p;
    return 0;
}

int string_format(lua_State* s);

// string.format: copies the format string, expanding each conversion with the matching argument; the
// conversions are recognised by the regex state kept in the function's first upvalue.
// src: PC_PDB_2019 0x141a40010
int string_format(lua_State* s)
{
    int top = static_cast<int>(s->top - s->base);
    size_t flen = 0;
    const char* format = luaL_checklstring(s, 1, &flen);
    int arg = 2;
    size_t i = 0;
    size_t s_index = 0;
    size_t e_index = 0;
    rg_state* rg = static_cast<rg_state*>(upvalue_touserdata(s));
    luaL_Buffer b;
    luaL_buffinit(s, &b);

    int start = 0;
    while (i <= flen) {
        while (format[i] != '%' && i < flen)
            ++i;
        if (start < static_cast<int>(i))
            luaL_addlstring(&b, format + start, i - start);
        if (i == flen)
            break;
        ++i;
        if (format[i] == '%') {
            start = static_cast<int>(i);
            ++i;
            continue;
        }
        if (format[i] == 'q') {
            size_t tlen = 0;
            size_t k = 0;
            luaL_argcheck(s, arg <= top, arg, "more arguments expected in string.format");
            const char* str = luaL_checklstring(s, arg, &tlen);
            luaL_addchar(&b, '"');
            for (; k < tlen; ++k) {
                char c = str[k];
                if (c == '\n' || c == '"' || c == '\\') {
                    hkbInternal_luaL_addstring(&b, DAT_142c4bc50);
                    luaL_addchar(&b, c);
                } else if (c == '\0') {
                    hkbInternal_luaL_addstring(&b, DAT_142c4bc50);
                    hkbInternal_luaL_addstring(&b, DAT_142dfbcc4);
                } else {
                    luaL_addchar(&b, c);
                }
            }
            luaL_addchar(&b, '"');
            ++arg;
            ++i;
        } else {
            if (!rg_find(rg, format, i, flen, &s_index, &e_index, 0) || i != s_index)
                return luaL_error(s, "Illegal %%%c at the end of the format", format[i]);
            char conversion = format[e_index - 1];
            size_t len = e_index - s_index + 1;
            len = len < 0x40 ? len : 0x3f;
            luaL_argcheck(s, arg <= top, arg, "more arguments expected in string.format");
            char format_string[0x40];
            memcpy(format_string, format + i - 1, len);
            format_string[len] = '\0';
            switch (conversion) {
            case 's':
                if (len == 2) {
                    luaL_checklstring(s, arg, 0);
                    hksi_lua_pushvalue(s, arg);
                    hkbInternal_luaL_addvalue(&b);
                } else {
                    char buffer[0x800];
                    int n = hkss_stringPrint(buffer, sizeof(buffer), format_string, luaL_checklstring(s, arg, 0));
                    luaL_addlstring(&b, buffer, n);
                }
                break;
            case 'c':
            case 'd':
            case 'i':
            case 'o':
            case 'u':
            case 'x':
            case 'X':
                luaL_addsize(&b, hkss_stringPrint(hkbInternal_luaL_prepbuffer(&b), LUAL_BUFFERSIZE, format_string, luaL_checkinteger(s, arg)));
                break;
            case 'e':
            case 'E':
            case 'f':
            case 'g':
            case 'G':
            {
                float n = luaL_checknumber(s, arg);
                char* dest = hkbInternal_luaL_prepbuffer(&b);
                luaL_addsize(&b, hkss_stringPrint(dest, LUAL_BUFFERSIZE, format_string, n));
            }
                break;
            default:
                return luaL_error(s, DAT_142dfbcc8);
            }
            ++arg;
            i = e_index;
        }
        start = static_cast<int>(i);
    }
    hkbInternal_luaL_pushresult(&b);
    return 1;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a40010

// @f4 0x141a40450
// hkbInternal::hks::gmatch_iterator   lib-string.cpp:187
namespace f4m_141a40460 {
namespace hkbInternal {
struct UserData { char header[32]; };
struct HksClosure;
union HksValue {
    void* ptr;
    UserData* userdata;
    HksClosure* closure;
    float number;
};
struct HksObject {
    unsigned t;
    HksValue v;
    void* asUserData() const {
        unsigned type = t & 15;
        if (type == 7) return v.userdata + 1;
        if (type == 2) return v.ptr;
        return 0;
    }
};
struct HksClosure {
    char header[0x30];
    HksObject upvalues[1];
};
struct lua_State {
    char callState[72];
    struct ApiStack {
        HksObject *top, *base;
    } m_apistack;
    HksClosure* currentClosure() const { return m_apistack.base[-1].v.closure; }
    HksObject& upvalue(int index) const { return currentClosure()->upvalues[index - 1]; }
    void pushNumber(int value) {
        HksObject* dst = m_apistack.top;
        dst->v.number = float(value);
        dst->t = 3;
        m_apistack.top = dst + 1;
    }
};
namespace hks {
struct rg_state { char patternInfo[32]; int captures; };
struct RegexCapture { int start, end; };
}
float hks_obj_tonumber(lua_State*, const HksObject*);
const char* hks_obj_tolstring(lua_State*,HksObject*,size_t*);
void hksi_lua_pushlstring(lua_State*,const char*,size_t);
namespace hks {
int hkbInternal_hks_rg_find(rg_state*,const char*,size_t,size_t,size_t*,size_t*,RegexCapture*);
}
}
using namespace hkbInternal;
extern void hkbInternal_luaL_checkstack(lua_State*,int,const char*);
extern void hkbInternal_hks_obj_gc_write_barrier(lua_State*,HksClosure*,const HksObject*);
int hkbInternal_hks_gmatch_iterator(lua_State* s) {
    HksObject* args = s->currentClosure()->upvalues;
    size_t length = 0;
    hks::rg_state* state = static_cast<hks::rg_state*>(args[0].asUserData());
    const size_t index = static_cast<int>(hks_obj_tonumber(s, &args[1]));
    HksObject& source = s->upvalue(3);
    size_t start = index;
    const char* subject = hks_obj_tolstring(s, &source, &length);
    hks::RegexCapture* captures = state->captures ? static_cast<hks::RegexCapture*>(s->upvalue(4).asUserData()) : 0;
    size_t end = 0;
    if (hks::hkbInternal_hks_rg_find(state,subject,index,length,&start,&end,captures)) {
        int count = 1;
        const size_t first = start;
        size_t last = end;
        if (!captures) {
            hksi_lua_pushlstring(s, subject + first, last - first);
        } else {
            hkbInternal_luaL_checkstack(s,state->captures,0);
            for (int i=0; i<state->captures; ++i) {
                if (captures[i].end == -1)
                    s->pushNumber(captures[i].start + 1);
                else
                    hksi_lua_pushlstring(s,subject + captures[i].start,captures[i].end-captures[i].start);
            }
            count = state->captures;
        }
        if (first == last) ++last;
        s->pushNumber(static_cast<int>(last));
        HksObject* top = s->m_apistack.top - 1;
        s->upvalue(2) = *top;
        hkbInternal_hks_obj_gc_write_barrier(s,s->currentClosure(),top);
        s->m_apistack.top = top;
        return count;
    }
    HksObject* slot = s->m_apistack.top;
    slot->t = 0;
    s->m_apistack.top = slot + 1;
    return 1;
}
}   // namespace f4m_141a40460

// @f4 0x141a40680
// hkbInternal::hks::string_gmatch   lib-string.cpp:245
namespace f4m_141a40690 {
// Script VM state and stack slot. Only the members this function touches.
namespace hkbInternal {

struct __declspec(align(8)) StackValue {
  int32_t tt;          // 0x00: value type tag
  int32_t reserved;    // 0x04
  float number;        // 0x08
  int32_t reserved2;   // 0x0c
};

struct lua_State {
  char reserved0[0x48];
  StackValue* top;     // 0x48: first free stack slot
  StackValue* base;    // 0x50: first argument of the running function
};

enum
{
  LUA_TNIL = 0,
  LUA_TNUMBER = 3
};

const char* luaL_checklstring(lua_State* L, int narg, size_t* len);
void* lua_newuserdata(lua_State* L, size_t size);
int hkbInternal_hks_gmatch_iterator(lua_State* L);
void hks_pushcclosure(lua_State* L, int (*fn)(lua_State*), int nupvalues, const char* name, int line, int flags);

namespace hks {
struct rg_state {
  char reserved0[0x20];
  int32_t ncaptures;   // 0x20
};

rg_state* parse_pattern(lua_State* L, const char* pattern, size_t pattern_length, int init, char* buffer);

// Builds the iterator closure for string.gmatch: keeps the subject string, the
// compiled pattern and the current position as the closure's upvalues.
int string_gmatch(lua_State* s)  // src: PC_PDB_2019 0x141a40690
{
  StackValue* limit = s->base + 2;
  StackValue* top = s->top;

  while (top < limit) {
    top->tt = LUA_TNIL;
    ++top;
  }
  s->top = limit;

  luaL_checklstring(s, 1, 0);

  size_t pattern_length = 0;
  const char* pattern = luaL_checklstring(s, 2, &pattern_length);

  rg_state* state = parse_pattern(s, pattern, pattern_length, 0, 0);

  StackValue* init = s->top;
  init->number = 0.0f;
  init->tt = LUA_TNUMBER;
  s->top = init + 1;

  StackValue* dst = s->top;
  dst[0] = s->base[0];
  s->top = dst + 1;

  if (state->ncaptures != 0)
    lua_newuserdata(s, (size_t)state->ncaptures * 8);

  hks_pushcclosure(s, hkbInternal_hks_gmatch_iterator, state->ncaptures != 0 ? 4 : 3, "gmatch_iterator", 1, 0);

  return 1;
}
}  // namespace hks

}  // namespace hkbInternal
}   // namespace f4m_141a40690

// @f4 0x141a40790
// hkbInternal::hks::string_find_match   lib-string.cpp:267
namespace f4m_141a407a0 {
namespace hkbInternal {
union HksValue {
  void *ptr;
  float number;
  int boolean;
};
struct HksObject {
  unsigned t;
  HksValue v;
};
struct lua_State {
  char callState[72];
  struct ApiStack {
    HksObject *top;
    HksObject *base;
  } m_apistack;
  int toBoolean(int index) const {
    HksObject *value = m_apistack.base + index - 1;
    if (value >= m_apistack.top)
      return 0;
    const unsigned type = value->t & 15;
    if (!type || (type == 1 && !value->v.boolean))
      return 0;
    return 1;
  }
  void pushNumber(int value) {
    HksObject *dst = m_apistack.top;
    dst->v.number = float(value);
    dst->t = 3;
    m_apistack.top = dst + 1;
  }
};
namespace hks {
struct rg_state {
  char patternInfo[32];
  int captures;
};
struct RegexCapture {
  int start, end;
};
} // namespace hks
} // namespace hkbInternal
using namespace hkbInternal;
extern const char *hkbInternal_luaL_checklstring(lua_State *, int, size_t *);
extern int hkbInternal_luaL_optinteger(lua_State *, int, int);
extern hks::rg_state *hkbInternal_hks_parse_pattern(lua_State *, const char *, size_t, int,
                                    char *);
extern int hkbInternal_luaL_error(lua_State *, const char *, ...);
extern void *hkbInternal_lua_newuserdata(lua_State *, size_t);
extern int hkbInternal_hks_rg_find(hks::rg_state *, const char *, size_t, size_t,
                         size_t *, size_t *, hks::RegexCapture *);
extern void hkbInternal_hksi_lua_pushlstring(lua_State *, const char *, size_t);

int hkbInternal_hks_string_find_match(lua_State *s, int find) {
  size_t length = 0, patternLength = 0;
  const char *str = hkbInternal_luaL_checklstring(s, 1, &length);
  const char *pattern = hkbInternal_luaL_checklstring(s, 2, &patternLength);
  int init = hkbInternal_luaL_optinteger(s, 3, 1);
  size_t subjectSize = length;
  if (init < 0)
    init = static_cast<int>(subjectSize + init + 1);
  else if (!init)
    init = 1;
  int plain = 0;
  if (find) {
    HksObject *arg = s->m_apistack.base + 3;
    if (arg < s->m_apistack.top && (arg->t & 15) == 1)
      plain = s->toBoolean(4);
    else
      plain = hkbInternal_luaL_optinteger(s, 4, 0);
  }
  char buffer[0x828];
  hks::rg_state *state =
      hkbInternal_hks_parse_pattern(s, pattern, patternLength, plain, buffer);
  if (!state)
    return hkbInternal_luaL_error(s, "pattern parsing error");
  hks::RegexCapture *captures =
      state->captures ? static_cast<hks::RegexCapture *>(hkbInternal_lua_newuserdata(
                            s, state->captures * sizeof(hks::RegexCapture)))
                      : 0;
  size_t &start = length;
  size_t &end = patternLength;
  start = init;
  end = 0;
  int index = static_cast<int>(static_cast<unsigned>(init) - 1u);
  if (hkbInternal_hks_rg_find(state, str, index, subjectSize, &start, &end, captures)) {
    const size_t first = start, last = end;
    if (find) {
      s->pushNumber(static_cast<int>(first + 1));
      s->pushNumber(static_cast<int>(last));
    }
    if (captures) {
      for (int i = 0; i < state->captures; ++i) {
        if (captures[i].end != -1)
          hkbInternal_hksi_lua_pushlstring(s, str + captures[i].start,
                        captures[i].end - captures[i].start);
        else
          s->pushNumber(
              static_cast<int>(static_cast<unsigned>(captures[i].start) + 1u));
      }
      return state->captures + (find ? 2 : 0);
    }
    if (find)
      return 2;
    hkbInternal_hksi_lua_pushlstring(s, str + first, last - first);
    return 1;
  }
  HksObject *dst = s->m_apistack.top;
  dst->t = 0;
  s->m_apistack.top = dst + 1;
  return 1;
}
}   // namespace f4m_141a407a0

// @f4 0x141a40a00
// hkbInternal::hks::string_find   lib-string.cpp:363
namespace f4m_141a40a10 {
void hkbInternal_hks_string_find_match(void*, int);

void hkbInternal_hks_string_find(void* apArg1)
{
    hkbInternal_hks_string_find_match(apArg1, 1);
}
}   // namespace f4m_141a40a10

// @f4 0x141a40a10
// hkbInternal::hks::string_match   lib-string.cpp:368
namespace f4m_141a40a20 {
extern "C" int hkbInternal_hks_string_find_match(void* state, int match_case);

// src: PC_PDB_2019 0x141a40a20
int hkbInternal_hks_string_match(void* s) {
    return hkbInternal_hks_string_find_match(s, 0);
}
}   // namespace f4m_141a40a20

// @f4 0x141a40a20
// hkbInternal::hks::addStringRepl   lib-string.cpp:373
namespace f4m_141a40a30 {
struct Local_141a41290;

extern "C" __declspec(dllimport) int isdigit(int c);

struct Object_141a40a30;

struct HksObject_141a40a30
{
    int32_t type;                            
    uint32_t unk04;                          
    float number;                            
    uint32_t unk0c;                          
};

struct StackSlot_141a40a30
{
    uint8_t unk00[0x20];                     
    HksObject_141a40a30 object;              
};

struct LuaState_141a40a30
{
    uint8_t unk00[0x48];                     
    HksObject_141a40a30* stackTop;           
    StackSlot_141a40a30* slot;               
};

struct Argument_141a40a30
{
    int32_t start;                           
    int32_t end;                             
};

struct FormatInfo_141a40a30
{
    uint8_t unk00[0x20];                     
    int32_t count;                           
};

const char* hkbInternal_hks_obj_tolstring(LuaState_141a40a30* state, HksObject_141a40a30* object, uint64_t* length);
void hkbInternal_luaL_addchar(Local_141a41290*,uint8_t);
void hkbInternal_luaL_addlstring(Object_141a40a30* buffer, const char* text, uint64_t length);
void hkbInternal_luaL_addvalue(Object_141a40a30* buffer);

int hkbInternal_hks_addStringRepl(LuaState_141a40a30* state, const char* base, Object_141a40a30* buffer,
                  Argument_141a40a30* args, uint64_t startOffset, uint64_t endOffset,
                  FormatInfo_141a40a30* info)
{
    uint64_t i = 0;
    const char* text;
    uint64_t length;
    uint64_t capturedLength = 0;

    HksObject_141a40a30* object = &state->slot->object;
    if (object < state->stackTop)
    {
        text = hkbInternal_hks_obj_tolstring(state, object, &capturedLength);
        length = capturedLength;
        if (length != 0)
        {
            do
            {
                unsigned char c = (unsigned char)text[i];
                if (c == '%')
                {
                    ++i;
                    if (i >= length)
                        return 0;

                    if (isdigit((int)(signed char)text[i]))
                    {
                        int digit = (int)(signed char)text[i] - '0';
                        if (digit == 0 || args == 0)
                        {
                            hkbInternal_luaL_addlstring(buffer, startOffset + base, endOffset - startOffset);
                            continue;
                        }

                        if (digit > (&info->count)[0])
                            return 0;

                        int32_t end = (&args[digit - 1].end)[0];
                        if (end == -1)
                        {
                            int32_t first = (&args[digit - 1].start)[0];
                            HksObject_141a40a30* target = state->stackTop;
                            int32_t number = first + 1;
                            target->type = 3;
                            target->number = (float)number;
                            state->stackTop = target + 1;
                            hkbInternal_luaL_addvalue(buffer);
                        }
                        else
                        {
                            int32_t first = (&args[digit - 1].start)[0];
                            hkbInternal_luaL_addlstring(buffer, first + base, (uint64_t)(int64_t)(end - first));
                        }
                    }
                    else
                    {
                        hkbInternal_luaL_addchar((Local_141a41290*)buffer, (char)(unsigned char)text[i]);
                    }
                }
                else
                {
                    hkbInternal_luaL_addchar((Local_141a41290*)buffer, (char)c);
                }
            } while (++i < length);
        }
    }
    return 1;
}
}   // namespace f4m_141a40a30

// @f4 0x141a40b80
// hkbInternal::hks::addTableRepl   lib-string.cpp:427
namespace f4m_141a40b90 {
namespace hkbInternal {
// A tagged script value: the type tag, then the payload (a number for type 3).
struct HksObject
{
    union { int tt; unsigned long long tagWord; };
    union { float num; unsigned long long valueWord; };
};
struct lua_State
{
    char stateData[0x48];
    HksObject* top;
    HksObject* base;
};
struct luaL_Buffer;
// A pattern capture: its start offset and end offset, or end -1 for a position capture.
struct HksRange
{
    int start;
    int end;
};
extern "C" void hkbInternal_hksi_lua_pushlstring(  // hksi_lua_pushlstring
    lua_State* s, const char* str, unsigned long long len);
extern "C" HksObject hkbInternal_hks_obj_gettable(  // hks_obj_gettable
    lua_State* s, HksObject t, const HksObject* k);
extern "C" void hkbInternal_luaL_addvalue(  // luaL_addvalue
    luaL_Buffer* b);
extern "C" void hkbInternal_luaL_addlstring(  // luaL_addlstring
    luaL_Buffer* b, const char* str, unsigned long long len);
namespace hks {
// src: PC_PDB_2019 0x141a40b90
// gsub replacement through a table: looks up the capture (or the whole match) and appends the value,
// or the original text when the value is not a string or number.
void addTableRepl(lua_State* s, const char* str, luaL_Buffer* b, const HksRange* c, unsigned long long init, unsigned long long end)
{
    if (!c)
        hkbInternal_hksi_lua_pushlstring(s, str + init, end - init);
    else if (c->end == -1)
    {
        HksObject* o = s->top;
        int position = c->start + 1;
        o->tt = 3;
        o->num = (float)position;
        s->top = o + 1;
    }
    else
        hkbInternal_hksi_lua_pushlstring(s, str + c->start, c->end - c->start);
    HksObject* key = s->top - 1;
    HksObject result = hkbInternal_hks_obj_gettable(s, s->base[2], key);
    *(s->top - 1) = result;
    HksObject* value = s->top - 1;
    if (value >= s->base && (unsigned)((value->tt & 0xf) - 3) <= 1)
        hkbInternal_luaL_addvalue(b);
    else
    {
        s->top--;
        hkbInternal_luaL_addlstring(b, str + init, end - init);
    }
}
}}
}   // namespace f4m_141a40b90

// @f4 0x141a40ca0
// hkbInternal::hks::addFunRepl   lib-string.cpp:457
namespace f4m_141a40cb0 {
namespace hkbInternal {
struct lua_State;
struct luaL_Buffer;
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
void luaL_addlstring(luaL_Buffer* b, const char* str, size_t len);
}

void hkbInternal_lua_call(hkbInternal::lua_State* s, int nargs, int nresults);
void hkbInternal_luaL_addvalue(hkbInternal::luaL_Buffer* b);

namespace hkbInternal {
namespace hks {

struct HksObject {
    uint32_t type;
    uint32_t pad04;
    union {
        float number;
        int32_t boolean;
        void* object;
    } value;
};

struct LuaState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    HksObject* top;
    HksObject* base;
};

struct Capture {
    int32_t startp;
    int32_t endp;
};

struct RegexState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int32_t numCaptures;
};

inline HksObject* index2adr(LuaState* s, int idx) {
    if (idx > 0) {
        return s->base + (idx - 1);
    }
    return s->top + idx;
}

inline void pushValue(LuaState* s, int idx) {
    HksObject* src = index2adr(s, idx);
    HksObject* dst = s->top;
    *dst = *src;
    s->top = dst + 1;
}

inline bool toBoolean(LuaState* s, int idx) {
    HksObject* o = index2adr(s, idx);
    return o >= s->base && (o->type & 0xf) != 0 &&
        ((o->type & 0xf) != 1 || o->value.boolean != 0);
}

inline void popTop(LuaState* s, int n) {
    s->top += -n;
}

// src: PC_PDB_2019 0x141a40cb0
void addFunRepl(
    LuaState* s,
    const char* str,
    luaL_Buffer* b,
    const Capture* c,
    size_t init,
    size_t end,
    const RegexState* start)
{
    pushValue(s, 3);

    int32_t numArgs;
    if (c == 0) {
        hksi_lua_pushlstring(reinterpret_cast<lua_State*>(s), str + init, end - init);
        numArgs = 1;
    } else {
        for (int32_t i = 0; i < start->numCaptures; ++i) {
            if (c[i].endp == -1) {
                HksObject* dst = s->top;
                dst->value.number = static_cast<float>(c[i].startp + 1);
                dst->type = 3;
                s->top = dst + 1;
            } else {
                hksi_lua_pushlstring(
                    reinterpret_cast<lua_State*>(s),
                    str + c[i].startp,
                    static_cast<int64_t>(c[i].endp - c[i].startp));
            }
        }
        numArgs = start->numCaptures;
    }

    hkbInternal_lua_call(reinterpret_cast<lua_State*>(s), numArgs, 1);

    if (toBoolean(s, -1)) {
        hkbInternal_luaL_addvalue(b);
        return;
    }

    popTop(s, 1);
    luaL_addlstring(b, str + init, end - init);
}

}
}
}   // namespace f4m_141a40cb0

// @f4 0x141a40df0
// hkbInternal::hks::string_gsub   lib-string.cpp:499
namespace f4m_141a40e00 {
namespace hkbInternal
{
// src: reasoned names for the script value tag and payload.
struct HksObject
{
    int type;
    union
    {
        void* object;
        float number;
    } value;
};

namespace hks
{
struct HksGlobal;
struct ActivationRecord;
struct hksInstruction;

struct ApiStack // src: PC_PDB_2019
{
    HksObject* stack;
    HksObject* top;
    HksObject* base;
};

struct CallStack // src: PC_PDB_2019
{
    ActivationRecord* records;
    ActivationRecord* lastRecord;
    ActivationRecord* current;
    const hksInstruction* currentInstruction;
};
} // namespace hks

// src: PC_PDB_2019 type name and reasoned stack field names.
struct lua_State
{
    size_t gcFlags;
    void* gcNext;
    unsigned int bytecodeSharingMode;
    unsigned int cClosureCount;
    hks::HksGlobal* global;
    hks::CallStack callStack;
    hks::ApiStack apiStack;
};

// src: Lua auxiliary library buffer layout.
struct luaL_Buffer
{
    char* p;
    int lvl;
    lua_State* L;
    char buffer[512];
};

const char* luaL_checklstring(lua_State* s, int arg, size_t* len);
const char* hks_obj_tolstring(lua_State* s, HksObject* object, size_t* len);
int luaL_optinteger(lua_State* s, int arg, int defaultValue);
void luaL_argcheck(lua_State* s, int condition, int arg, const char* message);
int luaL_error(lua_State* s, const char* format, ...);
void* lua_newuserdata(lua_State* s, size_t size);
void luaL_buffinit(lua_State* s, luaL_Buffer* buffer);
void luaL_addlstring(luaL_Buffer* buffer, const char* text, size_t len);

namespace hks
{
// src: PC_PDB_2019 type name and reasoned regex data field names.
struct rg_state
{
    const char* pattern;
    const void* instructions;
    const void* characterClasses;
    const void* captureInfo;
    int captureCount;
};

struct RegexCapture;
struct Capture;
struct RegexState;
struct LuaState;

// src: reasoned names for the match range endpoints.
struct MatchRange
{
    int begin;
    int end;
};

// src: reasoned names for the replacement argument's script type.
enum ReplacementType
{
    NoValue = -1,
    Nil = 0,
    Number = 3,
    String = 4,
    Table = 5,
    Function = 6,
    NativeFunction = 9,
    NativeClosure = 10,
    Structure = 12
};

rg_state* parse_pattern(lua_State* s, const char* pattern, size_t len, int flags, char* buffer);
int rg_find(rg_state* regex, const char* text, size_t init, const size_t len, size_t* begin, size_t* end, RegexCapture* captures);
void addFunRepl(LuaState* s, const char* text, luaL_Buffer* buffer, const Capture* captures, size_t begin, size_t end,
                const RegexState* regex);
} // namespace hks

struct HksRange;
namespace hks
{
void addTableRepl(lua_State* s, const char* text, luaL_Buffer* buffer, const HksRange* captures, size_t begin, size_t end);
} // namespace hks
} // namespace hkbInternal

int hkbInternal_hks_addStringRepl(hkbInternal::lua_State* s, const char* text, hkbInternal::luaL_Buffer* buffer,
                 const hkbInternal::hks::RegexCapture* captures, size_t begin, size_t end,
                 const hkbInternal::hks::rg_state* regex);
void hkbInternal_luaL_pushresult(hkbInternal::luaL_Buffer* buffer);

namespace hkbInternal
{
namespace hks
{
// src: PC_PDB_2019 0x141a40e00
int string_gsub(lua_State* s)
{
    size_t len = 0;
    size_t pattern_length = 0;
    const char* text = luaL_checklstring(s, 1, &len);
    const char* pattern = luaL_checklstring(s, 2, &pattern_length);

    HksObject* replacement = s->apiStack.base + 2;
    int replacementType;
    if (replacement >= s->apiStack.top)
        replacementType = NoValue;
    else
    {
        int type = replacement->type & 0xf;
        replacementType = static_cast<unsigned int>(type - NativeFunction) > NativeClosure - NativeFunction ? type : Function;
    }

    const int limit = luaL_optinteger(s, 4, INT_MAX);
    int remaining = limit;
    luaL_argcheck(s, (replacementType >= Number && replacementType <= Function) || replacementType == Structure, 3,
                 "table, struct, string, or function expected");

    HksObject* newTop = s->apiStack.base + 3;
    for (HksObject* slot = s->apiStack.top; slot < newTop; ++slot)
        slot->type = Nil;
    s->apiStack.top = newTop;

    char tempBuffer[0x830];
    rg_state* regex = parse_pattern(s, pattern, pattern_length, 0, tempBuffer);
    if (!regex)
        return luaL_error(s, "Pattern parsing error: %s", pattern);

    RegexCapture* captures = regex->captureCount
                                 ? static_cast<RegexCapture*>(lua_newuserdata(s, regex->captureCount * sizeof(MatchRange)))
                                 : 0;
    luaL_Buffer b;
    luaL_buffinit(s, &b);

    size_t init = 0;
    size_t begin = 0;
    size_t& end = pattern_length;
    end = 0;
    size_t copied = 0;
    while (rg_find(regex, text, init, len, &begin, &end, captures) && remaining)
    {
        const size_t start = begin;
        if (copied < start)
            luaL_addlstring(&b, text + copied, start - copied);

        size_t matchEnd;
        switch (replacementType)
        {
        case Number:
            replacement = s->apiStack.base + 2;
            if (replacement < s->apiStack.top)
                hks_obj_tolstring(s, replacement, 0);
            // Fall through.
        case String:
            matchEnd = end;
            if (!hkbInternal_hks_addStringRepl(s, text, &b, captures, start, matchEnd, regex))
                return luaL_error(s, "invalid Capture index");
            break;
        case Table:
        case Structure:
            matchEnd = end;
            addTableRepl(s, text, &b, reinterpret_cast<const HksRange*>(captures), start, matchEnd);
            break;
        default:
            matchEnd = end;
            addFunRepl(reinterpret_cast<LuaState*>(s), text, &b, reinterpret_cast<const Capture*>(captures), start, matchEnd,
                       reinterpret_cast<const RegexState*>(regex));
            break;
        }

        --remaining;
        copied = matchEnd;
        if (start == matchEnd)
            end = ++matchEnd;
        init = matchEnd;
    }

    luaL_addlstring(&b, text + copied, len - copied);
    hkbInternal_luaL_pushresult(&b);
    HksObject* result = s->apiStack.top;
    result->type = Number;
    result->value.number = static_cast<float>(limit - remaining);
    s->apiStack.top = result + 1;
    return 2;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a40e00

// @f4 0x141a41150
// hkbInternal::hks::adjust_index   lib-string.cpp:593
namespace f4m_141a41160 {
// Normalises a [start, end] index pair against a length (negative indices count from the end), clamping start >= 1 and end < length.
void hkbInternal_hks_adjust_index(int* piStart, int* piEnd, int iLength) {
    if (*piStart < 0)
        *piStart += iLength;
    if (*piEnd < 0)
        *piEnd += iLength;
    if (*piStart < 1)
        *piStart = 1;
    if (*piEnd >= iLength)
        *piEnd = iLength - 1;
}
}   // namespace f4m_141a41160

// @f4 0x141a41190
// hkbInternal::hks::string_byte   lib-string.cpp:615
namespace f4m_141a411a0 {
namespace hkbInternal
{
    enum HksObjectType
    {
        HKS_TNUMBER = 3
    };

    union HksValue
    {
        void* pointer;
        float number;
    };

    struct HksObject
    {
        HksObjectType type;
        HksValue value;
    };

    struct hksInstruction;

    namespace hks
    {
        struct GenericChunkHeader
        {
            size_t m_flags;
        };

        struct ChunkHeader : GenericChunkHeader
        {
            ChunkHeader* m_next;
        };

        struct HksGlobal;

        struct CallStack
        {
            struct ActivationRecord;
            ActivationRecord* m_records;
            ActivationRecord* m_lastrecord;
            ActivationRecord* m_current;
            const hksInstruction* m_current_lua_pc;
            const hksInstruction* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
        };
    }

    struct lua_State : hks::ChunkHeader
    {
        hks::HksGlobal* m_global;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    const char* luaL_checklstring(lua_State* s, int index, size_t* length);
    int luaL_optinteger(lua_State* s, int index, int fallback);
    void hkbInternal_luaL_checkstack(lua_State* s, int count, const char* message);

    namespace hks
    {
        // adjust_index only reads and writes the two indexes it is given.
        // Q14: noalias lets the caller keep the two locals in memory between the calls, as the original does.
        __declspec(noalias) void hkbInternal_hks_adjust_index(int& first, int& last, int limit);

        inline void pushinteger(lua_State* s, int v)
        {
            HksObject* top = s->m_apistack.top;
            top->type = HKS_TNUMBER;
            top->value.number = static_cast<float>(v);
            s->m_apistack.top = top + 1;
        }

        // src: PC_PDB_2019 0x141a411a0
        int string_byte(lua_State* s)
        {
            int j;
            size_t len = 0;
            const char* str = luaL_checklstring(s, 1, &len);
            int i = luaL_optinteger(s, 2, 1);
            j = luaL_optinteger(s, 3, i);
            hkbInternal_hks_adjust_index(i, j, static_cast<int>(len) + 1);
            const ptrdiff_t first = i;
            if (j >= static_cast<int>(first))
            {
                const int count = j - static_cast<int>(first) + 1;
                hkbInternal_luaL_checkstack(s, count, nullptr);
                // Q14: the loop is entered only while the start index has not passed the end index.
                if (static_cast<int>(first) <= j)
                {
                    const char* cursor = str + (first - 1);
                    ptrdiff_t remaining = count;
                    do
                    {
                        pushinteger(s, static_cast<unsigned char>(*cursor++));
                    } while (--remaining != 0);
                }
                return count;
            }
            return 0;
        }
    }
}
}   // namespace f4m_141a411a0

// @f4 0x141a41280
// hkbInternal::hks::string_char   lib-string.cpp:640
namespace f4m_141a41290 {
struct Owner_141a41290
{
    uint8_t unk00[0x48];
    uint8_t* begin;                 
    uint8_t* end;                   
};

struct Local_141a41290
{
    uint8_t data[0x220];
};

void hkbInternal_luaL_buffinit(Owner_141a41290* owner, Local_141a41290* local);
bool hkbInternal_luaL_checkinteger(Owner_141a41290* owner, int index);
void hkbInternal_luaL_addchar(Local_141a41290* local, uint8_t value);
void hkbInternal_luaL_pushresult(Local_141a41290* local);

int hkbInternal_hks_string_char(Owner_141a41290* owner)
{
    int count = (int)((owner->begin - owner->end) >> 4);
    Local_141a41290 local;
    hkbInternal_luaL_buffinit(owner, &local);

    for (int index = 1; index <= count; ++index)
    {
        bool value = hkbInternal_luaL_checkinteger(owner, index);
        hkbInternal_luaL_addchar(&local, value);
    }

    hkbInternal_luaL_pushresult(&local);
    return 1;
}
}   // namespace f4m_141a41290

// @f4 0x141a41300
// hkbInternal::hks::string_rep   lib-string.cpp:655
namespace f4m_141a41310 {
namespace hkbInternal {

struct lua_State;

struct luaL_Buffer {
    char data[0x218];
};

namespace hks {

extern "C" const char* hkbInternal_luaL_checklstring(lua_State* L, int idx, unsigned __int64* len);
extern "C" unsigned int hkbInternal_luaL_checkinteger(lua_State* L, int idx);
extern "C" void hkbInternal_luaL_buffinit(lua_State* L, luaL_Buffer* B);
extern "C" void hkbInternal_luaL_addlstring(luaL_Buffer* B, const char* s, unsigned __int64 len);
extern "C" void hkbInternal_luaL_pushresult(luaL_Buffer* B);

// src: PC_PDB_2019 0x141a41310
__int64 string_rep(lua_State* s)
{
    luaL_Buffer b;
    unsigned __int64 len = 0;
    const char* str = hkbInternal_luaL_checklstring(s, 1, &len);
    unsigned int repeat = hkbInternal_luaL_checkinteger(s, 2);
    hkbInternal_luaL_buffinit(s, &b);
    if ((int)repeat > 0)
    {
        __int64 i = repeat;
        unsigned __int64 n = len;
        do
        {
            hkbInternal_luaL_addlstring(&b, str, n);
            --i;
        }
        while (i != 0);
    }
    hkbInternal_luaL_pushresult(&b);
    return 1;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a41310

// @f4 0x141a413a0
// hkbInternal::hks::string_len   lib-string.cpp:673
namespace f4m_141a413b0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct lua_State;
    char const * luaL_checklstring(lua_State *state, int index, uint64_t *length);
}

struct Writer
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    float unknown008;
    uint8_t unknown00c[4];
};

struct Object
{
    uint8_t unknown000[0x48];
    Writer* writer;
};

int hkbInternal_hks_string_len(hkbInternal::lua_State* state)
{
    Object* object = (Object*)state;
    uint64_t length = 0;
    hkbInternal::luaL_checklstring(state, 1, &length);
    Writer* writer = object->writer;
    float value = (float)(int32_t)length;
    writer->unknown000 = 3;
    writer->unknown008 = value;
    object->writer = writer + 1;
    return 1;
}
}   // namespace f4m_141a413b0

// @f4 0x141a41400
// hkbInternal::hks::string_sub   lib-string.cpp:681
namespace f4m_141a41410 {
extern const char DAT_142c4bb83[];   // ""

namespace hkbInternal
{
struct HksObject
{
    unsigned int t;
    void* v;
};

struct lua_State
{
    unsigned char m_header[0x48];
    HksObject* top;
    HksObject* base;
};

const char* luaL_checklstring(lua_State* s, int narg, size_t* len);
int luaL_checkinteger(lua_State* s, int narg);
int luaL_optinteger(lua_State* s, int narg, int def);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

namespace hks
{
// hkbInternal::hks: clamps a 1-based [start, end] substring range to a string of length - 1 characters (0x141a41160)
void hkbInternal_hks_adjust_index(int* start, int* end, int length);

inline void settop(lua_State* s, int idx)
{
    HksObject* newTop = s->base + idx;
    for (HksObject* o = s->top; o < newTop; ++o)
        o->t = 0;
    s->top = newTop;
}

// src: PC_PDB_2019 0x141a41410
int string_sub(lua_State* s)
{
    const char* str;
    size_t length;
    // Q14: Reuse the string-length slot for the end index after reading the length.
    union {
        size_t stringLength;
        int end;
    } range;
    // Q14: The original start index occupies the low word of an eight-byte stack slot.
    union { int start; size_t indexStorage; };
    {
        range.stringLength = 0;
        str = luaL_checklstring(s, 1, &range.stringLength);
        start = luaL_checkinteger(s, 2);
        length = range.stringLength;
    }
    range.end = luaL_optinteger(s, 3, static_cast<int>(length));
    settop(s, 1);
    hkbInternal_hks_adjust_index(&start, &range.end, static_cast<int>(length) + 1);
    if (range.end >= start)
        hksi_lua_pushlstring(s, str + start - 1, range.end - start + 1);
    else
        hksi_lua_pushlstring(s, DAT_142c4bb83, 0);
    return 1;
}
}
}
}   // namespace f4m_141a41410

// @f4 0x141a414d0
// hkbInternal::hks::stringChangeCase   lib-string.cpp:703
namespace f4m_141a414e0 {
void* hkbInternal_luaL_addchar(void*, int);
void* hkbInternal_luaL_buffinit(void*, void*);
void* hkbInternal_luaL_checklstring(void*, int, void*);
void* hkbInternal_luaL_pushresult(void*);

int hkbInternal_hks_stringChangeCase(void* apArg1, void* apArg2)
{
    void* tmp;
    unsigned char tmp2[544];
    tmp = 0;
    void* result = hkbInternal_luaL_checklstring(apArg1, 0 + 1, &tmp);
    hkbInternal_luaL_buffinit(apArg1, tmp2);
    __int64 value7 = 0;
    void* value8 = tmp;
    if (tmp != 0)
    {
        void* value3 = tmp;
        __int64 cur = 0;
        do
        {
            int result3 = ((int (*)(int))apArg2)(((signed char*)result)[cur]);
            hkbInternal_luaL_addchar(tmp2, result3);
            cur = cur + 1;
        } while (((unsigned __int64)(cur)) < (unsigned __int64)value3);
        value7 = cur;
        value8 = value3;
    }
    hkbInternal_luaL_pushresult(tmp2);
    return 1;
}
}   // namespace f4m_141a414e0

// @f4 0x141a41570
// hkbInternal::hks::toUpperWrapper   lib-string.cpp:718
namespace f4m_141a41580 {
// Same code as 0x140011710 (matched). Original name unknown.
extern void (*imp_toupper)(void);

void hkbInternal_hks_toUpperWrapper(void)
{
    imp_toupper();
    return;
}
}   // namespace f4m_141a41580

// @f4 0x141a41580
// hkbInternal::hks::string_upper   lib-string.cpp:723
namespace f4m_141a41590 {
void hkbInternal_hks_stringChangeCase(void*, void (*)());
void hkbInternal_hks_toUpperWrapper();

void hkbInternal_hks_string_upper(void* apArg1)
{
    hkbInternal_hks_stringChangeCase(apArg1, hkbInternal_hks_toUpperWrapper);
}
}   // namespace f4m_141a41590

// @f4 0x141a415a0
// hkbInternal::hks::toLowerWrapper   lib-string.cpp:728
namespace f4m_141a415b0 {
extern void (*imp_tolower)(void);

void hkbInternal_hks_toLowerWrapper(void)
{
    imp_tolower();
    return;
}
}   // namespace f4m_141a415b0

// @f4 0x141a415b0
// hkbInternal::hks::string_lower   lib-string.cpp:733
namespace f4m_141a415c0 {
void hkbInternal_hks_stringChangeCase(void*, void (*)());
void hkbInternal_hks_toLowerWrapper();

void hkbInternal_hks_string_lower(void* apArg1)
{
    hkbInternal_hks_stringChangeCase(apArg1, hkbInternal_hks_toLowerWrapper);
}
}   // namespace f4m_141a415c0

// @f4 0x141a415d0
// hkbInternal::hks::string_reverse   lib-string.cpp:738
namespace f4m_141a415e0 {
struct HksLuaState;
struct HksLuaBuffer {
    char data[0x220];
};

extern "C" const char* hkbInternal_luaL_checklstring(HksLuaState* L, int arg, uint64_t* len);
extern "C" void hkbInternal_luaL_buffinit(HksLuaState* L, HksLuaBuffer* B);
extern "C" void hkbInternal_luaL_addchar(HksLuaBuffer* B, char c);
extern "C" int hkbInternal_luaL_pushresult(HksLuaBuffer* B);

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 0x141a415e0
int string_reverse(HksLuaState* s)
{
    uint64_t len = 0;
    HksLuaBuffer b;
    const char* str = hkbInternal_luaL_checklstring(s, 1, &len);
    hkbInternal_luaL_buffinit(s, &b);
    const char* p = str + len - 1;
    if (p >= str) {
        do {
            hkbInternal_luaL_addchar(&b, *p);
            --p;
        } while (p >= str);
    }
    hkbInternal_luaL_pushresult(&b);
    return 1;
}

}
}
}   // namespace f4m_141a415e0

// @f4 0x141a41660
// hkbInternal::hks::dump_writer   lib-string.cpp:756
namespace f4m_141a41670 {
void hkbInternal_luaL_addlstring(void*, void*, void*, void*);

int hkbInternal_hks_dump_writer(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    hkbInternal_luaL_addlstring(apArg4, apArg2, apArg3, apArg4);
    return 0;
}
}   // namespace f4m_141a41670

// @f4 0x141a41680
// hkbInternal::hks::string_dump   lib-string.cpp:763
namespace f4m_141a41690 {
struct Local_141a41290;
struct Owner_141a41290;
struct Owner_141a41730;

struct Slot_141a41690 {
    uint32_t value;                  
    uint8_t unk04[0x0c];             
};

struct Context_141a41690 {
    uint8_t unk00[0x48];             
    Slot_141a41690* current;         
    Slot_141a41690* last;            
};

struct Local_141a41690 {
    uint8_t data[0x220];             
};

extern char hkbInternal_hks_dump_writer_2[];
extern const char DAT_142dfbda0[];
void hkbInternal_luaL_checktype(Owner_141a41730*,int,int);
void hkbInternal_luaL_buffinit(Owner_141a41290*,Local_141a41290*);
int hkbInternal_lua_dump(Context_141a41690* ctx, const void* callback, Local_141a41690* local);
int hkbInternal_luaL_error(Context_141a41690* ctx, const char* message);
void hkbInternal_luaL_pushresult(Local_141a41290*);

int hkbInternal_hks_string_dump(Context_141a41690* ctx)
{
    int count = 1;
    hkbInternal_luaL_checktype((Owner_141a41730*)ctx, count, count + 5);

    Slot_141a41690* last = ctx->last;
    Slot_141a41690* slot = ctx->current;
    Slot_141a41690* end = last + 1;
    while (slot < end) {
        slot->value = 0;
        ++slot;
    }
    ctx->current = end;

    Local_141a41690 local;
    hkbInternal_luaL_buffinit((Owner_141a41290*)ctx, (Local_141a41290*)&local);
    if (hkbInternal_lua_dump(ctx, hkbInternal_hks_dump_writer_2, &local))
        return hkbInternal_luaL_error(ctx, DAT_142dfbda0);
    hkbInternal_luaL_pushresult((Local_141a41290*)&local);
    return 1;
}
}   // namespace f4m_141a41690

// @f4 0x141a417d0
// hkbInternal::hks::struct_isdefined   lib-struct.cpp:45
namespace f4m_141a417e0 {
namespace hkbInternal {

struct lua_State;

namespace hks {
class InternString;
class StructProto;
namespace StructUtil {
const StructProto* findProto(lua_State* s, InternString* name);
}
} // namespace hks

const char* luaL_checklstring(lua_State* s, int narg, unsigned __int64* len);

enum HksObjectType {
    TBOOLEAN = 1
};

union HksValue {
    hks::InternString* str;
    int boolean;
    void* ptr;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

namespace hks {

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

} // namespace hks

struct lua_State {
    void* m_chunkHeaderNext;
    void* m_chunkHeaderSize;
    void* m_global;
    void* m_callStackRecords;
    void* m_callStackLastRecord;
    void* m_callStackCurrent;
    void* m_callStackCurrentLuaPc;
    void* m_callStackHookReturnAddr;
    void* m_callStackHookLevel;
    hks::ApiStack m_apistack;
};

namespace hks {

int struct_isdefined(lua_State* s);

// src: PC_PDB_2019 0x141a417e0
int struct_isdefined(lua_State* s) {
    luaL_checklstring(s, 1, 0);
    HksObject* base = s->m_apistack.base;
    hks::InternString* name = base->v.str;
    bool defined = StructUtil::findProto(s, name) != 0;
    HksObject* top = s->m_apistack.top;
    top->t = TBOOLEAN;
    top->v.boolean = defined ? 1 : 0;
    s->m_apistack.top = top + 1;
    return 1;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a417e0

// @f4 0x141a41830
// hkbInternal::hks::struct_describe   lib-struct.cpp:56
namespace f4m_141a41840 {
namespace hkbInternal
{
    namespace hks
    {
        class InternString
        {
        public:
            uint64_t m_lengthbits;
            uint32_t m_hash;
            uint32_t m_refCount;
            uint32_t m_flags;
            char m_data[1];
        };

        struct StructSlot
        {
            InternString* m_name;
            uint16_t m_structId;
            uint8_t m_type;
            uint8_t m_pad0b;
            uint32_t m_inherited;
            uint32_t m_location;
            uint32_t m_pad14;
        };

        class StructProto
        {
        public:
            uint64_t m_numSlots;
            uint32_t m_hasMeta;
            uint32_t m_isProxy;
            uint32_t m_pad10;
            uint16_t m_vmid;
            uint16_t m_pad16;
            InternString* m_name;
            StructSlot m_slots[1];

            const StructSlot& MetaSlot() const { return m_slots[1]; }
        };
    }

    struct HksObject
    {
        int32_t t;
        int32_t pad04;
        union
        {
            void* ptr;
            float number;
            int32_t boolean;
            hks::InternString* str;
        } v;
    };

    struct lua_State
    {
        uint8_t m_header[0x48];
        HksObject* m_top;
        HksObject* m_base;
    };
}

using hkbInternal::lua_State;
using hkbInternal::HksObject;
using hkbInternal::hks::InternString;
using hkbInternal::hks::StructProto;
using hkbInternal::hks::StructSlot;

const char* hkbInternal_luaL_checklstring(lua_State* s, int index, size_t* length);
const StructProto* hks_StructUtil_findProto(lua_State* s, InternString* name);
const StructProto* hks_StructUtil_findProto_2(lua_State* s, unsigned int id);
int hkbInternal_luaL_error(lua_State* s, const char* format, ...);
void hkbInternal_lua_createtable(lua_State* s, int narray, int nrec);
void hkbInternal_lua_concat(lua_State* s, int n);
void hkbInternal_hksi_lua_pushlstring(lua_State* s, const char* str, size_t length);
void hkbInternal_hksi_lua_setfield(lua_State* s, int index, const char* key);
void hkbInternal_hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

extern const char* DAT_14383b5e0[];

namespace
{
    inline const char* getstr(const InternString* str)
    {
        return str->m_data;
    }

    inline void pushnil(lua_State* s)
    {
        HksObject* top = s->m_top;
        top->t = 0;
        s->m_top = top + 1;
    }

    inline void pushstring(lua_State* s, const char* str)
    {
        if (str == 0)
            pushnil(s);
        else
            hkbInternal_hksi_lua_pushlstring(s, str, strlen(str));
    }

    inline void pushboolean(lua_State* s, int value)
    {
        HksObject* top = s->m_top;
        top->v.boolean = value != 0;
        top->t = 1;
        s->m_top = top + 1;
    }

    inline void removeAt(lua_State* s, int index)
    {
        HksObject* top = s->m_top;
        for (int i = index; i < 0; ++i)
            top[i] = top[i + 1];
        s->m_top = top - 1;
    }
}

namespace hkbInternal
{
    namespace hks
    {
        // src: PC_PDB_2019 0x141a41840
        // Builds a table describing a registered structure: name, proxy flag, vm id, meta type and slot types.
        int struct_describe(lua_State* s)
        {
            hkbInternal_luaL_checklstring(s, 1, 0);
            const StructProto* proto = hks_StructUtil_findProto(s, s->m_base->v.str);
            if (proto == 0)
                return hkbInternal_luaL_error(s, "Structure '%s' is not defined.", getstr(s->m_base->v.str));

            hkbInternal_lua_createtable(s, 0, 0);
            pushstring(s, getstr(proto->m_name));
            hkbInternal_hksi_lua_setfield(s, 2, "__name");
            if (proto->m_isProxy != 0)
            {
                pushboolean(s, 1);
                hkbInternal_hksi_lua_setfield(s, 2, "__proxytable");
            }
            {
                HksObject* top = s->m_top;
                top->v.number = (float)proto->m_vmid;
                top->t = 3;
                s->m_top = top + 1;
            }
            hkbInternal_hksi_lua_setfield(s, 2, "__vmid");
            if (proto->m_hasMeta != 0)
            {
                uint8_t metaType = proto->MetaSlot().m_type;
                if (metaType == 12)
                {
                    hkbInternal_hksi_lua_pushlstring(s, "structure ", 10);
                    pushstring(s, getstr(hks_StructUtil_findProto_2(s, proto->MetaSlot().m_structId)->m_name));
                    hkbInternal_lua_concat(s, 2);
                }
                else if (metaType == 5)
                    pushstring(s, "table");
                else
                    pushstring(s, "object");
                hkbInternal_hksi_lua_setfield(s, 2, "__meta");
            }

            for (unsigned int i = 0; i < proto->m_numSlots; ++i)
            {
                const StructSlot& slot = proto->m_slots[i];
                if (slot.m_inherited == 0)
                {
                    pushstring(s, getstr(slot.m_name));
                    uint8_t type = slot.m_type;
                    if (type == 12)
                    {
                        hkbInternal_hksi_lua_pushlstring(s, "structure ", 10);
                        pushstring(s, getstr(hks_StructUtil_findProto_2(s, slot.m_structId)->m_name));
                        hkbInternal_lua_concat(s, 2);
                    }
                    else if (type == 0)
                        pushstring(s, "object");
                    else
                        pushstring(s, DAT_14383b5e0[type]);
                    hkbInternal_hks_obj_settable(s, s->m_base + 1, s->m_top - 2, s->m_top - 1);
                    s->m_top -= 2;
                }
            }

            removeAt(s, -(int)(s->m_top - s->m_base));
            return 1;
        }
    }
}
}   // namespace f4m_141a41840

// @f4 0x141a41bc0
// hkbInternal::hks::struct_create   lib-struct.cpp:128
namespace f4m_141a41bd0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace hkbInternal {
namespace hks {
struct InternString
{
    uint8_t pad0[0x14];
    char m_data[1];
};
}

struct HksObject
{
    unsigned int t;
    hks::InternString* v; // HksValue
};

namespace hks {
struct ApiStack
{
    HksObject* top;
    HksObject* base;
};
}

struct lua_State
{
    uint8_t pad0[0x48];
    hks::ApiStack m_apistack;
};
}

void* hkbInternal_hksi_hks_createstruct(hkbInternal::lua_State*, void*);
void* hks_StructUtil_findProto(hkbInternal::lua_State*, hkbInternal::hks::InternString*);
void* hkbInternal_luaL_checklstring(hkbInternal::lua_State*, int, unsigned __int64*);
int hkbInternal_luaL_error(hkbInternal::lua_State*, const char*, ...);

namespace hkbInternal {
namespace hks {
// src: PC_PDB_2019 0x141a41bd0
int struct_create(lua_State* s)
{
    hkbInternal_luaL_checklstring(s, 1, 0);
    void* proto = hks_StructUtil_findProto(s, s->m_apistack.base->v);
    if (proto == 0)
    {
        return hkbInternal_luaL_error(s, "Structure '%s' is not defined.", s->m_apistack.base->v->m_data);
    }
    hkbInternal_hksi_hks_createstruct(s, proto);
    return 1;
}
}
}
}   // namespace f4m_141a41bd0

// @f4 0x141a41c30
// hkbInternal::hks::table_concat   lib-table.cpp:19
namespace f4m_141a41c40 {
namespace hkbInternal {

struct HksObject {
    int type;
    char pad[0xc];
};

struct lua_State {
    char pad[0x48];
    HksObject* top;
    HksObject* base;
};

struct luaL_Buffer {
    char storage[0x220];
};

void hksL_checktable(lua_State*, int);
const char* luaL_optlstring(lua_State*, int, const char*, size_t*);
int luaL_optinteger(lua_State*, int, int);
size_t hks_obj_objlen(lua_State*, const HksObject*);
void hks_obj_rawgeti(lua_State*, const HksObject*, int, HksObject*);
void luaL_buffinit(lua_State*, luaL_Buffer*);
void luaL_addlstring(luaL_Buffer*, const char*, size_t);

extern "C" {
void hkbInternal_luaL_addvalue(luaL_Buffer*);
void hkbInternal_luaL_pushresult(luaL_Buffer*);
}

namespace hks {

// src: PC_PDB_2019 0x141a41c40
int table_concat(lua_State* s)
{
    hksL_checktable(s, 1);
    size_t len = 0;
    const char* sep = luaL_optlstring(s, 2, "", &len);
    int b = luaL_optinteger(s, 3, 1);
    size_t n = 0;
    if (s->base < s->top)
        n = hks_obj_objlen(s, s->base);
    int e = luaL_optinteger(s, 4, (int)n);
    luaL_Buffer buf;
    luaL_buffinit(s, &buf);
    if (b <= e) {
        size_t seplen = len;
        for (; b <= e; ++b) {
            HksObject* top = s->top;
            hks_obj_rawgeti(s, s->base, b, top);
            s->top = top + 1;
            hkbInternal_luaL_addvalue(&buf);
            if (b < e)
                luaL_addlstring(&buf, sep, seplen);
        }
    }
    hkbInternal_luaL_pushresult(&buf);
    return 1;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a41c40

// @f4 0x141a422c0
// hkbInternal::hks::table_maxn   lib-table.cpp:167
namespace f4m_141a422d0 {
namespace hkbInternal
{
struct hksInstruction;

union HksValue
{
    uint64_t bits;
    float number;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks
{
struct GenericChunkHeader
{
    uint64_t uiUnknown00;
};

struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader* m_next;
};

struct HksGlobal;

struct CallStack
{
    struct ActivationRecord;
    ActivationRecord* uiUnknown00;
    ActivationRecord* uiUnknown08;
    ActivationRecord* uiUnknown10;
    const hksInstruction* uiUnknown18;
    const hksInstruction* uiUnknown20;
    int uiUnknown28;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

void hksL_checktable(lua_State* s, int index);
void hks_obj_next(lua_State* s, const HksObject* table, HksObject* key, HksObject* value);
float hks_obj_tonumber(lua_State* s, const HksObject* object);

inline int lua_nextT(lua_State* s, int idx)
{
    const HksObject* table = s->m_apistack.base + (idx - 1);
    HksObject* key = s->m_apistack.top - 1;
    HksObject* value = key + 1;
    hks_obj_next(s, table, key, value);
    s->m_apistack.top = value + 1;
    if ((key->t & 0xf) == 0)
    {
        s->m_apistack.top -= 2;
        return 0;
    }
    return 1;
}

inline void lua_popT(lua_State* s, int n)
{
    s->m_apistack.top -= n;
}

inline float lua_tonumberT(lua_State* s, int idx)
{
    const HksObject* o = s->m_apistack.top + idx;
    if (o < s->m_apistack.base)
        return 0.0f;
    return hks_obj_tonumber(s, o);
}

inline void lua_settopT(lua_State* s, int index)
{
    if (index >= 0)
    {
        HksObject* top = s->m_apistack.top;
        HksObject* end = s->m_apistack.base + index;
        for (; top < end; ++top)
            top->t = 0;
        s->m_apistack.top = end;
    }
    else
        s->m_apistack.top += index + 1;
}

inline void lua_pushnilT(lua_State* s)
{
    HksObject* top = s->m_apistack.top;
    top->t = 0;
    s->m_apistack.top = top + 1;
}

inline void lua_pushnumberT(lua_State* s, float n)
{
    HksObject* top = s->m_apistack.top;
    top->t = 3;
    top->v.number = n;
    s->m_apistack.top = top + 1;
}

namespace hks
{
// src: PC_PDB_2019 0x141a422d0
int table_maxn(lua_State* s)
{
    float maximum = 0.0f;
    hksL_checktable(s, 1);
    lua_settopT(s, 1);
    lua_pushnilT(s);
    while (lua_nextT(s, 1))
    {
        const HksObject* value = s->m_apistack.top - 1;
        lua_popT(s, 1);
        const HksObject* base = s->m_apistack.base;
        const HksObject* key = value - 1;
        if ((key < base ? 0 : (key->t & 0xf)) != 3)
            continue;
        const float index = lua_tonumberT(s, -1);
        if (index > maximum)
            maximum = index;
    }
    lua_settopT(s, 0);
    lua_pushnumberT(s, maximum);
    return 1;
}
}
}
}   // namespace f4m_141a422d0

// @f4 0x141a42440
// hkbInternal::hks::lessthan   lib-table.cpp:197
namespace f4m_141a42450 {
// Havok Script (hks) table library: sort_comp, as Lua 5.1's ltablib.c, with the hks stack inlines.
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        union
        {
            void* v;
            int b;
        };
    };

    struct lua_State
    {
        uint8_t pad0000[0x48];
        HksObject* m_top;    // 0x48
        HksObject* m_base;   // 0x50
    };

    enum
    {
        LUA_TNIL = 0,
        LUA_TBOOLEAN = 1
    };

    int hksi_lua_lessthan(lua_State* L, int index1, int index2);
    void hksi_lua_pushvalue(lua_State* L, int idx);
    void lua_call(lua_State* L, int nargs, int nresults);

    // the function argument (stack slot 2)
    __forceinline void hks_pushsortfunction(lua_State* L)
    {
        const HksObject* fn = L->m_base + 1;
        HksObject* top = L->m_top;
        *top = *fn;
        L->m_top = top + 1;
    }

    // move the top value down to slot -3
    __forceinline void hks_insert3(lua_State* L)
    {
        HksObject* __restrict top = L->m_top;
        HksObject c = *(top + (-1));
        top[-1] = top[-2];
        top[-2] = top[-3];
        top[-3] = c;
        L->m_top = top;
    }

    __forceinline int hksi_lua_toboolean(lua_State* L, int idx)
    {
        const HksObject* o = L->m_top + idx;
        if (o < L->m_base)
            return 0;
        int t = o->t & 0xf;
        return !(t == LUA_TNIL || (t == LUA_TBOOLEAN && o->b == 0));
    }
}

// src: PC_PDB_2019 0x141a42450
int hkbInternal_hks_lessthan(hkbInternal::lua_State* L, int a, int b, int noFunction)   // sort_comp
{
    using namespace hkbInternal;
    if (noFunction)   // no function? use the standard comparison
        return hksi_lua_lessthan(L, a, b);
    hksi_lua_pushvalue(L, a);
    if (b < 0)
        --b;
    hksi_lua_pushvalue(L, b);
    hks_pushsortfunction(L);
    hks_insert3(L);
    lua_call(L, 2, 1);
    int res = hksi_lua_toboolean(L, -1);
    L->m_top -= 1;
    return res;
}
}   // namespace f4m_141a42450

// @f4 0x141a42ca0
// hkbInternal::getluaL_RegSize   vm-aux.cpp:1133
namespace f4m_141a42cb0 {
int hkbInternal_getluaL_RegSize(int64_t *argument1)
{
  int64_t value1;
  int value2;

  value2 = 0;
  value1 = *argument1;
  while (value1 != 0) {
    argument1 = argument1 + 2;
    value2 = value2 + 1;
    value1 = *argument1;
  }
  return value2;
}
}   // namespace f4m_141a42cb0

// @f4 0x141a42cd0
// hkbInternal::hksI_openlib   vm-aux.cpp:1143
namespace f4m_141a42ce0 {
namespace hkbInternal {
union HksValue { void *pointer; float number; };
struct HksObject { unsigned t; HksValue v; };
struct lua_State {
    char callState[72];
    struct ApiStack { HksObject *top, *base; } m_apistack;
    void removeSecond() {
        HksObject *top = m_apistack.top;
        for (int i = -2; i < 0; ++i)
            top[i] = top[i + 1];
        m_apistack.top = top - 1;
    }
};
typedef int (*lua_CFunction)(lua_State*);
struct luaL_Reg { const char *name; lua_CFunction func; };
const char* luaL_findtable(lua_State*, int, const char*, int);
void hksi_lua_pushlstring(lua_State*, const char*, size_t);
HksObject hks_obj_getfield(lua_State*, HksObject, HksObject);
int luaL_error(lua_State*, const char*, ...);
void hksi_lua_setfield(lua_State*, int, const char*);
void hksi_lua_insert(lua_State*, int);
void hksi_lua_pushvalue(lua_State*, int);
int hkss_stringPrint(char*, size_t, const char*, ...);
void hks_pushcclosure(lua_State*, lua_CFunction, int, const char*, int, int);
}
using namespace hkbInternal;
extern int hkbInternal_getluaL_RegSize(const luaL_Reg* functions);
void hkbInternal_hksI_openlib(lua_State *s, const char *libname, const luaL_Reg *functions, int nup, int isHksFunc) {
    lua_State::ApiStack &stack = s->m_apistack;
    if (libname) {
        luaL_findtable(s, -10000, "_LOADED", 1);
        HksObject table = stack.top[-1];
        hksi_lua_pushlstring(s, libname, strlen(libname));
        HksObject field = hks_obj_getfield(s, table, stack.top[-1]);
        HksObject *out = stack.top;
        stack.top = out - 1;
        out--;
        *out++ = field;
        stack.top = out;
        HksObject *top = stack.top - 1;
        if (top < stack.base || ((top->t & 15) != 5 && (top->t & 15) != 12)) {
            --stack.top;
            if (luaL_findtable(s, -10002, libname, hkbInternal_getluaL_RegSize(functions)))
                luaL_error(s, "name conflict for module '%s'", libname);
            HksObject *dest = stack.top;
            *dest = dest[-1];
            stack.top = dest + 1;
            hksi_lua_setfield(s, -3, libname);
        }
        s->removeSecond();
        hksi_lua_insert(s, -(nup + 1));
    }
    const char *name;
    for (; (name = functions->name) != 0; ++functions) {
        for (int i = 0; i < nup; ++i)
            hksi_lua_pushvalue(s, -nup);
        char fullName[512];
        if (libname) {
            hkss_stringPrint(fullName, sizeof(fullName), "%s.%s", libname, functions->name);
            name = fullName;
        }
        hks_pushcclosure(s, functions->func, nup, name, isHksFunc, 0);
        hksi_lua_setfield(s, -(nup + 2), functions->name);
    }
    stack.top -= nup;
}
}   // namespace f4m_141a42ce0

// @f4 0x141a431d0
// hkbInternal::stackObjectToString   vm-core.cpp:1256
namespace f4m_141a431e0 {
// src: PC_PDB_2019 0x141a431e0
namespace hkbInternal {
struct lua_State;
namespace hks {
class InternString;
// Jenkins lookup3 (big-endian byte order) over at most the first 31 characters
__forceinline unsigned int stringHash(char const* str, unsigned __int64 length)
{
    unsigned __int64 n = length < 31 ? length : 31;
    unsigned int a, b, c;
    a = b = c = (unsigned int)length + 0x6b6f7265u;
    if (n > 12) {
        a += *(const unsigned int*)(str);
        b += *(const unsigned int*)(str + 4);
        c += *(const unsigned int*)(str + 8);
        a -= c; a ^= _rotl(c, 4);  c += b;
        b -= a; b ^= _rotl(a, 6);  a += c;
        c -= b; c ^= _rotl(b, 8);  b += a;
        a -= c; a ^= _rotl(c, 16); c += b;
        b -= a; b ^= _rotr(a, 13); a += c;
        c -= b; c ^= _rotl(b, 4);  b += a;
        n -= 12; str += 12;
    }
    if (n > 12) {
        a += *(const unsigned int*)(str);
        b += *(const unsigned int*)(str + 4);
        c += *(const unsigned int*)(str + 8);
        a -= c; a ^= _rotl(c, 4);  c += b;
        b -= a; b ^= _rotl(a, 6);  a += c;
        c -= b; c ^= _rotl(b, 8);  b += a;
        a -= c; a ^= _rotl(c, 16); c += b;
        b -= a; b ^= _rotr(a, 13); a += c;
        c -= b; c ^= _rotl(b, 4);  b += a;
        n -= 12; str += 12;
    }
    switch (n) {
    case 12: c += *(const unsigned int*)(str + 8); b += *(const unsigned int*)(str + 4); a += *(const unsigned int*)(str); break;
    case 11: c += (unsigned int)(unsigned char)str[10] << 8;
    case 10: c += (unsigned int)(unsigned char)str[9] << 16;
    case 9:  c += (unsigned int)(unsigned char)str[8] << 24;
    case 8:  b += *(const unsigned int*)(str + 4); a += *(const unsigned int*)(str); break;
    case 7:  b += (unsigned int)(unsigned char)str[6] << 8;
    case 6:  b += (unsigned int)(unsigned char)str[5] << 16;
    case 5:  b += (unsigned int)(unsigned char)str[4] << 24;
    case 4:  a += *(const unsigned int*)(str); break;
    case 3:  a += (unsigned int)(unsigned char)str[2] << 8;
    case 2:  a += (unsigned int)(unsigned char)str[1] << 16;
    case 1:  a += (unsigned int)(unsigned char)str[0] << 24; break;
    case 0:  return c;
    }
    c ^= b; c -= _rotl(b, 14);
    a ^= c; a -= _rotl(c, 11);
    b ^= a; b -= _rotr(a, 7);
    c ^= b; c -= _rotl(b, 16);
    a ^= c; a -= _rotl(c, 4);
    b ^= a; b -= _rotl(a, 14);
    c ^= b; c -= _rotr(b, 8);
    return c;
}

class StringTable {
public:
    InternString* internHashed(lua_State* s, char const* str, unsigned __int64 length, unsigned int hash);
    __forceinline InternString* intern(lua_State* s, char const* str, unsigned __int64 length)
    {
        return internHashed(s, str, length, stringHash(str, length));
    }
};
}
struct HksGlobal {
    char m_unknown000[0x1a8];
    hks::StringTable m_stringTable;  // 0x1a8
};
struct lua_State {
    void* m_unknown00;
    void* m_unknown08;
    HksGlobal* m_global;  // 0x10
};
struct HksObject {
    unsigned int t;  // low 4 bits: type tag
    union {
        float number;
        hks::InternString* str;
    } v;
};
int hkss_stringPrint(char* buffer, unsigned __int64 size, char const* format, ...);


hks::InternString* stackObjectToString(lua_State* s, HksObject* src)
{
    if ((src->t & 0xf) == 3) {
        char buff[0x100];
        unsigned __int64 length = hkss_stringPrint(buff, sizeof(buff), "%0.8g", (double)src->v.number);
        hks::StringTable& table = s->m_global->m_stringTable;
        src->v.str = table.intern(s, buff, length);
        src->t = 4;
    }
    return (src->t & 0xf) == 4 ? src->v.str : 0;
}
}
}   // namespace f4m_141a431e0

// @f4 0x141a434c0
// hkbInternal::concatenateStrings   vm-core.cpp:1282
namespace f4m_141a434d0 {
// src: PC_PDB_2019 (Havok Script internals). Stand-in types: only the members this function touches.
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString
        {
        public:
            void* m_next;                         // 00
            unsigned __int64 m_lengthbits;        // 08
            unsigned int m_hash;                  // 10
            char m_data[1];                       // 14

            unsigned __int64 getLength() const { return m_lengthbits & 0x3FFFFFFFFFFFFFFFull; }
            static InternString* getStringMemory(lua_State* s, unsigned __int64 length);
        };

        enum AllocTypes
        {
            HKS_ALLOC_STRING = 0x1c
        };

        class MemoryManager
        {
        public:
            void release(void* p, unsigned __int64 size, AllocTypes type);
        };

        class StringTable
        {
        public:
            InternString* intern_inplace(lua_State* s, InternString* str, unsigned __int64 length);
        };
    }

    struct HksObject
    {
        unsigned int t;                           // 00
        union
        {
            void* ptr;
            hks::InternString* str;
        } v;                                      // 08
    };

    struct HksGlobal
    {
        hks::MemoryManager m_memoryManager;       // 000
        char m_pad1[0x1a8 - 1];
        hks::StringTable m_stringTable;           // 1a8
    };

    struct ApiStack
    {
        HksObject* top;                           // 00
        HksObject* base;                          // 08
    };

    struct lua_State
    {
        void* m_header[2];                        // 00
        HksGlobal* m_global;                      // 10
        char m_pad18[0x48 - 0x18];
        ApiStack m_apistack;                      // 48
    };


}

hkbInternal::hks::InternString* hkbInternal_stackObjectToString(hkbInternal::lua_State* s, hkbInternal::HksObject* obj);

namespace hkbInternal
{
    inline HksObject* index2adr(lua_State* s, int idx)
    {
        if (idx > 0)
            return s->m_apistack.base + idx - 1;
        return s->m_apistack.top + idx;
    }

    // src: PC_PDB_2019 0x141a434d0
    int concatenateStrings(lua_State* s, int maxItems)
    {
        int i = 1;
        unsigned __int64 totalLength = 0;
        for (; i <= maxItems; ++i)
        {
            hks::InternString* str = hkbInternal_stackObjectToString(s, index2adr(s, -i));
            if (!str)
                break;
            totalLength += str->getLength();
        }
        int numItems = i - 1;
        HksObject* first = s->m_apistack.top - numItems;
        hks::InternString* result = hks::InternString::getStringMemory(s, totalLength);
        char* dest = result->m_data;
        for (HksObject* o = first; o < s->m_apistack.top; ++o)
        {
            hks::InternString* str = o->v.str;
            unsigned __int64 len = str->getLength();
            memcpy(dest, str->m_data, len);
            dest += len;
        }
        *dest = 0;
        hks::InternString* interned = s->m_global->m_stringTable.intern_inplace(s, result, totalLength);
        if (result != interned)
        {
            s->m_global->m_memoryManager.release(result, result->getLength() + 0x1b, hks::HKS_ALLOC_STRING);
            result = interned;
        }
        s->m_apistack.top = first + 1;
        first->v.str = result;
        first->t = 4;
        return numItems;
    }
}
}   // namespace f4m_141a434d0

// @f4 0x141a44180
// hkbInternal::LuaPlus::LuaObject::SetByType<int const ,float const ,0>   luaobject.cpp:246
namespace f4m_141a44190 {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    union
    {
        float n;
        void* p;
    } v;
};

struct lua_State;

namespace hks {
struct CallStack
{
    void growApiStack(lua_State* s, int n);
};
}

struct lua_State
{
    char header[0x18];
    hks::CallStack callStack;   // 0x18
    char pad[0x48 - 0x18 - 1];
    HksObject* top;             // 0x48
    char pad2[0x58 - 0x50];
    HksObject* limit;           // 0x58

};

void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

// Havok Script API-stack pushes (type 3 = number).
inline void hksi_pushobject(lua_State* s, const HksObject& o)
{
    HksObject* top = s->top;
    *top = o;
    s->top = top + 1;
}

inline void hksi_pushnumber(lua_State* s, float n)
{
    HksObject* top = s->top;
    top->t = 3;
    top->v.n = n;
    s->top = top + 1;
}

namespace LuaPlus {

class LuaObject
{
public:
    template <class K, class V, int N> void SetByType(K key, V val);

    lua_State* m_state;         // 0x00
    HksObject m_object;         // 0x08
    LuaObject* m_next;          // 0x18
    LuaObject* m_prev;          // 0x20
};

// src: PC_PDB_2019 0x141a44190
template <>
void LuaObject::SetByType<const int, const float, 0>(const int key, const float val)
{
    lua_State* s = m_state;
    if (s->top + 3 > s->limit)
        s->callStack.growApiStack(s, 3);
    hksi_pushobject(s, m_object);
    hksi_pushnumber(s, (float)key);
    hksi_pushnumber(s, val);
    hks_obj_settable(s, s->top - 3, s->top - 2, s->top - 1);
    s->top -= 3;
}

}
}
}   // namespace f4m_141a44190

// @f4 0x141a44450
// hkbInternal::LuaPlus::LuaObject::SetByType<int const ,void *,0>   luaobject.cpp:246
namespace f4m_141a44460 {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(KeyT key, ValueT value);

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a44460
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(KeyT key, ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const int, void*, 0>(int key, void* value);
}   // namespace f4m_141a44460

// @f4 0x141a44690
// hkbInternal::LuaPlus::LuaObject::SetByType<hkbInternal::LuaPlus::LuaObject const &,float const ,0>   luaobject.cpp:246
namespace f4m_141a446a0 {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(const KeyT key, const ValueT value);

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a446a0
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(const KeyT key, const ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const hkbInternal::LuaPlus::LuaObject&, const float, 0>(const hkbInternal::LuaPlus::LuaObject& key, float value);
}   // namespace f4m_141a446a0

// @f4 0x141a44960
// hkbInternal::LuaPlus::LuaObject::SetByType<hkbInternal::LuaPlus::LuaObject const &,void *,0>   luaobject.cpp:246
namespace f4m_141a44970 {
namespace hkbInternal
{
	struct lua_State;

	struct HksObject
	{
		unsigned int t;
		void* v;
	};

	namespace hks
	{
		class CallStack
		{
		public:
			void growApiStack(lua_State* s, int n);

			void* m_records;
			void* m_lastrecord;
			void* m_current;
			void* m_current_lua_pc;
			void* m_hook_return_addr;
			int m_hook_level;
		};

		struct ApiStack
		{
			HksObject* top;
			HksObject* base;
			HksObject* alloc_top;
			HksObject* bottom;
		};
	}

	struct lua_State
	{
		void* m_pad00[3];
		hks::CallStack m_callStack;
		hks::ApiStack m_apistack;
	};

	void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

	enum HksObjectType
	{
		TLIGHTUSERDATA = 2
	};

	namespace LuaPlus
	{
		class LuaObject
		{
		public:
			template <typename KeyT, typename ValueT, int N>
			void SetByType(KeyT key, ValueT val);

			lua_State* L;
			HksObject m_object;
		};

		inline void checkStack(lua_State* L, int n)
		{
			if (L->m_apistack.top + n > L->m_apistack.alloc_top)
			{
				L->m_callStack.growApiStack(L, n);
			}
		}

		inline void pushLightUserData(lua_State* L, void* p)
		{
			HksObject* const top = L->m_apistack.top;
			top->v = p;
			top->t = TLIGHTUSERDATA;
			L->m_apistack.top = top + 1;
		}

		inline void pushObject(lua_State* L, const HksObject& obj)
		{
			HksObject* const top = L->m_apistack.top;
			*top = obj;
			L->m_apistack.top = top + 1;
		}

		// src: PC_PDB_2019 0x141a44970
		template <>
		void LuaObject::SetByType<const LuaObject&, void*, 0>(const LuaObject& key, void* const val)
		{
			lua_State* const s = L;
			checkStack(s, 3);
			pushObject(s, m_object);
			pushObject(s, key.m_object);
			pushLightUserData(s, val);
			hks_obj_settable(s, s->m_apistack.top - 3, s->m_apistack.top - 2, s->m_apistack.top - 1);
			s->m_apistack.top -= 3;
		}
	}
}
}   // namespace f4m_141a44970

// @f4 0x141a465c0
// hkbInternal::hks::BytecodeReader::Reader::readBytes<0>   bytecodereader.cpp:82
namespace f4m_141a465d0 {
struct Stream_141a465d0
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t available;             
    uint64_t unk28;                 
    uint32_t unk30;                 
    uint32_t unk34;                 
    uint64_t unk38;                 
    uint64_t unk40;                 
    uint64_t unk48;                 
    uint64_t consumed;              
};

void BytecodeReader_Reader_getMore(Stream_141a465d0* stream);
void BytecodeReader_Reader_signalError(Stream_141a465d0* stream, const char* message);

int BytecodeReader_Reader_readBytes_2(Stream_141a465d0* stream, uint64_t unused, uint64_t count)
{
    uint64_t available = stream->available;
    if (available >= count) {
        stream->unk28 += count;
        stream->available = available - count;
        stream->consumed += count;
        return 1;
    }

    if (count == 0)
        return 1;

    for (;;) {
        uint64_t remaining = stream->available;
        if (remaining != 0) {
            uint64_t chunk = remaining;
            if (chunk > count)
                chunk = count;
            stream->unk28 += chunk;
            stream->consumed += chunk;
            stream->available = remaining - chunk;
            count -= chunk;
            if (count == 0)
                return 1;
        }
        BytecodeReader_Reader_getMore(stream);
        if (stream->unk30 == 1) {
            BytecodeReader_Reader_signalError(stream, "unexpected end");
            return 0;
        }
        if (count == 0)
            return 1;
    }
}
}   // namespace f4m_141a465d0

// @f4 0x141a48750
// hkbInternal::hks::DebugInstance_restorePC::DebugInstance_restorePC   debuginstance.h:157
namespace f4m_141a48760 {
extern uint64_t hks_CallStack_getPC(uint64_t, uint64_t, uint64_t);

int64_t * hks_DebugInstance_restorePC_ctor(int64_t *argument1,int64_t argument2)
{
  uint32_t value1;
  int64_t value2;

  *argument1 = argument2;
  value1 = (uint32_t)((*(int64_t *)(argument2 + 0x28) - *(int64_t *)(argument2 + 0x18)) / 0x18);
  *(uint32_t *)(argument1 + 1) = value1;
  value2 = hks_CallStack_getPC((uint64_t)(argument2 + 0x18), (uint64_t)(argument2), (uint64_t)(value1));
  argument1[2] = value2;
  return argument1;
}
}   // namespace f4m_141a48760

// @f4 0x141a4a930
// hkbInternal::hks::CompilerFuncObject::~CompilerFuncObject
namespace f4m_141a4a940 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    uint8_t pad38[0x20];
    unsigned char m58; // +0x58
    uint8_t pad59[0x8f];
    unsigned char me8; // +0xe8
    uint8_t pade9[0x931f];
    unsigned char m9408; // +0x9408
};

extern unsigned char DAT_142df7628[];
void hks_HksCharacterBuffer_dtor(void*);
void hks_CodeGenerator_dtor(void*);
void hks_Preprocessor_dtor(void*);

void* hks_CompilerFuncObject_dtor(Object* apArg1)
{
    hks_Preprocessor_dtor(&apArg1->m9408);
    hks_CodeGenerator_dtor(&apArg1->me8);
    hks_HksCharacterBuffer_dtor(&apArg1->m58);
    apArg1->m30 = DAT_142df7628;
    return DAT_142df7628;
}
}   // namespace f4m_141a4a940

// @f4 0x141a4b300
// hkbInternal::hks::CompilerFuncObject::`scalar deleting destructor'
namespace f4m_141a4b310 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    uint8_t pad38[0x20];
    unsigned char m58; // +0x58
    uint8_t pad59[0x8f];
    unsigned char me8; // +0xe8
    uint8_t pade9[0x931f];
    unsigned char m9408; // +0x9408
};

extern unsigned char DAT_142df7628[];
void op_delete(void*);
void hks_HksCharacterBuffer_dtor(void*);
void hks_CodeGenerator_dtor(void*);
void hks_Preprocessor_dtor(void*, int);

void* hks_CompilerFuncObject_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    hks_Preprocessor_dtor(&apArg1->m9408, apArg2);
    hks_CodeGenerator_dtor(&apArg1->me8);
    hks_HksCharacterBuffer_dtor(&apArg1->m58);
    apArg1->m30 = DAT_142df7628;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141a4b310

// @f4 0x141a4bb90
// hkbInternal::hks::Breakpoint::Init   breakpoint.h:59
namespace f4m_141a4bba0 {
extern void hkbInternal_hkss_stringCopy(uint64_t, uint64_t, uint64_t);

void hks_Breakpoint_Init(int64_t argument1,uint64_t argument2,uint32_t argument3)
{
  hkbInternal_hkss_stringCopy((uint64_t)(argument1), (uint64_t)(0x200), (uint64_t)(argument2));
  *(uint32_t *)(argument1 + 0x420) = argument3;
  *(uint8_t *)(argument1 + 0x200) = 0;
  *(uint64_t *)(argument1 + 0x400) = 0;
  *(uint64_t *)(argument1 + 0x408) = 0;
  *(uint64_t *)(argument1 + 0x410) = 0;
  *(uint64_t *)(argument1 + 0x418) = 0;
  *(uint64_t *)(argument1 + 0x424) = 0;
  *(uint32_t *)(argument1 + 0x42c) = 2;
  return;
}
}   // namespace f4m_141a4bba0

// @f4 0x141a4bde0
// hkbInternal::hks::Breakpoint::Matches   breakpoint.h:30
namespace f4m_141a4bdf0 {
struct Object;

struct Object
{
    uint8_t pad0[0x420];
    int m420; // +0x420
};

unsigned char hks_Breakpoint_SameFileAs(Object*, void*, int);

bool hks_Breakpoint_Matches(Object* apArg1, void* apArg2, int apArg3)
{
    if (apArg3 != apArg1->m420)
    {
        return 0;
    }
    return ((hks_Breakpoint_SameFileAs(apArg1, apArg2, apArg3)) != 0);
}
}   // namespace f4m_141a4bdf0

// @f4 0x141a4c910
// hkbInternal::hks::MemoryBuffer::Write   lib-serialize.h:39
namespace f4m_141a4c920 {
extern void hks_MemoryBuffer_grow(uint64_t);

uint64_t hks_MemoryBuffer_Write(uint64_t argument1,uint8_t *argument2,int64_t argument3,int64_t *argument4)
{
  for (; argument3 != 0; argument3 = argument3 + -1) {
    if (argument4[2] == argument4[1]) {
      hks_MemoryBuffer_grow((uint64_t)(argument4));
    }
    *(uint8_t *)(argument4[2] + *argument4) = *argument2;
    argument4[2] = argument4[2] + 1;
    argument2 = argument2 + 1;
  }
  return 0;
}
}   // namespace f4m_141a4c920

// @f4 0x141a4cfb0
// hkbInternal::hks::CompilerFuncObject::compile   compilerinterface.cpp:182
namespace f4m_141a4cfc0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;

struct Object
{
    uint8_t pad0[0xae10];
    void* mae10; // +0xae10
    unsigned char mae18; // +0xae18
};

void hkbInternal_hks_runProtectedAndFixStack(void*, void (*)(), void*, int);
void hkbInternal_hks_CompilerFuncInner();

void hks_CompilerFuncObject_compile(Object* apArg1, void* apArg2)
{
    StackObj20 tmp;
    tmp.m0 = &apArg1->mae18;
    tmp.m8 = apArg1->mae10;
    hkbInternal_hks_runProtectedAndFixStack(apArg2, hkbInternal_hks_CompilerFuncInner, &tmp, 1);
}
}   // namespace f4m_141a4cfc0

// @f4 0x141a4d580
// hkbInternal::hks::HashTable::countArrayKeys   table.cpp:1548
namespace f4m_141a4d590 {
// src: PC_PDB_2019 0x141a4d590
namespace hkbInternal { namespace hks {

struct HksObject
{
    unsigned int t;
    unsigned int pad;
    void* v;
};

inline bool hks_obj_isnil(HksObject obj) { return (obj.t & 0xf) == 0; }

struct HashTable
{
    char pad[0x28];
    HksObject* m_array;          // +0x28
    unsigned int m_arraySize;    // +0x30
protected:
    unsigned int countArrayKeys(unsigned int* const slicedIntCount);
};

unsigned int HashTable::countArrayKeys(unsigned int* const slicedIntCount)
{
    unsigned int lg;
    unsigned int ttlg;
    unsigned int ause = 0;
    unsigned int i = 1;
    for (lg = 0, ttlg = 1; lg < 24; lg++, ttlg *= 2)
    {
        unsigned int lc = 0;
        unsigned int lim = ttlg;
        if (lim > m_arraySize)
        {
            lim = m_arraySize;
            if (i > lim)
                break;
        }
        for (; i <= lim; i++)
        {
            if (!hks_obj_isnil(m_array[i - 1]))
                lc++;
        }
        slicedIntCount[lg] += lc;
        ause += lc;
    }
    return ause;
}

} }
}   // namespace f4m_141a4d590

// @f4 0x141a4ee50
// hkbInternal::hks::freeNoSweeper   memoryutils.h:58
namespace f4m_141a4ee60 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hks_MemoryManager_release(void*);

void hkbInternal_hks_freeNoSweeper(Object* apArg1)
{
    hks_MemoryManager_release(apArg1->m10);
}
}   // namespace f4m_141a4ee60

// @f4 0x141a50b30
// hkbInternal::hks::gettable_event_string   metatable.h:186
namespace f4m_141a50b40 {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

namespace hks {
struct HashTable;
struct StructInst;
struct UserData;
struct Metatable;
}

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    union {
        hks::HashTable* table;
        hks::StructInst* structInst;
        hks::UserData* userData;
        hks::Metatable* metatable;
        uint64_t raw;
    } v;
};

namespace hks {

enum Metamethod {
    MM_INDEX = 1
};

struct HashTable {
    uint8_t unk00[0x10];
    Metatable* metatable;

    HksObject getValue(const HksObject* key) const;
    HksObject getByNumber(float key) const;
    HksObject getByString(HksObject key) const;
};

struct UserData {
    uint8_t unk00[0x18];
    Metatable* metatable;
};

struct StructInst {
    uint8_t unk00[0x20];
    Metatable* metatable;
    HashTable* extraTable;

    HksObject getValue(const HksObject* key) const;
    HksObject getByString(HksObject key) const;
};

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod mm);
HksObject gettable_event_outofline_table(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_outofline_struct(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_outofline_other(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_outofline_tail(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, const HksObject* mm, uint32_t meta);

HksObject gettable_event_number_outofline_table(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_struct(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_other(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_tail(lua_State* s, HksObject t, float k, const hksInstruction* pc, const HksObject* mm, uint32_t meta);

HksObject gettable_event_string_outofline_table(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_string_outofline_struct(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_string_outofline_other(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_string_outofline_tail(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, const HksObject* mm, uint32_t meta);

}  // namespace hks

struct GlobalState {
    uint8_t unk00[0x1d0];
    hks::HashTable* typeMetatables;
    uint8_t unk1d8[0x1e0];
    HksObject typeNames[16];
};

struct lua_State {
    uint8_t unk00[0x10];
    GlobalState* global;
};

}  // namespace hkbInternal

static __forceinline uint32_t getType_141a50b40(hkbInternal::HksObject o) { return o.t & 0xfU; }
static __forceinline hkbInternal::hks::HashTable* asTable_141a50b40(hkbInternal::HksObject o) { return o.v.table; }
static __forceinline hkbInternal::hks::StructInst* asStruct_141a50b40(hkbInternal::HksObject o) { return o.v.structInst; }
static __forceinline hkbInternal::hks::UserData* asUserData_141a50b40(hkbInternal::HksObject o) { return o.v.userData; }

// src: PC_PDB_2019 0x141a50b40
hkbInternal::HksObject gettable_event_string_141a50b40(
    hkbInternal::lua_State* s,
    hkbInternal::HksObject t,
    hkbInternal::HksObject k,
    const hkbInternal::hksInstruction* pc,
    uint32_t meta) {
    if (getType_141a50b40(t) == 5U) {
        {
            hkbInternal::HksObject res = asTable_141a50b40(t)->getByString(k);
            if ((res.t & 0xfU) != 0U) {
                return res;
            }
        }
        return hkbInternal::hks::gettable_event_string_outofline_table(s, t, k, pc, meta);
    }
    if (getType_141a50b40(t) == 12U) {
        {
            hkbInternal::HksObject res = asStruct_141a50b40(t)->getByString(k);
            if ((res.t & 0xfU) != 0U) {
                return res;
            }
        }
        return hkbInternal::hks::gettable_event_string_outofline_struct(s, t, k, pc, meta);
    }
    return hkbInternal::hks::gettable_event_string_outofline_other(s, t, k, pc, meta);
}
}   // namespace f4m_141a50b40

// @f4 0x141a50de0
// hkbInternal::hks_createstruct   lua_impl_struct.inl:390
namespace f4m_141a50df0 {
void hkbInternal_hksi_hks_createstruct();

void hkbInternal_hks_createstruct(void)
{
    hkbInternal_hksi_hks_createstruct();
    return;
}
}   // namespace f4m_141a50df0

// @f4 0x141a50e00
// hkbInternal::hks_getFrequencyInKilohertz   hkstimerswin.inl:44
namespace f4m_141a50e10 {
void hkbInternal_hks_calculateFrequency();

void hkbInternal_hks_getFrequencyInKilohertz(void)
{
    hkbInternal_hks_calculateFrequency();
    return;
}
}   // namespace f4m_141a50e10

// @f4 0x141a50e10
// hkbInternal::hks::hks_htonll   networkserialization.h:123
namespace f4m_141a50e20 {
extern "C" {
typedef unsigned long (*HtonlFn_141a50e20)(unsigned long);
extern HtonlFn_141a50e20 imp_htonl;
}

uint64_t hkbInternal_hks_hks_htonll(uint64_t value)
{
    uint64_t result;
    uint32_t low = (uint32_t)value;
    result = value;
    *(uint32_t*)&result = imp_htonl((uint32_t)(value >> 32));
    *(uint32_t*)((uint8_t*)&result + 4) = imp_htonl(low);
    return result;
}
}   // namespace f4m_141a50e20

// @f4 0x141a50e60
// hkbInternal::hks::hks_ntohll   networkserialization.h:138
namespace f4m_141a50e70 {
extern "C" {
typedef unsigned long (*HtonlFn)(unsigned long);
extern HtonlFn imp_ntohl;
}

uint64_t hkbInternal_hks_hks_ntohll(uint64_t value)
{
    uint64_t result;
    uint32_t low = (uint32_t)value;
    result = value;
    *(uint32_t*)&result = imp_ntohl((uint32_t)(value >> 32));
    *(uint32_t*)((uint8_t*)&result + 4) = imp_ntohl(low);
    return result;
}
}   // namespace f4m_141a50e70

// @f4 0x141a51310
// hkbInternal::hksi_hks_obj_push   hksobject.inl:251
namespace f4m_141a51320 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x48];
    Object3* m48; // +0x48
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};


void* hkbInternal_hksi_hks_obj_push(Object* apArg1, Object2* apArg2)
{
    Object3* value = apArg1->m48;
    apArg1->m48->m0 = apArg2->m0;
    value->m8 = apArg2->m8;
    apArg1->m48 = (Object3*)&value->m10;
    return &value->m10;
}
}   // namespace f4m_141a51320

// @f4 0x141a541d0
// hkbInternal::hkss_memoryCopy   hksstring.h:49
namespace f4m_141a541e0 {
// src: PC_PDB_2019 0x141a541e0
// hkbInternal::hkss_memoryCopy
// Copies numBytes from source to destination.

namespace hkbInternal
{

void hkss_memoryCopy(char* __restrict destination, char const* __restrict source, unsigned __int64 numBytes)
{
	memcpy(destination, source, numBytes);
}

}   // namespace hkbInternal
}   // namespace f4m_141a541e0

// @f4 0x141a541f0
// hkbInternal::hkss_objectCopy   hksstring.h:76
namespace f4m_141a54200 {
// src: PC_PDB_2019 0x141a54200
// hkbInternal::hkss_objectCopy (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp): copies script objects.

namespace hkbInternal
{
    // src: PC_PDB_2019 (hkbInternal::HksValue)
    union HksValue
    {
        void* ptr;
        float number;
        int boolean;
    };

    // src: PC_PDB_2019 (hkbInternal::HksObject, 16 bytes)
    struct HksObject
    {
        unsigned int t;    // 00
        HksValue v;        // 08
    };

    void hkss_objectCopy(HksObject* __restrict destination, const HksObject* __restrict source, unsigned __int64 numObjects)
    {
        for (unsigned __int64 i = 0; i < numObjects; ++i)
            destination[i] = source[i];
    }
}
}   // namespace f4m_141a54200

// @f4 0x141a554c0
// hkbInternal::hks::StructInst::insert   hksstruct.inl:88
namespace f4m_141a554d0 {
namespace hkbInternal {

struct lua_State;
namespace hks { class InternString; class HashTable; class GenericChunkHeader; class StructSlot; }

union HksValue { hks::InternString* str; void* ptr; unsigned long long raw; };
struct HksObject { unsigned int t; HksValue v; };

namespace hks {

class StructSlot {
public:
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    unsigned char pad0b[6];
    unsigned char m_slotIndex;
    unsigned char pad12[6];
};

class StructProto {
public:
    unsigned long long m_numSlots;
    unsigned char pad[0x18];
    StructSlot m_slots[1];
};

class ChunkHeader { public: unsigned char pad[0x10]; };

class StructInst : public ChunkHeader {
public:
    void insert(lua_State* s, const HksObject* key, const HksObject* value);

    unsigned char pad10[8];
    StructProto* m_proto;
    unsigned char m_slotStorage[0x100];
};

class HashTable {
public:
    void insertString(lua_State* s, InternString* key, const HksObject* value);
    void tableInsert(lua_State* s, const HksObject* key, const HksObject* value);
};

class GarbageCollector {
public:
    unsigned char pad[0x60];
    int m_state;
    void writeBarrier(const GenericChunkHeader* header, const HksObject* value);
};

namespace StructUtil {
void throwTypeError(lua_State* s, const StructSlot* slot, const HksObject* value, const char* fmt, ...);
}

}

struct lua_State {
    unsigned char pad[0x10];
    hks::GarbageCollector* m_global;
};

namespace hks {

extern const char DAT_142df6b30[];
extern "C" HashTable* hks_StructInst_ensureBackTableForStringInsert(StructInst* self, lua_State* s, unsigned a, unsigned b, InternString* key);
extern "C" HashTable* hks_StructInst_ensureBackTableForInsert(StructInst* self, lua_State* s, unsigned a, unsigned b, const HksObject* key);
extern "C" void hks_HashTable_insertString(HashTable* table, lua_State* s, InternString* key, const HksObject* value);
extern "C" void hks_HashTable_tableInsert(HashTable* table, lua_State* s, const HksObject* key, const HksObject* value);
extern "C" void hks_StructUtil_throwTypeError(lua_State* s, const StructSlot* slot, const HksObject* value, const char* fmt, ...);
extern "C" void hks_GarbageCollector_writeBarrier(GarbageCollector* gc, const GenericChunkHeader* header, const HksObject* value);

class ObjHeader { public: unsigned char pad[0x14]; unsigned short m_protoIndex; };
class ObjRef { public: unsigned char pad[0x18]; ObjHeader* m_header; };

// src: PC_PDB_2019 0x141a554d0
void StructInst::insert(lua_State* s, const HksObject* key, const HksObject* value)
{
    if ((key->t & 0xf) == 4) {
        StructProto* proto = m_proto;
        InternString* str = key->v.str;
        const StructSlot* slot = 0;
        for (unsigned long long i = 0; i < proto->m_numSlots; ++i) {
            if (proto->m_slots[i].m_name == str) {
                slot = &proto->m_slots[i];
                break;
            }
        }
        if (!slot) {
            HashTable* table = hks_StructInst_ensureBackTableForStringInsert(this, s, 0, 1, str);
            hks_HashTable_insertString(table, s, str, value);
            return;
        }
        unsigned int valueType = value->t & 0xf;
        if (valueType != 0 && slot->m_type != 0) {
            if (valueType != slot->m_type
                || (slot->m_type == 12 && ((ObjRef*)value->v.ptr)->m_header->m_protoIndex != slot->m_protoIndex))
                hks_StructUtil_throwTypeError(s, slot, value, DAT_142df6b30);
        }
        unsigned int idx = slot->m_slotIndex;
        unsigned char* typeBase = (unsigned char*)this + (idx & 7);
        typeBase[(idx & ~7ull) * 8 + 0x10] = (unsigned char)(value->t & 0xf);
        *(void**)((unsigned char*)this + 0x10 + (unsigned long long)slot->m_slotIndex * 8) = value->v.ptr;
        GarbageCollector* gc = (GarbageCollector*)((unsigned char*)s->m_global + 0x58);
        if (gc->m_state == 1)
            hks_GarbageCollector_writeBarrier(gc, (const GenericChunkHeader*)this, value);
    } else {
        HashTable* table = hks_StructInst_ensureBackTableForInsert(this, s, 0, 1, key);
        hks_HashTable_tableInsert(table, s, key, value);
    }
}

}
}
}   // namespace f4m_141a554d0

// @f4 0x141a55a00
// hkbInternal::hks::intern_string   state.h:464
namespace f4m_141a55a10 {
namespace hkbInternal {
namespace hks {
class InternString;
struct lua_State;
class StringTable {};
struct GlobalState {
  char sharedState[0x1a8];
  StringTable strings;
};
extern InternString *hks_StringTable_internHashed(StringTable *, lua_State *, const char *,
                                   size_t, unsigned);
struct lua_State {
  char threadState[16];
  GlobalState *global;
};
inline void mix(unsigned &a, unsigned &b, unsigned &c, const unsigned char *p) {
  const unsigned *w = reinterpret_cast<const unsigned *>(p);
  a += w[0];
  b += w[1];
  c += w[2];
  a -= c;
  a ^= _rotl(c, 4);
  c += b;
  b -= a;
  b ^= _rotl(a, 6);
  a += c;
  c -= b;
  c ^= _rotl(b, 8);
  b += a;
  a -= c;
  a ^= _rotl(c, 16);
  c += b;
  b -= a;
  b ^= _rotr(a, 13);
  a += c;
  c -= b;
  c ^= _rotl(b, 4);
  b += a;
}
__forceinline unsigned hashString(const char *s, size_t length) {
  const unsigned char *p = reinterpret_cast<const unsigned char *>(s);
  unsigned a, b, c;
  a = b = c = 0x6b6f7265U + static_cast<unsigned>(length);
  size_t remaining = length < 31 ? length : 31;
  if (remaining > 12) {
    mix(a, b, c, p);
    remaining -= 12;
    p += 12;
  }
  if (remaining > 12) {
    mix(a, b, c, p);
    remaining -= 12;
    p += 12;
  }
  const unsigned *w = reinterpret_cast<const unsigned *>(p);
  switch (remaining) {
  case 12:
    c += w[2];
    b += w[1];
    a += w[0];
    break;
  case 11:
    c += unsigned(p[10]) << 8;
  case 10:
    c += unsigned(p[9]) << 16;
  case 9:
    c += unsigned(p[8]) << 24;
  case 8:
    b += w[1];
    a += w[0];
    break;
  case 7:
    b += unsigned(p[6]) << 8;
  case 6:
    b += unsigned(p[5]) << 16;
  case 5:
    b += unsigned(p[4]) << 24;
  case 4:
    a += w[0];
    break;
  case 3:
    a += unsigned(p[2]) << 8;
  case 2:
    a += unsigned(p[1]) << 16;
  case 1:
    a += unsigned(p[0]) << 24;
    break;
  case 0:
    return c;
  }
  c ^= b;
  c -= _rotl(b, 14);
  a ^= c;
  a -= _rotl(c, 11);
  b ^= a;
  b -= _rotr(a, 7);
  c ^= b;
  c -= _rotl(b, 16);
  a ^= c;
  a -= _rotl(c, 4);
  b ^= a;
  b -= _rotl(a, 14);
  c ^= b;
  c -= _rotr(b, 8);
  return c;
}
// src: PC_PDB_2019 0x141a55a10
InternString *intern_string(lua_State *s, const char *ss, size_t len) {
  StringTable *table = &s->global->strings;
  return hks_StringTable_internHashed(table, s, ss, len, hashString(ss, len));
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a55a10

// @f4 0x141a55f70
// hkbInternal::lua_getfield   lua_impl.inl:1115
namespace f4m_141a55f80 {
void hkbInternal_hksi_lua_getfield();

void hkbInternal_lua_getfield(void)
{
    hkbInternal_hksi_lua_getfield();
    return;
}
}   // namespace f4m_141a55f80

// @f4 0x141a55f80
// hkbInternal::lua_getglobal   lua_impl.inl:1171
namespace f4m_141a55f90 {
void hkbInternal_hksi_lua_getglobal();

void hkbInternal_lua_getglobal(void)
{
    hkbInternal_hksi_lua_getglobal();
    return;
}
}   // namespace f4m_141a55f90

// @f4 0x141a55f90
// hkbInternal::lua_getmetatable   lua_impl.inl:1207
namespace f4m_141a55fa0 {
void hkbInternal_hksi_lua_getmetatable();

void hkbInternal_lua_getmetatable(void)
{
    hkbInternal_hksi_lua_getmetatable();
    return;
}
}   // namespace f4m_141a55fa0

// @f4 0x141a55fd0
// hkbInternal::lua_isboolean   lua_impl.inl:169
namespace f4m_141a55fe0 {
void hkbInternal_hksi_lua_isboolean();

void hkbInternal_lua_isboolean(void)
{
    hkbInternal_hksi_lua_isboolean();
    return;
}
}   // namespace f4m_141a55fe0

// @f4 0x141a55fe0
// hkbInternal::lua_iscfunction   lua_impl.inl:237
namespace f4m_141a55ff0 {
void hkbInternal_hksi_lua_iscfunction();

void hkbInternal_lua_iscfunction(void)
{
    hkbInternal_hksi_lua_iscfunction();
    return;
}
}   // namespace f4m_141a55ff0

// @f4 0x141a55ff0
// hkbInternal::lua_isfunction   lua_impl.inl:271
namespace f4m_141a56000 {
void hkbInternal_hksi_lua_isfunction();

void hkbInternal_lua_isfunction(void)
{
    hkbInternal_hksi_lua_isfunction();
    return;
}
}   // namespace f4m_141a56000

// @f4 0x141a56000
// hkbInternal::lua_isifunction   lua_impl.inl:254
namespace f4m_141a56010 {
void hkbInternal_hksi_lua_isifunction();

void hkbInternal_lua_isifunction(void)
{
    hkbInternal_hksi_lua_isifunction();
    return;
}
}   // namespace f4m_141a56010

// @f4 0x141a56010
// hkbInternal::lua_isnil   lua_impl.inl:186
namespace f4m_141a56020 {
void hkbInternal_hksi_lua_isnil();

void hkbInternal_lua_isnil(void)
{
    hkbInternal_hksi_lua_isnil();
    return;
}
}   // namespace f4m_141a56020

// @f4 0x141a56020
// hkbInternal::lua_isnone   lua_impl.inl:374
namespace f4m_141a56030 {
void hkbInternal_hksi_lua_isnone();

void hkbInternal_lua_isnone(void)
{
    hkbInternal_hksi_lua_isnone();
    return;
}
}   // namespace f4m_141a56030

// @f4 0x141a56040
// hkbInternal::lua_isstring   lua_impl.inl:288
namespace f4m_141a56050 {
void hkbInternal_hksi_lua_isstring();

void hkbInternal_lua_isstring(void)
{
    hkbInternal_hksi_lua_isstring();
    return;
}
}   // namespace f4m_141a56050

// @f4 0x141a56060
// hkbInternal::lua_isthread   lua_impl.inl:341
namespace f4m_141a56070 {
void hkbInternal_hksi_lua_isthread();

void hkbInternal_lua_isthread(void)
{
    hkbInternal_hksi_lua_isthread();
    return;
}
}   // namespace f4m_141a56070

// @f4 0x141a56070
// hkbInternal::lua_isuserdata   lua_impl.inl:358
namespace f4m_141a56080 {
void hkbInternal_hksi_lua_isuserdata();

void hkbInternal_lua_isuserdata(void)
{
    hkbInternal_hksi_lua_isuserdata();
    return;
}
}   // namespace f4m_141a56080

// @f4 0x141a560a0
// hkbInternal::lua_objlen   lua_impl.inl:1407
namespace f4m_141a560b0 {
void hkbInternal_hksi_lua_objlen();

void hkbInternal_lua_objlen(void)
{
    hkbInternal_hksi_lua_objlen();
    return;
}
}   // namespace f4m_141a560b0

// @f4 0x141a56130
// hkbInternal::lua_pushlstring_forceinlined   lua_impl.inl:471
namespace f4m_141a56140 {
namespace hkbInternal {

struct HksObj_141a56140 {
    uint32_t t;
    void* v;
};

struct lua_State_141a56140 {
    uint8_t pad00[0x48];
    HksObj_141a56140* top;
};

extern "C" {
HksObj_141a56140 __fastcall hkbInternal_hks_obj_newlstringhashed(lua_State_141a56140* s, const char* str, size_t len, uint32_t hash);
}

static __forceinline uint32_t rot32(uint32_t x, uint32_t k) {
    return (x << k) | (x >> (32 - k));
}

static __forceinline uint32_t stringHash_inline(const char* str, size_t len) {
    uint32_t a, b, c;
    a = b = c = 0x6b6f7265u + static_cast<uint32_t>(len);
    size_t n = (len < 31) ? len : 31;

    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }
    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }

    const uint8_t* k8 = reinterpret_cast<const uint8_t*>(str);
    const uint32_t* k = reinterpret_cast<const uint32_t*>(str);
    switch (n) {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += static_cast<uint32_t>(k8[10]) << 8;
        case 10: c += static_cast<uint32_t>(k8[9]) << 16;
        case 9:  c += static_cast<uint32_t>(k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += static_cast<uint32_t>(k8[6]) << 8;
        case 6:  b += static_cast<uint32_t>(k8[5]) << 16;
        case 5:  b += static_cast<uint32_t>(k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += static_cast<uint32_t>(k8[2]) << 8;
        case 2:  a += static_cast<uint32_t>(k8[1]) << 16;
        case 1:  a += static_cast<uint32_t>(k8[0]) << 24; break;
        case 0:  return c;
    }

    c ^= b; c -= rot32(b, 14);
    a ^= c; a -= rot32(c, 11);
    b ^= a; b -= rot32(a, 25);
    c ^= b; c -= rot32(b, 16);
    a ^= c; a -= rot32(c, 4);
    b ^= a; b -= rot32(a, 14);
    c ^= b; c -= rot32(b, 24);
    return c;
}

// Hashes and interns a length-delimited string and pushes it onto the Lua stack.
// src: PC_PDB_2019 0x141a56140
void lua_pushlstring_forceinlined(lua_State_141a56140* s, const char* str, size_t len) {
    HksObj_141a56140 obj = hkbInternal_hks_obj_newlstringhashed(s, str, len, stringHash_inline(str, len));
    HksObj_141a56140* top = s->top;
    *top = obj;
    s->top = top + 1;
}

} // namespace hkbInternal
}   // namespace f4m_141a56140

// @f4 0x141a56420
// hkbInternal::lua_pushthread   lua_impl.inl:525
namespace f4m_141a56430 {
namespace hkbInternal
{
    struct lua_State;

    enum HksObjectType
    {
        TTHREAD = 8
    };

    struct HksObject
    {
        uint32_t t;
        union
        {
            void*      ptr;
            lua_State* thread;
        } v;
    };

    namespace hks
    {
        struct ChunkHeader
        {
            uint64_t m_next;
            uint64_t m_flags;
        };

        struct CallStack
        {
            uint64_t m_records;
            uint64_t m_lastrecord;
            uint64_t m_current;
            uint64_t m_current_lua_pc;
            uint64_t m_hook_return_addr;
            uint64_t m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        struct HksGlobal
        {
            uint64_t unk000;
            uint64_t unk008;
            uint64_t unk010;
            uint64_t unk018;
            uint64_t unk020;
            uint64_t unk028;
            uint64_t unk030;
            uint64_t unk038;
            uint64_t unk040;
            uint64_t unk048;
            uint64_t unk050;
            uint64_t unk058;
            uint64_t unk060;
            uint64_t unk068;
            uint64_t unk070;
            uint64_t unk078;
            uint64_t unk080;
            uint64_t unk088;
            uint64_t unk090;
            uint64_t unk098;
            uint64_t unk0A0;
            uint64_t unk0A8;
            uint64_t unk0B0;
            uint64_t unk0B8;
            uint64_t unk0C0;
            uint64_t unk0C8;
            uint64_t unk0D0;
            uint64_t unk0D8;
            uint64_t unk0E0;
            uint64_t unk0E8;
            uint64_t unk0F0;
            uint64_t unk0F8;
            uint64_t unk100;
            uint64_t unk108;
            uint64_t unk110;
            uint64_t unk118;
            uint64_t unk120;
            uint64_t unk128;
            uint64_t unk130;
            uint64_t unk138;
            uint64_t unk140;
            uint64_t unk148;
            uint64_t unk150;
            uint64_t unk158;
            uint64_t unk160;
            uint64_t unk168;
            uint64_t unk170;
            uint64_t unk178;
            uint64_t unk180;
            uint64_t unk188;
            uint64_t unk190;
            uint64_t unk198;
            uint64_t unk1A0;
            uint64_t unk1A8;
            uint64_t unk1B0;
            uint64_t unk1B8;
            uint64_t unk1C0;
            uint64_t unk1C8;
            uint64_t unk1D0;
            uint64_t unk1D8;
            uint64_t unk1E0;
            uint64_t unk1E8;
            uint64_t unk1F0;
            uint64_t unk1F8;
            lua_State* m_root;
        };
    }

    struct lua_State : public hks::ChunkHeader
    {
        hks::HksGlobal* m_global;
        hks::CallStack  m_callStack;
        hks::ApiStack   m_apistack;
    };

    // Pushes the state itself as a thread value; returns whether it is the main thread.
    // src: PC_PDB_2019 0x141a56430
    int lua_pushthread(lua_State* s)
    {
        HksObject* top = s->m_apistack.top;
        top->v.thread = s;
        top->t = TTHREAD;
        int isMainThread = s->m_global->m_root == s;
        s->m_apistack.top = top + 1;
        return isMainThread;
    }
}
}   // namespace f4m_141a56430

// @f4 0x141a56450
// hkbInternal::lua_pushvalue   lua_impl.inl:847
namespace f4m_141a56460 {
void hkbInternal_hksi_lua_pushvalue();

void hkbInternal_lua_pushvalue(void)
{
    hkbInternal_hksi_lua_pushvalue();
    return;
}
}   // namespace f4m_141a56460

// @f4 0x141a56460
// hkbInternal::lua_rawequal   lua_impl.inl:1051
namespace f4m_141a56470 {
void hkbInternal_hksi_lua_rawequal();

void hkbInternal_lua_rawequal(void)
{
    hkbInternal_hksi_lua_rawequal();
    return;
}
}   // namespace f4m_141a56470

// @f4 0x141a56480
// hkbInternal::lua_rawgeti   lua_impl.inl:1300
namespace f4m_141a56490 {
void hkbInternal_hksi_lua_rawgeti();

void hkbInternal_lua_rawgeti(void)
{
    hkbInternal_hksi_lua_rawgeti();
    return;
}
}   // namespace f4m_141a56490

// @f4 0x141a564a0
// hkbInternal::lua_rawseti   lua_impl.inl:1334
namespace f4m_141a564b0 {
void hkbInternal_hksi_lua_rawseti();

void hkbInternal_lua_rawseti(void)
{
    hkbInternal_hksi_lua_rawseti();
    return;
}
}   // namespace f4m_141a564b0

// @f4 0x141a56530
// hkbInternal::lua_setfenv   lua_impl.inl:1095
namespace f4m_141a56540 {
void hkbInternal_hksi_lua_setfenv();

void hkbInternal_lua_setfenv(void)
{
    hkbInternal_hksi_lua_setfenv();
    return;
}
}   // namespace f4m_141a56540

// @f4 0x141a56550
// hkbInternal::lua_setmetatable   lua_impl.inl:1230
namespace f4m_141a56560 {
void hkbInternal_hksi_lua_setmetatable();

void hkbInternal_lua_setmetatable(void)
{
    hkbInternal_hksi_lua_setmetatable();
    return;
}
}   // namespace f4m_141a56560

// @f4 0x141a565b0
// hkbInternal::lua_toboolean   lua_impl.inl:542
namespace f4m_141a565c0 {
void hkbInternal_hksi_lua_toboolean();

void hkbInternal_lua_toboolean(void)
{
    hkbInternal_hksi_lua_toboolean();
    return;
}
}   // namespace f4m_141a565c0

// @f4 0x141a565c0
// hkbInternal::lua_tointeger   lua_impl.inl:576
namespace f4m_141a565d0 {
void hkbInternal_hksi_lua_tointeger();

void hkbInternal_lua_tointeger(void)
{
    hkbInternal_hksi_lua_tointeger();
    return;
}
}   // namespace f4m_141a565d0

// @f4 0x141a565d0
// hkbInternal::lua_tolstring   lua_impl.inl:719
namespace f4m_141a565e0 {
void hkbInternal_hksi_lua_tolstring();

void hkbInternal_lua_tolstring(void)
{
    hkbInternal_hksi_lua_tolstring();
    return;
}
}   // namespace f4m_141a565e0

// @f4 0x141a565f0
// hkbInternal::lua_topointer   lua_impl.inl:753
namespace f4m_141a56600 {
void hkbInternal_hksi_lua_topointer();

void hkbInternal_lua_topointer(void)
{
    hkbInternal_hksi_lua_topointer();
    return;
}
}   // namespace f4m_141a56600

// @f4 0x141a56610
// hkbInternal::lua_tothread   lua_impl.inl:770
namespace f4m_141a56620 {
void hkbInternal_hksi_lua_tothread();

void hkbInternal_lua_tothread(void)
{
    hkbInternal_hksi_lua_tothread();
    return;
}
}   // namespace f4m_141a56620

// @f4 0x141a56620
// hkbInternal::lua_touserdata   lua_impl.inl:593
namespace f4m_141a56630 {
void hkbInternal_hksi_lua_touserdata();

void hkbInternal_lua_touserdata(void)
{
    hkbInternal_hksi_lua_touserdata();
    return;
}
}   // namespace f4m_141a56630

// @f4 0x141a56630
// hkbInternal::lua_type   lua_impl.inl:152
namespace f4m_141a56640 {
void hkbInternal_hksi_lua_type();

void hkbInternal_lua_type(void)
{
    hkbInternal_hksi_lua_type();
    return;
}
}   // namespace f4m_141a56640

// @f4 0x141a5cd60
// hkbInternal::hks::settable_event_number   metatable.h:332
namespace f4m_141a5cd70 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?settable_event_number@hks@hkbInternal@@YAXPEAUlua_State@2@UHksObject@2@MPEBU42@PEBUhksInstruction@2@I@Z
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
	struct hksInstruction
	{
		unsigned int code;
	};
}
namespace hkbInternal { namespace hks {
	struct HashTable : public hkbInternal::hks::ChunkHeader
	{
		class Node;
		void insertNumber(hkbInternal::lua_State * s, float key, hkbInternal::HksObject const * value);
		hkbInternal::hks::Metatable* m_meta;
		unsigned int m_version;
		unsigned int m_mask;
		hkbInternal::hks::HashTable::Node* m_hashPart;
		hkbInternal::HksObject* m_arrayPart;
		unsigned int m_arraySize;
		hkbInternal::hks::HashTable::Node* m_freeNode;
		hkbInternal::hks::HashTable::Node* m_lastNode;
	};
}}
namespace hkbInternal { namespace hks {
	class StructInst : public hkbInternal::hks::ChunkHeader
	{
	public:
		hkbInternal::hks::HashTable * ensureBackTableForNumberInsert(hkbInternal::lua_State * s, unsigned int arraySize, unsigned int hashSize, float key);
		hkbInternal::HksValue m_slotStorage[2];
	};
}}
namespace hkbInternal { namespace hks {
	struct Metatable
	{
	};
}}
namespace hkbInternal { namespace hks {
	void settable_event_number(hkbInternal::lua_State * s, hkbInternal::HksObject table, float key, hkbInternal::HksObject const * value, hkbInternal::hksInstruction const * PC, unsigned int counter);
}}
namespace hkbInternal { namespace hks {
	void settable_event_outofline_number(hkbInternal::lua_State * s, hkbInternal::HksObject table, float key, hkbInternal::HksObject const * value, hkbInternal::hksInstruction const * PC, unsigned int counter);
}}
namespace hkbInternal { namespace hks {
inline unsigned hksTypeOf(HksObject o) { return o.t & 0xf; }
inline HashTable* hksTableOf(HksObject o) { return o.v.table; }
inline StructInst* hksStructOf(HksObject o) { return o.v.tstruct; }
void settable_event_number(lua_State* s, HksObject table, float key, const HksObject* value, const hksInstruction* PC, unsigned int counter)
{
    if (hksTypeOf(table) == 5)
    {
        HashTable* t = hksTableOf(table);
        if (t->m_meta == 0)
        {
            t->insertNumber(s, key, value);
            return;
        }
    }
    else if (hksTypeOf(table) == 12)
    {
        StructInst* st = hksStructOf(table);
        if (st->m_slotStorage[2].ptr == 0)
        {
            HashTable* back = st->ensureBackTableForNumberInsert(s, 0, 0, key);
            back->insertNumber(s, key, value);
            return;
        }
    }
    settable_event_outofline_number(s, table, key, value, PC, counter);
}
}}
}   // namespace f4m_141a5cd70

// @f4 0x141a5ce50
// hkbInternal::hks::settable_event_string   metatable.h:302
namespace f4m_141a5ce60 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace hkbInternal {

struct lua_State;
struct hksInstruction;

namespace hks {
struct HashTable;
struct StructInst;
}

union HksValue
{
    hks::HashTable* table;
    hks::StructInst* instance;
    uint64_t bits;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {

struct HashTable
{
    void* nodes;
    uint32_t nodeCount;
    uint32_t nodeCapacity;
    HashTable* m_meta;
};

struct StructInst
{
    void* type;
    void* values;
    uint64_t fieldState;
    uint64_t objectState;
    HashTable* m_flags;
};

enum HksType
{
    HKS_TYPE_TABLE = 5,
    HKS_TYPE_STRUCT = 12
};

inline unsigned int getType(HksObject object)
{
    return object.t & 0xf;
}

inline HashTable* getTable(HksObject object)
{
    return object.v.table;
}

inline StructInst* getStruct(HksObject object)
{
    return object.v.instance;
}

void hks_HashTable_insertString(HashTable* hash, lua_State* state, const HksObject* key, const HksObject* value);
void hks_StructInst_insertString(StructInst* instance, lua_State* state, const HksObject* key, const HksObject* value);
void hkbInternal_hks_settable_event_outofline_string(lua_State* s, HksObject table, const HksObject* key,
                   const HksObject* value, const hksInstruction* PC, unsigned int counter);

// src: PC_PDB_2019 0x141a5ce60
void settable_event_141a5ce60(lua_State* s, HksObject table, const HksObject* key,
                   const HksObject* value, const hksInstruction* PC, unsigned int counter)
{
    if (getType(table) == HKS_TYPE_TABLE) {
        HashTable* hash = getTable(table);
        if (hash->m_meta == 0)
            return hks_HashTable_insertString(hash, s, key, value);
    } else if (getType(table) == HKS_TYPE_STRUCT) {
        StructInst* instance = getStruct(table);
        if (instance->m_flags == 0)
            return hks_StructInst_insertString(instance, s, key, value);
    }
    hkbInternal_hks_settable_event_outofline_string(s, table, key, value, PC, counter);
}

}}
}   // namespace f4m_141a5ce60

// @f4 0x141a5cf40
// sinh   math.h:539
namespace f4m_141a5cf50 {
void sinhf_f();

void sinh_f(void)
{
    sinhf_f();
    return;
}
}   // namespace f4m_141a5cf50

// @f4 0x141a5cf80
// hkbInternal::hks::StructUtil::slotIndexToPosIndex   hksstruct.h:84
namespace f4m_141a5cf90 {
// addr: 0x141a5cf90
// src: reasoned name
int64_t hks_StructUtil_slotIndexToPosIndex(uint32_t value)
{
    uint64_t r8 = value;
    uint64_t rcx = value;
    uint64_t rdx;
    _umul128(r8, 0x2492492492492493ull, &rdx);
    rcx -= rdx;
    rcx >>= 1;
    rcx += rdx;
    rcx >>= 2;
    uint64_t rax = rcx * 7;
    r8 -= rax;
    rax = (rcx << 3) + 1;
    return rax + r8;
}
}   // namespace f4m_141a5cf90

// @f4 0x141a5d050
// hkbInternal::hks::statePushCallsite   vm-core.inl:13
namespace f4m_141a5d060 {
void hkbInternal_hks_statePushCallsite(int64_t argument1,int64_t argument2)
{
  *(uint64_t *)(argument2 + 0x100) = *(uint64_t *)(argument1 + 0x90);
  *(int64_t *)(argument1 + 0x90) = argument2;
  return;
}
}   // namespace f4m_141a5d060

// @f4 0x141a5d580
// hkbInternal::hks::toboolean_reg   interpreter.cpp:309
namespace f4m_141a5d590 {
namespace hkbInternal {
union HksValue {
    int boolean;
    double number;
    void* ptr;
};
struct HksObject {
    unsigned int t;
    HksValue v;
};
namespace hks {
// src: PC_PDB_2019 0x141a5d590
int toboolean_reg(HksObject o) {
    const __m128i value = _mm_castps_si128(_mm_loadu_ps(reinterpret_cast<const float*>(&o)));
    if ((value.m128i_u8[0] & 0xf) != 0) {
        if ((static_cast<unsigned char>(_mm_cvtsi128_si32(value)) & 0xf) != 1 ||
            _mm_cvtsi128_si32(_mm_srli_si128(value, 8)) != 0)
            return 1;
    }
    return 0;
}
}
}
}   // namespace f4m_141a5d590

// @f4 0x141a5d9a0
// hkbInternal::hks::MemoryBuffer::write   lib-serialize.h:48
namespace f4m_141a5d9b0 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class MemoryBuffer
        {
        public:
            char* m_data;
            uint64_t m_size;
            uint64_t m_curr;
            lua_State* m_state;

            void grow();
            int write(lua_State* s, void const* data, uint64_t numBytes);
        };
    }
}

// src: PC_PDB_2019 0x141a5d9b0
int hkbInternal::hks::MemoryBuffer::write(hkbInternal::lua_State* s, void const* data, uint64_t numBytes)
{
    uint64_t remaining = numBytes;
    uint8_t const* source = (uint8_t const*)data;
    if (remaining != 0)
    {
        do
        {
            if (m_curr == m_size)
                grow();
            uint8_t value = *source;
            uint64_t offset = m_curr;
            char* buffer = m_data;
            buffer[offset] = (char)value;
            ++m_curr;
            ++source;
            --remaining;
        } while (remaining != 0);
    }
    return 0;
}
}   // namespace f4m_141a5d9b0

// @f4 0x142ae6cb0
// `dynamic initializer for 'hkbInternal::hks::StaticStringCache::s_strings''   staticstring.cpp:25
namespace f4m_142ae6cc0 {
struct LuaShortString {
    uint64_t header;
    uint64_t lengthAndFlags;
    uint32_t hash;
    char text[30];
};

extern LuaShortString hks_StaticStringCache_s_strings[];
extern void hkbInternal_hkss_stringCopy(char* buffer, size_t capacity, const char* text);

template<size_t N>
static void InitString(LuaShortString& entry, const char (&name)[N], uint32_t hash) {
    entry.lengthAndFlags = (uint64_t(1) << 63) | (N - 1);
    entry.hash = hash;
    hkbInternal_hkss_stringCopy(entry.text, sizeof(entry.text), name);
}

void init_s_strings() {
    hkbInternal_hkss_stringCopy(hks_StaticStringCache_s_strings[0].text, sizeof(hks_StaticStringCache_s_strings[0].text), "__mode");
    InitString(hks_StaticStringCache_s_strings[1], "__index", 0xf6fa1f49u);
    InitString(hks_StaticStringCache_s_strings[2], "__newindex", 0xb62369cu);
    InitString(hks_StaticStringCache_s_strings[3], "__add", 0x9d679cbfu);
    InitString(hks_StaticStringCache_s_strings[4], "__sub", 0x33cd504bu);
    InitString(hks_StaticStringCache_s_strings[5], "__mul", 0x146aac39u);
    InitString(hks_StaticStringCache_s_strings[6], "__div", 0x65b334cu);
    InitString(hks_StaticStringCache_s_strings[7], "__mod", 0x83fefdb8u);
    InitString(hks_StaticStringCache_s_strings[8], "__pow", 0x613c2ca1u);
    InitString(hks_StaticStringCache_s_strings[9], "__concat", 0x80a05bf3u);
    InitString(hks_StaticStringCache_s_strings[10], "__len", 0xf20d5abdu);
    InitString(hks_StaticStringCache_s_strings[11], "__unm", 0xfa71ddb8u);
    InitString(hks_StaticStringCache_s_strings[12], "__le", 0xe0ca2e36u);
    InitString(hks_StaticStringCache_s_strings[13], "__eq", 0xb3f92b90u);
    InitString(hks_StaticStringCache_s_strings[14], "__lt", 0x9cbc9a2bu);
    InitString(hks_StaticStringCache_s_strings[15], "__gc", 0xa9c1d5bcu);
    InitString(hks_StaticStringCache_s_strings[16], "__call", 0xee42e51fu);
    InitString(hks_StaticStringCache_s_strings[17], "__viz", 0x487a8256u);
    InitString(hks_StaticStringCache_s_strings[18], "__self", 0x5ab21669u);
    InitString(hks_StaticStringCache_s_strings[19], "arg", 0xa549bb93u);
    InitString(hks_StaticStringCache_s_strings[20], "n", 0xd7939498u);
    InitString(hks_StaticStringCache_s_strings[21], "Error: Out of memory.", 0xc8adcef2u);
    InitString(hks_StaticStringCache_s_strings[22], "KoreInternal_GCFinalizerState", 0xb91a1df1u);
    InitString(hks_StaticStringCache_s_strings[23], "__structmeta", 0xd22fc9c8u);
    InitString(hks_StaticStringCache_s_strings[24], "__structbacking", 0xb1c83739u);
    InitString(hks_StaticStringCache_s_strings[25], "__testdummy", 0xecd42f88u);
    InitString(hks_StaticStringCache_s_strings[26], "no value", 0x55e3312du);
    InitString(hks_StaticStringCache_s_strings[27], "nil", 0x6b8ba168u);
    InitString(hks_StaticStringCache_s_strings[28], "boolean", 0x2c3ac6u);
    InitString(hks_StaticStringCache_s_strings[29], "userdata", 0xcbd10a3fu);
    InitString(hks_StaticStringCache_s_strings[30], "number", 0xcf453f2u);
    InitString(hks_StaticStringCache_s_strings[31], "string", 0xc536ee64u);
    InitString(hks_StaticStringCache_s_strings[32], "table", 0x419d59b7u);
    InitString(hks_StaticStringCache_s_strings[33], "function", 0x1accfe46u);
    InitString(hks_StaticStringCache_s_strings[34], "userdata", 0xcbd10a3fu);
    InitString(hks_StaticStringCache_s_strings[35], "thread", 0xa15d5cdau);
    InitString(hks_StaticStringCache_s_strings[36], "function", 0x1accfe46u);
    InitString(hks_StaticStringCache_s_strings[37], "function", 0x1accfe46u);
    InitString(hks_StaticStringCache_s_strings[38], "ui64", 0x39022129u);
    InitString(hks_StaticStringCache_s_strings[39], "struct", 0xde375174u);
    InitString(hks_StaticStringCache_s_strings[40], "__isUsedForReffing", 0xc5a886b4u);
}
}   // namespace f4m_142ae6cc0

// @f4 0x142ae73f0
// hkbInternal::`dynamic initializer for 's_defaultCompilerSettings''   vm-core.cpp:57
namespace f4m_142ae7400 {
extern unsigned char s_defaultCompilerSettings_f[];
void hkbInternal_HksCompilerSettings_ctor(void*);

void hkbInternal_init_s_defaultCompilerSettings()
{
    hkbInternal_HksCompilerSettings_ctor(s_defaultCompilerSettings_f);
}
}   // namespace f4m_142ae7400
