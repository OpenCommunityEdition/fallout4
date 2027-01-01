#include "f4_common.h"
#include "NiPoint3.h"
#include <cfloat>
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "NiObject.h"

// @f4 0x141c38e30
// NiBSplinePoint3Interpolator::CreateObject   nibsplinepoint3interpolator.cpp:159
namespace f4m_141c38e40 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        const unsigned int fence = DAT_1438cce00;
        if (fence != 2)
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
    kBSplinePoint3Interpolator = 0x74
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

class NiBSplineData;
class NiBSplineBasisData;

class NiBSplineInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiBSplineInterpolator(NiBSplineData* data, NiBSplineBasisData* basis);

private:
    char interpState[32];
};

struct NiPoint3
{
    NiPoint3() : x(0.0f), y(0.0f), z(0.0f) {}
    float x, y, z;
};

class NiBSplinePoint3Interpolator : public NiBSplineInterpolator
{
public:
    static NiObject* CreateObject();
    virtual ~NiBSplinePoint3Interpolator();

private:
    NiBSplinePoint3Interpolator()
        : NiBSplineInterpolator(nullptr, nullptr), m_kPoint3CPHandle(0xffff), m_kPoint3Value() {}

    NiPoint3 m_kPoint3Value;
    unsigned int m_kPoint3CPHandle;
};

// src: PC_PDB_2019 0x141c38e40
NiObject* NiBSplinePoint3Interpolator::CreateObject()
{
    AutoMemContext context(kBSplinePoint3Interpolator);
    NiBSplinePoint3Interpolator* object = new NiBSplinePoint3Interpolator;
    return object;
}
}   // namespace f4m_141c38e40

// @f4 0x141c390e0
// NiBSplinePoint3Interpolator::GetDimension   nibsplinepoint3interpolator.cpp:90
namespace f4m_141c390f0 {
// Channel numbers of NiBSplineCompPoint3Interpolator.
enum BSplineCompPoint3InterpolatorChannel { POINT3_CHANNEL };

// NiBSplinePoint3Interpolator_GetDimension: NiBSplineCompPoint3Interpolator, virtual function slot 62; returns 3 for the first channel and 0 for any other.  src: RTTI (class and slot), placeholder name
uint32_t NiBSplinePoint3Interpolator_GetDimension(void* self, uint16_t channel)
{
    if (POINT3_CHANNEL == channel)
        return 3;
    return 0;
}
}   // namespace f4m_141c390f0

// @f4 0x141c39100
// NiBSplinePoint3Interpolator::GetDegree   nibsplinepoint3interpolator.cpp:99
namespace f4m_141c39110 {
// Channel numbers of NiBSplineCompPoint3Interpolator.
enum BSplineCompPoint3InterpolatorChannel { POINT3_CHANNEL };

// NiBSplinePoint3Interpolator_GetDegree: NiBSplineCompPoint3Interpolator, virtual function slot 63; returns 3 for the first channel and 0 for any other.  src: RTTI (class and slot), placeholder name
uint32_t NiBSplinePoint3Interpolator_GetDegree(void* self, uint16_t channel)
{
    if (POINT3_CHANNEL == channel)
        return 3;
    return 0;
}
}   // namespace f4m_141c39110

// @f4 0x142af1710
// `dynamic initializer for 'NiBSplinePoint3Interpolator::ms_RTTI''   nibsplinepoint3interpolator.cpp:20
namespace f4m_142af1720 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplinePoint3Interpolator_ms_RTTI;
extern TypeInfo NiBSplineInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplinePoint3Interpolator type by name.  src: STRING "NiBSplinePoint3Interpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplinePoint3Interpolator_ms_RTTI, "NiBSplinePoint3Interpolator", &NiBSplineInterpolator_ms_RTTI);
}
}   // namespace f4m_142af1720
