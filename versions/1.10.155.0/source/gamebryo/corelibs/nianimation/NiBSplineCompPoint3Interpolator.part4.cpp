#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include <stdint.h>

// @f4 0x141c37780
// NiBSplineCompPoint3Interpolator::CopyMembers   nibsplinecomppoint3interpolator.cpp:132
namespace f4m_141c37790 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x40];
	unsigned int u40;
	unsigned int u44;
};

struct Arg1
{
	char pad00[0x40];
	unsigned int u40;
	unsigned int u44;
};

void NiBSplinePoint3Interpolator_CopyMembers();

void NiBSplineCompPoint3Interpolator_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiBSplinePoint3Interpolator_CopyMembers();
	apArg1->u40 = apThis->u40;
	unsigned int v0 = apThis->u44;
	apArg1->u44 = v0;
}
}   // namespace f4m_141c37790

// @f4 0x141c378f0
// NiBSplineCompPoint3Interpolator::CreateObject   nibsplinecomppoint3interpolator.cpp:145
namespace f4m_141c37900 {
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
    kBSplineCompPoint3Interpolator = 0x74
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
    __declspec(nothrow) NiBSplinePoint3Interpolator(NiBSplineData* data, unsigned int handle, NiBSplineBasisData* basis);
    virtual ~NiBSplinePoint3Interpolator();

private:
    NiPoint3 m_kPoint3Value;
    unsigned int m_kPoint3CPHandle;
};

class NiBSplineCompPoint3Interpolator : public NiBSplinePoint3Interpolator
{
public:
    static NiObject* CreateObject();
    virtual ~NiBSplineCompPoint3Interpolator();

private:
    NiBSplineCompPoint3Interpolator()
        : NiBSplinePoint3Interpolator(nullptr, 0xffff, nullptr)
    {
        for (int i = 0; i < 2; ++i)
            m_afCompScalars[i] = FLT_MAX;
    }

    float m_afCompScalars[2];
};

// src: PC_PDB_2019 0x141c37900
NiObject* NiBSplineCompPoint3Interpolator::CreateObject()
{
    AutoMemContext context(kBSplineCompPoint3Interpolator);
    NiBSplineCompPoint3Interpolator* object = new NiBSplineCompPoint3Interpolator;
    return object;
}
}   // namespace f4m_141c37900

// @f4 0x141c379b0
// NiBSplineCompPoint3Interpolator::NiBSplineCompPoint3Interpolator   nibsplinecomppoint3interpolator.cpp:28
namespace f4m_141c379c0 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
};
void NiBSplinePoint3Interpolator_ctor(Object* apThis);
extern void* DAT_142e210c8[];

Object* NiBSplineCompPoint3Interpolator_ctor(Object* apThis)
{
	NiBSplinePoint3Interpolator_ctor(apThis);
	apThis->pVtable = DAT_142e210c8;
	apThis->u40 = 0x7f7fffff7f7fffff;
	return apThis;
}
}   // namespace f4m_141c379c0

// @f4 0x141c379f0
// NiBSplineCompPoint3Interpolator::NiBSplineCompPoint3Interpolator   nibsplinecomppoint3interpolator.cpp:37
namespace f4m_141c37a00 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
};
void NiBSplinePoint3Interpolator_ctor_2(Object* apThis);
extern void* DAT_142e210c8[];

Object* NiBSplineCompPoint3Interpolator_ctor_2(Object* apThis)
{
	NiBSplinePoint3Interpolator_ctor_2(apThis);
	apThis->pVtable = DAT_142e210c8;
	apThis->u40 = 0x7f7fffff7f7fffff;
	return apThis;
}
}   // namespace f4m_141c37a00

// @f4 0x141c37be0
// NiBSplineCompPoint3Interpolator::`scalar deleting destructor'
namespace f4m_141c37bf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBSplineInterpolator_dtor(void*, int);

void* NiBSplineCompPoint3Interpolator_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiBSplineInterpolator_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c37bf0

// @f4 0x142af1660
// `dynamic initializer for 'NiBSplineCompPoint3Interpolator::ms_RTTI''   nibsplinecomppoint3interpolator.cpp:21
namespace f4m_142af1670 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineCompPoint3Interpolator_ms_RTTI;
extern TypeInfo NiBSplinePoint3Interpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineCompPoint3Interpolator type by name.  src: STRING "NiBSplineCompPoint3Interpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineCompPoint3Interpolator_ms_RTTI, "NiBSplineCompPoint3Interpolator", &NiBSplinePoint3Interpolator_ms_RTTI);
}
}   // namespace f4m_142af1670
