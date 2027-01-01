#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>

// @f4 0x141e000a0
// finishLoadedObjecthclSimClothDataLandscapeCollisionData   hclsimclothdatareflection.cpp:83
namespace f4m_141e000b0 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthclSimClothDataLandscapeCollisionData_f()
{
}
}   // namespace f4m_141e000b0

// @f4 0x141e000b0
// cleanupLoadedObjecthclSimClothDataLandscapeCollisionData   hclsimclothdatareflection.cpp:89
namespace f4m_141e000c0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclSimClothDataLandscapeCollisionData_f()
{
}
}   // namespace f4m_141e000c0

// @f4 0x141e000c0
// finishLoadedObjecthclSimClothDataOverridableSimulationInfo   hclsimclothdatareflection.cpp:140
namespace f4m_141e000d0 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthclSimClothDataOverridableSimulationInfo_f()
{
}
}   // namespace f4m_141e000d0

// @f4 0x141e000d0
// cleanupLoadedObjecthclSimClothDataOverridableSimulationInfo   hclsimclothdatareflection.cpp:146
namespace f4m_141e000e0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclSimClothDataOverridableSimulationInfo_f()
{
}
}   // namespace f4m_141e000e0

// @f4 0x141e000e0
// finishLoadedObjecthclSimClothDataParticleData   hclsimclothdatareflection.cpp:194
namespace f4m_141e000f0 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthclSimClothDataParticleData_f()
{
}
}   // namespace f4m_141e000f0

// @f4 0x141e000f0
// cleanupLoadedObjecthclSimClothDataParticleData   hclsimclothdatareflection.cpp:200
namespace f4m_141e00100 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclSimClothDataParticleData_f()
{
}
}   // namespace f4m_141e00100

// @f4 0x141e00100
// finishLoadedObjecthclSimClothDataCollidableTransformMap   hclsimclothdatareflection.cpp:268
namespace f4m_141e00110 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthclSimClothDataCollidableTransformMap_f()
{
}
}   // namespace f4m_141e00110

// @f4 0x141e00110
// cleanupLoadedObjecthclSimClothDataCollidableTransformMap   hclsimclothdatareflection.cpp:274
namespace f4m_141e00120 {
void hclSimClothData_CollidableTransformMap_dtor();

void cleanupLoadedObjecthclSimClothDataCollidableTransformMap_f(void)
{
    hclSimClothData_CollidableTransformMap_dtor();
    return;
}
}   // namespace f4m_141e00120

// @f4 0x141e00120
// cleanupLoadedObjecthclSimClothDataCollidablePinchingData   hclsimclothdatareflection.cpp:321
namespace f4m_141e00130 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclSimClothDataCollidablePinchingData_f()
{
}
}   // namespace f4m_141e00130

// @f4 0x141e00130
// finishLoadedObjecthclSimClothDataTransferMotionData   hclsimclothdatareflection.cpp:377
namespace f4m_141e00140 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthclSimClothDataTransferMotionData_f()
{
}
}   // namespace f4m_141e00140

// @f4 0x141e00140
// cleanupLoadedObjecthclSimClothDataTransferMotionData   hclsimclothdatareflection.cpp:383
namespace f4m_141e00150 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclSimClothDataTransferMotionData_f()
{
}
}   // namespace f4m_141e00150

// @f4 0x141e00150
// finishLoadedObjecthclSimClothData   hclsimclothdatareflection.cpp:454
namespace f4m_141e00160 {
uint64_t hkStringPtr_ctor(uint64_t);

extern unsigned char DAT_142e8b898[];

void finishLoadedObjecthclSimClothData_f(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 0x30) - 0x30) = reinterpret_cast<uintptr_t>(DAT_142e8b898);
        hkStringPtr_ctor((arg1 + 0x30));
    }
}
}   // namespace f4m_141e00160

// @f4 0x141e00180
// cleanupLoadedObjecthclSimClothData   hclsimclothdatareflection.cpp:460
namespace f4m_141e00190 {
struct Object_141e00190
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthclSimClothData_f();
};

// Calls virtual function 0 with 0.
void Object_141e00190::cleanupLoadedObjecthclSimClothData_f()
{
    Call(0);
}
}   // namespace f4m_141e00190

// @f4 0x141e00190
// getVtablehclSimClothData   hclsimclothdatareflection.cpp:464
namespace f4m_141e001a0 {
void hkStringPtr_ctor(void* object, int value);

class hclSimClothData
{
public:
    virtual void unknown000();
    uint8_t unknown008[0x28];
    uint8_t unknown030[0x150];
};

uint64_t getVtablehclSimClothData_f()
{
    hclSimClothData data;
    hkStringPtr_ctor(data.unknown030, 0);
    return *(uint64_t*)&data;
}
}   // namespace f4m_141e001a0

// @f4 0x141e005d0
// hclSimClothData::CollidableTransformMap::operator delete   hclsimclothdata.h:233
namespace f4m_141e005e0 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hclSimClothData_CollidableTransformMap_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace f4m_141e005e0

// @f4 0x141e00660
// hclSimClothData::CollidableTransformMap::`scalar deleting destructor'
namespace f4m_141e00670 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hclSimClothData_CollidableTransformMap_dtor(void* p);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* hclSimClothData_CollidableTransformMap_scalar_deleting_destructor(void* p, uint32_t flags) {
    hclSimClothData_CollidableTransformMap_dtor(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        r->m_heap->blockFree(p, 0x28);
    }
    return p;
}
}   // namespace f4m_141e00670

// @f4 0x142b0dd70
// `dynamic initializer for 'hclSimClothDataClass''   hclsimclothdatareflection.cpp:444
namespace f4m_142b0dd80 {
extern unsigned char hclSimClothDataClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hclSimClothDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclSimClothDataClass()
{
    hkClass_ctor(hclSimClothDataClass_f, "hclSimClothData", hkReferencedObjectClass_f, 384, 0, 0, 0, 0, hclSimClothDataClass_Members, 24, 0, 0, 0, 11);
}
}   // namespace f4m_142b0dd80

// @f4 0x142b0dde0
// `dynamic initializer for 'hclSimClothDataCollidablePinchingDataClass''   hclsimclothdatareflection.cpp:311
namespace f4m_142b0ddf0 {
extern unsigned char hclSimClothData_CollidablePinchingDataClass_Members[];
extern unsigned char hclSimClothDataCollidablePinchingDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclSimClothDataCollidablePinchingDataClass()
{
    hkClass_ctor(hclSimClothDataCollidablePinchingDataClass_f, "hclSimClothDataCollidablePinchingData", 0, 8, 0, 0, 0, 0, hclSimClothData_CollidablePinchingDataClass_Members, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142b0ddf0

// @f4 0x142b0de50
// `dynamic initializer for 'hclSimClothDataCollidableTransformMapClass''   hclsimclothdatareflection.cpp:258
namespace f4m_142b0de60 {
extern unsigned char hclSimClothData_CollidableTransformMapClass_Members[];
extern unsigned char hclSimClothDataCollidableTransformMap_Default[];
extern unsigned char hclSimClothDataCollidableTransformMapClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hclSimClothDataCollidableTransformMapClass()
{
    hkClass_ctor(hclSimClothDataCollidableTransformMapClass_f, "hclSimClothDataCollidableTransformMap", 0, 40, 0, 0, 0, 0, hclSimClothData_CollidableTransformMapClass_Members, 3, hclSimClothDataCollidableTransformMap_Default, 0, 0, 0);
}
}   // namespace f4m_142b0de60

// @f4 0x142b0dec0
// `dynamic initializer for 'hclSimClothDataLandscapeCollisionDataClass''   hclsimclothdatareflection.cpp:73
namespace f4m_142b0ded0 {
extern unsigned char hclSimClothData_LandscapeCollisionDataClass_Members[];
extern unsigned char hclSimClothDataLandscapeCollisionDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclSimClothDataLandscapeCollisionDataClass()
{
    hkClass_ctor(hclSimClothDataLandscapeCollisionDataClass_f, "hclSimClothDataLandscapeCollisionData", 0, 20, 0, 0, 0, 0, hclSimClothData_LandscapeCollisionDataClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ded0

// @f4 0x142b0df20
// `dynamic initializer for 'hclSimClothDataOverridableSimulationInfoClass''   hclsimclothdatareflection.cpp:130
namespace f4m_142b0df30 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

extern hkClass hclSimClothDataOverridableSimulationInfoClass_f;
extern const hkClassMember hclSimClothData_OverridableSimulationInfoClass_Members[];

void init_hclSimClothDataOverridableSimulationInfoClass()
{
    hkClass_ctor(&hclSimClothDataOverridableSimulationInfoClass_f, "hclSimClothDataOverridableSimulationInfo", 0, 0x20,
        0, 0, 0, 0, hclSimClothData_OverridableSimulationInfoClass_Members, 7, 0, 0, 0, 1);
}
}   // namespace f4m_142b0df30

// @f4 0x142b0df90
// `dynamic initializer for 'hclSimClothDataParticleDataClass''   hclsimclothdatareflection.cpp:184
namespace f4m_142b0dfa0 {
extern unsigned char hclSimClothData_ParticleDataClass_Members[];
extern unsigned char hclSimClothDataParticleDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclSimClothDataParticleDataClass()
{
    hkClass_ctor(hclSimClothDataParticleDataClass_f, "hclSimClothDataParticleData", 0, 16, 0, 0, 0, 0, hclSimClothData_ParticleDataClass_Members, 4, 0, 0, 0, 2);
}
}   // namespace f4m_142b0dfa0

// @f4 0x142b0e000
// `dynamic initializer for 'hclSimClothDataTransferMotionDataClass''   hclsimclothdatareflection.cpp:367
namespace f4m_142b0e010 {
extern unsigned char hclSimClothData_TransferMotionDataClass_Members[];
extern unsigned char hclSimClothDataTransferMotionDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclSimClothDataTransferMotionDataClass()
{
    hkClass_ctor(hclSimClothDataTransferMotionDataClass_f, "hclSimClothDataTransferMotionData", 0, 48, 0, 0, 0, 0, hclSimClothData_TransferMotionDataClass_Members, 12, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e010

// @f4 0x142b0e060
// `dynamic initializer for 'hclSimClothDataTypeInfo''   hclsimclothdatareflection.cpp:486
namespace f4m_142b0e070 {
struct hkClass;

// Registration record of one serializable Havok type.
struct TypeRegistration
{
    const char* name;
    const char* finishName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    const hkClass* typeClass;             // 0x20
    uint64_t size;                        // 0x28
};

extern TypeRegistration hclSimClothDataTypeInfo_f;

const hkClass* getVtablehclSimClothData_f();
void finishLoadedObjecthclSimClothData_f(void* object);
void cleanupLoadedObjecthclSimClothData_f(void* object);

// Static initializer: fills in the hclSimClothData type registration.
void init_hclSimClothDataTypeInfo()
{
    const hkClass* typeClass = getVtablehclSimClothData_f();
    hclSimClothDataTypeInfo_f.name = "hclSimClothData";
    hclSimClothDataTypeInfo_f.finishName = "!hclSimClothData";
    hclSimClothDataTypeInfo_f.finishLoaded = finishLoadedObjecthclSimClothData_f;
    hclSimClothDataTypeInfo_f.cleanupLoaded = cleanupLoadedObjecthclSimClothData_f;
    hclSimClothDataTypeInfo_f.typeClass = typeClass;
    hclSimClothDataTypeInfo_f.size = 0x180;
}
}   // namespace f4m_142b0e070
