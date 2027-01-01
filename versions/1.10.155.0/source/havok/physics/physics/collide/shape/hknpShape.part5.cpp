#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <windows.h>

// @f4 0x1414d96c0
// hkAllocateStack<hknpShape::SdfContactPoint>   hkmemoryrouter.h:372
namespace f4m_1414d96d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter TLS slot
class hkLifoAllocator {
public:
    virtual ~hkLifoAllocator();
    void fastBlockFree(void* p, int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (static_cast<char*>(p) + numBytes == m_cur) && (m_firstNonLifoEnd != p))
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        void* cur = m_cur;
        void* next = static_cast<char*>(cur) + numBytes;
        if (numBytes <= m_slabSize && next <= m_end) {
            m_cur = next;
            return cur;
        }
        return allocateFromNewSlab(numBytes);
    }
protected:
    void slowBlockFree(void* p, int numBytes);
    void* allocateFromNewSlab(int nbytes);
public:
    void* m_impl;              // 08
    int m_slabSize;            // 10
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;
};
template <typename T>
T* hkAllocateStack(int n, const char* what = 0) {
    (void)what;
    hkLifoAllocator& a = hkMemoryRouter::getInstance().stack();
    return static_cast<T*>(a.fastBlockAlloc((n * static_cast<int>(sizeof(T)) + 127) & ~127));
}
class hknpShape { public: struct SdfContactPoint { float m_position[4]; float m_normal[4]; float m_distance; int m_vertexId; int m_shapeKey; int m_pad[1]; float m_extra[4]; }; };
typedef hknpShape::SdfContactPoint SdfCP;

// src: PC_PDB_2019 0x1414d96d0
template SdfCP* hkAllocateStack<SdfCP>(int n, const char* what);
}   // namespace f4m_1414d96d0

// @f4 0x1414d9710
// hkDeallocateStack<hknpShape::SdfContactPoint>   hkmemoryrouter.h:385
namespace f4m_1414d9720 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void hkLifoAllocator_slowBlockFree(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree

struct hkLifoAllocator {
    void* vtable;              // 00
    void* m_impl;              // 08
    int m_slabSize;            // 10
    char unk14[4];
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            hkLifoAllocator_slowBlockFree(this, p, numBytes);
        }
    }
};

struct Element_1414d9720 {
    char bytes[0x40];
};

// src: PC_PDB_2019 0x1414d9720 (hkDeallocateStack<hknpShape::SdfContactPoint>)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void hkDeallocateStack_f(Element_1414d9720* ptr, int n)
{
    int numBytes = (n * (int)sizeof(Element_1414d9720) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(ptr, numBytes);
}
}   // namespace f4m_1414d9720

// @f4 0x1414d9830
// hkRefCountedProperties::operator delete   hkrefcountedproperties.h:24
namespace f4m_1414d9840 {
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

void hkRefCountedProperties_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1414d9840

// @f4 0x1414d9870
// hknpShapeMassProperties::operator delete   hknpshape.h:560
namespace f4m_1414d9880 {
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

void hknpShapeMassProperties_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1414d9880
