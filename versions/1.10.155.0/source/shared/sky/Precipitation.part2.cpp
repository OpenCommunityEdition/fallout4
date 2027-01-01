#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x140649180
// Precipitation::~Precipitation   precipitation.cpp:112
namespace f4m_140649190 {
class BSGeometry : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& arOther)
    {
        if (m_pObject != arOther.m_pObject)
        {
            T* pOld = m_pObject;
            if (arOther.m_pObject)
                arOther.m_pObject->IncRefCount();
            m_pObject = arOther.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

struct TextureEntry;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(TextureEntry* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, TextureEntry* apEntry);

struct TextureEntryQueue
{
    uint64_t m_kHead;
    uint64_t m_kTail;
    uint64_t m_kLock;

    void Push(TextureEntry* apEntry)
    {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct TextureEntryDB
{
    TextureEntry* m_apEntryTable[0x44e0];
    TextureEntryQueue m_kQueues[64];
    uint32_t m_uiCurrentQueue;

    void Release(TextureEntry* apEntry)
    {
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry))
        {
            uint32_t uiIdx = m_uiCurrentQueue + 0x3fu;
            const uint32_t* pIdx = &uiIdx;
            m_kQueues[*pIdx & 0x3fu].Push(apEntry);
        }
    }
};

extern "C" TextureEntryDB* DAT_1458d0800;

struct TextureHandle
{
    TextureEntry* m_pEntry;

    ~TextureHandle()
    {
        if (m_pEntry)
            DAT_1458d0800->Release(m_pEntry);
    }
};

class BSFixedString
{
public:
    ~BSFixedString();

    const char* m_pData;
};

class Precipitation
{
private:
    virtual ~Precipitation();

public:
    struct OcclusionMapData
    {
        ~OcclusionMapData();

        uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
        uint64_t m_kField20; uint64_t m_kField28; uint64_t m_kField30; uint64_t m_kField38;
        uint64_t m_kField40; uint64_t m_kField48; uint64_t m_kField50; uint64_t m_kField58;
    };

    uint64_t m_kAlignPad;
    OcclusionMapData kOcclusionData;
    BSFixedString WaterEnvMapName;
    TextureHandle hWaterEnvMapTexture;
    NiPointer<BSGeometry> spCurrentPrecip;
    NiPointer<BSGeometry> spLastPrecip;
    float fLastCubeSize;
    float fCurrentParticleDensity;
    float fLastParticleDensity;
    float PrevWetness;
};

// src: PC_PDB_2019 0x140649190
Precipitation::~Precipitation()
{
    spCurrentPrecip = 0;
    spLastPrecip = 0;
}
}   // namespace f4m_140649190

// @f4 0x1429da490
// `dynamic initializer for 'fPrecipWindMult''   precipitation.cpp:74
namespace f4m_1429da4a0 {
// src: PC_PDB_2019 0x1429da4a0: fPrecipWindMult. One definition, two functions: its dynamic initializer 0x1429da4a0 and its atexit
// destructor 0x142b70a80.
SettingT<GameSettingCollection> fPrecipWindMult("fPrecipWindMult", 500.0f);
}   // namespace f4m_1429da4a0

// @f4 0x142b70a70
// `dynamic atexit destructor for 'fPrecipWindMult''
namespace f4m_142b70a80 {
// src: PC_PDB_2019 0x1429da4a0: fPrecipWindMult. One definition, two functions: its dynamic initializer 0x1429da4a0 and its atexit
// destructor 0x142b70a80.
SettingT<GameSettingCollection> fPrecipWindMult("fPrecipWindMult", 500.0f);
}   // namespace f4m_142b70a80
