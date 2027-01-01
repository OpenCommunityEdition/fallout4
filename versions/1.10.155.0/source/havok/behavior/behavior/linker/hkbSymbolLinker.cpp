#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/linker/hkbsymbolidmap.h"
#include "havok/source/behavior/behavior/linker/hkbsymbollinker.h"
#include "havok/source/common/base/types/hkbasetypes.h"

hkbSymbolIdMap *hkbSymbolLinker::link(const hkStringPtr *symbolNames, int numSymbolNames) {
    hkLocalBuffer<const char *> names(numSymbolNames);
    for (int i = 0; i < numSymbolNames; ++i)
        names[i] = symbolNames[i].cString();
    return link(reinterpret_cast<char const *const *>(names.begin()), numSymbolNames);
}
