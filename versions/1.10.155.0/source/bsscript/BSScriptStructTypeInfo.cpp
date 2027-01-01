#include "bscore/bsthashmap.h"
#include "bscore/bstscraphashmap.h"
#include "bsscript/bsscriptstructtypeinfo.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bssystem/bsfixedstring.h"

namespace BSScript {

StructTypeInfo::~StructTypeInfo() {}

TypeInfo::RawType StructTypeInfo::GetRawType() const {
    return TypeInfo::STRUCT;
}

void StructTypeInfo::GetVariableHash(BSTScrapHashMap<BSFixedString, unsigned int> &arOutMemberVariableHash) const {
    VarNameIndexMap.CopyTo(arOutMemberVariableHash);
}

}  // namespace BSScript
