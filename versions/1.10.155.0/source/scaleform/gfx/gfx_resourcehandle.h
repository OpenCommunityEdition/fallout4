#pragma once
#include "scaleform/gfx/gfx_resource.h"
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
    ResourceHandle(const ResourceHandle &other) {
        if (other.HType == RH_Pointer && other.pResource)
            other.pResource->AddRef();
        HType = other.HType;
        pResource = other.pResource;
    }
    ResourceHandle(HandleType type, unsigned index) : HType(type), pResource(0) { BindIndex = index; }
    ResourceHandle(Resource *resource) : HType(RH_Pointer), pResource(resource) {
        if (pResource)
            pResource->AddRef();
    }
    ResourceHandle() : HType(RH_Pointer), pResource(0) { }
    ~ResourceHandle() {
        if (HType == RH_Pointer && pResource)
            pResource->Release();
    }
    ResourceHandle &operator=(const ResourceHandle &other) {
        if (other.HType == RH_Pointer && other.pResource)
            other.pResource->AddRef();
        if (HType == RH_Pointer && pResource)
            pResource->Release();
        HType = other.HType;
        pResource = other.pResource;
        return *this;
    }
    bool Equals(const ResourceHandle &other) const { return HType == other.HType && pResource == other.pResource; }
    bool IsNull() const { return HType == RH_Pointer && !pResource; }
    bool IsIndex() const { return HType == RH_Index; }
    unsigned GetBindIndex() const { return BindIndex; }
    Resource *GetResourcePtr() const { return HType == RH_Pointer ? pResource : 0; }
    Resource *GetResource(const ResourceBinding *) const;
    Resource *GetResourceAndBinding(ResourceBinding *, ResourceBinding **) const;
protected:
    ResourceHandle::HandleType HType;
    union {
        unsigned BindIndex;
        Resource *pResource;
    };
};

// A handle of a resource of one type: the resource, or its number in the ResourceBinding of the movie.
template <class T>
class ResourcePtr : public ResourceHandle {
public:
    ResourcePtr() { }
    ResourcePtr(T *resource) : ResourceHandle(resource) { }
    ResourcePtr(const ResourcePtr<T> &other) : ResourceHandle(other) { }

    ResourcePtr<T> &operator=(const ResourcePtr<T> &other) {
        ResourceHandle::operator=(other);
        return *this;
    }

    ResourcePtr<T> &operator=(T *resource) {
        if (resource)
            resource->AddRef();
        if (HType == RH_Pointer && pResource)
            pResource->Release();
        HType = RH_Pointer;
        pResource = resource;
        return *this;
    }

    bool operator==(const ResourcePtr<T> &other) const { return Equals(other); }
    bool operator!=(const ResourcePtr<T> &other) const { return !Equals(other); }

    void SetFromHandle(const ResourceHandle &other) { ResourceHandle::operator=(other); }
};

struct ResourceBindData {
    ResourceBindData(const ResourceBindData &other) : pResource(other.pResource), pBinding(other.pBinding) { }
    ResourceBindData() : pBinding(0) { }
    ResourceBindData &operator=(const ResourceBindData &other) {
        pResource = other.pResource;
        pBinding = other.pBinding;
        return *this;
    }
    Ptr<Resource> pResource;
    ResourceBinding *pBinding;
};

class ResourceBinding {
public:
    ResourceBinding(MemoryHeap *);
    ~ResourceBinding();
    void Destroy();
    void SetOwnerDefImpl(MovieDefImpl *defImpl) {
        Lock::Locker lock(&ResourceLock);
        pOwnerDefImpl = defImpl;
    }
    MovieDefImpl *GetOwnerDefImpl() const { return pOwnerDefImpl; }
    MovieDefImpl *GetOwnerDefImplAddRef() const;
    void SetBindData(unsigned, const ResourceBindData &);
    void GetResourceData_Locked(ResourceBindData *, unsigned) const;
    ResourceBindData GetResourceData(const ResourceHandle &handle) {
        ResourceBindData data;
        if (handle.IsIndex())
            GetResourceData(&data, handle.GetBindIndex());
        else {
            data.pBinding = this;
            data.pResource = handle.GetResourcePtr();
        }
        return data;
    }
    void GetResourceData(ResourceBindData *pdata, unsigned index) const {
        if (Frozen && index < ResourceCount)
            *pdata = pResources[index];
        else
            GetResourceData_Locked(pdata, index);
    }
    template <class T>
    T *operator[](const ResourcePtr<T> &handle) const { return static_cast<T *>(handle.GetResource(this)); }

    unsigned GetResourceCount() const { return ResourceCount; }
    void Freeze() { Frozen = true; }
private:
    MemoryHeap *pHeap;
    volatile unsigned ResourceCount;
    ResourceBindData *volatile pResources;
    Lock ResourceLock;
    volatile bool Frozen;
    union {
        Resource *pOwnerDefRes;
        MovieDefImpl *pOwnerDefImpl;
    };
};

inline Resource *ResourceHandle::GetResource(const ResourceBinding *pbinding) const {
    if (HType == RH_Pointer)
        return pResource;
    ResourceBindData data;
    pbinding->GetResourceData(&data, BindIndex);
    return data.pResource;
}

inline Resource *ResourceHandle::GetResourceAndBinding(ResourceBinding *pbinding, ResourceBinding **presultBinding) const {
    if (HType == RH_Pointer) {
        *presultBinding = pbinding;
        return pResource;
    }
    ResourceBindData data;
    pbinding->GetResourceData(&data, BindIndex);
    *presultBinding = data.pBinding;
    return data.pResource;
}

class ResourceData {
public:
    class DataInterface {
    public:
        virtual ~DataInterface() { }
        virtual void AddRef(void *hdata) { static_cast<RefCountImpl *>(hdata)->AddRef(); }
        virtual void Release(void *hdata) { static_cast<RefCountImpl *>(hdata)->Release(); }
        virtual bool CreateResource(void *, ResourceBindData *, LoadStates *, MemoryHeap *) const = 0;
    };
    typedef void *DataHandle;
    ResourceData(const ResourceData &src) : pInterface(src.pInterface), hData(src.hData) {
        if (pInterface)
            pInterface->AddRef(hData);
    }
    ResourceData(DataInterface *pinterface, void *hdata) {
        if (pinterface)
            pinterface->AddRef(hdata);
        pInterface = pinterface;
        hData = hdata;
    }
    ResourceData() : pInterface(0), hData(0) { }
    ~ResourceData() {
        if (pInterface)
            pInterface->Release(hData);
    }
    ResourceData &operator=(const ResourceData &src) {
        if (src.pInterface)
            src.pInterface->AddRef(src.hData);
        if (pInterface)
            pInterface->Release(hData);
        pInterface = src.pInterface;
        hData = src.hData;
        return *this;
    }
    bool IsValid() const { return pInterface != 0; }
    ResourceData::DataInterface *GetDataInterface() const { return pInterface; }
    void *GetData() const { return hData; }
    bool CreateResource(ResourceBindData *pdata, LoadStates *pls, MemoryHeap *pbindHeap) const {
        return pInterface ? pInterface->CreateResource(hData, pdata, pls, pbindHeap) : false;
    }
protected:
    ResourceData::DataInterface *pInterface;
    void *hData;
};

}  // namespace GFx

}  // namespace Scaleform
