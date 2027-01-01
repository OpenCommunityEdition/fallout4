#pragma once

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace hks { class InternString; class StructInst; struct HashTable; struct HksClosure; struct UserData; struct cclosure; }}

namespace hkbInternal {

struct hksInstruction {
    unsigned int code;  // 0x0
};

union HksValue {
    union {
        hkbInternal::hks::cclosure * cClosure;  // 0x0
        hkbInternal::hks::HksClosure * closure;  // 0x0
        hkbInternal::hks::UserData * userData;  // 0x0
        hkbInternal::hks::HashTable * table;  // 0x0
        hkbInternal::hks::StructInst * tstruct;  // 0x0
        hkbInternal::hks::InternString * str;  // 0x0
        hkbInternal::lua_State * thread;  // 0x0
        void * ptr;  // 0x0
        float number;  // 0x0
        unsigned int native;  // 0x0
        int boolean;  // 0x0
    };
};

struct HksObject {
    unsigned int t;  // 0x0
    hkbInternal::HksValue v;  // 0x8
};

}  // namespace hkbInternal
