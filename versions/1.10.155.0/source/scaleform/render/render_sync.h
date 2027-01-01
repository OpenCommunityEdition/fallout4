#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_listalloc.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { template <int T, int U, int V> struct ArrayConstPolicy; }
namespace Scaleform { namespace Render { class Fence; class FenceFrame; class FenceImpl; class FenceWrapper; class RenderSync; }}

namespace Scaleform {

namespace Render {

enum FenceType {
    FenceType_Vertex,
    FenceType_Fragment,
};

class FenceImpl {
public:
    FenceImpl(Scaleform::Render::RenderSync *, Scaleform::Render::FenceFrame *, unsigned __int64, unsigned __int64);
    FenceImpl();
    bool IsPending(Scaleform::Render::FenceType) const;
    void WaitFence(Scaleform::Render::FenceType) const;
    const Scaleform::Render::FenceFrame * GetFrame() const;
    bool operator>(const Scaleform::Render::FenceImpl &) const;
    unsigned __int64 GetAPIHandle() const;
protected:
    Scaleform::Render::FenceImpl & operator=(const Scaleform::Render::FenceImpl &);
    Scaleform::Render::RenderSync * RSContext;  // 0x0
    Scaleform::Render::FenceFrame * Parent;  // 0x8
    unsigned __int64 APIHandle;  // 0x10
    unsigned __int64 FenceID;  // 0x18
};

class Fence {
public:
    bool IsPending(Scaleform::Render::FenceType aeFenceType) const {
        if (HasData != 0 && Data)
            return Data->IsPending(aeFenceType);
        return false;
    }
    void WaitFence(Scaleform::Render::FenceType aeFenceType) const {
        if (HasData != 0 && Data)
            Data->WaitFence(aeFenceType);
    }
    bool operator>(const Scaleform::Render::Fence &arFence) {
        if (!Data)
            return false;
        if (!arFence.Data)
            return true;
        return *Data > *arFence.Data;
    }
    const Scaleform::Render::FenceImpl * GetFencePtr() const {
        if (HasData != 0)
            return Data;
        return 0;
    }
    Fence(Scaleform::Render::FenceImpl *);
    Fence() : Data(0), RefCount(1), HasData(0) {}
    void AddRef() { ++RefCount; }
    void Release();
private:
    union {
        Scaleform::Render::FenceImpl * Data;  // 0x0
        Scaleform::Render::RenderSync * RSContext;  // 0x0
    };
    unsigned short RefCount;  // 0x8
    unsigned char HasData;  // 0xa
};

class FenceFrame : public Scaleform::NewOverrideBase<2>, public Scaleform::ListNode<Scaleform::Render::FenceFrame> {
public:
    typedef Scaleform::ArrayConstPolicy<128, 64, 1> FenceHandleArrayPolicy;
    typedef Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2, Scaleform::ArrayConstPolicy<128, 64, 1> > FenceHandleArray;
    FenceFrame();
    ~FenceFrame();
    const Scaleform::Render::Fence * GetFenceEndFrame() const;
    bool IsWrappedFrame() const;
protected:
    Scaleform::Render::RenderSync * RSContext;  // 0x10
    bool WrappedAround;  // 0x18
    Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2, Scaleform::ArrayConstPolicy<128, 64, 1> > Fences;  // 0x20
    Scaleform::Ptr<Scaleform::Render::Fence> FrameEndFence;  // 0x38
};

class RenderSync : public Scaleform::RefCountBase<Scaleform::Render::RenderSync, 2> {
public:
    virtual void BeginFrame();
    virtual bool EndFrame();
    virtual void KickOffFences(Scaleform::Render::FenceType) = 0;
protected:
    virtual bool IsPending(Scaleform::Render::FenceType, unsigned __int64, const Scaleform::Render::FenceFrame &) = 0;
    virtual void WaitFence(Scaleform::Render::FenceType, unsigned __int64, const Scaleform::Render::FenceFrame &) = 0;
    virtual unsigned __int64 SetFence() = 0;
    virtual bool CheckWraparound(unsigned __int64) { return false; }
    virtual void ReleaseFence(unsigned __int64) {}
public:
    RenderSync();
    virtual ~RenderSync();
    Scaleform::Render::Fence * InsertFence();
protected:
    void ReleaseOutstandingFrames();
    Scaleform::List<Scaleform::Render::FenceFrame, Scaleform::Render::FenceFrame> FenceFrames;  // 0x10
    Scaleform::ListAllocLH<Scaleform::Render::FenceFrame, 127, 2> FenceFrameAlloc;  // 0x20
    Scaleform::ListAllocLH_POD<Scaleform::Render::FenceImpl, 127, 2> FenceImplAlloc;  // 0x48
    Scaleform::ListAllocLH<Scaleform::Render::Fence, 127, 2> FenceAlloc;  // 0x70
    unsigned __int64 NextFenceID;  // 0x98
    unsigned int OutstandingFrames;  // 0xa0
    bool WithinFrame;  // 0xa4
};

class FenceWrapper : public Scaleform::ListNode<Scaleform::Render::FenceWrapper>, public Scaleform::RefCountBase<Scaleform::Render::FenceWrapper, 65> {
public:
    FenceWrapper();
};

class FenceWrapperList {
public:
    virtual ~FenceWrapperList() {}
    virtual void Initialize();
    virtual void Shutdown();
protected:
    virtual Scaleform::Render::FenceWrapper * allocateWrapper() = 0;
public:
    FenceWrapperList(unsigned int);
    Scaleform::Render::FenceWrapper * Alloc();
    void Free(Scaleform::Render::FenceWrapper *);
protected:
    Scaleform::List<Scaleform::Render::FenceWrapper, Scaleform::Render::FenceWrapper> WrapperList;  // 0x8
    unsigned int ReservePoolSize;  // 0x18
};

}  // namespace Render

}  // namespace Scaleform
