#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <cstdint>
#include <new>
#include <stdint.h>
#include <windows.h>

// @f4 0x1417dfdb0
// hkBinaryPackfileWriter::hkBinaryPackfileWriter   hkbinarypackfilewriter.cpp:128
namespace f4m_1417dfdc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dc9bc8[];
extern unsigned char hkClassMemberClass_f[];
extern unsigned char hkClassEnumItemClass[];
extern unsigned char hkClassEnumClass[];
extern unsigned char hkClassClass[];
extern void* hkPackfileWriter_SECTION_TAG_TYPES;
extern void* hkBinaryPackfileWriter_SECTION_TAG_CLASSNAMES;
void hkPackfileWriter_ctor(void*);
void hkPackfileWriter_addSection(void*, void*);
void hkPackfileWriter_setSectionForClass(void*, void*, void*);

void* hkBinaryPackfileWriter_ctor(Object* apArg1)
{
    hkPackfileWriter_ctor(apArg1);
    apArg1->m0 = DAT_142dc9bc8;
    hkPackfileWriter_addSection(apArg1, hkBinaryPackfileWriter_SECTION_TAG_CLASSNAMES);
    hkPackfileWriter_setSectionForClass(apArg1, hkClassClass, hkPackfileWriter_SECTION_TAG_TYPES);
    hkPackfileWriter_setSectionForClass(apArg1, hkClassMemberClass_f, hkPackfileWriter_SECTION_TAG_TYPES);
    hkPackfileWriter_setSectionForClass(apArg1, hkClassEnumClass, hkPackfileWriter_SECTION_TAG_TYPES);
    hkPackfileWriter_setSectionForClass(apArg1, hkClassEnumItemClass, hkPackfileWriter_SECTION_TAG_TYPES);
    return apArg1;
}
}   // namespace f4m_1417dfdc0

// @f4 0x1417dfe40
// hkBinaryPackfileWriter::~hkBinaryPackfileWriter   hkbinarypackfilewriter.cpp:138
namespace f4m_1417dfe50 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dc9bc8[];
void hkPackfileWriter_dtor(Object*);

void hkBinaryPackfileWriter_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142dc9bc8;
    hkPackfileWriter_dtor(apArg1);
}
}   // namespace f4m_1417dfe50

// @f4 0x1417e0030
// hkBinaryPackfileWriter::writeClassName   hkbinarypackfilewriter.cpp:184
namespace f4m_1417e0040 {
struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    void insert(uint64_t key, uint64_t value);
    char m_storage[0x18];
};

template <typename V, typename Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
};

namespace hkString
{
    int strLen(const char* s);
}

class hkClass
{
public:
    const char* getName() const;
    unsigned int getSignature(int = 0) const;
};

class hkStreamWriter
{
public:
    virtual ~hkStreamWriter();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int write(const void* buf, int nbytes);
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual int tell() const;
};

class hkBinaryPackfileWriter
{
public:
    struct SaveContext
    {
        char m_options[8];
        char m_sectionHeaders[0x10];
        char m_locations[0x10];
        hkStreamWriter* m_stream;                                           // 0x28
        char m_writer[0x50 - 0x30];
        hkStringMap<int, hkContainerHeapAllocator> m_usedClassNames;        // 0x50
        char m_relocsBySect[0x78 - 0x68];
        bool m_endianSwapRequired;                                          // 0x78
    };

    void writeClassName(SaveContext& context, const hkClass& k, int absoluteDataStart);
};

// src: PC_PDB_2019 0x1417e0040
void hkBinaryPackfileWriter::writeClassName(SaveContext& context, const hkClass& k, int absoluteDataStart)
{
    unsigned int sig = k.getSignature(0);
    if (context.m_endianSwapRequired)
    {
        union { unsigned int u; unsigned char s[4]; } u;
        u.u = sig;
        unsigned char t = u.s[0];
        u.s[0] = u.s[3];
        u.s[3] = t;
        t = u.s[1];
        u.s[1] = u.s[2];
        u.s[2] = t;
        sig = u.u;
    }
    struct { unsigned int sig; unsigned char tag; } buf;
    buf.tag = 9;
    buf.sig = sig;
    context.m_stream->write(&buf, 5);

    const char* name = k.getName();
    int offset = context.m_stream->tell() - absoluteDataStart;
    context.m_usedClassNames.insert((uint64_t)name, (uint64_t)offset);
    context.m_stream->write(name, hkString::strLen(name) + 1);
}
}   // namespace f4m_1417e0040

// @f4 0x1417e1010
// padUp   hkbinarypackfilewriter.cpp:113
namespace f4m_1417e1020 {
// 0x1417e1020

extern char hkContainerHeapAllocator_s_alloc[];

extern "C" int padUp_f(hkStreamWriter* self, int alignment, uint8_t fillChar) {
    int written = 0;
    int pos = self->tell();

    hkMemoryAllocator& alloc = *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    hkInplaceArray<char, 32> buf;
    buf._setSize(alloc, alignment, fillChar);

    int rem = pos & (alignment - 1);
    if (rem != 0) {
        written = alignment - rem;
        self->write(buf.begin(), written);
    }

    buf._clearAndDeallocate(alloc);
    return written;
}
}   // namespace f4m_1417e1020

// @f4 0x1417e1120
// saveFileHeader   hkbinarypackfilewriter.cpp:154
namespace f4m_1417e1130 {
// src: PC_PDB_2019 0x1417e1130

extern uint8_t hkPackfileHeaderClass;

struct ConfigPart_1417e1130
{
    uint8_t unk00;                    
    uint8_t flag01;                   
    uint8_t unk02;                    
    uint8_t unk03;                    
};

struct Config_1417e1130
{
    uint32_t unk00;                   
    ConfigPart_1417e1130 part04;      
    uint64_t unk08;                   
    void* ptr10;                      
    void* ptr18;                      
    uint32_t count20;                 
};

struct Descriptor_1417e1130
{
    uint32_t magic00;                 
    uint32_t magic04;                 
    uint32_t value08;                 
    uint32_t count0c;                 
    uint8_t data10[4];                
    uint32_t arg14;                   
    uint8_t gap18[0x10];              
    uint8_t bits28[0x10];             
    uint32_t zero38;                  
    uint16_t unk3c;                   
    uint16_t unk3e;                   
};

struct Interval_1417e1130
{
    uint64_t unk00;                   
    uint32_t unk08;                   
    uint32_t unk0c;                   
};

struct RangeSet_1417e1130
{
    Interval_1417e1130 entries[4];    
    uint64_t tail;                    
};

struct Output_1417e1130
{
    uint8_t unk00[0x20];              
};

struct Owner_1417e1130
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void process(uint32_t* result, void* target, Descriptor_1417e1130* descriptor,
                         uint8_t* global, RangeSet_1417e1130* ranges) = 0;
};

void hkString_memSet(void* destination, int32_t value, uint32_t count);
void hkString_memCpy(void* destination, const void* source, uint32_t count);
void hkString_strNcpy(void* destination, const void* source, uint32_t count);
void hkPackfileWriter_getCurrentVersion(void* destination, uint32_t count);
void hkOArchive_ctor(Output_1417e1130* output, void* target, bool flag);
void hkOArchive_writeArray16u(Output_1417e1130* output, void* data, uint32_t count);
void padUp_f(void* target, uint32_t count, uint32_t flags);
void hkOArchive_dtor(Output_1417e1130* output);
void hkRelocationInfo_dtor(RangeSet_1417e1130* ranges);

void saveFileHeader_f(Owner_1417e1130* owner, void* target, Config_1417e1130* config, uint32_t arg4)
{
    Descriptor_1417e1130 descriptor;
    hkString_memSet(&descriptor, -1, 0x40);

    descriptor.magic00 = 0x57e0e057;
    descriptor.magic04 = 0x10c0c010;
    descriptor.bits28[0] = 0;
    descriptor.zero38 = 0;
    descriptor.value08 = config->unk00;
    descriptor.count0c = 0xb;
    hkString_memCpy(descriptor.data10, &config->part04, 4);
    descriptor.arg14 = arg4;
    descriptor.unk3c = 0x15;
    uint16_t raw = static_cast<uint16_t>(config->count20);
    descriptor.unk3e = static_cast<uint16_t>((raw + raw + 15) & 0xfff0);

    if (!config->ptr10)
        hkPackfileWriter_getCurrentVersion(descriptor.bits28, 0x10);
    else
        hkString_strNcpy(descriptor.bits28, config->ptr10, 0x10);

    RangeSet_1417e1130 ranges = {
        { { 0, 0, 0x80000000 }, { 0, 0, 0x80000000 }, { 0, 0, 0x80000000 }, { 0, 0, 0x80000000 } },
        0
    };
    uint32_t result;

    owner->process(&result, target, &descriptor, &hkPackfileHeaderClass, &ranges);

    if (config->count20 != 0)
    {
        Output_1417e1130 output;
        hkOArchive_ctor(&output, target, config->part04.flag01 != 1);
        hkOArchive_writeArray16u(&output, config->ptr18, config->count20);
        padUp_f(target, 0x10, 0);
        hkOArchive_dtor(&output);
    }

    hkRelocationInfo_dtor(&ranges);
}
}   // namespace f4m_1417e1130

// @f4 0x1417e1300
// hkArrayUtil::construct<hkPackfileSectionHeader>   hkarrayutil.inl:15
namespace f4m_1417e1310 {
extern void hkString_memSet(uint64_t, uint64_t, uint64_t);

void hkArrayUtil_construct(int64_t argument1,uint32_t argument2)
{
  uint64_t value1;

  if (0 < (int)argument2) {
    value1 = (uint64_t)argument2;
    do {
      if (argument1 != 0) {
        hkString_memSet((uint64_t)(argument1), (uint64_t)(0), (uint64_t)(8));
      }
      argument1 = argument1 + 0x40;
      value1 = value1 - 1;
    } while (value1 != 0);
  }
  return;
}
}   // namespace f4m_1417e1310

// @f4 0x1417e13e0
// hkArrayUtil::destruct<hkRelocationInfo>   hkarrayutil.inl:66
namespace f4m_1417e13f0 {
class hkContainerHeapAllocator;

template <class Element, class Allocator>
class hkArray
{
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Value, class Allocator>
class hkStorageStringMap;

class hkRelocationInfo
{
public:
    ~hkRelocationInfo();

private:
    struct Local;
    struct Global;
    struct Finish;
    struct Import;

    hkArray<Local, hkContainerHeapAllocator> m_local;
    hkArray<Global, hkContainerHeapAllocator> m_global;
    hkArray<Finish, hkContainerHeapAllocator> m_finish;
    hkArray<Import, hkContainerHeapAllocator> m_imports;
    hkStorageStringMap<int, hkContainerHeapAllocator>* m_pool;
};

namespace hkTrait
{
template <bool Value>
struct TraitBool
{
};
}

class hkArrayUtil
{
public:
    template <class Element>
    static void destruct(Element* elements, int count, hkTrait::TraitBool<false>);
};

// src: PC_PDB_2019 0x1417e13f0
template <>
void hkArrayUtil::destruct<hkRelocationInfo>(
    hkRelocationInfo* elements, int count, hkTrait::TraitBool<false>)
{
    for (int index = count - 1; index >= 0; --index)
        elements[index].~hkRelocationInfo();
}
}   // namespace f4m_1417e13f0

// @f4 0x1417e1420
// `anonymous namespace'::getArraySizeInBytes<hkPackfileSectionHeader>   hkbinarypackfilewriter.cpp:83
namespace f4m_1417e1430 {
struct hkPackfileSectionHeader
{
    char m_sectionTag[19];
    char m_nullByte;
    int m_absoluteDataStart;
    int m_localFixupsOffset;
    int m_globalFixupsOffset;
    int m_virtualFixupsOffset;
    int m_exportsOffset;
    int m_importsOffset;
    int m_endOffset;
    int m_pad[4];
};

template <typename T>
class hkArrayBase
{
public:
    int getSize() const { return m_size; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator;

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

namespace
{
    // Number of bytes the array's elements occupy.
    // src: PC_PDB_2019 0x1417e1430
    template <typename T>
    int getArraySizeInBytes(hkArray<T, hkContainerHeapAllocator> const& a)
    {
        return a.getSize() * sizeof(T);
    }
}

// Instantiation of getArraySizeInBytes for section headers (the anonymous-namespace name is not addressable).
int getArraySizeInBytes_f(hkArray<hkPackfileSectionHeader, hkContainerHeapAllocator> const& a)
{
    return getArraySizeInBytes(a);
}
}   // namespace f4m_1417e1430

// @f4 0x1417e1430
// hkMemUtil::memCpyOneAligned<32,8>   hkmemutil.inl:15
namespace f4m_1417e1440 {
// src: PC_PDB_2019 0x1417e1440

extern "C" void hkMemUtil_memCpyOneAligned(void* dst, const void* src)
{
    char* d = (char*)dst;
    const char* s = (const char*)src;
    for (int n = 32; n > 0; n -= 8)
    {
        *(unsigned long long*)d = *(const unsigned long long*)s;
        d += 8;
        s += 8;
    }
}
}   // namespace f4m_1417e1440

// @f4 0x1417e1460
// hkArray<`anonymous namespace'::WriteLocation,hkContainerHeapAllocator>::hkArray<`anonymous namespace'::WriteLocation,hkContainerHeapAllocator>   hkarray.h:308
namespace f4m_1417e1470 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArray_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_1417e1470

// @f4 0x1417e1480
// hkArray<hkPackfileSectionHeader,hkContainerHeapAllocator>::hkArray<hkPackfileSectionHeader,hkContainerHeapAllocator>   hkarray.h:308
namespace f4m_1417e1490 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArray_ctor_2(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_1417e1490

// @f4 0x1417e14a0
// hkArray<hkRelocationInfo,hkContainerHeapAllocator>::hkArray<hkRelocationInfo,hkContainerHeapAllocator>   hkarray.h:308
namespace f4m_1417e14b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArray_ctor_3(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_1417e14b0

// @f4 0x1417e14c0
// hkArrayBase<`anonymous namespace'::WriteLocation>::hkArrayBase<`anonymous namespace'::WriteLocation>   hkarray.inl:114
namespace f4m_1417e14d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArrayBase_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_1417e14d0

// @f4 0x1417e14e0
// hkArrayBase<hkPackfileSectionHeader>::hkArrayBase<hkPackfileSectionHeader>   hkarray.inl:114
namespace f4m_1417e14f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArrayBase_ctor_2(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_1417e14f0

// @f4 0x1417e1500
// hkArrayBase<hkRelocationInfo>::hkArrayBase<hkRelocationInfo>   hkarray.inl:114
namespace f4m_1417e1510 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArrayBase_ctor_3(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_1417e1510

// @f4 0x1417e1520
// hkInplaceArray<char,32,hkContainerHeapAllocator>::hkInplaceArray<char,32,hkContainerHeapAllocator>   hkarray.inl:612
namespace f4m_1417e1530 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
    unsigned char m10; // +0x10
};


Object* hkInplaceArray_ctor(Object* apArg1, int apArg2)
{
    apArg1->m8 = apArg2;
    apArg1->mc = 0x80000020;
    apArg1->m0 = &apArg1->m10;
    return apArg1;
}
}   // namespace f4m_1417e1530

// @f4 0x1417e1540
// hkRelocationInfo::Local::Local   hkrelocationinfo.h:42
namespace f4m_1417e1550 {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
};


Object* hkRelocationInfo_Local_ctor(Object* apArg1, int apArg2, int apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m4 = apArg3;
    return apArg1;
}
}   // namespace f4m_1417e1550

// @f4 0x1417e15e0
// hkPackfileSectionHeader::hkPackfileSectionHeader   hkpackfilesectionheader.h:34
namespace f4m_1417e15f0 {
void hkString_memSet(void* dst, int value, unsigned int count);

struct hkPackfileSectionHeader // src: PC_PDB_2019 0x1417e15f0
{
    char m_sectionTag[19];
    char m_nullByte;
    int m_absoluteDataStart;
    int m_localFixupsOffset;
    int m_globalFixupsOffset;
    int m_virtualFixupsOffset;
    int m_exportsOffset;
    int m_importsOffset;
    int m_endOffset;
    int m_pad[4];

    hkPackfileSectionHeader(); // src: PC_PDB_2019 0x1417e15f0
};

hkPackfileSectionHeader::hkPackfileSectionHeader()
{
    hkString_memSet(this, 0, 8);
}
}   // namespace f4m_1417e15f0

// @f4 0x1417e1600
// hkSubStreamWriter::hkSubStreamWriter   hksubstreamwriter.h:25
namespace f4m_1417e1610 {
struct StreamWriter_1417e1610 {
    void* vtable;
    uint32_t status;
    uint32_t unk0c;
    void* stream;
    uint32_t result;
    uint32_t unk1c;
};

extern void* DAT_142dc9b68;

StreamWriter_1417e1610* hkSubStreamWriter_ctor(StreamWriter_1417e1610* writer, void* stream)
{
    writer->status = 0xffff0001;
    writer->stream = stream;
    writer->vtable = &DAT_142dc9b68;
    void** vtable = *(void***)stream;
    writer->result = ((uint32_t(__fastcall*)(void*))vtable[9])(stream);
    return writer;
}
}   // namespace f4m_1417e1610

// @f4 0x1417e1640
// hkArray<`anonymous namespace'::WriteLocation,hkContainerHeapAllocator>::~hkArray<`anonymous namespace'::WriteLocation,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1417e1650 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e1650)

struct hkMemoryAllocator_1417e1650 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1417e1650 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417e1650 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417e1650*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417e1650<Elem_1417e1650>;
}   // namespace f4m_1417e1650

// @f4 0x1417e16a0
// hkArray<hkRelocationInfo,hkContainerHeapAllocator>::~hkArray<hkRelocationInfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1417e16b0 {
// src: PC_PDB_2019 0x1417e16b0

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
};

class hkRelocationInfo
{
public:
    ~hkRelocationInfo();

private:
    void* m_a[2];
    void* m_b[2];
    void* m_c[2];
    void* m_d[2];
    void* m_map;
};

template <typename T>
inline void destructElements(T* p, int n)
{
    for (int i = n - 1; i >= 0; --i)
        p[i].~T();
}

template <typename T, typename Allocator>
class hkArray
{
public:
    ~hkArray();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
hkArray<T, Allocator>::~hkArray()
{
    destructElements(m_data, m_size);

    m_size = 0;
    if (m_capacityAndFlags >= 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}

template class hkArray<hkRelocationInfo, hkContainerHeapAllocator>;
}   // namespace f4m_1417e16b0

// @f4 0x1417e1740
// hkInplaceArray<char,32,hkContainerHeapAllocator>::~hkInplaceArray<char,32,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_1417e1750 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 hkContainerHeapAllocator_s_alloc;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkInplaceArray_dtor(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417e1750

// @f4 0x1417e17a0
// hkBinaryPackfileWriter::SaveContext::~SaveContext
namespace f4m_1417e17b0 {
// src: PC_PDB_2019 0x1417e17b0

struct hkPackfileWriterOptions {
    int m_flags;
};

struct hkPackfileSectionHeader {
    unsigned char m_data[64];
};

struct WriteLocation {
    unsigned char m_data[8];
};

struct hkRelocationInfo {
    ~hkRelocationInfo() throw();
    unsigned char m_data[72];
};

struct hkStringMapOperations {
    int m_ops;
};

struct hkContainerHeapAllocator {
    int m_alloc;
};

template <class OPS, class ALLOC>
struct hkCachedHashMap {
    ~hkCachedHashMap() throw();
    unsigned char m_data[24];
};

struct hkPlatformObjectWriter {
    virtual ~hkPlatformObjectWriter() throw();
    unsigned char m_data[24];
};

struct AllocatorVtbl {
    void* m_reserved[4];
    void (*m_deallocate)(void* allocator, void* block, uint32_t size);
};

struct AllocatorObject {
    AllocatorVtbl* m_vtable;
};

extern AllocatorObject hkContainerHeapAllocator_s_alloc;

template <class T>
struct Array {
    __forceinline ~Array() throw() {
        T* data = m_data;
        for (int i = m_count - 1; i >= 0; --i) {
            data[i].~T();
        }
        int capacity = m_capacity;
        m_count = 0;
        if (capacity >= 0) {
            AllocatorObject* allocator = &hkContainerHeapAllocator_s_alloc;
            allocator->m_vtable->m_deallocate(allocator, m_data,
                                             static_cast<uint32_t>(capacity & 0x3fffffff) *
                                                 static_cast<uint32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacity = 0x80000000;
    }
    T* m_data;
    int m_count;
    int m_capacity;
};

namespace hkBinaryPackfileWriter {

struct SaveContext {
    ~SaveContext() throw();
    const hkPackfileWriterOptions& m_options;
    Array<hkPackfileSectionHeader> m_sectionHeaders;
    Array<WriteLocation> m_locations;
    void* m_stream;
    hkPlatformObjectWriter m_writer;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_usedClassNames;
    Array<hkRelocationInfo> m_relocsBySect;
    int m_endianSwapRequired;
};

hkBinaryPackfileWriter::SaveContext::~SaveContext() throw() {}

}  // namespace hkBinaryPackfileWriter
}   // namespace f4m_1417e17b0

// @f4 0x1417e18c0
// hkBinaryPackfileWriter::operator delete   hkbinarypackfilewriter.h:22
namespace f4m_1417e18d0 {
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

void hkBinaryPackfileWriter_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1417e18d0

// @f4 0x1417e1910
// hkRelocationInfo::operator delete   hkrelocationinfo.h:19
namespace f4m_1417e1920 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkRelocationInfo_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x48));
  }
  return;
}
}   // namespace f4m_1417e1920

// @f4 0x1417e1950
// hkSubStreamWriter::operator delete   hksubstreamwriter.h:21
namespace f4m_1417e1960 {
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

void hkSubStreamWriter_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1417e1960

// @f4 0x1417e1a00
// hkBinaryPackfileWriter::`scalar deleting destructor'
namespace f4m_1417e1a10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkBinaryPackfileWriter_dtor(void* self);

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

hkObj* target_1417e1a10(hkObj* self, uint32_t flags) {
    hkBinaryPackfileWriter_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x140 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1417e1a10

// @f4 0x1417e1a60
// hkRelocationInfo::`scalar deleting destructor'
namespace f4m_1417e1a70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkRelocationInfo_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_1417e1a70(void* self, uint32_t flags) {
    hkRelocationInfo_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x48);
    }
    return self;
}
}   // namespace f4m_1417e1a70

// @f4 0x1417e1ab0
// hkSubStreamWriter::`scalar deleting destructor'
namespace f4m_1417e1ac0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_1417e1ac0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1417e1ac0

// @f4 0x1417e1b20
// hkArrayBase<`anonymous namespace'::WriteLocation>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417e1b30 {
// Havok's memory allocator interface.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <typename T>
    void _bufFree(void* p, int numElem)
    {
        bufFree(p, numElem * int(sizeof(T)));
    }
};

namespace
{
    // 8 bytes (the array frees capacity * 8); fields unknown.
    struct WriteLocation
    {
        void* unk00;
    };
}

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its buffer unless the buffer is not the array's to free.  src: function signature from the pack (0x1417e1b30)
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template void hkArrayBase<WriteLocation>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_1417e1b30

// @f4 0x1417e1b80
// hkArrayBase<hkRelocationInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417e1b90 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkRelocationInfo
{
public:
    ~hkRelocationInfo();

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};

// src: PC_PDB_2019 0x1417e1b90
template <>
void hkArrayBase<hkRelocationInfo>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<hkRelocationInfo>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1417e1b90

// @f4 0x1417e1c10
// hkArrayBase<hkRelocationInfo::Import>::_expandOne   hkarray.inl:361
namespace f4m_1417e1c20 {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type

class hkMemoryAllocator;

// Grows the array storage when it is full.
void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);

struct hkVector4f1414f8f70 {
    float x;
    float y;
    float z;
    float w;
};

struct hkArrayBase1414f8f70 {
    hkVector4f1414f8f70* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f1414f8f70& hkArrayBase_expandOne(hkArrayBase1414f8f70* array, hkMemoryAllocator& allocator)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(allocator, array, sizeof(hkVector4f1414f8f70));
    }
    return array->m_data[array->m_size++];
}
}   // namespace f4m_1417e1c20

// @f4 0x1417e1c60
// hkArrayBase<hkRelocationInfo::Local>::_pushBack   hkarray.inl:274
namespace f4m_1417e1c70 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

class hkRelocationInfo
{
public:
    struct Local
    {
    public:
        void* unk00;
    };
};

// src: PC_PDB_2019 0x1417e1c70
template <>
void hkArrayBase<hkRelocationInfo::Local>::_pushBack(hkMemoryAllocator& alloc, hkRelocationInfo::Local const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hkRelocationInfo::Local)));
    hkArrayUtil::constructWithCopy<hkRelocationInfo::Local>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace f4m_1417e1c70

// @f4 0x1417e1cb0
// hkArrayBase<hkRelocationInfo::Global>::_reserve   hkarray.inl:76
namespace f4m_1417e1cc0 {
struct HashSlot_1417e1cc0
{
    uint32_t value;
};

struct HashTable_1417e1cc0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_1417e1cc0* slot, void* key, HashTable_1417e1cc0* table, int capacity, int mode);

HashSlot_1417e1cc0* hkArrayBase_reserve(HashTable_1417e1cc0* table, HashSlot_1417e1cc0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1417e1cc0

// @f4 0x1417e1d00
// hkArrayBase<`anonymous namespace'::WriteLocation>::_reserve   hkarray.inl:76
namespace f4m_1417e1d10 {
struct HashSlot_1417e1cc0;
struct HashTable_1417e1cc0;

struct HashSlot_1417e1d10
{
    uint32_t value;
};

struct HashTable_1417e1d10
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1417e1cc0*,void*,HashTable_1417e1cc0*,int,int);

HashSlot_1417e1d10* hkArrayBase_reserve_2(HashTable_1417e1d10* table, HashSlot_1417e1d10* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1417e1cc0*)slot, key, (HashTable_1417e1cc0*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1417e1d10

// @f4 0x1417e1d50
// hkArrayBase<hkPackfileSectionHeader>::_reserve   hkarray.inl:76
namespace f4m_1417e1d60 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1417e1d60 {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1417e1d60
template <>
hkResult hkArrayBase<Elem_1417e1d60>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1417e1d60)));
    }
    return hkResult(0);
}
}   // namespace f4m_1417e1d60

// @f4 0x1417e1da0
// hkArrayBase<hkRelocationInfo>::_reserve   hkarray.inl:76
namespace f4m_1417e1db0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1417e1db0 {
    uint8_t unk00[72];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1417e1db0
template <>
hkResult hkArrayBase<Elem_1417e1db0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1417e1db0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1417e1db0

// @f4 0x1417e1df0
// hkArrayBase<char>::_setSize   hkarray.inl:319
namespace f4m_1417e1e00 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x1417e1e00
template <>
void hkArrayBase<char>::_setSize(hkMemoryAllocator& alloc, int n, char const& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(char)));
    }
    hkArrayUtil::destruct<char>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<char>(m_data + m_size, n - m_size, fill);
    m_size = n;
}
}   // namespace f4m_1417e1e00

// @f4 0x1417e1e80
// hkArrayBase<hkRelocationInfo::Global>::_setSize   hkarray.inl:310
namespace f4m_1417e1e90 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1417e1e90 {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1417e1e90
template <>
void hkArrayBase<Elem_1417e1e90>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1417e1e90)));
    }
    m_size = n;
}
}   // namespace f4m_1417e1e90

// @f4 0x1417e1ee0
// hkArrayBase<`anonymous namespace'::WriteLocation>::_setSize   hkarray.inl:310
namespace f4m_1417e1ef0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1417e1ef0 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1417e1ef0
template <>
void hkArrayBase<Elem_1417e1ef0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1417e1ef0)));
    }
    m_size = n;
}
}   // namespace f4m_1417e1ef0

// @f4 0x1417e1fe0
// hkArrayBase<hkRelocationInfo>::_setSize   hkarray.inl:310
namespace f4m_1417e1ff0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x1417e1ff0
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

template<typename V>
class hkStringMap;

class hkRelocationInfo
{
public:
    struct Local
    {
        unsigned int m_fromOffset;
        unsigned int m_toOffset;
    };

    struct Global
    {
        unsigned int m_fromOffset;
        void*        m_toAddress;
    };

    struct Finish
    {
        unsigned int m_fromOffset;
        const char*  m_className;
    };

    struct Import
    {
        unsigned int m_fromOffset;
        const char*  m_identifier;
    };

    hkRelocationInfo() : m_pool(0) {}
    ~hkRelocationInfo();

    hkArray<Local, hkContainerHeapAllocator>  m_local;
    hkArray<Global, hkContainerHeapAllocator> m_global;
    hkArray<Finish, hkContainerHeapAllocator> m_finish;
    hkArray<Import, hkContainerHeapAllocator> m_imports;
    hkStringMap<int>*                         m_pool;
};

template void hkArrayBase<hkRelocationInfo>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_1417e1ff0

// @f4 0x1417e20e0
// hkRelocationInfo::addLocal   hkrelocationinfo.h:108
namespace f4m_1417e20f0 {
template <typename T, typename Allocator>
class hkStorageStringMap;

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hkRelocationInfo
{
public:
    void addLocal(int fromOffset, int toOffset);

private:
    struct Local
    {
        int m_fromOffset;
        int m_toOffset;

        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
    };
    struct Global;
    struct Finish;
    struct Import;

    hkArray<Local> m_local;
    hkArray<Global> m_global;
    hkArray<Finish> m_finish;
    hkArray<Import> m_imports;
    hkStorageStringMap<int, hkContainerHeapAllocator>* m_pool;
};

// src: PC_PDB_2019 0x1417e20f0
void hkRelocationInfo::addLocal(int fromOffset, int toOffset)
{
    const Local relocation = { fromOffset, toOffset };
    m_local._pushBack(hkContainerHeapAllocator_s_alloc, relocation);
}
}   // namespace f4m_1417e20f0

// @f4 0x1417e2160
// hkArrayBase<hkRelocationInfo>::clear   hkarray.inl:90
namespace f4m_1417e2170 {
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
    // src: PC_PDB_2019 0x1417e2170
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkRelocationInfo
{
public:
    ~hkRelocationInfo();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};


template void hkArrayBase<hkRelocationInfo>::clear();
}   // namespace f4m_1417e2170

// @f4 0x1417e21b0
// hkArray<`anonymous namespace'::WriteLocation,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417e21c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e21c0)

struct hkMemoryAllocator_1417e21c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1417e21c0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417e21c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417e21c0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417e21c0<Elem_1417e21c0>;
}   // namespace f4m_1417e21c0

// @f4 0x1417e2210
// hkArray<hkRelocationInfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417e2220 {
// src: PC_PDB_2019 0x1417e2220

struct hkContainerHeapAllocator
{
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqSize);
    virtual void bufFree(void* buf, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkRelocationInfo
{
public:
    ~hkRelocationInfo();

private:
    struct RelocArray
    {
        void* m_data;
        int m_size;
        int m_capacityAndFlags;
    };

    RelocArray m_imports;
    RelocArray m_locals;
    RelocArray m_globals;
    RelocArray m_finishes;
    void* m_nameMap;
};

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename A>
class hkArray : public hkArrayBase<T>
{
public:
    void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
    T* p = this->m_data;
    for (int i = this->m_size - 1; i >= 0; --i)
        p[i].~T();
    int capacityAndFlags = this->m_capacityAndFlags;
    this->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.bufFree(this->m_data, (capacityAndFlags & 0x3FFFFFFF) * (int)sizeof(T));
    }
    this->m_data = 0;
    this->m_capacityAndFlags = (int)0x80000000u;
}

template class hkArray<hkRelocationInfo, hkContainerHeapAllocator>;
}   // namespace f4m_1417e2220

// @f4 0x1417e2290
// hkArray<hkRelocationInfo::Import,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_1417e22a0 {
class hkRelocationInfo
{
public:
    struct Import
    {
        int m_fromOffset;
        const char* m_identifier;
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x1417e22a0
template <>
hkRelocationInfo::Import& hkArray<hkRelocationInfo::Import, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkRelocationInfo::Import));
    return m_data[m_size++];
}
}   // namespace f4m_1417e22a0

// @f4 0x1417e22e0
// hkSubStreamWriter::flush   hksubstreamwriter.h:48
namespace f4m_1417e22f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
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
};


void hkSubStreamWriter_flush(Object* apArg1)
{
    apArg1->m10->vf6();
}
}   // namespace f4m_1417e22f0

// @f4 0x1417e22f0
// hkPointerMap<void const *,int,hkContainerHeapAllocator>::get   hkpointermap.h:191
namespace f4m_1417e2300 {
typedef unsigned __int64 hkUlong;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    bool operator==(hkResultEnum e) const { return m_enum == e; }

    hkResultEnum m_enum;
};

struct hkContainerHeapAllocator;

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkResult get(KEY key, VAL* out) const;

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x1417e2300
    hkResult get(K key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

typedef const void* ConstVoidPtr;

template hkResult hkPointerMap<ConstVoidPtr, int, hkContainerHeapAllocator>::get(ConstVoidPtr key, int* out) const;
}   // namespace f4m_1417e2300

// @f4 0x1417e2460
// hkStringMap<unsigned int,hkContainerHeapAllocator>::hasKey   hkstringmap.h:75
namespace f4m_1417e2470 {
extern uint64_t hkCachedHashMap_findKey(uint64_t, uint64_t);
extern void hkCachedHashMap_isValid(uint64_t, uint64_t, uint64_t);

uint64_t hkStringMap_hasKey(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t value1;

  value1 = hkCachedHashMap_findKey((uint64_t)(argument1), (uint64_t)(argument3));
  hkCachedHashMap_isValid((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value1));
  return argument2;
}
}   // namespace f4m_1417e2470

// @f4 0x1417e24a0
// hkSubStreamWriter::isOk   hksubstreamwriter.h:38
namespace f4m_1417e24b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};


void* hkSubStreamWriter_isOk(Object* apArg1, void* apArg2)
{
    apArg1->m10->vf4(apArg2);
    return apArg2;
}
}   // namespace f4m_1417e24b0

// @f4 0x1417e24d0
// hkArray<hkRelocationInfo::Local,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1417e24e0 {
// hkArray_pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack(const uint64_t& t);
}   // namespace f4m_1417e24e0

// @f4 0x1417e2580
// hkSubStreamWriter::seek   hksubstreamwriter.h:58
namespace f4m_1417e2590 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

uint64_t hkSubStreamWriter_seek(int64_t argument1,uint64_t argument2,uint64_t argument3,int argument4)
{
  if (argument4 == 0) {
    argument3 = (uint64_t)(uint32_t)((int)argument3 + *(int *)(argument1 + 0x18));
  }
  ((Callback3V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x10) + 0x40)))((uint64_t)(*(int64_t **)(argument1 + 0x10)), (uint64_t)(argument2), (uint64_t)(argument3));
  return argument2;
}
}   // namespace f4m_1417e2590

// @f4 0x1417e25b0
// hkSubStreamWriter::seekTellSupported   hksubstreamwriter.h:53
namespace f4m_1417e25c0 {
// src: PC_PDB_2019 0x1417e25c0

// The Havok stream writer classes are not part of the shared headers, so the part of them this
// override needs is declared here.

// The engine's own boolean: one byte, handed back through the caller's buffer.
class hkBool
{
public:
    hkBool(bool value) : m_bool(value ? 1 : 0)
    {
    }

    hkBool(const hkBool& other) : m_bool(other.m_bool)
    {
    }

    char m_bool;
};

// The stream writer base: the virtual table and the media type the writer handles. The seek
// support query is slot 7 of that table, at 0x38.
class hkStreamWriter
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void Unk_28();
    virtual void Unk_30();

    virtual hkBool seekTellSupported() const;   // 0x38

    unsigned __int64 m_state;     // 0x08
};

// A writer that writes into another writer, used while building a sub-stream.
class hkSubStreamWriter : public hkStreamWriter
{
public:
    virtual hkBool seekTellSupported() const;

    hkStreamWriter* m_pWriter;    // 0x10
};

// The wrapped writer decides whether seeking is possible.
hkBool hkSubStreamWriter::seekTellSupported() const
{
    return m_pWriter->seekTellSupported();
}
}   // namespace f4m_1417e25c0

// @f4 0x1417e25d0
// hkArray<char,hkContainerHeapAllocator>::setSize   hkarray.h:349
namespace f4m_1417e25e0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1417e25e0
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<char, hkContainerHeapAllocator>::setSize(int n, char const& fill);
}   // namespace f4m_1417e25e0

// @f4 0x1417e2660
// hkArray<hkRelocationInfo::Global,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_1417e2670 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_1417e2670 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_1417e2670 {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1417e2670
template <>
void hkArray<Elem_1417e2670, Alloc_1417e2670>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1417e2670::get(), this, newCap, static_cast<int>(sizeof(Elem_1417e2670)));
    }
    m_size = n;
}
}   // namespace f4m_1417e2670

// @f4 0x1417e26c0
// hkArray<`anonymous namespace'::WriteLocation,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_1417e26d0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_1417e26d0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_1417e26d0 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1417e26d0
template <>
void hkArray<Elem_1417e26d0, Alloc_1417e26d0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1417e26d0::get(), this, newCap, static_cast<int>(sizeof(Elem_1417e26d0)));
    }
    m_size = n;
}
}   // namespace f4m_1417e26d0

// @f4 0x1417e2720
// hkArray<hkPackfileSectionHeader,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_1417e2730 {
struct hkResult { hkResult() {} int res; };
class hkMemoryAllocator;
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int n, int elemSize);

    template <typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
            new (t + i) T;
    }
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkString_memSet(void* dest, int value, int count) throw();     // hkString::memSet

struct hkPackfileSectionHeader
{
    hkPackfileSectionHeader() throw() { hkString_memSet(m_sectionTag, 0, 8); }

    char m_sectionTag[0x40];
};

template <typename T>
struct hkArray
{
    void reserve(int n)
    {
        int capacity = m_capacityAndFlags & 0x3fffffff;
        if (capacity < n)
        {
            int grown = capacity * 2;
            if (n < grown)
                n = grown;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, n, sizeof(T));
        }
    }

    void hkArray_setSize(int size);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1417e2730
template <>
void hkArray<hkPackfileSectionHeader>::hkArray_setSize(int size)
{
    reserve(size);
    hkArrayUtil::construct(m_data + m_size, size - m_size);
    m_size = size;
}
}   // namespace f4m_1417e2730

// @f4 0x1417e27c0
// hkArray<hkRelocationInfo,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_1417e27d0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1417e27d0
    void setSize(int n)
    {
        this->_setSize(Allocator::get(this), n);
    }

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

template<typename V>
class hkStringMap;

class hkRelocationInfo
{
public:
    struct Local
    {
        unsigned int m_fromOffset;
        unsigned int m_toOffset;
    };

    struct Global
    {
        unsigned int m_fromOffset;
        void*        m_toAddress;
    };

    struct Finish
    {
        unsigned int m_fromOffset;
        const char*  m_className;
    };

    struct Import
    {
        unsigned int m_fromOffset;
        const char*  m_identifier;
    };

    hkRelocationInfo() : m_pool(0) {}
    ~hkRelocationInfo();

    hkArray<Local, hkContainerHeapAllocator>  m_local;
    hkArray<Global, hkContainerHeapAllocator> m_global;
    hkArray<Finish, hkContainerHeapAllocator> m_finish;
    hkArray<Import, hkContainerHeapAllocator> m_imports;
    hkStringMap<int>*                         m_pool;
};

template void hkArray<hkRelocationInfo, hkContainerHeapAllocator>::setSize(int n);
}   // namespace f4m_1417e27d0

// @f4 0x1417e28d0
// hkArray<hkRelocationInfo::Finish,hkContainerHeapAllocator>::swap   hkarray.inl:590
namespace f4m_1417e28e0 {
void hkArray_swap(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_1417e28e0

// @f4 0x1417e2900
// hkArray<hkRelocationInfo::Global,hkContainerHeapAllocator>::swap   hkarray.inl:590
namespace f4m_1417e2910 {
void hkArray_swap_2(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_1417e2910

// @f4 0x1417e2930
// hkArray<hkRelocationInfo::Import,hkContainerHeapAllocator>::swap   hkarray.inl:590
namespace f4m_1417e2940 {
void hkArray_swap_3(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_1417e2940

// @f4 0x1417e2960
// hkSubStreamWriter::tell   hksubstreamwriter.h:67
namespace f4m_1417e2970 {
// src: PC_PDB_2019 0x1417e2970

// The Havok stream writer classes are not part of the shared headers, so the part of them this
// override needs is declared here.

// The stream writer base: the virtual table and the media type the writer handles. The position
// query is slot 9 of that table, at 0x48.
class hkStreamWriter
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void Unk_28();
    virtual void Unk_30();
    virtual void Unk_38();
    virtual void Unk_40();

    virtual int tell() const;     // 0x48

    unsigned __int64 m_state;     // 0x08
};

// A writer that writes into another writer, used while building a sub-stream: the position it
// reports is relative to where the sub-stream started.
class hkSubStreamWriter : public hkStreamWriter
{
public:
    virtual int tell() const;

    hkStreamWriter* m_pWriter;    // 0x10
    int m_startOffset;            // 0x18
};

// The wrapped writer's position, shifted back to the start of the sub-stream.
int hkSubStreamWriter::tell() const
{
    return m_pWriter->tell() - m_startOffset;
}
}   // namespace f4m_1417e2970

// @f4 0x1417e2980
// hkSubStreamWriter::write   hksubstreamwriter.h:43
namespace f4m_1417e2990 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
};


void hkSubStreamWriter_write(Object* apArg1)
{
    apArg1->m10->vf5();
}
}   // namespace f4m_1417e2990
