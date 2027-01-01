#include "f4_common.h"
#include <stddef.h>
#include <intrin.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "MemoryManager.h"

// @f4 0x141c42c00
// NiPoint3Interpolator::CreateObject   nipoint3interpolator.cpp:246
namespace f4m_141c42c10 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern float NiInterpolator_INVALID_POINT3;
extern float DAT_14384aa64;
extern float DAT_14384aa68;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kPoint3Interpolator = 0x74
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiKeyBasedInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiKeyBasedInterpolator();

private:
    char interpolatorState[8];
};

static_assert(sizeof(NiKeyBasedInterpolator) == 24, "layout");

struct NiPoint3
{
    NiPoint3() {}
    NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    float x, y, z;
};

class NiPosData;

template <class T>
class NiPointer
{
public:
    NiPointer() {}
    NiPointer(T* ptr) : m_ptr(ptr) {}

private:
    T* m_ptr;
};

class NiPoint3Interpolator : public NiKeyBasedInterpolator
{
public:
    static NiObject* CreateObject();

private:
    NiPoint3Interpolator() : NiKeyBasedInterpolator()
    {
        m_kPoint3Value.x = NiInterpolator_INVALID_POINT3;
        m_kPoint3Value.y = DAT_14384aa64;
        m_kPoint3Value.z = DAT_14384aa68;
        m_spPoint3Data = nullptr;
        (&m_uiLastIdx)[0] = 0;
    }

    NiPoint3 m_kPoint3Value;
    NiPointer<NiPosData> m_spPoint3Data;
    unsigned int m_uiLastIdx;
};

static_assert(sizeof(NiPoint3Interpolator) == 56, "layout");

// src: PC_PDB_2019 0x141c42c10
NiObject* NiPoint3Interpolator::CreateObject()
{
    AutoMemContext context(kPoint3Interpolator);
    return new NiPoint3Interpolator;
}
}   // namespace f4m_141c42c10

// @f4 0x141c42ce0
// NiPoint3Interpolator::NiPoint3Interpolator   nipoint3interpolator.cpp:26
namespace f4m_141c42cf0 {
uint64_t NiKeyBasedInterpolator_ctor();
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char DAT_142e232b8[];
extern float NiInterpolator_INVALID_POINT3;
extern float DAT_14384aa64;
extern float DAT_14384aa68;

uint64_t NiPoint3Interpolator_ctor(uint64_t arg1, uint64_t arg2)
{
    NiKeyBasedInterpolator_ctor();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e232b8);
    const float value3 = NiInterpolator_INVALID_POINT3;
    *reinterpret_cast<float*>(arg1 + 0x18) = value3;
    const float value5 = DAT_14384aa64;
    *reinterpret_cast<float*>(arg1 + 0x1c) = value5;
    const float value7 = DAT_14384aa68;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = arg2;
    *reinterpret_cast<float*>(arg1 + 0x20) = value7;
    if (arg2 == 0) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x30) = 0;
        return arg1;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg2)->value);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = 0;
    return arg1;
}
}   // namespace f4m_141c42cf0

// @f4 0x141c42f50
// NiPoint3Interpolator::GetKeyType   nipoint3interpolator.cpp:57
namespace f4m_141c42f60 {
struct LinkedData
{
	unsigned long long m_unk00;
	unsigned long long m_unk08;
	unsigned long long m_unk10;
	unsigned long long m_unk18;
	unsigned int m_value;
};

struct DataOwner
{
	unsigned long long m_unk00;
	unsigned long long m_unk08;
	unsigned long long m_unk10;
	unsigned long long m_unk18;
	unsigned long long m_unk20;
	LinkedData* m_data;

	unsigned int NiPoint3Interpolator_GetKeyType();
};

unsigned int DataOwner::NiPoint3Interpolator_GetKeyType()
{
	if (!m_data)
		return 0;
	return m_data->m_value;
}
}   // namespace f4m_141c42f60

// @f4 0x141c42f80
// NiPoint3Interpolator::GetKeyArray   nipoint3interpolator.cpp:78
namespace f4m_141c42f90 {
struct Inner28b { uint64_t pad[3]; void* v; };
struct Outer28b { uint64_t pad[5]; Inner28b* inner; };
void* NiPoint3Interpolator_GetKeyArray(const Outer28b* o) { Inner28b* p = o->inner; if (!p) return 0; return p->v; }
}   // namespace f4m_141c42f90

// @f4 0x141c42fa0
// NiPoint3Interpolator::GetKeyStride   nipoint3interpolator.cpp:93
namespace f4m_141c42fb0 {
// Flag record owned by the interpolator; the flag of interest sits at 0x24.
struct NiInterpFlagRecord {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    bool value; // 0x24
};

// NiPoint3Interpolator -- src: RTTI, virtual function slot 65.
struct NiPoint3Interpolator {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    NiInterpFlagRecord* flags; // 0x28

    bool GetPoint3Valid() const;
};

bool NiPoint3Interpolator::GetPoint3Valid() const {
    if (flags == nullptr)
        return false;
    return flags->value;
}
}   // namespace f4m_141c42fb0

// @f4 0x142af1b30
// `dynamic initializer for 'NiPoint3Interpolator::ms_RTTI''   nipoint3interpolator.cpp:20
namespace f4m_142af1b40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPoint3Interpolator_ms_RTTI;
extern TypeInfo NiKeyBasedInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPoint3Interpolator type by name.  src: STRING "NiPoint3Interpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPoint3Interpolator_ms_RTTI, "NiPoint3Interpolator", &NiKeyBasedInterpolator_ms_RTTI);
}
}   // namespace f4m_142af1b40
