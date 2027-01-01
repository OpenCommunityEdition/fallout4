#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141748170
// hkbBehaviorGraph::relinquishUniqueIdForTransitionEffect   hkbbehaviorgraph.inl:359
namespace f4m_141748180 {
struct UShortArray_141748180 {
    uint16_t* data;      
    uint32_t count;      
    uint32_t capacityBits; 
};

struct Owner141748180_141748180 {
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
    uint64_t unk68;      
    uint64_t unk70;      
    uint64_t unk78;      
    uint64_t unk80;      
    uint64_t unk88;      
    UShortArray_141748180 array; 
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, UShortArray_141748180* array, uint32_t allocatorTag);

void hkbBehaviorGraph_relinquishUniqueIdForTransitionEffect(Owner141748180_141748180* owner, uint16_t value)
{
    UShortArray_141748180* array = &owner->array;

    if (array->count == (array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 2);

    array->data[(int64_t)(int32_t)array->count] = value;
    array->count++;
}
}   // namespace f4m_141748180

// @f4 0x141748440
// hkbSequence::setEventIdMap   hkbsequence.inl:35
namespace f4m_141748450 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbSymbolIdMap : public hkReferencedObject
{
};

class hkbSequence : public hkReferencedObject
{
public:
    void setEventIdMap(hkbSymbolIdMap* eventIdMap);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
};

// src: PC_PDB_2019 0x141748450
void hkbSequence::setEventIdMap(hkbSymbolIdMap* eventIdMap)
{
    m_eventIdMap = eventIdMap;
}
}   // namespace f4m_141748450

// @f4 0x141748560
// hkbSequence::setVariableIdMap   hkbsequence.inl:30
namespace f4m_141748570 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbSymbolIdMap : public hkReferencedObject
{
};

class hkbSequence : public hkReferencedObject
{
public:
    void setVariableIdMap(hkbSymbolIdMap* variableIdMap);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;
};

// src: PC_PDB_2019 0x141748570
void hkbSequence::setVariableIdMap(hkbSymbolIdMap* variableIdMap)
{
    m_variableIdMap = variableIdMap;
}
}   // namespace f4m_141748570
