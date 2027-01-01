#pragma once

namespace Scaleform { class SysAlloc; class SysAllocMalloc; }
namespace Scaleform { namespace Heap { class MemVisitor; class SegVisitor; }}

namespace Scaleform {

class SysAllocBase {
protected:
    virtual ~SysAllocBase();
    virtual bool initHeapEngine(const void * heapDesc) { return false; }
    virtual bool shutdownHeapEngine() { return true; }
};

class SysAlloc : public Scaleform::SysAllocBase {
public:
    virtual void * Alloc(unsigned __int64, unsigned __int64) = 0;
    virtual void Free(void *, unsigned __int64, unsigned __int64) = 0;
    virtual void * Realloc(void *, unsigned __int64, unsigned __int64, unsigned __int64) = 0;
    SysAlloc();
    virtual ~SysAlloc();
protected:
    virtual bool initHeapEngine(const void *);
    virtual bool shutdownHeapEngine();
};

class SysAllocPaged : public Scaleform::SysAllocBase {
public:
    struct Info {
        unsigned __int64 MinAlign;  // 0x0
        unsigned __int64 MaxAlign;  // 0x8
        unsigned __int64 Granularity;  // 0x10
        unsigned __int64 SysDirectThreshold;  // 0x18
        unsigned __int64 MaxHeapGranularity;  // 0x20
        bool HasRealloc;  // 0x28
    };
    virtual void GetInfo(Scaleform::SysAllocPaged::Info *) const = 0;
    virtual void * Alloc(unsigned __int64, unsigned __int64) = 0;
    virtual bool Free(void *, unsigned __int64, unsigned __int64) = 0;
    virtual bool ReallocInPlace(void *, unsigned __int64, unsigned __int64, unsigned __int64) { return false; }
    virtual void * AllocSysDirect(unsigned __int64, unsigned __int64, unsigned __int64 *, unsigned __int64 *) { return 0; }
    virtual bool FreeSysDirect(void *, unsigned __int64, unsigned __int64) { return false; }
    virtual unsigned __int64 GetBase() const { return 0; }
    virtual unsigned __int64 GetSize() const { return 0; }
    virtual unsigned __int64 GetFootprint() const { return 0; }
    virtual unsigned __int64 GetUsedSpace() const { return 0; }
    virtual void VisitMem(Scaleform::Heap::MemVisitor *) const {}
    virtual void VisitSegments(Scaleform::Heap::SegVisitor *, unsigned __int64, unsigned __int64) const {}
    SysAllocPaged();
    virtual ~SysAllocPaged();
protected:
    virtual bool initHeapEngine(const void *);
    virtual bool shutdownHeapEngine();
};

template <class T, class U>
class SysAllocBase_SingletonSupport : public U {
public:
    struct SysAllocContainer {
        // TODO SysAllocContainer: DEPENDENT SysAllocContainer()
        // TODO Data: its type differs between instantiations, such as ?
        // TODO Initialized: its type differs between instantiations, such as bool
    };
    // TODO SysAllocBase_SingletonSupport: DEPENDENT SysAllocBase_SingletonSupport()
    static U * InitSystemSingleton();
    // TODO shutdownHeapEngine: DEPENDENT shutdownHeapEngine()
private:
    Scaleform::SysAllocBase_SingletonSupport<Scaleform::SysAllocMalloc, Scaleform::SysAlloc>::SysAllocContainer * pContainer;
};

class SysMemMapper {
public:
    virtual unsigned __int64 GetPageSize() const = 0;
    virtual void * ReserveAddrSpace(unsigned __int64) = 0;
    virtual bool ReleaseAddrSpace(void *, unsigned __int64) = 0;
    virtual void * MapPages(void *, unsigned __int64) = 0;
    virtual bool UnmapPages(void *, unsigned __int64) = 0;
    virtual ~SysMemMapper();
};

}  // namespace Scaleform
