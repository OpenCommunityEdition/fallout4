#pragma once
#include "havok/havokenums.h"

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

inline hkbInternal::HksObjectType RegType(hkbInternal::HksObject object) { return static_cast<hkbInternal::HksObjectType>(object.t & 0xf); }
inline void * RegPointer(hkbInternal::HksObject object) { return object.v.ptr; }
inline int RegBoolean(hkbInternal::HksObject object) { return object.v.boolean; }
inline float RegNumber(hkbInternal::HksObject object) { return object.v.number; }

inline hkbInternal::HksObject MakePointer(const void * pointer, int type) {
    hkbInternal::HksObject object;
    object.t = type & 0xf;
    object.v.ptr = const_cast<void *>(pointer);
    return object;
}

inline bool bitwise_equal(const hkbInternal::HksObject & a, const hkbInternal::HksObject & b) {
    return (a.t & 0xf) == (b.t & 0xf) && a.v.native == b.v.native;
}

inline bool string_equal(hkbInternal::HksObject a, hkbInternal::HksObject b) {
    return (a.t & 0xf) == (b.t & 0xf) && a.v.str == b.v.str;
}

inline hkbInternal::HksObject MakeRegister(hkbInternal::HksObject object) { return object; }

inline hkbInternal::HksObject MakeRegister(hkbInternal::HksObjectType type, hkbInternal::HksValue value) {
    hkbInternal::HksObject object;
    object.t = type & 0xf;
    object.v = value;
    return object;
}

inline hkbInternal::HksObject MakeObject(hkbInternal::HksObject object) { return object; }

inline hkbInternal::hks::InternString * RegString(hkbInternal::HksObject object) {
    return static_cast<hkbInternal::hks::InternString *>(RegPointer(object));
}

inline hkbInternal::hks::HashTable * RegTable(hkbInternal::HksObject object) {
    return static_cast<hkbInternal::hks::HashTable *>(RegPointer(object));
}

inline hkbInternal::hks::StructInst * RegStruct(hkbInternal::HksObject object) {
    return static_cast<hkbInternal::hks::StructInst *>(RegPointer(object));
}

inline hkbInternal::hks::UserData * RegUserdata(hkbInternal::HksObject object) {
    return static_cast<hkbInternal::hks::UserData *>(RegPointer(object));
}

inline hkbInternal::lua_State * RegThread(hkbInternal::HksObject object) {
    return static_cast<hkbInternal::lua_State *>(RegPointer(object));
}

inline hkbInternal::hks::cclosure * RegCfunction(hkbInternal::HksObject object) {
    return static_cast<hkbInternal::hks::cclosure *>(RegPointer(object));
}

inline hkbInternal::hks::HksClosure * RegIfunction(hkbInternal::HksObject object) {
    return static_cast<hkbInternal::hks::HksClosure *>(RegPointer(object));
}

inline hkbInternal::HksObject MakeString(hkbInternal::hks::InternString * string) { return MakeRegister(MakePointer(string, hkbInternal::TSTRING)); }

inline hkbInternal::HksObject MakeNumber(float number) {
    hkbInternal::HksObject object;
    object.t = hkbInternal::TNUMBER;
    object.v.number = number;
    return object;
}

}  // namespace hkbInternal
