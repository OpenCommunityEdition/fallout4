#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <windows.h>
#include <cstdint>

// @f4 0x141e06e60
// finishLoadedObjecthknpPhysicsSceneData   hknpphysicsscenedatareflection.cpp:73
namespace f4m_141e06e70 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpPhysicsSceneData_ctor(void* apThis);

void finishLoadedObjecthknpPhysicsSceneData_f(void* apThis)
{
	if (apThis)
		hknpPhysicsSceneData_ctor(apThis);
}
}   // namespace f4m_141e06e70

// @f4 0x141e06e80
// cleanupLoadedObjecthknpPhysicsSceneData   hknpphysicsscenedatareflection.cpp:79
namespace f4m_141e06e90 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpPhysicsSceneData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e06e90

// @f4 0x141e06e90
// getVtablehknpPhysicsSceneData   hknpphysicsscenedatareflection.cpp:83
namespace f4m_141e06ea0 {
// addr: 0x141de5db0
// src: reasoned from disassembly of hkGeometry construction

struct hkFinishLoadedObjectFlag_141de5db0
{
    int m_finishing;
};

struct Geometry_141de5db0
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
};

extern "C" {
void hknpPhysicsSceneData_ctor(Geometry_141de5db0* self, hkFinishLoadedObjectFlag_141de5db0 flag);
}

void* getVtablehknpPhysicsSceneData_f()
{
    hkFinishLoadedObjectFlag_141de5db0 flag = {0};
    Geometry_141de5db0 obj;
    hknpPhysicsSceneData_ctor(&obj, flag);
    return obj.vtable;
}
}   // namespace f4m_141e06ea0

// @f4 0x141e06eb0
// finishLoadedObjecthknpRefWorldCinfo   hknpphysicsscenedatareflection.cpp:140
namespace f4m_141e06ec0 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hknpWorldCinfo_ctor(uint64_t);

extern unsigned char DAT_142e91ec0[];

void finishLoadedObjecthknpRefWorldCinfo_f(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e91ec0);
        hknpWorldCinfo_ctor((arg1 + 16));
    }
}
}   // namespace f4m_141e06ec0

// @f4 0x141e06ee0
// cleanupLoadedObjecthknpRefWorldCinfo   hknpphysicsscenedatareflection.cpp:146
namespace f4m_141e06ef0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpRefWorldCinfo_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e06ef0

// @f4 0x141e06ef0
// getVtablehknpRefWorldCinfo   hknpphysicsscenedatareflection.cpp:150
namespace f4m_141e06f00 {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct Target
{
    void* m_vtable;
    __int64 m_pad0;
    unsigned __int64 m_base[31];
};

extern "C" char DAT_142e91ec0;
extern "C" void hknpWorldCinfo_ctor(void*, hkFinishLoadedObjectFlag);

// src: PC_PDB_2019 0x141e06f00
void* getVtablehknpRefWorldCinfo()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    Target u;
    u.m_vtable = &DAT_142e91ec0;
    hknpWorldCinfo_ctor(u.m_base, flag);
    return u.m_vtable;
}
}   // namespace f4m_141e06f00

// @f4 0x141e06f50
// hknpRefWorldCinfo::~hknpRefWorldCinfo
namespace f4m_141e06f60 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142c4a7c0[];
void hknpWorldCinfo_dtor(void*);

void* hknpRefWorldCinfo_dtor(Object* apArg1)
{
    hknpWorldCinfo_dtor(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e06f60

// @f4 0x141e06fa0
// hknpRefWorldCinfo::operator delete   hknpphysicsscenedata.h:22
namespace f4m_141e06fb0 {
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

void hknpRefWorldCinfo_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e06fb0

// @f4 0x141e06ff0
// hknpRefWorldCinfo::`scalar deleting destructor'
namespace f4m_141e07000 {
void hknpWorldCinfo_dtor(void* self);

extern char DAT_142c4a7c0;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Object_141e07000
{
    void* vtable;
    char unk08[0x2];
    uint16_t unk0a;
};

struct TlsHolder_141e07000
{
    char pad00[0x58];
    void* unk58;
};

struct TlsVtable_141e07000
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

Object_141e07000* hknpRefWorldCinfo_scalar_deleting_destructor(Object_141e07000* self, int flags)
{
    hknpWorldCinfo_dtor((char*)self + 0x10);
    self->vtable = &DAT_142c4a7c0;

    if (flags & 1)
    {
        uint32_t size = 0x110;
        uint16_t stored = self->unk0a;
        if (stored != 0xffff)
            size = stored;

        TlsHolder_141e07000* holder = (TlsHolder_141e07000*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        TlsVtable_141e07000* vtbl = (TlsVtable_141e07000*)holder->unk58;
        vtbl->unk10(self, size);
    }

    return self;
}
}   // namespace f4m_141e07000

// @f4 0x142b117e0
// `dynamic initializer for 'hknpPhysicsSceneDataClass''   hknpphysicsscenedatareflection.cpp:63
namespace f4m_142b117f0 {
extern unsigned char hknpPhysicsSceneData_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpPhysicsSceneDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpPhysicsSceneDataClass()
{
    hkClass_ctor(hknpPhysicsSceneDataClass_f, "hknpPhysicsSceneData", hkReferencedObjectClass_f, 40, 0, 0, 0, 0, hknpPhysicsSceneData_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b117f0

// @f4 0x142b11850
// `dynamic initializer for 'hknpPhysicsSceneDataTypeInfo''   hknpphysicsscenedatareflection.cpp:105
namespace f4m_142b11860 {
extern uint64_t DAT_1465752f8;
extern const char* hknpPhysicsSceneDataTypeInfo_f;
extern void* DAT_1465752f0;
extern const char* DAT_1465752d8;
extern void (*DAT_1465752e0)();
extern void (*DAT_1465752e8)();

void* getVtablehknpPhysicsSceneData_f();
void finishLoadedObjecthknpPhysicsSceneData_2();
void cleanupLoadedObjecthknpPhysicsSceneData_2();

// Fills a global class descriptor record.
void init_hknpPhysicsSceneDataTypeInfo()
{
    void* parent = getVtablehknpPhysicsSceneData_f();
    DAT_1465752f8 = 0x28;
    hknpPhysicsSceneDataTypeInfo_f = "hknpPhysicsSceneData";
    DAT_1465752d8 = "!hknpPhysicsSceneData";
    DAT_1465752e0 = finishLoadedObjecthknpPhysicsSceneData_2;
    DAT_1465752e8 = cleanupLoadedObjecthknpPhysicsSceneData_2;
    DAT_1465752f0 = parent;
}
}   // namespace f4m_142b11860

// @f4 0x142b118b0
// `dynamic initializer for 'hknpRefWorldCinfoClass''   hknpphysicsscenedatareflection.cpp:130
namespace f4m_142b118c0 {
extern unsigned char hknpRefWorldCinfoClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpRefWorldCinfoClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpRefWorldCinfoClass()
{
    hkClass_ctor(hknpRefWorldCinfoClass_f, "hknpRefWorldCinfo", hkReferencedObjectClass_f, 272, 0, 0, 0, 0, hknpRefWorldCinfoClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b118c0

// @f4 0x142b11920
// `dynamic initializer for 'hknpRefWorldCinfoTypeInfo''   hknpphysicsscenedatareflection.cpp:172
namespace f4m_142b11930 {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo hknpRefWorldCinfoTypeInfo_f;

void finishLoadedObjecthknpRefWorldCinfo_f(void* object, int finishing);
void cleanupLoadedObjecthknpRefWorldCinfo_f(void* object);
const void* getVtablehknpRefWorldCinfo_f();

void init_hknpRefWorldCinfoTypeInfo()
{
    const void* vtable = getVtablehknpRefWorldCinfo_f();
    hknpRefWorldCinfoTypeInfo_f.name = "hknpRefWorldCinfo";
    hknpRefWorldCinfoTypeInfo_f.scopedName = "!hknpRefWorldCinfo";
    hknpRefWorldCinfoTypeInfo_f.finishLoadedObject = finishLoadedObjecthknpRefWorldCinfo_f;
    hknpRefWorldCinfoTypeInfo_f.cleanupLoadedObject = cleanupLoadedObjecthknpRefWorldCinfo_f;
    hknpRefWorldCinfoTypeInfo_f.vtable = vtable;
    hknpRefWorldCinfoTypeInfo_f.objectSize = 0x110;
}
}   // namespace f4m_142b11930
