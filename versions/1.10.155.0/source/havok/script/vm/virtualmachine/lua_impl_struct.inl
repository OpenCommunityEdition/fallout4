#pragma once

namespace hkbInternal { struct HksObject; struct lua_State; }
namespace hkbInternal { namespace hks { class StructInst; }}

namespace hkbInternal {

namespace hks {

template <class T>
class _hks_rawsetslotv_translator {
public:
    static void set(hkbInternal::lua_State *, hkbInternal::hks::StructInst *, unsigned int, const char *, unsigned int, T);
};

template <class T>
class _hks_rawgetslotv_translator {
public:
    static int get(const hkbInternal::HksObject, T &);
};

}  // namespace hks

}  // namespace hkbInternal
