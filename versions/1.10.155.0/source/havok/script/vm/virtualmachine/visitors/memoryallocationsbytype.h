#pragma once
#include "havok/script/vm/virtualmachine/kernel/method.h"
#include "havok/script/vm/virtualmachine/memory/garbagecollector.h"
#include "havok/script/vm/virtualmachine/visitors/heapvisitor.h"

namespace hkbInternal { struct HksObject; struct hksInstruction; struct lua_State; }
namespace hkbInternal { namespace LuaPlus { class LuaObject; }}
namespace hkbInternal { namespace hks { class CallStack; class ChunkHeader; class InternString; class StringTable; class StructInst; class UpValue; struct ApiStack; struct HashTable; struct HksClosure; struct HksGlobal; struct UserData; struct cclosure; }}

namespace hkbInternal {

namespace hks {

class MemoryAllocationsByType : public hkbInternal::hks::Visitor {
public:
    enum ChunkAllocationType {
        LUA_STATE,
        LUA_STATE_CALLSTACK,
        LUA_STATE_APISTACK,
        STRING_TABLE,
        STRINGS,
        GARBAGECOLLECTOR_GREY_STACK,
        GARBAGECOLLECTOR_RESUME_STACK,
        GARBAGECOLLECTOR_WEAK_STACK,
        USERDATA,
        HASHTABLE,
        HASHTABLE_HASH_DATA,
        HASHTABLE_ARRAY_DATA,
        STRUCT_INSTANCE,
        C_FUNCTION,
        HKS_CLOSURE,
        UPVALUES,
        LUA_METHOD,
        LUA_METHOD_DEBUG_LINES,
        LUA_METHOD_DEBUG_UPVALUES,
        LUA_METHOD_DEBUG_LOCALS,
        LUA_METHOD_INSTRUCTIONS,
        LUA_METHOD_CONSTANTS,
        LUA_METHOD_CHILDREN,
        TOTAL_CHUNK_ALLOCATION_TYPES,
    };
    MemoryAllocationsByType(hkbInternal::lua_State *, const char *);
protected:
    virtual void pre(hkbInternal::hks::Method::Array<hkbInternal::hks::Method *> &);
    virtual void pre(hkbInternal::hks::Method::Array<hkbInternal::hks::Method::LocalInfo> &);
    virtual void pre(hkbInternal::hks::Method::Array<hkbInternal::hks::InternString *> &);
    virtual void pre(hkbInternal::hks::Method::Array<unsigned int> &);
    virtual void pre(hkbInternal::hks::Method::Array<hkbInternal::HksObject> &);
    virtual void pre(hkbInternal::hks::Method::Array<const hkbInternal::hksInstruction> &);
    virtual void pre(hkbInternal::hks::GarbageCollector::ResumeStack &);
    virtual void pre(hkbInternal::hks::CallStack &);
    virtual void pre(hkbInternal::hks::StringTable &);
    virtual void pre(hkbInternal::hks::ApiStack &);
    virtual void pre(hkbInternal::LuaPlus::LuaObject *);
    virtual void pre(hkbInternal::hks::HksGlobal *);
    virtual void pre(hkbInternal::hks::GarbageCollector &);
    virtual void pre(hkbInternal::hks::GarbageCollector::GreyStack &);
    virtual void pre(hkbInternal::hks::GarbageCollector::WeakStack &);
    virtual void pre(hkbInternal::hks::Method *);
    virtual void pre(hkbInternal::hks::HksClosure *);
    virtual void pre(hkbInternal::hks::cclosure *);
    virtual void pre(hkbInternal::hks::UserData *);
    virtual void pre(hkbInternal::hks::StructInst *);
    virtual void pre(hkbInternal::hks::HashTable *);
    virtual void pre(hkbInternal::hks::InternString *);
    virtual void pre(hkbInternal::hks::UpValue *);
    virtual void pre(hkbInternal::lua_State *);
private:
    void print(hkbInternal::lua_State *, const char *);
    void add(const int, const hkbInternal::hks::ChunkHeader *);
    void add_size(const int, unsigned __int64);
public:
    unsigned __int64 m_bytes[23];  // 0x18
    unsigned __int64 m_count[23];  // 0xd0
};

}  // namespace hks

}  // namespace hkbInternal
