#pragma once
#include "havok/common/base/container/commandstream/hkcommandstream.h"

class hkCommand;
class hkOstream;

class ErrorCommandDispatcher : public hkSecondaryCommandDispatcher {
public:
    virtual void exec(const hkCommand &);
    virtual void print(const hkCommand &, hkOstream &) const;
};
