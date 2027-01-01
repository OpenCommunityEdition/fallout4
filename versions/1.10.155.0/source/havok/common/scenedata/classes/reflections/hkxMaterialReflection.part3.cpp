#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <stdint.h>
#include <cstdint>

// @f4 0x141a97bd0
// finishLoadedObjecthkxMaterialTextureStage   hkxmaterialreflection.cpp:175
namespace f4m_141a97be0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkxMaterialTextureStage_f() {
}
}   // namespace f4m_141a97be0

// @f4 0x141a97be0
// cleanupLoadedObjecthkxMaterialTextureStage   hkxmaterialreflection.cpp:181
namespace f4m_141a97bf0 {
struct hkReferencedObject {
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
};

struct hkRefPtr_141a97bf0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141a97bf0();
};

hkRefPtr_141a97bf0::~hkRefPtr_141a97bf0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141a97bf0

// @f4 0x141a97c50
// finishLoadedObjecthkxMaterialProperty   hkxmaterialreflection.cpp:227
namespace f4m_141a97c60 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkxMaterialProperty_f() {
}
}   // namespace f4m_141a97c60

// @f4 0x141a97c60
// cleanupLoadedObjecthkxMaterialProperty   hkxmaterialreflection.cpp:233
namespace f4m_141a97c70 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkxMaterialProperty_f() {
}
}   // namespace f4m_141a97c70

// @f4 0x141a97c70
// finishLoadedObjecthkxMaterial   hkxmaterialreflection.cpp:320
namespace f4m_141a97c80 {
extern void* DAT_142e04888;

void hkStringPtr_ctor(void* ptr);

void finishLoadedObjecthkxMaterial_f(void* self)
{
    if (self != 0)
    {
        *(void**)self = &DAT_142e04888;
        hkStringPtr_ctor((char*)self + 0x20);
    }
}
}   // namespace f4m_141a97c80

// @f4 0x141a97ca0
// cleanupLoadedObjecthkxMaterial   hkxmaterialreflection.cpp:326
namespace f4m_141a97cb0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkxMaterial_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141a97cb0

// @f4 0x141a97cb0
// getVtablehkxMaterial   hkxmaterialreflection.cpp:330
namespace f4m_141a97cc0 {
extern "C" void hkStringPtr_ctor(void* self, int flag);
extern "C" char DAT_142e04888;

struct hkObj
{
    void* m_vtable;
    char m_pad[0x20];
    char m_rest[0xb0];
};

// src: PC_PDB_2019 0x141a97cc0
void* getVtablehkxMaterial_f()
{
    hkObj obj;
    obj.m_vtable = &DAT_142e04888;
    hkStringPtr_ctor((char*)&obj + 0x20, 0);
    return obj.m_vtable;
}
}   // namespace f4m_141a97cc0

// @f4 0x141a981e0
// hkxMaterial::operator delete   hkxmaterial.h:27
namespace f4m_141a981f0 {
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

void hkxMaterial_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a981f0

// @f4 0x141a98330
// hkxMaterial::`scalar deleting destructor'
namespace f4m_141a98340 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t pad0c;
};
class hkxMaterial : public hkReferencedObject {
public:
    virtual ~hkxMaterial();
    uint8_t m_state[0xd0];
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSizeAndFlags == 0xffff ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
    }
    void* hkxMaterial_scalar_deleting_destructor(unsigned int flags);   // scalar deleting destructor (unnamed)
};

// unnamed vector deleting destructor of hkxMaterial (sizeof == 0xe0)
void* hkxMaterial::hkxMaterial_scalar_deleting_destructor(unsigned int flags) {
    this->hkxMaterial::~hkxMaterial();
    if (flags & 1)
        hkxMaterial::operator delete(this, sizeof(hkxMaterial));
    return this;
}
}   // namespace f4m_141a98340

// @f4 0x142ae9d10
// `dynamic initializer for 'hkxMaterial::Members''   hkxmaterialreflection.cpp:265
namespace f4m_142ae9d20 {
extern uint64_t hkxMaterialUVMappingAlgorithmEnum;
extern uint64_t DAT_143840368;
extern uint64_t hkxMaterialTransparencyEnum;
extern uint64_t DAT_1438403e0;

// src: REASONED; Copies two static values in order.
void init_Members() {
    DAT_143840368 = hkxMaterialUVMappingAlgorithmEnum;
    DAT_1438403e0 = hkxMaterialTransparencyEnum;
}
}   // namespace f4m_142ae9d20

// @f4 0x142ae9d30
// `dynamic initializer for 'hkxMaterialClass''   hkxmaterialreflection.cpp:310
namespace f4m_142ae9d40 {
extern unsigned char hkxMaterialEnums[];
extern unsigned char hkxMaterial_Default[];
extern unsigned char hkxMaterial_Members[];
extern unsigned char hkxAttributeHolderClass[];
extern unsigned char hkxMaterialClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkxMaterialClass()
{
    hkClass_ctor(hkxMaterialClass_f, "hkxMaterial", hkxAttributeHolderClass, 224, 0, 0, hkxMaterialEnums, 4, hkxMaterial_Members, 17, hkxMaterial_Default, 0, 0, 5);
}
}   // namespace f4m_142ae9d40

// @f4 0x142ae9db0
// `dynamic initializer for 'hkxMaterialPropertyClass''   hkxmaterialreflection.cpp:217
namespace f4m_142ae9dc0 {
extern const char hkxMaterial_PropertyClass_Members[];
extern unsigned char hkxMaterialPropertyClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void init_hkxMaterialPropertyClass()
{
    hkClass_ctor(hkxMaterialPropertyClass_f, "hkxMaterialProperty", 0, 8, 0, 0, 0, 0, hkxMaterial_PropertyClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae9dc0

// @f4 0x142ae9e10
// `dynamic initializer for 'hkxMaterialTextureStageClass''   hkxmaterialreflection.cpp:165
namespace f4m_142ae9e20 {
struct hkClass
{
    uint8_t classData[0x50];
};
struct hkClassMember;
struct hkClassEnum;
struct hkCustomAttributes;

extern hkClass hkxMaterialTextureStageClass_f;
extern hkClassMember hkxMaterial_TextureStageClass_Members_f;
extern const uint8_t hkxMaterialTextureStage_Default[];

void hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int objectSize, const hkClass** interfaces,
                   int interfaceCount, const hkClassEnum* enums, int enumCount, const hkClassMember* members,
                   int memberCount, const void* defaults, const hkCustomAttributes* attributes, uint32_t flags,
                   uint32_t version);

// Static initializer: builds the reflection class of hkxMaterialTextureStage.
void init_hkxMaterialTextureStageClass()
{
    hkClass_ctor(&hkxMaterialTextureStageClass_f, "hkxMaterialTextureStage", 0, 0x10, 0, 0, 0, 0, &hkxMaterial_TextureStageClass_Members_f, 3, hkxMaterialTextureStage_Default, 0, 0,
                  1);
}
}   // namespace f4m_142ae9e20

// @f4 0x142ae9e80
// `dynamic initializer for 'hkxMaterialTypeInfo''   hkxmaterialreflection.cpp:352
namespace f4m_142ae9e90 {
extern const void* hkxMaterialTypeInfo_f;
extern const void* DAT_145b0c428;
extern void (*DAT_145b0c430)();
extern void (*DAT_145b0c438)();
extern void* DAT_145b0c440;
extern unsigned __int64 DAT_145b0c448;
extern char DAT_142de0460[];
extern char DAT_142e04938[];
void* getVtablehkxMaterial_f();
void finishLoadedObjecthkxMaterial_f();
void cleanupLoadedObjecthkxMaterial_f();

void init_hkxMaterialTypeInfo()
{
	void* pResult = getVtablehkxMaterial_f();
	hkxMaterialTypeInfo_f = DAT_142de0460;
	DAT_145b0c428 = DAT_142e04938;
	DAT_145b0c430 = finishLoadedObjecthkxMaterial_f;
	DAT_145b0c438 = cleanupLoadedObjecthkxMaterial_f;
	DAT_145b0c440 = pResult;
	DAT_145b0c448 = 0xe0;
}
}   // namespace f4m_142ae9e90

// @f4 0x142ae9ee0
// `dynamic initializer for 'hkxMaterial_TextureStageClass_Members''   hkxmaterialreflection.cpp:127
namespace f4m_142ae9ef0 {
extern uint64_t hkxMaterialTextureTypeEnum;
extern uint64_t DAT_143840488;

void init_hkxMaterial_TextureStageClass_Members()
{
    DAT_143840488 = hkxMaterialTextureTypeEnum;
}
}   // namespace f4m_142ae9ef0
