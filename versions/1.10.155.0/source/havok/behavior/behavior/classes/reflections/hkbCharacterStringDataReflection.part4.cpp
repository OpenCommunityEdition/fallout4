#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x1419b4550
// hkArrayUtil::destruct<hkbCharacterStringData::FileNameMeshNamePair>   hkarrayutil.inl:66
namespace f4m_1419b4560 {
class hkStringPtr
{
public:
    ~hkStringPtr() throw();
    const char* m_stringAndFlag;
};

struct hkbCharacterStringData
{
    struct FileNameMeshNamePair
    {
        hkStringPtr m_fileName;
        hkStringPtr m_meshName;
    };
};

namespace hkTrait
{
    template <int B>
    struct TraitBool
    {
    };
}

struct hkArrayUtil
{
    template <typename T>
    static void destruct(T* t, int n, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x1419b4560
template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
    for (int i = n - 1; i >= 0; --i)
        t[i].~T();
}

template void hkArrayUtil::destruct<hkbCharacterStringData::FileNameMeshNamePair>(hkbCharacterStringData::FileNameMeshNamePair*, int, hkTrait::TraitBool<0>);
}   // namespace f4m_1419b4560

// @f4 0x1419b4910
// hkbCharacterStringData::FileNameMeshNamePair::~FileNameMeshNamePair
namespace f4m_1419b4920 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_dtor(void*);

void hkbCharacterStringData_FileNameMeshNamePair_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m8);
    hkStringPtr_dtor(apArg1);
}
}   // namespace f4m_1419b4920

// @f4 0x1419b4ea0
// hkbCharacterStringData::FileNameMeshNamePair::operator delete   hkbcharacterstringdata.h:35
namespace f4m_1419b4eb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkbCharacterStringData_FileNameMeshNamePair_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1419b4eb0

// @f4 0x1419b4ee0
// hkbCharacterStringData::operator delete   hkbcharacterstringdata.h:27
namespace f4m_1419b4ef0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbCharacterStringData_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419b4ef0

// @f4 0x1419b4f30
// hkbCharacterStringData::FileNameMeshNamePair::`scalar deleting destructor'
namespace f4m_1419b4f40 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkStringPtr_dtor(void* object);

struct ThreadContext_1419b4f40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* allocator;
};

struct AllocatorDispatch_1419b4f40
{
    virtual void unk00();
    virtual void unk08();
    virtual void release(void* object, uint32_t flags);
};

void* hkbCharacterStringData_FileNameMeshNamePair_scalar_deleting_destructor(void* object, uint32_t flags)
{
    hkStringPtr_dtor((char*)object + 8);
    hkStringPtr_dtor(object);

    if ((flags & 1) != 0 && object != 0)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadContext_1419b4f40* context = (ThreadContext_1419b4f40*)tls;
        AllocatorDispatch_1419b4f40* dispatch = (AllocatorDispatch_1419b4f40*)context->allocator;
        void** vtable = *(void***)dispatch;
        ((void (*)(void*, void*, uint32_t))vtable[2])(dispatch, object, 0x10);
    }

    return object;
}
}   // namespace f4m_1419b4f40
