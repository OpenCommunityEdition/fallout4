#include "f4_common.h"
#include <d3d11.h>

// @f4 0x14214a6a0
// Scaleform::ConstructorMov<Scaleform::Render::HAL::BlendStackEntry>::DestructArray   sf_allocator.h:365
namespace f4m_14214a6b0 {
// src: PC_PDB_2019 0x14214a6b0
// Scaleform ConstructorMov<Render::HAL::BlendStackEntry>::DestructArray: destroys count blend-stack entries, last
// first (each drops its two render targets and its primitive).

namespace Scaleform
{
namespace Render
{
class Primitive
{
public:
    void Scaleform_RefCountImpl_Release();   // drops a reference (not bound to its name)
};

class RenderTarget
{
public:
    virtual void v00();
    virtual void v08();
    virtual void Release();
};

template <class C>
class PtrPrim
{
public:
    ~PtrPrim()
    {
        if (pObject)
            pObject->Scaleform_RefCountImpl_Release();
    }

    C* pObject;
};

template <class C>
class PtrTarget
{
public:
    ~PtrTarget()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

class HAL
{
public:
    struct BlendStackEntry
    {
        PtrPrim<Primitive> pPrimitive;
        PtrTarget<RenderTarget> pRT;
        PtrTarget<RenderTarget> pLayerRT;
        void* pUnused;
    };
};
}

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
};

template <>
void ConstructorMov<Render::HAL::BlendStackEntry>::DestructArray(Render::HAL::BlendStackEntry* p, unsigned __int64 count)
{
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p)
        p->~BlendStackEntry();
}
}
}   // namespace f4m_14214a6b0
