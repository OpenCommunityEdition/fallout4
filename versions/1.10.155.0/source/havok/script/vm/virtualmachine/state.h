#pragma once
#include <setjmp.h>
#include "havok/havokenums.h"
#include "havok/script/vm/virtualmachine/hksextendedapi.h"
#include "havok/script/vm/virtualmachine/kernel/callstack.h"
#include "havok/script/vm/virtualmachine/memory/garbagecollector.h"
#include "havok/script/vm/virtualmachine/memory/memorychunk.h"
#include "havok/script/vm/virtualmachine/memory/memorymanager.h"
#include "havok/script/vm/virtualmachine/string/internstring.h"
#include "havok/script/vm/virtualmachine/string/staticstring.h"
#include "havok/script/vm/virtualmachine/vm-types.h"

namespace hkbInternal { struct HksObject; struct hksInstruction; struct lua_Debug; struct lua_State; }
namespace hkbInternal { namespace LuaPlus { class LuaObject; }}
namespace hkbInternal { namespace hks { class DebugInstance; class InternString; class StructProto; class UpValue; struct CallSite; struct HashTable; struct HksGlobal; }}

namespace hkbInternal {

namespace hks {

struct CallSite {
    _SETJMP_FLOAT128 m_jumpBuffer[16];  // 0x0
    hkbInternal::hks::CallSite * m_prev;  // 0x100
};

struct ApiStack {
    unsigned int size() const;
    unsigned int allocatedSize() const;
    hkbInternal::HksObject * top;  // 0x0
    hkbInternal::HksObject * base;  // 0x8
    hkbInternal::HksObject * alloc_top;  // 0x10
    hkbInternal::HksObject * bottom;  // 0x18
};

struct DebugHook {
    void (*m_callback)(hkbInternal::lua_State *, hkbInternal::lua_Debug *);  // 0x0
    int m_mask;  // 0x8
    int m_count;  // 0xc
    int m_counter;  // 0x10
    bool m_inuse;  // 0x14
    const hkbInternal::hksInstruction * m_prevPC;  // 0x18
};

struct RuntimeProfileData {
    struct Stats {
        unsigned __int64 hksTime;  // 0x0
        unsigned __int64 callbackTime;  // 0x8
        unsigned __int64 gcTime;  // 0x10
        unsigned __int64 cFinalizerTime;  // 0x18
        unsigned __int64 compilerTime;  // 0x20
        unsigned int hkssTimeSamples;  // 0x28
        unsigned int callbackTimeSamples;  // 0x2c
        unsigned int gcTimeSamples;  // 0x30
        unsigned int compilerTimeSamples;  // 0x34
        unsigned int num_newuserdata;  // 0x38
        unsigned int num_tablerehash;  // 0x3c
        unsigned int num_pushstring;  // 0x40
        unsigned int num_pushcfunction;  // 0x44
        unsigned int num_newtables;  // 0x48
    };
    __int64 stackDepth;  // 0x0
    __int64 callbackDepth;  // 0x8
    unsigned __int64 lastTimer;  // 0x10
    hkbInternal::hks::RuntimeProfileData::Stats frameStats;  // 0x18
    unsigned __int64 gcStartTime;  // 0x68
    unsigned __int64 finalizerStartTime;  // 0x70
    unsigned __int64 compilerStartTime;  // 0x78
    unsigned __int64 compilerStartGCTime;  // 0x80
    unsigned __int64 compilerStartGCFinalizerTime;  // 0x88
    unsigned __int64 compilerCallbackStartTime;  // 0x90
    __int64 compilerDepth;  // 0x98
    void * outFile;  // 0xa0
    hkbInternal::lua_State * rootState;  // 0xa8
};

struct ProtoList {
    hkbInternal::hks::StructProto ** m_protoList;  // 0x0
    unsigned short m_protoSize;  // 0x8
    unsigned short m_protoAllocSize;  // 0xa
};

struct HksGlobal {
    hkbInternal::hks::MemoryManager m_memory;  // 0x0
    hkbInternal::hks::GarbageCollector m_collector;  // 0x58
    hkbInternal::hks::StringTable m_stringTable;  // 0x1a8
    hkbInternal::HksBytecodeSharingMode m_bytecodeSharingMode;  // 0x1c0
    unsigned int m_tableVersionInitializer;  // 0x1c4
    hkbInternal::HksObject m_registry;  // 0x1c8
    hkbInternal::hks::ProtoList m_protoList;  // 0x1d8
    hkbInternal::hks::HashTable * m_structProtoByName;  // 0x1e8
    hkbInternal::hks::ChunkList m_userDataList;  // 0x1f0
    hkbInternal::lua_State * m_root;  // 0x200
    hkbInternal::hks::StaticStringCache m_staticStringCache;  // 0x208
    hkbInternal::hks::DebugInstance * m_debugger;  // 0x498
    void * m_profiler;  // 0x4a0
    hkbInternal::hks::RuntimeProfileData m_runProfilerData;  // 0x4a8
    hkbInternal::HksCompilerSettings m_compilerSettings;  // 0x558
    int (*m_panicFunction)(hkbInternal::lua_State *);  // 0x580
    hkbInternal::LuaPlus::LuaObject * m_luaplusObjectList;  // 0x588
    int m_heapAssertionFrequency;  // 0x590
    int m_heapAssertionCount;  // 0x594
    void (*m_logFunction)(hkbInternal::lua_State *, const char *, ...);  // 0x598
    hkbInternal::HksBytecodeEndianness m_bytecodeDumpEndianness;  // 0x5a0
};

}  // namespace hks

struct lua_State : public hkbInternal::hks::ChunkHeader {
    enum Status {
        NEW = 1,
        RUNNING,
        YIELDED,
        DEAD_ERROR,
    };
    hkbInternal::hks::HksGlobal * m_global;  // 0x10
    hkbInternal::hks::CallStack m_callStack;  // 0x18
    hkbInternal::hks::ApiStack m_apistack;  // 0x48
    hkbInternal::hks::UpValue * pending;  // 0x68
    hkbInternal::HksObject globals;  // 0x70
    hkbInternal::HksObject m_cEnv;  // 0x80
    hkbInternal::hks::CallSite * m_callsites;  // 0x90
    int m_numberOfCCalls;  // 0x98
    void * m_context;  // 0xa0
    hkbInternal::hks::InternString * m_name;  // 0xa8
    hkbInternal::lua_State * m_next;  // 0xb0
    hkbInternal::lua_State * m_nextStateStack;  // 0xb8
    hkbInternal::lua_State::Status m_status;  // 0xc0
    hkbInternal::HksError m_error;  // 0xc4
    hkbInternal::hks::DebugHook m_debugHook;  // 0xc8
};

}  // namespace hkbInternal
