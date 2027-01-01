#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <string.h>
#include <new>
#include <windows.h>

// @f4 0x1419c91c0
// hkObjectCopier::areMembersCompatible   hkobjectcopier.cpp:290
namespace f4m_1419c91d0 {
uint64_t hkObjectCopier_areMembersCompatible(uint64_t argument1,int64_t argument2,int64_t argument3)
{
  if ((*(char *)(argument2 + 0x18) == *(char *)(argument3 + 0x18)) &&
     ((*(char *)(argument2 + 0x19) == *(char *)(argument3 + 0x19) ||
      (*(char *)(argument2 + 0x18) == '\x18')))) {
    return 1;
  }
  return 0;
}
}   // namespace f4m_1419c91d0

// @f4 0x1419cb080
// objectCopier_calcCArraySize   hkobjectcopier.cpp:86
namespace f4m_1419cb090 {
class hkClassMember
{
public:
    int getCstyleArraySize() const;
};

// src: PC_PDB_2019 0x1419cb090
int objectCopier_calcCArraySize(const hkClassMember* member)
{
    if (member->getCstyleArraySize())
        return member->getCstyleArraySize();
    return 1;
}
}   // namespace f4m_1419cb090

// @f4 0x1419cb0b0
// writeZeros   hkobjectcopier.cpp:91
namespace f4m_1419cb0c0 {
class hkOArchive {
public:
    int writeRaw(const void* buf, int nbytes);
};

int writeZeros_f(hkOArchive& ar, int size, hkArray<hkUint8>& buf) {
    buf.setSize(size, 0);
    return ar.writeRaw(buf.begin(), size);
}
}   // namespace f4m_1419cb0c0

// @f4 0x1419cb150
// writeUlongArray   hkobjectcopier.cpp:188
namespace f4m_1419cb160 {
class hkOArchive {
public:
    void writeArrayGeneric(const void* data, int elemSize, int count);
};

void writeUlongArray_f(hkOArchive& oa, int elemSize, int count, const hkUint64* ptrs) {
    if (elemSize == 8) {
        oa.writeArrayGeneric(ptrs, elemSize, count);
        return;
    }
    hkUint32* buf = hkAllocateStack<hkUint32>(count);
    for (int i = 0; i < count; ++i) {
        buf[i] = (hkUint32)ptrs[i];
    }
    oa.writeArrayGeneric(buf, elemSize, count);
    hkDeallocateStack<hkUint32>(buf, count);
}
}   // namespace f4m_1419cb160

// @f4 0x1419cb450
// saveCstring   hkobjectcopier.cpp:674
namespace f4m_1419cb460 {
class hkMemoryAllocator { public: virtual void Slot0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator singleton

struct hkResult
{
    hkResult() {}
    enum Enum { HK_SUCCESS = 0, HK_FAILURE = 1 };
    int m_enum;
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

namespace hkString
{
    int strLen(const char* s);
}

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    static void copy(T* dest, const T* src, int count) { while (count--) *dest++ = *src++; }
    void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        copy(m_data + m_size, &t, 1);
        ++m_size;
    }
};

class hkStreamWriter
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual int tell() const;       // 0x48
};

class hkOArchive
{
public:
    hkStreamWriter* getStreamWriter();
    int writeRaw(const void* buf, int nbytes);
};

struct hkObjectCopierFixup
{
    int m_fromOffset;
    int m_toOffset;
};

void objectCopierPadUp_f(hkStreamWriter* writer, int alignment);   // objectCopierPadUp

// src: PC_PDB_2019 0x1419cb460
hkResult saveCstring(const char* dataIn, int klassMemOffset, int extrasStart, hkOArchive& dataOut, hkArray<hkObjectCopierFixup>& fixups)
{
    objectCopierPadUp_f(dataOut.getStreamWriter(), 2);
    hkStreamWriter* writer = dataOut.getStreamWriter();
    hkObjectCopierFixup fixup;
    fixup.m_fromOffset = klassMemOffset;
    fixup.m_toOffset = extrasStart + writer->tell();
    fixups.pushBack(fixup);
    dataOut.writeRaw(dataIn, hkString::strLen(dataIn) + 1);
    hkResult result;
    result.m_enum = hkResult::HK_SUCCESS;
    return result;
}
}   // namespace f4m_1419cb460

// @f4 0x1419cb5f0
// `anonymous namespace'::min2<int>   hkobjectcopier.cpp:35
namespace f4m_1419cb600 {
int min2_f(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_1419cb600
