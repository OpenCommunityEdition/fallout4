#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include <ctype.h>

// @f4 0x141a10f00
// hkbInternal::hks::Breakpoint::SameFileAs   breakpoint.cpp:43
namespace f4m_141a10f10 {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
// hkbInternal::hks::as_lower (0x141a13270)
static char hkbInternal_hks_as_lower(char c)
{
    if (c >= 'A' && c <= 'Z')
        return c + ('a' - 'A');
    return c;
}

// hkbInternal::hks::same_char (0x141a13290)
static int hkbInternal_hks_same_char(char a, char b)
{
    if (hkbInternal_hks_as_lower(a) == hkbInternal_hks_as_lower(b))
        return 1;
    if (a == '\\' && b == '/')
        return 1;
    if (a == '/' && b == '\\')
        return 1;
    return 0;
}

class Breakpoint
{
public:
    enum bpStates
    {
    };
    enum expressionTypes
    {
    };

    bool SameFileAs(const char* file) const;

    char m_file[512];
    char m_expression[512];
    Breakpoint* m_next;
    Breakpoint* m_nextInChain;
    lua_State* m_coroutine;
    int m_targetHitCount;
    int m_hitCount;
    int m_line;
    int m_refCount;
    bpStates m_bpState;
    expressionTypes m_hitCountExpression;
};

// src: PC_PDB_2019 0x141a10f10
bool Breakpoint::SameFileAs(const char* file) const
{
    if (*file == '@')
        ++file;
    const char* mine = m_file;
    while (hkbInternal_hks_same_char(*mine, *file))
    {
        if (*mine == 0)
            return true;
        ++mine;
        ++file;
    }
    return false;
}
}
}
}   // namespace f4m_141a10f10

// @f4 0x141a13280
// hkbInternal::hks::same_char   breakpoint.cpp:35
namespace f4m_141a13290 {
namespace hkbInternal
{
namespace hks
{
// hkbInternal::hks::as_lower (0x141a13270)
static char hkbInternal_hks_as_lower(char c)
{
    if (c >= 'A' && c <= 'Z')
        return c + ('a' - 'A');
    return c;
}

// src: PC_PDB_2019 0x141a13290
int same_char(char a, char b)
{
    if (hkbInternal_hks_as_lower(a) == hkbInternal_hks_as_lower(b))
        return 1;
    if (a == '\\' && b == '/')
        return 1;
    if (a == '/' && b == '\\')
        return 1;
    return 0;
}
}
}
}   // namespace f4m_141a13290

// @f4 0x141a151a0
// hkbInternal::LuaPlus::LuaState::DumpObject   luastate_dumpobject.cpp:305
namespace f4m_141a151b0 {
// src: PC_PDB_2019 0x141a151b0

namespace hkbInternal {

struct HksObject;

union HksValue {
    void* ptr;
    float number;
    unsigned int native;
    int boolean;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

struct lua_State {
    unsigned char pad00[0x48];
    HksObject* top; // m_apistack.top at +0x48
};

struct lua_Debug {
    int event;
    const char* name;
    const char* namewhat;
    const char* what;
    const char* source;
    int currentline;
    int nups;
    int nparams;
    int ishksfunc;
    int linedefined;
    int lastlinedefined;
    char short_src[512];
    int callstack_level;
    int is_tail_call;
};

int lua_getinfo(lua_State* L, const char* what, lua_Debug* ar);
float hks_obj_tonumber(lua_State* L, const HksObject* obj);
const char* hks_obj_tolstring(lua_State* L, HksObject* obj, size_t* len);
const void* hkbInternal_hks_obj_topointer(const HksObject* obj);

namespace LuaPlus {

class LuaState;
class LuaObject;

class LuaStateOutFile {
public:
    virtual ~LuaStateOutFile();
    virtual bool Open(const char* fileName);
    virtual void Close();
    virtual void Print(const char* format, ...);

    void Indent(unsigned int indentLevel);

    void* m_file;
    bool m_fileOwner;
};

void hkbInternal_LuaPlus_luaI_addquotedbinary(LuaStateOutFile& file, const char* s, size_t l);
void hkbInternal_LuaPlus_WriteKey(LuaStateOutFile* file, LuaObject* key);

class LuaObject {
public:
    LuaObject() : m_state(0), m_next(0) {
        m_object.t = 0;
        m_object.v.native = 0;
    }
    LuaObject(LuaState* state);
    LuaObject(const LuaObject& src);
    ~LuaObject();
    LuaObject& operator=(const LuaObject& src);

    LuaObject LuaPlus_LuaObject_op_at(int key) const;
    void AssignNil(LuaState* state);
    size_t ObjLen() const;
    bool GetBoolean() const;

    LuaState* GetState() const { return m_state; }
    int Type() const { return static_cast<int>(m_object.t & 0xF); }
    bool IsNil() const { return (m_object.t & 0xF) == 0; }
    bool IsBoolean() const { return (m_object.t & 0xF) == 1; }
    bool IsLightUserData() const { return (m_object.t & 0xF) == 2; }
    bool IsNumber() const { return (m_object.t & 0xF) == 3; }
    bool IsString() const { return (m_object.t & 0xF) == 4; }
    bool IsTable() const { return (m_object.t & 0xF) == 5 || (m_object.t & 0xF) == 12; }
    bool IsUserData() const { return (m_object.t & 0xF) == 7; }
    bool IsFunction() const {
        int t = static_cast<int>(m_object.t & 0xF);
        return t == 9 || t == 10;
    }

    float GetNumber() const {
        return hks_obj_tonumber(reinterpret_cast<lua_State*>(m_state), &m_object);
    }
    const char* GetString() {
        return hks_obj_tolstring(reinterpret_cast<lua_State*>(m_state), &m_object, 0);
    }
    void Push() const {
        lua_State* L = reinterpret_cast<lua_State*>(m_state);
        HksObject* top = L->top;
        *top = m_object;
        L->top = top + 1;
    }

    LuaState* m_state;
    HksObject m_object;
    LuaObject* m_next;
    LuaObject* m_prev;
};

struct KeyValue {
    LuaObject key;
    LuaObject value;
};

template <class T>
class SimpleList {
public:
    struct CNode {
        CNode* pNext;
        CNode* pPrev;
        T data;
    };

    SimpleList() : m_pHead(0), m_pTail(0) {}
    ~SimpleList();

    void AddTail(const T& item) {
        CNode* pNewNode = new CNode(item);
        pNewNode->pPrev = m_pTail;
        pNewNode->pNext = 0;
        if (m_pTail) {
            m_pTail->pNext = pNewNode;
        } else {
            m_pHead = pNewNode;
        }
        m_pTail = pNewNode;
    }

    void Sort();

    CNode* m_pHead;
    CNode* m_pTail;
};

template <>
struct SimpleList<KeyValue>::CNode {
    CNode(const KeyValue& d) : data(d) {}
    CNode* pNext;
    CNode* pPrev;
    KeyValue data;
};

class LuaTableIterator {
public:
    LuaTableIterator(LuaObject& tableObj, bool doReset = true)
        : m_table(tableObj)
        , m_key(tableObj.GetState())
        , m_value(tableObj.GetState())
        , m_finished(false)
    {
        if (doReset) {
            m_key.AssignNil(m_table.GetState());
            Next();
        }
    }

    void Next();
    operator bool() const { return m_finished; }
    LuaObject& GetKey() { return m_key; }
    LuaObject& GetValue() { return m_value; }

    LuaObject m_table;
    LuaObject m_key;
    LuaObject m_value;
    bool m_finished;
};

class LuaState {
public:
    enum DumpObjectFlags {
        DUMP_ALPHABETICAL = 0x00000001,
        DUMP_WRITEALL     = 0x00000002,
        DUMP_POINTERS     = 0x00000004,
    };

    bool DumpObject(LuaStateOutFile& file, LuaObject& key, LuaObject& value,
                    unsigned int flags, int indentLevel, unsigned int maxIndentLevel);
};


// @f4-second-body
template <>
void SimpleList<KeyValue>::Sort() {
    if (m_pHead && m_pTail) {
        CNode* p = m_pHead;
        m_pHead = m_pTail;
        m_pTail = p;
    }
}

// @f4-second-body
template <>
SimpleList<KeyValue>::~SimpleList() {
    while (m_pHead) {
        CNode* p = m_pHead;
        m_pHead = m_pHead->pNext;
        delete p;
    }
    m_pTail = 0;
}

bool LuaState::DumpObject(LuaStateOutFile& file, LuaObject& key, LuaObject& value,
                          unsigned int flags, int indentLevel, unsigned int maxIndentLevel)
{
    bool alreadyIndented = (flags & 0xF0000000) != 0;
    flags &= 0x0FFFFFFF;

    int type = value.Type();
    if (type != 0) {
        if ((!alreadyIndented && (type == 2 || type == 7)) || type == 9 || type == 10) {
            if (flags & DUMP_WRITEALL) {
                if (!key.IsNil()) {
                    if (type == 7 || type == 2) {
                        file.Print("-- ");
                        hkbInternal_LuaPlus_WriteKey(&file, &key);
                        file.Print(" = '!!!USERDATA!!!'\r\n");
                        return true;
                    } else if (type >= 9 && type <= 10) {
                        lua_Debug ar;
                        value.Push();
                        lua_getinfo(reinterpret_cast<lua_State*>(this), ">S", &ar);
                        file.Print("-- ");
                        hkbInternal_LuaPlus_WriteKey(&file, &key);
                        file.Print(" = '!!!FUNCTION!!! %s %d'\r\n", ar.source, ar.linedefined);
                        return true;
                    } else {
                        file.Print("-- ");
                        hkbInternal_LuaPlus_WriteKey(&file, &key);
                        file.Print(" = '!!!HKS_CFUNCTION!!!'\r\n");
                        return true;
                    }
                }
            }
            return false;
        }
        const unsigned int indentSpaces = (indentLevel == -1) ? 0 : indentLevel;

        if (!alreadyIndented) {
            if (static_cast<unsigned int>(indentLevel) < maxIndentLevel) {
                file.Indent(indentSpaces);
            } else {
                file.Print(" ");
            }

            if (!key.IsNil()) {
                hkbInternal_LuaPlus_WriteKey(&file, &key);
                file.Print(" = ");
            }
        }

        type = value.Type();
        if (type == 1) {
            file.Print("%s", value.GetBoolean() ? "true" : "false");
        } else if (type == 3) {
            file.Print("%0.8g", static_cast<double>(value.GetNumber()));
        } else if (type == 4) {
            size_t len = value.ObjLen();
            const char* str = value.GetString();
            hkbInternal_LuaPlus_luaI_addquotedbinary(file, str, len);
        } else if (type == 5 || type == 12) {
            if (indentLevel != -1) {
                if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel) {
                    file.Print("\r\n");
                    file.Indent(indentSpaces);
                }
                if (flags & DUMP_POINTERS) {
                    file.Print("{ --%8x\r\n", hkbInternal_hks_obj_topointer(&value.m_object));
                } else {
                    file.Print("{");
                }
                if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel) {
                    file.Print("\r\n");
                }
            }

            int num = 1;
            bool wroteComma = false;
            bool hasSequential = false;
            {
                LuaObject value1 = value.LuaPlus_LuaObject_op_at(1);
                LuaObject value2 = value.LuaPlus_LuaObject_op_at(2);
                if (!value1.IsNil() && !value2.IsNil()) {
                    bool first = true;
                    bool done = false;
                    for (; !done; ++num) {
                        LuaObject value3 = value.LuaPlus_LuaObject_op_at(num);
                        if (value3.IsNil()) {
                            break;
                        }
                        if (!first && indentLevel != -1) {
                            file.Print(",");
                            if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel) {
                                file.Print("\r\n");
                            }
                        }
                        LuaObject nilObj(this);
                        DumpObject(file, nilObj, value3, flags, indentLevel + 1, maxIndentLevel);
                        first = false;
                    }
                }
            }

            if (num > 1) {
                hasSequential = true;
            }

            if (flags & DUMP_ALPHABETICAL) {
                SimpleList<KeyValue> keys;
                for (LuaTableIterator it(value); it; it.Next()) {
                    const int& keyType = it.GetKey().Type();
                    if (keyType == 3 && hasSequential) {
                        float f = it.GetKey().GetNumber();
                        int i = static_cast<int>(f);
                        if (f == static_cast<float>(i) && i >= 1 && i < num) {
                            continue;
                        }
                    }
                    KeyValue info;
                    info.key = it.GetKey();
                    info.value = it.GetValue();
                    keys.AddTail(info);
                }

                keys.Sort();

                if (keys.m_pHead != 0) {
                    if (hasSequential && indentLevel != -1) {
                        file.Print(", ");
                        if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel) {
                            file.Print("\r\n");
                        }
                        wroteComma = true;
                    }
                }

                for (SimpleList<KeyValue>::CNode* pos = keys.m_pHead; pos; ) {
                    SimpleList<KeyValue>::CNode* cur = pos;
                    pos = pos->pNext;
                    KeyValue& kv = cur->data;
                    bool ret = DumpObject(file, kv.key, kv.value, flags, indentLevel + 1, maxIndentLevel);
                    if (indentLevel != -1 && ret) {
                        file.Print(",");
                        if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel) {
                            file.Print("\r\n");
                        }
                    }
                }
            } else {
                for (LuaTableIterator it(value); it; it.Next()) {
                    const int& keyType = it.GetKey().Type();
                    if (keyType == 3 && hasSequential) {
                        float f = it.GetKey().GetNumber();
                        int i = static_cast<int>(f);
                        if (f == static_cast<float>(i) && i >= 1 && i < num) {
                            continue;
                        }
                    }
                    if (hasSequential && !value.IsNil() && !wroteComma) {
                        if (indentLevel != -1) {
                            file.Print(", ");
                            if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel) {
                                file.Print("\r\n");
                            }
                        }
                        wroteComma = true;
                    }
                    bool ret = DumpObject(file, it.GetKey(), it.GetValue(), flags, indentLevel + 1, maxIndentLevel);
                    if (ret && indentLevel != -1) {
                        file.Print(",");
                        if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel) {
                            file.Print("\r\n");
                        }
                    }
                }
            }

            if (hasSequential && !wroteComma && indentLevel != -1) {
                file.Print(",");
                if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel) {
                    file.Print("\r\n");
                }
            }

            file.Indent(indentSpaces);
            if (indentLevel == 0) {
                file.Print("}");
                if (maxIndentLevel > 1) {
                    file.Print("\r\n\r\n");
                }
            } else if (indentLevel > 0) {
                file.Print("}");
            }
        }

        if (indentLevel == 0 && maxIndentLevel != 0) {
            file.Print("\r\n");
        }

        return true;
    }
    return false;
}

} // namespace LuaPlus
} // namespace hkbInternal
}   // namespace f4m_141a151b0

// @f4 0x141a185f0
// hkbInternal::hks::dlmalloc::add_segment   hks_dlmalloc.cpp:2789
#pragma push_macro("CHUNK_ALIGN_MASK")
#pragma push_macro("CHUNK_OVERHEAD")
#pragma push_macro("CINUSE_BIT")
#pragma push_macro("FENCEPOST_HEAD")
#pragma push_macro("FLAG_BITS")
#pragma push_macro("FOUR_SIZE_T_SIZES")
#pragma push_macro("INUSE_BITS")
#pragma push_macro("MALLOC_ALIGNMENT")
#pragma push_macro("MIN_CHUNK_SIZE")
#pragma push_macro("NSMALLBINS")
#pragma push_macro("NTREEBINS")
#pragma push_macro("PINUSE_BIT")
#pragma push_macro("SIZE_T_BITSIZE")
#pragma push_macro("SIZE_T_ONE")
#pragma push_macro("SIZE_T_SIZE")
#pragma push_macro("SMALLBIN_SHIFT")
#pragma push_macro("TOP_FOOT_SIZE")
#pragma push_macro("TREEBIN_SHIFT")
#pragma push_macro("TWO_SIZE_T_SIZES")
#pragma push_macro("align_offset")
#pragma push_macro("chunk2mem")
#pragma push_macro("chunk_plus_offset")
#pragma push_macro("chunksize")
#pragma push_macro("clear_pinuse")
#pragma push_macro("compute_tree_index")
#pragma push_macro("idx2bit")
#pragma push_macro("insert_chunk")
#pragma push_macro("insert_large_chunk")
#pragma push_macro("insert_small_chunk")
#pragma push_macro("is_small")
#pragma push_macro("leftshift_for_tree_index")
#pragma push_macro("mark_smallmap")
#pragma push_macro("mark_treemap")
#pragma push_macro("pad_request")
#pragma push_macro("set_foot")
#pragma push_macro("set_free_with_pinuse")
#pragma push_macro("set_size_and_pinuse_of_free_chunk")
#pragma push_macro("set_size_and_pinuse_of_inuse_chunk")
#pragma push_macro("small_index")
#pragma push_macro("smallbin_at")
#pragma push_macro("smallmap_is_marked")
#pragma push_macro("treebin_at")
#pragma push_macro("treemap_is_marked")
namespace f4m_141a18600 {
namespace hkbInternal
{
    namespace hks
    {
        namespace dlmalloc
        {
            // src: dlmalloc 2.8.4 (malloc_chunk)
            struct malloc_chunk
            {
                size_t prev_foot;         // 0x00
                size_t head;              // 0x08
                malloc_chunk* fd;         // 0x10
                malloc_chunk* bk;         // 0x18
            };

            // src: dlmalloc 2.8.4 (malloc_tree_chunk)
            struct malloc_tree_chunk
            {
                size_t prev_foot;                 // 0x00
                size_t head;                      // 0x08
                malloc_tree_chunk* fd;            // 0x10
                malloc_tree_chunk* bk;            // 0x18
                malloc_tree_chunk* child[2];      // 0x20
                malloc_tree_chunk* parent;        // 0x30
                unsigned int index;               // 0x38
            };

            // src: dlmalloc 2.8.4 (malloc_segment)
            struct malloc_segment
            {
                char* base;               // 0x00
                size_t size;              // 0x08
                malloc_segment* next;     // 0x10
                unsigned int sflags;      // 0x18
            };

            // src: dlmalloc 2.8.4 (malloc_state, 64-bit, no locks; offsets from the game code)
            struct malloc_state
            {
                unsigned int smallmap;          // 0x00
                unsigned int treemap;           // 0x04
                size_t dvsize;                  // 0x08
                size_t topsize;                 // 0x10
                char* least_addr;               // 0x18
                malloc_chunk* dv;               // 0x20
                malloc_chunk* top;              // 0x28
                size_t trim_check;              // 0x30
                size_t release_checks;          // 0x38
                size_t magic;                   // 0x40
                malloc_chunk* smallbins[(32 + 1) * 2];   // 0x48
                malloc_tree_chunk* treebins[32];         // 0x258
                size_t footprint;               // 0x358
                size_t max_footprint;           // 0x360
                unsigned int mflags;            // 0x368
                malloc_segment seg;             // 0x370
            };
        }
    }
}

using hkbInternal::hks::dlmalloc::malloc_chunk;
using hkbInternal::hks::dlmalloc::malloc_tree_chunk;
using hkbInternal::hks::dlmalloc::malloc_segment;
using hkbInternal::hks::dlmalloc::malloc_state;

typedef malloc_chunk* mchunkptr;
typedef malloc_chunk* sbinptr;
typedef malloc_tree_chunk* tchunkptr;
typedef malloc_tree_chunk* tbinptr;
typedef malloc_segment* msegmentptr;
typedef malloc_state* mstate;
typedef unsigned int bindex_t;
typedef unsigned int binmap_t;
typedef unsigned int flag_t;

// src: dlmalloc 2.8.4 (malloc_params)
struct malloc_params
{
    volatile size_t magic;    // 0x00 (volatile as declared in malloc-2.8.4.c:2477)
    size_t page_size;         // 0x08
    size_t granularity;       // 0x10
    size_t mmap_threshold;    // 0x18
    size_t trim_threshold;    // 0x20
    flag_t default_mflags;    // 0x28
};

extern malloc_params mparams_f;   // hkbInternal::hks::dlmalloc::mparams (file-static)

// src: dlmalloc 2.8.4 (the chunk and bin macros this function uses, from malloc-2.8.4.c; the build has no run-time
// checks, so the RTCHECK branches are left out)
#define SIZE_T_SIZE             (sizeof(size_t))
#define SIZE_T_BITSIZE          (sizeof(size_t) << 3)
#define SIZE_T_ONE              ((size_t)1)
#define TWO_SIZE_T_SIZES        (SIZE_T_SIZE << 1)
#define FOUR_SIZE_T_SIZES       (SIZE_T_SIZE << 2)
#define MALLOC_ALIGNMENT        ((size_t)8U)
#define CHUNK_ALIGN_MASK        (MALLOC_ALIGNMENT - SIZE_T_ONE)
#define CHUNK_OVERHEAD          (SIZE_T_SIZE)
#define MIN_CHUNK_SIZE          ((sizeof(malloc_chunk) + CHUNK_ALIGN_MASK) & ~CHUNK_ALIGN_MASK)
#define TOP_FOOT_SIZE           (0x48)
#define PINUSE_BIT              (SIZE_T_ONE)
#define CINUSE_BIT              (SIZE_T_ONE << 1)
#define INUSE_BITS              (PINUSE_BIT | CINUSE_BIT)
#define FLAG_BITS               (PINUSE_BIT | CINUSE_BIT | (SIZE_T_ONE << 2))
#define FENCEPOST_HEAD          (INUSE_BITS | SIZE_T_SIZE)
#define NTREEBINS               (32U)
#define SMALLBIN_SHIFT          (3U)
#define TREEBIN_SHIFT           (8U)
#define NSMALLBINS              (32U)
#define align_offset(A) ((((size_t)(A) & CHUNK_ALIGN_MASK) == 0) ? 0 : ((MALLOC_ALIGNMENT - ((size_t)(A) & CHUNK_ALIGN_MASK)) & CHUNK_ALIGN_MASK))
#define pad_request(req)        (((req) + CHUNK_OVERHEAD + CHUNK_ALIGN_MASK) & ~CHUNK_ALIGN_MASK)
#define chunk2mem(p)            ((void*)((char*)(p) + TWO_SIZE_T_SIZES))
#define chunksize(p)            ((p)->head & ~(FLAG_BITS))
#define chunk_plus_offset(p, s) ((mchunkptr)(((char*)(p)) + (s)))
#define clear_pinuse(p)         ((p)->head &= ~PINUSE_BIT)
#define set_foot(p, s)          (((mchunkptr)((char*)(p) + (s)))->prev_foot = (s))
#define set_size_and_pinuse_of_free_chunk(p, s) ((p)->head = (s | PINUSE_BIT), set_foot(p, s))
#define set_free_with_pinuse(p, s, n) (clear_pinuse(n), set_size_and_pinuse_of_free_chunk(p, s))
#define set_size_and_pinuse_of_inuse_chunk(M, p, s) ((p)->head = (s | PINUSE_BIT | CINUSE_BIT))
#define is_small(s)             (((s) >> SMALLBIN_SHIFT) < NSMALLBINS)
#define small_index(s)          ((s) >> SMALLBIN_SHIFT)
#define smallbin_at(M, i)       ((sbinptr)((char*)&((M)->smallbins[(i) << 1])))
#define treebin_at(M, i)        (&((M)->treebins[i]))
#define idx2bit(i)              ((binmap_t)(1) << (i))
#define mark_smallmap(M, i)     ((M)->smallmap |= idx2bit(i))
#define smallmap_is_marked(M, i) ((M)->smallmap & idx2bit(i))
#define mark_treemap(M, i)      ((M)->treemap |= idx2bit(i))
#define treemap_is_marked(M, i) ((M)->treemap & idx2bit(i))
#define leftshift_for_tree_index(i) ((i == NTREEBINS - 1) ? 0 : ((SIZE_T_BITSIZE - SIZE_T_ONE) - (((i) >> 1) + TREEBIN_SHIFT - 2)))

// The library's block macros, each on one line.
#define compute_tree_index(S, I) { size_t X = S >> TREEBIN_SHIFT; if (X == 0) I = 0; else if (X > 0xFFFF) I = NTREEBINS - 1; else { unsigned int K; _BitScanReverse((unsigned long*)&K, (unsigned long)X); I = (bindex_t)((K << 1) + ((S >> (K + (TREEBIN_SHIFT - 1)) & 1))); } }
#define insert_small_chunk(M, P, S) { bindex_t I = (bindex_t)small_index(S); mchunkptr B = smallbin_at(M, I); mchunkptr F = B; if (!smallmap_is_marked(M, I)) mark_smallmap(M, I); else F = B->fd; B->fd = P; F->bk = P; P->fd = F; P->bk = B; }
#define insert_large_chunk(M, X, S) { tbinptr* H; bindex_t I; compute_tree_index(S, I); H = treebin_at(M, I); X->index = I; X->child[0] = X->child[1] = 0; if (!treemap_is_marked(M, I)) { mark_treemap(M, I); *H = X; X->parent = (tchunkptr)H; X->fd = X->bk = X; } else { tchunkptr T = *H; size_t K = S << leftshift_for_tree_index(I); for (;;) { if (chunksize(T) != S) { tchunkptr* C = &(T->child[(K >> (SIZE_T_BITSIZE - SIZE_T_ONE)) & 1]); K <<= 1; if (*C != 0) T = *C; else { *C = X; X->parent = T; X->fd = X->bk = X; break; } } else { tchunkptr F = T->fd; T->fd = F->bk = X; X->fd = F; X->bk = T; X->parent = 0; break; } } } }
#define insert_chunk(M, P, S) if (is_small(S)) insert_small_chunk(M, P, S) else { tchunkptr TP = (tchunkptr)(P); insert_large_chunk(M, TP, S); }

// hkbInternal::hks::dlmalloc::init_top (file-static): makes a chunk the top chunk.
static void hks_dlmalloc_init_top(mstate m, mchunkptr p, size_t psize)
{
    // Ensure alignment
    size_t offset = align_offset(chunk2mem(p));
    p = (mchunkptr)((char*)p + offset);
    psize -= offset;

    m->top = p;
    m->topsize = psize;
    p->head = psize | PINUSE_BIT;
    // set size of fake trailing chunk holding overhead space only once
    chunk_plus_offset(p, psize)->head = TOP_FOOT_SIZE;
    m->trim_check = mparams_f.trim_threshold; // reset on each update
}

// hkbInternal::hks::dlmalloc::segment_holding (file-static): the segment that holds an address, or 0.
static msegmentptr hks_dlmalloc_segment_holding(mstate m, char* addr)
{
    msegmentptr sp = &m->seg;
    for (;;)
    {
        if (addr >= sp->base && addr < sp->base + sp->size)
            return sp;
        if ((sp = sp->next) == 0)
            return 0;
    }
}

// hkbInternal::hks::dlmalloc::add_segment (dlmalloc's): adds a new segment and makes it the top, keeping the rest
// of the old top as a free chunk. It is file-static in the game, so it keeps its placeholder name here.
// src: PC_PDB_2019 0x141a18600
void hks_dlmalloc_add_segment(mstate m, char* tbase, size_t tsize, flag_t mmapped)
{
    // Determine locations and sizes of segment, fenceposts, old top
    char* old_top = (char*)m->top;
    msegmentptr oldsp = hks_dlmalloc_segment_holding(m, old_top);
    char* old_end = oldsp->base + oldsp->size;
    size_t ssize = pad_request(sizeof(malloc_segment));
    char* rawsp = old_end - (ssize + FOUR_SIZE_T_SIZES + CHUNK_ALIGN_MASK);
    size_t offset = align_offset(chunk2mem(rawsp));
    char* asp = rawsp + offset;
    char* csp = (asp < (old_top + MIN_CHUNK_SIZE)) ? old_top : asp;
    mchunkptr sp = (mchunkptr)csp;
    msegmentptr ss = (msegmentptr)(chunk2mem(sp));
    mchunkptr tnext = chunk_plus_offset(sp, ssize);
    mchunkptr p = tnext;
    int nfences = 0;

    // reset top to new space
    hks_dlmalloc_init_top(m, (mchunkptr)tbase, tsize - TOP_FOOT_SIZE);

    // Set up segment record
    set_size_and_pinuse_of_inuse_chunk(m, sp, ssize);
    *ss = m->seg; // Push current record
    m->seg.base = tbase;
    m->seg.size = tsize;
    m->seg.sflags = mmapped;
    m->seg.next = ss;

    // Insert trailing fenceposts
    for (;;)
    {
        mchunkptr nextp = chunk_plus_offset(p, SIZE_T_SIZE);
        p->head = FENCEPOST_HEAD;
        ++nfences;
        if ((char*)(&(nextp->head)) < old_end)
            p = nextp;
        else
            break;
    }

    // Insert the rest of old top into a bin as an ordinary free chunk
    if (csp != old_top)
    {
        mchunkptr q = (mchunkptr)old_top;
        size_t psize = csp - old_top;
        mchunkptr tn = chunk_plus_offset(q, psize);
        set_free_with_pinuse(q, psize, tn);
        insert_chunk(m, q, psize);
    }
}
}   // namespace f4m_141a18600
#pragma pop_macro("CHUNK_ALIGN_MASK")
#pragma pop_macro("CHUNK_OVERHEAD")
#pragma pop_macro("CINUSE_BIT")
#pragma pop_macro("FENCEPOST_HEAD")
#pragma pop_macro("FLAG_BITS")
#pragma pop_macro("FOUR_SIZE_T_SIZES")
#pragma pop_macro("INUSE_BITS")
#pragma pop_macro("MALLOC_ALIGNMENT")
#pragma pop_macro("MIN_CHUNK_SIZE")
#pragma pop_macro("NSMALLBINS")
#pragma pop_macro("NTREEBINS")
#pragma pop_macro("PINUSE_BIT")
#pragma pop_macro("SIZE_T_BITSIZE")
#pragma pop_macro("SIZE_T_ONE")
#pragma pop_macro("SIZE_T_SIZE")
#pragma pop_macro("SMALLBIN_SHIFT")
#pragma pop_macro("TOP_FOOT_SIZE")
#pragma pop_macro("TREEBIN_SHIFT")
#pragma pop_macro("TWO_SIZE_T_SIZES")
#pragma pop_macro("align_offset")
#pragma pop_macro("chunk2mem")
#pragma pop_macro("chunk_plus_offset")
#pragma pop_macro("chunksize")
#pragma pop_macro("clear_pinuse")
#pragma pop_macro("compute_tree_index")
#pragma pop_macro("idx2bit")
#pragma pop_macro("insert_chunk")
#pragma pop_macro("insert_large_chunk")
#pragma pop_macro("insert_small_chunk")
#pragma pop_macro("is_small")
#pragma pop_macro("leftshift_for_tree_index")
#pragma pop_macro("mark_smallmap")
#pragma pop_macro("mark_treemap")
#pragma pop_macro("pad_request")
#pragma pop_macro("set_foot")
#pragma pop_macro("set_free_with_pinuse")
#pragma pop_macro("set_size_and_pinuse_of_free_chunk")
#pragma pop_macro("set_size_and_pinuse_of_inuse_chunk")
#pragma pop_macro("small_index")
#pragma pop_macro("smallbin_at")
#pragma pop_macro("smallmap_is_marked")
#pragma pop_macro("treebin_at")
#pragma pop_macro("treemap_is_marked")

// @f4 0x141a18860
// hkbInternal::hks::dlmalloc::sys_alloc   hks_dlmalloc.cpp:2844
#pragma push_macro("CINUSE")
#pragma push_macro("FLAG4")
#pragma push_macro("FLAG_BITS")
#pragma push_macro("MALLOC_ALIGNMENT")
#pragma push_macro("MAX_RELEASE_CHECK_RATE")
#pragma push_macro("PREV_INUSE")
#pragma push_macro("SEG_IMMUTABLE")
#pragma push_macro("SIZE_T_SIZE")
#pragma push_macro("TOP_FOOT_SIZE")
#pragma push_macro("USE_MMAP_BIT")
#pragma push_macro("chunk2mem")
#pragma push_macro("chunk_plus_offset")
#pragma push_macro("mem2chunk")
#pragma push_macro("next_chunk")
namespace f4m_141a18870 {
// src: reasoned - dlmalloc 2.8 types and macros of hkbInternal::hks::dlmalloc,
// offsets checked against the code.
#define SIZE_T_SIZE 8
#define MALLOC_ALIGNMENT 8
#define TOP_FOOT_SIZE 72
#define PREV_INUSE 1
#define CINUSE 2
#define FLAG4 4
#define FLAG_BITS (PREV_INUSE | CINUSE | FLAG4)
#define USE_MMAP_BIT 1
#define MAX_RELEASE_CHECK_RATE 4095
#define SEG_IMMUTABLE 8

namespace hkbInternal
{
namespace hks
{
namespace dlmalloc
{

struct malloc_chunk;
struct malloc_tree_chunk;
struct malloc_segment;

struct malloc_chunk
{
  unsigned __int64 prev_foot;
  unsigned __int64 head;
  malloc_chunk* fd;
  malloc_chunk* bk;
};

struct malloc_tree_chunk
{
  unsigned __int64 prev_foot;
  unsigned __int64 head;
  malloc_tree_chunk* fd;
  malloc_tree_chunk* bk;
  malloc_tree_chunk* child[2];
  malloc_tree_chunk* parent;
  unsigned int index;
};

struct malloc_segment
{
  char* base;
  unsigned __int64 size;
  malloc_segment* next;
  unsigned int sflags;
};

struct malloc_state
{
  unsigned int smallmap;
  unsigned int treemap;
  unsigned __int64 dvsize;
  unsigned __int64 topsize;
  char* least_addr;
  malloc_chunk* dv;
  malloc_chunk* top;
  unsigned __int64 trim_check;
  unsigned __int64 release_checks;
  unsigned __int64 magic;
  malloc_chunk* smallbins[66];
  malloc_tree_chunk* treebins[32];
  unsigned __int64 footprint;
  unsigned __int64 max_footprint;
  unsigned int mflags;
  malloc_segment seg;
};

typedef malloc_state* mstate;
typedef malloc_segment* msegmentptr;
typedef malloc_chunk* mchunkptr;

#define chunk2mem(p) ((void*)((char*)(p) + 2 * SIZE_T_SIZE))
#define mem2chunk(mem) ((mchunkptr)((char*)(mem) - 2 * SIZE_T_SIZE))
#define chunk_plus_offset(p, s) ((mchunkptr)((char*)(p) + (s)))
#define next_chunk(p) ((mchunkptr)(((char*)(p)) + ((p)->head & ~FLAG_BITS)))

extern volatile unsigned __int64 mparams_f;  // mparams.magic (volatile in dlmalloc's malloc_params)
extern unsigned __int64 DAT_145b0a4e8;  // mparams.granularity
extern unsigned __int64 DAT_145b0a4f0;  // mparams.mmap_threshold

void* hks_mmap(mstate m, unsigned __int64 size);
void* prepend_alloc(mstate m, char* newbase, char* oldbase, unsigned __int64 nb);

void hks_dlmalloc_init_mparams();                                                      // init_mparams
void* hks_dlmalloc_mmap_alloc(mstate m, unsigned __int64 nb);                        // mmap_alloc
void hks_dlmalloc_init_top(mstate m, mchunkptr p, unsigned __int64 s);              // init_top
void hks_dlmalloc_add_segment(mstate m, char* base, unsigned __int64 size, unsigned int sflags);  // add_segment

// @f4-second-body 0x141a18270
// init_bins: every small bin starts as an empty list pointing at itself.
static void hks_dlmalloc_init_bins(mstate m)
{
  for (unsigned int i = 0; i < 32; ++i)
  {
    mchunkptr bin = (mchunkptr)(&m->smallbins[i << 1]);
    bin->fd = bin->bk = bin;
  }
}

// src: PC_PDB_2019 0x141a18870
void* sys_alloc(mstate m, unsigned __int64 nb)
{
  char* tbase = (char*)-1;
  unsigned __int64 tsize = 0;
  unsigned int mmap_flag = 0;

  if (mparams_f == 0)
    hks_dlmalloc_init_mparams();

  // Large requests of an initialized mspace go straight to a mapping.
  if ((m->mflags & USE_MMAP_BIT) != 0 && nb >= DAT_145b0a4f0 && m->topsize != 0)
  {
    void* mem = hks_dlmalloc_mmap_alloc(m, nb);
    if (mem != 0)
      return mem;
  }

  // dlmalloc tries MORECORE first; this build only maps.
  if (tbase == (char*)-1)
  {
    unsigned __int64 rsize = (nb + DAT_145b0a4e8 + TOP_FOOT_SIZE + MALLOC_ALIGNMENT - 1) & ~(DAT_145b0a4e8 - 1);
    if (rsize > nb)
    {
      char* mp = (char*)hks_mmap(m, rsize);
      if (mp != (char*)-1)
      {
        tbase = mp;
        tsize = rsize;
        mmap_flag = USE_MMAP_BIT;
      }
    }
  }

  if (tbase != (char*)-1)
  {
    if ((m->footprint += tsize) > m->max_footprint)
      m->max_footprint = m->footprint;

    if (m->top == 0)
    {
      // First segment of this mspace: the mstate itself sits in a chunk of it.
      if (m->least_addr == 0 || tbase < m->least_addr)
        m->least_addr = tbase;
      m->magic = mparams_f;
      m->seg.base = tbase;
      m->seg.size = tsize;
      m->seg.sflags = mmap_flag;
      m->release_checks = MAX_RELEASE_CHECK_RATE;
      hks_dlmalloc_init_bins(m);
      mchunkptr mn = next_chunk(mem2chunk(m));
      hks_dlmalloc_init_top(m, mn, (unsigned __int64)((tbase + tsize) - (char*)mn) - TOP_FOOT_SIZE);
    }
    else
    {
      // The new mapping may continue an existing segment.
      msegmentptr s = &m->seg;
      while (s != 0 && tbase != s->base + s->size)
        s = s->next;

      if (s != 0 &&
          (s->sflags & SEG_IMMUTABLE) == 0 &&
          (s->sflags & USE_MMAP_BIT) == mmap_flag &&
          (char*)m->top >= s->base &&
          (char*)m->top < s->base + s->size)
      {
        s->size += tsize;
        hks_dlmalloc_init_top(m, m->top, m->topsize + tsize);
      }
      else
      {
        if (tbase < m->least_addr)
          m->least_addr = tbase;

        // Or it may end where an existing segment starts.
        s = &m->seg;
        while (s != 0 && s->base != tbase + tsize)
          s = s->next;

        if (s != 0 && (s->sflags & SEG_IMMUTABLE) == 0 && (s->sflags & USE_MMAP_BIT) == mmap_flag)
        {
          char* base = s->base;
          s->size += tsize;
          s->base = tbase;
          return prepend_alloc(m, tbase, base, nb);
        }

        hks_dlmalloc_add_segment(m, tbase, tsize, mmap_flag);
      }
    }

    if (nb < m->topsize)
    {
      mchunkptr p = m->top;
      unsigned __int64 rest = m->topsize - nb;
      m->topsize = rest;
      m->top = chunk_plus_offset(p, nb);
      m->top->head = rest | PREV_INUSE;
      p->head = nb | PREV_INUSE | CINUSE;
      return chunk2mem(p);
    }
  }

  return 0;
}

}  // namespace dlmalloc
}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a18870
#pragma pop_macro("CINUSE")
#pragma pop_macro("FLAG4")
#pragma pop_macro("FLAG_BITS")
#pragma pop_macro("MALLOC_ALIGNMENT")
#pragma pop_macro("MAX_RELEASE_CHECK_RATE")
#pragma pop_macro("PREV_INUSE")
#pragma pop_macro("SEG_IMMUTABLE")
#pragma pop_macro("SIZE_T_SIZE")
#pragma pop_macro("TOP_FOOT_SIZE")
#pragma pop_macro("USE_MMAP_BIT")
#pragma pop_macro("chunk2mem")
#pragma pop_macro("chunk_plus_offset")
#pragma pop_macro("mem2chunk")
#pragma pop_macro("next_chunk")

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

// @f4 0x141a194e0
// hkbInternal::hks::dlmalloc::internal_realloc   hks_dlmalloc.cpp:3272
namespace f4m_141a194f0 {
namespace hkbInternal
{
    namespace hks
    {
        namespace dlmalloc
        {
            // src: dlmalloc 2.8.6 (malloc_chunk)
            struct malloc_chunk
            {
                size_t prev_foot;         // 0x00
                size_t head;              // 0x08
                malloc_chunk* fd;         // 0x10
                malloc_chunk* bk;         // 0x18
            };

            // src: dlmalloc 2.8.6 (malloc_state, the fields this function uses; offsets from the game code)
            struct malloc_state
            {
                char cData00[0x10];
                size_t topsize;           // 0x10
                char cData18[0x28 - 0x18];
                malloc_chunk* top;        // 0x28
            };

            // src: dlmalloc 2.8.6 (malloc_params)
            struct malloc_params
            {
                size_t magic;             // 0x00
                size_t page_size;         // 0x08
                size_t granularity;       // 0x10
                size_t mmap_threshold;    // 0x18
                size_t trim_threshold;    // 0x20
            };

            void* hks_mspace_malloc(void* msp, size_t bytes);
        }
    }
}

using hkbInternal::hks::dlmalloc::malloc_chunk;
using hkbInternal::hks::dlmalloc::malloc_state;

extern hkbInternal::hks::dlmalloc::malloc_params mparams_f;   // mparams

void hks_dlmalloc_hks_mspace_free(malloc_state* m, void* mem);   // the allocator's free (unnamed in the symbols)

// The chunk macros of dlmalloc.
static const size_t PINUSE_BIT = 1;
static const size_t CINUSE_BIT = 2;
static const size_t INUSE_BITS = PINUSE_BIT | CINUSE_BIT;
static const size_t CHUNK_ALIGN_MASK = 7;
static const size_t MIN_CHUNK_SIZE = 0x20;
static const size_t MAX_REQUEST = (size_t)-128;

static inline size_t chunksize(const malloc_chunk* p) { return p->head & ~(size_t)7; }
static inline bool is_mmapped(const malloc_chunk* p) { return (p->head & INUSE_BITS) == 0; }
static inline size_t overhead_for(const malloc_chunk* p) { return is_mmapped(p) ? 16 : 8; }
static inline malloc_chunk* chunk_plus_offset(malloc_chunk* p, size_t s) { return (malloc_chunk*)((char*)p + s); }
static inline malloc_chunk* mem2chunk(void* mem) { return (malloc_chunk*)((char*)mem - 16); }
static inline void* chunk2mem(malloc_chunk* p) { return (char*)p + 16; }
static inline size_t request2size(size_t req) { return req < MIN_CHUNK_SIZE - 8 - 1 ? MIN_CHUNK_SIZE : (req + 8 + CHUNK_ALIGN_MASK) & ~CHUNK_ALIGN_MASK; }
static inline void set_inuse(malloc_chunk* p, size_t s)
{
    p->head = (p->head & PINUSE_BIT) | s | CINUSE_BIT;
    chunk_plus_offset(p, s)->head |= PINUSE_BIT;
}

static inline void set_inuse_and_pinuse(malloc_chunk* p, size_t s)
{
    p->head = s | PINUSE_BIT | CINUSE_BIT;
    chunk_plus_offset(p, s)->head |= PINUSE_BIT;
}

// mmap_resize (file-static, unnamed in the symbols): keeps a mapped chunk if it is big enough but not too big (no remapping here).
static malloc_chunk* hks_dlmalloc_mmap_resize(malloc_state* m, malloc_chunk* oldp, size_t nb)
{
    size_t oldsize = chunksize(oldp);
    if ((nb >> 3) < 32)
        return 0;
    if (oldsize >= nb + sizeof(size_t) && (oldsize - nb) <= (mparams_f.granularity << 1))
        return oldp;
    return 0;
}

// hkbInternal::hks::dlmalloc::internal_realloc (dlmalloc's internal_realloc): shrinks in place, grows into the top
// chunk, or else allocates, copies and frees. It is file-static in the game, so it carries no decorated name and
// keeps its placeholder name here.
// src: PC_PDB_2019 0x141a194f0
void* hks_dlmalloc_internal_realloc(malloc_state* m, void* oldmem, size_t bytes)
{
    if (bytes >= MAX_REQUEST)
        return 0;

    malloc_chunk* oldp = mem2chunk(oldmem);
    size_t oldsize = chunksize(oldp);
    malloc_chunk* next = chunk_plus_offset(oldp, oldsize);
    malloc_chunk* newp = 0;
    void* extra = 0;

    // Try to either shrink or extend into top. Else malloc-copy-free.
    size_t nb = request2size(bytes);
    if (is_mmapped(oldp))
        newp = hks_dlmalloc_mmap_resize(m, oldp, nb);
    else if (oldsize >= nb)
    {
        // already big enough
        size_t rsize = oldsize - nb;
        newp = oldp;
        if (rsize >= MIN_CHUNK_SIZE)
        {
            malloc_chunk* remainder = chunk_plus_offset(newp, nb);
            set_inuse(newp, nb);
            set_inuse_and_pinuse(remainder, rsize);
            extra = chunk2mem(remainder);
        }
    }
    else if (next == m->top && oldsize + m->topsize > nb)
    {
        // Expand into top
        size_t newsize = oldsize + m->topsize;
        size_t newtopsize = newsize - nb;
        malloc_chunk* newtop = chunk_plus_offset(oldp, nb);
        set_inuse(oldp, nb);
        newtop->head = newtopsize | PINUSE_BIT;
        m->top = newtop;
        m->topsize = newtopsize;
        newp = oldp;
    }

    if (newp != 0)
    {
        if (extra != 0)
            hks_dlmalloc_hks_mspace_free(m, extra);
        return chunk2mem(newp);
    }
    else
    {
        void* newmem = hkbInternal::hks::dlmalloc::hks_mspace_malloc(m, bytes);
        if (newmem != 0)
        {
            size_t oc = oldsize - overhead_for(oldp);
            memcpy(newmem, oldmem, (oc < bytes) ? oc : bytes);
            hks_dlmalloc_hks_mspace_free(m, oldmem);
        }
        return newmem;
    }
}
}   // namespace f4m_141a194f0

// @f4 0x141a19690
// hkbInternal::hks::dlmalloc::init_user_mstate   hks_dlmalloc.cpp:3360
namespace f4m_141a196a0 {
namespace hkbInternal
{
    namespace hks
    {
        namespace dlmalloc
        {
            // src: dlmalloc 2.8.4 (malloc_chunk)
            struct malloc_chunk
            {
                size_t prev_foot;         // 0x00
                size_t head;              // 0x08
                malloc_chunk* fd;         // 0x10
                malloc_chunk* bk;         // 0x18
            };

            // src: dlmalloc 2.8.4 (malloc_segment)
            struct malloc_segment
            {
                char* base;               // 0x00
                size_t size;              // 0x08
                malloc_segment* next;     // 0x10
                unsigned int sflags;      // 0x18
            };

            // src: dlmalloc 2.8.4 (malloc_state, 64-bit, no locks; offsets from the game code), with three fields
            // the game's copy adds after exts (their names are not known)
            struct malloc_state
            {
                unsigned int smallmap;          // 0x00
                unsigned int treemap;           // 0x04
                size_t dvsize;                  // 0x08
                size_t topsize;                 // 0x10
                char* least_addr;               // 0x18
                malloc_chunk* dv;               // 0x20
                malloc_chunk* top;              // 0x28
                size_t trim_check;              // 0x30
                size_t release_checks;          // 0x38
                size_t magic;                   // 0x40
                malloc_chunk* smallbins[(32 + 1) * 2];   // 0x48
                void* treebins[32];             // 0x258
                size_t footprint;               // 0x358
                size_t max_footprint;           // 0x360
                unsigned int mflags;            // 0x368
                malloc_segment seg;             // 0x370
                void* extp;                     // 0x390
                size_t exts;                    // 0x398
                size_t uiExtra3a0;              // 0x3a0
                size_t uiStateSize;             // 0x3a8
                size_t uiInitialSize;           // 0x3b0
                char cData3b8[0x3d0 - 0x3b8];
            };

            // src: dlmalloc 2.8.4 (malloc_params)
            struct malloc_params
            {
                volatile size_t magic;    // 0x00 (volatile as declared in malloc-2.8.4.c:2477)
                size_t page_size;         // 0x08
                size_t granularity;       // 0x10
                size_t mmap_threshold;    // 0x18
                size_t trim_threshold;    // 0x20
                unsigned int default_mflags;   // 0x28
            };
        }
    }
}

using hkbInternal::hks::dlmalloc::malloc_chunk;
using hkbInternal::hks::dlmalloc::malloc_state;

extern hkbInternal::hks::dlmalloc::malloc_params mparams_f;   // hkbInternal::hks::dlmalloc::mparams (file-static)

void hks_dlmalloc_init_top(malloc_state* m, malloc_chunk* p, size_t psize);   // hkbInternal::hks::dlmalloc::init_top (file-static)

// The chunk macros of dlmalloc.
static const size_t PINUSE_BIT = 1;
static const size_t CINUSE_BIT = 2;
static const size_t CHUNK_ALIGN_MASK = 7;
static const size_t MALLOC_ALIGNMENT = 8;
static const size_t TOP_FOOT_SIZE = 0x48;
static const size_t MAX_RELEASE_CHECK_RATE = 4095;
static const unsigned int USE_NONCONTIGUOUS_BIT = 4;

static inline size_t align_offset(const void* a)
{
    return ((size_t)a & CHUNK_ALIGN_MASK) == 0 ? 0 : ((MALLOC_ALIGNMENT - ((size_t)a & CHUNK_ALIGN_MASK)) & CHUNK_ALIGN_MASK);
}
static inline void* chunk2mem(void* p) { return (char*)p + 16; }
static inline malloc_chunk* mem2chunk(void* mem) { return (malloc_chunk*)((char*)mem - 16); }
// Q14: the game aligns on the block address itself (the same low bits as its chunk2mem).
static inline malloc_chunk* align_as_chunk(char* a) { return (malloc_chunk*)(a + align_offset(a)); }
static inline size_t pad_request(size_t req) { return (req + 8 + CHUNK_ALIGN_MASK) & ~CHUNK_ALIGN_MASK; }
static inline malloc_chunk* smallbin_at(malloc_state* m, unsigned int i) { return (malloc_chunk*)&m->smallbins[i << 1]; }

// hkbInternal::hks::dlmalloc::init_bins (file-static): links every small bin to itself.
static void hks_dlmalloc_init_bins(malloc_state* m)
{
    for (unsigned int i = 0; i < 32; ++i)
    {
        malloc_chunk* bin = smallbin_at(m, i);
        bin->fd = bin->bk = bin;
    }
}

// hkbInternal::hks::dlmalloc::init_user_mstate (dlmalloc's): builds an allocator state at the start of a
// caller-supplied block. It is file-static in the game, so it carries no decorated name and keeps its placeholder
// name here.
// src: PC_PDB_2019 0x141a196a0
malloc_state* hks_dlmalloc_init_user_mstate(char* tbase, size_t tsize)
{
    size_t msize = pad_request(sizeof(malloc_state));
    malloc_chunk* mn;
    malloc_chunk* msp = align_as_chunk(tbase);
    malloc_state* m = (malloc_state*)(chunk2mem(msp));
    memset(m, 0, msize);
    // Q14: both parameters are read into locals here, before the stores, as the game's code does.
    const size_t magic = mparams_f.magic;
    const unsigned int mflags = mparams_f.default_mflags;
    msp->head = (msize | PINUSE_BIT | CINUSE_BIT);
    m->seg.base = m->least_addr = tbase;
    m->seg.size = m->footprint = m->max_footprint = tsize;
    m->magic = magic;
    m->release_checks = MAX_RELEASE_CHECK_RATE;
    m->mflags = mflags | USE_NONCONTIGUOUS_BIT;
    m->extp = 0;
    m->exts = 0;
    m->uiExtra3a0 = 0;
    m->uiStateSize = msize;
    m->uiInitialSize = tsize;
    hks_dlmalloc_init_bins(m);
    // next_chunk(mem2chunk(m)), written out (Q14: the order of the additions).
    mn = (malloc_chunk*)((char*)m - 16 + (mem2chunk(m)->head & ~(size_t)7));
    hks_dlmalloc_init_top(m, mn, (size_t)((tbase + tsize) - (char*)mn) - TOP_FOOT_SIZE);
    return m;
}
}   // namespace f4m_141a196a0

// @f4 0x141a1ba90
// hkbInternal::hks::HashTable::getByString   table.cpp:712
namespace f4m_141a1baa0 {
namespace hkbInternal
{
namespace hks
{
class InternString;
class HashTable;
class UserData;
class Closure;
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

extern const HksObject hkbInternal_hks_NilValue;   // the shared nil object

namespace hks
{
struct ChunkHeader
{
    unsigned __int64 m_header0;
    unsigned __int64 m_header1;
};

class Metatable;

// hkbInternal::hks pointer hash (0x141a36e80)
static unsigned int hkbInternal_hks_STRING_HASH(unsigned int mask, const void* p)
{
    unsigned __int64 h = reinterpret_cast<unsigned __int64>(p);
    return static_cast<unsigned int>((((h >> 3) ^ h) >> 5 ^ h) & mask);
}


class HashTable : public ChunkHeader
{
public:
    class Node
    {
    public:
        HksObject m_key;
        HksObject m_value;
    };

    HksObject getByString(HksObject key) const;

    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;
};

inline unsigned int typeOf(HksObject obj)
{
    return obj.t & 0xf;
}

inline InternString* stringOf(HksObject obj)
{
    return obj.v.str;
}

inline bool sameKey(HksObject a, HksObject b)
{
    return typeOf(a) == typeOf(b) && a.v.ptr == b.v.ptr;
}

// src: PC_PDB_2019 0x141a1baa0
HksObject HashTable::getByString(HksObject key) const
{
    Node* hashPart = m_hashPart;
    if (hashPart)
    {
        Node* node = &hashPart[hkbInternal_hks_STRING_HASH(m_mask, stringOf(key))];
        do
        {
            if (sameKey(node->m_key, key))
                return node->m_value;
            node = reinterpret_cast<Node**>(hashPart)[-1 - (node - hashPart)];
        } while (node);
    }
    return hkbInternal_hks_NilValue;
}
}
}
}   // namespace f4m_141a1baa0

// @f4 0x141a1bb60
// hkbInternal::hks::HashTable::getByNumber   table.cpp:638
namespace f4m_141a1bb70 {
namespace hkbInternal
{
namespace hks
{
class InternString;
class HashTable;
class UserData;
class Closure;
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

extern const HksObject hkbInternal_hks_NilValue;   // the shared nil object

namespace hks
{
struct ChunkHeader
{
    unsigned __int64 m_header0;
    unsigned __int64 m_header1;
};

class Metatable;

// hkbInternal::hks::HASH_INTEGER (0x141a36e40)
static unsigned int hkbInternal_hks_HASH_INTEGER(unsigned int mask, int key)
{
    return mask & key;
}

// hkbInternal::hks::HASH_NUMBER (0x141a36e50)
static unsigned int hkbInternal_hks_HASH_NUMBER(unsigned int mask, float number)
{
    return hkbInternal_hks_HASH_INTEGER(mask, static_cast<int>(number));
}


class HashTable : public ChunkHeader
{
public:
    class Node
    {
    public:
        HksObject m_key;
        HksObject m_value;
    };

    HksObject getByNumber(float number) const;

    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;
};

inline float numberOf(HksObject obj)
{
    return obj.v.number;
}

inline unsigned int typeOf(HksObject obj)
{
    return obj.t & 0xf;
}

// src: PC_PDB_2019 0x141a1bb70
HksObject HashTable::getByNumber(float number) const
{
    if (m_arrayPart)
    {
        int k = static_cast<int>(number);
        if (static_cast<float>(k) == number)
        {
            unsigned int index = k - 1;
            if (index < m_arraySize)
                return m_arrayPart[index];
        }
    }
    Node* hashPart = m_hashPart;
    if (hashPart)
    {
        Node* node = &hashPart[hkbInternal_hks_HASH_NUMBER(m_mask, number)];
        do
        {
            if (typeOf(node->m_key) == 3 && numberOf(node->m_key) == number)
                return node->m_value;
            node = reinterpret_cast<Node**>(hashPart)[-1 - (node - hashPart)];
        } while (node);
    }
    return hkbInternal_hks_NilValue;
}
}
}
}   // namespace f4m_141a1bb70

// @f4 0x141a1bf90
// hkbInternal::hks::HashTable::getNext   table.cpp:615
namespace f4m_141a1bfa0 {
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
    TNIL = 0,
    TNUMBER = 3
};

struct ChunkHeader
{
    unsigned __int64 m_header0;
    unsigned __int64 m_header1;
};

class Metatable;

// hkbInternal::hks array index of a key (0x141a36d30)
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

class HashTable : public ChunkHeader
{
public:
    class Node
    {
    public:
        HksObject m_key;
        HksObject m_value;
    };

    HksObject getNext(HksObject* key);

protected:
    HksObject getNextArray(HksObject* key) const;
    HksObject getNextHash(HksObject* key) const;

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

// src: PC_PDB_2019 0x141a1bfa0
HksObject HashTable::getNext(HksObject* key)
{
    if ((key->t & 0xf) == TNIL)
        return getNextArray(key);
    if (m_arraySize)
    {
        int k = hkbInternal_hks_toIntIndex(key);
        if (k > 0 && static_cast<unsigned int>(k - 1) < m_arraySize)
            return getNextArray(key);
    }
    return getNextHash(key);
}
}
}
}   // namespace f4m_141a1bfa0

// @f4 0x141a1c160
// hkbInternal::hks::HashTable::getArrayValue   table.cpp:748
namespace f4m_141a1c170 {
namespace hkbInternal
{
namespace hks
{
class InternString;
class HashTable;
class UserData;
class Closure;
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

extern const HksObject hkbInternal_hks_NilValue;   // the shared nil object

namespace hks
{
struct ChunkHeader
{
    unsigned __int64 m_header0;
    unsigned __int64 m_header1;
};

class Metatable;

// hkbInternal::hks integer hash (0x141a36e40)
static unsigned int hkbInternal_hks_HASH_INTEGER(unsigned int mask, int key)
{
    return mask & key;
}


class HashTable : public ChunkHeader
{
public:
    class Node
    {
    public:
        HksObject m_key;
        HksObject m_value;
    };

    HksObject getArrayValue(int k) const;

    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;
};

inline float numberOf(HksObject obj)
{
    return obj.v.number;
}

inline unsigned int typeOf(HksObject obj)
{
    return obj.t & 0xf;
}

// src: PC_PDB_2019 0x141a1c170
HksObject HashTable::getArrayValue(int k) const
{
    unsigned int index = k - 1;
    if (index < m_arraySize)
        return m_arrayPart[index];
    Node* hashPart = m_hashPart;
    if (hashPart)
    {
        Node* node = &hashPart[hkbInternal_hks_HASH_INTEGER(m_mask, k)];
        do
        {
            if (typeOf(node->m_key) == 3 && numberOf(node->m_key) == static_cast<float>(k))
                return node->m_value;
            node = reinterpret_cast<Node**>(hashPart)[-1 - (node - hashPart)];
        } while (node);
    }
    return hkbInternal_hks_NilValue;
}
}
}
}   // namespace f4m_141a1c170

// @f4 0x141a1c530
// hkbInternal::hks::HashTable::findKeyIntegerPosition   table.cpp:1278
namespace f4m_141a1c540 {
namespace hkbInternal
{
namespace hks
{
class InternString;
class HashTable;
class UserData;
class Closure;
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
struct ChunkHeader
{
    unsigned __int64 m_header0;
    unsigned __int64 m_header1;
};

class Metatable;

// hkbInternal::hks integer hash (0x141a36e40)
static unsigned int hkbInternal_hks_HASH_INTEGER(unsigned int mask, int key)
{
    return mask & key;
}


class HashTable : public ChunkHeader
{
public:
    class Node
    {
    public:
        HksObject m_key;
        HksObject m_value;
    };

    Node* findKeyIntegerPosition(int kvalue) const;

    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;
};

inline float numberOf(HksObject obj)
{
    return obj.v.number;
}

inline unsigned int typeOf(HksObject obj)
{
    return obj.t & 0xf;
}

// src: PC_PDB_2019 0x141a1c540
HashTable::Node* HashTable::findKeyIntegerPosition(int kvalue) const
{
    Node* hashPart = m_hashPart;
    Node* node = &hashPart[hkbInternal_hks_HASH_INTEGER(m_mask, kvalue)];
    do
    {
        if (typeOf(node->m_key) == 3 && numberOf(node->m_key) == static_cast<float>(kvalue))
            return node;
        node = reinterpret_cast<Node**>(hashPart)[-1 - (node - hashPart)];
    } while (node);
    return 0;
}
}
}
}   // namespace f4m_141a1c540

// @f4 0x141a1c5b0
// hkbInternal::hks::HashTable::findKeyStringPosition   table.cpp:1295
namespace f4m_141a1c5c0 {
namespace hkbInternal
{
namespace hks
{
class InternString;
class HashTable;
class UserData;
class Closure;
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
struct ChunkHeader
{
    unsigned __int64 m_header0;
    unsigned __int64 m_header1;
};

class Metatable;

// hkbInternal::hks pointer hash (0x141a36e80)
static unsigned int hkbInternal_hks_STRING_HASH(unsigned int mask, const void* p)
{
    unsigned __int64 h = reinterpret_cast<unsigned __int64>(p);
    return static_cast<unsigned int>((((h >> 3) ^ h) >> 5 ^ h) & mask);
}


class HashTable : public ChunkHeader
{
public:
    class Node
    {
    public:
        HksObject m_key;
        HksObject m_value;
    };

    Node* findKeyStringPosition(InternString* const kvalue) const;

    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;
};

inline bool isStringKey(HksObject key, InternString* const kvalue)
{
    return (key.t & 0xf) == 4 && key.v.str == kvalue;
}

// src: PC_PDB_2019 0x141a1c5c0
HashTable::Node* HashTable::findKeyStringPosition(InternString* const kvalue) const
{
    if (m_mask + 1 != 0)
    {
        Node* hashPart = m_hashPart;
        Node* node = &hashPart[hkbInternal_hks_STRING_HASH(m_mask, kvalue)];
        do
        {
            if (isStringKey(node->m_key, kvalue))
                return node;
            node = reinterpret_cast<Node**>(hashPart)[-1 - (node - hashPart)];
        } while (node);
    }
    return 0;
}

}
}
}   // namespace f4m_141a1c5c0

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

// @f4 0x141a21750
// hkbInternal::hks::Parser::parsePrimaryExpression   compilerparser.cpp:969
namespace f4m_141a21760 {
namespace hkbInternal {
struct lua_State;

namespace hks {
class CompilerStateInterface;
class InternString;

class CompilerTokens {};
class BinOperatorEnum {};
class UnOperatorEnum {};

// src: PC_PDB_2019 0x141a2bfe0
class CompilerToken
{
public:
    int m_id;
    InternString* m_string;
};

// The lexer's members before the current token are not in the facts; they are named by their offsets.
class CompilerLexer
{
public:
    void readToken();
    const CompilerToken& hks_CompilerLexer_getCurrentToken() const;

    void* m_pUnknown00;   // 0x00
    void* m_pUnknown08;   // 0x08
    void* m_pUnknown10;   // 0x10
    void* m_pUnknown18;   // 0x18
    void* m_pUnknown20;   // 0x20
    void* m_pUnknown28;   // 0x28
    void* m_pUnknown30;   // 0x30
    void* m_pUnknown38;   // 0x38
    void* m_pUnknown40;   // 0x40
    void* m_pUnknown48;   // 0x48
    void* m_pUnknown50;   // 0x50
    void* m_pUnknown58;   // 0x58
    CompilerToken m_currentToken;   // 0x60
};

// src: reasoned name (unnamed member of the same unit, hkbScriptInternal.cpp, kept out of line under /Ob1: the
// lexer's current token; its kept copy 0x141a1ecf0 is lea rax,[rcx+0x60] / ret).
// Q14: defined here (not only declared) because the game's unit saw this body: the compiler then knows the call
// writes no memory and keeps m_lexer in a register across it at the switch, as the game does.
// @f4-second-body 0x141a1ecf0
const CompilerToken& CompilerLexer::hks_CompilerLexer_getCurrentToken() const
{
    return m_currentToken;
}

// src: PC_PDB_2019 (vftable ??_7CompilerParseAcceptor; slot names and signatures from its override in Preprocessor,
// ??_7Preprocessor 0x142df7738)
class CompilerParseAcceptor
{
public:
    virtual ~CompilerParseAcceptor();   // slot 0
    virtual void onParseStart() = 0;   // slot 1 (+0x8)
    virtual void onParseEnd() = 0;   // slot 2 (+0x10)
    virtual void onEnterBlock(int) = 0;   // slot 3 (+0x18)
    virtual void onLeaveBlock() = 0;   // slot 4 (+0x20)
    virtual void onIfBranch() = 0;   // slot 5 (+0x28)
    virtual void onIfThenStart() = 0;   // slot 6 (+0x30)
    virtual void onIfThenEnd() = 0;   // slot 7 (+0x38)
    virtual void onIfStart() = 0;   // slot 8 (+0x40)
    virtual void onElseifStart() = 0;   // slot 9 (+0x48)
    virtual void onElseStart() = 0;   // slot 10 (+0x50)
    virtual void onElseEnd() = 0;   // slot 11 (+0x58)
    virtual void onIfEnd() = 0;   // slot 12 (+0x60)
    virtual void onWhileStart() = 0;   // slot 13 (+0x68)
    virtual void onWhileEnd() = 0;   // slot 14 (+0x70)
    virtual void onWhileConditionStart() = 0;   // slot 15 (+0x78)
    virtual void onWhileConditionEnd() = 0;   // slot 16 (+0x80)
    virtual void onWhileBodyStart() = 0;   // slot 17 (+0x88)
    virtual void onWhileBodyEnd() = 0;   // slot 18 (+0x90)
    virtual void onForStart() = 0;   // slot 19 (+0x98)
    virtual void onForEnd() = 0;   // slot 20 (+0xa0)
    virtual void onForBody() = 0;   // slot 21 (+0xa8)
    virtual void onForBodyStart() = 0;   // slot 22 (+0xb0)
    virtual void onForBodyEnd() = 0;   // slot 23 (+0xb8)
    virtual void onForNumericStart(unsigned int) = 0;   // slot 24 (+0xc0)
    virtual void onForNumericEnd() = 0;   // slot 25 (+0xc8)
    virtual void onForNumericIterator(InternString*) = 0;   // slot 26 (+0xd0)
    virtual void onForNumericInitValueStart() = 0;   // slot 27 (+0xd8)
    virtual void onForNumericInitValueEnd() = 0;   // slot 28 (+0xe0)
    virtual void onForNumericLimitValueStart() = 0;   // slot 29 (+0xe8)
    virtual void onForNumericLimitValueEnd() = 0;   // slot 30 (+0xf0)
    virtual void onForNumericStepValueStart() = 0;   // slot 31 (+0xf8)
    virtual void onForNumericStepValueEnd() = 0;   // slot 32 (+0x100)
    virtual void onForNumericDefaultStep() = 0;   // slot 33 (+0x108)
    virtual void onForListStart() = 0;   // slot 34 (+0x110)
    virtual void onForListEnd() = 0;   // slot 35 (+0x118)
    virtual void onForListIteratorsStart() = 0;   // slot 36 (+0x120)
    virtual void onForListIteratorsEnd() = 0;   // slot 37 (+0x128)
    virtual void onForListIterator(InternString*) = 0;   // slot 38 (+0x130)
    virtual void onForListIterSourceStart() = 0;   // slot 39 (+0x138)
    virtual void onForListIterSourceEnd(unsigned int) = 0;   // slot 40 (+0x140)
    virtual void onRepeatStart() = 0;   // slot 41 (+0x148)
    virtual void onRepeatEnd() = 0;   // slot 42 (+0x150)
    virtual void onRepeatBodyStart() = 0;   // slot 43 (+0x158)
    virtual void onRepeatBodyEnd() = 0;   // slot 44 (+0x160)
    virtual void onRepeatConditionalStart() = 0;   // slot 45 (+0x168)
    virtual void onRepeatConditionalEnd() = 0;   // slot 46 (+0x170)
    virtual void onFunctionStart() = 0;   // slot 47 (+0x178)
    virtual void onFunctionEnd(unsigned int) = 0;   // slot 48 (+0x180)
    virtual void onFunctionFirstName(InternString*) = 0;   // slot 49 (+0x188)
    virtual void onFunctionNameField(InternString*) = 0;   // slot 50 (+0x190)
    virtual void onFunctionNeedsSelf(InternString*) = 0;   // slot 51 (+0x198)
    virtual void onFunctionArglistStart() = 0;   // slot 52 (+0x1a0)
    virtual void onFunctionArglistEnd() = 0;   // slot 53 (+0x1a8)
    virtual void onFunctionParam(InternString*) = 0;   // slot 54 (+0x1b0)
    virtual void onFunctionParamVararg() = 0;   // slot 55 (+0x1b8)
    virtual void onFunctionArglistEmpty() = 0;   // slot 56 (+0x1c0)
    virtual void onFunctionBodyStart() = 0;   // slot 57 (+0x1c8)
    virtual void onFunctionBodyEnd() = 0;   // slot 58 (+0x1d0)
    virtual void onFunctionCall() = 0;   // slot 59 (+0x1d8)
    virtual void onLocalFunctionStart() = 0;   // slot 60 (+0x1e0)
    virtual void onLocalFunctionName(InternString*) = 0;   // slot 61 (+0x1e8)
    virtual void onLocalFunctionEnd() = 0;   // slot 62 (+0x1f0)
    virtual void onLocalDefStart() = 0;   // slot 63 (+0x1f8)
    virtual void onLocalDefEnd() = 0;   // slot 64 (+0x200)
    virtual void onLocalDefined(InternString*) = 0;   // slot 65 (+0x208)
    virtual void onLocalDefAssignmentStart() = 0;   // slot 66 (+0x210)
    virtual void onLocalDefAssignmentEnd(unsigned int) = 0;   // slot 67 (+0x218)
    virtual void onLocalDefNoAssignment() = 0;   // slot 68 (+0x220)
    virtual void onReturnEmpty() = 0;   // slot 69 (+0x228)
    virtual void onReturnListStart() = 0;   // slot 70 (+0x230)
    virtual void onReturnListEnd(unsigned int) = 0;   // slot 71 (+0x238)
    virtual void onBreak() = 0;   // slot 72 (+0x240)
    virtual void onPrefixSubExpressionStart() = 0;   // slot 73 (+0x248)
    virtual void onPrefixSubExpressionEnd() = 0;   // slot 74 (+0x250)
    virtual void onPrefixIdent(InternString*) = 0;   // slot 75 (+0x258)
    virtual void onFieldSeparator() = 0;   // slot 76 (+0x260)
    virtual void onField(InternString*) = 0;   // slot 77 (+0x268)
    virtual void onIndexStart() = 0;   // slot 78 (+0x270)
    virtual void onIndexEnd() = 0;   // slot 79 (+0x278)
    virtual void onFunctionArgumentsStart() = 0;   // slot 80 (+0x280)
    virtual void onFunctionArgumentsEnd(unsigned int) = 0;   // slot 81 (+0x288)
    virtual void onFunctionArgumentsEmpty() = 0;   // slot 82 (+0x290)
    virtual void onFunctionArgumentsTable() = 0;   // slot 83 (+0x298)
    virtual void onFunctionArgumentsLiteral(InternString*) = 0;   // slot 84 (+0x2a0)
    virtual void onFunctionArgumentsListStart() = 0;   // slot 85 (+0x2a8)
    virtual void onFunctionArgumentsListEnd() = 0;   // slot 86 (+0x2b0)
    virtual void onFunctionBodystatStart(int, unsigned int) = 0;   // slot 87 (+0x2b8)
    virtual void onFunctionBodystatEnd() = 0;   // slot 88 (+0x2c0)
    virtual void onFunctionNameParsed() = 0;   // slot 89 (+0x2c8)
    virtual void onConstructorStart() = 0;   // slot 90 (+0x2d0)
    virtual void onConstructorEnd() = 0;   // slot 91 (+0x2d8)
    virtual void onConstructorNextField() = 0;   // slot 92 (+0x2e0)
    virtual void onConstructorListFieldStart() = 0;   // slot 93 (+0x2e8)
    virtual void onConstructorListFieldEnd() = 0;   // slot 94 (+0x2f0)
    virtual void onRecordFieldStart() = 0;   // slot 95 (+0x2f8)
    virtual void onRecordFieldEnd() = 0;   // slot 96 (+0x300)
    virtual void onRecordFieldIdent(InternString*) = 0;   // slot 97 (+0x308)
    virtual void onRecordFieldAssignment() = 0;   // slot 98 (+0x310)
    virtual void onExpressionStart() = 0;   // slot 99 (+0x318)
    virtual void onExpressionEnd() = 0;   // slot 100 (+0x320)
    virtual void onExpressionNumber(float) = 0;   // slot 101 (+0x328)
    virtual void onExpressionString(InternString*) = 0;   // slot 102 (+0x330)
    virtual void onExpressionIntLiteral(unsigned __int64, int) = 0;   // slot 103 (+0x338)
    virtual void onExpressionNil() = 0;   // slot 104 (+0x340)
    virtual void onExpressionTrue() = 0;   // slot 105 (+0x348)
    virtual void onExpressionFalse() = 0;   // slot 106 (+0x350)
    virtual void onExpressionDots() = 0;   // slot 107 (+0x358)
    virtual void onExpressionListNext() = 0;   // slot 108 (+0x360)
    virtual void onSingleExpressionStart() = 0;   // slot 109 (+0x368)
    virtual void onSingleExpressionEnd() = 0;   // slot 110 (+0x370)
    virtual void onSubexpressionStart() = 0;   // slot 111 (+0x378)
    virtual void onUnaryOperatorStart(unsigned int) = 0;   // slot 112 (+0x380)
    virtual void onUnaryOperatorEnd(unsigned int) = 0;   // slot 113 (+0x388)
    virtual void onInfixOperatorStart(unsigned int) = 0;   // slot 114 (+0x390)
    virtual void onInfixOperatorEnd(unsigned int) = 0;   // slot 115 (+0x398)
    virtual void onSubexpressionEnd() = 0;   // slot 116 (+0x3a0)
    virtual void onExpressionIndexStart() = 0;   // slot 117 (+0x3a8)
    virtual void onExpressionIndexEnd() = 0;   // slot 118 (+0x3b0)
    virtual void onPrimaryExpressionStart() = 0;   // slot 119 (+0x3b8)
    virtual void onPrimaryExpressionEnd() = 0;   // slot 120 (+0x3c0)
    virtual void onSelfCall(InternString*) = 0;   // slot 121 (+0x3c8)
    virtual void onAssignmentStart(unsigned int) = 0;   // slot 122 (+0x3d0)
    virtual void onAssignmentEnd(unsigned int) = 0;   // slot 123 (+0x3d8)
    virtual void onAssignmentNextStart() = 0;   // slot 124 (+0x3e0)
};

// src: PC_PDB_2019 (layout, 0x38 bytes)
class Parser : CompilerTokens, BinOperatorEnum, UnOperatorEnum
{
protected:
    void parsePrimaryExpression(int& isExpressionCall);
    void parsePrefixExpression();
    void parseField();
    void parseIndex();
    void parseFunctionArguments();
    void checkCurrentToken(int expected);

    lua_State* m_state;
    CompilerStateInterface* m_compilerState;
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
    unsigned int m_numLevels;
    InternString* m_internedSource;
};
}
}


namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 0x141a21760
void Parser::parsePrimaryExpression(int& isExpressionCall)
{
    m_acceptor->onPrimaryExpressionStart();
    parsePrefixExpression();

    for (;;)
    {
        switch (m_lexer->hks_CompilerLexer_getCurrentToken().m_id)
        {
        case ':':
        {
            m_lexer->readToken();
            checkCurrentToken(0x400022);
            InternString* name = m_lexer->hks_CompilerLexer_getCurrentToken().m_string;
            m_lexer->readToken();
            m_acceptor->onSelfCall(name);
            parseFunctionArguments();
            isExpressionCall = 1;
            break;
        }
        case '.':
            parseField();
            isExpressionCall = 0;
            break;
        case '[':
            m_acceptor->onExpressionIndexStart();
            parseIndex();
            m_acceptor->onExpressionIndexEnd();
            isExpressionCall = 0;
            break;
        case '(':
        case '{':
        case 0x400023:
            m_acceptor->onFunctionCall();
            parseFunctionArguments();
            isExpressionCall = 1;
            break;
        default:
            return m_acceptor->onPrimaryExpressionEnd();
        }
    }
}

}
}
}   // namespace f4m_141a21760

// @f4 0x141a262e0
// hkbInternal::hks::CodeGenerator::FunctionGenerationState::resolveVariable   compilersdcodegenerator.cpp:3481
namespace f4m_141a262f0 {
namespace hkbInternal
{
    struct lua_State;

    enum HksObjectType
    {
        TANY = -2,
        TNONE = -1,
        TNIL = 0
    };

    namespace hks
    {
        class InternString;
        class StructProto;

        // Chunked vector: blocks of N elements in a linked list of nodes; the node holding the end is cached.
        template <typename T, int N, int M>
        class HksDynamicVector
        {
        public:
            struct Node
            {
                T m_elements[N];
                T* m_data;
                Node* m_next;
                Node* m_prev;
            };

            class iterator
            {
            public:
                T* get() const { return m_ptr; }

                T* prev()
                {
                    if (m_ptr)
                    {
                        if (m_ptr == m_node->m_data)
                        {
                            m_node = m_node->m_prev;
                            if (m_node)
                            {
                                m_ptr = m_node->m_data + (N - 1);
                                --m_index;
                            }
                            else
                            {
                                m_ptr = 0;
                            }
                        }
                        else
                        {
                            --m_ptr;
                            --m_index;
                        }
                    }
                    return m_ptr;
                }

                HksDynamicVector* m_vector;
                Node* m_node;
                T* m_ptr;
                unsigned int m_index;
            };

            T& operator[](unsigned int index) const
            {
                const unsigned int block = index / N;
                const unsigned int offset = index % N;
                if (m_size / N == block)
                    return m_current->m_data[offset];
                Node* node = m_head;
                for (unsigned int i = 0; i < block; ++i)
                    node = node->m_next;
                return node->m_data[offset];
            }

            iterator getEndIterator();

            lua_State* m_state;
            Node m_firstNode;
            Node* m_head;
            Node* m_current;
            T* m_top;
            T* m_end;
            unsigned int m_size;
            unsigned int m_capacity;
        };


        template <typename T, int N, int M>
        typename HksDynamicVector<T, N, M>::iterator HksDynamicVector<T, N, M>::getEndIterator()
        {
            iterator it;
            it.m_vector = this;
            if (m_top)
            {
                it.m_node = m_current;
                it.m_ptr = m_end;
                it.m_index = m_size;
                it.prev();
            }
            else
            {
                it.m_node = 0;
                it.m_ptr = 0;
                it.m_index = 0;
            }
            return it;
        }

        template <typename T, int N, int M>
        class HksDynamicDestructVector : public HksDynamicVector<T, N, M>
        {
        };

        template <typename T, int N>
        class HksStaticVector
        {
        public:
            HksStaticVector() : m_data(m_storage), m_top(m_storage - 1) {}

            T m_storage[N];
            T* m_data;
            T* m_top;
        };

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        };

        struct BinOperatorEnum
        {
        };

        struct UnOperatorEnum
        {
        };

        class CodeGenerator : public CompilerParseAcceptor, public BinOperatorEnum, public UnOperatorEnum
        {
        public:
            enum ExpressionKind
            {
                EXP_VOID = 0,
                EXP_LOCAL = 6
            };

            class ExpDescription
            {
            public:
                ExpDescription(ExpressionKind kind, int info, HksObjectType type, const StructProto* proto)
                    : m_kind(kind), m_trueExitsJumpList(-1), m_falseExitsJumpList(-1), m_inferredType(type), m_inferredProto(proto)
                {
                    m_data.m_s.m_info = info;
                }

                ExpressionKind m_kind;
                union
                {
                    struct
                    {
                        int m_info;
                        int m_aux;
                    } m_s;
                    void* m_ptr;
                    char m_raw[0x30];
                } m_data;
                int m_trueExitsJumpList;
                int m_falseExitsJumpList;
                HksStaticVector<unsigned char, 16> m_structLookupChain;
                HksObjectType m_inferredType;
                const StructProto* m_inferredProto;
            };

            class BlockState
            {
            public:
                int m_breakList;
                int m_hasUpvalue;
                int m_isBreakable;
                unsigned short m_numActiveLocals;
            };

            class FunctionGenerationState
            {
            public:
                class TypeInfo
                {
                public:
                    HksObjectType m_type;
                    const StructProto* m_proto;
                    void* m_extra;
                };

                int findLocalVar(InternString* name);
                ExpressionKind resolveVariable(InternString* name, ExpDescription& exp, int isLocal);

                char m_header[0x260];
                HksDynamicDestructVector<BlockState, 16, 2> m_localBlocks;
                char m_pad3a8[0xf70 - 0x3a8];
                HksDynamicVector<TypeInfo, 16, 2> m_localVarsTyping;
            };
        };

        // src: PC_PDB_2019 0x141a262f0
        CodeGenerator::ExpressionKind CodeGenerator::FunctionGenerationState::resolveVariable(InternString* name, ExpDescription& exp, int isLocal)
        {
            int i = findLocalVar(name);
            if (i >= 0)
            {
                const TypeInfo& type = m_localVarsTyping[i];
                new (&exp) ExpDescription(EXP_LOCAL, i, type.m_type, type.m_proto);
                if (!isLocal)
                {
                    HksDynamicVector<BlockState, 16, 2>::iterator it = m_localBlocks.getEndIterator();
                    BlockState* bl = it.get();
                    while (bl && bl->m_numActiveLocals > i)
                        bl = it.prev();
                    if (bl)
                        bl->m_hasUpvalue = 1;
                }
                return EXP_LOCAL;
            }
            return EXP_VOID;
        }
    }
}
}   // namespace f4m_141a262f0

// @f4 0x141a36190
// hkbInternal::hks::HeapVisualizer::pre   heapvisualizer.cpp:108
namespace f4m_141a361a0 {
namespace hkbInternal
{
struct HksFile;
struct lua_State;

namespace hks
{
class InternString;
class HashTable;
struct Metatable;
}

struct HksObject
{
    unsigned int t;
    union
    {
        void* ptr;
        hks::InternString* str;
        float number;
    } v;
};

namespace hks
{
enum
{
    TNIL = 0,
    TSTRING = 4
};

enum Metamethod
{
    TM_MODE = 0
};

struct ChunkHeader
{
    unsigned __int64 m_header0;
    unsigned __int64 m_header1;
};

struct GenericChunkHeader
{
    unsigned __int64 m_flags;
};

class InternString : public GenericChunkHeader
{
public:
    unsigned __int64 m_lengthbits;
    unsigned int m_hash;
    char m_data[30];
};

class HashTable : public ChunkHeader
{
public:
    HksObject getNext(HksObject* key);

    Metatable* m_meta;
};

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod event);

inline unsigned int typeOf(HksObject obj)
{
    return obj.t & 0xf;
}

inline InternString* stringOf(HksObject obj)
{
    return obj.v.str;
}

// hkbInternal::hks::heavy (0x141a36740): does the value refer to a collectable object. A file-static of the same unit
// in the original (it has no entry in the shared symbol map), so it is defined here; the caller relies on its register
// use (r8 stays live across the call), as the game's code does.
static bool hkbInternal_hks_heavy(const HksObject* o)
{
    unsigned int type = o->t & 0xf;
    return (type >= 4 && type <= 10) || type == 12;
}

class Visitor
{
public:
    virtual ~Visitor();

protected:
    virtual void pre(HashTable* obj);

    unsigned char m_unk08[0x18 - 8];
};

class HeapVisualizer : public Visitor
{
protected:
    virtual void pre(HashTable* obj);

private:
    void write(const char* format, ...);
    void print_object_start(void* obj, const char* type);
    void print_link(void* obj, const char* name);
    void print_field_link(int index, void* obj, bool weak);

    HksFile* m_file;
    lua_State* m_root;
};

// src: PC_PDB_2019 0x141a361a0
void HeapVisualizer::pre(HashTable* obj)
{
    print_object_start(obj, "HashTable");
    if (obj->m_meta)
        print_link(obj->m_meta, "(metatable)");

    // Q14: the locals live in an inner block, so the closing write() is a tail call as in the game
    {
        unsigned int mode = 0;
        HksObject key;
        HksObject value;
        key.t = TNIL;
        int index = 1;
        if (obj->m_meta)
        {
            HksObject modeObj = HKS_METATABLE_GET(m_root, obj->m_meta, TM_MODE);
            if (typeOf(modeObj) == TSTRING)
            {
                InternString* modeString = stringOf(modeObj);
                unsigned __int64 length = modeString->m_lengthbits & 0x3fffffffffffffffull;
                for (const char* p = modeString->m_data; length > 0; ++p, --length)
                {
                    if (*p == 'k')
                        mode |= 2;
                    else if (*p == 'v')
                        mode |= 1;
                }
            }
        }
        bool weakKeys = (mode >> 1) & 1;
        bool weakValues = mode & 1;
        while (((value = obj->getNext(&key)).t & 0xf) != TNIL)
        {
            if (hkbInternal_hks_heavy(&key) || hkbInternal_hks_heavy(&value))
            {
                if (hkbInternal_hks_heavy(&key))
                    print_field_link(index, key.v.ptr, weakKeys);
                if (hkbInternal_hks_heavy(&value))
                    print_field_link(index, value.v.ptr, weakValues);
                ++index;
            }
        }
    }
    write("\t</object>\n");
}
}
}
}   // namespace f4m_141a361a0

// @f4 0x141a36480
// hkbInternal::hks::HeapVisualizer::pre   heapvisualizer.cpp:188
namespace f4m_141a36490 {
extern const char DAT_142dfa590[];   // the closure's upvalue-count line format
extern const char DAT_142dfa4e8[];   // the object end line

namespace hkbInternal
{
struct HksFile;

struct HksObject
{
    unsigned int t;
    union
    {
        void* ptr;
        float number;
    } v;
};

struct lua_State
{
    unsigned char m_header[0x70];
    HksObject globals;
};

namespace hks
{
class HashTable;

struct ChunkHeader
{
    unsigned __int64 m_header0;
    unsigned __int64 m_header1;
};

struct Method : ChunkHeader
{
    unsigned short m_numUpvals;
};

struct UpValue : ChunkHeader
{
    unsigned char m_unk10[0x20 - 0x10];
    HksObject* m_v;
};

struct HksClosure : ChunkHeader
{
    struct MethodCache
    {
        unsigned char m_data[0x17];
    };

    Method* m_method;
    HashTable* m_env;
    unsigned char m_mayHaveUpvalues;
    MethodCache m_cache;
    UpValue* m_upvalues[1];
};

// hkbInternal::hks::heavy (0x141a36740): does the value refer to a collectable object
static bool hkbInternal_hks_heavy(const HksObject* o)
{
    unsigned int type = o->t & 0xf;
    return (type >= 4 && type <= 10) || type == 12;
}

class Visitor
{
public:
    virtual ~Visitor();

protected:
    virtual void pre(HksClosure* obj);

    unsigned char m_unk08[0x18 - 8];
};

class HeapVisualizer : public Visitor
{
protected:
    virtual void pre(HksClosure* obj);

private:
    void write(const char* format, ...);
    void print_object_start(void* obj, const char* type);
    void print_link(void* obj, const char* name);

    HksFile* m_file;
    lua_State* m_root;
};

// src: PC_PDB_2019 0x141a36490
void HeapVisualizer::pre(HksClosure* obj)
{
    print_object_start(obj, "HksClosure");
    write(DAT_142dfa590, obj->m_method->m_numUpvals);
    print_link(obj->m_method, "method");
    for (int i = 0; i < obj->m_method->m_numUpvals; ++i)
    {
        HksObject* v = obj->m_upvalues[i]->m_v;
        if (hkbInternal_hks_heavy(v))
            print_link(v->v.ptr, "upvalue");
    }
    if (obj->m_env != m_root->globals.v.ptr)
        print_link(obj->m_env, "environment");
    write(DAT_142dfa4e8);
}
}
}
}   // namespace f4m_141a36490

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

// @f4 0x141a3f1c0
// hkbInternal::hks::parse_pattern   lib-string-regex.cpp:510
namespace f4m_141a3f1d0 {
namespace hkbInternal {
struct lua_State;
void *lua_newuserdata(lua_State *, size_t);

namespace hks {
enum RegexOpcode {
  Any = 256,
  CharClass = 277,
  Balanced,
  End,
  Start,
  Greedy,
  GreedyPlus,
  Minimal,
  Optional,
  BackReference,
  OpenCapture,
  CloseCapture
};
struct Bitmap256 {
  unsigned words[8];
};
struct State {
  int op, value;
  union {
    const Bitmap256 *bitmap;
    int *delimiters;
  };
  State *out0, *out1;
  int num_captures;
};
struct rg_state : State {};
struct PendingLinks {
  State **first, **second;
};

extern const char DAT_142df46b8[20];
extern const short DAT_142df4a20[20];
extern const Bitmap256 alls;
extern const Bitmap256 *const predefined_sets[20];
State *create_repeat(lua_State *, State **, State *, State *, int, State *);

// @f4-second-body 0x141a3fad0
static State *hkbInternal_hks_rg_new_state(lua_State *s, State **cursor, int op, int value,
                            State *limit) {
  State *state = (*cursor)++;
  state->op = op;
  state->bitmap = 0;
  state->out0 = 0;
  state->out1 = 0;
  state->value = value;
  return state;
}
// @f4-second-body 0x141a3fb90
static int hkbInternal_hks_check_capture(State *state, int capture) {
  int opened = 0, closed = 0;
  for (; state; state = state->out0) {
    if (state->op == OpenCapture && state->value == capture)
      opened = 1;
    if (state->op == CloseCapture && state->value == capture) {
      closed = 1;
      break;
    }
  }
  return opened & closed;
}
// @f4-second-body 0x141a3fb00
static int hkbInternal_hks_parse_predefined_character_set(char code) {
  for (int i = 0; i < 20; ++i)
    if (code == DAT_142df46b8[i])
      return DAT_142df4a20[i];
  return code;
}
// @f4-second-body 0x141a3fbe0
static void hkbInternal_hks_patchout_handling(PendingLinks *links, State *state, State **first,
                          State **second) {
  if (links->first)
    *links->first = state;
  if (links->second)
    *links->second = state;
  links->first = first;
  links->second = second;
}
// @f4-second-body 0x141a3f9a0
static void hkbInternal_hks_bitmap_clear(Bitmap256 *bitmap) {
  memset(bitmap, 0, sizeof(*bitmap));
}
// @f4-second-body 0x141a3fa00
static void hkbInternal_hks_bitmap_set(Bitmap256 *bitmap, int code) {
  int word = int(size_t(code) / 32);
  bitmap->words[word] |= 1u << (code & 31);
}
void hkbInternal_hks_bitmap_set_range(Bitmap256 *bitmap, int first, int last);
// @f4-second-body 0x141a3f9c0
static void hkbInternal_hks_bitmap_union(Bitmap256 *dst, const Bitmap256 *src) {
  for (int i = 0; i < 8; ++i)
    dst->words[i] |= src->words[i];
}
void hkbInternal_hks_bitmap_negate(Bitmap256 *dst, const Bitmap256 *src);
static inline char current(const char *p, const char *end) {
  if (p <= end)
    return *p;
  return 0;
}
static inline bool followedBy(const char *p, const char *end, char ch) {
  if (p >= end)
    return false;
  return p[1] == ch;
}

// src: PC_PDB_2019 0x141a3f1d0
rg_state *parse_pattern(lua_State *s, const char *p, size_t len, int plain,
                        char *buffer) {
  State *captures[10];
  PendingLinks links;
  links.second = 0;
  int count = 0, open = 0;
  const char *end = p + len;
  size_t bytes = len * sizeof(State) + 168;
  char *storage = buffer;
  if (!storage || bytes > 2088)
    storage = static_cast<char *>(lua_newuserdata(s, bytes));
  State *limit = reinterpret_cast<State *>(storage + bytes);
  buffer = storage;
  State **cursor = reinterpret_cast<State **>(&buffer);
  rg_state *start =
      static_cast<rg_state *>(hkbInternal_hks_rg_new_state(s, cursor, Start, 0, limit));
  if (!plain && current(p, end) == '^') {
    start->value = 1;
    ++p;
  }
  State *last = start;
  links.first = &start->out0;
  size_t depth = 0;
  int repeatable = 0;
  while (p < end) {
    unsigned char ch = plain ? 'x' : current(p, end);
    switch (ch) {
    case '%': {
      if (++p >= end)
        return 0;
      if (isdigit(*p)) {
        int capture = *p - '0';
        if (!hkbInternal_hks_check_capture(start, capture))
          return 0;
        last = hkbInternal_hks_rg_new_state(s, cursor, BackReference, capture, limit);
      } else {
        int code = hkbInternal_hks_parse_predefined_character_set(*p);
        if (code > Any) {
          last = hkbInternal_hks_rg_new_state(s, cursor, CharClass, 0, limit);
          last->bitmap = predefined_sets[code - 257];
        } else if (code == 'b') {
          if (++p == end)
            return 0;
          last = hkbInternal_hks_rg_new_state(s, cursor, Balanced, 0, limit);
          int *pair = reinterpret_cast<int *>(buffer);
          buffer += sizeof(int) * 2;
          last->delimiters = pair;
          last->delimiters[0] = current(p, end);
          ++p;
          last->delimiters[1] = current(p, end);
        } else {
          // An escaped ordinary character uses the literal transition.
          goto literal;
        }
      }
      hkbInternal_hks_patchout_handling(&links, last, &last->out0, 0);
      ++p;
      repeatable = 1;
      break;
    }
    case '(':
      last = hkbInternal_hks_rg_new_state(s, cursor, OpenCapture, ++count, limit);
      hkbInternal_hks_patchout_handling(&links, last, &last->out0, 0);
      if (followedBy(p, end, ')')) {
        p += 2;
      } else {
        ++open;
        captures[depth++] = last;
        ++p;
      }
      repeatable = 0;
      break;
    case ')':
      if (!depth)
        return 0;
      --open;
      last = hkbInternal_hks_rg_new_state(s, cursor, CloseCapture, captures[--depth]->value,
                           limit);
      hkbInternal_hks_patchout_handling(&links, last, &last->out0, 0);
      ++p;
      repeatable = 0;
      break;
    case '.':
      last = hkbInternal_hks_rg_new_state(s, cursor, Any, 0, limit);
      hkbInternal_hks_patchout_handling(&links, last, &last->out0, 0);
      ++p;
      repeatable = 1;
      break;
    case '[': {
      int first = -1;
      int range = 0;
      last = hkbInternal_hks_rg_new_state(s, cursor, CharClass, 0, limit);
      hkbInternal_hks_patchout_handling(&links, last, &last->out0, 0);
      Bitmap256 *set = reinterpret_cast<Bitmap256 *>(buffer);
      buffer += sizeof(Bitmap256);
      last->bitmap = set;
      hkbInternal_hks_bitmap_clear(set);
      ++p;
      if (current(p, end) == '^') {
        last->value = 1;
        ++p;
      }
      do {
        switch (current(p, end)) {
        case '-':
          if (first != -1) {
            range = 1;
            break;
          }
          // A leading hyphen is a literal in the class.
          goto member;
        case '%': {
          if (++p >= end)
            return 0;
          int code = hkbInternal_hks_parse_predefined_character_set(*p++);
          if (code < Any) {
            if (range == 1) {
              hkbInternal_hks_bitmap_set_range(set, first, code);
              range = 0;
              first = -1;
            } else if (current(p, end) == '-') {
              first = code;
            } else {
              hkbInternal_hks_bitmap_set(set, code);
            }
          } else {
            if (range == 1)
              return 0;
            if (code == Any)
              hkbInternal_hks_bitmap_union(set, &alls);
            else
              hkbInternal_hks_bitmap_union(set, predefined_sets[code - 257]);
          }
          continue;
        }
        default:
        member:
          if (range == 1) {
            hkbInternal_hks_bitmap_set_range(set, first, current(p, end));
            range = 0;
            first = -1;
          } else if (followedBy(p, end, '-')) {
            first = *p;
          } else {
            hkbInternal_hks_bitmap_set(set, current(p, end));
          }
          break;
        }
        ++p;
      } while (p < end && *p != ']');
      if (range == 1) {
        hkbInternal_hks_bitmap_set(set, first);
        hkbInternal_hks_bitmap_set(set, '-');
      }
      if (p >= end)
        return 0;
      if (last->value)
        hkbInternal_hks_bitmap_negate(set, set);
      ++p;
      repeatable = 1;
      break;
    }
    case '*':
    case '-': {
      // A quantifier without an atom matches itself.
      if (!repeatable)
        goto literal;
      State *repeat = create_repeat(s, cursor, start, last,
                                    ch == '*' ? Greedy : Minimal, limit);
      links.first = &repeat->out0;
      links.second = 0;
      repeat->out1 = last;
      last->out0 = repeat;
      last = repeat;
      int count = 0, open = 0;
      ++p;
      repeatable = 0;
      break;
    }
    case '+': {
      // A plus without an atom matches itself.
      if (!repeatable)
        goto literal;
      State *repeat = hkbInternal_hks_rg_new_state(s, cursor, GreedyPlus, 0, limit);
      repeat->out1 = last;
      hkbInternal_hks_patchout_handling(&links, repeat, &repeat->out0, 0);
      last = repeat;
      ++p;
      repeatable = 0;
      break;
    }
    case '?': {
      // A question mark without an atom matches itself.
      if (!repeatable)
        goto literal;
      State *repeat = create_repeat(s, cursor, start, last, Optional, limit);
      links.first = &last->out0;
      links.second = &repeat->out1;
      repeat->out0 = last;
      last = repeat;
      ++p;
      repeatable = 0;
      break;
    }
    case '$':
      if (p + 1 == end) {
        start->value |= 2;
        ++p;
        repeatable = 0;
        break;
      }
      // Only a trailing dollar sign anchors the pattern.
    default:
    literal:
      last = hkbInternal_hks_rg_new_state(s, cursor, static_cast<unsigned char>(*p), 0, limit);
      hkbInternal_hks_patchout_handling(&links, last, &last->out0, 0);
      ++p;
      repeatable = 1;
      break;
    }
  }
  if (open)
    return 0;
  hkbInternal_hks_patchout_handling(&links, hkbInternal_hks_rg_new_state(s, cursor, End, 0, limit), 0, 0);
  start->num_captures = count;
  return start;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a3f1d0

// @f4 0x141a3fc00
// hkbInternal::hks::create_repeat   lib-string-regex.cpp:428
namespace f4m_141a3fc10 {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
// A node of a compiled string pattern (40 bytes).
struct State
{
    int type;
    int arg;
    void* data;
    State* next;
    State* alt;
    void* extra;
};

// hkbInternal::hks::findPrevious (0x141a3fb40): the state whose next is current
static State* hkbInternal_hks_findPrevious(State* start, State* current)
{
    State* p = start;
    while (p->next != current)
        p = p->next;
    return p;
}

// hkbInternal::hks::findRPrevious (0x141a3fb70): the state whose alternative is current, if any
static State* hkbInternal_hks_findRPrevious(State* start, State* current)
{
    State* p = start;
    while (p && p->alt != current)
        p = p->next;
    return p;
}

// hkbInternal::hks::rg_new_state (0x141a3fad0)
static State* hkbInternal_hks_rg_new_state(lua_State* s, State** fsp, int type, int arg, State* end_fsp)
{
    State* state = *fsp;
    *fsp = state + 1;
    state->type = type;
    state->data = 0;
    state->next = 0;
    state->alt = 0;
    state->arg = arg;
    return state;
}

// src: PC_PDB_2019 0x141a3fc10
State* create_repeat(lua_State* s, State** fsp, State* start, State* current, int type, State* end_fsp)
{
    State* previous = hkbInternal_hks_findPrevious(start, current);
    State* rprevious = hkbInternal_hks_findRPrevious(start, current);
    State* repeat = hkbInternal_hks_rg_new_state(s, fsp, type, 0, end_fsp);
    previous->next = repeat;
    if (rprevious)
        rprevious->alt = repeat;
    return repeat;
}
}
}
}   // namespace f4m_141a3fc10

// @f4 0x141a3fc70
// hkbInternal::hks::match   lib-string-regex.cpp:869
namespace f4m_141a3fc80 {
namespace hkbInternal {
namespace hks {
enum state_type {
  Any = 256,
  CharClass = 277,
  Balanced,
  End,
  Greedy = 281,
  GreedyPlus,
  Minimal,
  Optional,
  BackReference,
  OpenCapture,
  CloseCapture
};
struct rg_state {
  state_type op;
  int value;
  unsigned *r;
  rg_state *out0, *out1;
};
struct RegexCapture {
  int startp, endp;
};
struct match_stack {
  size_t index;
  rg_state *repeat;
};
// @f4-second-body 0x141a3fab0
static int hkbInternal_hks_bitmap_test(const unsigned *m, int c) {
  int word = static_cast<int>(size_t(c) / 32);
  return (m[word] >> (c & 31)) & 1;
}

// src: PC_PDB_2019 0x141a3fc80
int match(rg_state *start, const char *p, size_t index, size_t len,
          RegexCapture *c) {
  match_stack ms[100];
  int depth = 0;
  int retryMinimal = 0;
  size_t anchored = unsigned(start->value) & 2u;
  rg_state *item = start->out0;
  state_type op = item->op;
  for (;;) {
    int failed = 0;
    switch (op) {
    case End:
      if (anchored && op == End && index != len)
        break;
      for (int i = depth; i != 0;)
        ms[--i].repeat->value = 0;
      return int(index);
    case Balanced: {
      int nesting = 1;
      char open = static_cast<char>(item->r[0]),
          close = static_cast<char>(item->r[1]);
      if (static_cast<unsigned char>(p[index]) != open)
        break;
      while (++index < len) {
        if (p[index] == close) {
          if (nesting == 1) {
            nesting = 0;
            break;
          }
          --nesting;
        } else if (p[index] == open)
          ++nesting;
      }
      failed = nesting;
      goto consume; // Advance past the closing delimiter only on success.
    }
    case Greedy:
    case GreedyPlus:
      if (item->value)
        ++item->value;
      else {
        item->value = 1;
        ms[depth].repeat = item;
        ms[depth++].index = index;
      }
      item = item->out1;
      op = item->op;
      continue;
    case Minimal:
      if (item->value) {
        ms[depth - 1].index = index;
        retryMinimal = false;
        item = item->out0;
        op = item->op;
        continue;
      }
      item->value = 1;
      // Fall through to save the alternative on the first visit.
    case Optional:
      ms[depth].repeat = item;
      ms[depth++].index = index;
      item = item->out0;
      op = item->op;
      continue;
    case BackReference: {
      RegexCapture &capture = c[ptrdiff_t(item->value) - 1];
      size_t length = capture.endp - capture.startp;
      if (index + length > len || memcmp(p + capture.startp, p + index, length))
        break;
      index += length;
      item = item->out0;
      op = item->op;
      continue;
    }
    case OpenCapture: {
      RegexCapture &capture = c[ptrdiff_t(item->value) - 1];
      capture.startp = int(index);
      capture.endp = -1;
      item = item->out0;
      op = item->op;
      continue;
    }
    case CloseCapture:
      c[item->value - 1].endp = int(index);
      item = item->out0;
      op = item->op;
      continue;
    case CharClass:
      failed = !hkbInternal_hks_bitmap_test(item->r, static_cast<unsigned char>(p[index]));
      goto consume; // A class match shares the literal advance.
    case Any:
      goto consume; // A wildcard only needs the end check.
    default:
      failed = static_cast<unsigned char>(p[index]) != op;
    consume:
      if (!failed && index != len) {
        ++index;
        item = item->out0;
        op = item->op;
        continue;
      }
    }
    for (;;) {
      if (depth == 0)
        return -1;
      match_stack &state = ms[depth - 1];
      rg_state *saved = state.repeat;
      if (saved->op == Greedy || saved->op == GreedyPlus) {
        index = state.index + saved->value - 1;
        rg_state *next = saved->out0;
        op = next->op;
        if (saved->value == 1) {
          saved->value = 0;
          --depth;
        } else
          --saved->value;
        item = next;
        break;
      }
      if (saved->op == Minimal) {
        if (retryMinimal) {
          retryMinimal = false;
          saved->value = 0;
          --depth;
          continue;
        }
        item = saved->out1;
        op = item->op;
        index = state.index;
        retryMinimal = true;
      } else {
        item = saved->out1;
        op = item->op;
        index = state.index;
        --depth;
      }
      break;
    }
  }
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a3fc80

// @f4 0x141a45280
// hkbInternal::hks::BytecodeWriter::dumpVector<hkbInternal::hksInstruction>   bytecodewriter.cpp:192
namespace f4m_141a45290 {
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
// hkbInternal::hks::endianSwap (0x141a1e050)
static void hkbInternal_hks_endianSwap(void* data, unsigned __int64 size)
{
    unsigned char* p = static_cast<unsigned char*>(data);
    unsigned char c;
    switch (size)
    {
    case 8:
        c = p[0]; p[0] = p[7]; p[7] = c;
        c = p[1]; p[1] = p[6]; p[6] = c;
        c = p[2]; p[2] = p[5]; p[5] = c;
        c = p[3]; p[3] = p[4]; p[4] = c;
        break;
    case 4:
        c = p[0]; p[0] = p[3]; p[3] = c;
        c = p[1]; p[1] = p[2]; p[2] = c;
        break;
    case 2:
        c = p[0]; p[0] = p[1]; p[1] = c;
        break;
    }
}


class BytecodeWriter
{
protected:
    void dumpSize(unsigned __int64 size);
    void dumpBlock(const void* block, unsigned __int64 size);
    void writeAlignmentBytes();

    template <class T>
    void dumpScalar(T value)
    {
        dumpBlock(&value, sizeof(T));
    }

    template <class T>
    void dumpVector(const T* vector, unsigned __int64 numElements, int align);

    lua_State* m_state;
    void* m_writer;
    void* m_writerData;
    const int m_stripLevel;
    int m_swapEndian;
    int m_status;
    HashTable* m_prototypesTable;
    int m_seenPrototypes;
    BytecodeWriter* m_gcPrev;
    unsigned __int64 m_offset;
};

// src: PC_PDB_2019 0x141a45290
template <>
void BytecodeWriter::dumpVector<hksInstruction>(const hksInstruction* vector, unsigned __int64 numElements, int align)
{
    dumpSize(numElements);
    if (align)
        writeAlignmentBytes();
    if (m_swapEndian)
    {
        for (; numElements; --numElements, ++vector)
        {
            hksInstruction toWrite = *vector;
            hkbInternal_hks_endianSwap(&toWrite, sizeof(toWrite));
            dumpScalar(toWrite);
        }
    }
    else
    {
        dumpBlock(vector, numElements * sizeof(hksInstruction));
    }
}
}
}
}   // namespace f4m_141a45290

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
