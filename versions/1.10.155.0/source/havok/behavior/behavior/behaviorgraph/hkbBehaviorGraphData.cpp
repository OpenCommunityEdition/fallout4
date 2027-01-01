#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1419af860
// hkbBehaviorGraphData::setStringData   hkbbehaviorgraphdata.cpp:26
namespace f4m_1419af870 {
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class __declspec(novtable) hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld + 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
        }
    }
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable long m_refCountWord;
        struct { uint16_t m_referenceCount; uint16_t m_memSizeAndFlags; };
    };
};
template <class T>
class hkRefPtr {
public:
    __forceinline hkRefPtr& operator=(T* e) {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    T* m_pntr;
};
class hkbBehaviorGraphStringData : public hkReferencedObject {};
class hkbBehaviorGraphData {
public:
    void setStringData(hkbBehaviorGraphStringData* stringData);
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
    uint64_t unk58;
    uint64_t unk60;
    hkRefPtr<hkbBehaviorGraphStringData> m_stringData;   // 68
};

// src: PC_PDB_2019 0x1419af870
void hkbBehaviorGraphData::setStringData(hkbBehaviorGraphStringData* stringData) {
    m_stringData = stringData;
}
}   // namespace f4m_1419af870

// @f4 0x1419afa10
// hkbBehaviorGraphData::removeLastVariable   hkbbehaviorgraphdata.cpp:49
namespace f4m_1419afa20 {
struct hkbRoleAttribute
{
    hkInt16 m_role;
    hkInt16 m_flags;
};

class hkbVariableInfo
{
public:
    enum VariableType
    {
        VARIABLE_TYPE_INVALID = -1,
        VARIABLE_TYPE_BOOL,
        VARIABLE_TYPE_INT8,
        VARIABLE_TYPE_INT16,
        VARIABLE_TYPE_INT32,
        VARIABLE_TYPE_REAL,
        VARIABLE_TYPE_POINTER,
        VARIABLE_TYPE_VECTOR3,
        VARIABLE_TYPE_VECTOR4,
        VARIABLE_TYPE_QUATERNION
    };

    hkbRoleAttribute m_role;
    hkEnum<VariableType, hkInt8> m_type;
};

class hkbVariableValue
{
public:
    int getInt() const { return m_value; }

private:
    hkInt32 m_value;
};

class hkbVariableValueSet : public hkReferencedObject
{
public:
    void removeLastWord()
    {
        m_wordVariableValues.removeAt(m_wordVariableValues.getSize() - 1);
    }

    __forceinline void removeLastObject()
    {
        const int variableIndex = m_wordVariableValues.getSize() - 1;
        m_variantVariableValues.removeAt(m_wordVariableValues[variableIndex].getInt());
        m_wordVariableValues.removeAt(variableIndex);
    }

    __forceinline void removeLastQuad()
    {
        const int variableIndex = m_wordVariableValues.getSize() - 1;
        m_quadVariableValues.removeAt(m_wordVariableValues[variableIndex].getInt());
        m_wordVariableValues.removeAt(variableIndex);
    }

private:
    hkArray<hkbVariableValue> m_wordVariableValues;
    hkArray<hkVector4f> m_quadVariableValues;
    hkArray<hkRefVariant> m_variantVariableValues;
};

class hkbBehaviorGraphStringData : public hkReferencedObject
{
public:
    hkArray<hkStringPtr> m_eventNames;
    hkArray<hkStringPtr> m_attributeNames;
    hkArray<hkStringPtr> m_variableNames;
    hkArray<hkStringPtr> m_characterPropertyNames;
};

class hkbEventInfo
{
    hkUint32 m_flags;
};

struct hkbVariableBounds
{
    hkbVariableValue m_min;
    hkbVariableValue m_max;
};

class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    void removeLastVariable();

private:
    hkArray<hkReal> m_attributeDefaults;
    hkArray<hkbVariableInfo> m_variableInfos;
    hkArray<hkbVariableInfo> m_characterPropertyInfos;
    hkArray<hkbEventInfo> m_eventInfos;
    hkArray<hkbVariableBounds> m_variableBounds;
    hkRefPtr<hkbVariableValueSet> m_variableInitialValues;
    hkRefPtr<hkbBehaviorGraphStringData> m_stringData;
};

// src: symbol map 0x1419afa20
void hkbBehaviorGraphData::removeLastVariable()
{
    const int variableIndex = m_stringData->m_variableNames.getSize() - 1;
    m_stringData->m_variableNames.removeAt(variableIndex);

    const hkInt8 type = m_variableInfos[variableIndex].m_type.val();
    if (type < hkbVariableInfo::VARIABLE_TYPE_POINTER) {
        m_variableInitialValues->removeLastWord();
    } else if (type == hkbVariableInfo::VARIABLE_TYPE_POINTER) {
        m_variableInitialValues->removeLastObject();
    } else {
        m_variableInitialValues->removeLastQuad();
    }

    m_variableInfos.removeAt(variableIndex);
}
}   // namespace f4m_1419afa20

// @f4 0x1419afe40
// hkArray<hkbVariableBounds,hkContainerHeapAllocator>::~hkArray<hkbVariableBounds,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1419afe50 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419afe50)

struct hkMemoryAllocator_1419afe50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419afe50 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419afe50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419afe50*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419afe50<Elem_1419afe50>;
}   // namespace f4m_1419afe50

// @f4 0x1419afea0
// hkArray<hkbEventInfo,hkContainerHeapAllocator>::~hkArray<hkbEventInfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1419afeb0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkArray_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1419afeb0

// @f4 0x1419aff20
// hkRefPtr<hkbBehaviorGraphStringData>::~hkRefPtr<hkbBehaviorGraphStringData>   hkrefptr.inl:61
namespace f4m_1419aff30 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1419aff30 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1419aff30();
};

hkRefPtr_1419aff30::~hkRefPtr_1419aff30() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1419aff30

// @f4 0x1419aff80
// hkbBehaviorGraphData::operator delete   hkbbehaviorgraphdata.h:30
namespace f4m_1419aff90 {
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

void hkbBehaviorGraphData_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419aff90

// @f4 0x1419affd0
// hkRefPtr<hkbBehaviorGraphStringData>::operator=   hkrefptr.inl:109
namespace f4m_1419affe0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_1419affe0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1419affe0
template <>
void hkRefPtr<Obj_1419affe0>::operator=(Obj_1419affe0* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1419affe0

// @f4 0x1419b0070
// hkbBehaviorGraphData::`scalar deleting destructor'
namespace f4m_1419b0080 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbBehaviorGraphData_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1419b0080(hkObj* self, uint32_t flags) {
    hkbBehaviorGraphData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419b0080

// @f4 0x1419b00d0
// hkArrayBase<hkbVariableBounds>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1419b00e0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1419b00e0

// @f4 0x1419b0130
// hkArrayBase<hkbEventInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1419b0140 {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

class hkbEventInfo
{
public:
	uint8_t raw[4];
};

template <class T> class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void _clearAndDeallocate(hkMemoryAllocator& alloc);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1419b0140
template <>
void hkArrayBase<hkbEventInfo>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
		alloc.bufFree(m_data, getCapacity() * sizeof(hkbEventInfo));
	m_data = 0;
	m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1419b0140

// @f4 0x1419b01a0
// hkArray<hkbVariableBounds,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419b01b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419b01b0)

struct hkMemoryAllocator_1419b01b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419b01b0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419b01b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419b01b0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419b01b0<Elem_1419b01b0>;
}   // namespace f4m_1419b01b0

// @f4 0x1419b0200
// hkArray<hkbEventInfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419b0210 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkArray_clearAndDeallocate(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1419b0210

// @f4 0x1419b03c0
// hkbVariableValueSet::removeLastObject   hkbvariablevalueset.inl:139
namespace f4m_1419b03d0 {
// Removing the last object variable of a behavior variable value set: its word value gives the variant entry, which
// is released and removed (the last entry moves into its place), then the word value itself is removed.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

struct hkbVariableValue
{
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

    hkInt32 m_value;
};

class hkbVariableValueSet : public hkReferencedObject
{
public:
    void removeLastObject();

    hkArray<hkbVariableValue, ContainerHeap> m_wordVariableValues;
    hkArray<hkVector4f, ContainerHeap> m_quadVariableValues;
    hkArray<hkRefVariant, ContainerHeap> m_variantVariableValues;
};

// src: PC_PDB_2019 0x1419b03d0
void hkbVariableValueSet::removeLastObject()
{
    const int lastIndex = m_wordVariableValues.getSize() - 1;
    const int variantIndex = m_wordVariableValues[lastIndex].m_value;
    m_variantVariableValues.removeAt(variantIndex);
    m_wordVariableValues.removeAt(lastIndex);
}
}   // namespace f4m_1419b03d0
