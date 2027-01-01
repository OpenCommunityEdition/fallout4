#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <windows.h>
#include "havok_base.h"

// @f4 0x1415007c0
// hkSerializeUtil::LoadOptions::getClassNameRegistry   hkserializeutil.cpp:397
namespace f4m_1415007d0 {
// src: reasoned; the global at 0x145b02b90 is an object whose vtable slots 4 and 5 hand out defaults
class DefaultProvider_145b02b90 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void* Slot04();
    virtual void* Slot05();
};

extern DefaultProvider_145b02b90* hkSingleton_s_instance;

// src: reasoned layout: an optional pointer at +8
struct Holder_1415007d0 {
    void* unk00;  // 00
    void* value;  // 08
};

// src: reasoned; the +8 pointer, or the global provider's slot 5 default when it is null. Name unknown.
void* hkSerializeUtil_LoadOptions_getClassNameRegistry(const Holder_1415007d0* holder)
{
    void* value = holder->value;
    if (!value) {
        return hkSingleton_s_instance->Slot05();
    }
    return value;
}
}   // namespace f4m_1415007d0

// @f4 0x1415007e0
// hkSerializeUtil::LoadOptions::getTypeInfoRegistry   hkserializeutil.cpp:404
namespace f4m_1415007f0 {
// src: reasoned; the global at 0x145b02b90 is an object whose vtable slots 4 and 5 hand out defaults
class DefaultProvider_145b02b90 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void* Slot04();
    virtual void* Slot05();
};

extern DefaultProvider_145b02b90* hkSingleton_s_instance;

// src: reasoned layout: an optional pointer at +0x10
struct Holder_1415007f0 {
    void* unk00;  // 00
    void* unk08;  // 08
    void* value;  // 10
};

// src: reasoned; the +0x10 pointer, or the global provider's slot 4 default when it is null. Name unknown.
void* hkSerializeUtil_LoadOptions_getTypeInfoRegistry(const Holder_1415007f0* holder)
{
    void* value = holder->value;
    if (!value) {
        return hkSingleton_s_instance->Slot04();
    }
    return value;
}
}   // namespace f4m_1415007f0

// @f4 0x141500bc0
// hkSerializeUtil::load   hkserializeutil.cpp:501
namespace f4m_141500bd0 {
struct QueryParams {
    float values[6];
};

struct NavTarget;
struct NavGuard {
    uint8_t unk00[0x10];
    NavTarget* target;
    uint64_t unk18;
};

struct NavOwner;
NavGuard* hkIstream_ctor(NavGuard* guard, NavOwner* owner);
void hkIstream_dtor(NavGuard* guard);
void* hkSerializeUtil_load(NavTarget* target, void* request, QueryParams params);

struct NavOwner {
    void* hkSerializeUtil_load_2(void* request, const QueryParams& params);
};

// Runs the query on the guarded navmesh target.
void* NavOwner::hkSerializeUtil_load_2(void* request, const QueryParams& params) {
    NavGuard guard;
    void* result = hkSerializeUtil_load(hkIstream_ctor(&guard, this)->target, request, params);
    hkIstream_dtor(&guard);
    return result;
}
}   // namespace f4m_141500bd0

// @f4 0x141500c20
// hkSerializeUtil::load   hkserializeutil.cpp:508
namespace f4m_141500c30 {
// hkSerializeUtil_load_3
//
// Reads a staged block if it was cooked by this build, and reads the source
// through a stream if it was not.  A block counts as cooked when it carries this
// build's two tags, its tag matches the tag data and its version string is the
// Havok version this executable was built with; the staged read is then taken
// directly out of the block.  Anything else - including a staged read that finds
// nothing - opens the source as a stream and reads it from there.

// The block this reads: cooked data, tagged so a mismatched build is not read.
struct StagedBlock
{
    uint32_t magic00;     // 0x00  this build's block tag
    uint32_t magic04;     // 0x04  this build's block version tag
    uint8_t gap08[8];     // 0x08
    uint32_t tag10;       // 0x10  compared against the tag data
    uint8_t gap14[0x14];  // 0x14
    char version28[0x10]; // 0x28  compared against the Havok version
};

// The header prepared for a block read.
struct StagedHeader
{
    uint32_t magic00;     // 0x00
    uint32_t magic04;     // 0x04
    uint8_t gap08[0x20];  // 0x08
    uint8_t flag28;       // 0x28
    uint8_t gap2C[0xC];   // 0x2C
    uint32_t field38;     // 0x38
    uint8_t gap3C[4];     // 0x3C
};

// Where the source is read from, as it arrives: its head is read as one
// sixteen-byte vector, and one callee reads the second word of that vector as the
// source's own device, when the source brings one.
struct StreamSource
{
    float values00[4]; // 0x00
    double value10;    // 0x10
};

// The reader's copy of the source: the same contents, on a sixteen-byte boundary.
struct __declspec(align(16)) OpenedSource
{
    __m128 unit00;   // 0x00
    double value10;  // 0x10
};

// The stream itself: it answers through its own table and reads through a device.
// It sits on a sixteen-byte boundary in the frame.
struct __declspec(align(16)) Stream
{
    void* table00;    // 0x00
    uint32_t state08; // 0x08
    void* device10;   // 0x10  what the read goes through
    uint32_t gap18;   // 0x18
};

const uint32_t kBlockMagic = 0x57e0e057;   // a block cooked by this build
const uint32_t kBlockTag = 0x10c0c010;     // the matching version tag

// The four tag bytes a cooked block's tag is compared against.
extern const char hkStructureLayout_HostLayoutRules;

// Fills and compares memory.  Both are reached through their own wrappers, so the
// sizes are 32-bit.
void hkString_memSet(void* destination, int fill, uint32_t size);
int hkString_memCmp(const void* left, const void* right, uint32_t size);

// Zero if the two strings hold the same characters.
int hkString_strCmp(const char* left, const char* right);

// The Havok version this executable was built with.
const char* hkVersionUtil_getCurrentVersion();

// The source's own stream device, or the one the running context supplies.
void* hkSerializeUtil_LoadOptions_getClassNameRegistry(StreamSource* source);

// Takes the staged entry for a block out of the block itself.
void* classSignaturesUpToDate_f(void* entry, StagedBlock* block, void* device);

// Reads an index of a cooked block out of it.
void* hkNativePackfileUtils_load(StagedBlock* block, int index, int flag);

// Opens a stream over a block, and closes it again.  Opening hands back the
// stream the read goes through; the source is not passed to it, only read from.
Stream* hkIstream_ctor_2(Stream* stream, StagedBlock* block, int index);
void hkIstream_dtor(Stream* stream);

// Reads a stream, working out from it which format it holds.
void* hkSerializeUtil_load(void* device, void* format, const OpenedSource* source);

void* hkSerializeUtil_load_3(StagedBlock* block, int index, void* format, StreamSource* source)
{
    StagedHeader header;

    hkString_memSet(&header, -1, sizeof(header));
    header.magic00 = kBlockMagic;
    header.magic04 = kBlockTag;
    header.flag28 = 0;
    header.field38 = 0;

    if (block->magic00 == kBlockMagic && block->magic04 == kBlockTag &&
        hkString_memCmp(&block->tag10, &hkStructureLayout_HostLayoutRules, sizeof(block->tag10)) == 0 &&
        hkString_strCmp(block->version28, hkVersionUtil_getCurrentVersion()) == 0) {
        void* staged;
        void* entry = classSignaturesUpToDate_f(&staged, block, hkSerializeUtil_LoadOptions_getClassNameRegistry(source));
        if (*(const uint8_t*)entry != 0) {
            return hkNativePackfileUtils_load(block, index, 0);
        }
    }

    OpenedSource opened;
    opened.unit00 = _mm_loadu_ps(source->values00);
    opened.value10 = source->value10;

    Stream stream;

    Stream* reading = hkIstream_ctor_2(&stream, block, index);
    void* read = hkSerializeUtil_load(reading->device10, format, &opened);
    hkIstream_dtor(&stream);

    return read;
}
}   // namespace f4m_141500c30

// @f4 0x141500d50
// hkSerializeUtil::loadOnHeap   hkserializeutil.cpp:529
namespace f4m_141500d60 {
class hkStreamReader {
public:
    virtual ~hkStreamReader();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual hkBool isOk() const;
};

class hkClassNameRegistry;
class hkTypeInfoRegistry;
class hkObjectResource;

struct hkDataObjectImpl {
    virtual ~hkDataObjectImpl();
    hkUint16 m_externalCount;
    hkUint16 m_pad;
    hkUint32 m_count;
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;
    ~hkDataObject() {
        hkDataObjectImpl* p = m_impl;
        if (p) {
            p->m_externalCount--;
            if (--p->m_count == 0) {
                delete p;
            }
        }
    }
};

struct hkDataWorldDict {
    hkUint8 m_pad[0x118];
    hkDataWorldDict();
    virtual ~hkDataWorldDict();
    virtual void v1();
    virtual void v2();
    virtual hkDataObject getContents() const;
};

namespace hkDataObjectUtil {
    hkObjectResource* toObjectWithRegistry(const hkDataObject& obj, const hkClassNameRegistry* classReg, const hkTypeInfoRegistry* typeReg, unsigned int flags);
}

namespace hkString {
    int strCmp(const char* a, const char* b);
}

struct hkLayoutRules {
    hkUint8 m_bytesInPointer;
    hkUint8 m_littleEndian;
    hkUint8 m_reusePaddingOptimization;
    hkUint8 m_emptyBaseClassOptimization;
};

namespace hkSerializeUtil {
    struct ErrorDetails {
        int id;
        int m_pad;
        hkStringPtr defaultMessage;
        inline void raise(int errId, const char* msg) {
            if (id == 0) {
                id = errId;
                defaultMessage = msg;
            }
        }
    };
    struct FormatDetails {
        int m_formatType;
        int m_formatVersion;
        hkStringPtr m_version;
        hkLayoutRules m_layoutRules;
        hkUint32 m_pad14;
        hkArray<hkUint16> m_extra;
    };
    void detectFormat(hkStreamReader* sr, FormatDetails& detailsOut, ErrorDetails* errorOut);
}

struct LoadOptions24 {
    hkUint8 m_flags;
    hkUint8 m_pad[0x17];
};

struct VersionHandler {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual hkObjectResource* load(hkStreamReader* sr, const hkSerializeUtil::FormatDetails* details, hkSerializeUtil::ErrorDetails* errorOut);
};

#pragma warning(disable: 4190)
extern "C" const hkClassNameRegistry* hkSerializeUtil_LoadOptions_getClassNameRegistry(const LoadOptions24* opts);
extern "C" const hkTypeInfoRegistry* hkSerializeUtil_LoadOptions_getTypeInfoRegistry(const LoadOptions24* opts);
extern "C" hkResult loadBinaryTagfileIntoWorld(hkStreamReader* sr, hkDataWorldDict* world, hkSerializeUtil::ErrorDetails* err, const hkClassNameRegistry* reg);
extern "C" hkResult loadXmlTagfileIntoWorld(hkStreamReader* sr, hkDataWorldDict* world, hkSerializeUtil::ErrorDetails* err, const hkClassNameRegistry* reg);
extern "C" hkObjectResource* loadNewPackfileOnHeap(hkStreamReader* sr, const hkSerializeUtil::FormatDetails* details, hkSerializeUtil::ErrorDetails* err, const hkClassNameRegistry* classReg, const hkTypeInfoRegistry* typeReg, LoadOptions24 opts);

extern "C" hkLayoutRules hkStructureLayout_HostLayoutRules;
extern "C" int hkBinaryPackfileWriter_CURRENT_FILE_VERSION;
extern "C" VersionHandler* hkSingleton_s_instance_2;

extern "C" hkObjectResource* hkSerializeUtil_loadOnHeap(hkStreamReader* sr, hkSerializeUtil::ErrorDetails* errorOut, const LoadOptions24* options) {
    if (!sr) {
        if (errorOut) {
            errorOut->raise(1, "Stream pointer is null");
        }
        return 0;
    }
    if (!sr->isOk()) {
        if (errorOut) {
            errorOut->raise(1, "Stream is not ok");
        }
        return 0;
    }

    const hkClassNameRegistry* classReg = hkSerializeUtil_LoadOptions_getClassNameRegistry(options);
    const hkTypeInfoRegistry* typeReg = hkSerializeUtil_LoadOptions_getTypeInfoRegistry(options);

    hkSerializeUtil::FormatDetails details;
    hkSerializeUtil::detectFormat(sr, details, errorOut);

    switch (details.m_formatType) {
    case 2:
        if (details.m_layoutRules.m_bytesInPointer == hkStructureLayout_HostLayoutRules.m_bytesInPointer &&
            details.m_layoutRules.m_littleEndian == hkStructureLayout_HostLayoutRules.m_littleEndian &&
            details.m_layoutRules.m_reusePaddingOptimization == hkStructureLayout_HostLayoutRules.m_reusePaddingOptimization &&
            details.m_layoutRules.m_emptyBaseClassOptimization == hkStructureLayout_HostLayoutRules.m_emptyBaseClassOptimization &&
            details.m_version.cString() != 0 &&
            hkString::strCmp(details.m_version.cString(), "hk_2014.1.0-r1") == 0 &&
            details.m_formatVersion == hkBinaryPackfileWriter_CURRENT_FILE_VERSION) {
            return loadNewPackfileOnHeap(sr, &details, errorOut, classReg, typeReg, *options);
        } else if (options->m_flags & 1) {
            if (errorOut) {
                errorOut->raise(4, "Packfile required versioning but versioning not supported in this context.");
            }
            return 0;
        } else {
            return hkSingleton_s_instance_2->load(sr, &details, errorOut);
        }
    case 3:
        return hkSingleton_s_instance_2->load(sr, &details, errorOut);
    case 4: {
        hkDataWorldDict world;
        if (loadBinaryTagfileIntoWorld(sr, &world, errorOut, classReg) == HK_SUCCESS) {
            return hkDataObjectUtil::toObjectWithRegistry(world.getContents(), classReg, typeReg, 1);
        }
        return 0;
    }
    case 5: {
        hkDataWorldDict world;
        if (loadXmlTagfileIntoWorld(sr, &world, errorOut, classReg) == HK_SUCCESS) {
            return hkDataObjectUtil::toObjectWithRegistry(world.getContents(), classReg, typeReg, 1);
        }
        return 0;
    }
    default:
        if (errorOut) {
            errorOut->raise(2, "Unable to detect format from stream");
        }
        return 0;
    }
}
}   // namespace f4m_141500d60

// @f4 0x1415010c0
// hkSerializeUtil::loadOnHeap   hkserializeutil.cpp:603
namespace f4m_1415010d0 {
// hkSerializeUtil_loadOnHeap_2: 82 bytes.

struct Key24 {
    __m128 v;
    double d;
};

struct Scratch40 {
    unsigned char bytes[0x20];
};

void* hkIstream_ctor(Scratch40* self, void* a);
void* hkSerializeUtil_loadOnHeap(void* self, void* b, Key24* key);
void hkIstream_dtor(Scratch40* self);

void* hkSerializeUtil_loadOnHeap_2(void* a, void* b, const Key24* key)
{
    Key24 local;
    local.v = _mm_loadu_ps(reinterpret_cast<const float*>(key));
    local.d = key->d;
    Scratch40 tmp;
    void* node = hkIstream_ctor(&tmp, a);
    void* result = hkSerializeUtil_loadOnHeap(*(void**)((char*)node + 0x10), b, &local);
    hkIstream_dtor(&tmp);
    return result;
}
}   // namespace f4m_1415010d0

// @f4 0x141501120
// hkSerializeUtil::loadOnHeap   hkserializeutil.cpp:608
namespace f4m_141501130 {
// hkSerializeUtil::LoadOptions layout. // src: PDB 1.10.155
struct LoadOptions {
	__m128 m_storage;        // 0x00
	void* m_typeInfoReg;     // 0x10
};

// hkIstream layout (reader pointer at offset 0x10). // src: PDB 1.10.155
struct hkStreamReader {
	char pad[0x10];          // 0x00
	void* m_pntr;            // 0x10
};

struct hkIstream {
	hkStreamReader m_streamReader;   // 0x00
	char pad[0x8];                   // 0x18
};

extern "C" {
hkIstream* hkIstream_ctor_2(hkIstream* pThis, const void* buf, int buflen);    // hkIstream::hkIstream  // src: PDB 1.10.155
void hkIstream_dtor(hkIstream* pThis);                                      // hkIstream::~hkIstream  // src: PDB 1.10.155
void* hkSerializeUtil_loadOnHeap(void* pStream, void* errorOut, LoadOptions* options);  // hkSerializeUtil::loadOnHeap  // src: PDB 1.10.155
}

// hkSerializeUtil::loadOnHeap  // src: PDB 1.10.155
void* hkSerializeUtil_loadOnHeap_3(const void* buf, int buflen, void* errorOut, const LoadOptions* options)
{
	LoadOptions localOptions;
	__m128 storage = _mm_loadu_ps((const float*)&options->m_storage);
	__m128d registry = _mm_load_sd((const double*)&options->m_typeInfoReg);

	hkIstream stream;
	localOptions.m_storage = storage;
	_mm_store_sd((double*)&localOptions.m_typeInfoReg, registry);

	hkIstream* s = hkIstream_ctor_2(&stream, buf, buflen);
	void* result = hkSerializeUtil_loadOnHeap(s->m_streamReader.m_pntr, errorOut, &localOptions);
	hkIstream_dtor(&stream);
	return result;
}
}   // namespace f4m_141501130

// @f4 0x1415016a0
// hkSerializeUtil::save   hkserializeutil.cpp:688
namespace f4m_1415016b0 {
void hkSerializeUtil_saveTagfile(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 hkSerializeUtil_save(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4)
{
	hkSerializeUtil_saveTagfile(auiArg0, auiArg1, auiArg2, auiArg3, 0, (unsigned int)auiArg4);
	return auiArg0;
}
}   // namespace f4m_1415016b0

// @f4 0x141501730
// hkSerializeUtil::detectFormat   hkserializeutil.cpp:725
namespace f4m_141501740 {
extern unsigned __int64 hkContainerHeapAllocator_s_alloc;

struct hkStringPtr
{
    const char* m_stringAndFlag;
};

void hkStringPtr_ctor(hkStringPtr* apString);
void hkStringPtr_dtor(hkStringPtr* apString);

struct hkStreamReader;

struct hkLayoutRules
{
    unsigned char m_bytesInPointer;
    unsigned char m_littleEndian;
    unsigned char m_reusePaddingOptimization;
    unsigned char m_emptyBaseClassOptimization;
};

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct FormatDetails
{
    int m_formatType;
    int m_formatVersion;
    hkStringPtr m_version;
    hkLayoutRules m_layoutRules;
    unsigned short m_maxPredicateId;
    unsigned short m_reserved;
    hkArray<unsigned short> m_truePredicates;
};

struct ErrorDetails
{
    int m_id;
    int m_reserved;
    hkStringPtr m_defaultMessage;
};

void hkSerializeUtil_detectFormat(hkStreamReader* apStream, FormatDetails* apDetails, ErrorDetails* apError);

int* hkSerializeUtil_detectFormat_2(int* apFormatType, hkStreamReader* apStream, ErrorDetails* apError)
{
    FormatDetails details;
    hkStringPtr_ctor(&details.m_version);
    details.m_truePredicates.m_data = nullptr;
    details.m_truePredicates.m_size = 0;
    details.m_truePredicates.m_capacityAndFlags = 0x80000000;
    hkSerializeUtil_detectFormat(apStream, &details, apError);
    *apFormatType = details.m_formatType;
    details.m_truePredicates.m_size = 0;
    if (details.m_truePredicates.m_capacityAndFlags >= 0)
    {
        void** vtable = *(void***)&hkContainerHeapAllocator_s_alloc;
        ((void(__fastcall*)(void*, void*, int))vtable[4])((void*)&hkContainerHeapAllocator_s_alloc,
            details.m_truePredicates.m_data, 2 * (details.m_truePredicates.m_capacityAndFlags & 0x3fffffff));
    }
    details.m_truePredicates.m_data = nullptr;
    details.m_truePredicates.m_capacityAndFlags = 0x80000000;
    hkStringPtr_dtor(&details.m_version);
    return apFormatType;
}
}   // namespace f4m_141501740

// @f4 0x1415017f0
// hkSerializeUtil::detectFormat   hkserializeutil.cpp:844
namespace f4m_141501800 {
struct Guard_141501800
{
    char data[0x20];
};

struct Handle_141501800
{
    char pad00[0x10];
    void* target;                   // 0x10
};

Handle_141501800* hkIstream_ctor(Guard_141501800* guard, void* source) throw();
void hkIstream_dtor(Guard_141501800* guard) throw();
void hkSerializeUtil_detectFormat(void* target, void* a, void* b);

void hkSerializeUtil_detectFormat_3(void* source, void* a, void* b)
{
    Guard_141501800 guard;
    Handle_141501800* handle = hkIstream_ctor(&guard, source);
    hkSerializeUtil_detectFormat(handle->target, a, b);
    hkIstream_dtor(&guard);
}
}   // namespace f4m_141501800

// @f4 0x141501d30
// hkSerializeUtil::isLoadable   hkserializeutil.cpp:693
namespace f4m_141501d40 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual __int64 s4(__int64);
};
struct vc1 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual int s6(__int64);
};

extern unsigned char hkBinaryPackfileWriter_CURRENT_FILE_VERSION[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern unsigned char hkStructureLayout_HostLayoutRules[];
extern unsigned char hkSingleton_s_instance_2[];
extern "C" void hkStringPtr_ctor(__int64);
extern "C" void hkStringPtr_dtor(__int64);
extern "C" int hkSerializeUtil_detectFormat(__int64, __int64, int);
extern "C" int hkString_strCmp(__int64, __int64);
extern "C" int hkString_memCmp(__int64, __int64, int);
extern "C" __int64 hkTagfileReader_detectFormat(__int64, __int64);
extern "C" __int64 hkVersionUtil_getCurrentVersion();

static __forceinline void dealloc(__int64 allocator, __int64 ptr, unsigned int bytes)
{
    void** vt = *(void***)allocator;
    ((void (*)(__int64, __int64, unsigned int))vt[4])(allocator, ptr, bytes);
}

unsigned int hkSerializeUtil_isLoadable(__int64 a0)
{
    struct { __int64 q[5]; } lframe;

    __int64 v1004;
    __int64 v1005;
    __int64 v1010;
    __int64 v1019;
    __int64 v1020;
    __int64 v1025;
    __int64 v1036;
    __int64 v1050;
    __int64 v1051;
    unsigned int v1052;
    __int64 v1053;
    unsigned int v1067;
    unsigned int v1068;
    __int64 v1069;

    unsigned int v1075;
    __int64 v1088;
    __int64 v1097;
    __int64 v1098;
    __int64 v1099;
    unsigned int v1104;
    __int64 v1113;
    unsigned int v1114;
    __int64 v1115;
    __int64 v1116;
    __int64 v1117;
    unsigned int v1122;
    unsigned int v1131;
    unsigned int v1132;
    unsigned int v1135;
    __int64 v1134;
    unsigned int v1137;
    unsigned int v1166;
    unsigned int v1168;
    __int64 v_lh0;
    __int64 v1003;
    v1003 = (__int64)((__int64)(a0));
    if ((__int64)(a0) != (__int64)0) {
        __int64 v1070;
        v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
        v1005 = (__int64)((__int64)&v_lh0);
        v1010 = (__int64)((vc0*)((__int64)(a0)))->s4((__int64)(v1005));
        if ((unsigned char)*(unsigned char*)((char*)(v1010)) != (unsigned char)0) {
            v1019 = (__int64)((__int64)&v_lh0);
            v1020 = (__int64)(v1003);
            v1025 = (__int64)hkTagfileReader_detectFormat((__int64)(v1019), (__int64)(v1020));
            if ((int)*(int*)((char*)(v1025)) > (int)1) {
                return (unsigned int)1;
            }
            v1036 = (__int64)((__int64)&lframe + (__int64)8);
            hkStringPtr_ctor((__int64)(v1036));
            v1050 = (unsigned int)((unsigned int)0);
            v1051 = (__int64)((__int64)&lframe);
            v1052 = (unsigned int)((unsigned int)0);
            v1053 = (__int64)(v1003);
            *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1050);
            *(int*)((char*)((__int64)&lframe) + 32) = (int)((unsigned int)(v1050));
            *(int*)((char*)((__int64)&lframe) + 36) = (int)((int)((-2147483647 - 1)));
            hkSerializeUtil_detectFormat((__int64)(v1053), (__int64)(v1051), (int)((int)(v1052)));
            v1067 = (unsigned int)(*(int*)((char*)((__int64)&lframe)));
            if (v1067 == (int)2) {
                v1068 = (unsigned int)((unsigned int)(v1050) + (unsigned int)4);
                v1069 = (__int64)((__int64)hkStructureLayout_HostLayoutRules);
                v1070 = (__int64)((__int64)&lframe + (__int64)16);
                v1075 = (int)hkString_memCmp((__int64)(v1070), (__int64)(v1069), (int)((int)(v1068)));
                if (v1075 == (unsigned int)0) {
                    v1088 = (__int64)hkVersionUtil_getCurrentVersion();
                    v1097 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 8));
                    v1098 = (__int64)(v1097 & (__int64)(-2));
                    if (v1098 != (__int64)0) {
                        if (v1088 == (__int64)0) goto L141501e16;
                        v1099 = (__int64)(v1088);
                        v1104 = (int)hkString_strCmp((__int64)(v1098), (__int64)(v1099));
                    } else {
                        v1113 = (__int64)(-v1088);
                        v1104 = (unsigned int)((v1088 != (__int64)0) ? (unsigned int)(-1) : (unsigned int)0);
                    }
                    if (v1104 != (unsigned int)0) goto L141501e16;
                    v1114 = (unsigned int)((int)(*(int*)hkBinaryPackfileWriter_CURRENT_FILE_VERSION));
                    if ((int)*(int*)((char*)((__int64)&lframe) + 4) == (int)(v1114)) goto L141501e2c;
                    goto L141501e16;
                }
                v1067 = (unsigned int)(*(int*)((char*)((__int64)&lframe)));
            }
            if (v1067 != (unsigned int)3) goto L141501e33;
            L141501e16:;
            v1115 = (__int64)((__int64)(*(__int64*)hkSingleton_s_instance_2));
            v1116 = (__int64)((__int64)&lframe);
            v1117 = (__int64)(*(__int64*)((char*)(v1115)));
            v1122 = (int)((vc1*)(v1115))->s6((__int64)(v1116));
            if (v1122 == (unsigned int)0) goto L141501e33;
            L141501e2c:;
            v1131 = (unsigned int)((int)1);
            goto L141501e35;
            L141501e33:;
            v1131 = (unsigned int)((unsigned int)(v1050));
            L141501e35:;
            v1132 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 36));
            *(int*)((char*)((__int64)&lframe) + 32) = (int)((unsigned int)(v1050));
            if ((int)(v1132) >= (int)0) {
                v1134 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
                v1135 = (unsigned int)(v1132 & (unsigned int)1073741823);
                v1137 = (unsigned int)(v1135 + v1135);
                dealloc((__int64)hkContainerHeapAllocator_s_alloc, v1134, v1137);
            }
            *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1050);
            *(int*)((char*)((__int64)&lframe) + 36) = (int)((int)((-2147483647 - 1)));
            hkStringPtr_dtor((__int64)((__int64)&lframe + (__int64)8));
            v1166 = (unsigned int)(v1131);
            return (unsigned int)(v1166);
        }
    }
    v1168 = (unsigned int)((unsigned int)0);
    return (unsigned int)(v1168);
}
}   // namespace f4m_141501d40

// @f4 0x141501e90
// `anonymous namespace'::classSignaturesUpToDate   hkserializeutil.cpp:327
namespace f4m_141501ea0 {
namespace hkString {
    int strCmp(const char* a, const char* b);
    int strLen(const char* text);
}

class hkClass {
public:
    unsigned int getSignature(int flags) const;
};

class hkPackfileSectionHeader;

class hkPackfileHeader {
public:
    const hkPackfileSectionHeader* getSectionHeader(const void* data, int index) const;

    int m_magic[2];
    int m_userTag;
    int m_fileVersion;
    unsigned char m_layoutRules[4];
    int m_numSections;
};

class hkTypeInfoRegistry {
public:
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual const hkClass* getClass(const char* className);
};

class hkPackfileSectionHeader {
public:
    char m_sectionTag[20];
    int m_dataStart;
    int m_dataSize;
    int m_padding[9];
};

struct hkPackfileObject {
    unsigned int m_signature;
    unsigned char m_type;
    unsigned char m_name[1];
};

extern const char* hkBinaryPackfileWriter_SECTION_TAG_CLASSNAMES;

bool& classSignaturesUpToDate_f(bool& result, const void* data, hkTypeInfoRegistry* registry)
{
    int offset = 0;
    int i = 0;
    const hkPackfileHeader* header = static_cast<const hkPackfileHeader*>(data);
    const hkPackfileSectionHeader* section = header->getSectionHeader(data, 0);

    for (; i < header->m_numSections; ++i)
    {
        if (hkString::strCmp(section->m_sectionTag, hkBinaryPackfileWriter_SECTION_TAG_CLASSNAMES) == 0)
        {
            while (offset < section->m_dataSize - 6)
            {
                int position = section->m_dataStart + offset;
                const hkPackfileObject* object =
                    reinterpret_cast<const hkPackfileObject*>(static_cast<const char*>(data) + position);
                unsigned int signature = object->m_signature;
                if (object->m_name[0] == 0xFF)
                    break;
                if (object->m_type != 9)
                {
                    result = false;
                    return result;
                }
                const hkClass* klass = registry->getClass(reinterpret_cast<const char*>(object->m_name));
                if (!klass)
                {
                    result = false;
                    return result;
                }
                if (signature != klass->getSignature(0))
                {
                    result = false;
                    return result;
                }
                offset += hkString::strLen(reinterpret_cast<const char*>(object->m_name)) + 6;
            }
            result = true;
            return result;
        }
        ++section;
    }
    result = false;
    return result;
}
}   // namespace f4m_141501ea0

// @f4 0x141502d60
// hkAllocateStack<char>   hkmemoryrouter.h:372
namespace f4m_141502d70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

typedef uint8_t Elem;

Elem* hkAllocateStack_f(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace f4m_141502d70

// @f4 0x141502db0
// hkDeallocateStack<char>   hkmemoryrouter.h:385
namespace f4m_141502dc0 {
// src: Havok (hkDeallocateStack): returns a block to the thread's LIFO allocator; frees in place when it is the
// last block of the current slab, otherwise hands it to hkLifoAllocator::slowBlockFree (hkLifoAllocator_slowBlockFree).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkLifoAllocator)
class hkLifoAllocator
{
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            hkLifoAllocator_slowBlockFree(p, numBytes);
    }

    void hkLifoAllocator_slowBlockFree(void* p, int numBytes);   // hkLifoAllocator::slowBlockFree

    void* m_vtable;              // 00
    void* m_impl;                // 08
    int m_slabSize;              // 10
    void* m_cur;                 // 18
    void* m_end;                 // 20
    void* m_firstNonLifoEnd;     // 28
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot; its LIFO stack comes first)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;   // 00
};

void hkDeallocateStack141502dc0(void* p, int numBytes)
{
    int alignedBytes = (numBytes + 127) & ~127;
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, alignedBytes);
}
}   // namespace f4m_141502dc0

// @f4 0x141502ef0
// hkLocalBuffer<char>::hkLocalBuffer<char>   hklocalbuffer.h:69
namespace f4m_141502f00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<char>::hkLocalBuffer(int numElements, const char* what)
{
    m_p = hkAllocateStackInline<char>(numElements);
    m_size = numElements;
}
}   // namespace f4m_141502f00

// @f4 0x141502f90
// hkStringMap<hkTypeInfo const *,hkContainerHeapAllocator>::hkStringMap<hkTypeInfo const *,hkContainerHeapAllocator>   hkstringmap.h:48
namespace f4m_141502fa0 {
// src: reasoned; an empty tag type passed by value
struct Tag_141502fa0 {
    bool value;
};

void hkCachedHashMap_ctor(void* object, Tag_141502fa0 tag);

// src: reasoned; hkCachedHashMap_ctor with an empty tag argument, returning the object. Name unknown.
void* hkStringMap_ctor(void* object)
{
    hkCachedHashMap_ctor(object, Tag_141502fa0());
    return object;
}
}   // namespace f4m_141502fa0

// @f4 0x141502fd0
// hkSerializeUtil::FormatDetails::FormatDetails
namespace f4m_141502fe0 {
void hkStringPtr_ctor(void* self) throw();

struct Object_141502fe0
{
    char pad00[8];
    char member[0x10];          // 0x08
    void* data;                 // 0x18
    int size;                   // 0x20
    uint32_t capacityAndFlags;  // 0x24
};

Object_141502fe0* hkSerializeUtil_FormatDetails_ctor(Object_141502fe0* self)
{
    hkStringPtr_ctor(&self->member);
    self->data = 0;
    self->size = 0;
    self->capacityAndFlags = 0x80000000;
    return self;
}
}   // namespace f4m_141502fe0

// @f4 0x141503030
// hkBinaryTagfile::Header::Header
namespace f4m_141503040 {
struct Member10
{
	char data[0x10];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
	unsigned __int64 u20;
	unsigned int u28;
	unsigned int u2c;
};
void hkStringPtr_ctor(void* apThis);

Object* hkBinaryTagfile_Header_ctor(Object* apThis)
{
	hkStringPtr_ctor(&apThis->k10);
	apThis->u2c = 0x80000000;
	apThis->u20 = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace f4m_141503040

// @f4 0x141503060
// hkXmlTagfile::Header::Header
namespace f4m_141503070 {
extern "C" {
    void hkStringPtr_ctor(void* param);
}

struct TargetObject {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint64_t unk_0x10;
    uint64_t field_0x18;
    uint32_t field_0x20;
    uint32_t field_0x24;
};

void* hkXmlTagfile_Header_ctor(TargetObject* self) {
    hkStringPtr_ctor((uint8_t*)self + 8);
    self->field_0x18 = 0;
    self->field_0x20 = 0;
    self->field_0x24 = 0x80000000;
    return self;
}
}   // namespace f4m_141503070

// @f4 0x141503090
// hkPackfileWriter::Options::Options   hkpackfilewriter.h:67
namespace f4m_1415030a0 {
// src: Havok copy-constructor shape (hkArray(const hkArray&) appends the source items through the container heap
// allocator). Copies a record's scalars and pointer, then its array. Record name unknown.

struct hkContainerHeapAllocator;
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

struct Element;

// src: Havok (hkArray<T>: data, size, capacity | DONT_DEALLOCATE_FLAG)
struct ElementArray
{
    ElementArray(const ElementArray& a);

    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayBase_append(ElementArray* array, hkContainerHeapAllocator* allocator, const Element* items, int count);   // _append

ElementArray::ElementArray(const ElementArray& a) : m_data(0), m_size(0), m_capacityAndFlags(0x80000000)
{
    hkArrayBase_append(this, &hkContainerHeapAllocator_s_alloc, a.m_data, a.m_size);
}

struct HavokRecord1415030a0
{
    HavokRecord1415030a0(const HavokRecord1415030a0& rhs);

    uint32_t first;        // 00
    uint32_t second;       // 04
    uint8_t flagA;         // 08
    uint8_t flagB;         // 09
    void* object;          // 10
    ElementArray items;    // 18
};

HavokRecord1415030a0::HavokRecord1415030a0(const HavokRecord1415030a0& rhs)
    : first(rhs.first), second(rhs.second), flagA(rhs.flagA), flagB(rhs.flagB), object(rhs.object), items(rhs.items)
{
}
}   // namespace f4m_1415030a0

// @f4 0x141503110
// `anonymous namespace'::PeekStreamReader::PeekStreamReader   hkserializeutil.cpp:788
namespace f4m_141503120 {
extern void* DAT_142dbcdd8[]; // ??_7PeekStreamReader@?A0xf0ca5a43@@6B@

struct Reader_141503120;
void PeekStreamReader_expandPeekBuffer(Reader_141503120* reader, uint32_t size); // allocate the peek buffer

// src: RTTI (PeekStreamReader, anonymous namespace; Havok stream reader base)
struct Reader_141503120
{
    Reader_141503120* PeekStreamReader_ctor(void* stream); // constructor

    void**   vtable;   // 0x00
    uint32_t header;   // 0x08, Havok object header 0xffff0001
    uint8_t  unk0C[4];
    void*    stream;   // 0x10
    struct Buffer
    {
        void Init()
        {
            capacity = 0x80000000;
            data = NULL;
            size = 0;
        }
        void*    data;     // 0x18
        uint32_t size;     // 0x20
        uint32_t capacity; // 0x24
    } buffer;
    uint32_t position; // 0x28
};

Reader_141503120* Reader_141503120::PeekStreamReader_ctor(void* s)
{
    stream = s;
    header = 0xffff0001;
    vtable = DAT_142dbcdd8;
    buffer.Init();
    position = 0;
    PeekStreamReader_expandPeekBuffer(this, 0x200);
    return this;
}
}   // namespace f4m_141503120

// @f4 0x141503160
// hkSerializeDeprecated::XmlPackfileHeader::XmlPackfileHeader
namespace f4m_141503170 {
extern void hkStringPtr_ctor(void* self) throw();

struct Obj_141503170 {
    void* pad0;
    char m1[8];
    char m2[0x10];
    void* ptr;
    int a;
    int b;
};

Obj_141503170* hkSerializeDeprecated_XmlPackfileHeader_ctor(Obj_141503170* self)
{
    hkStringPtr_ctor(&self->m1);
    hkStringPtr_ctor(&self->m2);
    self->ptr = 0;
    self->a = 0;
    self->b = 0x80000000;
    return self;
}
}   // namespace f4m_141503170

// @f4 0x141503210
// hkPackfileHeader::hkPackfileHeader   hkpackfileheader.h:28
namespace f4m_141503220 {
struct Object;

struct Object
{
	unsigned int u0;
	unsigned int u4;
	char pad08[0x20];
	unsigned char u28;
	char pad29[0xf];
	unsigned int u38;
};

void hkString_memSet(Object*, unsigned int, unsigned int);

Object* hkPackfileHeader_ctor(Object* apThis, unsigned int auiArg1)
{
	hkString_memSet(apThis, (unsigned int)auiArg1 | 0xffffffff, 0x40);
	apThis->u0 = 0x57e0e057;
	apThis->u4 = 0x10c0c010;
	apThis->u28 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace f4m_141503220

// @f4 0x141503290
// hkTypeInfoRegistry::hkTypeInfoRegistry   hktypeinforegistry.h:23
namespace f4m_1415032a0 {
// Vtable of the type-info registry.  src: RTTI (class key)
extern "C" char DAT_142dbca48[];

// Operations passed by value to the cached hash map constructor.  src: reasoned name
struct hkStringMapOperations {};

// Constructs the cached hash map at +0x10.  src: reasoned name
void hkCachedHashMap_ctor(void* map, hkStringMapOperations ops);

// Type-info registry object constructed here.  src: PDB 1.10.155
struct hkTypeInfoRegistry {
    void** vtable;      // +0
    uint32_t memSizeAndRefCount; // +8
    char pad00c[4];
    char map10[0x18];   // +0x10
    uint32_t finishFlag;       // +0x28
    uint32_t informMemoryTracker; // +0x2c
};

// Constructs a type-info registry with the given finish and memory-tracker flags.  src: PDB 1.10.155
hkTypeInfoRegistry* hkTypeInfoRegistry_ctor(hkTypeInfoRegistry* self, int finishFlag, int informMemoryTracker)
{
    self->vtable = (void**)DAT_142dbca48;
    self->memSizeAndRefCount = 0xffff0001;
    hkCachedHashMap_ctor(self->map10, hkStringMapOperations());
    self->finishFlag = finishFlag;
    self->informMemoryTracker = informMemoryTracker;
    return self;
}
}   // namespace f4m_1415032a0

// @f4 0x141503320
// hkArray<hkDataClassImpl *,hkContainerTempAllocator>::~hkArray<hkDataClassImpl *,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_141503330 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerTempAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_dtor();
};

void BufferStub::hkArray_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerTempAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_141503330

// @f4 0x141503390
// hkLocalBuffer<char>::~hkLocalBuffer<char>   hklocalbuffer.h:76
namespace f4m_1415033a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<char>::~hkLocalBuffer()
{
    hkDeallocateStackInline(m_p, m_size);
}
}   // namespace f4m_1415033a0

// @f4 0x141503400
// hkRefPtr<hkClassNameRegistry const >::~hkRefPtr<hkClassNameRegistry const >   hkrefptr.inl:61
namespace f4m_141503410 {
class hkClass;

class hkReferencedObject141503410 {
public:
    virtual ~hkReferencedObject141503410();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields141503410 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields141503410 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_141503410(hkReferencedObject141503410*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject141503410* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_141503410

// @f4 0x141503460
// hkRefPtr<hkResource>::~hkRefPtr<hkResource>   hkrefptr.inl:61
namespace f4m_141503470 {
class hkClass;

class hkReferencedObject141503470 {
public:
    virtual ~hkReferencedObject141503470();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields141503470 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields141503470 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_141503470(hkReferencedObject141503470*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject141503470* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_141503470

// @f4 0x1415034f0
// hkSerializeUtil::FormatDetails::~FormatDetails
namespace f4m_141503500 {
// Havok's memory allocator interface.
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int a_numBytes);
	virtual void blockFree(void* a_ptr, int a_numBytes);
	virtual void* bufAlloc(int& a_reqNumBytesInOut);
	virtual void bufFree(void* a_ptr, int a_numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// hkContainerHeapAllocator: the heap that Havok's containers allocate from.
struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.
template <class T>
struct hkArray
{
	enum
	{
		CAPACITY_MASK = 0x3FFFFFFF,
		DONT_DEALLOCATE_FLAG = 0x80000000
	};

	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	void clearAndDeallocate()
	{
		m_size = 0;
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
			hkContainerHeapAllocator::get().bufFree(m_data, getCapacity() * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}

	T* m_data;               // 00
	int m_size;              // 08
	int m_capacityAndFlags;  // 0C
};

struct ShortArrayOwner;
void hkStringPtr_dtor(void* a_member);

struct ShortArrayOwner
{
	void hkSerializeUtil_FormatDetails_dtor();

	uint64_t unk00;              // 00
	uint64_t m_member08;         // 08
	uint64_t unk10;              // 10
	hkArray<uint16_t> m_values;  // 18
};

void ShortArrayOwner::hkSerializeUtil_FormatDetails_dtor()
{
	m_values.clearAndDeallocate();
	hkStringPtr_dtor(&m_member08);
}
}   // namespace f4m_141503500

// @f4 0x141503560
// hkBinaryTagfile::Header::~Header
namespace f4m_141503570 {
// The global allocator exposes a function table; its fifth slot frees a block.
struct AllocatorVtable {
    void* reserved0;
    void* reserved1;
    void* reserved2;
    void* reserved3;
    void (*Release)(void* allocator, void* block, uint32_t byteCount);
};

struct GlobalAllocator {
    AllocatorVtable* vtable;
};

extern GlobalAllocator hkContainerHeapAllocator_s_alloc;

void hkStringPtr_dtor(BSSpinLock* lock);

// A buffer record with an inline lock and a heap-allocated payload.
struct BufferRecord {
    void* unk00;
    void* unk08;
    BSSpinLock lock;
    void* unk18;
    void* block;
    uint32_t count;
    uint32_t capacity;
};

// hkBinaryTagfile_Header_dtor: releases the payload and resets the record before unlocking.
void hkBinaryTagfile_Header_dtor(BufferRecord* self)
{
    uint32_t storedCapacity = self->capacity;
    self->count = 0;

    if (static_cast<int32_t>(storedCapacity) >= 0) {
        hkContainerHeapAllocator_s_alloc.vtable->Release(&hkContainerHeapAllocator_s_alloc, self->block, (storedCapacity & 0x3fffffffu) * 2u);
    }

    self->block = nullptr;
    self->capacity = 0x80000000u;
    hkStringPtr_dtor(&self->lock);
}
}   // namespace f4m_141503570

// @f4 0x1415035c0
// hkXmlTagfile::Header::~Header
namespace f4m_1415035d0 {
struct WideBufferOwnerStorage
{
    void* vtable;
    void* baseState;
    void* context;
    void* data;
    unsigned int size;
    int capacityAndFlags;
};

struct WideBufferAllocator
{
    void** vtable;
};

extern WideBufferAllocator hkContainerHeapAllocator_s_alloc;
extern void hkStringPtr_dtor(void* base);

// src: reasoned name; frees owned wide-character storage before destroying the base state.
void DestroyWideBufferOwner(WideBufferOwnerStorage* owner)
{
    owner->size = 0;
    if (owner->capacityAndFlags >= 0) {
        unsigned int capacity = owner->capacityAndFlags & 0x3fffffff;
        typedef void (*FreeBlock)(WideBufferAllocator*, void*, unsigned int);
        ((FreeBlock)hkContainerHeapAllocator_s_alloc.vtable[4])(&hkContainerHeapAllocator_s_alloc, owner->data, capacity * 2);
    }
    owner->data = 0;
    owner->capacityAndFlags = static_cast<int>(0x80000000u);
    hkStringPtr_dtor(&owner->baseState);
}
}   // namespace f4m_1415035d0

// @f4 0x141503620
// hkPackfileWriter::Options::~Options
namespace f4m_141503630 {
struct HavokAllocator;
typedef void (*ReleaseBlock)(HavokAllocator* allocator, void* block, int32_t bytes);

struct HavokAllocator
{
    const ReleaseBlock* vtable;
};

struct IndexArrayOwner
{
    void* vtable;
    uint32_t referenceState;
    void* indexSource;
    uint16_t* indices;
    int32_t count;
    int32_t capacityAndFlags;
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;

void hkPackfileWriter_Options_dtor(IndexArrayOwner* owner)
{
    const int32_t capacityAndFlags = owner->capacityAndFlags;
    owner->count = 0;
    if (capacityAndFlags >= 0)
    {
        HavokAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->vtable[4](allocator, owner->indices, (capacityAndFlags & 0x3fffffff) * sizeof(uint16_t));
    }
    owner->indices = 0;
    owner->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141503630

// @f4 0x141503690
// hkTagfileWriter::Options::~Options
namespace f4m_1415036a0 {
class Allocator_1415036a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1415036a0 hkContainerHeapAllocator_s_alloc;

struct HalfBuffer_1415036a0 {
    uint32_t field00;
    uint32_t unk04;
    void* data;
    uint32_t field10;
    int32_t count;
};

void hkTagfileWriter_Options_dtor(HalfBuffer_1415036a0* buffer)
{
    int32_t count = buffer->count;
    buffer->field10 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        Allocator_1415036a0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1415036a0

// @f4 0x141503700
// `anonymous namespace'::PeekStreamReader::~PeekStreamReader
namespace f4m_141503710 {
extern "C" void* DAT_142c4a7c0;
extern "C" char hkContainerTempAllocator_s_alloc;

struct hkBaseObject_141503710 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" void PeekStreamReader_dtor(hkBaseObject_141503710* self)
{
    uint32_t flags = self->unk24;
    self->unk20 = 0;
    if (static_cast<int32_t>(flags) >= 0) {
        void* p = self->unk18;
        void** vt = *reinterpret_cast<void***>(&hkContainerTempAllocator_s_alloc);
        typedef void (*Fn)(void*, void*, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vt[4]);
        fn(&hkContainerTempAllocator_s_alloc, p, flags & 0x3FFFFFFF);
    }
    self->unk18 = nullptr;
    self->unk24 = 0x80000000;
    self->vtable = &DAT_142c4a7c0;
}
}   // namespace f4m_141503710

// @f4 0x141503760
// hkSerializeDeprecated::XmlPackfileHeader::~XmlPackfileHeader
namespace f4m_141503770 {
extern "C" void* hkContainerHeapAllocator_s_alloc;
extern "C" void hkStringPtr_dtor(void* self);

struct Cls_141503770 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* ptr20;
    uint32_t unk28;
    uint32_t flags2c;
};

extern "C" void hkSerializeDeprecated_XmlPackfileHeader_dtor(Cls_141503770* self)
{
    uint32_t flags = self->flags2c;
    self->unk28 = 0;
    if (static_cast<int32_t>(flags) >= 0) {
        void* p = self->ptr20;
        void** vt = *reinterpret_cast<void***>(&hkContainerHeapAllocator_s_alloc);
        typedef void (*Fn)(void*, void*, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vt[4]);
        fn(&hkContainerHeapAllocator_s_alloc, p, (flags & 0x3FFFFFFFU) * 2);
    }
    self->ptr20 = nullptr;
    self->flags2c = 0x80000000U;
    hkStringPtr_dtor(&self->unk10);
    hkStringPtr_dtor(&self->unk08);
}
}   // namespace f4m_141503770

// @f4 0x1415038a0
// hkTypeInfoRegistry::~hkTypeInfoRegistry
namespace f4m_1415038b0 {
extern void* DAT_142c4a7c0[];
void hkCachedHashMap_dtor(void* apThis);

void hkTypeInfoRegistry_dtor(void** apThis)
{
	hkCachedHashMap_dtor(apThis + 2);
	*apThis = DAT_142c4a7c0;
}
}   // namespace f4m_1415038b0

// @f4 0x1415038f0
// hkTagfileWriter::AddDataObjectListener::operator delete   hktagfilewriter.h:21
namespace f4m_141503900 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkTagfileWriter_AddDataObjectListener_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141503900

// @f4 0x141503940
// `anonymous namespace'::PeekStreamReader::operator delete   hkserializeutil.cpp:784
namespace f4m_141503950 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void PeekStreamReader_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141503950

// @f4 0x141503990
// hkBinaryTagfileWriter::operator delete   hkbinarytagfilewriter.h:17
namespace f4m_1415039a0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkBinaryTagfileWriter_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1415039a0

// @f4 0x1415039e0
// hkTagfileReader::operator delete   hktagfilereader.h:18
namespace f4m_1415039f0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkTagfileReader_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1415039f0

// @f4 0x141503a30
// hkTagfileWriter::operator delete   hktagfilewriter.h:16
namespace f4m_141503a40 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkTagfileWriter_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141503a40

// @f4 0x141503a80
// hkTypeInfoRegistry::operator delete   hktypeinforegistry.h:22
namespace f4m_141503a90 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkTypeInfoRegistry_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141503a90

// @f4 0x141503ad0
// hkXmlTagfileReader::operator delete   hkxmltagfilereader.h:18
namespace f4m_141503ae0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkXmlTagfileReader_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141503ae0

// @f4 0x141503b20
// hkXmlTagfileWriter::operator delete   hkxmltagfilewriter.h:17
namespace f4m_141503b30 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkXmlTagfileWriter_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141503b30

// @f4 0x141503c80
// hkTagfileWriter::AddDataObjectListener::`scalar deleting destructor'
namespace f4m_141503c90 {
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

hkObj* target_141503c90(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141503c90

// @f4 0x141503ce0
// `anonymous namespace'::ForwardingPackfileListerer::`scalar deleting destructor'
namespace f4m_141503cf0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // memory router TLS slot

class hkMemoryAllocator_141503cf0
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void BlockFree(void* memory, int bytes);   // 0x10
};

struct hkMemoryRouter_141503cf0
{
    char pad00[0x58];
    hkMemoryAllocator_141503cf0* heap;   // 0x58
};

// src: RTTI (vtable ??_7hkBaseObject@@6B@)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject_141503cf0 : public hkBaseObject
{
public:
    static void operator delete(void* memory, size_t bytes)
    {
        hkReferencedObject_141503cf0* object = static_cast<hkReferencedObject_141503cf0*>(memory);
        int size = object->memSizeAndFlags == 0xffff ? (int)bytes : object->memSizeAndFlags;
        static_cast<hkMemoryRouter_141503cf0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->BlockFree(memory, size);
    }

    uint16_t referenceCount;    // 0x08
    uint16_t memSizeAndFlags;   // 0x0A
};

// src: RTTI (`anonymous namespace'::ForwardingPackfileListerer, virtual slot 0: deleting destructor)
class ForwardingPackfileListener_141503cf0 : public hkReferencedObject_141503cf0
{
public:
    void* ForwardingPackfileListerer_scalar_deleting_destructor(uint32_t flags);

    char pad10[0x28 - 0x10];
};

// Destroys the listener and returns its memory to the Havok heap when bit 0 of the flags is set.
void* ForwardingPackfileListener_141503cf0::ForwardingPackfileListerer_scalar_deleting_destructor(uint32_t flags)
{
    this->ForwardingPackfileListener_141503cf0::~ForwardingPackfileListener_141503cf0();
    if (flags & 1)
        operator delete(this, sizeof(ForwardingPackfileListener_141503cf0));
    return this;
}
}   // namespace f4m_141503cf0

// @f4 0x141503d40
// `anonymous namespace'::PeekStreamReader::`scalar deleting destructor'
namespace f4m_141503d50 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerTempAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerTempAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern unsigned hkMemoryRouter_s_memoryRouter;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void v0();virtual void v1();virtual void Notify(void*,unsigned);};struct ThreadData{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;Callback* callback;};extern void* DAT_142c4a7c0[];struct Owner{void* vtable;unsigned short field08,size;unsigned field0c;void* field10;ArrayStorage array;void* field28;Owner* PeekStreamReader_scalar_deleting_destructor(unsigned);};Owner* Owner::PeekStreamReader_scalar_deleting_destructor(unsigned flags){array.release(1);vtable=DAT_142c4a7c0;if(flags&1){unsigned bytes=size==0xffff?0x30:size;ThreadData* thread=(ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);thread->callback->Notify(this,bytes);}return this;}
}   // namespace f4m_141503d50

// @f4 0x141503de0
// hkBinaryTagfileWriter::`scalar deleting destructor'
namespace f4m_141503df0 {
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

hkObj* target_141503df0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141503df0

// @f4 0x141503e40
// hkTagfileReader::`scalar deleting destructor'
namespace f4m_141503e50 {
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

hkObj* target_141503e50(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141503e50

// @f4 0x141503ea0
// hkTagfileWriter::`scalar deleting destructor'
namespace f4m_141503eb0 {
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

hkObj* target_141503eb0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141503eb0

// @f4 0x141503f00
// hkTypeInfoRegistry::`scalar deleting destructor'
namespace f4m_141503f10 {
void hkCachedHashMap_dtor(void* self);

extern char DAT_142c4a7c0;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Allocator_141503f10
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsBlock_141503f10
{
    char pad00[0x58];
    Allocator_141503f10* allocator;
};

struct Object_141503f10
{
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
};

Object_141503f10* hkTypeInfoRegistry_scalar_deleting_destructor(Object_141503f10* self, int flags)
{
    hkCachedHashMap_dtor((char*)self + 0x10);
    self->vtable = &DAT_142c4a7c0;

    if (flags & 1)
    {
        uint32_t size = 0x30;
        if (self->memSize != 0xffff)
            size = self->memSize;

        TlsBlock_141503f10* tls = (TlsBlock_141503f10*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->allocator->unk10(self, size);
    }

    return self;
}
}   // namespace f4m_141503f10

// @f4 0x141503f70
// hkXmlTagfileReader::`scalar deleting destructor'
namespace f4m_141503f80 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint64_t pad00[11];
    hkMemoryAllocator* m_heap;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_pad08;
    uint16_t m_memSizeAndFlags;
    uint32_t m_referenceCount;

    static void operator delete(void* p) {
        hkReferencedObject* obj = static_cast<hkReferencedObject*>(p);
        uint16_t memSize = obj->m_memSizeAndFlags;
        int size = sizeof(hkReferencedObject);
        if (memSize != 0xffff) {
            size = memSize;
        }
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(obj, size);
    }
};

// src: PC_PDB_2019 0x141503f80
void* hkXmlTagfileReader_scalar_deleting_destructor(hkReferencedObject* self, unsigned int flags) {
    self->hkBaseObject::~hkBaseObject();
    if (flags & 1) {
        hkReferencedObject::operator delete(self);
    }
    return self;
}
}   // namespace f4m_141503f80

// @f4 0x141503fd0
// hkXmlTagfileWriter::`scalar deleting destructor'
namespace f4m_141503fe0 {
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

hkObj* target_141503fe0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141503fe0

// @f4 0x141504040
// hkArrayBase<unsigned short>::_append   hkarray.inl:406
namespace f4m_141504050 {
struct ArrayAllocator;

struct WordArray
{
    uint16_t* entries;
    int32_t size;
    int32_t capacityAndFlags;
};

struct ReserveResult
{
    int32_t code;
};

void hkArrayUtil_reserve(ReserveResult* result, ArrayAllocator* allocator,
                   WordArray* array, int32_t capacity, int32_t elementSize);

inline void ReserveWords(WordArray* array, ArrayAllocator* allocator, int32_t size)
{
    const int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        const int32_t grownCapacity = capacity * 2;
        ReserveResult result;
        hkArrayUtil_reserve(&result, allocator, array,
                      size < grownCapacity ? grownCapacity : size, sizeof(uint16_t));
    }
}

void hkArrayBase_append(WordArray* array, ArrayAllocator* allocator,
                   const uint16_t* source, int32_t count)
{
    const int32_t size = array->size + count;
    if (size > (array->capacityAndFlags & 0x3fffffff))
    {
        ReserveWords(array, allocator, size);
    }

    uint16_t* destination = array->entries + array->size;
    for (int32_t index = 0; index < count; ++index)
    {
        destination[index] = source[index];
    }
    array->size = size;
}
}   // namespace f4m_141504050

// @f4 0x1415040e0
// hkArrayBase<hkDataClassImpl *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1415040f0 {
// Havok's allocator interface.  src: RTTI (hkMemoryAllocator)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// An hkArray of 8-byte elements (pointers).  src: Havok SDK (hkArrayBase layout and flags)
class hkPointerArray1415040f0 {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void clearAndDeallocate(hkMemoryAllocator& alloc);

    void** m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok SDK (hkArrayBase::_clearAndDeallocate)
void hkPointerArray1415040f0::clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(void*));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1415040f0

// @f4 0x141504140
// hkArrayBase<char>::_expandBy   hkarray.inl:351
namespace f4m_141504150 {
// src: Havok (hkArrayBase<T>::_expandBy for a 1-byte element): grows the array by n elements (reserving
// max(new size, twice the capacity) through hkArrayUtil::_reserve when needed) and returns the first new element.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element141504150
{
    char data[0x1];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase141504150
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
T* hkArrayBase141504150<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    int newSize = oldSize + n;
    if (getCapacity() < newSize) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (newSize < capacity2) ? capacity2 : newSize;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size += n;
    return m_data + oldSize;
}

template class hkArrayBase141504150<Element141504150>;
}   // namespace f4m_141504150

// @f4 0x1415041b0
// hkArrayBase<unsigned short>::_pushBack   hkarray.inl:274
namespace f4m_1415041c0 {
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


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1415041c0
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

template void hkArrayBase<unsigned short>::_pushBack(hkMemoryAllocator& alloc, unsigned short const& t);
}   // namespace f4m_1415041c0

// @f4 0x141504200
// hkArrayBase<char>::_reserveExactly   hkarray.inl:65
namespace f4m_141504210 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArrayBase_reserveExactly(hkArray8* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        hkArrayUtil_reserve(res, alloc, self, numElem, 1);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141504210

// @f4 0x141504250
// `anonymous namespace'::ForwardingPackfileListerer::addDataObjectCallback   hkserializeutil.cpp:258
namespace f4m_141504260 {
// src: PC_PDB_2019 0x141504260

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}
    void addExternalReference() const
    {
        ++m_externalCount;
        ++m_count;
    }

    mutable unsigned short m_externalCount; // 08
    mutable short m_memSize;                // 0a
    mutable int m_count;                    // 0c
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual void f1();                  // 08
    virtual const char* getName() const; // 10
};

class hkDataClass
{
public:
    hkDataClass(const hkDataClassImpl* impl) : m_impl(impl) {}
    const char* getName() const { return m_impl->getName(); }
    const hkDataClassImpl* m_impl;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual hkDataObject_Handle getHandle() const = 0; // 08
    virtual const hkDataClassImpl* getClass() const = 0; // 10
};

class hkDataObject
{
public:
    hkDataObject() : m_impl(0) {}
    hkDataObject(hkDataObjectImpl* impl) : m_impl(impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }
    hkDataObject(const hkDataObject& other) : m_impl(other.m_impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }

    bool isNull() const { return m_impl == 0; }

    hkDataClass getClass() const { return hkDataClass(m_impl->getClass()); }

    hkDataObject_Handle getHandle() const
    {
        hkDataObject_Handle h = { 0, 0 };
        return m_impl ? m_impl->getHandle() : h;
    }

    hkDataObjectImpl* m_impl;
};

class hkDataWorldNative
{
public:
    hkDataObjectImpl* wrapObject(void* object, const hkClass& klass) const;
};

class hkClassNameRegistry : public hkReferencedObject
{
public:
    virtual void f4();                                                  // 20
    virtual const hkClass* getClassByName(const char* name) const = 0;  // 28
};

class hkPackfileWriter
{
public:
    class AddObjectListener : public hkReferencedObject
    {
    public:
        virtual void addObjectCallback(void*& objectOut, const hkClass*& klassOut) = 0; // 20
    };
};

class hkTagfileWriter
{
public:
    class AddDataObjectListener : public hkReferencedObject
    {
    public:
        virtual hkDataObject addDataObjectCallback(const hkDataObject& object) = 0; // 20
    };
};

namespace
{
    class ForwardingPackfileListerer : public hkTagfileWriter::AddDataObjectListener
    {
    public:
        virtual hkDataObject addDataObjectCallback(const hkDataObject& object);

        hkPackfileWriter::AddObjectListener* m_listener; // 10
        hkDataWorldNative* m_world;                      // 18
        const hkClassNameRegistry* m_classNameRegistry;  // 20
    };

    hkDataObject ForwardingPackfileListerer::addDataObjectCallback(const hkDataObject& object)
    {
        if (m_listener && !object.isNull())
        {
            const hkDataClassImpl* classPtr = object.getClass().m_impl;
            const char* name = classPtr->getName();
            const hkClass* objPtr = m_classNameRegistry->getClassByName(name);

            hkDataObject_Handle handle = object.getHandle();
            const hkClass* klass = handle.p1 ? (const hkClass*)handle.p1 : objPtr;

            void* objectOut = handle.p0;
            const hkClass* klassOut = klass;
            m_listener->addObjectCallback(objectOut, klassOut);

            if (objectOut != handle.p0 || klassOut != klass)
            {
                if (objectOut)
                    return hkDataObject(m_world->wrapObject(objectOut, *klassOut));
                return hkDataObject();
            }
        }

        return object;
    }
}
}   // namespace f4m_141504260

// @f4 0x1415043e0
// hkContentPredicate::applyPredicate   hkcontentpredicate.h:83
namespace f4m_1415043f0 {
// src: reasoned; a 16-byte value of four floats
struct Vector4_1415043f0 {
    float x;
    float y;
    float z;
    float w;
};

// src: reasoned layout: a callback stored at +0x10
struct Callback_1415043f0 {
    void* unk00;                                       // 00
    void* unk08;                                       // 08
    void* (*function)(const __m128* value);            // 10
};

// src: reasoned; calls the stored callback with a local copy of the value. Name unknown.
void* hkContentPredicate_applyPredicate(const Callback_1415043f0* callback, const Vector4_1415043f0* value)
{
    __m128 copy = _mm_loadu_ps(&value->x);
    return callback->function(&copy);
}
}   // namespace f4m_1415043f0

// @f4 0x141504410
// hkTypeInfoRegistry::cleanupLoadedObject   hktypeinforegistry.h:52
namespace f4m_141504420 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkTypeInfo_cleanupLoadedObject(void*, void*);
void* hkCachedHashMap_getWithDefault(void*, void*, int);

void* hkTypeInfoRegistry_cleanupLoadedObject(Object* apArg1, void* apArg2, void* apArg3)
{
    void* result = hkCachedHashMap_getWithDefault(&apArg1->m10, apArg3, 0);
    if (result != 0)
    {
        hkTypeInfo_cleanupLoadedObject(result, apArg2);
    }
    return result;
}
}   // namespace f4m_141504420

// @f4 0x141504460
// hkArray<hkDataClassImpl *,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141504470 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_141504470 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_141504470 hkContainerTempAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_141504470 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_clearAndDeallocate(PointerArray_141504470* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_141504470* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141504470

// @f4 0x1415044c0
// hkArray<char,hkContainerTempAllocator>::expandBy   hkarray.h:352
namespace f4m_1415044d0 {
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

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct hkContainerTempAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerTempAllocator::s_alloc
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerTempAllocator::get(const void*)
{
    return hkContainerTempAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1415044d0
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template char* hkArray<char, hkContainerTempAllocator>::expandBy(int n);
}   // namespace f4m_1415044d0

// @f4 0x141504610
// hkTypeInfoRegistry::finishLoadedObject   hktypeinforegistry.h:37
namespace f4m_141504620 {
void* hkCachedHashMap_getWithDefault(void* context, void* allocator, void* unused);
void hkTypeInfo_finishLoadedObject(void* object, void* key, uint32_t value);

struct FactoryContext_141504620
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t value;
};

void* hkTypeInfoRegistry_finishLoadedObject(FactoryContext_141504620* context, void* key, void* allocator)
{
    void* object = hkCachedHashMap_getWithDefault((uint8_t*)context + 0x10, allocator, 0);
    if (object != nullptr)
    {
        hkTypeInfo_finishLoadedObject(object, key, context->value);
        return object;
    }
    return nullptr;
}
}   // namespace f4m_141504620

// @f4 0x1415046a0
// hkDataObject::getClass   hkdataobject.inl:144
namespace f4m_1415046b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*);
};

struct Object3
{
    void* m0; // +0x0
};


void* hkDataObject_getClass(Object* apArg1, Object3* apArg2)
{
    apArg2->m0 = apArg1->m0->vf2(apArg2);
    return apArg2;
}
}   // namespace f4m_1415046b0

// @f4 0x1415046d0
// hkDataObject::getHandle   hkdataobject.inl:137
namespace f4m_1415046e0 {
struct hkDataObject_Handle {
    void* p0;
    void* p1;
};

class hkDataObjectImpl {
public:
    virtual void dummy0();
    virtual hkDataObject_Handle getHandle() const;
};

class hkDataObject {
public:
    // src: PC_PDB_2019 0x1415046e0
    hkDataObject_Handle getHandle() const;
    hkDataObjectImpl* m_impl;
};

hkDataObject_Handle hkDataObject::getHandle() const
{
    hkDataObject_Handle h = { 0, 0 };
    return m_impl ? m_impl->getHandle() : h;
}
}   // namespace f4m_1415046e0

// @f4 0x141504800
// hkTypeInfoRegistry::getTypeInfo   hktypeinforegistry.h:89
namespace f4m_141504810 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkCachedHashMap_getWithDefault(void*, void*, int);

void hkTypeInfoRegistry_getTypeInfo(Object* apArg1, void* apArg2)
{
    hkCachedHashMap_getWithDefault(&apArg1->m10, apArg2, 0);
}
}   // namespace f4m_141504810

// @f4 0x141504810
// hkTypeInfo::getTypeName   hktypeinfo.h:37
namespace f4m_141504820 {
__int64 hkTypeInfo_getTypeName(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141504820

// @f4 0x141504820
// hkStringMap<hkTypeInfo const *,hkContainerHeapAllocator>::getValue   hkstringmap.h:143
namespace f4m_141504830 {
void hkCachedHashMap_getValue();

void hkStringMap_getValue(void)
{
    hkCachedHashMap_getValue();
    return;
}
}   // namespace f4m_141504830

// @f4 0x141504830
// hkPointerMap<unsigned __int64,int,hkContainerHeapAllocator>::getWithDefault   hkpointermap.h:185
namespace f4m_141504840 {
void hkMapBase_getWithDefault(void* a, void* b, int64_t value);

// Forwards with the value widened.
void hkPointerMap_getWithDefault(void* a, void* b, int32_t value)
{
    hkMapBase_getWithDefault(a, b, value);
}
}   // namespace f4m_141504840

// @f4 0x141504840
// hkStringMap<hkTypeInfo const *,hkContainerHeapAllocator>::getWithDefault   hkstringmap.h:87
namespace f4m_141504850 {
void hkCachedHashMap_getWithDefault();

void hkStringMap_getWithDefault(void)
{
    hkCachedHashMap_getWithDefault();
    return;
}
}   // namespace f4m_141504850

// @f4 0x141504850
// hkArrayBase<unsigned short>::indexOf   hkarray.inl:236
namespace f4m_141504860 {
// hkArray<hkUint16>.
struct UInt16Array141504860 {
    uint16_t* data;  // 00
    int32_t size;    // 08
    int32_t capacity;// 0C

    int32_t hkArrayBase_indexOf(const uint16_t& value, int32_t start, int32_t end) const;
};

// hkArray::indexOf: the first index in [start, end) holding `value` (end < 0 means the whole array), or -1.
int32_t UInt16Array141504860::hkArrayBase_indexOf(const uint16_t& value, int32_t start, int32_t end) const
{
    if (end < 0)
    {
        end = size;
    }
    for (int32_t i = start; i < end; ++i)
    {
        if (data[i] == value)
        {
            return i;
        }
    }
    return -1;
}
}   // namespace f4m_141504860

// @f4 0x141504890
// hkStringMap<hkTypeInfo const *,hkContainerHeapAllocator>::insert   hkstringmap.h:56
namespace f4m_1415048a0 {
void hkCachedHashMap_insert();

void hkStringMap_insert(void)
{
    hkCachedHashMap_insert();
    return;
}
}   // namespace f4m_1415048a0

// @f4 0x1415048a0
// hkDataObject::isNull   hkdataobject.inl:190
namespace f4m_1415048b0 {
class NiObject {
public:
    bool hkDataObject_isNull();

    void* vtable;
};

bool NiObject::hkDataObject_isNull()
{
    return vtable == 0;
}
}   // namespace f4m_1415048b0

// @f4 0x1415048b0
// `anonymous namespace'::PeekStreamReader::isOk   hkserializeutil.cpp:793
namespace f4m_1415048c0 {
// A bool returned through a hidden result slot.
struct BoolResult {
    BoolResult() {}
    BoolResult(bool value) : value(value) {}
    bool value;
};

class InnerStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual BoolResult HasData();
};

// Reads ahead from an inner stream.  src: RTTI
class PeekStreamReader {
public:
    BoolResult PeekStreamReader_isOk();

    void* vtable;
    uint64_t unk08;
    InnerStream* inner;
    uint64_t unk18;
    uint64_t unk20;
    int32_t position;
};

// True while a position is set and the inner stream still has data.
BoolResult PeekStreamReader::PeekStreamReader_isOk() {
    if (position >= 0 && inner->HasData().value) {
        return BoolResult(true);
    }
    return BoolResult(false);
}
}   // namespace f4m_1415048c0

// @f4 0x1415048f0
// `anonymous namespace'::PeekStreamReader::isSeekTellSupported   hkserializeutil.cpp:822
namespace f4m_141504900 {
// src: reasoned; a stub that reports no value.
int PeekStreamReader_isSeekTellSupported()
{
    return 0;
}
}   // namespace f4m_141504900

// @f4 0x141504900
// hkStringMap<hkTypeInfo const *,hkContainerHeapAllocator>::isValid   hkstringmap.h:161
namespace f4m_141504910 {
void hkCachedHashMap_isValid(void*, void*);

void* hkStringMap_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141504910

// @f4 0x141504920
// hkTypeInfoRegistry::merge   hktypeinforegistry.h:78
namespace f4m_141504930 {
extern uint64_t hkCachedHashMap_getIterator(uint64_t);
extern uint64_t hkCachedHashMap_getKey(uint64_t, uint64_t);
extern uint64_t hkCachedHashMap_getNext(uint64_t, uint64_t);
extern uint64_t hkCachedHashMap_getValue(uint64_t, uint64_t);
extern void hkCachedHashMap_insert(uint64_t, uint64_t, uint64_t);
extern void hkCachedHashMap_isValid(uint64_t, uint64_t, uint64_t);

void hkTypeInfoRegistry_merge(int64_t argument1,int64_t argument2)
{
  uint64_t value1;
  uint64_t value2;
  uint64_t value3;
  char buffer10 [8];

  argument2 = argument2 + 0x10;
  value1 = hkCachedHashMap_getIterator((uint64_t)(argument2));
  hkCachedHashMap_isValid((uint64_t)(argument2), (uint64_t)(buffer10), (uint64_t)(value1));
  while (buffer10[0] != '\0') {
    value2 = hkCachedHashMap_getValue((uint64_t)(argument2), (uint64_t)(value1));
    value3 = hkCachedHashMap_getKey((uint64_t)(argument2), (uint64_t)(value1));
    hkCachedHashMap_insert((uint64_t)(argument1 + 0x10), (uint64_t)(value3), (uint64_t)(value2));
    value1 = hkCachedHashMap_getNext((uint64_t)(argument2), (uint64_t)(value1));
    hkCachedHashMap_isValid((uint64_t)(argument2), (uint64_t)(buffer10), (uint64_t)(value1));
  }
  return;
}
}   // namespace f4m_141504930

// @f4 0x1415049d0
// `anonymous namespace'::PeekStreamReader::peek   hkserializeutil.cpp:806
namespace f4m_1415049e0 {
extern "C" void PeekStreamReader_expandPeekBuffer(void* self, uint32_t count);
extern "C" void hkString_memCpy(const void* src, void* dst, uint32_t size);

struct Cls_1415049e0 {
    uint8_t unk00[0x18];
    void* unk18;
    uint32_t unk20;
    uint8_t unk24[4];
    int32_t unk28;
};

extern "C" uint32_t PeekStreamReader_peek(Cls_1415049e0* self, const void* src, uint32_t count)
{
    int32_t r8d = self->unk28 + count;
    if (r8d >= static_cast<int32_t>(self->unk20)) {
        PeekStreamReader_expandPeekBuffer(self, count);
    }
    int32_t rax = self->unk28;
    int32_t ecx = static_cast<int32_t>(self->unk20) - rax;
    if (ecx < static_cast<int32_t>(count)) {
        count = ecx;
    }
    if (count != 0) {
        void* dst = static_cast<uint8_t*>(self->unk18) + rax;
        hkString_memCpy(src, dst, count);
    }
    return count;
}
}   // namespace f4m_1415049e0

// @f4 0x141504a40
// hkArray<unsigned short,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141504a50 {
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


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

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

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141504a50
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

template void hkArray<unsigned short, hkContainerHeapAllocator>::pushBack(unsigned short const& e);
}   // namespace f4m_141504a50

// @f4 0x141504ac0
// `anonymous namespace'::PeekStreamReader::read   hkserializeutil.cpp:798
namespace f4m_141504ad0 {
// `anonymous namespace'::PeekStreamReader, virtual function slot 5 (src: RTTI).
// The function reads a byte count through the vtable and accumulates it in a member.
namespace {

class PeekStreamReader {
public:
    virtual int slot0() = 0;
    virtual int slot1() = 0;
    virtual int slot2() = 0;
    virtual int slot3() = 0;
    virtual int slot4() = 0;
    virtual int peek();
    virtual int slot6() = 0;
    virtual int readCount() = 0;   // vtable offset 0x38

    char reserved[0x20];
    int accumulated;
};

int PeekStreamReader::peek() {
    int n = readCount();
    accumulated += n;
    return n;
}

}   // namespace
}   // namespace f4m_141504ad0

// @f4 0x141504ae0
// hkTypeInfoRegistry::registerTypeInfo   hktypeinforegistry.h:29
namespace f4m_141504af0 {
void hkCachedHashMap_insert(void* self, void* value, void* ptr);

void hkTypeInfoRegistry_registerTypeInfo(void* self, void** arg)
{
    hkCachedHashMap_insert((char*)self + 0x10, *arg, arg);
}
}   // namespace f4m_141504af0

// @f4 0x141504af0
// hkDataRefCounted::removeExternalReference   hkdataobjectimpl.h:87
namespace f4m_141504b00 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkDataRefCounted
{
public:
    virtual void unknown000(int flags) const;
    mutable uint16_t externalReferences;
    mutable uint32_t referenceCount;
};

void hkDataRefCounted_removeExternalReference(const hkDataRefCounted* object)
{
    object->externalReferences += 0xffff;
    if (--object->referenceCount == 0)
        object->unknown000(1);
}
}   // namespace f4m_141504b00

// @f4 0x141504b10
// hkDataRefCounted::removeReference   hkdataobjectimpl.h:67
namespace f4m_141504b20 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkDataRefCounted
{
    virtual void unknown000(int flags) const;
    uint8_t unknown008[0x4];
    mutable uint32_t refCount;
};

void hkDataRefCounted_removeReference(const hkDataRefCounted* object)
{
    if (--object->refCount == 0)
        object->unknown000(1);
}
}   // namespace f4m_141504b20

// @f4 0x141504b30
// hkArray<char,hkContainerTempAllocator>::reserveExactly   hkarray.h:347
namespace f4m_141504b40 {
// The static member hkContainerTempAllocator::s_alloc, declared as a placeholder global because the checker binds only placeholders.

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x141504b40 (struct hkResult hkArray<char,struct hkContainerTempAllocator>::reserveExactly(int)); 0x1414d7140 (hkArrayUtil::_reserve)

class hkMemoryAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserveExactly(hkMemoryAllocator& alloc, int n);

    uint8_t unknown000[0xc];
    int m_capacityAndFlags;
};

template <typename T>
hkResult hkArrayBase<T>::_reserveExactly(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n)
    {
        return hkArrayUtil::_reserve(alloc, this, n, sizeof(T));
    }

    return HK_SUCCESS;
}

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    hkResult reserveExactly(int size);
};

template <typename T, typename Allocator>
hkResult hkArray<T, Allocator>::reserveExactly(int size)
{
    return hkArrayBase<T>::_reserveExactly(AllocatorType().get(this), size);
}

template hkResult hkArray<char, hkContainerTempAllocator>::reserveExactly(int size);
}   // namespace f4m_141504b40

// @f4 0x141504b90
// hkRefPtr<hkResource>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141504ba0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_141504ba0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141504ba0
template <>
void hkRefPtr<Obj_141504ba0>::setAndDontIncrementRefCount(Obj_141504ba0* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141504ba0

// @f4 0x141504cc0
// `anonymous namespace'::ForwardingPackfileListerer::wrapObject   hkserializeutil.cpp:287
namespace f4m_141504cd0 {
struct CountedObject_141504cd0
{
    uint64_t unk00;
    uint16_t shortCount;
    uint32_t intCount;
};

struct SourceObject_141504cd0
{
    uint64_t unk00;
    uint64_t unk08;
    void* context;                
};

void* hkDataWorldNative_wrapObject(void* context, void* key, void* arg, void* allocator);

CountedObject_141504cd0** ForwardingPackfileListerer_wrapObject(SourceObject_141504cd0* source, CountedObject_141504cd0** out, void* key, void* arg)
{
    if (key != 0)
    {
        CountedObject_141504cd0* result = (CountedObject_141504cd0*)hkDataWorldNative_wrapObject(*(void**)((char*)source + 0x18), key, arg, arg);
        *out = result;
        if (result != 0)
        {
            ++result->shortCount;
            ++result->intCount;
        }
    }
    else
    {
        *out = 0;
    }
    return out;
}
}   // namespace f4m_141504cd0
