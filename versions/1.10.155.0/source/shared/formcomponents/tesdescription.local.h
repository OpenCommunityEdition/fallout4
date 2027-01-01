#pragma once
#include "bscore/bsstring.h"

template <class T, int U> class DynamicMemoryManagementPol;

namespace {

class DescriptionReplaceTagsFunc {
public:
    DescriptionReplaceTagsFunc(const char *, const char *);
    const char *operator()(const char *, const char *, const char *);
protected:
    BSStringT<char, -1, DynamicMemoryManagementPol> cBuffer;
    const char *pBeginTagFormat;
    const char *pEndTagFormat;
};

}
