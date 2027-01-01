#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"

class hkCommand;
class hkOstream;

class hkDebugCommand : public hkCommand {
public:
    hkDebugCommand(unsigned short, int);
};

struct hkEmptyDebugCommand : public hkDebugCommand {
    hkEmptyDebugCommand();
    void printCommand(hkOstream &) const;
    void checkIsEmptyCommand() const;
};

struct hkDebugLineCommand : public hkDebugCommand {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkDebugLineCommand();
    hkDebugLineCommand(const hkVector4f &, const hkVector4f &, unsigned int);
    void printCommand(hkOstream &) const;
    unsigned int m_color;  // 0x8
    hkVector4f m_start;  // 0x10
    hkVector4f m_end;  // 0x20
};

class hkDebugCommandProcessor : public hkSecondaryCommandDispatcher {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkDebugCommandProcessor();
    virtual void exec(const hkCommand &);
    virtual void print(const hkCommand &, hkOstream &) const;
};
