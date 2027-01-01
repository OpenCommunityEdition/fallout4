#pragma once
#include "gamebryo/corelibs/nimain/nistream.h"

namespace `anonymous-namespace' {

class DeepCopyStream : public NiStream {
    virtual void SaveHeader();
    virtual bool LoadHeader();
};

}  // namespace `anonymous-namespace'
