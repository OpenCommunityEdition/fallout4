#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <type_traits>
#include <new>
#include <stdint.h>

// @f4 0x14284ba90
// NiTArray<NiPointer<NiNode>,NiTNewInterface<NiPointer<NiNode> > >::AddFirstEmpty   nitarray.inl:209
namespace f4m_14284baa0 {
// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class NiNode : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) : object(p)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    bool operator==(const NiPointer& other) const { return object == other.object; }
    bool operator!=(const NiPointer& other) const { return object != other.object; }

    NiPointer& operator=(const NiPointer& other)
    {
        T* old = object;
        T* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other) {
            if (other) {
                other->IncRefCount();
            }
            object = other;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

// Gamebryo's array allocator that uses new and delete.  src: PC_PDB_2019 (class name)
template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int count);
    static void Deallocate(T* block);
};

// Gamebryo's growable array.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 NiTArray)
template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetSize(unsigned int maxSize);
    void SetAt(unsigned int index, const T& element);
    unsigned int AddFirstEmpty(const T& element);
    T RemoveAt(unsigned int index);

    T* base;               // +08
    uint16_t maxSize;      // +10
    uint16_t size;         // +12 (one past the last used slot)
    uint16_t emptyCount;   // +14 (used slots)
    uint16_t growBy;       // +16
};

// Puts the element in the first empty slot, or at the end (growing the block); returns its index.
// src: PC_PDB_2019 0x14284baa0
template <>
unsigned int NiTArray<NiPointer<NiNode>, NiTNewInterface<NiPointer<NiNode> > >::AddFirstEmpty(const NiPointer<NiNode>& element)
{
    if (element == NiPointer<NiNode>(0)) {
        return 0xffffffff;
    }
    for (uint16_t i = 0; i < size; i++) {
        if (base[i] == NiPointer<NiNode>(0)) {
            base[i] = element;
            emptyCount++;
            return i;
        }
    }
    unsigned int index = size;
    if (index >= maxSize) {
        SetSize(index + growBy);
    }
    SetAt(index, element);
    return index;
}
}   // namespace f4m_14284baa0

// @f4 0x14284bdb0
// NiTNewInterface<NiPointer<NiNode> >::Deallocate   nitcollection.h:42
namespace f4m_14284bdc0 {
struct RefCounted {
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t field_08;
};

struct ArrayHeader {
    int count;
    int field_04;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases every reference held in a counted array of objects and frees the array block.
void NiTNewInterface_Deallocate(RefCounted** items)
{
    if (items) {
        ArrayHeader* header = reinterpret_cast<ArrayHeader*>(items) - 1;
        int count = header->count;
        RefCounted** cursor = items + count;
        while (--count >= 0) {
            RefCounted* object = *--cursor;
            if (object) {
                uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&object->field_08));
                if (newRefCount == 0)
                    object->DeleteThis();
            }
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, header, false);
    }
}
}   // namespace f4m_14284bdc0

// @f4 0x14284c400
// NiTArray<NiPointer<NiNode>,NiTNewInterface<NiPointer<NiNode> > >::SetAt   nitarray.inl:151
namespace f4m_14284c410 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	long DecRefCount() { long c = _InterlockedDecrement(&m_uiRefCount); if (c == 0) DeleteThis(); return c; }
	volatile long m_uiRefCount;  // 08
};

class NiNode : public NiRefObject
{
};

template <class T> class NiPointer
{
public:
	T* m_pObject;

	bool operator==(const NiPointer& p) const { return m_pObject == p.m_pObject; }
	bool operator!=(const NiPointer& p) const { return m_pObject != p.m_pObject; }
	NiPointer& operator=(const NiPointer& p)
	{
		T* old = m_pObject;
		T* next = p.m_pObject;
		if (old != next) {
			if (next)
				_InterlockedIncrement(&next->m_uiRefCount);
			m_pObject = next;
			if (old)
				old->DecRefCount();
		}
		return *this;
	}
};

extern "C" {
	extern unsigned int DAT_1467231a0;
	extern NiPointer<NiNode> DAT_146723198;
	void SetAt_2_destroy_tcmp();
	int atexit_f(void (*)());
}

class NiTArrayNiNode
{
public:
	void* vtable;
	NiPointer<NiNode>* m_pBase;
	unsigned short m_usMaxSize;
	unsigned short m_usSize;
	unsigned short m_usESize;
	unsigned short m_usGrowBy;

	void SetAt(unsigned int uiIndex, const NiPointer<NiNode>& element);
};

// src: PC_PDB_2019 0x14284c410
void NiTArrayNiNode::SetAt(unsigned int uiIndex, const NiPointer<NiNode>& element)
{
	if (!(DAT_1467231a0 & 1)) {
		DAT_1467231a0 |= 1;
		DAT_146723198.m_pObject = 0;
		atexit_f(SetAt_2_destroy_tcmp);
	}
	if (uiIndex >= m_usSize) {
		m_usSize = (unsigned short)(uiIndex + 1);
		if (element != DAT_146723198)
			++m_usESize;
	} else if (element != DAT_146723198) {
		if (m_pBase[uiIndex] == DAT_146723198)
			++m_usESize;
	} else if (m_pBase[uiIndex] != DAT_146723198) {
		--m_usESize;
	}
	m_pBase[uiIndex] = element;
}
}   // namespace f4m_14284c410

// @f4 0x14284c4d0
// NiTArray<NiPointer<NiNode>,NiTNewInterface<NiPointer<NiNode> > >::SetAtGrow   nitarray.inl:189
namespace f4m_14284c4e0 {
struct StringArray
{
    virtual ~StringArray();
    char** data;
    unsigned short capacity, size, occupied, growth;
    void NiTArray_SetSize(unsigned int capacity);
    void NiTArray_SetAt(unsigned int index, char* const& element);
    unsigned int NiTArray_SetAtGrow(unsigned int index, char* const& element);
};

// src: New Vegas growable array reference.
unsigned int StringArray::NiTArray_SetAtGrow(unsigned int index, char* const& element)
{
    if (index >= capacity)
        NiTArray_SetSize(index + growth);
    NiTArray_SetAt(index, element);
    return index;
}
}   // namespace f4m_14284c4e0
