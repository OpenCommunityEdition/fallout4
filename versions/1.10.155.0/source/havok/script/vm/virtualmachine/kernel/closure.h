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
#pragma pack(push, 1)
    struct MethodCache {
        const hkbInternal::HksObject * consts;  // 0x0
        const hkbInternal::hksInstruction * inst;  // 0x8
        unsigned short m_numRegisters;  // 0x10
        unsigned char m_flags;  // 0x12
        unsigned char num_params;  // 0x13
    };
#pragma pack(pop)
    hkbInternal::hks::Method * m_method;  // 0x10
    hkbInternal::hks::HashTable * m_env;  // 0x18
    unsigned char m_mayHaveUpvalues;  // 0x20
    hkbInternal::hks::HksClosure::MethodCache m_cache;  // 0x21
    hkbInternal::hks::UpValue * m_upvalues[1];  // 0x38
};

inline int isHksClosure(const hkbInternal::hks::cclosure * closure) { return closure->m_flags & 1; }
inline bool closureValidUpVIndex(const hkbInternal::hks::cclosure * closure, int index) { return index > 0 && index <= closure->m_numUpvalues; }
inline hkbInternal::HksObject * closureGetUpValue(hkbInternal::hks::cclosure * closure, int index) { return &closure->m_upvalues[index - 1]; }
inline void closureSetUpValue(hkbInternal::hks::cclosure * closure, int index, hkbInternal::HksObject * value) { closure->m_upvalues[index - 1] = *value; }
inline hkbInternal::hks::UpValue * closureGetUpValue(const hkbInternal::hks::HksClosure * closure, int index) { return closure->m_upvalues[index]; }
inline void closureSetUpValue(hkbInternal::hks::HksClosure * closure, int index, hkbInternal::hks::UpValue * value) { closure->m_upvalues[index] = value; }

}  // namespace hks

}  // namespace hkbInternal
