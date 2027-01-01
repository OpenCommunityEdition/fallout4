#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141ef7ea0
// hkMemoryResourceHandle::removeExternalLink   hkresourcehandle.cpp:78
namespace f4m_141ef7eb0 {
// hkMemoryResourceHandle::removeExternalLink  // src: PC_PDB_2019 0x141ef7eb0
// Drops the external link whose member name is memberName from the reference list.

struct hkStringPtr  // src: PDB 1.10.155
{
    const char* m_stringAndFlag;   // 0x00, low bit is a storage flag

    ~hkStringPtr();
    const char* cString() const { return (const char*)((uintptr_t)m_stringAndFlag & ~(uintptr_t)1); }
};

namespace hkString  // src: PDB 1.10.155
{
    int strCmp(const char* a, const char* b);
}

namespace hkMemUtil  // src: PDB 1.10.155
{
    template <unsigned int NBYTES> struct TypeFromAlign;
    template <> struct TypeFromAlign<4> { typedef __int32 type; };
    template <> struct TypeFromAlign<8> { typedef __int64 type; };

    // Copies one array element as ELEMENT_SIZE / sizeof(CopyType) aligned words.
    template <unsigned int ELEMENT_SIZE, unsigned int ELEMENT_ALIGN>
    inline void memCpyOneAligned(void* dst, const void* src)
    {
        typedef typename TypeFromAlign<ELEMENT_ALIGN>::type CopyType;
        unsigned int i = 0;
        do
        {
            ((CopyType*)dst)[i] = ((const CopyType*)src)[i];
        } while (++i < ELEMENT_SIZE / sizeof(CopyType));
    }
}

struct hkMemoryResourceHandle  // src: PDB 1.10.155
{
    struct ExternalLink
    {
        hkStringPtr m_memberName;   // 0x00
        hkStringPtr m_externalId;   // 0x08
    };

    struct LinkArray
    {
        ExternalLink* m_data;       // 0x00
        int m_size;                 // 0x08
        int m_capacityAndFlags;     // 0x0c

        void removeAt(int index)
        {
            m_data[index].~ExternalLink();
            --m_size;
            if (m_size != index)
            {
                hkMemUtil::memCpyOneAligned<sizeof(ExternalLink), 8>(m_data + index, m_data + m_size);
            }
        }
    };

    char m_resourceBase[0x08];      // 0x00 rest of hkResourceHandle
    void* m_variant;                // 0x10 hkRefVariant
    hkStringPtr m_name;             // 0x18
    LinkArray m_references;         // 0x20

    virtual void removeExternalLink(char const* memberName);
};

void hkMemoryResourceHandle::removeExternalLink(char const* memberName)
{
    for (int index = 0; index < m_references.m_size; ++index)
    {
        if (hkString::strCmp(m_references.m_data[index].m_memberName.cString(), memberName) == 0)
        {
            m_references.removeAt(index);
            return;
        }
    }
}
}   // namespace f4m_141ef7eb0

// @f4 0x141ef8300
// hkMemoryResourceContainer::hkMemoryResourceContainer   hkresourcehandle.cpp:252
namespace f4m_141ef8310 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);

private:
    const char* m_string;
};

class hkMemoryResourceContainer;

class hkResourceContainer
{
public:
    virtual ~hkResourceContainer();
    unsigned long long m_unknown08;
};

class hkMemoryResourceContainer : public hkResourceContainer
{
public:
    hkMemoryResourceContainer(hkFinishLoadedObjectFlag flag);

    hkStringPtr m_name;
    hkMemoryResourceContainer* m_parent;
    hkArray<unsigned long long> m_resourceHandles;
    hkArray<hkMemoryResourceContainer*> m_children;
};

// src: PC_PDB_2019 0x141ef8310
hkMemoryResourceContainer::hkMemoryResourceContainer(hkFinishLoadedObjectFlag flag)
    : m_name(flag)
{
    if (flag.m_finishing)
    {
        for (int i = 0; i < m_children.m_size; ++i)
        {
            m_children.m_data[i]->m_parent = this;
        }
    }
}
}   // namespace f4m_141ef8310

// @f4 0x141ef8a10
// hkMemoryResourceContainer::createContainer   hkresourcehandle.cpp:341
namespace f4m_141ef8a20 {
// hkMemoryResourceContainer::createContainer
// src: PDB 1.10.155 0x141ef8a20


extern unsigned long hkMemoryRouter_s_memoryRouter;
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hkMemoryResourceContainer : public hkReferencedObject
{
    public:
        hkMemoryResourceContainer(const char* name);

        // The class vtable slots above the lookup used below.
        virtual void* getResource(const char* name);
        virtual void addResource(const char* name, void* resource);
        virtual void removeResource(const char* name);
        virtual int getResourceCount() const;
        virtual const char* getName() const;
        virtual void setName(const char* name);
        virtual void* getResourceByIndex(int index);
        virtual void clearResources();
        virtual hkReferencedObject* getParent() const;
        virtual void setParent(hkMemoryResourceContainer* parent);

        virtual hkMemoryResourceContainer* findChild(const char* name, int flags);

        hkMemoryResourceContainer* createContainer(const char* name);

        struct ChildList
        {
            hkRefPtr<hkMemoryResourceContainer>* m_data;
            int m_size;
            int m_capacityAndFlags;
        };

    protected:
        const char* m_name;                     // 0x10
        hkMemoryResourceContainer* m_parent;    // 0x18
        void* m_resource;                       // 0x20
        void* m_userData;                       // 0x28
        ChildList m_children;                   // 0x30
};

static __forceinline void appendChild(hkMemoryResourceContainer::ChildList& list,
                                      const hkRefPtr<hkMemoryResourceContainer>& ref)
{
    if (list.m_size == (list.m_capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, &list, sizeof(hkRefPtr<hkMemoryResourceContainer>));

    hkRefPtr<hkMemoryResourceContainer>* slot = list.m_data + list.m_size;
    if (slot)
        new (slot) hkRefPtr<hkMemoryResourceContainer>(ref);
    ++list.m_size;
}

hkMemoryResourceContainer* hkMemoryResourceContainer::createContainer(const char* name)
{
    hkMemoryResourceContainer* existing = findChild(name, 0);
    if (existing)
        return existing;

    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    void* memory = router->heap().blockAlloc(sizeof(hkMemoryResourceContainer));
    hkMemoryResourceContainer* container =
        memory ? new (memory) hkMemoryResourceContainer(name) : 0;

    appendChild(m_children, container);

    container->m_parent = this;
    container->removeReference();
    return container;
}
}   // namespace f4m_141ef8a20

// @f4 0x141ef8cc0
// hkMemoryResourceContainer::parentTo   hkresourcehandle.cpp:399
namespace f4m_141ef8cd0 {
// hkResourceBase, hkResourceContainer, hkMemoryResourceContainer: // src: PDB 1.10.155
class hkResourceHandle;
class hkResourceMap;

class hkResourceBase : public hkReferencedObject {
public:
    enum Type {
        TYPE_RESOURCE,
        TYPE_CONTAINER
    };

    virtual Type getType() const = 0;
    virtual const char* getName(hkStringBuf& buffer) const = 0;
};

class hkMemoryResourceHandle : public hkResourceBase {};

class hkResourceContainer : public hkResourceBase {
public:
    virtual hkResourceHandle* createResource(const char* name, void* object, const hkClass* klass) = 0;
    virtual void destroyResource(hkResourceHandle* handle) = 0;
    virtual int getNumResources() = 0;
    virtual hkResourceHandle* findResourceByName(const char* resourceName, const hkClass* klass = 0, const hkResourceHandle* prevObject = 0) const = 0;
    virtual hkResourceContainer* getParent() = 0;
    virtual hkResourceContainer* createContainer(const char* name) = 0;
    virtual void destroyContainer(hkResourceContainer* container) = 0;
    virtual int getNumContainers() = 0;
    virtual hkResourceContainer* findContainerByName(const char* containerName, const hkResourceContainer* prevContainer = 0) const = 0;
    virtual hkResult parentTo(hkResourceContainer* newParent) = 0;
    virtual void tryToResolveLinks(hkResourceMap& resourceMap) = 0;
};

class hkMemoryResourceContainer : public hkResourceContainer {
public:
    virtual hkResult parentTo(hkResourceContainer* newParent);

protected:
    hkStringPtr m_name;
    hkMemoryResourceContainer* m_parent;
    hkArray<hkRefPtr<hkMemoryResourceHandle>, hkContainerHeapAllocator> m_resourceHandles;
    hkArray<hkRefPtr<hkMemoryResourceContainer>, hkContainerHeapAllocator> m_children;
};

// hkError::messageWarning is not yet bound in the shared symbol map.
extern int __cdecl hkError_messageWarning(int id, const char* description, const char* file, int line);

// src: PC_PDB_2019 0x141ef8cd0
hkResult hkMemoryResourceContainer::parentTo(hkResourceContainer* newParent)
{
    for (hkResourceContainer* parent = newParent; parent != 0; parent = parent->getParent()) {
        if (parent == this) {
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << "Cannot parent '" << m_name << "' to '"
                     << static_cast<hkMemoryResourceContainer*>(newParent)->m_name
                     << "' as this would create a circular dependency ";
                hkError_messageWarning(0xabba4554, assertBuf, "ResourceDatabase\\hkResourceHandle.cpp", 408);
            }
            return HK_FAILURE;
        }
    }

    addReference();
    int childIdx = m_parent->m_children.indexOf(this);
    m_parent->m_children.removeAtAndCopy(childIdx);

    hkMemoryResourceContainer* newParentMem = static_cast<hkMemoryResourceContainer*>(newParent);
    newParentMem->m_children.pushBack(this);
    m_parent = newParentMem;
    removeReference();

    return HK_SUCCESS;
}
}   // namespace f4m_141ef8cd0

// @f4 0x141ef90b0
// hkContainerResourceMap::hkContainerResourceMap   hkresourcehandle.cpp:430
namespace f4m_141ef90c0 {
// src: PC_PDB_2019 0x141ef90c0
extern "C" void* hkContainerTempAllocator_s_alloc[];
extern "C" void* hkContainerHeapAllocator_s_alloc[];

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

template <typename K, typename V>
class hkCachedHashMap {
public:
    unsigned long long m_fields[3];
    hkCachedHashMap(K ops);
    void insert(unsigned long long key, unsigned long long val);
};

struct hkStringBuf;

class hkResourceHandle {
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual const char* getName(hkStringBuf& buf) const = 0;
};

template <typename T, typename Alloc = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags((int)0x80000000) {}
    __forceinline ~hkArray() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

struct hkStringBuf {
    char* m_string;
    int m_length;
    int m_capacityAndFlags;
    char m_storage[128];

    hkStringBuf() {
        m_capacityAndFlags = (int)0x80000080;
        m_string = m_storage;
        m_length = 1;
        m_storage[0] = 0;
    }
    __forceinline ~hkStringBuf() {
        m_length = 0;
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerTempAllocator_s_alloc)->bufFree(
                m_string, m_capacityAndFlags & 0x3fffffff);
        }
    }
};

class hkResourceContainer {
public:
    void findAllResourceRecursively(hkArray<hkResourceHandle*, hkContainerHeapAllocator>& out);
};

class hkContainerResourceMap {
public:
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;

    hkContainerResourceMap(hkResourceContainer* container);
    virtual ~hkContainerResourceMap() {}
};

hkContainerResourceMap::hkContainerResourceMap(hkResourceContainer* container)
    : m_map(hkStringMapOperations()) {
    hkArray<hkResourceHandle*> handles;
    container->findAllResourceRecursively(handles);
    for (int i = 0; i < handles.m_size; ++i) {
        hkResourceHandle* h = handles.m_data[i];
        hkStringBuf buf;
        const char* name = h->getName(buf);
        m_map.insert((unsigned long long)name, (unsigned long long)h);
    }
}
}   // namespace f4m_141ef90c0
