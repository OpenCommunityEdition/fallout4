#pragma once
#include "havok/script/vm/virtualmachine/visitors/heapvisitor.h"

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace LuaPlus { class LuaObject; }}
namespace hkbInternal { namespace hks { class GenericChunkHeader; class InternString; class UpValue; struct HashTable; struct HksClosure; struct HksGlobal; struct Method; struct UserData; struct cclosure; }}

namespace hkbInternal {

namespace hks {

class ChunkVisitor : public hkbInternal::hks::Visitor {
public:
    virtual void visit_chunk(hkbInternal::hks::GenericChunkHeader *);
    ChunkVisitor(hkbInternal::lua_State *);
protected:
    virtual void pre(hkbInternal::LuaPlus::LuaObject *);
    virtual void pre(hkbInternal::hks::HksGlobal *);
    virtual void pre(hkbInternal::hks::Method *);
    virtual void pre(hkbInternal::hks::HksClosure *);
    virtual void pre(hkbInternal::hks::cclosure *);
    virtual void pre(hkbInternal::hks::UserData *);
    virtual void pre(hkbInternal::hks::HashTable *);
    virtual void pre(hkbInternal::hks::InternString *);
    virtual void pre(hkbInternal::hks::UpValue *);
    virtual void pre(hkbInternal::lua_State *);
};

}  // namespace hks

}  // namespace hkbInternal
