#pragma once
#include "havok/script/vm/virtualmachine/vm-types.h"

namespace hkbInternal { namespace hks { class StructInst; struct HashTable; struct Metatable; }}

namespace hkbInternal {

namespace hks {

// A table or an instance of a structure. The lowest bit of the address tells which.
struct Metatable {
    int isStruct() const { return static_cast<int>(reinterpret_cast<unsigned __int64>(this) & 1); }
    hkbInternal::hks::StructInst * toStruct() const { return reinterpret_cast<hkbInternal::hks::StructInst *>(reinterpret_cast<unsigned __int64>(this) & ~1ull); }
    hkbInternal::hks::HashTable * toTable() const { return reinterpret_cast<hkbInternal::hks::HashTable *>(const_cast<Metatable *>(this)); }
    static hkbInternal::hks::Metatable * make(const hkbInternal::HksObject * object) {
        int type = object->t & 0xf;
        if (type == hkbInternal::TNIL)
            return 0;
        if (type == hkbInternal::TSTRUCT)
            return reinterpret_cast<hkbInternal::hks::Metatable *>(reinterpret_cast<unsigned __int64>(object->v.ptr) | 1);
        return static_cast<hkbInternal::hks::Metatable *>(object->v.ptr);
    }
};

}  // namespace hks

}  // namespace hkbInternal
