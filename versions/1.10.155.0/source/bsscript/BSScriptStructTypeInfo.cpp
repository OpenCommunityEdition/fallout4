#include "bsscript/bsscriptstructtypeinfo.h"
#include "bsscript/bsscripttypeinfo.h"

namespace BSScript {

StructTypeInfo::~StructTypeInfo() {}

TypeInfo::RawType StructTypeInfo::GetRawType() const {
    return TypeInfo::STRUCT;
}

}  // namespace BSScript
