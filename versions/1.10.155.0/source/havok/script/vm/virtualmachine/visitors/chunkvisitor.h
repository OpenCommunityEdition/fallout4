#pragma once
#include "havok/script/vm/virtualmachine/kstable/table.h"
#include "havok/script/vm/virtualmachine/visitors/heapvisitor.h"

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace LuaPlus { class LuaObject; }}
namespace hkbInternal { namespace hks { class GenericChunkHeader; class InternString; class UpValue; struct HashTable; struct HksClosure; struct HksGlobal; struct Method; struct UserData; struct cclosure; }}

namespace hkbInternal {

namespace hks {

class ChunkVisitor : public hkbInternal::hks::Visitor {
public:
    virtual void visit_chunk(hkbInternal::hks::GenericChunkHeader *) {}
    ChunkVisitor(hkbInternal::lua_State * state) : Visitor(state) {}
protected:
    virtual void pre(hkbInternal::LuaPlus::LuaObject *) {}
    virtual void pre(hkbInternal::hks::HksGlobal *) {}
    virtual void pre(hkbInternal::hks::Method * method) { visit_chunk(method); }
    virtual void pre(hkbInternal::hks::HksClosure * closure) { visit_chunk(closure); }
    virtual void pre(hkbInternal::hks::cclosure * closure) { visit_chunk(closure); }
    virtual void pre(hkbInternal::hks::UserData * data) { visit_chunk(data); }
    virtual void pre(hkbInternal::hks::HashTable * table) { visit_chunk(table); }

    virtual void pre(hkbInternal::hks::InternString * string) {
        if (string && !string->isStatic())
            visit_chunk(string);
    }

    virtual void pre(hkbInternal::hks::UpValue * value) { visit_chunk(value); }
    virtual void pre(hkbInternal::lua_State * state) { visit_chunk(state); }
};

}  // namespace hks

}  // namespace hkbInternal
