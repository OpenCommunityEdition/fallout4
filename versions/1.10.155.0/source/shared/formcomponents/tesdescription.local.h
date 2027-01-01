#pragma once
#include "bscore/bsstring.h"

template <class T, int U> class DynamicMemoryManagementPol;

namespace `anonymous-namespace' {

class DescriptionReplaceTagsFunc {
public:
    DescriptionReplaceTagsFunc(const char *, const char *);
    const char * operator()(const char *, const char *, const char *);
protected:
    BSStringT<char, -1, DynamicMemoryManagementPol> cBuffer;  // 0x0
    const char * pBeginTagFormat;  // 0x10
    const char * pEndTagFormat;  // 0x18
};

}  // namespace `anonymous-namespace'
