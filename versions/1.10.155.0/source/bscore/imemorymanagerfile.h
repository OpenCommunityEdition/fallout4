#pragma once
#include "bscore/bstsingleton.h"

class IMemoryManagerFile;
class IMemoryManagerFileFactory;

class IMemoryManagerFile {
public:
    virtual ~IMemoryManagerFile();
    virtual int Read(void *, unsigned __int64) = 0;
    virtual int Write(const void *, unsigned __int64) = 0;
    virtual int Size() = 0;
    virtual void Seek(int) = 0;
};

class IMemoryManagerFileFactory : public BSTSingletonExplicit<IMemoryManagerFileFactory> {
public:
    virtual ~IMemoryManagerFileFactory();
    virtual bool Create(const char *, IMemoryManagerFile *&) = 0;
    virtual bool OpenSingletonFile(const char *, IMemoryManagerFile *&) = 0;
    virtual bool CloseSingletonFile(IMemoryManagerFile *&) = 0;
};
