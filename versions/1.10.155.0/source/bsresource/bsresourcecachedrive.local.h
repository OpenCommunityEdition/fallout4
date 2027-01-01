#pragma once
#include "bsresource/bsresourceconstants.h"

template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class AsyncFunctor; class AsyncStream; class CacheDrive; class Stream; struct CleanFilesFunctor; }

namespace BSResource {

enum PAUSEFLAGS {
    PF_WANTPAUSE = 1,
    PF_PAUSED,
};

class CachePauseEvent {
public:
    CachePauseEvent();
    ~CachePauseEvent();
    void Signal() const;
    void Wait() const;
private:
    static unsigned int uiCount;
    void * MyEvent;  // 0x0
};

class PauseBlockMutex {
public:
    PauseBlockMutex();
    ~PauseBlockMutex();
    void Release();
    void Wait();
private:
    static unsigned int uiCount;
    void * MyMutex;  // 0x0
};

namespace `anonymous-namespace' {

template <class T>
class FunctorBase {
public:
    unsigned __int64 QSize() const;
    BSResource::ErrorCode Open() const;
    void Close() const;
    const T & QSource() const;
protected:
    FunctorBase(const T &, unsigned __int64);
    ~FunctorBase();
private:
    T spSource;
    unsigned __int64 uiStreamSize;
};

class StandardFunctor : public BSResource::`anonymous-namespace'::FunctorBase<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> > {
    StandardFunctor(const BSResource::`anonymous-namespace'::StandardFunctor &);
public:
    StandardFunctor(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &, unsigned __int64);
    ~StandardFunctor();
    BSResource::ErrorCode Read(void *, unsigned __int64, unsigned __int64 &) const;
private:
    const BSResource::`anonymous-namespace'::StandardFunctor & operator=(const BSResource::`anonymous-namespace'::StandardFunctor &);
    unsigned __int64 uiStreamSize;  // 0x10
};

}  // namespace `anonymous-namespace'

class AsyncFunctor : public BSResource::`anonymous-namespace'::FunctorBase<BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> > {
    AsyncFunctor(const BSResource::AsyncFunctor &);
public:
    AsyncFunctor(const BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> & arspStream, unsigned __int64 auiSize);
    ~AsyncFunctor();
    BSResource::ErrorCode StartRead(void * apBuffer, unsigned __int64 auiBytes) const;
    BSResource::ErrorCode Wait(unsigned __int64 & auiRead, bool abBlocking) const;
    BSResource::ErrorCode Read(void * apBuffer, unsigned __int64 auiBytes, unsigned __int64 & auiRead) const;
private:
    const BSResource::AsyncFunctor & operator=(const BSResource::AsyncFunctor &);
    unsigned __int64 uiStreamPos;  // 0x10
};

struct CleanFilesFunctor {
    CleanFilesFunctor(BSResource::CacheDrive & arCacheDrive);
    ~CleanFilesFunctor();
    void operator()(const char * apPath) const;
private:
    const BSResource::CleanFilesFunctor & operator=(const BSResource::CleanFilesFunctor &);
public:
    BSResource::CacheDrive & rCacheDrive;  // 0x0
};

}  // namespace BSResource
