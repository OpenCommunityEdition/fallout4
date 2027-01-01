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
