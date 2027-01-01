#include "f4_common.h"
#include "havok_base.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141a85d40
// hkLocalBuffer<hkVector2f>::hkLocalBuffer<hkVector2f>   hklocalbuffer.h:69
namespace f4m_141a85d50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter TLS slot
class hkLifoAllocator {
public:
    virtual ~hkLifoAllocator();
    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        void* p = m_cur;
        void* nextPtr = static_cast<char*>(p) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return p;
        }
        return allocateFromNewSlab(numBytes);
    }
protected:
    void* allocateFromNewSlab(int numBytes);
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
inline T* hkAllocateStack(int n, const char* what) {
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * static_cast<int>(sizeof(T)) + 127) & ~127));
}
class hkVector2f { public: float x, y; };
template <typename T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int capacity, const char* what = 0);
    T* m_storage;     // 00
    int m_capacity;   // 08
};

// src: PC_PDB_2019 0x141a85d50
template <>
hkLocalBuffer<hkVector2f>::hkLocalBuffer(int capacity, const char* what) : m_storage(hkAllocateStack<hkVector2f>(capacity, what)), m_capacity(capacity) {}
}   // namespace f4m_141a85d50

// @f4 0x141a85e30
// hkLocalBuffer<hkVector2f>::~hkLocalBuffer<hkVector2f>   hklocalbuffer.h:76
namespace f4m_141a85e40 {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x141a85e40
extern unsigned int hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char m_pad2[8];
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct Elem_141a85e40
{
	char m_pad[8];
};

template <typename T>
class hkLocalBuffer
{
public:
	T* m_pData;
	int m_iSize;

	~hkLocalBuffer()
	{
		hkLifoAllocator::free(m_pData, m_iSize * (int)sizeof(T));
	}
};

template class hkLocalBuffer<Elem_141a85e40>;
}   // namespace f4m_141a85e40
