#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x14175b3a0
// _printStackTrace   hkmultithreadcheck.cpp:46
namespace f4m_14175b3b0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T, typename Allocator>
class hkArray {
public:
    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, int N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    T m_storage[N];
};
class hkStringBuf {
public:
    hkStringBuf(const char* s);
    int indexOf(const char* s, int startIndex = 0, int endIndex = 0x7fffffff) const;
    int lastIndexOf(const char* s, int startIndex = 0, int endIndex = 0x7fffffff) const;
    void chompStart(int n);
    hkStringBuf& operator+=(const char* other);
    const char* cString() const { return m_string.m_data; }
    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};
extern const char DAT_142c4bc50[];   // path separator string
void _printStackTrace(const char* text, void* context);

// src: PC_PDB_2019 0x14175b3b0
void _printStackTrace(const char* text, void* context) {
    hkStringBuf& out = *static_cast<hkStringBuf*>(context);
    hkStringBuf s(text);
    if (s.indexOf("Cannot find symbol") == -1) {
        int i = s.lastIndexOf(DAT_142c4bc50);
        if (i != -1)
            s.chompStart(i + 1);
        out += s.cString();
    }
}
}   // namespace f4m_14175b3b0
