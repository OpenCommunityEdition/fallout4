#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>

// @f4 0x141deb2d0
// hkArray<hkbBehaviorInfo::IdToNamePair,hkContainerHeapAllocator>::~hkArray<hkbBehaviorInfo::IdToNamePair,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141deb2e0 {
// src: PC_PDB_2019 0x141deb2e0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct Elem_141deb2e0
{
	hkStringPtr m_name;
	hkStringPtr m_value;
	char m_tail[8];

	~Elem_141deb2e0() {}
};

template <typename T, typename A>
class hkArray_141deb2e0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray_141deb2e0();
};

// src: PC_PDB_2019 0x141deb2e0
template <typename T, typename A>
hkArray_141deb2e0<T, A>::~hkArray_141deb2e0()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray_141deb2e0<Elem_141deb2e0, hkContainerHeapAllocator>::~hkArray_141deb2e0();
}   // namespace f4m_141deb2e0

// @f4 0x141ded430
// hkArrayBase<hkbBehaviorInfo::IdToNamePair>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141ded440 {
class hkStringPtr { public: ~hkStringPtr(); const char* m_stringAndFlag; };

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    static __forceinline void destruct(T* p, int n) {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void clearAndDeallocate();
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
struct hkbBehaviorInfo { struct IdToNamePair { hkStringPtr m_behaviorName; hkStringPtr m_nodeName; int16_t m_toolType; int16_t m_id; }; };

// src: PC_PDB_2019 0x141ded440
template <>
void hkArrayBase<hkbBehaviorInfo::IdToNamePair>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    destruct(m_data, m_size);
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, getCapacity() * sizeof(hkbBehaviorInfo::IdToNamePair));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141ded440

// @f4 0x141ded660
// hkArrayBase<hkbBehaviorInfo::IdToNamePair>::clear   hkarray.inl:90
namespace f4m_141ded670 {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141ded670
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkbBehaviorInfo { struct IdToNamePair
{
    hkStringPtr m_string00;
    hkStringPtr m_string08;
    uint64_t unk10;
};
} 

template void hkArrayBase<hkbBehaviorInfo::IdToNamePair>::clear();
}   // namespace f4m_141ded670

// @f4 0x141ded820
// hkArray<hkbBehaviorInfo::IdToNamePair,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141ded830 {
// src: PC_PDB_2019 0x141ded830
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct Elem_141ded830
{
	hkStringPtr m_name;
	hkStringPtr m_value;
	char m_tail[8];

	~Elem_141ded830() {}
};

template <typename T, typename A>
class hkArray_141ded830
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141ded830
template <typename T, typename A>
void hkArray_141ded830<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template void hkArray_141ded830<Elem_141ded830, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141ded830
