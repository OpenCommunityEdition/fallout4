#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14289c7d0
// BSDFCompositeShaderEnvmapAccumulator::Kill   bsdfcompositeshaderenvmapaccumulator.cpp:70
namespace f4m_14289c7e0 {
extern unsigned __int64 BSDFCompositeShaderEnvmapAccumulator_pTextureArray;
extern unsigned __int64 BSDFCompositeShaderEnvmapAccumulator_sliceInfo;
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo;
extern unsigned __int64 BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd;
extern char BSGraphics_gRenderer[];
void BSGraphics_Renderer_DecRef(void*, unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);

void BSDFCompositeShaderEnvmapAccumulator_Kill()
{
	unsigned __int64 v0 = BSDFCompositeShaderEnvmapAccumulator_pTextureArray;
	if (v0)
	{
	BSGraphics_Renderer_DecRef(BSGraphics_gRenderer, v0);
	BSDFCompositeShaderEnvmapAccumulator_pTextureArray = 0;
	}
	unsigned __int64 v1 = BSDFCompositeShaderEnvmapAccumulator_sliceInfo;
	if (v1)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v1, false);
	BSDFCompositeShaderEnvmapAccumulator_sliceInfo = 0;
	}
	unsigned __int64 v2 = BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo;
	if (v2)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v2, false);
	BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo = 0;
	}
	unsigned __int64 v3 = BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd;
	if (v3)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v3, false);
	BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd = 0;
	}
}
}   // namespace f4m_14289c7e0

// @f4 0x14289c8d0
// BSDFCompositeShaderEnvmapAccumulator::FindIndexForTexture   bsdfcompositeshaderenvmapaccumulator.cpp:100
namespace f4m_14289c8e0 {
// src: PC_PDB_2019 0x14289c8e0 (BSShader/Shaders/BSDFCompositeShaderEnvmapAccumulator.cpp)
// BSDFCompositeShaderEnvmapAccumulator::FindIndexForTexture: finds the envmap slot holding the texture, or claims a
// free slot, or else the least recently used one (each slot is claimed through its interlocked use counter).
// Returns 0xff when no slot could be claimed.

namespace BSGraphics
{
    class Texture;
}

// One envmap slot.  Reasoned names.
struct EnvmapSlot
{
    BSGraphics::Texture* pTexture;   // 00
    unsigned int uiUnk08;            // 08
    unsigned int uiLastUsedFrame;    // 0c
};

extern unsigned int DAT_1438cad90;   // the number of envmap slots
extern EnvmapSlot* BSDFCompositeShaderEnvmapAccumulator_sliceInfo;    // the envmap slots
extern long* BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo;          // one claim counter per slot

class BSDFCompositeShaderEnvmapAccumulator
{
public:
    static unsigned int FindIndexForTexture(BSGraphics::Texture* apTexture);
};

unsigned int BSDFCompositeShaderEnvmapAccumulator::FindIndexForTexture(BSGraphics::Texture* apTexture)
{
    unsigned int uiCount = DAT_1438cad90;
    unsigned int uiOldestFrame = 0xffffffff;
    bool bFound = false;
    unsigned int uiIndex = 0xff;

    for (unsigned int i = 0; i < uiCount && !bFound; ++i) {
        BSGraphics::Texture* pTexture = BSDFCompositeShaderEnvmapAccumulator_sliceInfo[i].pTexture;
        if (apTexture == pTexture) {
            bFound = true;
            uiIndex = i;
        } else if (pTexture == 0) {
            if (_InterlockedIncrement(&BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo[i]) == 1) {
                bFound = true;
                uiIndex = i;
            }
        } else if (BSDFCompositeShaderEnvmapAccumulator_sliceInfo[i].uiLastUsedFrame < uiOldestFrame) {
            if (_InterlockedIncrement(&BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo[i]) == 1) {
                if (uiIndex < uiCount)
                    _InterlockedExchange(&BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo[uiIndex], 0);
                uiOldestFrame = BSDFCompositeShaderEnvmapAccumulator_sliceInfo[i].uiLastUsedFrame;
                uiIndex = i;
            }
        }
    }

    return uiIndex;
}
}   // namespace f4m_14289c8e0

// @f4 0x14289c9e0
// BSDFCompositeShaderEnvmapAccumulator::AssignUsedTexture   bsdfcompositeshaderenvmapaccumulator.cpp:160
namespace f4m_14289c9f0 {
namespace BSGraphics
{
    class Texture
    {
    public:
        void* pSRView;
        void* pTexture2D;
        void* pUAView;
        void* pStreamData;
        void* pRequestEventToWait;
        uint16_t field28;
        uint16_t field2a;
        uint8_t field2c;
        uint8_t field2d;
        uint8_t field2e;
        uint8_t field2f;
        uint8_t pad30[8];
        uint32_t uiRefCount;
        uint32_t uiCreationFrame;
        uint8_t uiMinLOD;
        uint8_t uiDegradeLevel;
        uint8_t usDesiredDegradeLevel;
        uint8_t usFlags;
    };

    class Renderer
    {
    public:
        void IncRef(Texture* apTexture);
        static bool CheckCompatibleWithArray(Texture const* apTexture, Texture const* apOther);
    };
}

struct UsedTextureEntry
{
    BSGraphics::Texture* texture;
    uint32_t refCount;
    uint32_t creationFrame;
};

extern BSGraphics::Texture* BSDFCompositeShaderEnvmapAccumulator_pTextureArray;
extern UsedTextureEntry* BSDFCompositeShaderEnvmapAccumulator_sliceInfo;
extern uint32_t* BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd;
extern uint32_t BSDFCompositeShaderEnvmapAccumulator_firstTextureAddedCount;
extern uint32_t BSDFCompositeShaderEnvmapAccumulator_currentTextureIdxValue;
extern uint32_t DAT_146721bb0;
extern BSGraphics::Renderer BSGraphics_gRenderer;

extern "C" unsigned int BSDFCompositeShaderEnvmapAccumulator_FindIndexForTexture(BSGraphics::Texture* apTexture);

class BSDFCompositeShaderEnvmapAccumulator
{
public:
    static unsigned int AssignUsedTexture(BSGraphics::Texture* apTexture);
};

// src: PC_PDB_2019 0x14289c9f0
unsigned int BSDFCompositeShaderEnvmapAccumulator::AssignUsedTexture(BSGraphics::Texture* apTexture)
{
    unsigned int result = 0xff;
    if (apTexture != 0)
    {
        BSGraphics::Texture* current = BSDFCompositeShaderEnvmapAccumulator_pTextureArray;
        unsigned int guard = 1;
        bool allowed;

        if (current != 0)
        {
            allowed = apTexture->field28 == current->field28 &&
                      apTexture->field2a == current->field2a &&
                      apTexture->field2d == current->field2d &&
                      apTexture->field2e == current->field2e &&
                      apTexture->field2c >= current->field2c;
        }
        else
        {
            unsigned int previous = static_cast<unsigned int>(_InterlockedExchangeAdd(reinterpret_cast<long*>(&BSDFCompositeShaderEnvmapAccumulator_firstTextureAddedCount), static_cast<long>(guard))) + 1;
            if (previous > guard)
            {
                uint32_t index = BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd[0];
                UsedTextureEntry* candidateEntry = &BSDFCompositeShaderEnvmapAccumulator_sliceInfo[index];
                BSGraphics::Texture* candidate = candidateEntry->texture;
                if (candidate != 0)
                    allowed = BSGraphics::Renderer::CheckCompatibleWithArray(apTexture, candidate);
                else
                    allowed = apTexture->field2a == 0x80;
            }
            else
            {
                allowed = apTexture->field2a == 0x80;
            }
        }

        BSDFCompositeShaderEnvmapAccumulator_firstTextureAddedCount = guard;

        if (allowed)
        {
            unsigned int index = BSDFCompositeShaderEnvmapAccumulator_FindIndexForTexture(apTexture);
            result = index;
            if (index != 0xff)
            {
                UsedTextureEntry* entry = &BSDFCompositeShaderEnvmapAccumulator_sliceInfo[index];
                entry->creationFrame = DAT_146721bb0;
                if (entry->texture != apTexture || entry->refCount != apTexture->uiRefCount)
                {
                    BSGraphics_gRenderer.IncRef(apTexture);
                    entry->texture = apTexture;
                    entry->refCount = apTexture->uiRefCount;
                    unsigned int slot = static_cast<unsigned int>(_InterlockedExchangeAdd(reinterpret_cast<long*>(&BSDFCompositeShaderEnvmapAccumulator_currentTextureIdxValue), static_cast<long>(guard)));
                    BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd[slot] = index;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14289c9f0

// @f4 0x14289cb50
// BSDFCompositeShaderEnvmapAccumulator::CopyPendingTexturesToArray   bsdfcompositeshaderenvmapaccumulator.cpp:219
namespace f4m_14289cb60 {
namespace BSGraphics
{
    class Texture;

    class Renderer
    {
    public:
        void IncRef(Texture* texture);
        void DecRef(Texture* texture);
        Texture* CreateTextureArrayEmpty(Texture* texture, unsigned int count);
        void AddTextureToArray(Texture* texture, Texture* array, unsigned int slot);
    };
}

// Each pending entry occupies one sixteen-byte slot in the accumulator's table.
struct EnvmapSlot
{
    BSGraphics::Texture* texture;
    unsigned int sourceId;
    unsigned int stamp;
};

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern unsigned int DAT_1438cad90;
extern unsigned int BSDFCompositeShaderEnvmapAccumulator_currentTextureIdxValue;
extern BSGraphics::Texture* BSDFCompositeShaderEnvmapAccumulator_pTextureArray;
extern unsigned int* BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd;
extern EnvmapSlot* BSDFCompositeShaderEnvmapAccumulator_sliceInfo;
extern volatile long* BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo;

namespace BSDFCompositeShaderEnvmapAccumulator
{
    void CopyPendingTexturesToArray()  // src: PC_PDB_2019 0x14289cb60
    {
        const unsigned int textureCount = DAT_1438cad90;
        const unsigned int pendingCount = BSDFCompositeShaderEnvmapAccumulator_currentTextureIdxValue;

        if (pendingCount)
        {
            if (!BSDFCompositeShaderEnvmapAccumulator_pTextureArray)
            {
                BSGraphics::Texture* firstTexture = BSDFCompositeShaderEnvmapAccumulator_sliceInfo[BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd[0]].texture;
                BSDFCompositeShaderEnvmapAccumulator_pTextureArray = BSGraphics_gRenderer.CreateTextureArrayEmpty(firstTexture, textureCount);
                BSGraphics_gRenderer.IncRef(BSDFCompositeShaderEnvmapAccumulator_pTextureArray);
            }

            for (unsigned int i = 0; i < pendingCount; ++i)
            {
                const unsigned int index = BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd[i];
                BSGraphics::Texture* texture = BSDFCompositeShaderEnvmapAccumulator_sliceInfo[index].texture;
                BSGraphics_gRenderer.AddTextureToArray(texture, BSDFCompositeShaderEnvmapAccumulator_pTextureArray, index * 6);
                BSGraphics_gRenderer.DecRef(texture);
            }

            BSDFCompositeShaderEnvmapAccumulator_currentTextureIdxValue = 0;
        }

        for (unsigned int i = 0; i < textureCount; ++i)
            _InterlockedExchange(&BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo[i], 0);
    }
}
}   // namespace f4m_14289cb60

// @f4 0x14289cc70
// BSDFCompositeShaderEnvmapAccumulator::GetTextureArray   bsdfcompositeshaderenvmapaccumulator.cpp:258
namespace f4m_14289cc80 {
extern void* BSDFCompositeShaderEnvmapAccumulator_pTextureArray;

void* BSDFCompositeShaderEnvmapAccumulator_GetTextureArray()
{
    return BSDFCompositeShaderEnvmapAccumulator_pTextureArray;
}
}   // namespace f4m_14289cc80

// @f4 0x14289cc80
// BSDFCompositeShaderEnvmapAccumulator::BSCubeMapSliceInfo::BSCubeMapSliceInfo   bsdfcompositeshaderenvmapaccumulator.cpp:35
namespace f4m_14289cc90 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* BSDFCompositeShaderEnvmapAccumulator_BSCubeMapSliceInfo_ctor(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_14289cc90

// @f4 0x14289cc90
// BSTAtomicValue<unsigned int>::`default constructor closure'
namespace f4m_14289cca0 {
struct Obj {
    int m_value;
};

void BSTAtomicValue_default_constructor_closure(Obj* self) { self->m_value = 0; }
}   // namespace f4m_14289cca0

// @f4 0x14289cca0
// BSGraphics::Renderer::CheckCompatibleWithArray   bsgraphicsrenderer.inl:617
namespace f4m_14289ccb0 {
struct CompareRecord_14289ccb0 {
    uint8_t unk00[0x28];
    uint16_t field28;   
    uint16_t field2a;   
    uint8_t field2c;    
    uint8_t field2d;    
    uint8_t field2e;    
};

bool BSGraphics_Renderer_CheckCompatibleWithArray(const CompareRecord_14289ccb0* lhs, const CompareRecord_14289ccb0* rhs)
{
    if (lhs->field28 != rhs->field28)
        goto fail;
    if (lhs->field2a != rhs->field2a)
        goto fail;
    if (lhs->field2d != rhs->field2d)
        goto fail;
    if (lhs->field2e != rhs->field2e)
        goto fail;
    if (lhs->field2c < rhs->field2c)
        goto fail;
    return true;
fail:
    return false;
}
}   // namespace f4m_14289ccb0

// @f4 0x142b4f5b0
// BSDFCompositeShaderEnvmapAccumulator::`dynamic initializer for 'iMaxNumberOfCubemapsPerFrame''   bsdfcompositeshaderenvmapaccumulator.cpp:25
namespace f4m_142b4f5c0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame;   // INISetting "iMaxNumberOfCubemapsPerFrame:Display"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void BSDFCompositeShaderEnvmapAccumulator_destroy_iMaxNumberOfCubemapsPerFrame();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iMaxNumberOfCubemapsPerFrame:Display": registers it with the INISettingCollection.
// src: STRING "iMaxNumberOfCubemapsPerFrame:Display" (the key of the setting at BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame)
void InitINISetting_iMaxNumberOfCubemapsPerFrame_Display()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame);
    etMemContextS = uiSaved;
    atexit_f(BSDFCompositeShaderEnvmapAccumulator_destroy_iMaxNumberOfCubemapsPerFrame);
}
}   // namespace f4m_142b4f5c0

// @f4 0x142c0b660
// BSDFCompositeShaderEnvmapAccumulator::`dynamic atexit destructor for 'iMaxNumberOfCubemapsPerFrame''
namespace f4m_142c0b670 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iMaxNumberOfCubemapsPerFrame:Display" (the key of the setting at BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame)
void DestroyINISetting_iMaxNumberOfCubemapsPerFrame_Display()
{
	BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame));
	Setting_dtor(&BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame);
}
}   // namespace f4m_142c0b670
