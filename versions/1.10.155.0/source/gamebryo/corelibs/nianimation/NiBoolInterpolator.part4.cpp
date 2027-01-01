#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include <atomic>
#include <stddef.h>
#include <new>

// @f4 0x141c34080
// NiBoolInterpolator::CreateObject   niboolinterpolator.cpp:246
namespace f4m_141c34090 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern unsigned char NiInterpolator_INVALID_BOOL;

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
    kBoolInterpolator = 0x74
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

class NiBoolData;

template <class T>
class NiPointer
{
public:
    NiPointer(T* ptr) : m_ptr(ptr) {}

private:
    T* m_ptr;
};

class NiBoolInterpolator : public NiKeyBasedInterpolator
{
public:
    static NiObject* CreateObject();
    virtual ~NiBoolInterpolator();

private:
    NiBoolInterpolator()
        : m_bBoolValue(NiInterpolator_INVALID_BOOL), m_spBoolData(nullptr), m_uiLastIdx(0) {}

    unsigned char m_bBoolValue;
    NiPointer<NiBoolData> m_spBoolData;
    unsigned int m_uiLastIdx;
};

// src: PC_PDB_2019 0x141c34090
NiObject* NiBoolInterpolator::CreateObject()
{
    AutoMemContext context(kBoolInterpolator);
    return new NiBoolInterpolator;
}
}   // namespace f4m_141c34090

// @f4 0x141c34360
// NiBoolInterpolator::GetKeyType   niboolinterpolator.cpp:54
namespace f4m_141c34370 {
struct Data_141c34370 {
    char unk00[0x20];
    unsigned int value;  // 20
};

struct Object_141c34370 {
    char unk00[0x20];
    Data_141c34370* data;  // 20
};

// src: reasoned; the data +0x20 value, or 0 without data. Name unknown.
unsigned int NiBoolInterpolator_GetKeyType(const Object_141c34370* object)
{
    Data_141c34370* data = object->data;
    if (!data) {
        return 0;
    }
    return data->value;
}
}   // namespace f4m_141c34370

// @f4 0x141c34390
// NiBoolInterpolator::GetKeyArray   niboolinterpolator.cpp:75
namespace f4m_141c343a0 {
struct Data_141c343a0 {
    char unk00[0x18];
    void* value;  // 18
};

struct Object_141c343a0 {
    char unk00[0x20];
    Data_141c343a0* data;  // 20
};

// src: reasoned; the data +0x18 pointer, or null without data. Name unknown.
void* NiBoolInterpolator_GetKeyArray(const Object_141c343a0* object)
{
    Data_141c343a0* data = object->data;
    if (!data) {
        return 0;
    }
    return data->value;
}
}   // namespace f4m_141c343a0

// @f4 0x141c343b0
// NiBoolInterpolator::GetKeyStride   niboolinterpolator.cpp:90
namespace f4m_141c343c0 {
struct Data_141c343c0 {
    char unk00[0x24];
    unsigned char value;  // 24
};

struct Object_141c343c0 {
    char unk00[0x20];
    Data_141c343c0* data;  // 20
};

// src: reasoned; the data +0x24 byte, or 0 without data. Name unknown.
unsigned long long NiBoolInterpolator_GetKeyStride(const Object_141c343c0* object)
{
    Data_141c343c0* data = object->data;
    if (!data) {
        return 0;
    }
    return data->value;
}
}   // namespace f4m_141c343c0

// @f4 0x142af1580
// `dynamic initializer for 'NiBoolInterpolator::ms_RTTI''   niboolinterpolator.cpp:20
namespace f4m_142af1590 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBoolInterpolator_ms_RTTI;
extern TypeInfo NiKeyBasedInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBoolInterpolator type by name.  src: STRING "NiBoolInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBoolInterpolator_ms_RTTI, "NiBoolInterpolator", &NiKeyBasedInterpolator_ms_RTTI);
}
}   // namespace f4m_142af1590
