#pragma once
#include "havok/script/vm/virtualmachine/hksstruct.h"
#include "havok/script/vm/virtualmachine/kernel/closure.h"
#include "havok/script/vm/virtualmachine/kernel/method.h"
#include "havok/script/vm/virtualmachine/kstable/table.h"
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

    MemoryAllocationsByType(hkbInternal::lua_State * state, const char * name) : Visitor(state) {
        for (int i = 0; i < TOTAL_CHUNK_ALLOCATION_TYPES; ++i) {
            m_bytes[i] = 0;
            m_count[i] = 0;
        }
        visit(state);
        print(state, name);
    }

protected:

    virtual void pre(hkbInternal::hks::Method::Array<hkbInternal::hks::Method *> & children) {
        add_size(LUA_METHOD_CHILDREN, children.size * sizeof(hkbInternal::hks::Method *));
    }


    virtual void pre(hkbInternal::hks::Method::Array<hkbInternal::hks::Method::LocalInfo> & locals) {
        add_size(LUA_METHOD_DEBUG_LOCALS, locals.size * sizeof(hkbInternal::hks::Method::LocalInfo));
    }


    virtual void pre(hkbInternal::hks::Method::Array<hkbInternal::hks::InternString *> & upvalues) {
        add_size(LUA_METHOD_DEBUG_UPVALUES, upvalues.size * sizeof(hkbInternal::hks::InternString *));
    }


    virtual void pre(hkbInternal::hks::Method::Array<unsigned int> & lines) {
        add_size(LUA_METHOD_DEBUG_LINES, lines.size * sizeof(unsigned int));
    }


    virtual void pre(hkbInternal::hks::Method::Array<hkbInternal::HksObject> & constants) {
        add_size(LUA_METHOD_CONSTANTS, constants.size * sizeof(hkbInternal::HksObject));
    }


    virtual void pre(hkbInternal::hks::Method::Array<const hkbInternal::hksInstruction> & instructions) {
        add_size(LUA_METHOD_INSTRUCTIONS, instructions.size * sizeof(hkbInternal::hksInstruction));
    }


    virtual void pre(hkbInternal::hks::GarbageCollector::ResumeStack & stack) {
        add_size(GARBAGECOLLECTOR_RESUME_STACK, stack.m_numAllocated * sizeof(hkbInternal::hks::ResumeData_Entry));
    }

    virtual void pre(hkbInternal::hks::CallStack & stack) { add_size(LUA_STATE_CALLSTACK, stack.getAllocatedSize()); }

    virtual void pre(hkbInternal::hks::StringTable & table) {
        add_size(STRING_TABLE, table.getSize() * sizeof(hkbInternal::hks::InternString *));
    }

    virtual void pre(hkbInternal::hks::ApiStack & stack) { add_size(LUA_STATE_APISTACK, stack.allocatedSize()); }
    virtual void pre(hkbInternal::LuaPlus::LuaObject *) {}
    virtual void pre(hkbInternal::hks::HksGlobal *) {}

    virtual void pre(hkbInternal::hks::GarbageCollector & collector) {
        add_size(GARBAGECOLLECTOR_GREY_STACK, collector.m_remarkStack.m_numAllocated * sizeof(hkbInternal::hks::HashTable *));
    }


    virtual void pre(hkbInternal::hks::GarbageCollector::GreyStack & stack) {
        add_size(GARBAGECOLLECTOR_GREY_STACK, stack.m_numAllocated * sizeof(hkbInternal::HksObject));
    }


    virtual void pre(hkbInternal::hks::GarbageCollector::WeakStack & stack) {
        add_size(GARBAGECOLLECTOR_WEAK_STACK, stack.m_numAllocated * sizeof(hkbInternal::hks::WeakStack_Entry));
    }

    virtual void pre(hkbInternal::hks::Method * method) { add(LUA_METHOD, method); }
    virtual void pre(hkbInternal::hks::HksClosure * closure) { add(HKS_CLOSURE, closure); }
    virtual void pre(hkbInternal::hks::cclosure * closure) { add(C_FUNCTION, closure); }
    virtual void pre(hkbInternal::hks::UserData * data) { add_size(USERDATA, data->getSize()); }

    virtual void pre(hkbInternal::hks::StructInst * instance) {
        add(STRUCT_INSTANCE, instance);
        add_size(STRUCT_INSTANCE, instance->getProto()->getInstanceAllocSize());
    }


    virtual void pre(hkbInternal::hks::HashTable * table) {
        add(HASHTABLE, table);
        add_size(HASHTABLE_ARRAY_DATA, table->getArraySize() * sizeof(hkbInternal::HksObject));
        add_size(HASHTABLE_HASH_DATA, hkbInternal::hks::HashTable::getHashPartBytes(table->getHashSize()));
    }


    virtual void pre(hkbInternal::hks::InternString * string) {
        if (!string->isStatic())
            add_size(STRINGS, string->getAllocatedSize());
    }

    virtual void pre(hkbInternal::hks::UpValue * value) { add(UPVALUES, value); }
    virtual void pre(hkbInternal::lua_State * state) { add(LUA_STATE, state); }
private:
    void print(hkbInternal::lua_State *, const char *);

    void add(const int type, const hkbInternal::hks::ChunkHeader * chunk) {
        if (chunk)
            add_size(type, chunk->getSize());
    }

    void add_size(const int type, unsigned __int64 size) {
        if (size) {
            m_bytes[type] += size;
            ++m_count[type];
        }
    }

public:
    unsigned __int64 m_bytes[23];  // 0x18
    unsigned __int64 m_count[23];  // 0xd0
};

}  // namespace hks

}  // namespace hkbInternal
