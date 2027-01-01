#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <string.h>
#include <atomic>

// @f4 0x141c1fbf0
// NiTransformInterpolator::CreateClone   nitransforminterpolator.cpp:521
namespace f4m_141c1fc00 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern float NiQuatTransform_INVALID_TRANSLATE;
extern float DAT_14384a53c;
extern float DAT_14384a540;
extern unsigned int NiQuatTransform_INVALID_ROTATE;
extern unsigned int DAT_145c0a84c;
extern unsigned int DAT_145c0a850;
extern unsigned int DAT_145c0a854;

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

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kAnimationController = 0x74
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

    static void operator delete(void* memory);
};

class NiCloningProcess;

class NiKeyBasedInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiKeyBasedInterpolator();

private:
    unsigned char m_interpolatorState[8];
};

class NiTransformData : public NiObject
{
};

class NiTransformInterpolator;
extern "C" void NiTransformInterpolator_CopyMembers(NiTransformInterpolator* source, NiTransformInterpolator* clone,
    NiCloningProcess& kCloning);

class NiTransformInterpolator : public NiKeyBasedInterpolator
{
public:
    __forceinline __declspec(nothrow) NiTransformInterpolator() : NiKeyBasedInterpolator()
    {
        m_afRotation[0] = NiQuatTransform_INVALID_TRANSLATE;
        m_afRotation[1] = DAT_14384a53c;
        m_afRotation[2] = DAT_14384a540;
        m_uiRotationW = NiQuatTransform_INVALID_ROTATE;
        m_auiTranslate[0] = DAT_145c0a84c;
        m_auiTranslate[1] = DAT_145c0a850;
        m_auiTranslate[2] = DAT_145c0a854;
        m_spData = nullptr;
        m_uiIndices = 0;
        m_usLastScaleIdx = 0;
        m_bPose = 0;
        *reinterpret_cast<unsigned int*>(&m_afRotation[0]) = 0xff7fffff;
        *reinterpret_cast<unsigned int*>(&m_auiTranslate[0]) = 0xff7fffff;
        *reinterpret_cast<unsigned int*>(&m_fScale) = 0xff7fffff;
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    float m_afRotation[3];
    unsigned int m_uiRotationW;
    unsigned int m_auiTranslate[3];
    float m_fScale;
    NiTransformData* m_spData;
    unsigned int m_uiIndices;
    unsigned short m_usLastScaleIdx;
    unsigned char m_bPose;
};

static_assert(sizeof(NiTransformInterpolator) == 72, "layout");

// src: PC_PDB_2019 0x141c1fc00
NiObject* NiTransformInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kAnimationController);
    NiTransformInterpolator* clone = new NiTransformInterpolator;
    NiTransformInterpolator_CopyMembers(this, clone, kCloning);
    return clone;
}
}   // namespace f4m_141c1fc00

// @f4 0x141c204d0
// NiTransformInterpolator::GetKeyType   nitransforminterpolator.cpp:91
namespace f4m_141c204e0 {
// The key type of a transform interpolator's data on a channel: 0 translation, 1 rotation, 2 scale; 0
// without data or on any other channel.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the key groups as the NIF format describes them (NifTools
// nif.xml: number of keys, key type, keys), with the size in bytes of one key.
// src: RTTI (NiTransformData)
class NiTransformData : public NiObject
{
public:
    uint16_t numRotationKeys;
    uint16_t numTranslationKeys;
    uint16_t numScaleKeys;
    unsigned char unknown016[0x2];
    uint32_t rotationType;
    uint32_t translationType;
    uint32_t scaleType;
    uint8_t rotationKeySize;
    uint8_t translationKeySize;
    uint8_t scaleKeySize;
    unsigned char unknown027[0x1];
    void* rotationKeys;
    void* translationKeys;
    void* scaleKeys;
};

// src: RTTI (NiTransformInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiTransformInterpolator : public NiObject
{
public:
    uint32_t NiTransformInterpolator_GetKeyType(uint16_t channel) const;

    unsigned char unknown010[0x28];
    NiTransformData* data;
};

uint32_t NiTransformInterpolator::NiTransformInterpolator_GetKeyType(uint16_t channel) const
{
    if (channel == 0)
    {
        if (data)
            return data->translationType;
    }
    else if (channel == 1)
    {
        if (data)
            return data->rotationType;
    }
    else if (channel == 2 && data)
    {
        return data->scaleType;
    }
    return 0;
}
}   // namespace f4m_141c204e0

// @f4 0x141c20550
// NiTransformInterpolator::GetKeyArray   nitransforminterpolator.cpp:149
namespace f4m_141c20560 {
// The key array of a transform interpolator's data on a channel: 0 translation, 1 rotation, 2 scale; null
// without data or on any other channel.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the key groups as the NIF format describes them (NifTools
// nif.xml: number of keys, key type, keys), with the size in bytes of one key.
// src: RTTI (NiTransformData)
class NiTransformData : public NiObject
{
public:
    uint16_t numRotationKeys;
    uint16_t numTranslationKeys;
    uint16_t numScaleKeys;
    unsigned char unknown016[0x2];
    uint32_t rotationType;
    uint32_t translationType;
    uint32_t scaleType;
    uint8_t rotationKeySize;
    uint8_t translationKeySize;
    uint8_t scaleKeySize;
    unsigned char unknown027[0x1];
    void* rotationKeys;
    void* translationKeys;
    void* scaleKeys;
};

// src: RTTI (NiTransformInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiTransformInterpolator : public NiObject
{
public:
    void* NiTransformInterpolator_GetKeyArray(uint16_t channel) const;

    unsigned char unknown010[0x28];
    NiTransformData* data;
};

void* NiTransformInterpolator::NiTransformInterpolator_GetKeyArray(uint16_t channel) const
{
    if (channel == 0)
    {
        if (data)
            return data->translationKeys;
    }
    else if (channel == 1)
    {
        if (data)
            return data->rotationKeys;
    }
    else if (channel == 2 && data)
    {
        return data->scaleKeys;
    }
    return NULL;
}
}   // namespace f4m_141c20560

// @f4 0x141c205a0
// NiTransformInterpolator::GetKeyStride   nitransforminterpolator.cpp:195
namespace f4m_141c205b0 {
// The size of one key of a transform interpolator's data on a channel: 0 translation, 1 rotation, 2 scale; 0
// without data or on any other channel.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the key groups as the NIF format describes them (NifTools
// nif.xml: number of keys, key type, keys), with the size in bytes of one key.
// src: RTTI (NiTransformData)
class NiTransformData : public NiObject
{
public:
    uint16_t numRotationKeys;
    uint16_t numTranslationKeys;
    uint16_t numScaleKeys;
    unsigned char unknown016[0x2];
    uint32_t rotationType;
    uint32_t translationType;
    uint32_t scaleType;
    uint8_t rotationKeySize;
    uint8_t translationKeySize;
    uint8_t scaleKeySize;
    unsigned char unknown027[0x1];
    void* rotationKeys;
    void* translationKeys;
    void* scaleKeys;
};

// src: RTTI (NiTransformInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiTransformInterpolator : public NiObject
{
public:
    uint8_t NiTransformInterpolator_GetKeyStride(uint16_t channel) const;

    unsigned char unknown010[0x28];
    NiTransformData* data;
};

uint8_t NiTransformInterpolator::NiTransformInterpolator_GetKeyStride(uint16_t channel) const
{
    if (channel == 0)
    {
        if (data)
            return data->translationKeySize;
    }
    else if (channel == 1)
    {
        if (data)
            return data->rotationKeySize;
    }
    else if (channel == 2 && data)
    {
        return data->scaleKeySize;
    }
    return 0;
}
}   // namespace f4m_141c205b0

// @f4 0x142af0ab0
// `dynamic initializer for 'NiTransformInterpolator::ms_RTTI''   nitransforminterpolator.cpp:21
namespace f4m_142af0ac0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTransformInterpolator_ms_RTTI;
extern TypeInfo NiKeyBasedInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTransformInterpolator type by name.  src: STRING "NiTransformInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiTransformInterpolator_ms_RTTI, "NiTransformInterpolator", &NiKeyBasedInterpolator_ms_RTTI);
}
}   // namespace f4m_142af0ac0
