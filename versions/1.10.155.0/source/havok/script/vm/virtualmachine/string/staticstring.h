#pragma once
#include "havok/script/vm/virtualmachine/vm-types.h"

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace hks { class InternString; }}

namespace hkbInternal {

namespace hks {

enum StaticStringIndex {
    STATIC_STRING_START_MM,
    STATIC_STRING_MM_MODE = 0,
    STATIC_STRING_MM_INDEX,
    STATIC_STRING_MM_NEWINDEX,
    STATIC_STRING_MM_ADD,
    STATIC_STRING_MM_SUB,
    STATIC_STRING_MM_MUL,
    STATIC_STRING_MM_DIV,
    STATIC_STRING_MM_MOD,
    STATIC_STRING_MM_POW,
    STATIC_STRING_MM_CONCAT,
    STATIC_STRING_MM_LEN,
    STATIC_STRING_MM_UNM,
    STATIC_STRING_MM_LE,
    STATIC_STRING_MM_EQ,
    STATIC_STRING_MM_LT,
    STATIC_STRING_MM_GC,
    STATIC_STRING_MM_CALL,
    STATIC_STRING_MM_VIZ,
    STATIC_STRING_MM_SELF,
    STATIC_STRING_ARG,
    STATIC_STRING_N,
    STATIC_STRING_OUT_OF_MEMORY,
    STATIC_STRING_FINALIZER_STATE,
    STATIC_STRING_STRUCT_META_NAME,
    STATIC_STRING_STRUCT_BACK_NAME,
    STATIC_STRING_STRUCT_DUMMY_NAME,
    STATIC_STRING_TYPE_NO_VALUE,
    STATIC_STRING_START_TYPE,
    STATIC_STRING_TYPE_NIL = 27,
    STATIC_STRING_TYPE_BOOLEAN,
    STATIC_STRING_TYPE_USERDATA,
    STATIC_STRING_TYPE_NUMBER,
    STATIC_STRING_TYPE_STRING,
    STATIC_STRING_TYPE_TABLE,
    STATIC_STRING_TYPE_FUNCTION,
    STATIC_STRING_TYPE_USERDATA2,
    STATIC_STRING_TYPE_THREAD,
    STATIC_STRING_TYPE_FUNCTION2,
    STATIC_STRING_TYPE_FUNCTION3,
    STATIC_STRING_TYPE_UI64,
    STATIC_STRING_TYPE_STRUCT,
    STATIC_STRING_IS_USED_FOR_REFFING,
    NUM_STATIC_STRINGS,
};

class StaticStringCache {
public:
    void initialize(hkbInternal::lua_State *);
    hkbInternal::HksObject &getStringObject(int aiValue) { return m_objects[aiValue]; }
    hkbInternal::hks::InternString * getInternString(int);
    hkbInternal::HksObject getRegister(int index) { return m_objects[index]; }
    static const hkbInternal::hks::InternString s_strings[41];
    hkbInternal::HksObject m_objects[41];  // 0x0
};

}  // namespace hks

}  // namespace hkbInternal
