#include "f4_common.h"
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x141939860
// hkDataObjectToNative::findClassOf   hkdataobjecttonative.cpp:50
namespace f4m_141939870 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkClass;

class hkDataObjectImpl
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual const hkClass* unknown010();
};

class hkDataObject
{
public:
    hkDataObjectImpl* unknown000;
};

class hkClass
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual const char* unknown010() const;
};

class hkClassNameRegistry
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual const hkClass* unknown028(const char* name) const;
};

class hkDataObjectToNative
{
public:
    const hkClassNameRegistry* classReg;
    uint32_t allocatedOnHeap;
    uint8_t unknown00c[0x4];

    const hkClass* findClassOf(const hkDataObject& obj);
};

const hkClass* hkDataObjectToNative_findClassOf(hkDataObjectToNative* object, const hkDataObject& obj)
{
    const hkClass* dataClass = obj.unknown000->unknown010();
    const char* className = dataClass->unknown010();
    return object->classReg->unknown028(className);
}
}   // namespace f4m_141939870

// @f4 0x14193b250
// hkDataObjectToNative::fillNativeEnumMember   hkdataobjecttonative.cpp:649
namespace f4m_14193b260 {
struct hkResult
{
    int m_enum;
};

struct hkClassEnum;
struct hkCustomAttributes;
struct hkDataObjectImpl;
struct _hkDataObject_MemberHandle;

struct hkClass
{
    uint8_t pad0[0x50];
    unsigned int m_flags;
    int m_describedVersion;
};

struct hkClassMember
{
    const char* m_name;
    const hkClass* m_class;
    const hkClassEnum* m_enum;
    uint8_t m_type;
    uint8_t m_subtype;
    uint16_t m_cArraySize;
    uint16_t m_flags;
    uint16_t m_offset;
    const hkCustomAttributes* m_attributes;
};

struct hkDataObject_Value
{
    hkDataObjectImpl* m_impl;
    const _hkDataObject_MemberHandle* m_handle;
};

struct hkDataObjectImplVtbl
{
    uint8_t pad0[0x60];
    int (*vf60)(const hkDataObjectImpl* impl, const _hkDataObject_MemberHandle* handle);
};

struct hkDataObjectImpl
{
    const hkDataObjectImplVtbl* m_vtbl;
};

void hkClassMember_setEnumValue(const hkClassMember* member, void* address, int value);

class hkDataObjectToNative
{
public:
    hkResult fillNativeEnumMember(void* address, hkClassMember const& member, hkDataObject_Value const& value, hkClass const& klass);
};

// src: PC_PDB_2019 0x14193b260
hkResult hkDataObjectToNative::fillNativeEnumMember(void* address, hkClassMember const& member, hkDataObject_Value const& value, hkClass const& klass)
{
    unsigned int type = member.m_type;
    if (type != 0x18 && type != 0x1f)
    {
        hkResult result;
        result.m_enum = 1;
        return result;
    }
    if (member.m_enum != 0)
    {
        int enumValue = value.m_impl->m_vtbl->vf60(value.m_impl, value.m_handle);
        hkClassMember_setEnumValue(&member, address, enumValue);
    }
    hkResult result;
    result.m_enum = 0;
    return result;
}
}   // namespace f4m_14193b260

// @f4 0x14193b3e0
// canFastCopy   hkdataobjecttonative.cpp:91
namespace f4m_14193b3f0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

uint32_t canFastCopy_f(uint32_t type)
{
    uint32_t value = type - 1;
    if (value <= 0x11 || type == 0x1e)
        return 1;
    return 0;
}
}   // namespace f4m_14193b3f0

// @f4 0x14193c8a0
// hkDataObjectToNative::CopyInfoOut::addAlloc   hkdataobjecttonative.h:88
namespace f4m_14193c8b0 {
struct EntryArray_14193c860;

struct Object_14193c8b0
{
    void* unk00;       
    uint32_t unk08;    
    uint32_t unk0c;    
};

struct EntryArray_14193c8b0
{
    Object_14193c8b0* data;   
    int32_t size;            
    uint32_t flags;          
};

struct Owner_14193c8b0
{
    uint64_t unk00;          
    uint64_t unk08;          
    EntryArray_14193c8b0 array; 
};

extern uint8_t hkContainerTempAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*, EntryArray_14193c860*, uint32_t);

void hkDataObjectToNative_CopyInfoOut_addAlloc(Owner_14193c8b0* owner, void* ptr, uint32_t value)
{
    EntryArray_14193c8b0* array = &owner->array;

    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, reinterpret_cast<EntryArray_14193c860*>(array), 0x10);

    Object_14193c8b0* entry = array->data + array->size;
    array->size++;
    entry->unk00 = ptr;
    entry->unk08 = value;
}
}   // namespace f4m_14193c8b0

// @f4 0x14193c910
// hkDataObjectToNative::CopyInfoOut::addPointer   hkdataobjecttonative.h:64
namespace f4m_14193c920 {
// Reflected-data types from the Havok serialization runtime, laid out as in the game
// (src: PDB 1.10.155, Havok 2013 hkDataObject.h / hkDataObjectImpl.h / hkArray).

typedef unsigned int hkUint32;
typedef hkUint32 hkBool32;

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

class hkDataObjectImpl
{
public:
    virtual ~hkDataObjectImpl() {}
    virtual hkDataObject_Handle getHandle() const = 0;
};

class hkDataObject
{
public:
    typedef hkDataObject_Handle Handle;

    Handle getHandle() const
    {
        Handle h = {0, 0};
        return m_impl ? m_impl->getHandle() : h;
    }

private:
    hkDataObjectImpl* m_impl;
};

// One-byte truth value used by the reflected containers (src: Havok 2013 hkBaseTypes.h).
class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = (char)b; }
    hkBool& operator=(bool b)
    {
        m_bool = (char)b;
        return *this;
    }
    hkBool& operator=(hkUint32 b)
    {
        m_bool = b != 0;
        return *this;
    }
    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

class hkMemoryAllocator
{
};

extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;  // hkContainerTempAllocator::Allocator::s_alloc  // src: PDB 1.10.155

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        return m_data[m_size++];
    }
};

template <typename T>
class hkArray : public hkArrayBase<T>
{
public:
    T& expandOne() { return _expandOne(hkContainerTempAllocator_s_alloc); }
};

class hkDataObjectToNative
{
public:
    struct PointerInfo
    {
        hkDataObject::Handle m_handle;
        void* m_addr;
        hkBool m_isVariant;
        hkBool m_isOwning;
    };

    struct Alloc
    {
        void* m_addr;
        int m_size;

        void set(void* addr, int size)
        {
            m_addr = addr;
            m_size = size;
        }
    };

    struct CopyInfoOut
    {
        void addPointer(const hkDataObject& obj, void* addr, hkBool32 isOwning);

        hkArray<PointerInfo> pointersOut;
        hkArray<Alloc> allocs;
    };
};

void hkDataObjectToNative::CopyInfoOut::addPointer(const hkDataObject& obj, void* addr, hkBool32 isOwning)  // src: PC_PDB_2019 0x14193c920
{
    hkDataObject::Handle handle = obj.getHandle();
    if (handle.p0 || handle.p1)
    {
        PointerInfo& info = pointersOut.expandOne();
        info.m_handle = handle;
        info.m_addr = addr;
        info.m_isOwning = isOwning;
        info.m_isVariant = false;
    }
}
}   // namespace f4m_14193c920

// @f4 0x14193c9e0
// hkDataObjectToNative::CopyInfoOut::addVariant   hkdataobjecttonative.h:76
namespace f4m_14193c9f0 {
struct Object;

extern unsigned char hkContainerTempAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);

struct Variant
{
    void* m_object;
    void* m_class;
};

struct DataObjectImpl
{
    virtual void vf0();
    virtual Variant getVariant();
};

struct hkDataObject
{
    DataObjectImpl* m_impl;
};

struct PointerInfo
{
    Variant var;
    void* addr;
    hkBool isVariant;
    hkBool isOwning;
};

struct CopyInfoOut
{
    PointerInfo* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkDataObjectToNative_CopyInfoOut_addVariant(const hkDataObject& obj, void* addr, unsigned int isOwning);
};

void CopyInfoOut::hkDataObjectToNative_CopyInfoOut_addVariant(const hkDataObject& obj, void* addr, unsigned int isOwning)
{
    Variant v = { 0, 0 };
    Variant res = (obj.m_impl != 0) ? obj.m_impl->getVariant() : v;
    if (res.m_object != 0 || res.m_class != 0)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
        {
            hkArrayUtil_reserveMore(hkContainerTempAllocator_s_alloc, (Object*)this, 0x20);
        }
        PointerInfo& info = m_data[m_size++];
        info.var = res;
        info.addr = addr;
        info.isOwning = (isOwning != 0);
        info.isVariant = true;
    }
}
}   // namespace f4m_14193c9f0

// @f4 0x14193ccd0
// hkDataObject_Value::isSet   hkdataobject.inl:297
namespace f4m_14193cce0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual int vf26(void*);
};


int hkDataObject_Value_isSet(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        if (apArg1->m0->vf26(apArg1->m8) != 0)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_14193cce0
