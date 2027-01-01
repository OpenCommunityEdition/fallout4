#pragma once
#include "havok/script/vm/virtualmachine/memory/memorychunk.h"
#include "havok/script/vm/virtualmachine/vm-types.h"

namespace hkbInternal { struct HksObject; struct hksInstruction; struct lua_State; }
namespace hkbInternal { namespace hks { class InternString; class UpValue; struct HashTable; struct Method; struct cclosure; }}

namespace hkbInternal {

namespace hks {

struct cclosure : public hkbInternal::hks::ChunkHeader {
    static hkbInternal::hks::cclosure * Create(hkbInternal::lua_State *, int (*)(hkbInternal::lua_State *), int, int, int);
    int (*m_function)(hkbInternal::lua_State *);  // 0x10
    hkbInternal::hks::HashTable * m_env;  // 0x18
    short m_numUpvalues;  // 0x20
    short m_flags;  // 0x22
    hkbInternal::hks::InternString * m_name;  // 0x28
    hkbInternal::HksObject m_upvalues[1];  // 0x30
};

struct HksClosure : public hkbInternal::hks::ChunkHeader {
    struct MethodCache {
        const hkbInternal::HksObject * consts;  // 0x0
        const hkbInternal::hksInstruction * inst;  // 0x8
        unsigned short m_numRegisters;  // 0x10
        unsigned char m_flags;  // 0x12
        unsigned char num_params;  // 0x13
    };
    hkbInternal::hks::Method * m_method;  // 0x10
    hkbInternal::hks::HashTable * m_env;  // 0x18
    unsigned char m_mayHaveUpvalues;  // 0x20
    hkbInternal::hks::HksClosure::MethodCache m_cache;  // 0x21
    hkbInternal::hks::UpValue * m_upvalues[1];  // 0x38
};

}  // namespace hks

}  // namespace hkbInternal
