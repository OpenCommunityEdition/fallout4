#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <wchar.h>
#include "BSSpinLock.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <new>
#include "BSTArray.h"

// @f4 0x141b41a50
// BSStringPool::InitSDM   bsfixedstring.cpp:888
namespace f4m_141b41a60 {
// Does nothing (an empty override or callback).
void BSStringPool_InitSDM()
{
}
}   // namespace f4m_141b41a60

// @f4 0x141b41a60
// BSStringPool::IterationCallback::~IterationCallback   bsfixedstring.cpp:955
namespace f4m_141b41a70 {
// The destructor of BSStringPool::IterationCallback: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSStringPool {
// src: RTTI
class IterationCallback {
public:
    virtual ~IterationCallback();
};
}

BSStringPool::IterationCallback::~IterationCallback()
{
}
}   // namespace f4m_141b41a70

// @f4 0x141b41e30
// BSFixedString::BSFixedString   bsfixedstring.cpp:1002
namespace f4m_141b41e40 {
void* BSFixedString_ctor_3(void* rcx, void* rdx)
{
    void* temp = *static_cast<void**>(rdx);
    *static_cast<void**>(rcx) = temp;
    *static_cast<void**>(rdx) = nullptr;
    return rcx;
}
}   // namespace f4m_141b41e40

// @f4 0x141b41e50
// BSFixedString::~BSFixedString   bsfixedstring.cpp:970
namespace f4m_141b41e60 {
void BSStringPool_Entry_Release();

void BSFixedString_dtor(void)
{
    BSStringPool_Entry_Release();
    return;
}
}   // namespace f4m_141b41e60

// @f4 0x141b41fb0
// BSFixedString::operator=   bsfixedstring.cpp:1057
namespace f4m_141b41fc0 {
extern "C" void* BSFixedString_op_assign_3(void* dest, void* src)
{
    void* src_val = *static_cast<void**>(src);
    void* dest_val = *static_cast<void**>(dest);

    if (src_val != dest_val)
    {
        *static_cast<void**>(dest) = src_val;
        *static_cast<void**>(src) = dest_val;
    }

    return dest;
}
}   // namespace f4m_141b41fc0

// @f4 0x141b42000
// BSFixedString::operator!   bsfixedstring.cpp:1075
namespace f4m_141b42010 {
struct Object_141b42010
{
    bool BSFixedString_op_not() const;

    void* value; // 0x00
};

// Compares the field with zero.
bool Object_141b42010::BSFixedString_op_not() const
{
    return value == NULL;
}
}   // namespace f4m_141b42010

// @f4 0x141b420f0
// operator!=   bsfixedstring.cpp:1108
namespace f4m_141b42100 {
unsigned char op_equals();

bool op_differs()
{
    unsigned char result = op_equals();
    return result == 0;
}
}   // namespace f4m_141b42100

// @f4 0x141b42110
// operator==   bsfixedstring.cpp:1117
namespace f4m_141b42120 {
// src: reasoned name

void* op_equals(void*, void*);

void* op_equals_2(char* rcx, char* rdx)
{
    return op_equals(rdx, rcx);
}
}   // namespace f4m_141b42120

// @f4 0x141b42130
// operator!=   bsfixedstring.cpp:1126
namespace f4m_141b42140 {
uint8_t op_equals(void*, void*);

bool op_differs_2(void* object, void* object2)
{
    return op_equals(object2, object) == 0;
}
}   // namespace f4m_141b42140

// @f4 0x141b425f0
// operator!=   bsfixedstring.cpp:1279
namespace f4m_141b42600 {
unsigned char op_equals_3();

bool op_differs_3()
{
    unsigned char result = op_equals_3();
    return result == 0;
}
}   // namespace f4m_141b42600

// @f4 0x141b42630
// operator!=   bsfixedstring.cpp:1297
namespace f4m_141b42640 {
uint8_t op_equals_3(void*, void*);

bool op_differs_4(void* object, void* object2)
{
    return op_equals_3(object2, object) == 0;
}
}   // namespace f4m_141b42640

// @f4 0x141b427b0
// BSFixedStringCS::BSFixedStringCS   bsfixedstring.cpp:1335
namespace f4m_141b427c0 {
extern "C" void* BSFixedStringCS_ctor_3(void* dest, void* src)
{
    *(uint64_t*)dest = *(uint64_t*)src;
    *(uint64_t*)src = 0;

    return dest;
}
}   // namespace f4m_141b427c0

// @f4 0x141b427d0
// BSFixedStringCS::~BSFixedStringCS   bsfixedstring.cpp:1313
namespace f4m_141b427e0 {
void BSStringPool_Entry_Release();

void BSFixedStringCS_dtor(void)
{
    BSStringPool_Entry_Release();
    return;
}
}   // namespace f4m_141b427e0

// @f4 0x141b428b0
// BSFixedStringCS::operator=   bsfixedstring.cpp:1378
namespace f4m_141b428c0 {
extern "C" void BSStringPool_Entry_Release(void* self);

extern "C" void* BSFixedStringCS_op_assign_2(void* self, void** other)
{
    void* value = *other;
    if (value != *reinterpret_cast<void**>(self)) {
        BSStringPool_Entry_Release(self);
        *reinterpret_cast<void**>(self) = *other;
        *other = nullptr;
    }
    return self;
}
}   // namespace f4m_141b428c0

// @f4 0x141b42920
// BSFixedStringCS::operator!   bsfixedstring.cpp:1398
namespace f4m_141b42930 {
struct Object_141b42930
{
    bool BSFixedStringCS_op_not() const;

    void* value; // 0x00
};

// Compares the field with zero.
bool Object_141b42930::BSFixedStringCS_op_not() const
{
    return value == NULL;
}
}   // namespace f4m_141b42930

// @f4 0x141b42a10
// operator!=   bsfixedstring.cpp:1431
namespace f4m_141b42a20 {
unsigned char op_equals_4();

bool op_differs_5()
{
    unsigned char result = op_equals_4();
    return result == 0;
}
}   // namespace f4m_141b42a20

// @f4 0x141b42a30
// operator==   bsfixedstring.cpp:1440
namespace f4m_141b42a40 {
// src: reasoned name

void* op_equals_4(void*, void*);

void* op_equals_5(char* rcx, char* rdx)
{
    return op_equals_4(rdx, rcx);
}
}   // namespace f4m_141b42a40

// @f4 0x141b42a50
// operator!=   bsfixedstring.cpp:1449
namespace f4m_141b42a60 {
uint8_t op_equals_4(void*, void*);

bool op_differs_6(void* object, void* object2)
{
    return op_equals_4(object2, object) == 0;
}
}   // namespace f4m_141b42a60

// @f4 0x141b42bd0
// BSFixedStringWCS::BSFixedStringWCS   bsfixedstring.cpp:1487
namespace f4m_141b42be0 {
extern "C" void* BSFixedStringWCS_ctor_2(void* dest, void* src)
{
    *(uint64_t*)dest = *(uint64_t*)src;
    *(uint64_t*)src = 0;

    return dest;
}
}   // namespace f4m_141b42be0

// @f4 0x141b42bf0
// BSFixedStringWCS::~BSFixedStringWCS   bsfixedstring.cpp:1465
namespace f4m_141b42c00 {
void BSStringPool_Entry_Release();

void BSFixedStringWCS_dtor(void)
{
    BSStringPool_Entry_Release();
    return;
}
}   // namespace f4m_141b42c00

// @f4 0x141b42cd0
// BSFixedStringWCS::operator=   bsfixedstring.cpp:1509
namespace f4m_141b42ce0 {
extern "C" void BSStringPool_Entry_Release(void* self);

extern "C" void* BSFixedStringWCS_op_assign_2(void* self, void** other)
{
    void* value = *other;
    if (value != *reinterpret_cast<void**>(self)) {
        BSStringPool_Entry_Release(self);
        *reinterpret_cast<void**>(self) = *other;
        *other = nullptr;
    }
    return self;
}
}   // namespace f4m_141b42ce0

// @f4 0x141b42d40
// BSFixedStringWCS::operator!   bsfixedstring.cpp:1549
namespace f4m_141b42d50 {
struct Object_141b42d50
{
    bool BSFixedStringWCS_op_not() const;

    void* value; // 0x00
};

// Compares the field with zero.
bool Object_141b42d50::BSFixedStringWCS_op_not() const
{
    return value == NULL;
}
}   // namespace f4m_141b42d50

// @f4 0x141b42e30
// operator!=   bsfixedstring.cpp:1582
namespace f4m_141b42e40 {
unsigned char op_equals_6();

bool op_differs_7()
{
    unsigned char result = op_equals_6();
    return result == 0;
}
}   // namespace f4m_141b42e40

// @f4 0x141b42e70
// operator!=   bsfixedstring.cpp:1600
namespace f4m_141b42e80 {
uint8_t op_equals_6(void*, void*);

bool op_differs_8(void* object, void* object2)
{
    return op_equals_6(object2, object) == 0;
}
}   // namespace f4m_141b42e80

// @f4 0x141b42ed0
// UnitTestBSFixedString   bsfixedstring.cpp:1606
namespace f4m_141b42ee0 {
// Does nothing (an empty override or callback).
void UnitTestBSFixedString()
{
}
}   // namespace f4m_141b42ee0

// @f4 0x141b43220
// BSStringPool::Entry::CreateAfter   bsfixedstring.cpp:500
namespace f4m_141b43230 {
class BSStringPool
{
public:
    class Entry
    {
    public:
        static void CreateAfter(Entry*& apResult, Entry* apPrevEntry, const void* apString,
                                unsigned int auiStringLength, unsigned int auiLenInBytesWithNull,
                                bool abIsWChar);
        static Entry* Allocate(unsigned int auiStringLength, unsigned int auiLenInBytesWithNull);

        Entry* pLeft;
        volatile unsigned int uiFlags;
        uint32_t pad0c;
        unsigned __int64 uiLengthOrPtr;
    };
};

// src: PC_PDB_2019 0x141b43230
void BSStringPool::Entry::CreateAfter(Entry*& apResult, Entry* apPrevEntry, const void* apString,
                                      unsigned int auiStringLength,
                                      unsigned int auiLenInBytesWithNull, bool abIsWChar)
{
    Entry* newEntry = Allocate(auiStringLength, auiLenInBytesWithNull);
    if (auiStringLength != 0) {
        memcpy_s(newEntry + 1, auiLenInBytesWithNull, apString, auiLenInBytesWithNull);
    }

    // Keep the previous entry's high flag bits and start the new entry with a reference count of one.
    unsigned int uiFlags = ((apPrevEntry->uiFlags / 65536u) * 65536u) | 1u;
    if (apPrevEntry != nullptr) {
        uiFlags |= static_cast<unsigned int>(abIsWChar) << 15;
    }
    newEntry->uiFlags = uiFlags;
    newEntry->pLeft = apPrevEntry->pLeft;
    apResult = apPrevEntry->pLeft = newEntry;
}
}   // namespace f4m_141b43230

// @f4 0x141b43450
// BSStringPool::Entry::CreateNoLink   bsfixedstring.cpp:560
namespace f4m_141b43460 {
// BSStringPool::Entry  // src: PDB 1.10.155
struct BSStringPoolEntry {
    BSStringPoolEntry* pLeft;
    unsigned int uiFlags;
    unsigned __int64 uiLengthOrPtr;
};

// BSStringPool::Entry::Allocate  // src: PDB 1.10.155
extern "C" BSStringPoolEntry* BSStringPool_Entry_Allocate(unsigned int auiStringLength, unsigned int auiLenInBytesWithNull);

// BSStringPool::Entry::CreateNoLink  // src: PDB 1.10.155
void BSStringPool_Entry_CreateNoLink(BSStringPoolEntry** apResult, const void* apString, unsigned int auiStringLength, unsigned int auiLenInBytesWithNull)
{
    BSStringPoolEntry* entry = BSStringPool_Entry_Allocate(auiStringLength, auiLenInBytesWithNull);
    if (auiStringLength != 0) {
        memcpy_s(&entry[1], auiLenInBytesWithNull, apString, auiLenInBytesWithNull);
        *apResult = entry;
    } else {
        *apResult = entry;
    }
}
}   // namespace f4m_141b43460

// @f4 0x141b43560
// `anonymous namespace'::GenerateCaseInsensitiveCRC   bsfixedstring.cpp:635
namespace f4m_141b43570 {
extern "C" __declspec(dllimport) uint64_t tolower(...);

extern uint8_t usCRCTable_f;

int GenerateCaseInsensitiveCRC_f(uint16_t *a1,char *a2)
{
    char v1;
    int v2;
    uint32_t v3;
    int v4;

    v1 = *a2;
    v3 = 0;
    v4 = 0;
    if (v1 != '\0') {
        do {
            a2 = a2 + 1;
            v2 = (int)(tolower((int)v1));
            v3 = (uint32_t)*(uint16_t *)(&usCRCTable_f + (uint64_t)(((int)(char)v2 ^ v3) & 0xff) * 2) ^ v3 >> 8;
            v4 = v4 + 1;
            v1 = *a2;
        } while (v1 != '\0');
        *a1 = (short)v3;
    }
    else {
        *a1 = 0;
    }
    return v4;
}
}   // namespace f4m_141b43570

// @f4 0x141b435f0
// `anonymous namespace'::GenerateCaseSensitiveCRC   bsfixedstring.cpp:659
namespace f4m_141b43600 {
extern const unsigned short usCRCTable_f[256];

// src: PC_PDB_2019 0x141b43600 (nonymous namespace'::GenerateCaseSensitiveCRC; ?A0x namespace hash cannot be reproduced)
unsigned int GenerateCaseSensitiveCRC_f(unsigned short& ausCRC, const char* apString)
{
    unsigned int crc = 0;
    unsigned int i = 0;
    for (const char* p = apString; *p; ++p, ++i)
        crc = usCRCTable_f[(crc ^ *p) & 0xFF] ^ (crc >> 8);
    ausCRC = (unsigned short)crc;
    return i;
}
}   // namespace f4m_141b43600
