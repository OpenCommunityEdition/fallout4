#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <cstdint>
#include <new>

// @f4 0x14193f830
// hkPackfileData::setName   hkpackfiledata.cpp:77
namespace f4m_14193f840 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_easyFree(uint64_t, uint64_t);
extern uint64_t hkString_strDup(uint64_t);

void hkPackfileData_setName(int64_t argument1,uint64_t argument2)
{
  int64_t value1;
  uint64_t value2;

  value2 = *(uint64_t *)(argument1 + 0x18);
  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_easyFree((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(value2));
  value2 = hkString_strDup((uint64_t)(argument2));
  *(uint64_t *)(argument1 + 0x18) = value2;
  return;
}
}   // namespace f4m_14193f840

// @f4 0x14193fa40
// hkPackfileData::getContentsTypeName   hkpackfiledata.cpp:216
namespace f4m_14193fa50 {
struct Holder_14193fa50
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
};

void* hkMapBase_getWithDefault(void* data, void* arg, int flags);

void* hkPackfileData_getContentsTypeName(Holder_14193fa50* holder)
{
    if (holder->unk10 != 0)
        return hkMapBase_getWithDefault(&holder->unk20, holder->unk10, 0);
    return 0;
}
}   // namespace f4m_14193fa50

// @f4 0x14193fa60
// hkPackfileData::addExport   hkpackfiledata.cpp:89
namespace f4m_14193fa70 {
struct EntryArray_14193c860;

struct PairEntry_14193fa70
{
    void* first;    
    void* second;   
};

struct PairArray_14193fa70
{
    PairEntry_14193fa70* data;  
    int32_t size;               
    uint32_t flags;             
};

struct Owner_14193fa70
{
    uint8_t unk00[0x78];        
    PairArray_14193fa70 array;  
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,EntryArray_14193c860*,uint32_t);

void hkPackfileData_addExport(Owner_14193fa70* owner, void* first, void* second)
{
    PairArray_14193fa70* array = &owner->array;

    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (EntryArray_14193c860*)array, 0x10);

    PairEntry_14193fa70* entry = array->data + array->size;
    array->size++;
    entry->first = first;
    entry->second = second;
}
}   // namespace f4m_14193fa70

// @f4 0x14193fad0
// hkPackfileData::removeExport   hkpackfiledata.cpp:96
namespace f4m_14193fae0 {
// src: Havok (hkMemUtil::memCpyOneAligned: copies one element of ELEMENTSIZE bytes in ALIGNMENT-sized words)
namespace hkMemUtil
{
    template <unsigned int ELEMENTSIZE, unsigned int ALIGNMENT>
    inline void memCpyOneAligned(void* dst, const void* src)
    {
        const unsigned __int64* s = static_cast<const unsigned __int64*>(src);
        unsigned __int64* d = static_cast<unsigned __int64*>(dst);
        int i = 0;
        do {
            d[i] = s[i];
        } while (++i < int(ELEMENTSIZE / ALIGNMENT));
    }
}

// src: Havok (hkArray: data, size, capacity and flags)
template <class T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    void removeAt(int index)
    {
        m_size--;
        if (m_size != index) {
            hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
        }
    }

    T* m_data;                  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0C
};

// src: PC_PDB_2019 (hkPackfileData, Havok/Common/Serialize/Packfile/hkPackfileData.h; hkResource::Export)
class hkPackfileData
{
public:
    struct Export
    {
        const char* name;   // 00
        void* data;         // 08
    };

    void removeExport(void* object);

    void* m_vtable;                 // 00 (hkResource base)
    char m_unusedHere[0x70];        // 08
    hkArray<Export> m_exports;      // 78
};

// src: PC_PDB_2019 0x14193fae0
void hkPackfileData::removeExport(void* object)
{
    for (int i = m_exports.getSize() - 1; i >= 0; --i) {
        if (m_exports[i].data == object) {
            m_exports.removeAt(i);
        }
    }
}
}   // namespace f4m_14193fae0

// @f4 0x14193fb70
// hkPackfileData::addImport   hkpackfiledata.cpp:108
namespace f4m_14193fb80 {
struct EntryArray_14193c860;

struct PairEntry_14193fb80
{
    void* first;   
    void* second;  
};

struct PairArray_14193fb80
{
    PairEntry_14193fb80* data;
    int32_t size;
    uint32_t flags;
};

struct PairArrayOwner_14193fb80
{
    uint8_t unk00[0x88];
    PairArray_14193fb80 array;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,EntryArray_14193c860*,uint32_t);

void hkPackfileData_addImport(PairArrayOwner_14193fb80* owner, void* first, void* second)
{
    PairArray_14193fb80* array = &owner->array;

    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (EntryArray_14193c860*)array, 0x10);

    PairEntry_14193fb80* entry = array->data + array->size++;
    entry->first = first;
    entry->second = second;
}
}   // namespace f4m_14193fb80

// @f4 0x14193fd20
// baseOrSameClass   hkpackfiledata.cpp:140
namespace f4m_14193fd30 {
class hkBool {
public:
    hkBool() : m_bool(0) {}
    hkBool(bool b) : m_bool(b ? 1 : 0) {}
    operator bool() const { return m_bool != 0; }
private:
    char m_bool;
};

class hkClass {
public:
    hkBool isSuperClass(const hkClass& k) const;
};

class hkClassNameRegistry {
public:
    virtual ~hkClassNameRegistry();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual const hkClass* getClassByName(const char* className) const;
};

// src: PC_PDB_2019 0x14193fd30
bool baseOrSameClass(const char* typeName, const char* topLevelClassName, const hkClassNameRegistry* classReg) {
    const hkClass* topClass = classReg->getClassByName(topLevelClassName);
    const hkClass* typeClass = classReg->getClassByName(typeName);
    return typeClass->isSuperClass(*topClass);
}
}   // namespace f4m_14193fd30

// @f4 0x141940310
// hkPackfileData::`scalar deleting destructor'
namespace f4m_141940320 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkPackfileData_dtor(void* self);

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

hkObj* target_141940320(hkObj* self, uint32_t flags) {
    hkPackfileData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141940320
