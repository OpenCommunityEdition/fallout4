#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141c1ef30
// NiColorInterpolator::CreateObject   nicolorinterpolator.cpp:242
namespace f4m_141c1ef40 {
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
    kColorInterpolator = 0x74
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

struct NiColorA
{
    float r, g, b, a;
};

extern const NiColorA NiInterpolator_INVALID_COLORA;

class NiColorData;

template <class T>
class NiPointer
{
public:
    NiPointer() {}
    NiPointer(T* ptr) : m_ptr(ptr) {}

private:
    T* m_ptr;
};

class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    static NiObject* CreateObject();

private:
    __forceinline __declspec(nothrow) NiColorInterpolator()
        : m_kColorValue(NiInterpolator_INVALID_COLORA), m_spColorData(nullptr), m_uiLastIdx(0)
    {
    }

    NiColorA m_kColorValue;
    NiPointer<NiColorData> m_spColorData;
    unsigned int m_uiLastIdx;
};

static_assert(sizeof(NiColorInterpolator) == 56, "layout");

// src: PC_PDB_2019 0x141c1ef40
NiObject* NiColorInterpolator::CreateObject()
{
    AutoMemContext context(kColorInterpolator);
    return new NiColorInterpolator;
}
}   // namespace f4m_141c1ef40

// @f4 0x141c1f2e0
// NiColorInterpolator::GetKeyType   nicolorinterpolator.cpp:56
namespace f4m_141c1f2f0 {
// Returns the key type of the color interpolator's data (any channel), or 0 when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiColorData); its key group as the NIF format describes it (NifTools nif.xml: Num Keys, Interpolation,
// Keys), with the size in bytes of one key after them.
class NiColorData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiColorInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiColorInterpolator : public NiObject
{
public:
    uint32_t NiColorInterpolator_GetKeyType(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiColorData* data;
};

uint32_t NiColorInterpolator::NiColorInterpolator_GetKeyType(uint16_t channel) const
{
    if (data == NULL)
        return 0;
    return data->interpolation;
}
}   // namespace f4m_141c1f2f0

// @f4 0x141c1f310
// NiColorInterpolator::GetKeyArray   nicolorinterpolator.cpp:77
namespace f4m_141c1f320 {
// Returns the key array of the interpolator's data (any channel), or null when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiColorData); its key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys,
// Interpolation, Keys).
class NiColorData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    void* keys;
    uint32_t interpolation;
};

// src: RTTI (NiColorInterpolator); the data field as the NIF format names it (src: nif.xml (NifTools)).
class NiColorInterpolator : public NiObject
{
public:
    void* NiColorInterpolator_GetKeyArray(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiColorData* data;
};

void* NiColorInterpolator::NiColorInterpolator_GetKeyArray(uint16_t channel) const
{
    if (data == NULL)
        return NULL;
    return data->keys;
}
}   // namespace f4m_141c1f320

// @f4 0x141c1f330
// NiColorInterpolator::GetKeyStride   nicolorinterpolator.cpp:92
namespace f4m_141c1f340 {
// Returns the size of one key of the color interpolator's data (any channel), or 0 when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiColorData); its key group as the NIF format describes it (NifTools nif.xml: Num Keys, Interpolation,
// Keys), with the size in bytes of one key after them.
class NiColorData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiColorInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiColorInterpolator : public NiObject
{
public:
    uint8_t NiColorInterpolator_GetKeyStride(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiColorData* data;
};

uint8_t NiColorInterpolator::NiColorInterpolator_GetKeyStride(uint16_t channel) const
{
    if (data == NULL)
        return 0;
    return data->keySize;
}
}   // namespace f4m_141c1f340

// @f4 0x142af0a70
// `dynamic initializer for 'NiColorInterpolator::ms_RTTI''   nicolorinterpolator.cpp:20
namespace f4m_142af0a80 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiColorInterpolator_ms_RTTI;
extern TypeInfo NiKeyBasedInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiColorInterpolator type by name.  src: STRING "NiColorInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiColorInterpolator_ms_RTTI, "NiColorInterpolator", &NiKeyBasedInterpolator_ms_RTTI);
}
}   // namespace f4m_142af0a80
