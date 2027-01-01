#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14174a0d0
// hkNativePackfileUtils::load   hknativepackfileutils.cpp:129
namespace f4m_14174a0e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58;
};

struct Object2
{
    virtual void vf0();
    virtual Object5* vf1(int);
};

struct Object3
{
    uint8_t pad0[0x28];
    Object4* m28;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    void* m0;
    unsigned int m8;
    uint8_t padc[0x4];
    unsigned char m10;
    uint8_t pad11[0xf];
    void* m20;
    void* m28;
};

struct Object6
{
    void* m0;
    int m8;
    unsigned int mc;
};

struct Object7
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct StackObj30
{
    Object3* m0;
    int m8;
    unsigned int mc;
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142dc3438[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkArrayUtil_reserve(void*, void*, void*, int, int);
int hkNativePackfileUtils_getRequiredBufferSize(void*, int);
void* hkNativePackfileUtils_load(void*, int, void*, int, void*);
void* hkArray_swap(Object6*, void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

Object5* hkNativePackfileUtils_load_2(void* apArg1, int apArg2, void* apArg3)
{
    StackObj30 tmp;
    int tmp2;
    tmp.mc = 0x80000000;
    tmp.m0 = 0;
    tmp.m8 = 0;
    int result = hkNativePackfileUtils_getRequiredBufferSize(apArg1, apArg2);
    int cap = (int)(tmp.mc & 0x3fffffff);
    if (cap < result)
    {
        int doubled = cap + cap;
        int reserveSize = result < doubled ? doubled : result;
        hkArrayUtil_reserve(&tmp2, &hkContainerHeapAllocator_s_alloc, &tmp, reserveSize, 1);
    }
    tmp.m8 = result;
    void* result3 = hkNativePackfileUtils_load(apArg1, apArg2, tmp.m0, result, apArg3);
    Object* result4 = (Object*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Object5* result5 = (Object5*)result4->m58->vf1(0x30);
    Object5* value11;
    if (result5 != 0)
    {
        void* value6 = tmp.m0->m28->m0;
        result5->m0 = DAT_142dc3438;
        result5->m8 = 0xffff0001;
        Object6* sub = (Object6*)&result5->m10;
        sub->m0 = 0;
        sub->m8 = 0;
        sub->mc = 0x80000000;
        result5->m20 = result3;
        result5->m28 = value6;
        hkArray_swap(sub, &tmp);
        value11 = result5;
    }
    else
    {
        value11 = 0;
    }
    tmp.m8 = 0;
    if ((int)tmp.mc >= 0)
    {
        ((Object7*)hkContainerHeapAllocator_s_alloc)->vf4(tmp.m0, (int)(tmp.mc & 0x3fffffff));
    }
    return value11;
}
}   // namespace f4m_14174a0e0

// @f4 0x14174a210
// hkNativePackfileUtils::getRequiredBufferSize   hknativepackfileutils.cpp:170
namespace f4m_14174a220 {
typedef int64_t code_t(...);


uint64_t hkPackfileHeader_getSectionHeader(uint64_t a1,int64_t a2,int a3) throw();
int32_t hkNativePackfileUtils_getRequiredBufferSize(int64_t a1)
{
  uint64_t l1;
  uint32_t u2;
  int32_t i4;
  uint32_t u3;
  
  u2 = 0;
  u3 = 0;
  i4 = 0;
  if (0 < *(int *)(0x14 + a1)) {
    do {
      l1 = hkPackfileHeader_getSectionHeader(a1,a1,i4);
      u3 = u3 + (*(int *)(l1 + 36) - *(int *)(l1 + 0x20)) / 0xc;
      u2 = u2 + ((*(int *)(l1 + 0x2c) + *(int *)(l1 + 24)) - *(int32_t *)(0x24 + l1));
      i4 = i4 + 1;
    } while (i4 < *(int *)(20 + a1));
  }
  return ((uint64_t)u3 + (uint64_t)*(unsigned int *)(a1 + 20) * 4 + 3) * 0x10 + (uint64_t)u2
  ;
}
}   // namespace f4m_14174a220

// @f4 0x14174aa90
// hkNativePackfileUtils::getContentsClassName   hknativepackfileutils.cpp:553
namespace f4m_14174aaa0 {
struct Header_14174aaa0 {
    uint32_t magic0;      
    uint32_t magic1;      
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    int32_t  count;       
    uint32_t unk18;
    uint32_t unk1c;
    int32_t  index;       
    uint32_t offset;      
};

void* hkPackfileHeader_getSectionHeader(void* header, void* arg, uint32_t zero);

void* hkNativePackfileUtils_getContentsClassName(Header_14174aaa0* header, int size)
{
    if (header == 0)
        goto fail;
    if (size < 0x40)
        goto fail;
    if (header->magic0 != 0x57e0e057)
        goto fail;
    if (header->magic1 != 0x10c0c010)
        goto fail;

    {
        int count = header->count;
        if (count <= 0)
            goto fail;

        int total = (count + 1) << 6;
        if (size < total)
            goto fail;

        {
            uint8_t* base = (uint8_t*)hkPackfileHeader_getSectionHeader(header, header, 0);

            int64_t index = header->index;
            int64_t entryOffset = index << 6;
            int end = *(int*)(base + entryOffset + 0x14) + header->offset;
            if (end > size)
                goto fail;

            return (uint8_t*)header + end;
        }
    }

fail:
    return 0;
}
}   // namespace f4m_14174aaa0

// @f4 0x14174ab10
// hkNativePackfileUtils::getImportsExports   hknativepackfileutils.cpp:632
namespace f4m_14174ab20 {
extern void hkPackfileSectionHeader_getExports(uint64_t, uint64_t, uint64_t);
extern void hkPackfileSectionHeader_getImports(uint64_t, uint64_t, uint64_t);

void hkNativePackfileUtils_getImportsExports(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  int64_t value1;
  int value2;
  int64_t value3;
  int64_t value4;

  value2 = 0;
  if (0 < *(int *)(argument1 + 0x20)) {
    value4 = 0;
    do {
      value3 = *(int64_t *)(argument1 + 0x18) + value4;
      value1 = *(int *)(value3 + 0x14) + argument1;
      hkPackfileSectionHeader_getExports((uint64_t)(value3), (uint64_t)(value1), (uint64_t)(argument2));
      hkPackfileSectionHeader_getImports((uint64_t)(value3), (uint64_t)(value1), (uint64_t)(argument3));
      value2 = value2 + 1;
      value4 = value4 + 0x40;
    } while (value2 < *(int *)(argument1 + 0x20));
  }
  return;
}
}   // namespace f4m_14174ab20

// @f4 0x14174aba0
// hkNativePackfileUtils::unload   hknativepackfileutils.cpp:578
namespace f4m_14174abb0 {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void bufFree(void* p, int nbytes) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkTypeInfo
{
public:
    void cleanupLoadedObject(void* obj) const;
};

template <typename T>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    T* begin() { return m_data; }
    T* end() { return m_data + m_size; }

    void clearAndDeallocate()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct ExportedClass
{
    const hkTypeInfo* typeInfo;
    int offset;
    int pad;
};

struct ImportEntry
{
    char pad[0x40];
};

struct PackfileData
{
    int m_status;                           // 0x00
    int pad04;
    hkArray<ExportedClass> m_classes;       // 0x08
    hkArray<ImportEntry> m_imports;         // 0x18
};

namespace hkNativePackfileUtils
{
    void unload(void* buffer, int bufferSize);
}

// src: PC_PDB_2019 0x14174abb0
void hkNativePackfileUtils::unload(void* buffer, int bufferSize)
{
    PackfileData* data = (PackfileData*)buffer;
    data->m_status = 0;
    hkArray<ExportedClass>& classes = data->m_classes;
    for (ExportedClass* it = classes.begin(); it < classes.end(); ++it)
    {
        it->typeInfo->cleanupLoadedObject((char*)buffer + it->offset);
    }
    data->m_imports.clearAndDeallocate();
    data->m_classes.clearAndDeallocate();
}
}   // namespace f4m_14174abb0

// @f4 0x14174ac80
// hkNativePackfileUtils::unloadInPlace   hknativepackfileutils.cpp:597
namespace f4m_14174ac90 {
typedef int hkInt32;
typedef unsigned int hkUint32;
typedef unsigned __int64 hkUint64;
typedef __int64 hkInt64;

inline void* hkAddByteOffset(void* base, __int64 offset) { return static_cast<char*>(base) + offset; }

class hkTypeInfo {
public:
    void cleanupLoadedObject(void* ptr) const;
};

class hkPackfileSectionHeader {
public:
    int getVirtualFixupsSize() const { return m_exportsOffset - m_virtualFixupsOffset; }

    char m_sectionTag[19];
    char m_nullByte;
    hkInt32 m_absoluteDataStart;
    hkInt32 m_localFixupsOffset;
    hkInt32 m_globalFixupsOffset;
    hkInt32 m_virtualFixupsOffset;
    hkInt32 m_exportsOffset;
    hkInt32 m_importsOffset;
    hkInt32 m_endOffset;
};

class hkPackfileHeader {
public:
    hkPackfileSectionHeader* getSectionHeader(void* baseAddress, int i) const;

    hkInt32 m_magic[2];
    hkInt32 m_userTag;
    hkInt32 m_fileVersion;
    unsigned char m_layoutRules[4];
    hkInt32 m_numSections;
};

class hkNativePackfileUtils {
public:
    static void unloadInPlace(void* buffer, int bufferSize);
};

// src: PC_PDB_2019 0x14174ac90
void hkNativePackfileUtils::unloadInPlace(void* buffer, int bufferSize) {
    hkPackfileHeader* header = static_cast<hkPackfileHeader*>(buffer);
    for (int sectionIndex = 0; sectionIndex < header->m_numSections; ++sectionIndex) {
        hkPackfileSectionHeader* section = header->getSectionHeader(buffer, sectionIndex);
        if (section->getVirtualFixupsSize()) {
            const hkInt32* virtualFixups = static_cast<const hkInt32*>(
                hkAddByteOffset(buffer, section->m_absoluteDataStart + section->m_virtualFixupsOffset));
            for (int i = 0; i < section->getVirtualFixupsSize() / 4; i += 3) {
                const int srcOff = virtualFixups[i];
                if (srcOff == -1) {
                    continue;
                }
                const hkTypeInfo* typeInfo = reinterpret_cast<const hkTypeInfo*>(
                    (static_cast<hkUint64>(static_cast<hkInt64>(virtualFixups[i + 1])) << 32) |
                    static_cast<hkUint32>(virtualFixups[i + 2]));
                if (typeInfo) {
                    typeInfo->cleanupLoadedObject(
                        hkAddByteOffset(hkAddByteOffset(buffer, srcOff), section->m_absoluteDataStart));
                }
            }
        }
    }
}
}   // namespace f4m_14174ac90

// @f4 0x14174ad60
// hkNativePackfileUtils::validatePackfileHeader   hknativepackfileutils.cpp:151
namespace f4m_14174ad70 {
// src: PC_PDB_2019 0x14174ad70 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142dc3498[];
extern uint8_t DAT_142dc34a8[];
extern uint8_t DAT_142dc34f0[];
extern uint8_t DAT_142dc3550[];
extern uint8_t DAT_142dc35a0[];
extern uint8_t DAT_142dc3600[];
extern uint8_t DAT_142dc3668[];
extern uint8_t DAT_142dc3698[];
extern uint8_t DAT_142dc36b8[];
extern uint8_t hkStructureLayout_HostLayoutRules;
extern uint8_t DAT_143830bfd;
extern uint8_t DAT_143830bfe;
extern uint8_t DAT_143830bff;
int32_t hkString_strCmp(uint8_t*, uint8_t*);
uint8_t* hkVersionUtil_getCurrentVersion();
void hkString_memSet(uint8_t*, uint32_t, uint32_t);

uint8_t* hkNativePackfileUtils_validatePackfileHeader(uint8_t* a0, uint8_t* a1, uint8_t* a2)
{
    uint64_t l48[8];
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* v5;
    uint8_t* v6;
    uint8_t* v7;
    uint8_t* v8;
    uint8_t* v9;
    uint8_t* v10;
    uint8_t* v11;
    uint8_t* v12;
    uint8_t* v13;
    uint8_t* v14;
    uint8_t* v15;
    uint8_t* v16;
    uint32_t t0;
    uint8_t t1;
    uint8_t t2;
    uint8_t t3;
    uint8_t t4;
    uint8_t t5;
    uint8_t t6;
    uint8_t t7;
    uint8_t t8;
    uint8_t* r9;
    int32_t r10;
    if (((uint64_t)a1 == (uint64_t)0)) {
        if (((uint64_t)a2 != (uint64_t)0)) {
            *(uint64_t*)(a2) = (uint64_t)DAT_142dc3498;
            v0 = a2;
        } else {
            v0 = 0;
        }
        *(uint32_t*)(a0) = 1;
        return a0;
    } else {
        hkString_memSet(((uint8_t*)l48), ((uint32_t)a1 | 0xffffffffu), 0x40);
        t0 = *(uint32_t*)(a1);
        *(uint32_t*)((uint8_t*)l48) = 0x57e0e057;
        *(uint32_t*)((uint8_t*)l48 + 0x4) = 0x10c0c010;
        *(uint8_t*)((uint8_t*)l48 + 0x28) = (uint8_t)0x0;
        *(uint32_t*)((uint8_t*)l48 + 0x38) = 0;
        if ((t0 == 0x57e0e057)) {
            if ((*(uint32_t*)(a1 + 0x4) == 0x10c0c010)) {
                t1 = hkStructureLayout_HostLayoutRules;
                if ((*(uint8_t*)(a1 + 0x10) != (uint8_t)t1)) {
                    if (((uint64_t)a2 != (uint64_t)0)) {
                        *(uint64_t*)(a2) = (uint64_t)DAT_142dc34f0;
                        v1 = a2;
                        v2 = DAT_142dc34f0;
                    } else {
                        v1 = 0;
                        v2 = (uint8_t*)(uint32_t)t1;
                    }
                    *(uint32_t*)(a0) = 1;
                    return a0;
                } else {
                    t2 = DAT_143830bfd;
                    t3 = *(uint8_t*)(a1 + 0x11);
                    if ((t3 != (uint8_t)t2)) {
                        if (((uint64_t)a2 != (uint64_t)0)) {
                            *(uint64_t*)(a2) = (uint64_t)DAT_142dc3550;
                            v3 = a2;
                            v4 = DAT_142dc3550;
                        } else {
                            v3 = 0;
                            v4 = (uint8_t*)(uint32_t)t2;
                        }
                        *(uint32_t*)(a0) = 1;
                        return a0;
                    } else {
                        t4 = DAT_143830bfe;
                        t5 = *(uint8_t*)(a1 + 0x12);
                        if ((t5 != (uint8_t)t4)) {
                            if (((uint64_t)a2 != (uint64_t)0)) {
                                *(uint64_t*)(a2) = (uint64_t)DAT_142dc35a0;
                                v5 = a2;
                                v6 = DAT_142dc35a0;
                            } else {
                                v5 = 0;
                                v6 = (uint8_t*)(uint32_t)t4;
                            }
                            *(uint32_t*)(a0) = 1;
                            return a0;
                        } else {
                            t6 = DAT_143830bff;
                            t7 = *(uint8_t*)(a1 + 0x13);
                            if ((t7 != (uint8_t)t6)) {
                                if (((uint64_t)a2 != (uint64_t)0)) {
                                    *(uint64_t*)(a2) = (uint64_t)DAT_142dc3600;
                                    v7 = a2;
                                    v8 = DAT_142dc3600;
                                } else {
                                    v7 = 0;
                                    v8 = (uint8_t*)(uint32_t)t6;
                                }
                                *(uint32_t*)(a0) = 1;
                                return a0;
                            } else {
                                if (((uint8_t)((uint8_t)a1 & (uint8_t)0x3) != (uint8_t)0x0)) {
                                    if (((uint64_t)a2 != (uint64_t)0)) {
                                        *(uint64_t*)(a2) = (uint64_t)DAT_142dc3668;
                                        v9 = a2;
                                        v10 = DAT_142dc3668;
                                    } else {
                                        v9 = 0;
                                        v10 = (uint8_t*)(uint32_t)t6;
                                    }
                                    *(uint32_t*)(a0) = 1;
                                    return a0;
                                } else {
                                    t8 = *(uint8_t*)(a1 + 0x28);
                                    if ((t8 == (uint8_t)0xff)) {
                                        if (((uint64_t)a2 != (uint64_t)0)) {
                                            *(uint64_t*)(a2) = (uint64_t)DAT_142dc3698;
                                            v11 = a2;
                                            v12 = DAT_142dc3698;
                                        } else {
                                            v11 = 0;
                                            v12 = (uint8_t*)(uint32_t)t6;
                                        }
                                        *(uint32_t*)(a0) = 1;
                                        return a0;
                                    } else {
                                        r9 = hkVersionUtil_getCurrentVersion();
                                        r10 = hkString_strCmp((a1 + 0x28), r9);
                                        if (((uint32_t)r10 != 0)) {
                                            if (((uint64_t)a2 != (uint64_t)0)) {
                                                *(uint64_t*)(a2) = (uint64_t)DAT_142dc36b8;
                                                v13 = a2;
                                                v14 = DAT_142dc36b8;
                                            } else {
                                                v13 = 0;
                                                v14 = (uint8_t*)r10;
                                            }
                                            *(uint32_t*)(a0) = 1;
                                            return a0;
                                        } else {
                                            *(uint32_t*)(a0) = 0;
                                            return a0;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                if (((uint64_t)a2 != (uint64_t)0)) {
                    *(uint64_t*)(a2) = (uint64_t)DAT_142dc34a8;
                    v15 = a2;
                } else {
                    v15 = 0;
                }
                *(uint32_t*)(a0) = 1;
                return a0;
            }
        } else {
            if (((uint64_t)a2 != (uint64_t)0)) {
                *(uint64_t*)(a2) = (uint64_t)DAT_142dc34a8;
                v16 = a2;
            } else {
                v16 = 0;
            }
            *(uint32_t*)(a0) = 1;
            return a0;
        }
    }
}
}   // namespace f4m_14174ad70

// @f4 0x14174af30
// _copySection   hknativepackfileutils.cpp:199
namespace f4m_14174af40 {
struct Layout_14174af40 {
    uint8_t unk00[0x13];
    uint8_t flags13;
    int32_t unk14;
    int32_t total;
    int32_t unk1c;
    int32_t unk20;
    int32_t offset24;
    int32_t offset28;
    int32_t offset2c;
};

void hkString_memCpy(void* dest, const void* source, uint32_t size);

void copySection(Layout_14174af40* source, Layout_14174af40* dest, int32_t index, uint8_t* base, uint8_t* destBase)
{
    hkString_memCpy(dest, source, 0x13);
    dest->flags13 = source->flags13;
    dest->unk14 = index;
    dest->total = source->total;
    dest->unk1c = source->total;
    dest->unk20 = source->total;
    dest->offset24 = source->total;
    dest->offset28 = source->total - source->offset24 + source->offset28;
    dest->offset2c = source->total - source->offset24 + source->offset2c;

    uint8_t* src = base + source->unk14;
    uint8_t* dst = destBase + index;
    hkString_memCpy(dst, src, source->total);

    hkString_memCpy(dst + dest->offset24, src + source->offset24, source->offset28 - source->offset24);
    hkString_memCpy(dst + dest->offset28, src + source->offset28, source->offset2c - source->offset28);
}
}   // namespace f4m_14174af40

// @f4 0x14174b020
// _applyLocalFixups   hknativepackfileutils.cpp:231
namespace f4m_14174b030 {
struct hkPackfileSectionHeader
{
    char pad[0x14];
    int localFixupsOffset;      // 0x14
    int globalFixupsOffset;     // 0x18
    int virtualFixupsOffset;    // 0x1c
};

// src: PC_PDB_2019 0x14174b030
void _applyLocalFixups(const hkPackfileSectionHeader& inSection, int* outSection, int outCurOffset, char* packfileData, char* outBuffer)
{
    char* base = outBuffer + outCurOffset;
    const int* fixups = (const int*)(packfileData + inSection.localFixupsOffset + inSection.globalFixupsOffset);
    for (int i = 0; i < (inSection.virtualFixupsOffset - inSection.globalFixupsOffset) / 4; i += 2)
    {
        int src = fixups[0];
        if (src != -1)
        {
            *(char**)(base + src) = base + fixups[1];
        }
        fixups += 2;
    }
}
}   // namespace f4m_14174b030

// @f4 0x14174b090
// _applyGlobalFixups   hknativepackfileutils.cpp:253
namespace f4m_14174b0a0 {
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

    int getGlobalSize() const { return m_virtualFixupsOffset - m_globalFixupsOffset; }
};

// src: PC_PDB_2019 0x14174b0a0
void _applyGlobalFixups(
    hkPackfileSectionHeader& inSection,
    hkPackfileSectionHeader& outSection,
    char* packfileData,
    char* outBuffer,
    hkPackfileSectionHeader*** outSectionAddresses)
{
    int startOffset = inSection.m_absoluteDataStart + inSection.m_globalFixupsOffset;
    char* dataSection = outBuffer + outSection.m_absoluteDataStart;
    const int* globalFixups = (const int*)(packfileData + startOffset);
    for (int i = 0; i < inSection.getGlobalSize() / (int)sizeof(int); i += 3)
    {
        int srcOff = globalFixups[i];
        if (srcOff == -1)
            continue;
        int dstSec = globalFixups[i + 1];
        hkPackfileSectionHeader* section = (*outSectionAddresses)[dstSec];
        char* value;
        if (section->m_localFixupsOffset != 0)
            value = outBuffer + (section->m_absoluteDataStart + globalFixups[i + 2]);
        else
            value = nullptr;
        *(char**)(dataSection + srcOff) = value;
    }
}
}   // namespace f4m_14174b0a0

// @f4 0x14174b140
// _applyVirtualFixups   hknativepackfileutils.cpp:279
namespace f4m_14174b150 {
struct hkPackfileSectionHeader {
    char m_sectionTag[19], m_nullByte;
    int m_absoluteDataStart, m_localFixupsOffset, m_globalFixupsOffset;
    int m_virtualFixupsOffset, m_exportsOffset, m_importsOffset, m_endOffset;
    int m_pad[4];
    int numVirtualFixupWords() const { return (m_exportsOffset-m_virtualFixupsOffset)/int(sizeof(int)); }
};
struct hkTypeInfo {
    const char *m_typeName;
};
struct PackfileObjectEntry {
    const hkTypeInfo *type;
    int offset;
};
struct NativePackfileHeader {
    int magic, contentsOffset;
    char sectionsAndClassName[32];
    const hkTypeInfo *contentsType;
};
extern const hkVariant *hkClass_getAttribute(const hkClass *, const char *);
class hkTypeInfoRegistry : public hkReferencedObject {
public:
    virtual void registerTypeInfo();
    virtual const hkTypeInfo *finishLoadedObject(void *,const char *) const;
};
class hkClassNameRegistry : public hkReferencedObject {
public:
    virtual void getName();
    virtual const hkClass *getClassByName(const char *) const;
};
// src: PC_PDB_2019 0x14174b150
void _applyVirtualFixups(const hkPackfileSectionHeader &inSection,
                         const hkPackfileSectionHeader &outSection,
                         const char *packfileData, char *outBuffer,
                         const hkArray<const hkPackfileSectionHeader *> &outSectionAddresses,
                         hkArray<PackfileObjectEntry> *map,
                         const hkTypeInfoRegistry *finishRegistry,
                         const hkClassNameRegistry *classNameRegistry,
                         hkArray<hkVariant> &postFinishObjects) {
    char *data=outBuffer+outSection.m_absoluteDataStart;
    const int *fixups=reinterpret_cast<const int *>(packfileData+ (inSection.m_absoluteDataStart+inSection.m_virtualFixupsOffset));
    NativePackfileHeader *header=reinterpret_cast<NativePackfileHeader *>(outBuffer);
    void *contents=outBuffer+header->contentsOffset;
    for (int i=0; i<inSection.numVirtualFixupWords(); i+=3) {
        int offset=fixups[i];
        if (offset == -1) continue;
        const hkPackfileSectionHeader *section=outSectionAddresses[fixups[i+1]];
        const char *typeName=section->m_localFixupsOffset ? outBuffer+(section->m_absoluteDataStart+fixups[i+2]) : 0;
        void *object=data+offset;
        const hkTypeInfo *type=finishRegistry->finishLoadedObject(object,typeName);
        if (type) {
            if (map) {
                PackfileObjectEntry e={type,outSection.m_absoluteDataStart+offset};
                map->pushBack(e);
                if (object==contents) header->contentsType=type;
            } else {
                int *out=reinterpret_cast<int *>(outBuffer+(outSection.m_absoluteDataStart+outSection.m_virtualFixupsOffset));
                hkUlong address=reinterpret_cast<hkUlong>(type);
                out[i+1]=static_cast<int>(address>>32);
                out[i+2]=static_cast<int>(address);
            }
            if (classNameRegistry) {
                const hkClass *klass=classNameRegistry->getClassByName(type->m_typeName);
                if (klass && hkClass_getAttribute(klass,"hk.PostFinish")) {
                    hkVariant v={object,klass};
                    postFinishObjects.pushBack(v);
                }
            }
        }
    }
}
}   // namespace f4m_14174b150

// @f4 0x14174b3e0
// getImportsExportsInPlace   hknativepackfileutils.cpp:646
namespace f4m_14174b3f0 {
struct Container_14174b3f0 {
    uint64_t unk00;    
    uint64_t unk08;    
    uint32_t unk10;    
    int32_t count;     
};

struct Item_14174b3f0 {
    uint64_t unk00;    
    uint64_t unk08;    
    uint32_t unk10;    
    int32_t offset;    
    uint64_t unk18;    
    uint64_t unk20;    
    uint64_t unk28;    
    uint64_t unk30;    
    uint64_t unk38;    
};

Item_14174b3f0* hkPackfileHeader_getSectionHeader(Container_14174b3f0* container, Container_14174b3f0* other, void* unused);
void hkPackfileSectionHeader_getExports(Item_14174b3f0* item, void* target, void* arg);
void hkPackfileSectionHeader_getImports(Item_14174b3f0* item, void* target, void* arg);

void getImportsExportsInPlace_f(Container_14174b3f0* container, void* arg2, void* arg3)
{
    int i = 0;
    Item_14174b3f0* item;
    if (i < container->count)
        item = hkPackfileHeader_getSectionHeader(container, container, 0);
    else
        item = (Item_14174b3f0*)i;

    for (; i < container->count; ++i) {
        uint8_t* target = (uint8_t*)container + item->offset;
        hkPackfileSectionHeader_getExports(item, target, arg2);
        hkPackfileSectionHeader_getImports(item, target, arg3);
        ++item;
    }
}
}   // namespace f4m_14174b3f0

// @f4 0x14174b560
// hkAllocateStack<hkPackfileSectionHeader *>   hkmemoryrouter.h:372
namespace f4m_14174b570 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x14174b570)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_14174b570 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc_14174b570* self, int size);

void* hkAllocateStack_f(int n, const char*) {
    StackAlloc_14174b570* s = reinterpret_cast<StackAlloc_14174b570*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace f4m_14174b570

// @f4 0x14174b5b0
// hkDeallocateStack<hkPackfileSectionHeader *>   hkmemoryrouter.h:385
namespace f4m_14174b5c0 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x14174b5c0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_14174b5c0 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc_14174b5c0* self, void* ptr, int size);

void hkDeallocateStack_f(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc_14174b5c0* s = reinterpret_cast<StackAlloc_14174b5c0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace f4m_14174b5c0

// @f4 0x14174b7d0
// LOCALNAMESPACE::hkNativeResource::hkNativeResource   hknativepackfileutils.cpp:67
namespace f4m_14174b7e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
    void* m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};

extern unsigned char DAT_142dc3438[];
void hkArray_swap(Object2*, void*, void*, void*);

Object* LOCALNAMESPACE_hkNativeResource_ctor(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142dc3438;
    Object2* sub = (Object2*)&apArg1->m10;
    sub->mc = 0x80000000;
    sub->m0 = 0;
    sub->m8 = 0;
    apArg1->m20 = apArg3;
    apArg1->m28 = apArg4;
    hkArray_swap(sub, apArg2, apArg3, apArg4);
    return apArg1;
}
}   // namespace f4m_14174b7e0

// @f4 0x14174b840
// hkArray<hkPackfileSectionHeader *,hkContainerHeapAllocator>::~hkArray<hkPackfileSectionHeader *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14174b850 {
// src: PC_PDB_2019 0x140060630 (twin 0x14174b850)

struct hkMemoryAllocator_14174b850 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14174b850 {
    uint64_t f;
};

template <typename T>
struct hkArray_14174b850 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14174b850*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14174b850<Elem_14174b850>;
}   // namespace f4m_14174b850

// @f4 0x14174b8a0
// hkArray<LOCALNAMESPACE::TrackedObjectsArray_Element,hkContainerHeapAllocator>::~hkArray<LOCALNAMESPACE::TrackedObjectsArray_Element,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14174b8b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14174b8b0)

struct hkMemoryAllocator_14174b8b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14174b8b0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14174b8b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14174b8b0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14174b8b0<Elem_14174b8b0>;
}   // namespace f4m_14174b8b0

// @f4 0x14174b900
// hkArray<hkVariant,hkContainerHeapAllocator>::~hkArray<hkVariant,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14174b910 {
// src: PC_PDB_2019 0x140060630 (twin 0x14174b910)

struct hkMemoryAllocator_14174b910 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14174b910 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14174b910 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14174b910*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14174b910<Elem_14174b910>;
}   // namespace f4m_14174b910

// @f4 0x14174b960
// hkArray<hkPackfileSectionHeader,hkContainerHeapAllocator>::~hkArray<hkPackfileSectionHeader,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14174b970 {
// src: PC_PDB_2019 0x140060630 (twin 0x14174b970)

struct hkMemoryAllocator_14174b970 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14174b970 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_14174b970 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14174b970*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14174b970<Elem_14174b970>;
}   // namespace f4m_14174b970

// @f4 0x14174bac0
// LOCALNAMESPACE::InplaceDataHeader::~InplaceDataHeader
namespace f4m_14174bad0 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];

class hkMemoryAllocator
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void bufFree(void* p, int numBytes);
};

struct TrackedObjectsArray_Element
{
    uint8_t data[16];
};

struct hkPackfileSectionHeader
{
    uint8_t data[64];
};

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate()
    {
        int capacityAndFlags = m_capacityAndFlags;
        m_size = 0;
        if (capacityAndFlags >= 0)
        {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->bufFree(m_data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

namespace LOCALNAMESPACE
{

struct hkTypeInfo;

struct InplaceDataHeader
{
    int m_copy_loaded_flag;
    int m_contentsOffset;
    hkArray<TrackedObjectsArray_Element> m_trackedObjects;
    hkArray<hkPackfileSectionHeader> m_sections;
    hkTypeInfo* m_contentsType;

    ~InplaceDataHeader();
};

// src: PC_PDB_2019 0x14174bad0
InplaceDataHeader::~InplaceDataHeader()
{
    m_sections.clearAndDeallocate();
    m_trackedObjects.clearAndDeallocate();
}

}
}   // namespace f4m_14174bad0

// @f4 0x14174bb50
// LOCALNAMESPACE::hkNativeResource::~hkNativeResource   hknativepackfileutils.cpp:82
namespace f4m_14174bb60 {
class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

namespace hkNativePackfileUtils
{
    void unload(void* buffer, int bufferSize);
}

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

class hkResource : public hkReferencedObject
{
public:
    virtual ~hkResource() throw() {}
};

template <typename T>
class hkArray
{
public:
    ~hkArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace LOCALNAMESPACE
{
// src: PC_PDB_2019 0x14174bb60
class hkNativeResource : public hkResource
{
public:
    virtual ~hkNativeResource() throw();

    hkArray<char> m_data;           // 0x10
    void* m_contents;               // 0x20
    const char* m_contentsTypeName; // 0x28
};

hkNativeResource::~hkNativeResource() throw()
{
    if (m_contents)
    {
        hkNativePackfileUtils::unload(m_data.m_data, m_data.m_size);
        m_contents = 0;
        m_contentsTypeName = 0;
    }
}
}
}   // namespace f4m_14174bb60

// @f4 0x14174bc00
// hkResource::operator new   hkresource.h:20
namespace f4m_14174bc10 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkResource_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_14174bc10

// @f4 0x14174bc30
// hkResource::operator delete   hkresource.h:20
namespace f4m_14174bc40 {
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

void hkResource_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14174bc40

// @f4 0x14174bcd0
// LOCALNAMESPACE::InplaceDataHeader::`scalar deleting destructor'
namespace f4m_14174bce0 {
void op_delete(void*);
void LOCALNAMESPACE_InplaceDataHeader_dtor(void*, int);

void* LOCALNAMESPACE_InplaceDataHeader_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    LOCALNAMESPACE_InplaceDataHeader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14174bce0

// @f4 0x14174bd00
// LOCALNAMESPACE::hkNativeResource::`scalar deleting destructor'
namespace f4m_14174bd10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void LOCALNAMESPACE_hkNativeResource_dtor(void* self);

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

hkObj* target_14174bd10(hkObj* self, uint32_t flags) {
    LOCALNAMESPACE_hkNativeResource_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14174bd10

// @f4 0x14174bd60
// hkResource::`scalar deleting destructor'
namespace f4m_14174bd70 {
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

hkObj* target_14174bd70(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14174bd70

// @f4 0x14174bdc0
// hkArrayBase<hkPackfileSectionHeader *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14174bdd0 {
// addr: 0x14174bdd0
// src: reasoned name

class Allocator_14174bdd0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_14174bdd0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_14174bdd0* buffer, Allocator_14174bdd0* allocator)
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
}   // namespace f4m_14174bdd0

// @f4 0x14174be20
// hkArrayBase<LOCALNAMESPACE::TrackedObjectsArray_Element>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14174be30 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14174be30)

struct hkMemoryAllocator_14174be30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_14174be30 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_14174be30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_14174be30& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_14174be30<Elem_14174be30>;
}   // namespace f4m_14174be30

// @f4 0x14174be80
// hkArrayBase<hkVariant>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14174be90 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14174be90)

struct hkMemoryAllocator_14174be90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_14174be90 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_14174be90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_14174be90& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_14174be90<Elem_14174be90>;
}   // namespace f4m_14174be90

// @f4 0x14174bee0
// hkArrayBase<hkPackfileSectionHeader>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14174bef0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14174bef0)

struct hkMemoryAllocator_14174bef0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_14174bef0 {
    uint64_t f[8];
};

template <typename T>
struct hkArrayBase_14174bef0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_14174bef0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_14174bef0<Elem_14174bef0>;
}   // namespace f4m_14174bef0

// @f4 0x14174bf40
// hkArrayBase<hkPackfileSectionHeader *>::_pushBack   hkarray.inl:274
namespace f4m_14174bf50 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkPackfileSectionHeader;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x14174bf50
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkPackfileSectionHeader*>::_pushBack(hkMemoryAllocator& alloc, hkPackfileSectionHeader* const& t);
}   // namespace f4m_14174bf50

// @f4 0x14174bf90
// hkArrayBase<LOCALNAMESPACE::TrackedObjectsArray_Element>::_pushBack   hkarray.inl:274
namespace f4m_14174bfa0 {
struct UShortArray_141748180;

struct TwoQwordEntry_14174bfa0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct TwoQwordEntryArray_14174bfa0
{
    TwoQwordEntry_14174bfa0* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,UShortArray_141748180*,uint32_t);

void hkArrayBase_pushBack(TwoQwordEntryArray_14174bfa0* array, void* lock, const TwoQwordEntry_14174bfa0* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (UShortArray_141748180*)array, 0x10);

    TwoQwordEntry_14174bfa0* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_14174bfa0

// @f4 0x14174bff0
// hkArrayBase<hkVariant>::_pushBack   hkarray.inl:274
namespace f4m_14174c000 {
// addr: 0x14174c000
// src: reasoned name -- Havok array push-back for a 16-byte element type

class hkMemoryAllocator;

// Grows the array storage when it is full.
void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);

struct Pair16_14174c000
{
    uint64_t first;
    uint64_t second;
};

struct hkArray_14174c000
{
    Pair16_14174c000* data;
    int32_t size;
    uint32_t capacityAndFlags;
};

void hkArrayBase_pushBack_2(hkArray_14174c000* array, hkMemoryAllocator& allocator, const Pair16_14174c000* value)
{
    if (array->size == (int32_t)(array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, array, sizeof(Pair16_14174c000));

    Pair16_14174c000* slot = array->data + array->size;
    if (slot != 0)
        *slot = *value;

    array->size++;
}
}   // namespace f4m_14174c000

// @f4 0x14174c060
// LOCALNAMESPACE::hkNativeResource::callDestructors   hknativepackfileutils.cpp:72
namespace f4m_14174c070 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    void* m28; // +0x28
};

void hkNativePackfileUtils_unload(void*, int);

void LOCALNAMESPACE_hkNativeResource_callDestructors(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        hkNativePackfileUtils_unload(apArg1->m10, apArg1->m18);
        apArg1->m20 = 0;
        apArg1->m28 = 0;
    }
}
}   // namespace f4m_14174c070

// @f4 0x14174c090
// hkResource::callDestructors   hkresource.h:58
namespace f4m_14174c0a0 {
// src: PC_PDB_2019 (hkResource), 16 bytes
class hkResource {
public:
    virtual void callDestructors();
};

// A plain resource has no destructors to run.
// src: PC_PDB_2019 0x14174c0a0
void hkResource::callDestructors()
{
}
}   // namespace f4m_14174c0a0

// @f4 0x14174c0a0
// hkArrayBase<hkPackfileSectionHeader *>::clear   hkarray.inl:90
namespace f4m_14174c0b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_14174c0b0

// @f4 0x14174c0b0
// hkArrayBase<LOCALNAMESPACE::TrackedObjectsArray_Element>::clear   hkarray.inl:90
namespace f4m_14174c0c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear_2(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_14174c0c0

// @f4 0x14174c0c0
// hkArrayBase<hkVariant>::clear   hkarray.inl:90
namespace f4m_14174c0d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear_3(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_14174c0d0

// @f4 0x14174c0d0
// hkArrayBase<hkPackfileSectionHeader>::clear   hkarray.inl:90
namespace f4m_14174c0e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear_4(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_14174c0e0

// @f4 0x14174c0e0
// hkArray<hkPackfileSectionHeader *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14174c0f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14174c0f0)

struct hkMemoryAllocator_14174c0f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14174c0f0 {
    uint64_t f;
};

template <typename T>
struct hkArray_14174c0f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14174c0f0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14174c0f0<Elem_14174c0f0>;
}   // namespace f4m_14174c0f0

// @f4 0x14174c140
// hkArray<LOCALNAMESPACE::TrackedObjectsArray_Element,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14174c150 {
// src: PC_PDB_2019 0x140060630 (twin 0x14174c150)

struct hkMemoryAllocator_14174c150 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14174c150 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14174c150 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14174c150*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14174c150<Elem_14174c150>;
}   // namespace f4m_14174c150

// @f4 0x14174c1a0
// hkArray<hkVariant,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14174c1b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14174c1b0)

struct hkMemoryAllocator_14174c1b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14174c1b0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14174c1b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14174c1b0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14174c1b0<Elem_14174c1b0>;
}   // namespace f4m_14174c1b0

// @f4 0x14174c200
// hkArray<hkPackfileSectionHeader,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14174c210 {
// src: PC_PDB_2019 0x140060630 (twin 0x14174c210)

struct hkMemoryAllocator_14174c210 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14174c210 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_14174c210 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14174c210*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14174c210<Elem_14174c210>;
}   // namespace f4m_14174c210

// @f4 0x14174c2b0
// LOCALNAMESPACE::hkNativeResource::getContentsPointer   hknativepackfileutils.cpp:91
namespace f4m_14174c2c0 {
struct GlobalObject_1417487e0;

struct Item_14174c2c0;

struct Resolver_14174c2c0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual Item_14174c2c0* unk28(void* arg);
};

struct Provider_14174c2c0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual Resolver_14174c2c0* unk28();
};

struct Source_14174c2c0 {
    uint8_t unk00[0x20];         
    void* location;              
    void* key;                   
};

struct Context_14174c2c0 {
    uint8_t unk00;               
};

extern GlobalObject_1417487e0* hkSingleton_s_instance;

uint8_t* hkClass_isSuperClass(Item_14174c2c0* first, Context_14174c2c0* context, Item_14174c2c0* second);

void* LOCALNAMESPACE_hkNativeResource_getContentsPointer(Source_14174c2c0* source, void* arg)
{
    if (arg != 0)
    {
        Resolver_14174c2c0* resolver = (*reinterpret_cast<Provider_14174c2c0**>(&hkSingleton_s_instance))->unk28();
        Item_14174c2c0* firstItem = resolver->unk28(source->key);
        Item_14174c2c0* secondItem = resolver->unk28(arg);
        if (firstItem != 0 && secondItem != 0)
        {
            Context_14174c2c0 context;
            if (*hkClass_isSuperClass(secondItem, &context, firstItem) == 0)
                return 0;
        }
    }
    return source->location;
}
}   // namespace f4m_14174c2c0

// @f4 0x14174c350
// LOCALNAMESPACE::hkNativeResource::getContentsTypeName   hknativepackfileutils.cpp:115
namespace f4m_14174c360 {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t LOCALNAMESPACE_hkNativeResource_getContentsTypeName(Word28Holder* object)
{
    return object->unk28;
}
}   // namespace f4m_14174c360

// @f4 0x14174c360
// hkPackfileSectionHeader::getExportsSize   hkpackfilesectionheader.h:66
namespace f4m_14174c370 {
struct Record_14174c370
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
};
unsigned int hkPackfileSectionHeader_getExportsSize(const Record_14174c370* record)
{
    return record->unk28 - record->unk24;
}
}   // namespace f4m_14174c370

// @f4 0x14174c370
// hkPackfileSectionHeader::getFinishSize   hkpackfilesectionheader.h:61
namespace f4m_14174c380 {
struct Record_14174c380
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
};
unsigned int hkPackfileSectionHeader_getFinishSize(const Record_14174c380* record)
{
    return record->unk24 - record->unk20;
}
}   // namespace f4m_14174c380

// @f4 0x14174c380
// hkPackfileSectionHeader::getGlobalSize   hkpackfilesectionheader.h:56
namespace f4m_14174c390 {
struct Record_14174c390
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
};
unsigned int hkPackfileSectionHeader_getGlobalSize(const Record_14174c390* record)
{
    return record->unk20 - record->unk1c;
}
}   // namespace f4m_14174c390

// @f4 0x14174c390
// LOCALNAMESPACE::hkNativeResource::getImportsExports   hknativepackfileutils.cpp:111
namespace f4m_14174c3a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkNativePackfileUtils_getImportsExports(void*, void*, void*);

void LOCALNAMESPACE_hkNativeResource_getImportsExports(Object* apArg1, void* apArg2, void* apArg3)
{
    hkNativePackfileUtils_getImportsExports(apArg1->m10, apArg3, apArg2);
}
}   // namespace f4m_14174c3a0

// @f4 0x14174c3b0
// hkPackfileSectionHeader::getImportsSize   hkpackfilesectionheader.h:71
namespace f4m_14174c3c0 {
struct Record_14174c3c0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
};
unsigned int hkPackfileSectionHeader_getImportsSize(const Record_14174c3c0* record)
{
    return record->unk2c - record->unk28;
}
}   // namespace f4m_14174c3c0

// @f4 0x14174c3c0
// hkPackfileSectionHeader::getLocalSize   hkpackfilesectionheader.h:51
namespace f4m_14174c3d0 {
// src: PC_PDB_2019 0x14174c3d0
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
    char m_pad[16];
};

int hkPackfileSectionHeader_getLocalSize(const hkPackfileSectionHeader* header)
{
    return header->m_globalFixupsOffset - header->m_localFixupsOffset;
}
}   // namespace f4m_14174c3d0

// @f4 0x14174c3d0
// LOCALNAMESPACE::hkNativeResource::getName   hknativepackfileutils.cpp:87
namespace f4m_14174c3e0 {
const char* LOCALNAMESPACE_hkNativeResource_getName()
{
    return "hkNativeResource";
}
}   // namespace f4m_14174c3e0

// @f4 0x14174c3e0
// hkArrayBase<hkVariant>::getSize   hkarray.inl:41
namespace f4m_14174c3f0 {
// src: PC_PDB_2019 0x14174c3f0  int hkArrayBase<hkPackfileSectionHeader>::hkArrayBase_getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize() const;
};

int hkArrayBase::hkArrayBase_getSize() const
{
    return size;
}
}   // namespace f4m_14174c3f0

// @f4 0x14174c3f0
// hkArrayBase<hkPackfileSectionHeader>::getSize   hkarray.inl:41
namespace f4m_14174c400 {
// src: PC_PDB_2019 0x14174c400  int hkArrayBase<hkPackfileSectionHeader>::hkArrayBase_getSize_2() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize_2() const;
};

int hkArrayBase::hkArrayBase_getSize_2() const
{
    return size;
}
}   // namespace f4m_14174c400

// @f4 0x14174c400
// hkArray<hkPackfileSectionHeader *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_14174c410 {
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
}   // namespace f4m_14174c410

// @f4 0x14174c460
// hkArray<LOCALNAMESPACE::TrackedObjectsArray_Element,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_14174c470 {
struct UShortArray_141748180;

struct TwoQwordEntry_14174c470
{
    uint64_t unk00;
    uint64_t unk08;
};

struct TwoQwordEntryArray_14174c470
{
    TwoQwordEntry_14174c470* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,UShortArray_141748180*,uint32_t);

void hkArray_pushBack_2(TwoQwordEntryArray_14174c470* array, const TwoQwordEntry_14174c470* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (UShortArray_141748180*)array, 0x10);

    TwoQwordEntry_14174c470* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_14174c470

// @f4 0x14174c4c0
// hkArray<hkVariant,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_14174c4d0 {
struct Entry
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(unsigned char* allocator, Array* array, int entrySize);

void hkArray_pushBack_3(Array* array, const Entry* source)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
    {
        entry->unknown000 = source->unknown000;
        entry->unknown008 = source->unknown008;
    }
    array->count++;
}
}   // namespace f4m_14174c4d0

// @f4 0x14174c520
// hkArray<char,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_14174c530 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_14174c530 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_14174c530 {
    uint8_t unk00[1];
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

// src: PC_PDB_2019 0x14174c530
template <>
void hkArray<Elem_14174c530, Alloc_14174c530>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_14174c530::get(), this, newCap, static_cast<int>(sizeof(Elem_14174c530)));
    }
    m_size = n;
}
}   // namespace f4m_14174c530

// @f4 0x14174c580
// hkArray<char,hkContainerHeapAllocator>::swap   hkarray.inl:590
namespace f4m_14174c590 {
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
}   // namespace f4m_14174c590

// @f4 0x14174c5b0
// hkLocalArray<hkPackfileSectionHeader *>::wasReallocated   hklocalarray.h:48
namespace f4m_14174c5c0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkLocalArray_wasReallocated(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = (apArg1->m10 != apArg1->m0);
    return apArg2;
}
}   // namespace f4m_14174c5c0
