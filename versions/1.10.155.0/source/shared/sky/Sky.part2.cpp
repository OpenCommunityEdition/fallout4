#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "TESForm.h"
#include "BSPointerHandle.h"
#include <string.h>
#include <new>
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include <intrin.h>
#include <utility>
#include "NiPoint3.h"
#include "BSSpinLock.h"

// @f4 0x14064c020
// Sky::PerformWeatherStateOp   sky.cpp:4372
namespace f4m_14064c030 {
class Atmosphere;
class BGSLightingTemplate;
class BGSShaderParticleGeometryData;
class BSGeometry;
class BSMultiBoundNode;
class Moon;
class NiNode;
class ScrapHeap;
class SkySound;
class Stars;
class Sun;
class TESClimate;
class TESImageSpace;
class TESObjectREFR;
class TESRegion;

template <class T>
class NiPointer
{
public:
    T* pObject;
};

class NiColor
{
public:
    float r;
    float g;
    float b;
};

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

// Sets the thread's memory context (declared in Setting.h) for its scope and puts the earlier one back.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

__forceinline void* AllocateInContext(uint32_t auiSize, uint32_t auiContext)
{
    MemoryContextScope context(auiContext);
    return MemoryManager::Instance().Allocate(auiSize, 0, false);
}

inline void FreeMemory(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

// A heap block that holds save data. It has no destructor of its own: its owner frees it.
struct BGSSaveLoadBuffer
{
    BGSSaveLoadBuffer() : pBuffer(0) {}

    __forceinline void Free()
    {
        FreeMemory(pBuffer);
        pBuffer = 0;
    }

    char* pBuffer;
};

// The same for the scrap heap; only its layout matters here (BGSLoadGameBuffer::CopyBuffer fills it).
struct BGSSaveLoadScrapBuffer
{
    char* pBuffer;
    ScrapHeap* pHeap;
    uint32_t uiSize;
};

class BGSSaveGameBuffer
{
public:
    BGSSaveGameBuffer();
    virtual ~BGSSaveGameBuffer();

    BGSSaveLoadBuffer Buffer;  // 0x08
    uint32_t uiBufferSize;     // 0x10
    uint32_t uiBufferPosition; // 0x14, the number of bytes written so far
};

class BGSLoadGameBuffer
{
public:
    BGSLoadGameBuffer();
    virtual ~BGSLoadGameBuffer();

    void CopyBuffer(const char* apBuffer, uint32_t auiSize);

    BGSSaveLoadScrapBuffer Buffer; // 0x08
    uint32_t uiBufferSize;         // 0x20
    uint32_t uiBufferPosition;     // 0x24
};

// A load buffer over a copy of saved bytes; the game gives it a vtable of its own.
class TempLoadGameBuffer : public BGSLoadGameBuffer
{
};

class TESWeather : public TESForm
{
public:
    uint8_t unk020[0xfb8 - 0x20];
    BGSShaderParticleGeometryData* pPrecipitationData; // 0xfb8
};

class Clouds
{
public:
    void SetBaseTexturesFromWeather(const TESWeather& arWeather);
};

class Sky;

// The names of the three floats follow the modding community's layout of this class.
class Precipitation
{
    friend class Sky;

private:
    static void CreatePrecip(NiPointer<BSGeometry>& arspPrecip, const BGSShaderParticleGeometryData& arData,
                             float& arfCubeSize, float& arfParticleDensity);

public:
    uint8_t unk00[0x80];
    NiPointer<BSGeometry> spCurrentPrecip; // 0x80
    NiPointer<BSGeometry> spLastPrecip;    // 0x88
    float fLastCubeSize;                   // 0x90
    float fCurrentParticleDensity;         // 0x94
    float fLastParticleDensity;            // 0x98
};

// PC_PDB_2019 layout, as far as uiFlags (the class is 0x480 bytes).
class Sky
{
public:
    enum SKY_MODE
    {
        SM_NONE = 0
    };

    // The enumerator names are reasoned from what each operation does.
    enum WeatherStateOperation
    {
        WSO_SAVE = 0,
        WSO_LOAD = 1,
        WSO_CLEAR = 2
    };

    enum
    {
        // Bit 22 of uiFlags; its meaning is not known. A weather-state load keeps it across
        // UpdateSkyStaticReferences.
        SKY_FLAG_BIT22 = 0x400000
    };

    virtual ~Sky();

    void SaveGame(BGSSaveGameBuffer* apBuffer);
    void LoadGame(BGSLoadGameBuffer* apBuffer);
    void UpdateSkyStaticReferences();
    void SetMode(SKY_MODE aeMode);

protected:
    void PerformWeatherStateOp(WeatherStateOperation aeOperation);

public:
    NiPointer<BSMultiBoundNode> spRoot;                                         // 0x008
    NiPointer<NiNode> spMoonsRoot;                                              // 0x010
    NiPointer<NiNode> spAuroraRoot;                                             // 0x018
    void* hAurora3d;                                                            // 0x020, a model resource handle
    BGSLightingTemplate* pExtLightingOverride;                                  // 0x028
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCurrentRoom;  // 0x030
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPreviousRoom; // 0x034
    float fLightingTransition;                                                  // 0x038
    float fLightingTransitionTimer;                                             // 0x03c
    TESClimate* pCurrentClimate;                                                // 0x040
    TESWeather* pCurrentWeather;                                                // 0x048
    TESWeather* pLastWeather;                                                   // 0x050
    TESWeather* pDefaultWeather;                                                // 0x058
    TESWeather* pOverrideWeather;                                               // 0x060
    TESRegion* pCurrentRegion;                                                  // 0x068
    Atmosphere* pAtmosphere;                                                    // 0x070
    Stars* pStars;                                                              // 0x078
    Sun* pSun;                                                                  // 0x080
    Clouds* pClouds;                                                            // 0x088
    Moon* pMasser;                                                              // 0x090
    Moon* pSecunda;                                                             // 0x098
    Precipitation* pPrecip;                                                     // 0x0a0
    NiColor SkyColor[19];                                                       // 0x0a8
    NiColor PrevSkyColorA[19];                                                  // 0x18c
    NiColor PrevDirAmbColorsA[3][2];                                            // 0x270
    NiColorA PrevSpecTintFres;                                                  // 0x2b8
    TESImageSpace* pPrevImageSpace;                                             // 0x2c8
    float fPrevFogDistancesA[8];                                                // 0x2d0
    float fPrevFogHeight;                                                       // 0x2f0
    float fPrevFogPower;                                                        // 0x2f4
    float fPrevFogClamp;                                                        // 0x2f8
    float fPrevFogHighDensityScale;                                             // 0x2fc
    float fLastExtWetness;                                                      // 0x300
    NiColor WaterFogColor;                                                      // 0x304
    NiColor SunSpecularColor;                                                   // 0x310
    float fWindSpeed;                                                           // 0x31c
    float fWindAngle;                                                           // 0x320
    float fWindTurbulence;                                                      // 0x324
    float fFogDistances[8];                                                     // 0x328
    float fFogHeight;                                                           // 0x348
    float fFogPower;                                                            // 0x34c
    float fFogClamp;                                                            // 0x350
    float fFogHighDensityScale;                                                 // 0x354
    float fCurrentGameHour;                                                     // 0x358
    float fLastWeatherUpdate;                                                   // 0x35c
    float fCurrentWeatherPct;                                                   // 0x360
    float fLastWindDirection;                                                   // 0x364
    float fLastWindDirectionRange;                                              // 0x368
    SKY_MODE eMode;                                                             // 0x36c
    BSSimpleList<SkySound*>* pSkySoundList;                                     // 0x370
    float fFlash;                                                               // 0x378
    uint64_t uiFlashTime;                                                       // 0x380
    uint32_t uiLastMoonPhaseUpdate;                                             // 0x388
    float fWindowReflectionTimer;                                               // 0x38c
    float fAccelBeginPct;                                                       // 0x390
    uint32_t uiFlags;                                                           // 0x394
};

// The function's three local statics. The published symbols do not name them, so they are declared here under their
// addresses: `static BGSSaveLoadBuffer holdBuffer` (the weather state kept between a save and a load), the guard of its
// constructor, and `static unsigned int uibufferSize` (the size of that state).
extern BGSSaveLoadBuffer holdBuffer_f;
extern uint32_t DAT_1459dba28;
extern uint32_t uibufferSize_f;

// The cube size the current precipitation is created with.
extern float Precipitation_fCurrentCubeSize;

// Saves the sky's weather state into a held buffer, loads it back from there, or drops it.
// src: PC_PDB_2019 0x14064c030
void Sky::PerformWeatherStateOp(WeatherStateOperation aeOperation)
{
    // static BGSSaveLoadBuffer holdBuffer;
    if (!(DAT_1459dba28 & 1))
    {
        DAT_1459dba28 |= 1;
        new (&holdBuffer_f) BGSSaveLoadBuffer();
    }

    switch (aeOperation)
    {
    case WSO_SAVE:
    {
        BGSSaveGameBuffer tempSaveBuffer;
        SaveGame(&tempSaveBuffer);
        BGSSaveLoadBuffer saved = tempSaveBuffer.Buffer;
        holdBuffer_f.Free();
        uint32_t uiSize = tempSaveBuffer.uiBufferPosition;
        uibufferSize_f = uiSize;
        holdBuffer_f.pBuffer = static_cast<char*>(AllocateInContext(uiSize, 0x58));
        memcpy_s(holdBuffer_f.pBuffer, uiSize, saved.pBuffer, uiSize);
        break;
    }
    case WSO_LOAD:
    {
        char* pHeld = holdBuffer_f.pBuffer;
        if (pHeld && uibufferSize_f)
        {
            // Loading sets the mode directly; it is put back so that SetMode sees the change.
            SKY_MODE eOldMode = eMode;
            TempLoadGameBuffer tempLoadBuffer;
            tempLoadBuffer.CopyBuffer(pHeld, uibufferSize_f);
            LoadGame(&tempLoadBuffer);
            holdBuffer_f.Free();
            // Q14: with real local statics the game clears the size after it reads the weather; these globals need
            // the read written first.
            TESWeather* pWeather = pLastWeather;
            uibufferSize_f = 0;
            if (pWeather && pClouds)
            {
                pClouds->SetBaseTexturesFromWeather(*pWeather);
            }
            if (pPrecip)
            {
                if (pCurrentWeather && pCurrentWeather->pPrecipitationData)
                {
                    Precipitation::CreatePrecip(pPrecip->spCurrentPrecip, *pCurrentWeather->pPrecipitationData,
                                                Precipitation_fCurrentCubeSize, pPrecip->fCurrentParticleDensity);
                }
                if (pLastWeather && pLastWeather->pPrecipitationData)
                {
                    Precipitation::CreatePrecip(pPrecip->spLastPrecip, *pLastWeather->pPrecipitationData,
                                                pPrecip->fLastCubeSize, pPrecip->fLastParticleDensity);
                }
            }
            bool bFlagWasSet = (uiFlags >> 22) & 1;
            uiFlags &= ~SKY_FLAG_BIT22;
            UpdateSkyStaticReferences();
            if (bFlagWasSet)
            {
                uiFlags |= SKY_FLAG_BIT22;
            }
            else
            {
                uiFlags &= ~SKY_FLAG_BIT22;
            }
            SKY_MODE eLoadedMode = eMode;
            eMode = eOldMode;
            SetMode(eLoadedMode);
        }
        break;
    }
    case WSO_CLEAR:
        holdBuffer_f.Free();
        uibufferSize_f = 0;
        break;
    }
}
}   // namespace f4m_14064c030

// @f4 0x140650f10
// Sky::UpdateWindowReflections   sky.cpp:3582
namespace f4m_140650f20 {
// Files the allocations made while it lives under a memory context, and restores the previous one.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

class NiColor
{
public:
    NiColor operator*(float afScale) const
    {
        NiColor kResult;
        kResult.r = r * afScale;
        kResult.g = g * afScale;
        kResult.b = b * afScale;
        return kResult;
    }

    float r;
    float g;
    float b;
};

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

class NiAVObject
{
public:
    // NiAVObject's virtual SetAppCulled, slot 45 of its vftable.
    void SetAppCulled(bool abCulled)
    {
        typedef void (*SetAppCulledFunc)(NiAVObject*, bool);
        (*reinterpret_cast<SetAppCulledFunc**>(this))[45](this, abCulled);
    }

    bool GetAppCulled() const { return (*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 0x108) & 1) != 0; }
};

class NiNode : public NiAVObject
{
};

class BSMultiBoundNode;
class BGSLightingTemplate;
class TESClimate;
class TESWeather;
class TESRegion;
class TESImageSpace;
class Stars;
class Sun;
class Moon;
class Precipitation;
class SkySound;
class Sky;

class Atmosphere
{
public:
    virtual ~Atmosphere();
    virtual void Init(NiNode* apRoot);
    virtual void Update(Sky* apSky, float afSecondsPassed);
};

class Clouds
{
public:
    virtual ~Clouds();
    virtual void Init(NiNode* apRoot);
    virtual void Update(Sky* apSky, float afSecondsPassed);
};

namespace BSGraphics
{
    class Renderer
    {
    public:
        void SetClearColor(float afR, float afG, float afB, float afA);
        void RestorePreviousClearColor();
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;   // the renderer
extern SettingT<GameSettingCollection> fSecondsBetweenWindowUpdate;
extern char* DAT_1458d0ab0;
extern bool bdoneUpdating;
extern char* tes_f;

class Sky
{
public:
    enum SKY_MODE
    {
        SM_NONE,
        SM_INTERIOR,
        SM_SKYDOME_ONLY,
        SM_FULL
    };

    virtual ~Sky();

    void Update(float afSecondsPassed);
    void UpdateColors();
    void UpdateFog();
    void UpdateWindowReflections(float afSecondsPassed);

    BSMultiBoundNode* spRoot;
    NiNode* spMoonsRoot;
    NiNode* spAuroraRoot;
    void* hAurora3d;
    BGSLightingTemplate* pExtLightingOverride;
    unsigned int hCurrentRoom;
    unsigned int hPreviousRoom;
    float fLightingTransition;
    float fLightingTransitionTimer;
    TESClimate* pCurrentClimate;
    TESWeather* pCurrentWeather;
    TESWeather* pLastWeather;
    TESWeather* pDefaultWeather;
    TESWeather* pOverrideWeather;
    TESRegion* pCurrentRegion;
    Atmosphere* pAtmosphere;
    Stars* pStars;
    Sun* pSun;
    Clouds* pClouds;
    Moon* pMasser;
    Moon* pSecunda;
    Precipitation* pPrecip;
    NiColor SkyColor[19];
    NiColor PrevSkyColorA[19];
    NiColor PrevDirAmbColorsA[3][2];
    NiColorA PrevSpecTintFres;
    TESImageSpace* pPrevImageSpace;
    float fPrevFogDistancesA[8];
    float fPrevFogHeight;
    float fPrevFogPower;
    float fPrevFogClamp;
    float fPrevFogHighDensityScale;
    float fLastExtWetness;
    NiColor WaterFogColor;
    NiColor SunSpecularColor;
    float fWindSpeed;
    float fWindAngle;
    float fWindTurbulence;
    float fFogDistances[8];
    float fFogHeight;
    float fFogPower;
    float fFogClamp;
    float fFogHighDensityScale;
    float fCurrentGameHour;
    float fLastWeatherUpdate;
    float fCurrentWeatherPct;
    float fLastWindDirection;
    float fLastWindDirectionRange;
    SKY_MODE eMode;
    void* pSkySoundList;
    float fFlash;
    unsigned __int64 uiFlashTime;
    unsigned int uiLastMoonPhaseUpdate;
    float fWindowReflectionTimer;
};

// src: PC_PDB_2019 0x140650f20
void Sky::UpdateWindowReflections(float afSecondsPassed)
{
    MemoryContextScope kContext(0x5a);

    bool bMoonsCulled = false;
    if (!DAT_1458d0ab0[0xb0])
    {
        if (fWindowReflectionTimer >= fSecondsBetweenWindowUpdate.uValue.f || !bdoneUpdating)
        {
            fWindowReflectionTimer = 0.0f;
            const SKY_MODE eOldMode = eMode;
            if (tes_f && *reinterpret_cast<void**>(tes_f + 0x58))
            {
                eMode = SM_FULL;
                UpdateColors();
                UpdateFog();
                if (pAtmosphere)
                {
                    pAtmosphere->Update(this, afSecondsPassed);
                }
                if (pClouds)
                {
                    pClouds->Update(this, afSecondsPassed);
                }
                if (spMoonsRoot)
                {
                    bMoonsCulled = spMoonsRoot->GetAppCulled();
                    spMoonsRoot->SetAppCulled(true);
                }
                NiColor kClearColor = SkyColor[8] * 0.5f;
                BSGraphics_gRenderer.SetClearColor(kClearColor.r, kClearColor.g, kClearColor.b, 1.0f);
            }
            if (tes_f && *reinterpret_cast<void**>(tes_f + 0x58))
            {
                eMode = eOldMode;
                Update(0.0f);
                if (spMoonsRoot)
                {
                    spMoonsRoot->SetAppCulled(bMoonsCulled);
                }
                BSGraphics_gRenderer.RestorePreviousClearColor();
            }
        }
        else
        {
            fWindowReflectionTimer += afSecondsPassed;
        }
    }
}
}   // namespace f4m_140650f20

// @f4 0x140651560
// Sky::HandleClimateChange   sky.cpp:2265
namespace f4m_140651570 {
// src: Gamebryo NiPointer (the engine's intrusive smart pointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

extern const char DAT_142c4bb83[];   // the engine's shared empty string (a literal "" does not bind to it here)

// src: PC_PDB_2019 (DynamicMemoryManagementPol<T,N>: the heap policy of the engine's strings; Allocate is protected)
template <class T, int N>
class DynamicMemoryManagementPol
{
protected:
    unsigned __int64 Allocate(unsigned __int64 auiSize, T*& arpString);
};

// src: PC_PDB_2019 0x140043110
// @f4-second-body 0x140043110
template <class T, int N>
unsigned __int64 DynamicMemoryManagementPol<T, N>::Allocate(unsigned __int64 auiSize, T*& arpString)
{
    if (auiSize > static_cast<unsigned __int64>(N))
        auiSize = static_cast<unsigned __int64>(N);
    arpString = static_cast<T*>(MemoryManager::Instance().Allocate(auiSize, 0, false));
    return arpString ? auiSize : 0;
}

// src: PC_PDB_2019 (BSStringT<T,N,Policy>: text, length and capacity; 0xFFFF in the length means "count it")
template <class T, int N, template <class, int> class Policy>
class BSStringT : public Policy<T, N>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT()
    {
        if (pString)
            MemoryManager::Instance().Deallocate(pString, false);
    }

    bool Set(const T* apString, unsigned __int64 auiMaxLen = 0);
    BSStringT& operator+=(const T* apString);

    // src: PC_PDB_2019 (BSStringT::QLength: 0xFFFF means the text is longer and is counted)
    unsigned int QLength() const { return sLen == 0xFFFF ? static_cast<unsigned int>(strlen(pString)) : sLen; }

    // src: reasoned name (the empty text when no buffer is allocated)
    operator const T*() const { return pString ? pString : DAT_142c4bb83; }

    T* pString;                // 0x0
    unsigned short sLen;       // 0x8
    unsigned short sMaxLen;    // 0xA
};

// src: PC_PDB_2019 0x140044040 (the parameters apString and auiMaxLen)
// @f4-second-body 0x140044040
template <class T, int N, template <class, int> class Policy>
bool BSStringT<T, N, Policy>::Set(const T* apString, unsigned __int64 auiMaxLen)
{
    unsigned __int64 uiLength = apString ? strlen(apString) : 0;
    // Q14: the zero test first, as the kept copy lays the two blocks out (a ternary or the other order moves them)
    if (!auiMaxLen)
        auiMaxLen = uiLength + 1;
    else
        ++auiMaxLen;
    T* pOldString = pString;
    if (auiMaxLen > sMaxLen)
    {
        const unsigned __int64 uiAllocated = this->Allocate(auiMaxLen, pString);
        sMaxLen = static_cast<unsigned short>(uiAllocated <= 0xFFFF ? uiAllocated : 0xFFFF);
        if (sMaxLen < auiMaxLen)
            auiMaxLen = sMaxLen;
    }
    if (auiMaxLen <= uiLength)
        uiLength = auiMaxLen - 1;
    if (pString)
    {
        if (apString)
        {
            if (sMaxLen >= 1)
            {
                const unsigned __int64 uiDestSize = sMaxLen < uiLength ? sMaxLen : uiLength;
                if (apString + uiLength > pString && pString + uiDestSize > apString)
                    memmove_s(pString, uiDestSize, apString, uiLength);
                else
                    memcpy_s(pString, uiDestSize, apString, uiLength);
                pString[uiLength] = 0;
                sLen = static_cast<unsigned short>(uiLength <= 0xFFFF ? uiLength : 0xFFFF);
            }
            else
            {
                sLen = 0;
            }
        }
        else if (auiMaxLen)
        {
            *pString = 0;
            sLen = 0;
        }
        else
        {
            pString = 0;
            sLen = 0;
            sMaxLen = 0;
        }
        if (pOldString != pString && pOldString)
            MemoryManager::Instance().Deallocate(pOldString, false);
    }
    return uiLength != 0;
}

// src: PC_PDB_2019 0x14006e150
// @f4-second-body 0x14006e150
template <class T, int N, template <class, int> class Policy>
BSStringT<T, N, Policy>& BSStringT<T, N, Policy>::operator+=(const T* apString)
{
    if (apString)
    {
        unsigned __int64 uiCount = strlen(apString);
        unsigned __int64 uiNewLength = QLength() + uiCount;
        if (uiNewLength >= sMaxLen)
        {
            Set(pString, uiNewLength);
            const unsigned __int64 uiMax = static_cast<unsigned __int64>(sMaxLen) - 1;
            uiNewLength = uiNewLength < uiMax ? uiNewLength : uiMax;
            uiCount = uiNewLength - QLength();
        }
        if (pString)
        {
            // Q14: the length kept as QLength's 32-bit value and the free space widened before the subtraction (kept copy)
            const unsigned int uiLength = QLength();
            T* pDest = pString + uiLength;
            const unsigned __int64 uiSpace = static_cast<unsigned __int64>(sMaxLen) - uiLength;
            const unsigned __int64 uiDestSize = uiSpace < uiCount ? uiSpace : uiCount;
            // the kept copy's overlap test ends the destination at pString + uiDestSize, not pDest + uiDestSize
            if (apString + uiCount > pDest && pString + uiDestSize > apString)
                memmove_s(pDest, uiDestSize, apString, uiCount);
            else
                memcpy_s(pDest, uiDestSize, apString, uiCount);
            pString[uiNewLength] = 0;
            sLen = static_cast<unsigned short>(uiNewLength <= 0xFFFF ? uiNewLength : 0xFFFF);
        }
        else
        {
            Set(apString);
        }
    }
    return *this;
}

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: Gamebryo NiTexture (reference counted through NiRefObject; nothing else is used here)
class NiTexture : public NiRefObject
{
};

// src: Gamebryo NiTFlags (the flag word with its bit setter)
template <class T, class O>
class NiTFlags
{
public:
    void SetBit(bool bVal, T uMask)
    {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }

    T m_uFlags;
};

// src: PC_PDB_2019 NiAVObject (m_uFlags at 0x108)
class NiAVObject : public NiRefObject
{
public:
    // src: Gamebryo NiAVObject (DISPLAY_OBJECT_MASK)
    enum { DISPLAY_OBJECT_MASK = 0x20 };

    void SetDisplayObject(bool bDisplay) { m_uFlags.SetBit(bDisplay, DISPLAY_OBJECT_MASK); }
    void Update(class NiUpdateData& arData);

    unsigned char pad10[0x108 - 0x10];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;   // 0x108
};

// src: modding community (BSSkyShaderProperty: its base texture at 0x80)
class BSSkyShaderProperty : public NiRefObject
{
public:
    void SetTexture(unsigned int auiIndex, NiTexture* apTexture);

    unsigned char pad10[0x80 - 0x10];
    NiPointer<NiTexture> spBaseTexture;   // 0x80
};

// src: PC_PDB_2019 BSGeometry (spProperties at 0x130; [1] is the shader property)
class BSGeometry : public NiAVObject
{
public:
    BSSkyShaderProperty* GetShaderProperty() const { return static_cast<BSSkyShaderProperty*>(static_cast<NiRefObject*>(spProperties[1])); }

    unsigned char pad110[0x130 - 0x110];
    NiPointer<NiRefObject> spProperties[2];   // 0x130
};

class TESWeather;
class TESRegion;
class Atmosphere;
class Clouds;
class Moon;

// src: modding community (TESTexture: a texture name with its default folder)
class TESTexture : public BaseFormComponent
{
public:
    virtual unsigned int GetMaxAllowedSize();                // slot 7 (+0x38)
    virtual const char* GetAsNormalFile(BSString& arName) const;   // slot 8 (+0x40)
    virtual const char* GetDefaultPath() const;              // slot 9 (+0x48)

    BSFixedString textureName;   // 0x8
};

// src: modding community (TESModel: GetModel is its first new slot)
class TESModel : public BaseFormComponent
{
public:
    virtual const char* GetModel() const;   // slot 7 (+0x38)

    BSFixedString cModel;   // 0x8
    unsigned char pad10[0x30 - 0x10];
};

// src: modding community (TESClimate: night sky model at 0x20, sun and glare textures at 0x60)
class TESClimate : public TESForm
{
public:
    TESModel mNightSky;             // 0x20
    unsigned char weatherList[0x10];
    TESTexture txSkyObjects[2];     // 0x60: the sun, the sun glare
};

class Stars
{
public:
    void LoadGeometry(const char* apModel);
};

// src: modding community (Sun: billboard nodes at 0x10 and 0x18, base and glare meshes at 0x20 and 0x30)
class Sun
{
public:
    unsigned char skyObject[0x10];
    NiAVObject* spSunBaseNode;    // 0x10
    NiAVObject* spSunGlareNode;   // 0x18
    BSGeometry* spSunBase;        // 0x20
    BSGeometry* spSunQuery;       // 0x28
    BSGeometry* spSunGlare;       // 0x30
};

class BSShaderManager
{
public:
    static void GetTexture(const char* apName, bool abDemand, NiPointer<NiTexture>& arspTexture, bool abForceSRGB, bool abSearch, bool abLoad);
};

class NiCamera;

// src: PC_PDB_2019 (NiUpdateData: the update time, camera and flags)
class NiUpdateData
{
public:
    NiUpdateData(float afTime, unsigned int auiFlags) : fTime(afTime), pCamera(0), Flags(auiFlags), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;                  // 0x00
    NiCamera* pCamera;            // 0x08
    unsigned int Flags;           // 0x10
    unsigned int RenderObjects;   // 0x14
    unsigned int FadeNodeDepth;   // 0x18
};

// src: PC_PDB_2019 (BSMultiBoundNode, a NiNode; only the non-virtual NiAVObject::Update is used here)
class BSMultiBoundNode : public NiAVObject
{
};

// src: PC_PDB_2019 Sky (fields at their PDB offsets)
class Sky
{
public:
    // src: PC_PDB_2019 (Sky::SKY_MODE)
    enum SKY_MODE
    {
        SM_NONE = 0,
        SM_INTERIOR = 1,
        SM_SKYDOME_ONLY = 2,
        SM_FULL = 3
    };

    virtual ~Sky();

    void InitMoons();
    void HandleClimateChange();

    NiPointer<BSMultiBoundNode> spRoot;   // 0x08
    void* spMoonsRoot;                 // 0x10 NiPointer<NiNode>
    void* spAuroraRoot;                // 0x18 NiPointer<NiNode>
    void* hAurora3d;                   // 0x20 BSResource handle
    void* pExtLightingOverride;        // 0x28 BGSLightingTemplate*
    unsigned int hCurrentRoom;         // 0x30 BSPointerHandle<TESObjectREFR>
    unsigned int hPreviousRoom;        // 0x34
    float fLightingTransition;         // 0x38
    float fLightingTransitionTimer;    // 0x3c
    TESClimate* pCurrentClimate;   // 0x40
    TESWeather* pCurrentWeather;   // 0x48
    TESWeather* pLastWeather;      // 0x50
    TESWeather* pDefaultWeather;   // 0x58
    TESWeather* pOverrideWeather;  // 0x60
    TESRegion* pCurrentRegion;     // 0x68
    Atmosphere* pAtmosphere;       // 0x70
    Stars* pStars;                 // 0x78
    Sun* pSun;                     // 0x80
    Clouds* pClouds;               // 0x88
    Moon* pMasser;                 // 0x90
    Moon* pSecunda;                // 0x98
    unsigned char padA0[0x36c - 0xa0];   // the precipitation, colours, fog and wind state (not used here)
    SKY_MODE eMode;                // 0x36c
    unsigned char pad370[0x394 - 0x370];
    unsigned int uiFlags;          // 0x394: bit 6 (0x40) asks for a climate change
};

// src: PC_PDB_2019 0x140651570
void Sky::HandleClimateChange()
{
    if (uiFlags & 0x40)
    {
        if (pStars && (eMode == SM_SKYDOME_ONLY || eMode == SM_FULL))
            pStars->LoadGeometry(pCurrentClimate->mNightSky.GetModel());

        if (pSun && (eMode == SM_SKYDOME_ONLY || eMode == SM_FULL))
        {
            BSSkyShaderProperty* pProperty = pSun->spSunBase->GetShaderProperty();
            BSString strfilename;
            NiTexture* pTexture = 0;
            // Q14: the climate's sun texture taken after the string and the texture pointer are set up (taken first, it
            // holds the zero register's place and rotates rsi, r14 and r15)
            TESTexture* pSkyTexture = &pCurrentClimate->txSkyObjects[0];
            if (pSkyTexture && pSkyTexture->textureName.QLength())
            {
                NiPointer<NiTexture> spTex;
                strfilename.Set(pSkyTexture->GetDefaultPath());
                strfilename += pSkyTexture->textureName.QString();
                BSShaderManager::GetTexture(strfilename, true, spTex, false, true, false);
                // Q14: the texture in its own local, handed on to pTexture after SetTexture (as in the verified
                // Sky::ReloadAllTextures; assigning pTexture first gives it the load's register and rotates three
                // callee-saved registers)
                NiTexture* pNewTexture = spTex;
                if (pNewTexture)
                    pProperty->SetTexture(0, pNewTexture);
                pTexture = pNewTexture;
            }
            pSun->spSunBaseNode->SetDisplayObject(pTexture != 0);

            pProperty = pSun->spSunGlare->GetShaderProperty();
            pSkyTexture = &pCurrentClimate->txSkyObjects[1];
            if (pSkyTexture && pSkyTexture->textureName.QLength())
            {
                strfilename.Set(pSkyTexture->GetDefaultPath());
                strfilename += pSkyTexture->textureName.QString();
                NiPointer<NiTexture> spTex;
                BSShaderManager::GetTexture(strfilename, true, spTex, false, true, false);
                NiTexture* pNewTexture = spTex;   // Q14: as for the sun's base texture
                if (pNewTexture)
                    pProperty->SetTexture(0, pNewTexture);
                pTexture = pNewTexture;
            }
            pSun->spSunGlareNode->SetDisplayObject(pTexture != 0);
        }

        InitMoons();

        NiUpdateData UpdateData(0.0f, 0);
        spRoot->Update(UpdateData);
        uiFlags &= ~0x40u;
    }
}
}   // namespace f4m_140651570

// @f4 0x140654210
// Sky::ReloadAllTextures   sky.cpp:3259
namespace f4m_140654220 {
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory context

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPreviousContext; }

    uint32_t uiPreviousContext;
};

// src: Gamebryo NiPointer (the engine's intrusive smart pointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

extern const char DAT_142c4bb83[];   // the engine's shared empty string (a literal "" does not bind to it here)

// src: PC_PDB_2019 (DynamicMemoryManagementPol<T,N>: the heap policy of the engine's strings; Allocate is protected)
template <class T, int N>
class DynamicMemoryManagementPol
{
protected:
    unsigned __int64 Allocate(unsigned __int64 auiSize, T*& arpString);
};

// src: PC_PDB_2019 0x140043110
// @f4-second-body 0x140043110
template <class T, int N>
unsigned __int64 DynamicMemoryManagementPol<T, N>::Allocate(unsigned __int64 auiSize, T*& arpString)
{
    if (auiSize > static_cast<unsigned __int64>(N))
        auiSize = static_cast<unsigned __int64>(N);
    arpString = static_cast<T*>(MemoryManager::Instance().Allocate(auiSize, 0, false));
    return arpString ? auiSize : 0;
}

// src: PC_PDB_2019 (BSStringT<T,N,Policy>: text, length and capacity; 0xFFFF in the length means "count it")
template <class T, int N, template <class, int> class Policy>
class BSStringT : public Policy<T, N>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT()
    {
        if (pString)
            MemoryManager::Instance().Deallocate(pString, false);
    }

    bool Set(const T* apString, unsigned __int64 auiMaxLen = 0);
    BSStringT& operator+=(const T* apString);

    // src: PC_PDB_2019 (BSStringT::QLength: 0xFFFF means the text is longer and is counted)
    unsigned int QLength() const { return sLen == 0xFFFF ? static_cast<unsigned int>(strlen(pString)) : sLen; }

    // src: reasoned name (the empty text when no buffer is allocated)
    operator const T*() const { return pString ? pString : DAT_142c4bb83; }

    T* pString;                // 0x0
    unsigned short sLen;       // 0x8
    unsigned short sMaxLen;    // 0xA
};

// src: PC_PDB_2019 0x140044040 (the parameters apString and auiMaxLen)
// @f4-second-body 0x140044040
template <class T, int N, template <class, int> class Policy>
bool BSStringT<T, N, Policy>::Set(const T* apString, unsigned __int64 auiMaxLen)
{
    unsigned __int64 uiLength = apString ? strlen(apString) : 0;
    // Q14: the zero test first, as the kept copy lays the two blocks out (a ternary or the other order moves them)
    if (!auiMaxLen)
        auiMaxLen = uiLength + 1;
    else
        ++auiMaxLen;
    T* pOldString = pString;
    if (auiMaxLen > sMaxLen)
    {
        const unsigned __int64 uiAllocated = this->Allocate(auiMaxLen, pString);
        sMaxLen = static_cast<unsigned short>(uiAllocated <= 0xFFFF ? uiAllocated : 0xFFFF);
        if (sMaxLen < auiMaxLen)
            auiMaxLen = sMaxLen;
    }
    if (auiMaxLen <= uiLength)
        uiLength = auiMaxLen - 1;
    if (pString)
    {
        if (apString)
        {
            if (sMaxLen >= 1)
            {
                const unsigned __int64 uiDestSize = sMaxLen < uiLength ? sMaxLen : uiLength;
                if (apString + uiLength > pString && pString + uiDestSize > apString)
                    memmove_s(pString, uiDestSize, apString, uiLength);
                else
                    memcpy_s(pString, uiDestSize, apString, uiLength);
                pString[uiLength] = 0;
                sLen = static_cast<unsigned short>(uiLength <= 0xFFFF ? uiLength : 0xFFFF);
            }
            else
            {
                sLen = 0;
            }
        }
        else if (auiMaxLen)
        {
            *pString = 0;
            sLen = 0;
        }
        else
        {
            pString = 0;
            sLen = 0;
            sMaxLen = 0;
        }
        if (pOldString != pString && pOldString)
            MemoryManager::Instance().Deallocate(pOldString, false);
    }
    return uiLength != 0;
}

// src: PC_PDB_2019 0x14006e150
// @f4-second-body 0x14006e150
template <class T, int N, template <class, int> class Policy>
BSStringT<T, N, Policy>& BSStringT<T, N, Policy>::operator+=(const T* apString)
{
    if (apString)
    {
        unsigned __int64 uiCount = strlen(apString);
        unsigned __int64 uiNewLength = QLength() + uiCount;
        if (uiNewLength >= sMaxLen)
        {
            Set(pString, uiNewLength);
            const unsigned __int64 uiMax = static_cast<unsigned __int64>(sMaxLen) - 1;
            uiNewLength = uiNewLength < uiMax ? uiNewLength : uiMax;
            uiCount = uiNewLength - QLength();
        }
        if (pString)
        {
            // Q14: the length kept as QLength's 32-bit value and the free space widened before the subtraction (kept copy)
            const unsigned int uiLength = QLength();
            T* pDest = pString + uiLength;
            const unsigned __int64 uiSpace = static_cast<unsigned __int64>(sMaxLen) - uiLength;
            const unsigned __int64 uiDestSize = uiSpace < uiCount ? uiSpace : uiCount;
            // the kept copy's overlap test ends the destination at pString + uiDestSize, not pDest + uiDestSize
            if (apString + uiCount > pDest && pString + uiDestSize > apString)
                memmove_s(pDest, uiDestSize, apString, uiCount);
            else
                memcpy_s(pDest, uiDestSize, apString, uiCount);
            pString[uiNewLength] = 0;
            sLen = static_cast<unsigned short>(uiNewLength <= 0xFFFF ? uiNewLength : 0xFFFF);
        }
        else
        {
            Set(apString);
        }
    }
    return *this;
}

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: Gamebryo NiTexture (reference counted through NiRefObject; nothing else is used here)
class NiTexture : public NiRefObject
{
};

// src: Gamebryo NiTFlags (the flag word with its bit setter)
template <class T, class O>
class NiTFlags
{
public:
    void SetBit(bool bVal, T uMask)
    {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }

    T m_uFlags;
};

// src: PC_PDB_2019 NiAVObject (m_uFlags at 0x108)
class NiAVObject : public NiRefObject
{
public:
    // src: Gamebryo NiAVObject (DISPLAY_OBJECT_MASK)
    enum { DISPLAY_OBJECT_MASK = 0x20 };

    void SetDisplayObject(bool bDisplay) { m_uFlags.SetBit(bDisplay, DISPLAY_OBJECT_MASK); }

    unsigned char pad10[0x108 - 0x10];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;   // 0x108
};

// src: modding community (BSSkyShaderProperty: its base texture at 0x80)
class BSSkyShaderProperty : public NiRefObject
{
public:
    void SetTexture(unsigned int auiIndex, NiTexture* apTexture);

    unsigned char pad10[0x80 - 0x10];
    NiPointer<NiTexture> spBaseTexture;   // 0x80
};

// src: PC_PDB_2019 BSGeometry (spProperties at 0x130; [1] is the shader property)
class BSGeometry : public NiAVObject
{
public:
    BSSkyShaderProperty* GetShaderProperty() const { return static_cast<BSSkyShaderProperty*>(static_cast<NiRefObject*>(spProperties[1])); }

    unsigned char pad110[0x130 - 0x110];
    NiPointer<NiRefObject> spProperties[2];   // 0x130
};

class TESWeather;
class TESRegion;
class Atmosphere;

// src: modding community (TESTexture: a texture name with its default folder)
class TESTexture : public BaseFormComponent
{
public:
    virtual unsigned int GetMaxAllowedSize();                // slot 7 (+0x38)
    virtual const char* GetAsNormalFile(BSString& arName) const;   // slot 8 (+0x40)
    virtual const char* GetDefaultPath() const;              // slot 9 (+0x48)

    BSFixedString textureName;   // 0x8
};

// src: modding community (TESModel: GetModel is its first new slot)
class TESModel : public BaseFormComponent
{
public:
    virtual const char* GetModel() const;   // slot 7 (+0x38)

    BSFixedString cModel;   // 0x8
    unsigned char pad10[0x30 - 0x10];
};

// src: modding community (TESClimate: night sky model at 0x20, sun and glare textures at 0x60)
class TESClimate : public TESForm
{
public:
    TESModel mNightSky;             // 0x20
    unsigned char weatherList[0x10];
    TESTexture txSkyObjects[2];     // 0x60: the sun, the sun glare
};

// src: PC_PDB_2019 Clouds
class Clouds
{
public:
    void SetBaseTexturesFromWeather(const TESWeather& arWeather);
};

class Stars
{
public:
    void LoadGeometry(const char* apModel);
};

// src: modding community (Moon: the meshes at 0x28 and 0x30, the texture update state at 0xd0)
class Moon
{
public:
    enum UpdateStatus { US_NONE, US_UPDATE, US_INITIALIZE };

    unsigned char skyObject[0x28];
    BSGeometry* spMoonMesh;      // 0x28
    BSGeometry* spShadowMesh;    // 0x30
    unsigned char pad38[0xd0 - 0x38];
    UpdateStatus eUpdateMoonTexture;   // 0xd0
};

// src: modding community (Sun: billboard nodes at 0x10 and 0x18, base and glare meshes at 0x20 and 0x30)
class Sun
{
public:
    unsigned char skyObject[0x10];
    NiAVObject* spSunBaseNode;    // 0x10
    NiAVObject* spSunGlareNode;   // 0x18
    BSGeometry* spSunBase;        // 0x20
    BSGeometry* spSunQuery;       // 0x28
    BSGeometry* spSunGlare;       // 0x30
};

// src: PC_PDB_2019 Sky (fields at their PDB offsets)
class Sky
{
public:
    virtual ~Sky();

    void ReloadAllTextures();

    void* spRoot;                      // 0x08 NiPointer<BSMultiBoundNode>
    void* spMoonsRoot;                 // 0x10 NiPointer<NiNode>
    void* spAuroraRoot;                // 0x18 NiPointer<NiNode>
    void* hAurora3d;                   // 0x20 BSResource handle
    void* pExtLightingOverride;        // 0x28 BGSLightingTemplate*
    unsigned int hCurrentRoom;         // 0x30 BSPointerHandle<TESObjectREFR>
    unsigned int hPreviousRoom;        // 0x34
    float fLightingTransition;         // 0x38
    float fLightingTransitionTimer;    // 0x3c
    TESClimate* pCurrentClimate;   // 0x40
    TESWeather* pCurrentWeather;   // 0x48
    TESWeather* pLastWeather;      // 0x50
    TESWeather* pDefaultWeather;   // 0x58
    TESWeather* pOverrideWeather;  // 0x60
    TESRegion* pCurrentRegion;     // 0x68
    Atmosphere* pAtmosphere;       // 0x70
    Stars* pStars;                 // 0x78
    Sun* pSun;                     // 0x80
    Clouds* pClouds;               // 0x88
    Moon* pMasser;                 // 0x90
    Moon* pSecunda;                // 0x98
};

// src: reasoned (the save/load manager: only its global flag word at 0x360 is read; bit 1 is tested)
class BGSSaveLoadGame
{
public:
    unsigned char pad00[0x360];
    unsigned int iGlobalFlags;   // 0x360
};
extern BGSSaveLoadGame* pSaveLoadGame;

class BSShaderManager
{
public:
    static void GetTexture(const char* apName, bool abDemand, NiPointer<NiTexture>& arspTexture, bool abForceSRGB, bool abSearch, bool abLoad);
};

extern const char DAT_142cbf908[];   // the moons' shadow texture name

// src: PC_PDB_2019 0x140654220
void Sky::ReloadAllTextures()
{
    MemoryContextScope kContext(90);

    if (pClouds && !static_cast<bool>((pSaveLoadGame->iGlobalFlags >> 1) & 1))
    {
        // Q14: the last weather, else the current one, chosen in the condition (a ternary lays the tests out differently)
        TESWeather* pWeather = pLastWeather;
        if (pWeather || (pWeather = pCurrentWeather) != 0)
            pClouds->SetBaseTexturesFromWeather(*pWeather);
    }

    if (pMasser)
    {
        BSSkyShaderProperty* pProperty = pMasser->spShadowMesh->GetShaderProperty();
        NiPointer<NiTexture> spTex;
        BSShaderManager::GetTexture(DAT_142cbf908, true, spTex, false, true, false);
        NiTexture* pTexture = spTex;   // Q14: read once; the game tests the same value for the property and the flag
        if (pTexture)
            pProperty->spBaseTexture = pTexture;
        pMasser->spShadowMesh->SetDisplayObject(pTexture != 0);
        pMasser->eUpdateMoonTexture = Moon::US_INITIALIZE;
    }

    if (pSecunda)
    {
        BSSkyShaderProperty* pProperty = pSecunda->spShadowMesh->GetShaderProperty();
        NiPointer<NiTexture> spTex;
        BSShaderManager::GetTexture(DAT_142cbf908, true, spTex, false, true, false);
        NiTexture* pTexture = spTex;   // Q14: as for Masser
        if (pTexture)
            pProperty->spBaseTexture = pTexture;
        pSecunda->spShadowMesh->SetDisplayObject(pTexture != 0);
        pSecunda->eUpdateMoonTexture = Moon::US_INITIALIZE;
    }

    if (pSun && pCurrentClimate)
    {
        BSSkyShaderProperty* pProperty = pSun->spSunBase->GetShaderProperty();
        BSString strfilename;
        NiPointer<NiTexture> spTex;
        NiTexture* pTexture = spTex;
        TESTexture* pSkyTexture = &pCurrentClimate->txSkyObjects[0];
        if (pSkyTexture && pSkyTexture->textureName.QLength())
        {
            strfilename.Set(pSkyTexture->GetDefaultPath());
            strfilename += pSkyTexture->textureName.QString();
            BSShaderManager::GetTexture(strfilename, true, spTex, false, true, false);
            pTexture = spTex;
            if (pTexture)
                pProperty->SetTexture(0, pTexture);
        }
        pSun->spSunBaseNode->SetDisplayObject(pTexture != 0);

        pProperty = pSun->spSunGlare->GetShaderProperty();
        pSkyTexture = &pCurrentClimate->txSkyObjects[1];
        if (pSkyTexture && pSkyTexture->textureName.QLength())
        {
            strfilename.Set(pSkyTexture->GetDefaultPath());
            strfilename += pSkyTexture->textureName.QString();
            NiPointer<NiTexture> spTex2;
            BSShaderManager::GetTexture(strfilename, true, spTex2, false, true, false);
            // Q14: the glare texture in its own local, handed on to pTexture after SetTexture (assigning pTexture
            // first lets the compiler give it the load's register and rotates three callee-saved registers)
            NiTexture* pGlareTexture = spTex2;
            if (pGlareTexture)
                pProperty->SetTexture(0, pGlareTexture);
            pTexture = pGlareTexture;
        }
        pSun->spSunGlareNode->SetDisplayObject(pTexture != 0);
    }

    if (pStars && pCurrentClimate)
        pStars->LoadGeometry(pCurrentClimate->mNightSky.GetModel());
}
}   // namespace f4m_140654220

// @f4 0x140654670
// Sky::Preload   sky.cpp:3352
namespace f4m_140654680 {
class TESObjectCELL;
class NiPoint3;
class TESWeather;
class TESClimate;

class TESForm {
public:
    static TESForm* GetFormByNumericID(unsigned int id);
};

class TESRegion {
public:
    TESWeather* SelectWeather() const;
};

class TESWeatherList {
public:
    TESWeather* GetRandomWeather();
};

class Clouds {
public:
    void SetBaseTexturesFromWeather(const TESWeather& weather);
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

struct RegionArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;

    RegionArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&elements);
    }

    ~RegionArray() {
        if (allocator.data) {
            allocator.Deallocate();
            elements.size = 0;
        }
        BSTArrayBase_dtor(&elements);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

class PlayerRegionState {
public:
    struct Data {
        RegionArray regions;
        RegionArray regionalSounds;
        TESRegion* weatherRegion;
        TESRegion* musicRegion;
        float weatherBlend;
        float regionWeight;
        bool hasWeather;
        bool hasMusic;

        Data() : weatherRegion(0), musicRegion(0), weatherBlend(0), hasWeather(false), hasMusic(false) {}
    };

    static void DetermineRegionStateFromLocation(TESObjectCELL& cell, const NiPoint3& location, Data& result);
};

class Sky {
public:
    void Preload(TESObjectCELL* apCell, const NiPoint3& arLoc);
    void InitMoons();
    void ReloadAllTextures();

private:
    void* vtable;
    void* spRoot;
    void* spMoonsRoot;
    void* spAuroraRoot;
    void* hAurora3d;
    void* pExtLightingOverride;
    unsigned hCurrentRoom;
    unsigned hPreviousRoom;
    float fLightingTransition;
    float fLightingTransitionTimer;
    TESClimate* pCurrentClimate;
    TESWeather* pCurrentWeather;
    TESWeather* pLastWeather;
    TESWeather* pDefaultWeather;
    TESWeather* pOverrideWeather;
    TESRegion* pCurrentRegion;
    void* pAtmosphere;
    void* pStars;
    void* pSun;
    Clouds* pClouds;
};

// src: PC_PDB_2019 0x140654680
void Sky::Preload(TESObjectCELL* apCell, const NiPoint3& arLoc) {
    if (pClouds && !pCurrentWeather) {
        TESWeather* weather = pOverrideWeather;
        if (!weather) {
            if (apCell) {
                PlayerRegionState::Data regionData;
                PlayerRegionState::DetermineRegionStateFromLocation(*apCell, arLoc, regionData);
                if (regionData.weatherRegion)
                    weather = regionData.weatherRegion->SelectWeather();
            }
            if (!weather && pCurrentClimate) {
                if (!pDefaultWeather) {
                    TESWeatherList* weatherList = reinterpret_cast<TESWeatherList*>(
                        reinterpret_cast<char*>(pCurrentClimate) + 0x50);
                    pDefaultWeather = weatherList->GetRandomWeather();
                    if (!pDefaultWeather)
                        pDefaultWeather = reinterpret_cast<TESWeather*>(TESForm::GetFormByNumericID(0x15e));
                }
                weather = pDefaultWeather;
            }
        }
        if (weather)
            pClouds->SetBaseTexturesFromWeather(*weather);
    }
    InitMoons();
    ReloadAllTextures();
}
}   // namespace f4m_140654680

// @f4 0x140655d30
// Sky::AddSkyStaticReference   sky.cpp:4308
namespace f4m_140655d40 {
// Handle resolver adapted from SW2 clm_e297a135935045c1992f and Library L0582 (measured, proposed).

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public: unsigned char unknown30[176]; TESForm* pBaseObject;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef T Object;
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


template<class Interface> class BSPointerHandleSmartPointer : public NiPointer<typename Interface::Object> {
public:
    typedef typename Interface::Object Object;
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<Object, BSUntypedPointerHandle<21,5> >& handle) {
        Interface::GetSmartPointer(handle, *this);
    }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > ObjectRefHandle;
class BGSStoryEvent {
public:
    unsigned int uiID,uiIndex;
    unsigned __int64 MemberArray[6];
    ObjectRefHandle QRef(unsigned int) const;
};
template<class A,class B> struct BSTTuple { A first; B second; };
template<class T,class Allocator> class BSTArray : public Allocator,public BSTArrayBase { public: template<class A> unsigned int Add(A aP0); T& operator[](unsigned int index){return static_cast<T*>(data)[index];} };
class Sky {
    unsigned char unknown00[916];
public:
    unsigned int uiFlags;
    unsigned char unknown398[208];
    class SkyStaticRefData {public: BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned char> Data;};
    BSTArray<SkyStaticRefData,BSTArrayHeapAllocator> SkyStaticRefDataA;
    bool UpdateSkyStaticReference(SkyStaticRefData&);
    void AddSkyStaticReference(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > ahRef);
};
// src: PC_PDB_2019 0x140655d40
void Sky::AddSkyStaticReference(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > ahRef) {
    NiPointer<TESObjectREFR> reference;
    BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer(ahRef,reference);
    if(reference && reference->pBaseObject->cFormType==0x24) {
        const unsigned int index=SkyStaticRefDataA.Add(ahRef);
        const bool previous=(uiFlags>>22)&1;
        uiFlags&=~0x400000u;
        UpdateSkyStaticReference(SkyStaticRefDataA[index]);
        if(previous) uiFlags|=0x400000u; else uiFlags&=~0x400000u;
    }
}
}   // namespace f4m_140655d40

// @f4 0x1406583f0
// Sky::GetPreviousRoomLightingTemplate   sky.h:216
namespace f4m_140658400 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

class TESObjectCELL;
class TESBoundObject;
class ExtraDataList;
class BGSInventoryList;
struct LOADED_REF_DATA;

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
template <class T>
struct Unknown140658400Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>
template <class T>
class Unknown140658400SmartPointer {
public:
    T* operator->() const { return pObj; }
    operator T*() const { return pObj; }

    T* pObj;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // event sinks and interfaces
    const void* const* activeGraphSinkVtable;
    const void* const* animationGraphSinkVtable;
    const void* const* inventoryListSinkVtable;
    const void* const* animationGraphHolderVtable;
    const void* const* keywordFormBaseVtable;
    const void* const* actorValueOwnerVtable;
    // BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
    BSSpinLock actorValueSourceLock;
    Unknown140658400Array<void*> actorValueSinks;
    Unknown140658400Array<void*> actorValuePendingRegisters;
    Unknown140658400Array<void*> actorValuePendingUnregisters;
    int8_t actorValueNotifying;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    Unknown140658400SmartPointer<ExtraDataList> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle gives nothing and a stale one is cleared.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

class BGSLightingTemplate;
class BSMultiBoundNode;
class NiNode;

// A reference's extra data.  src: PC_PDB_2019 ExtraDataList
class ExtraDataList {
public:
    // src: f4decomp_symbols.json (ExtraDataList::GetRoomLightingTemplate)
    BGSLightingTemplate* GetRoomLightingTemplate() const;
};

// The sky.  src: PC_PDB_2019 Sky (first fields)
class Sky {
public:
    virtual ~Sky();

protected:
    BGSLightingTemplate* GetPreviousRoomLightingTemplate() const;

public:
    NiPointer<BSMultiBoundNode> spRoot;
    NiPointer<NiNode> spMoonsRoot;
    NiPointer<NiNode> spAuroraRoot;
    // BSResource::RHandleType<...> hAurora3d
    void* hAurora3d;
    BGSLightingTemplate* pExtLightingOverride;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCurrentRoom;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPreviousRoom;
};

// Returns the lighting template of the room the player was in before, if any.
// src: PC_PDB_2019 0x140658400
BGSLightingTemplate* Sky::GetPreviousRoomLightingTemplate() const
{
    NiPointer<TESObjectREFR> spPreviousRoom;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hPreviousRoom, spPreviousRoom);
    if (spPreviousRoom) {
        return spPreviousRoom->spExtraList->GetRoomLightingTemplate();
    }
    return nullptr;
}
}   // namespace f4m_140658400

// @f4 0x1429da750
// `dynamic initializer for 'bFogEnabled''   sky.cpp:138
namespace f4m_1429da760 {
// src: PC_PDB_2019 0x1429da760: bFogEnabled. One definition, two functions: its dynamic initializer 0x1429da760 and its atexit
// destructor 0x142b70bd0.
SettingT<INISettingCollection> bFogEnabled("bFogEnabled:Weather", true);
}   // namespace f4m_1429da760

// @f4 0x1429da7b0
// `dynamic initializer for 'bPrecipitation''   sky.cpp:137
namespace f4m_1429da7c0 {
// src: PC_PDB_2019 0x1429da7c0: bPrecipitation. One definition, two functions: its dynamic initializer 0x1429da7c0 and its atexit
// destructor 0x142b70c10.
SettingT<INISettingCollection> bPrecipitation("bPrecipitation:Weather", true);
}   // namespace f4m_1429da7c0

// @f4 0x1429da870
// `dynamic initializer for 'fAuroraFadeIn''   sky.cpp:132
namespace f4m_1429da880 {
// src: PC_PDB_2019 0x1429da880: fAuroraFadeIn. One definition, two functions: its dynamic initializer 0x1429da880 and its atexit
// destructor 0x142b70c90.
SettingT<GameSettingCollection> fAuroraFadeIn("fAutoraFadeIn", 20.0f);
}   // namespace f4m_1429da880

// @f4 0x1429da8e0
// `dynamic initializer for 'fAuroraFadeInStart''   sky.cpp:131
namespace f4m_1429da8f0 {
// src: PC_PDB_2019 0x1429da8f0: fAuroraFadeInStart. One definition, two functions: its dynamic initializer 0x1429da8f0 and its atexit
// destructor 0x142b70cd0.
SettingT<GameSettingCollection> fAuroraFadeInStart("fAuroraFadeInStart", 19.5f);
}   // namespace f4m_1429da8f0

// @f4 0x1429da950
// `dynamic initializer for 'fAuroraFadeOut''   sky.cpp:134
namespace f4m_1429da960 {
// src: PC_PDB_2019 0x1429da960: fAuroraFadeOut. One definition, two functions: its dynamic initializer 0x1429da960 and its atexit
// destructor 0x142b70d10.
SettingT<GameSettingCollection> fAuroraFadeOut("fAutoraFadeOut", 5.5f);
}   // namespace f4m_1429da960

// @f4 0x1429daa70
// `dynamic initializer for 'fLightingTransitionDuration''   sky.cpp:128
namespace f4m_1429daa80 {
// src: PC_PDB_2019 0x1429daa80: fLightingTransitionDuration. One definition, two functions: its dynamic initializer 0x1429daa80 and its atexit
// destructor 0x142b70d90.
SettingT<GameSettingCollection> fLightingTransitionDuration("fRoomLightingTransitionDuration", 3.0f);
}   // namespace f4m_1429daa80

// @f4 0x1429daae0
// `dynamic initializer for 'fMasserAngleFadeEnd''   sky.cpp:95
namespace f4m_1429daaf0 {
// src: PC_PDB_2019 0x1429daaf0: fMasserAngleFadeEnd. One definition, two functions: its dynamic initializer 0x1429daaf0 and its atexit
// destructor 0x142b70dd0.
SettingT<GameSettingCollection> fMasserAngleFadeEnd("fMasserAngleFadeEnd", 10.0f);
}   // namespace f4m_1429daaf0

// @f4 0x1429dabc0
// `dynamic initializer for 'fMasserAngleShadowEarlyFade''   sky.cpp:96
namespace f4m_1429dabd0 {
// src: PC_PDB_2019 0x1429dabd0: fMasserAngleShadowEarlyFade. One definition, two functions: its dynamic initializer 0x1429dabd0 and its atexit
// destructor 0x142b70e50.
SettingT<GameSettingCollection> fMasserAngleShadowEarlyFade("fMasserAngleShadowEarlyFade", 0.5f);
}   // namespace f4m_1429dabd0

// @f4 0x1429dac30
// `dynamic initializer for 'fMasserSpeed''   sky.cpp:97
namespace f4m_1429dac40 {
// src: PC_PDB_2019 0x1429dac40: fMasserSpeed. One definition, two functions: its dynamic initializer 0x1429dac40 and its atexit
// destructor 0x142b70e90.
SettingT<GameSettingCollection> fMasserSpeed("fMasserSpeed", 0.25f);
}   // namespace f4m_1429dac40

// @f4 0x1429daca0
// `dynamic initializer for 'fMasserZOffset''   sky.cpp:98
namespace f4m_1429dacb0 {
// src: PC_PDB_2019 0x1429dacb0: fMasserZOffset. One definition, two functions: its dynamic initializer 0x1429dacb0 and its atexit
// destructor 0x142b70ed0.
SettingT<GameSettingCollection> fMasserZOffset("fMasserZOffset", 35.0f);
}   // namespace f4m_1429dacb0

// @f4 0x1429dad30
// `dynamic initializer for 'fSecondsBetweenWindowUpdate''   sky.cpp:119
namespace f4m_1429dad40 {
// src: PC_PDB_2019 0x1429dad40: fSecondsBetweenWindowUpdate. One definition, two functions: its dynamic initializer 0x1429dad40 and its atexit
// destructor 0x142b70f10.
SettingT<GameSettingCollection> fSecondsBetweenWindowUpdate("fSecondsBetweenWindowUpdate", 10.0f);
}   // namespace f4m_1429dad40

// @f4 0x1429dada0
// `dynamic initializer for 'fSecundaAngleFadeEnd''   sky.cpp:102
namespace f4m_1429dadb0 {
// src: PC_PDB_2019 0x1429dadb0: fSecundaAngleFadeEnd. One definition, two functions: its dynamic initializer 0x1429dadb0 and its atexit
// destructor 0x142b70f50.
SettingT<GameSettingCollection> fSecundaAngleFadeEnd("fSecundaAngleFadeEnd", 10.0f);
}   // namespace f4m_1429dadb0

// @f4 0x1429dae10
// `dynamic initializer for 'fSecundaAngleFadeStart''   sky.cpp:101
namespace f4m_1429dae20 {
// src: PC_PDB_2019 0x1429dae20: fSecundaAngleFadeStart. One definition, two functions: its dynamic initializer 0x1429dae20 and its atexit
// destructor 0x142b70f90.
SettingT<GameSettingCollection> fSecundaAngleFadeStart("fSecundaAngleFadeStart", 5.0f);
}   // namespace f4m_1429dae20

// @f4 0x1429dae80
// `dynamic initializer for 'fSecundaAngleShadowEarlyFade''   sky.cpp:103
namespace f4m_1429dae90 {
// src: PC_PDB_2019 0x1429dae90: fSecundaAngleShadowEarlyFade. One definition, two functions: its dynamic initializer 0x1429dae90 and its atexit
// destructor 0x142b70fd0.
SettingT<GameSettingCollection> fSecundaAngleShadowEarlyFade("fSecundaAngleShadowEarlyFade", 0.5f);
}   // namespace f4m_1429dae90

// @f4 0x1429daef0
// `dynamic initializer for 'fSecundaSpeed''   sky.cpp:104
namespace f4m_1429daf00 {
// src: PC_PDB_2019 0x1429daf00: fSecundaSpeed. One definition, two functions: its dynamic initializer 0x1429daf00 and its atexit
// destructor 0x142b71010.
SettingT<GameSettingCollection> fSecundaSpeed("fSecundaSpeed", 0.3f);
}   // namespace f4m_1429daf00

// @f4 0x1429dafd0
// `dynamic initializer for 'fSkyStaticFadeLength''   sky.cpp:140
namespace f4m_1429dafe0 {
// src: PC_PDB_2019 0x1429dafe0: fSkyStaticFadeLength. One definition, two functions: its dynamic initializer 0x1429dafe0 and its atexit
// destructor 0x142b71090.
SettingT<INISettingCollection> fSkyStaticFadeLength("fSkyStaticFadeLength:Weather", 1000.0f);
}   // namespace f4m_1429dafe0

// @f4 0x1429db0f0
// `dynamic initializer for 'fUnderwaterFullDepth''   sky.cpp:122
namespace f4m_1429db100 {
// src: PC_PDB_2019 0x1429db100: fUnderwaterFullDepth. One definition, two functions: its dynamic initializer 0x1429db100 and its atexit
// destructor 0x142b71110.
SettingT<GameSettingCollection> fUnderwaterFullDepth("fUnderwaterFullDepth", 1000.0f);
}   // namespace f4m_1429db100

// @f4 0x1429db160
// `dynamic initializer for 'fWeatherDurationMax''   sky.cpp:2526
namespace f4m_1429db170 {
// src: PC_PDB_2019 0x1429db170: fWeatherDurationMax. One definition, two functions: its dynamic initializer 0x1429db170 and its atexit
// destructor 0x142b71150.
SettingT<GameSettingCollection> fWeatherDurationMax("fWeatherDurationMax", 23.0f);
}   // namespace f4m_1429db170

// @f4 0x1429db1d0
// `dynamic initializer for 'fWeatherDurationMin''   sky.cpp:2525
namespace f4m_1429db1e0 {
// src: PC_PDB_2019 0x1429db1e0: fWeatherDurationMin. One definition, two functions: its dynamic initializer 0x1429db1e0 and its atexit
// destructor 0x142b71190.
SettingT<GameSettingCollection> fWeatherDurationMin("fWeatherDurationMin", 1.0f);
}   // namespace f4m_1429db1e0

// @f4 0x1429db240
// `dynamic initializer for 'fWeatherFlashAmbient''   sky.cpp:116
namespace f4m_1429db250 {
// src: PC_PDB_2019 0x1429db250: fWeatherFlashAmbient. One definition, two functions: its dynamic initializer 0x1429db250 and its atexit
// destructor 0x142b711d0.
SettingT<GameSettingCollection> fWeatherFlashAmbient("fWeatherFlashAmbient", 0.3f);
}   // namespace f4m_1429db250

// @f4 0x1429db2b0
// `dynamic initializer for 'fWeatherFlashDirectional''   sky.cpp:115
namespace f4m_1429db2c0 {
// src: PC_PDB_2019 0x1429db2c0: fWeatherFlashDirectional. One definition, two functions: its dynamic initializer 0x1429db2c0 and its atexit
// destructor 0x142b71210.
SettingT<GameSettingCollection> fWeatherFlashDirectional("fWeatherFlashDirectional", 1.0f);
}   // namespace f4m_1429db2c0

// @f4 0x1429db320
// `dynamic initializer for 'fWeatherFlashDuration''   sky.cpp:114
namespace f4m_1429db330 {
// src: PC_PDB_2019 0x1429db330: fWeatherFlashDuration. One definition, two functions: its dynamic initializer 0x1429db330 and its atexit
// destructor 0x142b71250.
SettingT<GameSettingCollection> fWeatherFlashDuration("fWeatherFlashDuration", 0.25f);
}   // namespace f4m_1429db330

// @f4 0x1429db390
// `dynamic initializer for 'fWeatherTransAccel''   sky.cpp:111
namespace f4m_1429db3a0 {
// src: PC_PDB_2019 0x1429db3a0: fWeatherTransAccel. One definition, two functions: its dynamic initializer 0x1429db3a0 and its atexit
// destructor 0x142b71290.
SettingT<GameSettingCollection> fWeatherTransAccel("fWeatherTransAccel", 4.0f);
}   // namespace f4m_1429db3a0

// @f4 0x1429db400
// `dynamic initializer for 'fWeatherTransMax''   sky.cpp:109
namespace f4m_1429db410 {
// src: PC_PDB_2019 0x1429db410: fWeatherTransMax. One definition, two functions: its dynamic initializer 0x1429db410 and its atexit
// destructor 0x142b712d0.
SettingT<GameSettingCollection> fWeatherTransMax("fWeatherTransMax", 1.0f);
}   // namespace f4m_1429db410

// @f4 0x1429db470
// `dynamic initializer for 'fWeatherTransMin''   sky.cpp:110
namespace f4m_1429db480 {
// src: PC_PDB_2019 0x1429db480: fWeatherTransMin. One definition, two functions: its dynamic initializer 0x1429db480 and its atexit
// destructor 0x142b71310.
SettingT<GameSettingCollection> fWeatherTransMin("fWeatherTransMin", 0.01f);
}   // namespace f4m_1429db480

// @f4 0x1429db4e0
// `dynamic initializer for 'fWindHighestFrequency''   sky.cpp:154
namespace f4m_1429db4f0 {
// src: PC_PDB_2019 0x1429db4f0: fWindHighestFrequency. One definition, two functions: its dynamic initializer 0x1429db4f0 and its atexit
// destructor 0x142b71350.
SettingT<INISettingCollection> fWindHighestFrequency("fWindHighestFrequency:Weather", 4.0f);
}   // namespace f4m_1429db4f0

// @f4 0x1429db550
// `dynamic initializer for 'fWindInteriorCellSpeed''   sky.cpp:157
namespace f4m_1429db560 {
// src: PC_PDB_2019 0x1429db560: fWindInteriorCellSpeed. One definition, two functions: its dynamic initializer 0x1429db560 and its atexit
// destructor 0x142b71390.
SettingT<INISettingCollection> fWindInteriorCellSpeed("fWindInteriorCellSpeed:Weather", 0.1f);
}   // namespace f4m_1429db560

// @f4 0x1429db5c0
// `dynamic initializer for 'fWindInteriorCellTurbulence''   sky.cpp:158
namespace f4m_1429db5d0 {
// src: PC_PDB_2019 0x1429db5d0: fWindInteriorCellTurbulence. One definition, two functions: its dynamic initializer 0x1429db5d0 and its atexit
// destructor 0x142b713d0.
SettingT<INISettingCollection> fWindInteriorCellTurbulence("fWindInteriorCellTurbulence:Weather", 0.1f);
}   // namespace f4m_1429db5d0

// @f4 0x1429db630
// `dynamic initializer for 'fWindLowestFrequency''   sky.cpp:153
namespace f4m_1429db640 {
// src: PC_PDB_2019 0x1429db640: fWindLowestFrequency. One definition, two functions: its dynamic initializer 0x1429db640 and its atexit
// destructor 0x142b71410.
SettingT<INISettingCollection> fWindLowestFrequency("fWindLowestFrequency:Weather", 0.5f);
}   // namespace f4m_1429db640

// @f4 0x1429db6a0
// `dynamic initializer for 'fWindSpeedHighestHighMultiplier''   sky.cpp:155
namespace f4m_1429db6b0 {
// src: PC_PDB_2019 0x1429db6b0: fWindSpeedHighestHighMultiplier. One definition, two functions: its dynamic initializer 0x1429db6b0 and its atexit
// destructor 0x142b71450.
SettingT<INISettingCollection> fWindSpeedHighestHighMultiplier("fWindSpeedHighestHighMultiplier:Weather", 1.5f);
}   // namespace f4m_1429db6b0

// @f4 0x1429db710
// `dynamic initializer for 'fWindSpeedLowestLowMultiplier''   sky.cpp:156
namespace f4m_1429db720 {
// src: PC_PDB_2019 0x1429db720: fWindSpeedLowestLowMultiplier. One definition, two functions: its dynamic initializer 0x1429db720 and its atexit
// destructor 0x142b71490.
SettingT<INISettingCollection> fWindSpeedLowestLowMultiplier("fWindSpeedLowestLowMultiplier:Weather", 0.0f);
}   // namespace f4m_1429db720

// @f4 0x1429db780
// `dynamic initializer for 'iMasserSize''   sky.cpp:99
namespace f4m_1429db790 {
// src: PC_PDB_2019 0x1429db790: iMasserSize. One definition, two functions: its dynamic initializer 0x1429db790 and its atexit
// destructor 0x142b714d0.
SettingT<GameSettingCollection> iMasserSize("iMasserSize", 94);
}   // namespace f4m_1429db790

// @f4 0x1429db7e0
// `dynamic initializer for 'iSecundaSize''   sky.cpp:106
namespace f4m_1429db7f0 {
// src: PC_PDB_2019 0x1429db7f0: iSecundaSize. One definition, two functions: its dynamic initializer 0x1429db7f0 and its atexit
// destructor 0x142b71510.
SettingT<GameSettingCollection> iSecundaSize("iSecundaSize", 40);
}   // namespace f4m_1429db7f0

// @f4 0x142b70bc0
// `dynamic atexit destructor for 'bFogEnabled''
namespace f4m_142b70bd0 {
// src: PC_PDB_2019 0x1429da760: bFogEnabled. One definition, two functions: its dynamic initializer 0x1429da760 and its atexit
// destructor 0x142b70bd0.
SettingT<INISettingCollection> bFogEnabled("bFogEnabled:Weather", true);
}   // namespace f4m_142b70bd0

// @f4 0x142b70c00
// `dynamic atexit destructor for 'bPrecipitation''
namespace f4m_142b70c10 {
// src: PC_PDB_2019 0x1429da7c0: bPrecipitation. One definition, two functions: its dynamic initializer 0x1429da7c0 and its atexit
// destructor 0x142b70c10.
SettingT<INISettingCollection> bPrecipitation("bPrecipitation:Weather", true);
}   // namespace f4m_142b70c10

// @f4 0x142b70c80
// `dynamic atexit destructor for 'fAuroraFadeIn''
namespace f4m_142b70c90 {
// src: PC_PDB_2019 0x1429da880: fAuroraFadeIn. One definition, two functions: its dynamic initializer 0x1429da880 and its atexit
// destructor 0x142b70c90.
SettingT<GameSettingCollection> fAuroraFadeIn("fAutoraFadeIn", 20.0f);
}   // namespace f4m_142b70c90

// @f4 0x142b70cc0
// `dynamic atexit destructor for 'fAuroraFadeInStart''
namespace f4m_142b70cd0 {
// src: PC_PDB_2019 0x1429da8f0: fAuroraFadeInStart. One definition, two functions: its dynamic initializer 0x1429da8f0 and its atexit
// destructor 0x142b70cd0.
SettingT<GameSettingCollection> fAuroraFadeInStart("fAuroraFadeInStart", 19.5f);
}   // namespace f4m_142b70cd0

// @f4 0x142b70d00
// `dynamic atexit destructor for 'fAuroraFadeOut''
namespace f4m_142b70d10 {
// src: PC_PDB_2019 0x1429da960: fAuroraFadeOut. One definition, two functions: its dynamic initializer 0x1429da960 and its atexit
// destructor 0x142b70d10.
SettingT<GameSettingCollection> fAuroraFadeOut("fAutoraFadeOut", 5.5f);
}   // namespace f4m_142b70d10

// @f4 0x142b70d40
// `dynamic atexit destructor for 'fAuroraFadeOutStart''
namespace f4m_142b70d50 {
// src: PC_PDB_2019 0x1429da9d0: fAuroraFadeOutStart. One definition, two functions: its dynamic initializer 0x1429da9d0 and its atexit
// destructor 0x142b70d50.
SettingT<GameSettingCollection> fAuroraFadeOutStart("fAuroraFadeOutStart", 5.0f);
}   // namespace f4m_142b70d50

// @f4 0x142b70d80
// `dynamic atexit destructor for 'fLightingTransitionDuration''
namespace f4m_142b70d90 {
// src: PC_PDB_2019 0x1429daa80: fLightingTransitionDuration. One definition, two functions: its dynamic initializer 0x1429daa80 and its atexit
// destructor 0x142b70d90.
SettingT<GameSettingCollection> fLightingTransitionDuration("fRoomLightingTransitionDuration", 3.0f);
}   // namespace f4m_142b70d90

// @f4 0x142b70dc0
// `dynamic atexit destructor for 'fMasserAngleFadeEnd''
namespace f4m_142b70dd0 {
// src: PC_PDB_2019 0x1429daaf0: fMasserAngleFadeEnd. One definition, two functions: its dynamic initializer 0x1429daaf0 and its atexit
// destructor 0x142b70dd0.
SettingT<GameSettingCollection> fMasserAngleFadeEnd("fMasserAngleFadeEnd", 10.0f);
}   // namespace f4m_142b70dd0

// @f4 0x142b70e00
// `dynamic atexit destructor for 'fMasserAngleFadeStart''
namespace f4m_142b70e10 {
// src: PC_PDB_2019 0x1429dab60: fMasserAngleFadeStart. One definition, two functions: its dynamic initializer 0x1429dab60 and its atexit
// destructor 0x142b70e10.
SettingT<GameSettingCollection> fMasserAngleFadeStart("fMasserAngleFadeStart", 5.0f);
}   // namespace f4m_142b70e10

// @f4 0x142b70e40
// `dynamic atexit destructor for 'fMasserAngleShadowEarlyFade''
namespace f4m_142b70e50 {
// src: PC_PDB_2019 0x1429dabd0: fMasserAngleShadowEarlyFade. One definition, two functions: its dynamic initializer 0x1429dabd0 and its atexit
// destructor 0x142b70e50.
SettingT<GameSettingCollection> fMasserAngleShadowEarlyFade("fMasserAngleShadowEarlyFade", 0.5f);
}   // namespace f4m_142b70e50

// @f4 0x142b70e80
// `dynamic atexit destructor for 'fMasserSpeed''
namespace f4m_142b70e90 {
// src: PC_PDB_2019 0x1429dac40: fMasserSpeed. One definition, two functions: its dynamic initializer 0x1429dac40 and its atexit
// destructor 0x142b70e90.
SettingT<GameSettingCollection> fMasserSpeed("fMasserSpeed", 0.25f);
}   // namespace f4m_142b70e90

// @f4 0x142b70ec0
// `dynamic atexit destructor for 'fMasserZOffset''
namespace f4m_142b70ed0 {
// src: PC_PDB_2019 0x1429dacb0: fMasserZOffset. One definition, two functions: its dynamic initializer 0x1429dacb0 and its atexit
// destructor 0x142b70ed0.
SettingT<GameSettingCollection> fMasserZOffset("fMasserZOffset", 35.0f);
}   // namespace f4m_142b70ed0

// @f4 0x142b70f00
// `dynamic atexit destructor for 'fSecondsBetweenWindowUpdate''
namespace f4m_142b70f10 {
// src: PC_PDB_2019 0x1429dad40: fSecondsBetweenWindowUpdate. One definition, two functions: its dynamic initializer 0x1429dad40 and its atexit
// destructor 0x142b70f10.
SettingT<GameSettingCollection> fSecondsBetweenWindowUpdate("fSecondsBetweenWindowUpdate", 10.0f);
}   // namespace f4m_142b70f10

// @f4 0x142b70f40
// `dynamic atexit destructor for 'fSecundaAngleFadeEnd''
namespace f4m_142b70f50 {
// src: PC_PDB_2019 0x1429dadb0: fSecundaAngleFadeEnd. One definition, two functions: its dynamic initializer 0x1429dadb0 and its atexit
// destructor 0x142b70f50.
SettingT<GameSettingCollection> fSecundaAngleFadeEnd("fSecundaAngleFadeEnd", 10.0f);
}   // namespace f4m_142b70f50

// @f4 0x142b70f80
// `dynamic atexit destructor for 'fSecundaAngleFadeStart''
namespace f4m_142b70f90 {
// src: PC_PDB_2019 0x1429dae20: fSecundaAngleFadeStart. One definition, two functions: its dynamic initializer 0x1429dae20 and its atexit
// destructor 0x142b70f90.
SettingT<GameSettingCollection> fSecundaAngleFadeStart("fSecundaAngleFadeStart", 5.0f);
}   // namespace f4m_142b70f90

// @f4 0x142b70fc0
// `dynamic atexit destructor for 'fSecundaAngleShadowEarlyFade''
namespace f4m_142b70fd0 {
// src: PC_PDB_2019 0x1429dae90: fSecundaAngleShadowEarlyFade. One definition, two functions: its dynamic initializer 0x1429dae90 and its atexit
// destructor 0x142b70fd0.
SettingT<GameSettingCollection> fSecundaAngleShadowEarlyFade("fSecundaAngleShadowEarlyFade", 0.5f);
}   // namespace f4m_142b70fd0

// @f4 0x142b71000
// `dynamic atexit destructor for 'fSecundaSpeed''
namespace f4m_142b71010 {
// src: PC_PDB_2019 0x1429daf00: fSecundaSpeed. One definition, two functions: its dynamic initializer 0x1429daf00 and its atexit
// destructor 0x142b71010.
SettingT<GameSettingCollection> fSecundaSpeed("fSecundaSpeed", 0.3f);
}   // namespace f4m_142b71010

// @f4 0x142b71080
// `dynamic atexit destructor for 'fSkyStaticFadeLength''
namespace f4m_142b71090 {
// src: PC_PDB_2019 0x1429dafe0: fSkyStaticFadeLength. One definition, two functions: its dynamic initializer 0x1429dafe0 and its atexit
// destructor 0x142b71090.
SettingT<INISettingCollection> fSkyStaticFadeLength("fSkyStaticFadeLength:Weather", 1000.0f);
}   // namespace f4m_142b71090

// @f4 0x142b71100
// `dynamic atexit destructor for 'fUnderwaterFullDepth''
namespace f4m_142b71110 {
// src: PC_PDB_2019 0x1429db100: fUnderwaterFullDepth. One definition, two functions: its dynamic initializer 0x1429db100 and its atexit
// destructor 0x142b71110.
SettingT<GameSettingCollection> fUnderwaterFullDepth("fUnderwaterFullDepth", 1000.0f);
}   // namespace f4m_142b71110

// @f4 0x142b71140
// `dynamic atexit destructor for 'fWeatherDurationMax''
namespace f4m_142b71150 {
// src: PC_PDB_2019 0x1429db170: fWeatherDurationMax. One definition, two functions: its dynamic initializer 0x1429db170 and its atexit
// destructor 0x142b71150.
SettingT<GameSettingCollection> fWeatherDurationMax("fWeatherDurationMax", 23.0f);
}   // namespace f4m_142b71150

// @f4 0x142b71180
// `dynamic atexit destructor for 'fWeatherDurationMin''
namespace f4m_142b71190 {
// src: PC_PDB_2019 0x1429db1e0: fWeatherDurationMin. One definition, two functions: its dynamic initializer 0x1429db1e0 and its atexit
// destructor 0x142b71190.
SettingT<GameSettingCollection> fWeatherDurationMin("fWeatherDurationMin", 1.0f);
}   // namespace f4m_142b71190

// @f4 0x142b711c0
// `dynamic atexit destructor for 'fWeatherFlashAmbient''
namespace f4m_142b711d0 {
// src: PC_PDB_2019 0x1429db250: fWeatherFlashAmbient. One definition, two functions: its dynamic initializer 0x1429db250 and its atexit
// destructor 0x142b711d0.
SettingT<GameSettingCollection> fWeatherFlashAmbient("fWeatherFlashAmbient", 0.3f);
}   // namespace f4m_142b711d0

// @f4 0x142b71200
// `dynamic atexit destructor for 'fWeatherFlashDirectional''
namespace f4m_142b71210 {
// src: PC_PDB_2019 0x1429db2c0: fWeatherFlashDirectional. One definition, two functions: its dynamic initializer 0x1429db2c0 and its atexit
// destructor 0x142b71210.
SettingT<GameSettingCollection> fWeatherFlashDirectional("fWeatherFlashDirectional", 1.0f);
}   // namespace f4m_142b71210

// @f4 0x142b71240
// `dynamic atexit destructor for 'fWeatherFlashDuration''
namespace f4m_142b71250 {
// src: PC_PDB_2019 0x1429db330: fWeatherFlashDuration. One definition, two functions: its dynamic initializer 0x1429db330 and its atexit
// destructor 0x142b71250.
SettingT<GameSettingCollection> fWeatherFlashDuration("fWeatherFlashDuration", 0.25f);
}   // namespace f4m_142b71250

// @f4 0x142b71280
// `dynamic atexit destructor for 'fWeatherTransAccel''
namespace f4m_142b71290 {
// src: PC_PDB_2019 0x1429db3a0: fWeatherTransAccel. One definition, two functions: its dynamic initializer 0x1429db3a0 and its atexit
// destructor 0x142b71290.
SettingT<GameSettingCollection> fWeatherTransAccel("fWeatherTransAccel", 4.0f);
}   // namespace f4m_142b71290

// @f4 0x142b712c0
// `dynamic atexit destructor for 'fWeatherTransMax''
namespace f4m_142b712d0 {
// src: PC_PDB_2019 0x1429db410: fWeatherTransMax. One definition, two functions: its dynamic initializer 0x1429db410 and its atexit
// destructor 0x142b712d0.
SettingT<GameSettingCollection> fWeatherTransMax("fWeatherTransMax", 1.0f);
}   // namespace f4m_142b712d0

// @f4 0x142b71300
// `dynamic atexit destructor for 'fWeatherTransMin''
namespace f4m_142b71310 {
// src: PC_PDB_2019 0x1429db480: fWeatherTransMin. One definition, two functions: its dynamic initializer 0x1429db480 and its atexit
// destructor 0x142b71310.
SettingT<GameSettingCollection> fWeatherTransMin("fWeatherTransMin", 0.01f);
}   // namespace f4m_142b71310

// @f4 0x142b71340
// `dynamic atexit destructor for 'fWindHighestFrequency''
namespace f4m_142b71350 {
// src: PC_PDB_2019 0x1429db4f0: fWindHighestFrequency. One definition, two functions: its dynamic initializer 0x1429db4f0 and its atexit
// destructor 0x142b71350.
SettingT<INISettingCollection> fWindHighestFrequency("fWindHighestFrequency:Weather", 4.0f);
}   // namespace f4m_142b71350

// @f4 0x142b71380
// `dynamic atexit destructor for 'fWindInteriorCellSpeed''
namespace f4m_142b71390 {
// src: PC_PDB_2019 0x1429db560: fWindInteriorCellSpeed. One definition, two functions: its dynamic initializer 0x1429db560 and its atexit
// destructor 0x142b71390.
SettingT<INISettingCollection> fWindInteriorCellSpeed("fWindInteriorCellSpeed:Weather", 0.1f);
}   // namespace f4m_142b71390

// @f4 0x142b713c0
// `dynamic atexit destructor for 'fWindInteriorCellTurbulence''
namespace f4m_142b713d0 {
// src: PC_PDB_2019 0x1429db5d0: fWindInteriorCellTurbulence. One definition, two functions: its dynamic initializer 0x1429db5d0 and its atexit
// destructor 0x142b713d0.
SettingT<INISettingCollection> fWindInteriorCellTurbulence("fWindInteriorCellTurbulence:Weather", 0.1f);
}   // namespace f4m_142b713d0

// @f4 0x142b71400
// `dynamic atexit destructor for 'fWindLowestFrequency''
namespace f4m_142b71410 {
// src: PC_PDB_2019 0x1429db640: fWindLowestFrequency. One definition, two functions: its dynamic initializer 0x1429db640 and its atexit
// destructor 0x142b71410.
SettingT<INISettingCollection> fWindLowestFrequency("fWindLowestFrequency:Weather", 0.5f);
}   // namespace f4m_142b71410

// @f4 0x142b71440
// `dynamic atexit destructor for 'fWindSpeedHighestHighMultiplier''
namespace f4m_142b71450 {
// src: PC_PDB_2019 0x1429db6b0: fWindSpeedHighestHighMultiplier. One definition, two functions: its dynamic initializer 0x1429db6b0 and its atexit
// destructor 0x142b71450.
SettingT<INISettingCollection> fWindSpeedHighestHighMultiplier("fWindSpeedHighestHighMultiplier:Weather", 1.5f);
}   // namespace f4m_142b71450

// @f4 0x142b71480
// `dynamic atexit destructor for 'fWindSpeedLowestLowMultiplier''
namespace f4m_142b71490 {
// src: PC_PDB_2019 0x1429db720: fWindSpeedLowestLowMultiplier. One definition, two functions: its dynamic initializer 0x1429db720 and its atexit
// destructor 0x142b71490.
SettingT<INISettingCollection> fWindSpeedLowestLowMultiplier("fWindSpeedLowestLowMultiplier:Weather", 0.0f);
}   // namespace f4m_142b71490

// @f4 0x142b714c0
// `dynamic atexit destructor for 'iMasserSize''
namespace f4m_142b714d0 {
// src: PC_PDB_2019 0x1429db790: iMasserSize. One definition, two functions: its dynamic initializer 0x1429db790 and its atexit
// destructor 0x142b714d0.
SettingT<GameSettingCollection> iMasserSize("iMasserSize", 94);
}   // namespace f4m_142b714d0

// @f4 0x142b71500
// `dynamic atexit destructor for 'iSecundaSize''
namespace f4m_142b71510 {
// src: PC_PDB_2019 0x1429db7f0: iSecundaSize. One definition, two functions: its dynamic initializer 0x1429db7f0 and its atexit
// destructor 0x142b71510.
SettingT<GameSettingCollection> iSecundaSize("iSecundaSize", 40);
}   // namespace f4m_142b71510
