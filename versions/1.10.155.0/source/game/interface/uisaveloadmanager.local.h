#pragma once
#include "game/interface/uimessagedata.h"

class OutOfDiskSpaceCallback : public IMessageBoxCallback {
public:
    OutOfDiskSpaceCallback();
    virtual void operator()(char);
};
