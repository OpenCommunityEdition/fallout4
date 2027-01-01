#pragma once

namespace hkbInternal { struct HksObject; }
namespace hkbInternal { namespace hks { class StructInst; struct HashTable; struct Metatable; }}

namespace hkbInternal {

namespace hks {

struct Metatable {
    int isStruct() const;
    hkbInternal::hks::StructInst * toStruct() const;
    hkbInternal::hks::HashTable * toTable() const;
    static hkbInternal::hks::Metatable * make(const hkbInternal::HksObject *);
};

}  // namespace hks

}  // namespace hkbInternal
