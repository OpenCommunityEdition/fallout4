#pragma once
#include "bscore/imemorymanagerfile.h"
#include "bssystem/bssystemfile.h"

class MemoryManagerFile : public IMemoryManagerFile {
public:
    MemoryManagerFile(const char * apFileName);
    virtual ~MemoryManagerFile();
    virtual int Read(void * apData, unsigned __int64 aSize);
    virtual int Write(const void * apData, unsigned __int64 aSize);
    virtual int Size();
    virtual void Seek(int aiPos);
private:
    BSSystemFile File;  // 0x8
};
