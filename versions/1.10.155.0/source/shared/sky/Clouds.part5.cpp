#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1406465f0
// Clouds::ClearTransTextures   clouds.cpp:236
namespace f4m_140646600 {
// addr: 0x140646600
// src: PC_PDB_2019 0x140646600
// src: reasoned layout
// Clouds::ClearTransTextures
//
// Give back the transparency texture of every active cloud layer: drop the
// texture database handle, release the layer's texture pointer and reset the
// transparency slot of the shader property of the layer's geometry.

struct EntryBase_140646600
{
    char unknown000[1];
};

// One recycle queue of the texture entry database.
struct EntryQueue_140646600
{
    void* pFirst;    // 0x00
    void* pLast;     // 0x08
    void* pEnd;      // 0x10
};

// The texture entry database: its ring of recycle queues and the index of the
// current queue.
struct EntryDB_140646600
{
    uint8_t aucUnk00[0x22700];
    EntryQueue_140646600 aQueues[64];   // 0x22700
    uint32_t uiQueueIndex;              // 0x22d00
};

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase_140646600* apEntry);
void BSResource_EntryQueue_Push(EntryQueue_140646600* apQueue, EntryBase_140646600* apEntry);

extern EntryDB_140646600* DAT_1458d0800;

// A reference-counted engine object.
class NiRefObject_140646600
{
public:
    virtual void Unused00();     // 0x00
    virtual void DeleteThis();   // 0x08

    void DecRef()
    {
        uint32_t uiNewCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiNewCount == 0)
            DeleteThis();
    }

    long m_uiRefCount;           // 0x08
};

// A counted texture pointer.
struct TexturePointer_140646600
{
    void SetNull()
    {
        if (m_pObject != 0)
        {
            NiRefObject_140646600* pObject = m_pObject;
            m_pObject = 0;
            pObject->DecRef();
        }
    }

    NiRefObject_140646600* m_pObject;
};

// A texture database handle: the entry it holds and the release path that
// hands the entry back to the previous recycle queue of the database.
struct TransTextureHandle_140646600
{
    void Release()
    {
        EntryBase_140646600* pEntry = m_pEntry;
        if (pEntry != 0)
        {
            m_pEntry = 0;
            EntryDB_140646600* pDB = DAT_1458d0800;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 63;
                uiPrev = ((uiPrev & 63) ? uiPrev : uiPrev) & 63;
                BSResource_EntryQueue_Push(&pDB->aQueues[uiPrev], pEntry);
            }
        }
    }

    EntryBase_140646600* m_pEntry;    // 0x00
};

// The shader property of a cloud layer: the transparency texture it shows and
// the slot that texture was bound to.
struct ShaderProperty_140646600
{
    uint8_t aucUnk00[0x88];
    TexturePointer_140646600 spTexture;     // 0x88
    uint8_t aucUnk90[0x10];
    uint32_t uiTextureSlot;                 // 0xa0
};

// A cloud layer's geometry.
struct Geometry_140646600
{
    uint8_t aucUnk00[0x138];
    ShaderProperty_140646600* pShaderProperty;  // 0x138
};

class Clouds_140646600
{
public:
    void Clouds_ClearTransTextures();

    uint8_t aucUnk00[0x10];                             // 0x000
    Geometry_140646600* spClouds[32];                   // 0x010
    TransTextureHandle_140646600 hTransTexture[32];     // 0x110
    TexturePointer_140646600 spTransTexture[32];        // 0x210
    float pColors[32][3];                               // 0x310
    float fAlpha[32];                                   // 0x490
    uint16_t usNumLayers;                               // 0x510
    bool bForceUpdate;                                  // 0x512
};

void Clouds_140646600::Clouds_ClearTransTextures()
{
    for (int i = 0; i < usNumLayers; i++)
    {
        hTransTexture[i].Release();
        spTransTexture[i].SetNull();

        Geometry_140646600* pGeometry = spClouds[i];
        if (pGeometry != 0)
        {
            ShaderProperty_140646600* pShaderProperty = pGeometry->pShaderProperty;
            pShaderProperty->spTexture.SetNull();
            pShaderProperty->uiTextureSlot = 0;
        }
    }
}
}   // namespace f4m_140646600

// @f4 0x140646da0
// BSSkyShaderProperty::SetTexture   bsskyshaderproperty.h:71
namespace f4m_140646db0 {
extern "C" void BSSkyShaderProperty_SetTexture(void* self, uint32_t index, void* value)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    void** slot = reinterpret_cast<void**>(base + 0x80 + static_cast<uint64_t>(index) * 8);
    void* old = *slot;
    if (old == value) {
        return;
    }
    if (value != nullptr) {
        _InterlockedIncrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(value) + 8));
    }
    *slot = value;
    if (old != nullptr) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(old) + 8)) == 0) {
            void** vtable = *reinterpret_cast<void***>(old);
            reinterpret_cast<void(*)(void*)>(vtable[1])(old);
        }
    }
}
}   // namespace f4m_140646db0
