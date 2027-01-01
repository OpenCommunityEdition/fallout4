#pragma once
#include "havok/script/vm/virtualmachine/vm-types.h"

namespace hkbInternal {

namespace hks {

extern const char * s_compilerTypeName[];

// The first two are for no type and for any type.
inline const char * getCompilerTypeName(int type) { return s_compilerTypeName[type + 2]; }

}  // namespace hks

}  // namespace hkbInternal
