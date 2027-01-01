#pragma once
#include "havok/common/base/container/commandstream/hkcommandstream.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkCommand;
class hkOstream;

class hkDebugCommand : public hkCommand {
public:
    hkDebugCommand(unsigned short, int);
};

struct hkEmptyDebugCommand : public hkDebugCommand {
    hkEmptyDebugCommand();
    void printCommand(hkOstream &) const {}
    void checkIsEmptyCommand() const {}
};

struct hkDebugLineCommand : public hkDebugCommand {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkDebugLineCommand);
    hkDebugLineCommand();
    hkDebugLineCommand(const hkVector4f &, const hkVector4f &, unsigned int);
    void printCommand(hkOstream &) const;
    unsigned int m_color;
    hkVector4f m_start;
    hkVector4f m_end;
};

class hkDebugCommandProcessor : public hkSecondaryCommandDispatcher {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkDebugCommandProcessor);
    hkDebugCommandProcessor() {}
    virtual void exec(const hkCommand &);
    virtual void print(const hkCommand &, hkOstream &) const;
};
