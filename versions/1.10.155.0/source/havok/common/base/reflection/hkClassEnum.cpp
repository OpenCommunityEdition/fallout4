#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>
#include <algorithm>

// @f4 0x1417c5250
// hkClassEnum::getNameOfValue   hkclassenum.cpp:46
namespace f4m_1417c5260 {
// Havok's yes/no answer: a class so that it is returned through a buffer.
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

class hkResult
{
public:
    hkResult(hkResultEnum eResult) : m_enum(eResult) {}
    hkResult(const hkResult& arOther) : m_enum(arOther.m_enum) {}

    hkResultEnum m_enum;             // 0x00
};

// One named value of an enum class.
struct Item
{
    int m_value;                     // 0x00
    int m_pad;                       // 0x04
    const char* m_name;              // 0x08
};

// src: PC_PDB_2019 0x1417c5260 (Havok/Base/Reflection/hkClassEnum.cpp)
class hkClassEnum
{
public:
    hkResult getNameOfValue(int val, const char** name) const;

    const char* m_name;              // 0x00
    const Item* m_items;             // 0x08
    int m_numItems;                  // 0x10
    void* m_pAttributes;             // 0x18
    uint32_t m_uiFlags;              // 0x20
};

// Looks the value up and hands back its name.
hkResult hkClassEnum::getNameOfValue(int val, const char** name) const
{
    for (int i = 0; i < m_numItems; ++i)
    {
        if (m_items[i].m_value == val)
        {
            *name = m_items[i].m_name;
            return HK_SUCCESS;
        }
    }

    return HK_FAILURE;
}
}   // namespace f4m_1417c5260

// @f4 0x1417c52c0
// hkClassEnum::getValueOfName   hkclassenum.cpp:59
namespace f4m_1417c52d0 {
// hkClassEnum::getValueOfName
// src: PC_PDB_2019 0x1417c52d0

class hkClassEnum {
public:
    class Item {
    public:
        const char* getName() const { return m_name; }
        int getValue() const { return m_value; }

    private:
        int m_value;         // 00
        const char* m_name;  // 08
    };

    hkResult getValueOfName(const char* name, int* val) const;

private:
    const char* m_name;         // 00
    const class Item* m_items;  // 08
    int m_numItems;             // 10
};

hkResult hkClassEnum::getValueOfName(const char* name, int* val) const
{
    for (int i = 0; i < m_numItems; ++i) {
        if (hkString::strCasecmp(name, m_items[i].getName()) == 0) {
            *val = m_items[i].getValue();
            return HK_SUCCESS;
        }
    }
    return HK_FAILURE;
}
}   // namespace f4m_1417c52d0

// @f4 0x1417c5360
// hkClassEnum::decomposeFlags   hkclassenum.cpp:16
namespace f4m_1417c5370 {
// src: PC_PDB_2019 0x1417c5370
// Havok/Common/Base/Reflection/hkClassEnum.cpp

enum hkResultEnum
{
    HK_RESULT_SUCCESS = 0,
    HK_RESULT_FAILURE = 1
};

struct hkResult
{
    hkResultEnum m_enum;
    hkResult(hkResultEnum e) : m_enum(e) {}
    operator hkResultEnum() const { return m_enum; }
};

struct hkContainerHeapAllocator {};
class hkMemoryAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, typename Alloc>
class hkArray
{
public:
    T*            m_data;
    int           m_size;
    unsigned int  m_capacityAndFlags;

    void clear() { m_size = 0; }

    void pushBack(const T& value)
    {
        if (m_size == (int)(m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        m_data[m_size++] = value;
    }
};

class hkCustomAttributes;

class hkClassEnum
{
public:
    struct Item
    {
        int         m_value;
        const char* m_name;
    };

    hkResult decomposeFlags(int flagValue, hkArray<const char*, hkContainerHeapAllocator>& bitsOut, int& bitsOver) const;

private:
    const char*           m_name;
    const Item*           m_items;
    int                   m_numItems;
    hkCustomAttributes*   m_attributes;
    unsigned int          m_flags;
};

hkResult hkClassEnum::decomposeFlags(int flagValue, hkArray<const char*, hkContainerHeapAllocator>& bitsOut, int& bitsOver) const
{
    bitsOut.clear();

    for (int i = m_numItems - 1; i >= 0; --i)
    {
        if (flagValue == 0)
            break;

        const Item& item = m_items[i];
        int iValue = item.m_value;

        if ((iValue & flagValue) == iValue)
        {
            const char* pName = item.m_name;
            bitsOut.pushBack(pName);
            flagValue &= ~iValue;
        }
    }

    bitsOver = flagValue;
    return hkResult(flagValue == 0 ? HK_RESULT_SUCCESS : HK_RESULT_FAILURE);
}
}   // namespace f4m_1417c5370

// @f4 0x1417c5440
// hkClassEnum::getSignature   hkclassenum.cpp:72
namespace f4m_1417c5450 {
struct CrcWriter_1417c5450
{
    void* unk00;                      
    uint32_t unk08;                   
    uint32_t unk0c;                   
    uint32_t crc;                     
};

extern void* DAT_142dbc708[];

void hkClassEnum_writeSignature(void* data, CrcWriter_1417c5450* writer);

uint32_t hkClassEnum_getSignature(void* data)
{
    CrcWriter_1417c5450 writer;
    writer.unk08 = 0xffff0001;
    writer.unk00 = DAT_142dbc708;
    writer.crc = 0xffffffff;
    hkClassEnum_writeSignature(data, &writer);
    return ~writer.crc;
}
}   // namespace f4m_1417c5450

// @f4 0x1417c5480
// hkClassEnum::writeSignature   hkclassenum.cpp:79
namespace f4m_1417c5490 {
extern uint64_t hkString_strLen(uint64_t);
extern void hkOArchive_ctor(uint64_t, uint64_t, uint64_t);
extern void hkOArchive_dtor(uint64_t);
extern void hkOArchive_write32(uint64_t, uint32_t);
extern void hkOArchive_writeRaw(uint64_t, uint64_t, uint32_t);

void hkClassEnum_writeSignature(uint64_t *argument1,uint64_t argument2)
{
  int value1;
  uint64_t value2;
  int64_t value3;
  uint32_t value4;
  int64_t value5;
  int64_t value6;
  uint8_t buffer38 [32];

  hkOArchive_ctor((uint64_t)(buffer38), (uint64_t)(argument2), (uint64_t)(0));
  value2 = *argument1;
  value4 = (uint32_t)hkString_strLen((uint64_t)(value2));
  hkOArchive_writeRaw((uint64_t)(buffer38), (uint64_t)(value2), (uint32_t)(value4));
  value1 = *(int *)(argument1 + 2);
  value6 = (int64_t)value1;
  if (0 < value1) {
    value5 = 0;
    do {
      value3 = argument1[1];
      value2 = *(uint64_t *)(value3 + 8 + value5);
      value4 = (uint32_t)hkString_strLen((uint64_t)(value2));
      hkOArchive_writeRaw((uint64_t)(buffer38), (uint64_t)(value2), (uint32_t)(value4));
      hkOArchive_write32((uint64_t)(buffer38), (uint32_t)(*(uint32_t *)(value3 + value5)));
      value5 = value5 + 0x10;
      value6 = value6 + -1;
    } while (value6 != 0);
  }
  hkOArchive_write32((uint64_t)(buffer38), (uint32_t)(value1));
  hkOArchive_dtor((uint64_t)(buffer38));
  return;
}
}   // namespace f4m_1417c5490

// @f4 0x1417c5590
// hkArray<char const *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1417c55a0 {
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
}   // namespace f4m_1417c55a0
