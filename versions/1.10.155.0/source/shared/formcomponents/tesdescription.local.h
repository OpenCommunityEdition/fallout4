#pragma once
#include "bscore/bsstring.h"


namespace {

class DescriptionReplaceTagsFunc {
public:
    DescriptionReplaceTagsFunc(const char *, const char *);
    const char *operator()(const char *, const char *, const char *);
protected:
    BSString cBuffer;
    const char *pBeginTagFormat;
    const char *pEndTagFormat;
};

}
