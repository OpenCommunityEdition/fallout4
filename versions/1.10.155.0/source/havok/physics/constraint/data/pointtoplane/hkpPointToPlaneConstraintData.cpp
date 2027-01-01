#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141930800
// hkpPointToPlaneConstraintData::hkpPointToPlaneConstraintData   hkppointtoplaneconstraintdata.cpp:16
namespace f4m_141930810 {
extern unsigned char DAT_142dd6bf8[];
extern __declspec(align(16)) float DAT_143828620[4], DAT_143828630[4], DAT_143828640[4];
void* hkpPointToPlaneConstraintData_ctor(void* self) {

    *(unsigned int*)((char*)self + 8) = 0xffff0001;
    *(unsigned long long*)((char*)self + 0x10) = 0;
    *(void**)self = (void*)&DAT_142dd6bf8;
    *(unsigned short*)((char*)self + 0x20) = 2;
    *(unsigned short*)((char*)self + 0xb0) = 7;
    _mm_store_ps((float*)((char*)self + 0x30), _mm_load_ps(DAT_143828620));
    _mm_store_ps((float*)((char*)self + 0x40), _mm_load_ps(DAT_143828630));
    _mm_store_ps((float*)((char*)self + 0x50), _mm_load_ps(DAT_143828640));
    _mm_store_ps((float*)((char*)self + 0x60), _mm_setzero_ps());
    _mm_store_ps((float*)((char*)self + 0x70), _mm_load_ps(DAT_143828620));
    _mm_store_ps((float*)((char*)self + 0x80), _mm_load_ps(DAT_143828630));
    _mm_store_ps((float*)((char*)self + 0x90), _mm_load_ps(DAT_143828640));
    _mm_store_ps((float*)((char*)self + 0xa0), _mm_setzero_ps());
    *(unsigned char*)((char*)self + 0xb2) = 0;
    return self;
}
}   // namespace f4m_141930810

// @f4 0x141930c00
// hkpPointToPlaneConstraintData::getType   hkppointtoplaneconstraintdata.cpp:89
namespace f4m_141930c10 {
class hkpPointToPlaneConstraintData {
public:
    virtual int getType() const;
};

// src: PC_PDB_2019 0x141930c10
int hkpPointToPlaneConstraintData::getType() const
{
    return 14;
}
}   // namespace f4m_141930c10

// @f4 0x141930c10
// hkpPointToPlaneConstraintData::isValid   hkppointtoplaneconstraintdata.cpp:83
namespace f4m_141930c20 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x3f];
    unsigned char m70; // +0x70
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char hkRotationf_isOrthonormal(void*, float);

void* hkpPointToPlaneConstraintData_isValid(Object* apArg1, Object2* apArg2)
{
    if ((hkRotationf_isOrthonormal(&apArg1->m30, 1e-05f)) != 0)
    {
        if ((hkRotationf_isOrthonormal(&apArg1->m70, 1e-05f)) != 0)
        {
            apArg2->m0 = 1;
            return apArg2;
        }
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_141930c20

// @f4 0x141930c80
// hkpPointToPlaneConstraintData::getConstraintInfo   hkppointtoplaneconstraintdata.cpp:62
namespace f4m_141930c90 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkpConstraintData_getConstraintInfoUtil(void*, int, void*);

void hkpPointToPlaneConstraintData_getConstraintInfo(Object* apArg1, void* apArg2)
{
    hkpConstraintData_getConstraintInfoUtil(&apArg1->m20, 0xa0, apArg2);
}
}   // namespace f4m_141930c90

// @f4 0x141930ca0
// hkpPointToPlaneConstraintData::getRuntimeInfo   hkppointtoplaneconstraintdata.cpp:67
namespace f4m_141930cb0 {
struct hkBool
{
    char m_bool;
};

struct RuntimeInfo
{
    int m_sizeOfExternalRuntime;
    int m_numSolverResults;
};

class hkpPointToPlaneConstraintData
{
public:
    void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const;
};

// src: PC_PDB_2019 0x141930cb0
void hkpPointToPlaneConstraintData::getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const
{
    if (wantRuntime.m_bool)
    {
        infoOut.m_numSolverResults = 1;
        infoOut.m_sizeOfExternalRuntime = 8;
    }
    else
    {
        infoOut.m_sizeOfExternalRuntime = 0;
        infoOut.m_numSolverResults = 0;
    }
}
}   // namespace f4m_141930cb0

// @f4 0x141930cc0
// hkpPointToPlaneConstraintData::Atoms::Atoms   hkppointtoplaneconstraintdata.h:41
namespace f4m_141930cd0 {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
    uint8_t pad2[0x8e];
    unsigned short m90; // +0x90
};


Object* hkpPointToPlaneConstraintData_Atoms_ctor(Object* apArg1)
{
    apArg1->m0 = 2;
    apArg1->m90 = 7;
    return apArg1;
}
}   // namespace f4m_141930cd0

// @f4 0x141930ce0
// hkpPointToPlaneConstraintData::~hkpPointToPlaneConstraintData
namespace f4m_141930cf0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkpPointToPlaneConstraintData_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141930cf0

// @f4 0x141930cf0
// hkpPointToPlaneConstraintData::operator delete   hkppointtoplaneconstraintdata.h:57
namespace f4m_141930d00 {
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

void hkpPointToPlaneConstraintData_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141930d00

// @f4 0x141930d40
// hkpPointToPlaneConstraintData::`scalar deleting destructor'
namespace f4m_141930d50 {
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

hkObj* target_141930d50(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141930d50
