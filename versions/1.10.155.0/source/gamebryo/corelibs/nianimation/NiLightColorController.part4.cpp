#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x141c3c280
// NiLightColorController::RegisterStreamables   nilightcolorcontroller.cpp:160
namespace f4m_141c3c290 {
unsigned char NiPoint3InterpController_RegisterStreamables();

bool NiLightColorController_RegisterStreamables()
{
    unsigned char result = NiPoint3InterpController_RegisterStreamables();
    return result != 0;
}
}   // namespace f4m_141c3c290

// @f4 0x141c3c330
// NiLightColorController::CreateObject   nilightcolorcontroller.cpp:145
namespace f4m_141c3c340 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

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
    kLightColorController = 0x74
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

class NiPoint3InterpController : public NiObject
{
protected:
    __declspec(nothrow) NiPoint3InterpController();

private:
    char controllerState[64];
};

template <class T, class Owner>
class NiTFlags
{
public:
    NiTFlags() : flags(0) {}

private:
    T flags;
};

class NiLightColorController : public NiPoint3InterpController
{
public:
    static NiObject* CreateObject();
    virtual ~NiLightColorController();

private:
    NiLightColorController() : m_uFlags() {}

    NiTFlags<unsigned short, NiLightColorController> m_uFlags;
};

// src: PC_PDB_2019 0x141c3c340
NiObject* NiLightColorController::CreateObject()
{
    AutoMemContext context(kLightColorController);
    return new NiLightColorController;
}
}   // namespace f4m_141c3c340

// @f4 0x141c3c670
// NiLightColorController::GetTargetPoint3Value   nilightcolorcontroller.cpp:99
namespace f4m_141c3c680 {
class NiLightColorData
{
public:
    char pad00[0x120];
    float target0[3];
    float target1[3];
};

class NiLightColorController
{
public:
    virtual void GetTargetPoint3Value(NiPoint3& kValue);

private:
    char pad00[0x30];
    NiLightColorData* data;
    char pad40[0x10];
    unsigned short flags;
};

// src: PC_PDB_2019 0x141c3c680
void NiLightColorController::GetTargetPoint3Value(NiPoint3& kValue)
{
    NiLightColorData* lightData = data;
    if (lightData != 0)
    {
        if ((flags & 1) != 0)
        {
            NiPoint3 value;
            value.x = lightData->target0[0];
            value.y = lightData->target0[1];
            value.z = lightData->target0[2];
            kValue = value;
        }
        else
        {
            NiPoint3 value;
            value.x = lightData->target1[0];
            value.y = lightData->target1[1];
            value.z = lightData->target1[2];
            kValue = value;
        }
    }
}
}   // namespace f4m_141c3c680

// @f4 0x142af1870
// `dynamic initializer for 'NiLightColorController::ms_RTTI''   nilightcolorcontroller.cpp:22
namespace f4m_142af1880 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiLightColorController_ms_RTTI;
extern TypeInfo NiPoint3InterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiLightColorController type by name.  src: STRING "NiLightColorController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiLightColorController_ms_RTTI, "NiLightColorController", &NiPoint3InterpController_ms_RTTI);
}
}   // namespace f4m_142af1880
