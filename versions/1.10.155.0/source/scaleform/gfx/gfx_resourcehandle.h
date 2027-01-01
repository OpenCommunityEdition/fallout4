#pragma once
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { class MemoryHeap; }
namespace Scaleform { namespace GFx { class LoadStates; class MovieDefImpl; class Resource; class ResourceBinding; class ResourceData; class ResourceHandle; struct ResourceBindData; template <class T> class ResourcePtr; }}

namespace Scaleform {

namespace GFx {

class ResourceHandle {
public:
    enum HandleType {
        RH_Pointer,
        RH_Index,
    };
    ResourceHandle(const Scaleform::GFx::ResourceHandle &);
    ResourceHandle(Scaleform::GFx::ResourceHandle::HandleType, unsigned int);
    ResourceHandle(Scaleform::GFx::Resource *);
    ResourceHandle();
    ~ResourceHandle();
    Scaleform::GFx::ResourceHandle & operator=(const Scaleform::GFx::ResourceHandle &);
    bool Equals(const Scaleform::GFx::ResourceHandle &) const;
    bool IsNull() const;
    bool IsIndex() const { return HType == RH_Index; }
    unsigned int GetBindIndex() const { return BindIndex; }
    Scaleform::GFx::Resource * GetResourcePtr() const;
    Scaleform::GFx::Resource * GetResource(const Scaleform::GFx::ResourceBinding *) const;
    Scaleform::GFx::Resource * GetResourceAndBinding(Scaleform::GFx::ResourceBinding *, Scaleform::GFx::ResourceBinding **) const;
protected:
    Scaleform::GFx::ResourceHandle::HandleType HType;  // 0x0
    union {
        unsigned int BindIndex;  // 0x8
        Scaleform::GFx::Resource * pResource;  // 0x8
    };
};

template <class T>
class ResourcePtr : public Scaleform::GFx::ResourceHandle {
public:
    ResourcePtr(const Scaleform::GFx::ResourcePtr<T> &);
    ResourcePtr(T *);
    ResourcePtr();
    Scaleform::GFx::ResourcePtr<T> & operator=(T *);
    Scaleform::GFx::ResourcePtr<T> & operator=(const Scaleform::GFx::ResourcePtr<T> &);
    bool operator==(const Scaleform::GFx::ResourcePtr<T> &) const;
    bool operator!=(const Scaleform::GFx::ResourcePtr<T> &) const;
    void SetFromHandle(const Scaleform::GFx::ResourceHandle &);
};

struct ResourceBindData {
    ResourceBindData(const Scaleform::GFx::ResourceBindData &);
    ResourceBindData();
    Scaleform::GFx::ResourceBindData & operator=(const Scaleform::GFx::ResourceBindData &);
    Scaleform::Ptr<Scaleform::GFx::Resource> pResource;  // 0x0
    Scaleform::GFx::ResourceBinding * pBinding;  // 0x8
};

class ResourceBinding {
public:
    ResourceBinding(Scaleform::MemoryHeap *);
    ~ResourceBinding();
    void Destroy();
    void SetOwnerDefImpl(Scaleform::GFx::MovieDefImpl *);
    Scaleform::GFx::MovieDefImpl * GetOwnerDefImpl() const;
    Scaleform::GFx::MovieDefImpl * GetOwnerDefImplAddRef() const;
    void SetBindData(unsigned int, const Scaleform::GFx::ResourceBindData &);
    void GetResourceData_Locked(Scaleform::GFx::ResourceBindData *, unsigned int) const;
    Scaleform::GFx::ResourceBindData GetResourceData(const Scaleform::GFx::ResourceHandle &);
    void GetResourceData(Scaleform::GFx::ResourceBindData *, unsigned int) const;
    unsigned int GetResourceCount() const;
    void Freeze() { Frozen = true; }
private:
    Scaleform::MemoryHeap * pHeap;  // 0x0
    volatile unsigned int ResourceCount;  // 0x8
    Scaleform::GFx::ResourceBindData * volatile pResources;  // 0x10
    Scaleform::Lock ResourceLock;  // 0x18
    volatile bool Frozen;  // 0x40
    union {
        Scaleform::GFx::Resource * pOwnerDefRes;  // 0x48
        Scaleform::GFx::MovieDefImpl * pOwnerDefImpl;  // 0x48
    };
};

class ResourceData {
public:
    class DataInterface {
    public:
        virtual ~DataInterface();
        virtual void AddRef(void *);
        virtual void Release(void *);
        virtual bool CreateResource(void *, Scaleform::GFx::ResourceBindData *, Scaleform::GFx::LoadStates *, Scaleform::MemoryHeap *) const = 0;
    };
    typedef void * DataHandle;
    ResourceData(const Scaleform::GFx::ResourceData &);
    ResourceData(Scaleform::GFx::ResourceData::DataInterface *, void *);
    ResourceData();
    ~ResourceData();
    Scaleform::GFx::ResourceData & operator=(const Scaleform::GFx::ResourceData &);
    bool IsValid() const { return pInterface != 0; }
    Scaleform::GFx::ResourceData::DataInterface * GetDataInterface() const;
    void * GetData() const;
    bool CreateResource(Scaleform::GFx::ResourceBindData *, Scaleform::GFx::LoadStates *, Scaleform::MemoryHeap *) const;
protected:
    Scaleform::GFx::ResourceData::DataInterface * pInterface;  // 0x0
    void * hData;  // 0x8
};

}  // namespace GFx

}  // namespace Scaleform
