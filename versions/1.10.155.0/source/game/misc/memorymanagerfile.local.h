#pragma once
#include "bscore/imemorymanagerfile.h"

class IMemoryManagerFile;

namespace `anonymous-namespace' {

class MemoryManagerFileFactory : public IMemoryManagerFileFactory {
public:
    MemoryManagerFileFactory();
    virtual ~MemoryManagerFileFactory();
    virtual bool Create(const char *, IMemoryManagerFile *&);
    virtual bool OpenSingletonFile(const char *, IMemoryManagerFile *&);
    virtual bool CloseSingletonFile(IMemoryManagerFile *&);
private:
    static const unsigned int uiBufferSize;
public:
    char cSingletonBuffer[24];  // 0x8
    unsigned int uiLock;  // 0x20
};

}  // namespace `anonymous-namespace'
