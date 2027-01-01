#pragma once
#include "gamebryo/corelibs/nisystem/nisearchpath.h"

class BSSearchPath : public NiSearchPath {
public:
    virtual bool Access(char *);
    BSSearchPath() {}
    virtual bool GetNextSearchPath(char *, unsigned int);
    static NiSearchPath *GetBSSearchPath();
    static void InitCallback() { NiSearchPath::SetSearchPathCreateCallback(GetBSSearchPath); }
};
