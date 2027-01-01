#include "f4_common.h"
#include <intrin.h>

// @f4 0x142889ee0
// BSWaterShaderMaterial::~BSWaterShaderMaterial   bswatershadermaterial.cpp:72
namespace f4m_142889ef0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiTexture
{
public:
    virtual ~NiTexture();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
    void Reset()
    {
        T* old = m_pObject;
        if (old)
        {
            m_pObject = 0;
            if (AtomicDecrement(&old->m_uiRefCount) == 0) old->DeleteThis();
        }
    }
    ~NiPointer()
    {
        T* old = m_pObject;
        if (old && AtomicDecrement(&old->m_uiRefCount) == 0) old->DeleteThis();
    }
};

class BSShaderMaterial
{
public:
    virtual ~BSShaderMaterial();
    char pad08[0x30];
};

// src: PC_PDB_2019 0x142889ef0
class BSWaterShaderMaterial : public BSShaderMaterial
{
public:
    virtual ~BSWaterShaderMaterial();
    NiPointer<NiTexture> spStaticReflectionMap;
    NiPointer<NiTexture> spNormalMap01;
    NiPointer<NiTexture> spNormalMap02;
    NiPointer<NiTexture> spNormalMap03;
};

BSWaterShaderMaterial::~BSWaterShaderMaterial()
{
    spStaticReflectionMap.Reset();
    spNormalMap01.Reset();
    spNormalMap02.Reset();
    spNormalMap03.Reset();
}
}   // namespace f4m_142889ef0
