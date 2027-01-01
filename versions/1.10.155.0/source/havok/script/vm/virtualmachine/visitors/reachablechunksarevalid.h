#pragma once
#include "havok/script/vm/virtualmachine/visitors/chunkvisitor.h"

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace hks { class ChunkHeader; class GenericChunkHeader; }}

namespace hkbInternal {

namespace hks {

class ReachableChunksAreValid : public hkbInternal::hks::ChunkVisitor {
public:
    virtual void visit_chunk(hkbInternal::hks::ChunkHeader *) {}
    ReachableChunksAreValid(hkbInternal::lua_State *apLua_State) : hkbInternal::hks::ChunkVisitor(apLua_State) {}
    virtual void visit_chunk(hkbInternal::hks::GenericChunkHeader *) {}
};

}  // namespace hks

}  // namespace hkbInternal
