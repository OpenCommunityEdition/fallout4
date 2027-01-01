#pragma once
#include "gamebryo/corelibs/nimain/nistream.h"

namespace {

class DeepCopyStream : public NiStream {
    virtual void SaveHeader();
    virtual bool LoadHeader();
};

}
