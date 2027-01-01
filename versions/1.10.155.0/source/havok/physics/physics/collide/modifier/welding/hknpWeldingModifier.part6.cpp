#include "f4_common.h"
#include <windows.h>
#include "hknpSolverInfo.h"
#include <Windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x141781f70
// hkDeallocateStack<hknpWeldingUtil::ManifoldData>   hkmemoryrouter.h:385
namespace f4m_141781f80 {
struct hkLifoAllocator_141781f80;
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141781f80* self, void* p, int numBytes);

struct hkLifoAllocator_141781f80 {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;


    void fastBlockFree(char* p, int numBytes) {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && p + rounded == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
            return;
        }
        hkLifoAllocator_slowBlockFree(this, p, rounded);
    }
};

struct hkLifoAllocator_141781f80;
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141781f80* self, void* p, int numBytes);  // src: reasoned

extern DWORD hkMemoryRouter_s_memoryRouter;  // src: reasoned

struct hkbGeneratorOutput_141781f80 { char d[80]; };

// src: PC_PDB_2019 0x141781f80
void hkDeallocateStack_f(hkbGeneratorOutput_141781f80* ptr, int n) {
    int bytes = (n * 80 + 127) & ~127;
    hkLifoAllocator_141781f80* stack = (hkLifoAllocator_141781f80*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    stack->fastBlockFree((char*)ptr, bytes);
}
}   // namespace f4m_141781f80

// @f4 0x141781ff0
// hkLocalBuffer<hknpWeldingUtil::ManifoldData>::hkLocalBuffer<hknpWeldingUtil::ManifoldData>   hklocalbuffer.h:69
namespace f4m_141782000 {
// src: PC_PDB_2019 0x141782000

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern int hkMemoryRouter_s_memoryRouter;

class ManifoldData {
public:
    char m_pad[80];
};

class LocalBuffer;

class hkLifoAllocator {
public:
    char m_pad[0x10];
    int m_maxSize;
    char* m_current;
    char* m_end;

protected:
    void* allocateFromNewSlab(int nbytes);

    friend void* hkLocalBuffer_ctor(LocalBuffer* self, int capacity, char const* what);
};

class LocalBuffer {
public:
    ManifoldData* m_data;
    int m_size;
};

void* hkLocalBuffer_ctor(LocalBuffer* self, int capacity, char const* what) {
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = capacity * static_cast<int>(sizeof(ManifoldData));
    int aligned = (bytes + 0x7f) & ~0x7f;
    char* pointer = allocator->m_current;
    char* newPointer = pointer + aligned;
    ManifoldData* data;
    if (aligned > allocator->m_maxSize || newPointer > allocator->m_end) {
        data = static_cast<ManifoldData*>(allocator->allocateFromNewSlab(aligned));
    } else {
        allocator->m_current = newPointer;
        data = reinterpret_cast<ManifoldData*>(pointer);
    }
    self->m_data = data;
    self->m_size = capacity;
    return self;
}
}   // namespace f4m_141782000

// @f4 0x141782080
// hkLocalBuffer<hknpWeldingUtil::ManifoldData>::~hkLocalBuffer<hknpWeldingUtil::ManifoldData>   hklocalbuffer.h:76
namespace f4m_141782090 {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);

public:
    void blockFree(void* p, int numBytes)
    {
        int alignedSize = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize &&
            static_cast<char*>(p) + alignedSize == m_cur &&
            m_firstNonLifoEnd != p)
            m_cur = static_cast<char*>(p);
        else
            slowBlockFree(p, alignedSize);
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    ~hkLocalBuffer();
};

namespace hknpWeldingUtil
{
    class ManifoldData
    {
        char data[80];
    };
}

// src: PC_PDB_2019 0x141782090
template <>
hkLocalBuffer<hknpWeldingUtil::ManifoldData>::~hkLocalBuffer()
{
    int numBytes = (m_size * static_cast<int>(sizeof(hknpWeldingUtil::ManifoldData)) + 127) & ~127;
    hknpWeldingUtil::ManifoldData* p = m_data;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator->blockFree(p, numBytes);
}
}   // namespace f4m_141782090
