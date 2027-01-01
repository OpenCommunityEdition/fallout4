#pragma once
#include "bscore/bstsingleton.h"
#include "scaleform/kernel/sf_log.h"
#include "scaleform/kernel/sf_sysalloc.h"

template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace Scaleform { class LogMessageId; class SysAllocMapper; }

namespace `anonymous-namespace' {

class BSScaleformSysMemMapper : public Scaleform::SysMemMapper {
public:
    virtual unsigned __int64 GetPageSize() const;
    virtual void * ReserveAddrSpace(unsigned __int64);
    virtual bool ReleaseAddrSpace(void *, unsigned __int64);
    virtual void * MapPages(void *, unsigned __int64);
    virtual bool UnmapPages(void *, unsigned __int64);
};

class BSScaleformAllocatorPaged : public Scaleform::SysAllocPaged, public BSTSingletonSDM<BSScaleformAllocatorPaged, BSTSingletonSDMOpStaticBuffer> {
public:
    BSScaleformAllocatorPaged();
    virtual ~BSScaleformAllocatorPaged();
    virtual void GetInfo(Scaleform::SysAllocPaged::Info *) const;
    virtual void * Alloc(unsigned __int64, unsigned __int64);
    virtual bool ReallocInPlace(void *, unsigned __int64, unsigned __int64, unsigned __int64);
    virtual bool Free(void *, unsigned __int64, unsigned __int64);
    virtual unsigned __int64 GetFootprint() const;
    virtual unsigned __int64 GetUsedSpace() const;
private:
    `anonymous-namespace'::BSScaleformSysMemMapper Mapper;  // 0x10
    Scaleform::SysAllocMapper * pAllocator;  // 0x18
};

class LoggingDisabler : public Scaleform::Log {
    virtual void LogMessageVarg(Scaleform::LogMessageId, const char *, char *);
};

}  // namespace `anonymous-namespace'
