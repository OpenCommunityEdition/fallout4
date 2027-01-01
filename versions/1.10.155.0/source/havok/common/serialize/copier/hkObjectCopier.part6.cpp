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

// @f4 0x1419cba70
// hkRelocationInfo::addFinish   hkrelocationinfo.h:120
namespace f4m_1419cba80 {
class Allocator;
struct ElementArray_1419c75b0;

union FirstValue_1419cba80
{
    uint32_t low;     
    uint64_t full;    
    uint8_t pad[16];  
};

struct PairEntry_1419cba80
{
    uint64_t first;   
    uint64_t second;  
};

struct PairArray_1419cba80
{
    PairEntry_1419cba80* data;  
    int32_t size;               
    uint32_t capacity;          
};

struct PairOwner_1419cba80
{
    uint32_t unk00;  
    uint32_t unk04;  
    uint32_t unk08;  
    uint32_t unk0c;  
    uint32_t unk10;  
    uint32_t unk14;  
    uint32_t unk18;  
    uint32_t unk1c;  
    uint32_t unk20;  
    uint32_t unk24;  
    uint32_t unk28;  
    uint32_t unk2c;  
};

extern Allocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,ElementArray_1419c75b0*,uint32_t);

void hkRelocationInfo_addFinish(PairOwner_1419cba80* owner, uint32_t first, uint64_t second)
{
    uint32_t capacity = owner->unk2c;
    PairArray_1419cba80* array = (PairArray_1419cba80*)&owner->unk20;

    FirstValue_1419cba80 key;
    key.low = first;

    if (array->size == (int32_t)(capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (ElementArray_1419c75b0*)array, 0x10);

    PairEntry_1419cba80* entry = array->data + array->size;
    entry->first = key.full;
    entry->second = second;
    ++array->size;
}
}   // namespace f4m_1419cba80

// @f4 0x1419cbad0
// hkRelocationInfo::addGlobal   hkrelocationinfo.h:114
namespace f4m_1419cbae0 {
// Havok 2014.1 hkRelocationInfo.h
template<typename T, typename A> class hkStorageStringMap;

class hkRelocationInfo
{
public:
	struct Local
	{
		int m_fromOffset;
		int m_toOffset;
	};

	struct Global
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		Global(int f, void* ta, const hkClass* k, hkBool32 related)
			: m_fromOffset(f),
			  m_toAddress(ta),
			  m_toClass(k),
			  m_related(related)
		{
		}
		int m_fromOffset;
		void* m_toAddress;
		const hkClass* m_toClass;
		hkBool32 m_related;
	};

	struct Finish
	{
		int m_fromOffset;
		const char* m_className;
	};

	struct Import
	{
		int m_fromOffset;
		const char* m_identifier;
	};

	void addGlobal(int fromOffset, void* toAddr, const hkClass* klass, hkBool32 related);

	hkArray<Local> m_local;
	hkArray<Global> m_global;
	hkArray<Finish> m_finish;
	hkArray<Import> m_imports;
	hkStorageStringMap<int, hkContainerHeapAllocator>* m_pool;
};

// src: PC_PDB_2019 0x1419cbae0
void hkRelocationInfo::addGlobal(int fromOffset, void* toAddr, const hkClass* klass, hkBool32 related)
{
	m_global.pushBack(Global(fromOffset, toAddr, klass, related));
}
}   // namespace f4m_1419cbae0
