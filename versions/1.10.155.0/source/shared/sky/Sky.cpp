#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "Setting.h"
#include <math.h>
#include <string.h>
#include <atomic>
#include "TESForm.h"
#include "BSSpinLock.h"

// @f4 0x14064bd20
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14064bd30 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14064bd30

// @f4 0x14064bd70
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14064bd80 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14064bd80

// @f4 0x14064bde0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_14064bdf0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_14064bdf0

// @f4 0x14064be40
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_14064be50 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_14064be50

// @f4 0x14064beb0
// SkySound::HandleCheckTime   sky.cpp:206
namespace f4m_14064bec0 {
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();

struct Cls_14064bec0 {
    uint8_t unk00[0x1c];
    uint32_t field1c;
};

extern "C" bool SkySound_HandleCheckTime(Cls_14064bec0* self, uint32_t delta)
{
    unsigned long long tick = GetTickCount64();
    uint32_t r9d = self->field1c;
    uint32_t r8d = r9d & 0x7FFFFFFFU;
    if ((uint32_t)tick > r8d) {
        uint32_t eax = (uint32_t)tick + delta;
        eax ^= r9d;
        eax &= 0x7FFFFFFFU;
        eax ^= r9d;
        self->field1c = eax;
        return true;
    }
    return false;
}
}   // namespace f4m_14064bec0

// @f4 0x14064c330
// Sky::Sky   sky.cpp:230
namespace f4m_14064c340 {
class SkyRefObject {
public:
  virtual ~SkyRefObject();
  virtual void DeleteThis();
  long count;
  long release() {
    long remaining = _InterlockedDecrement(&count);
    if (!remaining)
      DeleteThis();
    return remaining;
  }
};
struct SkyRef {
  SkyRefObject *object;
  SkyRef() : object(0) {}
  void reset() throw() {
    SkyRefObject *p = object;
    if (p) {
      object = 0;
      p->release();
    }
  }
};
struct SkyColor {
  float red, green, blue;
  SkyColor() : red(0), green(0), blue(0) {}
};
struct SkyColorA {
  float r, g, b, a;
  SkyColorA() : r(0), g(0), b(0), a(0) {}
};
struct RoomHandle {
  RoomHandle &operator=(unsigned id) {
    value = id;
    return *this;
  }
  unsigned value;
  RoomHandle() : value(0) {}
};
class ReferenceEffectController {
public:
  virtual ~ReferenceEffectController();
};
class SkyEffectController : public ReferenceEffectController {
public:
  virtual ~SkyEffectController();
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
struct SkyArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase elements;
  SkyArray() throw() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&elements);
  }
};
struct SkySoundList {
  void *sound;
  SkySoundList *next;
  SkySoundList() : sound(0), next(0) {}
};
struct SkyMemoryManager;
extern SkyMemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00, BSUntypedPointerHandle_hNull;
extern SkyColor NiColor_WHITE;
extern float DAT_143718e40, DAT_143718e88, DAT_143718ea0, DAT_143718eb8,
    DAT_143718ed0;
extern void MemoryManager_UpdateInitState(SkyMemoryManager *, unsigned *) throw();
extern void *MemoryManager_Allocate(SkyMemoryManager *, size_t, unsigned, bool) throw();

class Sky {
public:
  virtual ~Sky();
  SkyRef root, moonsRoot, auroraRoot;
  struct ModelHandle {
    void *entry;
    ModelHandle() : entry(0) {}
  } aurora3d;
  void *exteriorLighting;
  RoomHandle currentRoom, previousRoom;
  float lightingTransition, lightingTimer;
  void *climate, *weather, *lastWeather, *defaultWeather, *overrideWeather,
      *region;
  void *atmosphere, *stars, *sun, *clouds, *masser, *secunda, *precipitation;
  SkyColor colors[19], previousColors[19], previousAmbient[3][2];
  SkyColorA previousSpecular;
  void *previousImageSpace;
  float previousFogDistances[8], previousFogHeight, previousFogPower,
      previousFogClamp;
  float previousFogDensity, lastWetness;
  SkyColor waterFog, sunSpecular;
  float windSpeed, windAngle, windTurbulence, fogDistances[8], fogHeight,
      fogPower, fogClamp, fogDensity;
  float gameHour, lastWeatherUpdate, weatherPct, windDirection,
      windDirectionRange;
  unsigned mode;
  SkySoundList *sounds;
  float flash;
  unsigned __int64 flashTime;
  unsigned moonUpdate;
  float reflectionTimer, accelBegin;
  unsigned flags;
  void *currentMod, *currentMod2, *lastMod, *lastMod2;
  SkyColor ambient[3][2], specular;
  float fresnel, auroraInStart, auroraIn, auroraOutStart, auroraOut;
  SkyRef currentEffect, lastEffect;
  SkyEffectController effects;
  SkyArray cloudTextures, mapCloudTextures, staticReferences;
  Sky();
};

// src: RTTI Sky and the public weather, light and effect member layout.
Sky::Sky() {
  atmosphere = 0;
  stars = 0;
  clouds = 0;
  sun = 0;
  masser = 0;
  secunda = 0;
  precipitation = 0;
  exteriorLighting = 0;
  currentRoom = BSUntypedPointerHandle_hNull;
  previousRoom = BSUntypedPointerHandle_hNull;
  lightingTransition = 0;
  lightingTimer = 0;
  root.reset();
  moonsRoot.reset();
  auroraRoot.reset();
  gameHour = 10.0f;
  lastWeatherUpdate = 0;
  mode = 4;
  climate = 0;
  overrideWeather = 0;
  defaultWeather = 0;
  lastWeather = 0;
  weather = 0;
  region = 0;
  windDirection = 0;
  windDirectionRange = 0;
  currentMod = 0;
  lastMod = 0;
  currentMod2 = 0;
  lastMod2 = 0;
  for (unsigned i = 0; i < 19; ++i)
    colors[i] = NiColor_WHITE;
  previousImageSpace = 0;
  sunSpecular = NiColor_WHITE;
  windSpeed = 0;
  windAngle = 1;
  windTurbulence = 0.2f;
  weatherPct = 1;
  accelBegin = 0;
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
  void *storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(SkySoundList), 0, false);
  sounds = storage ? new (storage) SkySoundList : 0;
  flash = 0;
  moonUpdate = 0;
  reflectionTimer = DAT_143718e40;
  flags = 0x20;
  auroraInStart = DAT_143718e88;
  auroraIn = DAT_143718ea0;
  auroraOutStart = DAT_143718eb8;
  auroraOut = DAT_143718ed0;
}
}   // namespace f4m_14064c340

// @f4 0x14064c970
// Sky::SetWetnessEnvMap   sky.cpp:4357
namespace f4m_14064c980 {
struct FUN_14064c980_Object;
void Precipitation_SetWetnessEnvMap(FUN_14064c980_Object* object);

// Reasoned: hands on the object at 0xa0 when there is one.
struct FUN_14064c980_Owner
{
    void Sky_SetWetnessEnvMap();

    uint8_t               unk00[0xa0];
    FUN_14064c980_Object* object; // 0xa0
};

void FUN_14064c980_Owner::Sky_SetWetnessEnvMap()
{
    if (object)
        Precipitation_SetWetnessEnvMap(object);
}
}   // namespace f4m_14064c980

// @f4 0x14064c990
// Sky::GetFog   sky.cpp:334
namespace f4m_14064c9a0 {
struct FUN_14064c9a0_Object;
uint32_t Atmosphere_GetFog(FUN_14064c9a0_Object* object);

// Reasoned: Atmosphere_GetFog of the object at 0x70, or 0.
struct FUN_14064c9a0_Owner
{
    uint32_t Sky_GetFog() const;

    uint8_t         unk00[0x70];
    FUN_14064c9a0_Object* object; // 0x70
};

uint32_t FUN_14064c9a0_Owner::Sky_GetFog() const
{
    return object ? Atmosphere_GetFog(object) : 0;
}
}   // namespace f4m_14064c9a0

// @f4 0x14064c9b0
// Sky::GetWindUpdateData   sky.cpp:1893
namespace f4m_14064c9c0 {
extern SettingT<INISettingCollection> fWindLowestFrequency;
extern SettingT<INISettingCollection> fWindHighestFrequency;
extern SettingT<INISettingCollection> fWindSpeedHighestHighMultiplier;
extern SettingT<INISettingCollection> fWindSpeedLowestLowMultiplier;

class Atmosphere;
class BGSLightingTemplate;
class Clouds;
class Moon;
class Precipitation;
class Stars;
class Sun;
class TESClimate;
class TESImageSpace;
class TESRegion;
class TESWeather;

class WindUpdateData {
public:
    float fWindDirectionX;  // +0x0
    float fWindDirectionY;  // +0x4
    float fWindMinSpeed;    // +0x8
    float fWindMaxSpeed;    // +0xc
    float fWindFrequency;   // +0x10
};

class Sky {
public:
    virtual ~Sky();

    void GetWindUpdateData(WindUpdateData& arUpdateData) const;

    void* spRoot;          // +0x8
    void* spMoonsRoot;                     // +0x10
    void* spAuroraRoot;                    // +0x18
    void* hAurora3d;                       // +0x20
    BGSLightingTemplate* pExtLightingOverride;  // +0x28
    uint32_t hCurrentRoom;                 // +0x30
    uint32_t hPreviousRoom;                // +0x34
    float fLightingTransition;             // +0x38
    float fLightingTransitionTimer;        // +0x3c
    TESClimate* pCurrentClimate;           // +0x40
    TESWeather* pCurrentWeather;           // +0x48
    TESWeather* pLastWeather;              // +0x50
    TESWeather* pDefaultWeather;           // +0x58
    TESWeather* pOverrideWeather;          // +0x60
    TESRegion* pCurrentRegion;             // +0x68
    Atmosphere* pAtmosphere;               // +0x70
    Stars* pStars;                         // +0x78
    Sun* pSun;                             // +0x80
    Clouds* pClouds;                       // +0x88
    Moon* pMasser;                         // +0x90
    Moon* pSecunda;                        // +0x98
    Precipitation* pPrecip;                // +0xa0
    float SkyColor[19][3];                 // +0xa8  NiColor[19]
    float PrevSkyColorA[19][3];            // +0x18c NiColor[19]
    float PrevDirAmbColorsA[3][2][3];      // +0x270 NiColor[3][2]
    float PrevSpecTintFres[4];             // +0x2b8 NiColorA
    TESImageSpace* pPrevImageSpace;        // +0x2c8
    float fPrevFogDistancesA[8];           // +0x2d0
    float fPrevFogHeight;                  // +0x2f0
    float fPrevFogPower;                   // +0x2f4
    float fPrevFogClamp;                   // +0x2f8
    float fPrevFogHighDensityScale;        // +0x2fc
    float fLastExtWetness;                 // +0x300
    float WaterFogColor[3];                // +0x304 NiColor
    float SunSpecularColor[3];             // +0x310 NiColor
    float fWindSpeed;      // +0x31c
    float fWindAngle;      // +0x320
    float fWindTurbulence; // +0x324
};

// src: PC_PDB_2019 0x14064c9c0
void Sky::GetWindUpdateData(WindUpdateData& arUpdateData) const {
    arUpdateData.fWindFrequency = (1.0f - fWindTurbulence) * fWindLowestFrequency.uValue.f
        + fWindTurbulence * fWindHighestFrequency.uValue.f;
    arUpdateData.fWindMinSpeed = ((1.0f - fWindTurbulence)
        + fWindTurbulence * fWindSpeedLowestLowMultiplier.uValue.f) * fWindSpeed;
    arUpdateData.fWindMaxSpeed = ((1.0f - fWindTurbulence)
        + fWindTurbulence * fWindSpeedHighestHighMultiplier.uValue.f) * fWindSpeed;
    arUpdateData.fWindDirectionX = cosf(fWindAngle);
    arUpdateData.fWindDirectionY = sinf(fWindAngle);
}
}   // namespace f4m_14064c9c0

// @f4 0x14064ca80
// Sky::GetVisibilityMult   sky.cpp:1908
namespace f4m_14064ca90 {
// One side of the blend; only its weight is read here.
struct BlendSource {
    float GetWeight() const { return *reinterpret_cast<const float*>(reinterpret_cast<const uint8_t*>(this) + 0xfb4); }
};

struct WeightBlend {
    float Sky_GetVisibilityMult() const;

    float GetProgress() const { return *reinterpret_cast<const float*>(reinterpret_cast<const uint8_t*>(this) + 0x360); }
    int32_t GetState() const { return *reinterpret_cast<const int32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x36c); }

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    BlendSource* from;
    BlendSource* to;
};

// Linear interpolation from a to b.
inline float LerpWeight(float a, float b, float t) { return (1.0f - t) * a + b * t; }

// The blended weight while blending (state 3): eases out when falling and in when rising; 1 otherwise.
float WeightBlend::Sky_GetVisibilityMult() const
{
    float result = 1.0f;
    if (GetState() == 3) {
        float weight = from ? from->GetWeight() : 1.0f;
        if (!from || !to)
            return weight;
        float t;
        if (from->GetWeight() > to->GetWeight())
            t = GetProgress() * 2.0f - GetProgress() * GetProgress();
        else
            t = GetProgress() * GetProgress();
        result = LerpWeight(to->GetWeight(), from->GetWeight(), t);
    }
    return result;
}
}   // namespace f4m_14064ca90

// @f4 0x14064d230
// Sky::StartSkyBlend   sky.cpp:551
namespace f4m_14064d240 {
// One 0xE4-byte block.  src: reasoned name
struct BlockE4
{
    char pad0[0xE4];
};

// One 0x20-byte block.  src: reasoned name
struct Block20
{
    char pad0[0x20];
};

// The table the 0x48-byte block is reset from.  src: reasoned name
struct Block48
{
    char pad0[0x48];
};

// A four-float value.  src: reasoned name
struct Vector4
{
    float m_fValue[4];
};

// The object being initialised.  src: reasoned name
struct InitObject
{
    char pad0[0x38];
    float m_fField38;        // +0x38
    char pad3C[0xA8 - 0x3C];
    BlockE4 m_srcA8;         // +0xA8
    BlockE4 m_dst18C;        // +0x18C
    Block48 m_block270;      // +0x270
    Vector4 m_v2B8;          // +0x2B8
    void* m_p2C8;            // +0x2C8
    Block20 m_dst2D0;        // +0x2D0
    int m_i2F0;              // +0x2F0
    int m_i2F4;              // +0x2F4
    int m_i2F8;              // +0x2F8
    int m_i2FC;              // +0x2FC
    char pad300[0x328 - 0x300];
    Block20 m_src328;        // +0x328
    int m_i348;              // +0x348
    int m_i34C;              // +0x34C
    int m_i350;              // +0x350
    int m_i354;              // +0x354
    char pad358[0x394 - 0x358];
    unsigned int m_ui394;    // +0x394
};

// The global data handler.  src: reasoned name
extern "C" void* tes_f;

// The 16-byte default vector.  src: data in the executable
extern "C" __m128 DAT_146721cb0;

// Returns the player/actor holder from the handler.  src: reasoned name
extern "C" void* TES_GetCurrentCell(void* aHandler);

// Returns the value behind a holder.  src: reasoned name
extern "C" void* TESObjectCELL_GetImageSpace(void* aHolder);

// Resets the 0x48-byte block.  src: reasoned name
extern "C" void BSShaderManager_GetDirectionalAmbientColors(void* aBlock, bool aReset);

// Initialises the object from its template.
// src: reasoned name
void Sky_StartSkyBlend(InitObject* self)
{
    memcpy_s(&self->m_dst18C, sizeof(self->m_dst18C), &self->m_srcA8, sizeof(self->m_srcA8));

    void* value = TES_GetCurrentCell(tes_f);
    if (value != NULL)
        value = TESObjectCELL_GetImageSpace(TES_GetCurrentCell(tes_f));
    self->m_p2C8 = value;

    BSShaderManager_GetDirectionalAmbientColors(&self->m_block270, true);

    self->m_v2B8 = *(const Vector4*)&DAT_146721cb0;

    memcpy_s(&self->m_dst2D0, sizeof(self->m_dst2D0), &self->m_src328, sizeof(self->m_src328));

    self->m_i2F0 = self->m_i348;
    self->m_i2F4 = self->m_i34C;
    self->m_i2F8 = self->m_i350;
    self->m_i2FC = self->m_i354;
    self->m_fField38 = 1.0e-5f;
    self->m_ui394 |= 0x800000;
}
}   // namespace f4m_14064d240

// @f4 0x14064d530
// Sky::SetFastTravel   sky.cpp:3416
namespace f4m_14064d540 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt394Mask10(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[229] |= 0x10;
    } else {
        fields[229] &= ~0x10;
    }
}
}   // namespace f4m_14064d540

// @f4 0x14064e3d0
// Sky::UpdateInterior   sky.cpp:840
namespace f4m_14064e3e0 {
// src: PC_PDB_2019 (NiColor: r, g, b)
class NiColor
{
public:
    float r;
    float g;
    float b;

    NiColor() {}
    NiColor(float fR, float fG, float fB) { r = fR; g = fG; b = fB; }
    NiColor operator*(float fScalar) const { return NiColor(fScalar * r, fScalar * g, fScalar * b); }
};

class Sky;

// src: reasoned name (the sky objects' shared update virtual, slot 2)
class SkyObject
{
public:
    virtual ~SkyObject();
    virtual void* GetRoot();
    virtual void Update(Sky* pSky, float afSecondsPassed);
};

class Atmosphere : public SkyObject {};
class Sun : public SkyObject {};

// src: PC_PDB_2019 (class Sky, 1152 bytes; only the members used here are named)
class Sky
{
public:
    virtual ~Sky();
    void UpdateColors();
    void UpdateFog();
    void UpdateInterior(float afSecondsPassed);

    uint8_t pad08[0x68];
    Atmosphere* pAtmosphere;     // +0x70
    void* pStars;                // +0x78
    Sun* pSun;                   // +0x80
    uint8_t pad88[0x20];
    NiColor SkyColor[19];        // +0xa8
    uint8_t pad18c[0x190];
    float fWindSpeed;            // +0x31c
    float fWindAngle;            // +0x320
    float fWindTurbulence;       // +0x324
    uint8_t pad328[0x158];
};

extern SettingT<INISettingCollection> fWindInteriorCellSpeed;
extern SettingT<INISettingCollection> fWindInteriorCellTurbulence;
extern SettingT<INISettingCollection> fWindSpeedLowestLowMultiplier;
extern SettingT<INISettingCollection> fWindSpeedHighestHighMultiplier;

// Interior sky color and the wind values handed to the renderer (names not in the symbols).
extern NiColor BSShaderManager_kBackgroundColor;
extern float BSShaderManager_fWindMagnitude;
extern float BSShaderManager_fWindMaxSpeed;
extern float BSShaderManager_fWindFrequency;
extern float BSShaderManager_fWindAngle;
extern float BSShaderManager_fWindMinSpeed;

// src: PC_PDB_2019 0x14064e3e0
void Sky::UpdateInterior(float afSecondsPassed)
{
    UpdateColors();
    UpdateFog();

    if (pAtmosphere)
        pAtmosphere->Update(this, afSecondsPassed);

    if (pSun)
        pSun->Update(this, afSecondsPassed);

    // Q14: the color is copied into a local before scaling (the game loads all three components first)
    NiColor kColor = SkyColor[12];
    BSShaderManager_kBackgroundColor = kColor * 0.83333f;

    // Q14: speed, turbulence, then angle (this order gives the game's store and reload pattern)
    fWindSpeed = fWindInteriorCellSpeed.uValue.f;
    fWindTurbulence = fWindInteriorCellTurbulence.uValue.f;
    fWindAngle = 0.0f;

    BSShaderManager_fWindMagnitude = fWindSpeed;
    BSShaderManager_fWindFrequency = fWindTurbulence;
    BSShaderManager_fWindMinSpeed = ((1.0f - fWindTurbulence) + fWindTurbulence * fWindSpeedLowestLowMultiplier.uValue.f) * fWindSpeed;
    BSShaderManager_fWindMaxSpeed = ((1.0f - fWindTurbulence) + fWindTurbulence * fWindSpeedHighestHighMultiplier.uValue.f) * fWindSpeed;
    BSShaderManager_fWindAngle = fWindAngle;
}
}   // namespace f4m_14064e3e0

// @f4 0x140651860
// Sky::InitMoons   sky.cpp:2323
namespace f4m_140651870 {
struct Sky;
struct Object2;
struct Object3;
struct Object4;

struct Sky
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x28];
    Object2* pCurrentClimate; // +0x40
    uint8_t pad48[0x48];
    Object3* pMasser; // +0x90
    Object4* pSecunda; // +0x98
};

struct Object2
{
    uint8_t pad0[0x85];
    unsigned char m85; // +0x85
};

struct Object3
{
    virtual void* vf0(int);
};

struct Object4
{
    virtual void* vf0(int);
};

extern float DAT_143718c90;
extern float DAT_143718ca8;
extern float DAT_143718cc0;
extern float DAT_143718cd8;
extern float DAT_143718cf0;
extern float DAT_143718d20;
extern float DAT_143718d38;
extern float DAT_143718d50;
extern float DAT_143718d68;
extern float DAT_143718d80;
extern int DAT_143718d08;
extern int DAT_143718d98;
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* Moon_ctor(void*, const char*, float, float, float, float, float, int);
void* Moon_Init(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);

void Sky_InitMoons(Sky* apThis)
{
    void* result;
    void* result2;
    void* result3;
    void* value5;
    void* result4;
    void* result5;
    void* result6;
    void* result7;
    void* value11;
    void* result8;
    void* value12;
    void* result9;
    if (apThis->pCurrentClimate != 0)
    {
        if ((apThis->pCurrentClimate->m85 & 0x80) != 0)
        {
            if (apThis->pMasser != 0)
            {
                goto L_f9;
            }
            if (DAT_1438cce00 != 2)
            {
                result = MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            result2 = MemoryManager_Allocate(DAT_1438cc980, 0xd8, 0, 0);
            void* value4;
            if (result2 != 0)
            {
                result3 = Moon_ctor(result2, "Masser", DAT_143718c90, DAT_143718ca8, DAT_143718cc0, DAT_143718cd8, DAT_143718cf0, DAT_143718d08);
                value4 = result3;
            }
            else
            {
                value4 = 0;
            }
            value5 = apThis->m10;
            apThis->pMasser = (Object3*)value4;
            result4 = Moon_Init(value4, value5);
        }
        else
        {
            if (apThis->pMasser != 0)
            {
                result5 = apThis->pMasser->vf0(1);
            }
            apThis->pMasser = 0;
        }
        L_f9: ;
        if ((apThis->pCurrentClimate->m85 & 0x40) != 0)
        {
            if (apThis->pSecunda != 0)
            {
                return;
            }
            if (DAT_1438cce00 != 2)
            {
                result6 = MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            result7 = MemoryManager_Allocate(DAT_1438cc980, 0xd8, 0, 0);
            value11 = 0;
            if (result7 != 0)
            {
                result8 = Moon_ctor(result7, "Secunda", DAT_143718d20, DAT_143718d38, DAT_143718d50, DAT_143718d68, DAT_143718d80, DAT_143718d98);
                value11 = result8;
            }
            value12 = apThis->m10;
            apThis->pSecunda = (Object4*)value11;
            Moon_Init(value11, value12);
            return;
        }
        if (apThis->pSecunda != 0)
        {
            result9 = apThis->pSecunda->vf0(1);
        }
        apThis->pSecunda = 0;
    }
}
}   // namespace f4m_140651870

// @f4 0x140651a50
// Sky::SetWeatherExternal   sky.cpp:2386
namespace f4m_140651a60 {
// The engine singleton whose +0x48 slot tracks the attached object.
// src: reasoned name
struct GlobalObject {
    uint8_t pad000[0x48];
    void*   field48;   // +0x48
};

// The object being attached / detached.  src: reasoned name
struct Attachment {
    uint8_t  pad000[0x48];
    void*    field48;   // +0x48  current attachment
    void*    field50;   // +0x50
    void*    field58;   // +0x58
    void*    field60;   // +0x60
    void*    field68;   // +0x68
    uint8_t  pad070[0x2f0];
    uint32_t field360;  // +0x360
    uint8_t  pad364[0x2c];
    uint32_t field390;  // +0x390
    uint32_t field394;  // +0x394
};

extern "C" GlobalObject* DAT_1458d3300;
extern "C" void Sky_ForceWeather(Attachment* self, void* a2, bool a3, bool a4);

// Attaches or clears the attachment flags.  src: reasoned name
void Sky_SetWeatherExternal(Attachment* self, void* a2, bool a3, bool a4)
{
    if (self->field48 != NULL)
    {
        if (a3)
        {
            self->field60 = a2;
        }
        else
        {
            self->field58 = a2;
            DAT_1458d3300->field48 = NULL;
            self->field68 = NULL;
        }

        if (!a4)
            return;

        if (self->field50 != NULL && (self->field394 & 8) == 0)
        {
            self->field394 |= 8;
            self->field390 = self->field360;
            return;
        }

        if (self->field50 != NULL)
            return;

        self->field394 &= ~8;
        self->field390 = 0;
        return;
    }

    Sky_ForceWeather(self, a2, a3, a4);
}
}   // namespace f4m_140651a60

// @f4 0x140651ad0
// Sky::ResetWeather   sky.cpp:2429
namespace f4m_140651ae0 {
struct Object;
struct Type1_50;
struct Type_145aa4388;
struct Local8;
struct Type_146721b70;

struct Object
{
	char pad00[0x48];
	unsigned __int64 u48;
	Type1_50* p50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
	char pad70[0x18];
	unsigned __int64 u88;
	char pad90[0x10];
	unsigned __int64 ua0;
	char pada8[0x2e8];
	unsigned int u390;
	unsigned int u394;
};

struct Type1_50
{
	char pad00[0xdb8];
	unsigned __int64 udb8;
};

struct Member110_Type_145aa4388
{
	char data[0x8];
};

struct Type_145aa4388
{
	char pad00[0x110];
	Member110_Type_145aa4388 k110;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

struct Type_146721b70
{
	char pad00[0x2f8];
	unsigned __int64 u2f8;
};

extern Type_145aa4388* pPlayer;
extern unsigned int BSUntypedPointerHandle_hNull;
extern Type_146721b70* BSShaderManager_St;
unsigned char MagicTarget_IsSpellTarget(void*, unsigned __int64);
void MagicTarget_Dispel(void*, unsigned __int64, void*, unsigned int);
void Clouds_RemoveTextures(unsigned __int64);
void Clouds_ClearTransTextures(unsigned __int64);
void Precipitation_FlushAll(unsigned __int64);
void Sky_UpdateHDRValues(Object*);
void Sky_ClearReferenceEffects(Object*);
void Sky_ClearSounds(Object*, unsigned int);

void Sky_ResetWeather(Object* apThis)
{
	Local8 kLocal8;
	Type1_50* v0 = apThis->p50;
	if (v0)
	{
	unsigned __int64 v1 = v0->udb8;
	if (v1)
	{
	unsigned char r0 = MagicTarget_IsSpellTarget(&pPlayer->k110, v1);
	if ((unsigned char)r0)
	{
	kLocal8.u0 = BSUntypedPointerHandle_hNull;
	MagicTarget_Dispel(&pPlayer->k110, v1, &kLocal8, 0);
	}
	}
	}
	unsigned __int64 v2 = apThis->u88;
	apThis->u394 = apThis->u394 & 0xfffffff7;
	apThis->u60 = 0;
	apThis->u58 = 0;
	apThis->p50 = 0;
	apThis->u48 = 0;
	apThis->u68 = 0;
	apThis->u390 = 0;
	if (v2)
	{
	Clouds_RemoveTextures(v2);
	Clouds_ClearTransTextures(apThis->u88);
	}
	unsigned __int64 v3 = apThis->ua0;
	if (v3)
	{
	Precipitation_FlushAll(v3);
	}
	Type_146721b70* v4 = BSShaderManager_St;
	if (v4)
	{
	v4->u2f8 = 0;
	}
	Sky_UpdateHDRValues(apThis);
	Sky_ClearReferenceEffects(apThis);
	Sky_ClearSounds(apThis, 0);
	apThis->u394 = apThis->u394 & 0xffbfffff;
}
}   // namespace f4m_140651ae0

// @f4 0x140651bd0
// Sky::ForceWeather   sky.cpp:2478
namespace f4m_140651be0 {
struct Object;
struct Type_1458d3300;

struct Object
{
	char pad00[0x48];
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	char pad68[0x2f0];
	float f358;
	float f35c;
	unsigned int u360;
	char pad364[0x30];
	unsigned int u394;
};

struct Type_1458d3300
{
	char pad00[0x48];
	unsigned __int64 u48;
};

extern Type_1458d3300* DAT_1458d3300;
extern unsigned __int64 DAT_1458d0ac0;
void Sky_ResetWeather();
float Calendar_GetHour(unsigned __int64);

unsigned int Sky_ForceWeather(Object* apThis, unsigned __int64 auiArg1, unsigned char auiArg2)
{
	Sky_ResetWeather();
	apThis->u48 = auiArg1;
	if ((unsigned char)((unsigned char)auiArg2))
	{
	apThis->u60 = auiArg1;
	apThis->u58 = 0;
	}
	else
	{
	apThis->u58 = auiArg1;
	apThis->u60 = 0;
	}
	apThis->u50 = 0;
	apThis->u360 = 0x3f800000;
	DAT_1458d3300->u48 = 0;
	float r1 = Calendar_GetHour(DAT_1458d0ac0);
	unsigned int v0 = apThis->u394;
	apThis->f358 = r1;
	apThis->f35c = r1;
	apThis->u394 = (v0 & 0xfffffffe) | 2;
	return (v0 & 0xfffffffe) | 2;
}
}   // namespace f4m_140651be0

// @f4 0x140651c70
// Sky::ReleaseWeatherOverride   sky.cpp:4343
namespace f4m_140651c80 {
struct FUN_140651c80_Target
{
    uint8_t unk00[0x60];
    uint64_t unk60;
    uint8_t unk68[0x32c];
    uint32_t unk394;
};

extern "C" void Sky_ReleaseWeatherOverride(FUN_140651c80_Target* self)
{
    if (self->unk60 != 0)
    {
        self->unk394 |= 0x200000;
        self->unk60 = 0;
    }
}
}   // namespace f4m_140651c80

// @f4 0x140651ca0
// Sky::DetermineDefaultWeather   sky.cpp:2504
namespace f4m_140651cb0 {
extern "C" void* TESWeatherList_GetRandomWeather(void* self);
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);

extern "C" void* Sky_DetermineDefaultWeather(void* self, uint8_t force)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (*reinterpret_cast<void**>(p + 0x58) == nullptr || force != 0) {
        void* obj = *reinterpret_cast<void**>(p + 0x40);
        void* result = TESWeatherList_GetRandomWeather(reinterpret_cast<uint8_t*>(obj) + 0x50);
        *reinterpret_cast<void**>(p + 0x58) = result;
    }
    if (*reinterpret_cast<void**>(p + 0x58) == nullptr) {
        void* result = TESForm_GetFormByNumericID(0x15E);
        *reinterpret_cast<void**>(p + 0x58) = result;
    }
    return *reinterpret_cast<void**>(p + 0x58);
}
}   // namespace f4m_140651cb0

// @f4 0x140652af0
// Sky::UpdateFogFromTemplate   sky.cpp:3861
namespace f4m_140652b00 {
// Object whose nine output values are blended between two sampled sets.
struct BlendOwner_140652b00
{
    char pad00[0x38];
    float blendFactor;          // 0x38
    char pad3C[0x2D0 - 0x3C];
    float fixed0;               // 0x2D0
    float fixed1;               // 0x2D4
    char pad2D8[0x2E0 - 0x2D8];
    float fixed2;               // 0x2E0
    float fixed3;               // 0x2E4
    float fixed4;               // 0x2E8
    float fixed5;               // 0x2EC
    char pad2F0[0x2F4 - 0x2F0];
    float fixed6;               // 0x2F4
    float fixed7;               // 0x2F8
    float fixed8;               // 0x2FC
    char pad300[0x328 - 0x300];
    float outPair[2];           // 0x328
    char pad330[0x338 - 0x330];
    float outQuad[4];           // 0x338
    char pad348[0x34C - 0x348];
    float out6;                 // 0x34C
    float out7;                 // 0x350
    float out8;                 // 0x354
    char pad358[0x394 - 0x358];
    unsigned int flags;         // 0x394

    bool UsesFixedSource() const { return ((flags >> 23) & 1) != 0; }
};

void* Sky_GetCurrentRoomLightingTemplate(BlendOwner_140652b00* owner);
void* Sky_GetPreviousRoomLightingTemplate(BlendOwner_140652b00* owner);
void Sky_GetFogValuesFromTemplate(BlendOwner_140652b00* owner, void* source, float* v0, float* v1, float* v2, float* v3,
                   float* v4, float* v5, float* v6, float* v7, float* v8);

void Sky_UpdateFogFromTemplate(BlendOwner_140652b00* owner)
{
    if (!(owner->blendFactor <= 0.0f))
    {
        float from0 = 0.0f, to0 = 0.0f;
        float from1 = 0.0f, to1 = 0.0f;
        float from2 = 0.0f, to2 = 0.0f;
        float from3 = 0.0f, to3 = 0.0f;
        float from4 = 0.0f, to4 = 0.0f;
        float from5 = 0.0f, to5 = 0.0f;
        float from6 = 0.0f, to6 = 0.0f;
        float from7 = 0.0f, to7 = 0.0f;
        float from8 = 0.0f, to8 = 0.0f;

        Sky_GetFogValuesFromTemplate(owner, Sky_GetCurrentRoomLightingTemplate(owner), &to0, &to1, &to2, &to3, &to4, &to5, &to6, &to7, &to8);

        if (owner->UsesFixedSource())
        {
            from0 = owner->fixed0;
            from1 = owner->fixed1;
            from2 = owner->fixed2;
            from3 = owner->fixed3;
            from4 = owner->fixed4;
            from5 = owner->fixed5;
            from6 = owner->fixed6;
            from7 = owner->fixed7;
            from8 = owner->fixed8;
        }
        else
        {
            Sky_GetFogValuesFromTemplate(owner, Sky_GetPreviousRoomLightingTemplate(owner), &from0, &from1, &from2, &from3, &from4, &from5, &from6,
                          &from7, &from8);
        }

        owner->outPair[0] = (to0 - from0) * owner->blendFactor + from0;
        owner->outPair[1] = (to1 - from1) * owner->blendFactor + from1;
        owner->outQuad[0] = (to2 - from2) * owner->blendFactor + from2;
        owner->outQuad[1] = (to3 - from3) * owner->blendFactor + from3;
        owner->outQuad[2] = (to4 - from4) * owner->blendFactor + from4;
        owner->outQuad[3] = (to5 - from5) * owner->blendFactor + from5;
        owner->out6 = (to6 - from6) * owner->blendFactor + from6;
        owner->out7 = (to7 - from7) * owner->blendFactor + from7;
        owner->out8 = (to8 - from8) * owner->blendFactor + from8;
    }
    else
    {
        Sky_GetFogValuesFromTemplate(owner, Sky_GetCurrentRoomLightingTemplate(owner), &owner->outPair[0], &owner->outPair[1], &owner->outQuad[0], &owner->outQuad[1],
                      &owner->outQuad[2], &owner->outQuad[3], &owner->out6, &owner->out7, &owner->out8);
    }
}
}   // namespace f4m_140652b00

// @f4 0x140652f30
// Sky::SetDirectionalAmbientBlend   sky.cpp:3929
namespace f4m_140652f40 {
class NiColor
{
  public:
    float r, g, b;
    NiColor& operator+=(const NiColor& rhs)
    {
        r += rhs.r;
        g += rhs.g;
        b += rhs.b;
        return *this;
    }
    NiColor& operator*=(float fScalar)
    {
        r *= fScalar;
        g *= fScalar;
        b *= fScalar;
        return *this;
    }
    NiColor operator+(const NiColor& rhs) const
    {
        NiColor out(*this);
        out += rhs;
        return out;
    }
    NiColor operator*(float fScalar) const
    {
        NiColor out(*this);
        out *= fScalar;
        return out;
    }
};

class BGSDirectionalAmbientLightingColors
{
  public:
    unsigned uiColorValuesA[7];
    float fFresnelPower;
};

class TESWeather
{
  public:
    enum ColorTime
    {
    };
    unsigned char weatherData[0xe78];
    BGSDirectionalAmbientLightingColors DirectionalAmbientLightingColors[8];
};

class Sky
{
  public:
    struct COLOR_BLEND
    {
        unsigned uiRGBVal[4];
        float fBlend[4];
    };
    unsigned char skyState[0x3b8];
    NiColor DirectionalAmbientColorsA[3][2], AmbientSpecularTint;
    float fAmbientSpecularFresnel;
    void SetDirectionalAmbientBlend(COLOR_BLEND* apColorBlend, TESWeather* apCurrentWeather,
                                    TESWeather* apLastWeather, TESWeather::ColorTime aeTime1,
                                    TESWeather::ColorTime aeTime2);
};

extern void BSShaderManager_SetDirectionalAmbientColors(const NiColor (*const aColorA)[2], const NiColor& arSpecularTint,
                          float afFresnelTerm);

// src: PC_PDB_2019 0x140652f40
void Sky::SetDirectionalAmbientBlend(COLOR_BLEND* apColorBlend, TESWeather* apCurrentWeather,
                                     TESWeather* apLastWeather, TESWeather::ColorTime aeTime1,
                                     TESWeather::ColorTime aeTime2)
{
    if (!apCurrentWeather)
        return;

    const float channelScale = 1.0f / 255.0f;
    for (unsigned i = 0; i < 7; ++i)
    {
        NiColor& out = i == 6 ? AmbientSpecularTint : DirectionalAmbientColorsA[i / 2][i % 2];
        const unsigned firstPacked =
                           apCurrentWeather->DirectionalAmbientLightingColors[aeTime1].uiColorValuesA[i],
                       secondPacked =
                           apCurrentWeather->DirectionalAmbientLightingColors[aeTime2].uiColorValuesA[i];

        NiColor firstColor;
        firstColor.r = static_cast<unsigned char>(firstPacked);
        firstColor.g = static_cast<unsigned char>(static_cast<unsigned short>(firstPacked) >> 8);
        firstColor.b = static_cast<unsigned char>(firstPacked >> 16);
        NiColor secondColor;
        secondColor.r = static_cast<unsigned char>(secondPacked);
        secondColor.g = static_cast<unsigned char>(static_cast<unsigned short>(secondPacked) >> 8);
        secondColor.b = static_cast<unsigned char>(secondPacked >> 16);

        firstColor *= channelScale;
        secondColor *= channelScale;
        out = firstColor * apColorBlend->fBlend[0] + secondColor * apColorBlend->fBlend[1];

        if (apLastWeather)
        {
            const unsigned firstPacked =
                               apLastWeather->DirectionalAmbientLightingColors[aeTime1].uiColorValuesA[i],
                           secondPacked =
                               apLastWeather->DirectionalAmbientLightingColors[aeTime2].uiColorValuesA[i];

            NiColor firstColor;
            firstColor.r = static_cast<unsigned char>(firstPacked);
            firstColor.g = static_cast<unsigned char>(static_cast<unsigned short>(firstPacked) >> 8);
            firstColor.b = static_cast<unsigned char>(firstPacked >> 16);
            NiColor secondColor;
            secondColor.r = static_cast<unsigned char>(secondPacked);
            secondColor.g = static_cast<unsigned char>(static_cast<unsigned short>(secondPacked) >> 8);
            secondColor.b = static_cast<unsigned char>(secondPacked >> 16);

            firstColor *= channelScale;
            secondColor *= channelScale;
            out += firstColor * apColorBlend->fBlend[2] + secondColor * apColorBlend->fBlend[3];
        }
    }

    fAmbientSpecularFresnel =
        apCurrentWeather->DirectionalAmbientLightingColors[aeTime1].fFresnelPower * apColorBlend->fBlend[0] +
        apCurrentWeather->DirectionalAmbientLightingColors[aeTime2].fFresnelPower * apColorBlend->fBlend[1];

    if (apLastWeather)
        fAmbientSpecularFresnel +=
            apLastWeather->DirectionalAmbientLightingColors[aeTime1].fFresnelPower * apColorBlend->fBlend[2] +
            apLastWeather->DirectionalAmbientLightingColors[aeTime2].fFresnelPower * apColorBlend->fBlend[3];

    BSShaderManager_SetDirectionalAmbientColors(DirectionalAmbientColorsA, AmbientSpecularTint, fAmbientSpecularFresnel);
}
}   // namespace f4m_140652f40

// @f4 0x140653270
// Sky::FillColorBlend   sky.cpp:1474
namespace f4m_140653280 {
class Sky;
namespace TESWeather {
enum ColorTime {};
}
void GetTimes(float, TESWeather::ColorTime &, TESWeather::ColorTime &, float &, float &, float, float, float, float);
class Sky {
public:
    struct COLOR_BLEND;
public:
    void FillColorBlend(Sky::COLOR_BLEND & aColorBlend, TESWeather::ColorTime & aeTime1, TESWeather::ColorTime & aeTime2);
    float GetBeginSunriseColors();
    float GetEndSunsetColors();
};

extern float DAT_1459db90c;
extern float DAT_1459db910;

// src: PC_PDB_2019 0x140653280
void Sky::FillColorBlend(Sky::COLOR_BLEND & aColorBlend, TESWeather::ColorTime & aeTime1, TESWeather::ColorTime & aeTime2)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&aColorBlend;
    uint32_t * a2 = (uint32_t *)&aeTime1;
    uint32_t * a3 = (uint32_t *)&aeTime2;
    uint8_t *v1;
    float v2;
    float v3;
    float v4;
    float v5;

    if (((*(uint32_t *)(self + 0x394) & 0x800) != 0) && (*(int64_t *)(self + 0x40) != 0)) {
        DAT_1459db910 = (float)*(uint8_t *)(*(int64_t *)(self + 0x40) + 0x82) * 0.16666667f;
        *(uint32_t *)(self + 0x394) = *(uint32_t *)(self + 0x394) & 0xfffff7ff;
    }
    v2 = DAT_1459db910;
    if (((*(uint32_t *)(self + 0x394) & 0x400) != 0) && (*(int64_t *)(self + 0x40) != 0)) {
        DAT_1459db90c = (float)*(uint8_t *)(*(int64_t *)(self + 0x40) + 0x81) * 0.16666667f;
        *(uint32_t *)(self + 0x394) = *(uint32_t *)(self + 0x394) & 0xfffffbff;
    }
    v3 = DAT_1459db90c;
    v1 = a1 + 0x14;
    v4 = ((Sky *)(self))->GetEndSunsetColors();
    v5 = ((Sky *)(self))->GetBeginSunriseColors();
    GetTimes(*(float *)(self + 0x358), *(TESWeather::ColorTime *)(a2), *(TESWeather::ColorTime *)(a3), *(float *)((float *)(a1 + 0x10)), *(float *)((float *)v1), v5, v3, v2, v4);
    v2 = *(float *)(a1 + 0x10);
    v3 = *(float *)(a1 + 0x14);
    *(float *)(a1 + 0x18) = v2;
    *(float *)(a1 + 0x1c) = v3;
    *(float *)(a1 + 0x10) = v2 * *(float *)(self + 0x360);
    *(float *)v1 = v3 * *(float *)(self + 0x360);
    *(float *)(a1 + 0x18) = (1.0f - *(float *)(self + 0x360)) * v2;
    *(float *)(a1 + 0x1c) = (1.0f - *(float *)(self + 0x360)) * v3;
    return;
}
}   // namespace f4m_140653280

// @f4 0x140653410
// Sky::FillColorBlend   sky.cpp:1490
namespace f4m_140653420 {
class Sky;
namespace TESWeather {
enum ColorTime {};
}
void GetTimes(float, TESWeather::ColorTime &, TESWeather::ColorTime &, float &, float &, float, float, float, float);
class Sky {
public:
    struct COLOR_BLEND;
public:
    void FillColorBlend(Sky::COLOR_BLEND & aColorBlend, TESWeather::ColorTime & aeTime1, TESWeather::ColorTime & aeTime2, float aWeatherPct);
    float GetBeginSunriseColors();
    float GetEndSunsetColors();
};

extern float DAT_1459db90c;
extern float DAT_1459db910;

// src: PC_PDB_2019 0x140653420
void Sky::FillColorBlend(Sky::COLOR_BLEND & aColorBlend, TESWeather::ColorTime & aeTime1, TESWeather::ColorTime & aeTime2, float aWeatherPct)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&aColorBlend;
    uint32_t * a2 = (uint32_t *)&aeTime1;
    uint32_t * a3 = (uint32_t *)&aeTime2;
    uint8_t *v1;
    float v2;
    float v3;
    float v4;
    float v5;

    if (((*(uint32_t *)(self + 0x394) & 0x800) != 0) && (*(int64_t *)(self + 0x40) != 0)) {
        DAT_1459db910 = (float)*(uint8_t *)(*(int64_t *)(self + 0x40) + 0x82) * 0.16666667f;
        *(uint32_t *)(self + 0x394) = *(uint32_t *)(self + 0x394) & 0xfffff7ff;
    }
    v2 = DAT_1459db910;
    if (((*(uint32_t *)(self + 0x394) & 0x400) != 0) && (*(int64_t *)(self + 0x40) != 0)) {
        DAT_1459db90c = (float)*(uint8_t *)(*(int64_t *)(self + 0x40) + 0x81) * 0.16666667f;
        *(uint32_t *)(self + 0x394) = *(uint32_t *)(self + 0x394) & 0xfffffbff;
    }
    v3 = DAT_1459db90c;
    v1 = a1 + 0x14;
    v4 = ((Sky *)(self))->GetEndSunsetColors();
    v5 = ((Sky *)(self))->GetBeginSunriseColors();
    GetTimes(*(float *)(self + 0x358), *(TESWeather::ColorTime *)(a2), *(TESWeather::ColorTime *)(a3), *(float *)((float *)(a1 + 0x10)), *(float *)((float *)v1), v5, v3, v2, v4);
    v2 = *(float *)(a1 + 0x10);
    v3 = *(float *)(a1 + 0x14);
    *(float *)(a1 + 0x10) = v2 * aWeatherPct;
    *(float *)v1 = v3 * aWeatherPct;
    *(float *)(a1 + 0x18) = (1.0f - aWeatherPct) * v2;
    *(float *)(a1 + 0x1c) = (1.0f - aWeatherPct) * v3;
    return;
}
}   // namespace f4m_140653420

// @f4 0x1406535a0
// Sky::FillColorBlendColors   sky.cpp:1515
namespace f4m_1406535b0 {
struct Grid
{
    uint8_t unknown000[0xac8];
    uint32_t unknownac8[1];
};

struct Output
{
    uint32_t values[4];
};

void Sky_FillColorBlendColors(void* object, Output* result, Grid* first, Grid* second, int column, int* firstIndex, int* secondIndex)
{
    if (first != nullptr)
    {
        result->values[0] = first->unknownac8[*firstIndex + (int64_t)column * 8];
        result->values[1] = first->unknownac8[*secondIndex + (int64_t)column * 8];
        if (second != nullptr)
        {
            result->values[2] = second->unknownac8[*firstIndex + (int64_t)column * 8];
            result->values[3] = second->unknownac8[*secondIndex + (int64_t)column * 8];
        }
        else
        {
            result->values[2] = 0;
            result->values[3] = 0;
        }
    }
}
}   // namespace f4m_1406535b0

// @f4 0x140653610
// Sky::FillCloudColorBlendColors   sky.cpp:1541
namespace f4m_140653620 {
class TESWeather;
void Sky_FillCloudColorBlendColors(uint8_t *self,uint8_t *a1,float *a2,uint8_t *a3,uint8_t *a4, int a5,uint32_t *a6,uint32_t *a7);
class TESWeather {
public:
    enum ColorTime {};
public:
    unsigned int GetCloudColor(unsigned int, TESWeather::ColorTime) const;
    float GetCloudAlpha(unsigned int, TESWeather::ColorTime) const;
};

void Sky_FillCloudColorBlendColors(uint8_t *self,uint8_t *a1,float *a2,uint8_t *a3,uint8_t *a4, int a5,uint32_t *a6,uint32_t *a7)
{
    uint32_t v1;
    float v2;

    if (a3 != (uint8_t *)0x0) {
        v1 = ((TESWeather *)(a3))->GetCloudColor(a5, (TESWeather::ColorTime)(*a6));
        *(uint32_t *)a1 = v1;
        v1 = ((TESWeather *)(a3))->GetCloudColor(a5, (TESWeather::ColorTime)(*a7));
        *(uint32_t *)(a1 + 4) = v1;
        v2 = ((TESWeather *)(a3))->GetCloudAlpha(a5, (TESWeather::ColorTime)(*a6));
        *a2 = v2 * *(float *)(a1 + 0x10);
        v2 = ((TESWeather *)(a3))->GetCloudAlpha(a5, (TESWeather::ColorTime)(*a7));
        *a2 = v2 * *(float *)(a1 + 0x14) + *a2;
        if (a4 != (uint8_t *)0x0) {
            v1 = ((TESWeather *)(a4))->GetCloudColor(a5, (TESWeather::ColorTime)(*a6));
            *(uint32_t *)(a1 + 8) = v1;
            v1 = ((TESWeather *)(a4))->GetCloudColor(a5, (TESWeather::ColorTime)(*a7));
            *(uint32_t *)(a1 + 0xc) = v1;
            v2 = ((TESWeather *)(a4))->GetCloudAlpha(a5, (TESWeather::ColorTime)(*a6));
            *a2 = v2 * *(float *)(a1 + 0x18) + *a2;
            v2 = ((TESWeather *)(a4))->GetCloudAlpha(a5, (TESWeather::ColorTime)(*a7));
            *a2 = v2 * *(float *)(a1 + 0x1c) + *a2;
            if (*(int *)a1 == 0) {
                *(uint32_t *)a1 = *(uint32_t *)(a1 + 8);
            }
            if (*(int *)(a1 + 4) == 0) {
                *(uint32_t *)(a1 + 4) = *(uint32_t *)(a1 + 0xc);
            }
            if (*(int *)(a1 + 8) == 0) {
                *(uint32_t *)(a1 + 8) = *(uint32_t *)a1;
            }
            if (*(int *)(a1 + 0xc) == 0) {
                *(uint32_t *)(a1 + 0xc) = *(uint32_t *)(a1 + 4);
            }
        }
        else {
            *(uint32_t *)(a1 + 8) = 0;
            *(uint32_t *)(a1 + 0xc) = 0;
        }
    }
    return;
}
}   // namespace f4m_140653620

// @f4 0x140653750
// Sky::FindWeatherOfType   sky.cpp:4151
namespace f4m_140653760 {
struct SubTarget {
    uint64_t unk00;
};

struct Component {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    SubTarget sub;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Component* component;
};

struct Player {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* source;
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* fallback;
};

extern Player* tes_f;
extern Holder* DAT_1458d3300;
void* TESObjectCELL_GetSkyRegion(void* source);
int32_t TESRegion_GetWeatherOfType(void* target, uint32_t value);
int32_t TESWeatherList_GetWeatherOfType(SubTarget* target, uint32_t value);

int32_t Sky_FindWeatherOfType(Owner* self, uint32_t value)
{
    void* found = 0;
    void* source = tes_f->source;
    if (source)
        found = TESObjectCELL_GetSkyRegion(source);
    if (!found)
        found = DAT_1458d3300->fallback;
    if (found)
        return TESRegion_GetWeatherOfType(found, value);
    Component* component = self->component;
    if (component)
        return TESWeatherList_GetWeatherOfType(&component->sub, value);
    return 0;
}
}   // namespace f4m_140653760

// @f4 0x1406537d0
// Sky::GetColorsFromTemplate   sky.cpp:875
namespace f4m_1406537e0 {
struct NiColor {
    float red, green, blue;
    NiColor& operator=(const NiColor& color)
    {
        red = color.red;
        green = color.green;
        blue = color.blue;
        return *this;
    }
};

class BGSLightingTemplate;
class TESObjectCELL;
class TES {
public:
    uint8_t unknown00[0x58];
    TESObjectCELL* interiorCell;
};

class Sky {
public:
    uint8_t unknown00[0x28];
    BGSLightingTemplate* extLightingOverride;
    uint8_t unknown30[0x78];
    enum ColorSlot {
        FogNear = 1, Ambient = 3, Directional = 4, FogFar = 12, FogHighNear = 17, FogHighFar = 18
    };
    NiColor skyColor[19];

    void GetLightingColors(BGSLightingTemplate* lighting, NiColor& directional, NiColor& ambient,
                           NiColor& fogNear, NiColor& fogFar, NiColor& fogHighNear, NiColor& fogHighFar);
};

extern TES* tes_f;
Sky* Sky_GetInstance();
void BGSLightingTemplate_GetDataDirectionalColor(const BGSLightingTemplate* lighting, NiColor& color);
void BGSLightingTemplate_GetDataAmbientColor(const BGSLightingTemplate* lighting, NiColor& color);
void BGSLightingTemplate_GetDataFogColorNear(const BGSLightingTemplate* lighting, NiColor& color);
void BGSLightingTemplate_GetDataFogColorFar(const BGSLightingTemplate* lighting, NiColor& color);
void BGSLightingTemplate_GetDataFogColorHighNear(const BGSLightingTemplate* lighting, NiColor& color);
void BGSLightingTemplate_GetDataFogColorHighFar(const BGSLightingTemplate* lighting, NiColor& color);
void TESObjectCELL_GetDataDirectionalColor(const TESObjectCELL* cell, NiColor& color);
void TESObjectCELL_GetDataAmbientColor(const TESObjectCELL* cell, NiColor& color);
void TESObjectCELL_GetDataFogNearColor(const TESObjectCELL* cell, NiColor& color);
void TESObjectCELL_GetDataFogFarColor(const TESObjectCELL* cell, NiColor& color);
void TESObjectCELL_GetDataFogHighNearColor(const TESObjectCELL* cell, NiColor& color);
void TESObjectCELL_GetDataFogHighFarColor(const TESObjectCELL* cell, NiColor& color);

// src: CommonLibF4 Sky, TES and INTERIOR_DATA layouts. Each template getter reads the associated packed color.
void Sky::GetLightingColors(BGSLightingTemplate* lighting, NiColor& directional, NiColor& ambient,
                            NiColor& fogNear, NiColor& fogFar, NiColor& fogHighNear, NiColor& fogHighFar)
{
    if (lighting) {
        BGSLightingTemplate_GetDataDirectionalColor(lighting, directional);
        BGSLightingTemplate_GetDataAmbientColor(lighting, ambient);
        BGSLightingTemplate_GetDataFogColorNear(lighting, fogNear);
        BGSLightingTemplate_GetDataFogColorFar(lighting, fogFar);
        BGSLightingTemplate_GetDataFogColorHighNear(lighting, fogHighNear);
        BGSLightingTemplate_GetDataFogColorHighFar(lighting, fogHighFar);
    } else if (TESObjectCELL* cell = tes_f->interiorCell) {
        TESObjectCELL_GetDataDirectionalColor(cell, directional);
        TESObjectCELL_GetDataAmbientColor(tes_f->interiorCell, ambient);
        TESObjectCELL_GetDataFogNearColor(tes_f->interiorCell, fogNear);
        TESObjectCELL_GetDataFogFarColor(tes_f->interiorCell, fogFar);
        TESObjectCELL_GetDataFogHighNearColor(tes_f->interiorCell, fogHighNear);
        TESObjectCELL_GetDataFogHighFarColor(tes_f->interiorCell, fogHighFar);
    } else if (extLightingOverride) {
        BGSLightingTemplate_GetDataDirectionalColor(extLightingOverride, directional);
        BGSLightingTemplate_GetDataAmbientColor(extLightingOverride, ambient);
        BGSLightingTemplate_GetDataFogColorNear(extLightingOverride, fogNear);
        BGSLightingTemplate_GetDataFogColorFar(extLightingOverride, fogFar);
        BGSLightingTemplate_GetDataFogColorHighNear(extLightingOverride, fogHighNear);
        BGSLightingTemplate_GetDataFogColorHighFar(extLightingOverride, fogHighFar);
    } else {
        directional = Sky_GetInstance()->skyColor[Directional];
        ambient = Sky_GetInstance()->skyColor[Ambient];
        fogNear = Sky_GetInstance()->skyColor[FogNear];
        fogFar = Sky_GetInstance()->skyColor[FogFar];
        fogHighNear = Sky_GetInstance()->skyColor[FogHighNear];
        fogHighFar = Sky_GetInstance()->skyColor[FogHighFar];
    }
}
}   // namespace f4m_1406537e0

// @f4 0x140653a10
// Sky::GetFogValuesFromTemplate   sky.cpp:922
namespace f4m_140653a20 {
class BGSLightingTemplate;
class TESClimate;
class TESWeather;
class TESRegion;
class Atmosphere;
class Stars;
class Sun;
class Clouds;
class Moon;
class Precipitation;
class TESImageSpace;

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

class TESObjectCELL
{
public:
    float GetDataFogNearPlane();
    float GetDataFogFarPlane();
    float GetDataFogHeightMid();
    float GetDataFogHeightRange();
    float GetDataFogFarHeightMid();
    float GetDataFogFarHeightRange();
    float GetDataFogPower();
    float GetDataFogClamp();
    float GetDataFogHighDensityScale();
};

class TES
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    TESObjectCELL* interiorCell;  // +0x58

    TESObjectCELL* GetInteriorCell() const { return interiorCell; }
};

extern "C" TES* tes_f;

extern "C" float BGSLightingTemplate_GetDataFogNearPlane(BGSLightingTemplate*);
extern "C" float BGSLightingTemplate_GetDataFogFarPlane(BGSLightingTemplate*);
extern "C" float BGSLightingTemplate_GetDataFogHeightMid(BGSLightingTemplate*);
extern "C" float BGSLightingTemplate_GetDataFogHeightRange(BGSLightingTemplate*);
extern "C" float BGSLightingTemplate_GetDataFogFarHeightMid(BGSLightingTemplate*);
extern "C" float BGSLightingTemplate_GetDataFogFarHeightRange(BGSLightingTemplate*);
extern "C" float BGSLightingTemplate_GetDataFogPower(BGSLightingTemplate*);
extern "C" float BGSLightingTemplate_GetDataFogClamp(BGSLightingTemplate*);
extern "C" float BGSLightingTemplate_GetDataFogHighDensityScale(BGSLightingTemplate*);

class Sky
{
public:
    virtual ~Sky();

    static Sky* GetInstance();

    void GetFogValuesFromTemplate(BGSLightingTemplate* apTemplate, float& afFogNear, float& afFogFar,
                                  float& afFogHeightMid, float& afFogHeightRange, float& afFogFarHeightMid,
                                  float& afFogFarHeightRange, float& afFogPower, float& afFogClamp,
                                  float& afFogHighDensityScale);

    void* spRoot;                               // +0x08 NiPointer<BSMultiBoundNode>
    void* spMoonsRoot;                          // +0x10 NiPointer<NiNode>
    void* spAuroraRoot;                         // +0x18 NiPointer<NiNode>
    void* hAurora3d;                            // +0x20 model resource handle
    BGSLightingTemplate* pExtLightingOverride;  // +0x28
    uint32_t hCurrentRoom;                      // +0x30
    uint32_t hPreviousRoom;                     // +0x34
    float fLightingTransition;                  // +0x38
    float fLightingTransitionTimer;             // +0x3c
    TESClimate* pCurrentClimate;                // +0x40
    TESWeather* pCurrentWeather;                // +0x48
    TESWeather* pLastWeather;                   // +0x50
    TESWeather* pDefaultWeather;                // +0x58
    TESWeather* pOverrideWeather;               // +0x60
    TESRegion* pCurrentRegion;                  // +0x68
    Atmosphere* pAtmosphere;                    // +0x70
    Stars* pStars;                              // +0x78
    Sun* pSun;                                  // +0x80
    Clouds* pClouds;                            // +0x88
    Moon* pMasser;                              // +0x90
    Moon* pSecunda;                             // +0x98
    Precipitation* pPrecip;                     // +0xa0
    NiColor SkyColor[19];                       // +0xa8
    NiColor PrevSkyColorA[19];                  // +0x18c
    NiColor PrevDirAmbColorsA[3][2];            // +0x270
    NiColorA PrevSpecTintFres;                  // +0x2b8
    TESImageSpace* pPrevImageSpace;             // +0x2c8
    float fPrevFogDistancesA[8];                // +0x2d0
    float fPrevFogHeight;                       // +0x2f0
    float fPrevFogPower;                        // +0x2f4
    float fPrevFogClamp;                        // +0x2f8
    float fPrevFogHighDensityScale;             // +0x2fc
    float fLastExtWetness;                      // +0x300
    NiColor WaterFogColor;                      // +0x304
    NiColor SunSpecularColor;                   // +0x310
    float fWindSpeed;                           // +0x31c
    float fWindAngle;                           // +0x320
    float fWindTurbulence;                      // +0x324
    float fFogDistances[8];                     // +0x328
    float fFogHeight;                           // +0x348
    float fFogPower;                            // +0x34c
    float fFogClamp;                            // +0x350
    float fFogHighDensityScale;                 // +0x354
};

// src: PC_PDB_2019 0x140653a20
void Sky::GetFogValuesFromTemplate(BGSLightingTemplate* apTemplate, float& afFogNear, float& afFogFar,
                                   float& afFogHeightMid, float& afFogHeightRange, float& afFogFarHeightMid,
                                   float& afFogFarHeightRange, float& afFogPower, float& afFogClamp,
                                   float& afFogHighDensityScale)
{
    if (apTemplate)
    {
        afFogNear = BGSLightingTemplate_GetDataFogNearPlane(apTemplate);
        afFogFar = BGSLightingTemplate_GetDataFogFarPlane(apTemplate);
        afFogHeightMid = BGSLightingTemplate_GetDataFogHeightMid(apTemplate);
        afFogHeightRange = BGSLightingTemplate_GetDataFogHeightRange(apTemplate);
        afFogFarHeightMid = BGSLightingTemplate_GetDataFogFarHeightMid(apTemplate);
        afFogFarHeightRange = BGSLightingTemplate_GetDataFogFarHeightRange(apTemplate);
        afFogPower = BGSLightingTemplate_GetDataFogPower(apTemplate);
        afFogClamp = BGSLightingTemplate_GetDataFogClamp(apTemplate);
        afFogHighDensityScale = BGSLightingTemplate_GetDataFogHighDensityScale(apTemplate);
    }
    else if (TESObjectCELL* pInteriorCell = tes_f->GetInteriorCell())
    {
        afFogNear = pInteriorCell->GetDataFogNearPlane();
        afFogFar = tes_f->GetInteriorCell()->GetDataFogFarPlane();
        afFogHeightMid = tes_f->GetInteriorCell()->GetDataFogHeightMid();
        afFogHeightRange = tes_f->GetInteriorCell()->GetDataFogHeightRange();
        afFogFarHeightMid = tes_f->GetInteriorCell()->GetDataFogFarHeightMid();
        afFogFarHeightRange = tes_f->GetInteriorCell()->GetDataFogFarHeightRange();
        afFogPower = tes_f->GetInteriorCell()->GetDataFogPower();
        afFogClamp = tes_f->GetInteriorCell()->GetDataFogClamp();
        afFogHighDensityScale = tes_f->GetInteriorCell()->GetDataFogHighDensityScale();
    }
    else if (pExtLightingOverride)
    {
        afFogNear = BGSLightingTemplate_GetDataFogNearPlane(pExtLightingOverride);
        afFogFar = BGSLightingTemplate_GetDataFogFarPlane(pExtLightingOverride);
        afFogHeightMid = BGSLightingTemplate_GetDataFogHeightMid(pExtLightingOverride);
        afFogHeightRange = BGSLightingTemplate_GetDataFogHeightRange(pExtLightingOverride);
        afFogFarHeightMid = BGSLightingTemplate_GetDataFogFarHeightMid(pExtLightingOverride);
        afFogFarHeightRange = BGSLightingTemplate_GetDataFogFarHeightRange(pExtLightingOverride);
        afFogPower = BGSLightingTemplate_GetDataFogPower(pExtLightingOverride);
        afFogClamp = BGSLightingTemplate_GetDataFogClamp(pExtLightingOverride);
        afFogHighDensityScale = BGSLightingTemplate_GetDataFogHighDensityScale(pExtLightingOverride);
    }
    else
    {
        float* pFogDistances = GetInstance()->fFogDistances;
        afFogNear = pFogDistances[0];
        afFogFar = pFogDistances[1];
        afFogHeightMid = pFogDistances[4];
        afFogHeightRange = pFogDistances[5];
        afFogFarHeightMid = pFogDistances[6];
        afFogFarHeightRange = pFogDistances[7];
        afFogPower = GetInstance()->fFogPower;
        afFogClamp = GetInstance()->fFogClamp;
        afFogHighDensityScale = GetInstance()->fFogHighDensityScale;
    }

    if (!(afFogFar > 0.0f) || afFogFar > 163840.0f)
        afFogFar = 163840.0f;
    if (!(afFogNear > 0.0f) || afFogNear > afFogFar)
        afFogNear = afFogFar * 0.17000002f;
}
}   // namespace f4m_140653a20

// @f4 0x140653d30
// Sky::GetDirectionalAmbientColorsFromTemplate   sky.cpp:990
namespace f4m_140653d40 {
struct AmbientColor {
    float red, green, blue;
    void setPacked(unsigned packed) {
        red = (unsigned char)packed * (1.0f / 255.0f);
        green = (unsigned char)((unsigned short)packed >> 8) * (1.0f / 255.0f);
        blue = (unsigned char)(packed >> 16) * (1.0f / 255.0f);
    }
    AmbientColor& operator-=(const AmbientColor& other) {
        red -= other.red;
        green -= other.green;
        blue -= other.blue;
        return *this;
    }
    AmbientColor& operator+=(const AmbientColor& other) {
        red += other.red;
        green += other.green;
        blue += other.blue;
        return *this;
    }
    AmbientColor& operator*=(float factor) {
        red *= factor;
        green *= factor;
        blue *= factor;
        return *this;
    }
    AmbientColor operator-(const AmbientColor& other) const {
        AmbientColor result = *this;
        result -= other;
        return result;
    }
    AmbientColor operator*(float factor) const {
        AmbientColor result = *this;
        result *= factor;
        return result;
    }
    AmbientColor operator+(const AmbientColor& other) const {
        AmbientColor result = *this;
        result += other;
        return result;
    }
};

struct LightingTemplate;
struct Cell;
extern unsigned BGSLightingTemplate_GetDataDirectionalAmbientColor(LightingTemplate*, int channel);
extern float BGSLightingTemplate_GetDataAmbientFresnel(LightingTemplate*);
extern unsigned TESObjectCELL_GetDataDirectionalAmbientColor(Cell*, int channel);
extern float TESObjectCELL_GetDataAmbientFresnel(Cell*);

struct Scene {
    char sceneState[0x58];
    Cell* cell;
};
extern Scene* tes_f;

struct AmbientPalette {
    AmbientColor directional[3][2];
    AmbientColor specular;
    float power;
};
struct LightingState {
    char sceneLinks[0x28];
    LightingTemplate* lighting;
    char lightSettings[0x240];
    AmbientPalette previous;
    char transitionState[0xcc];
    unsigned flags;
    char ambientSettings[0x20];
    AmbientPalette current;

    bool usesPrevious() const { return (flags >> 23) & 1; }
    void readPower(float& out, LightingTemplate* source) const {
        if (source) out = BGSLightingTemplate_GetDataAmbientFresnel(source);
        else if (lighting) out = BGSLightingTemplate_GetDataAmbientFresnel(lighting);
        else if (tes_f->cell) out = TESObjectCELL_GetDataAmbientFresnel(tes_f->cell);
    }
};
void Sky_GetDirectionalAmbientColorsFromTemplate(LightingState* state, LightingTemplate* current,
                   LightingTemplate* previous, float blend, AmbientColor directions[][2],
                   AmbientColor& specular, float& power)
{
    for (unsigned channel = 0; channel < 7; ++channel) {
        unsigned axis = channel >> 1;
        unsigned side = channel & 1;
        unsigned isSpecular = channel == 6;
        AmbientColor& output = isSpecular ? specular : directions[axis][side];
        const AmbientColor& fallback = isSpecular ? state->current.specular : state->current.directional[axis][side];
        if (!current && !state->lighting && !tes_f->cell)
            output = fallback;
        else {
            unsigned packed = 0;
            if (current) packed = BGSLightingTemplate_GetDataDirectionalAmbientColor(current, channel);
            else if (state->lighting) packed = BGSLightingTemplate_GetDataDirectionalAmbientColor(state->lighting, channel);
            else if (tes_f->cell) packed = TESObjectCELL_GetDataDirectionalAmbientColor(tes_f->cell, channel);
            output.setPacked(packed);
        }
        if (blend > 0 && (previous || tes_f->cell || state->usesPrevious())) {
            AmbientColor start;
            unsigned packed = 0;
            if (!(previous || tes_f->cell || state->usesPrevious()))
                start = fallback;
            else if (state->usesPrevious()) {
                if (channel == 6) start = state->previous.specular;
                else start = state->previous.directional[axis][side];
            } else {
                if (previous) packed = BGSLightingTemplate_GetDataDirectionalAmbientColor(previous, channel);
                else if (state->lighting) packed = BGSLightingTemplate_GetDataDirectionalAmbientColor(state->lighting, channel);
                else if (tes_f->cell) packed = TESObjectCELL_GetDataDirectionalAmbientColor(tes_f->cell, channel);
                start.setPacked(packed);
            }
            output = start + (output - start) * blend;
        }
    }
    power = 1.0f;
    if (!current && !state->lighting && !tes_f->cell)
        power = state->current.power;
    else
        state->readPower(power, current);
    if (blend > 0 && (previous || tes_f->cell || state->usesPrevious())) {
        float start = 1.0f;
        if (!(previous || tes_f->cell || state->usesPrevious()))
            start = state->current.power;
        else if (state->usesPrevious())
            start = state->previous.power;
        else
            state->readPower(start, previous);
        power = (power - start) * blend + start;
    }
}
}   // namespace f4m_140653d40

// @f4 0x140654150
// Sky::GetRegionForWeather   sky.cpp:4136
namespace f4m_140654160 {
uint64_t TESObjectCELL_GetSkyRegion(uint64_t);

extern uint64_t tes_f;
extern uint64_t DAT_1458d3300;

uint64_t Sky_GetRegionForWeather()
{
    const uint64_t value1 = tes_f;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x58);
    if (value2 == 0) {
        const uint64_t value3 = DAT_1458d3300;
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x48);
        return value4;
    }
    const uint64_t callResult1 = TESObjectCELL_GetSkyRegion(value2);
    if (callResult1 != 0) {
        return callResult1;
    }
    const uint64_t value4 = DAT_1458d3300;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0x48);
    return value5;
}
}   // namespace f4m_140654160

// @f4 0x140654190
// Sky::UnloadAllTextures   sky.cpp:3232
namespace f4m_1406541a0 {
struct Controller;
struct Channel;
struct Mixer;
struct Output;

// Object owning a set of sub-systems that are each shut down when present.
struct SubsystemOwner
{
    uint8_t header[0x78];
    Output* output;      // 0x78
    Mixer* mixer;        // 0x80
    Controller* controller;  // 0x88
    Channel* primary;    // 0x90
    Channel* secondary;  // 0x98

    void Sky_UnloadAllTextures();
};

void Clouds_RemoveTextures(Controller* controller);
void Clouds_ClearTransTextures(Controller* controller);
void Moon_RemoveTextures(Channel* channel);
void Sun_RemoveTextures(Mixer* mixer);
void Stars_UnloadGeometry(Output* output);

// Shuts down each present sub-system in turn.
void SubsystemOwner::Sky_UnloadAllTextures()
{
    if (controller)
    {
        Clouds_RemoveTextures(controller);
        Clouds_ClearTransTextures(controller);
    }
    if (primary)
        Moon_RemoveTextures(primary);
    if (secondary)
        Moon_RemoveTextures(secondary);
    if (mixer)
        Sun_RemoveTextures(mixer);
    if (output)
        Stars_UnloadGeometry(output);
}
}   // namespace f4m_1406541a0

// @f4 0x1406547f0
// Sky::ActivateWeatherSounds   sky.cpp:3124
namespace f4m_140654800 {
extern unsigned char DAT_143718ee8[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern unsigned char SkySound_ucThunderCount[];
__int64 BSAudioManager_QInstance();
void BSAudioManager_GetSoundHandle(__int64, __int64, __int64, float, int, __int64);
__int64 MemoryManager_Allocate(__int64, int, int, int);
void MemoryManager_UpdateInitState(__int64, __int64);

void Sky_ActivateWeatherSounds(__int64 a0, __int64 a1)
{
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    unsigned int v1015;
    unsigned int v1016;
    unsigned char v1004; __int64 v1004s;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    unsigned int v1020;
    struct S_v_lh1 { int f0; unsigned short f4; } v_lh1;

    __int64 v1025;
    float v1034;
    __int64 v1035;
    __int64 v1036;
    __int64 v1037;
    __int64 v1051;
    __int64 v1052;
    unsigned int v1066;
    __int64 v1067;
    unsigned int v1068;
    unsigned int v1069;
    __int64 v1082;
    __int64 v1083;
    unsigned int v1084;
    __int64 v1085;
    __int64 v1086;
    __int64 v1087;
    __int64 v1088;
    unsigned int v1102;
    __int64 v1103;
    unsigned int v1104;
    unsigned int v1105;
    __int64 v1110;
    __int64 v1119;
    __int64 v1120;
    if ((__int64)(a1) != (__int64)0) {
        v1009 = (__int64)((__int64)(a1) + (__int64)3528);
        v1010 = (__int64)((__int64)(a1));
        v1011 = (__int64)((__int64)(a0));
        if (v1009 != (__int64)0) {
            v1012 = (unsigned int)((unsigned int)0);
            L140654842:;
            v1013 = (__int64)(*(__int64*)((char*)(v1009)));
            if (v1013 != (__int64)0) {
                v1014 = (__int64)(*(__int64*)((char*)(v1013)));
                if (v1014 != (__int64)0) {
                    v1015 = (unsigned int)(*(int*)((char*)(v1013) + 8));
                    v1016 = (unsigned int)(*(int*)((char*)(v1014) + 20));
                    if (v1015 == (unsigned int)1) {
                        if ((unsigned char)(*(unsigned char*)DAT_143718ee8) == (unsigned char)(v1012)) {
                            std::atomic_signal_fence(std::memory_order_seq_cst); v1004 = (unsigned char)((unsigned char)0);
                            goto L140654877;
                        }
                    }
                    v1004 = (unsigned char)((unsigned char)1);
                    L140654877:;
                    if ((__int64)(v1004) & 1) { v1017 = (__int64)(*(__int64*)((char*)(v1011) + 880)); } else { v1017 = (__int64)(*(__int64*)((char*)(v1011) + 880)); }
                    if ((unsigned char)(v1004) != (unsigned char)0) {
                        L140654886:;
                        if (v1017 != (__int64)0) {
                            v1018 = (__int64)(*(__int64*)((char*)(v1017)));
                            if (v1018 != (__int64)0) {
                                v1019 = (__int64)(*(__int64*)((char*)(v1018) + 16));
                                if (v1019 != (__int64)0) {
                                    v1020 = (unsigned int)(*(int*)((char*)(v1019) + 20));
                                } else {
                                    v1020 = (unsigned int)((unsigned int)(v1012));
                                }
                                if (v1020 == v1016) {
                                    if ((__int64)*(__int64*)((char*)(v1018) + 8) == v1010) {
                                        if ((int)*(int*)((char*)(v1018) + 24) == (int)(v1015)) {
                                            std::atomic_signal_fence(std::memory_order_seq_cst); v1004 = (unsigned char)((unsigned char)0);
                                            goto L1406548bb;
                                        }
                                    }
                                }
                                v1004 = (unsigned char)((unsigned char)1);
                                L1406548bb:;
                                v1017 = (__int64)(*(__int64*)((char*)(v1017) + 8));
                                if ((unsigned char)(v1004) != (unsigned char)0) goto L140654886;
                                goto L1406549d2;
                            }
                        }
                        if ((unsigned char)(v1004) != (unsigned char)0) {
                            v_lh1.f0 = (int)((int)(-1));
                            v_lh1.f4 = (unsigned short)((unsigned short)(v1012));
                            v1025 = (__int64)BSAudioManager_QInstance();
                            v1034 = (float)((float)0);
                            v1035 = (__int64)(v1014 + (__int64)32);
                            v1036 = (__int64)((__int64)&v_lh1);
                            v1037 = (__int64)(v1025);
                            BSAudioManager_GetSoundHandle((__int64)(v1037), (__int64)(v1036), (__int64)(v1035), (float)(v1034), (int)((int)(v1012)), (__int64)(v1012));
                            if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                                v1051 = (__int64)((__int64)DAT_1438cce00);
                                v1052 = (__int64)((__int64)DAT_1438cc980);
                                MemoryManager_UpdateInitState((__int64)(v1052), (__int64)(v1051));
                            }
                            v1066 = (unsigned int)((unsigned int)0);
                            v1067 = (__int64)((__int64)DAT_1438cc980);
                            v1068 = (unsigned int)((unsigned int)0);
                            v1069 = (unsigned int)(v1066 + (unsigned int)32);
                            v1004s = (__int64)MemoryManager_Allocate((__int64)(v1067), (int)((int)(v1069)), (int)((int)(v1068)), (int)((int)(v1066)));
                            v1082 = (__int64)(v1004s);
                            if (v1004s != (__int64)0) {
                                v1083 = (__int64)(*(__int64*)((char*)(v1013)));
                                std::atomic_signal_fence(std::memory_order_seq_cst); v1084 = (unsigned int)(*(int*)((char*)(v1013) + 8));
                                v1085 = (__int64)((*(__int64*)&v_lh1));
                                std::atomic_signal_fence(std::memory_order_seq_cst); *(__int64*)((char*)(v1004s)) = (__int64)(v1085);
                                *(__int64*)((char*)(v1004s) + 16) = (__int64)(v1083);
                                *(int*)((char*)(v1004s) + 24) = (int)(v1084);
                                *(__int64*)((char*)(v1004s) + 8) = (__int64)(v1010);
                                *(int*)((char*)(v1004s) + 28) = (int)((unsigned int)(v1012));
                            } else {
                                v1082 = (__int64)(v1012);
                            }
                            v1086 = (__int64)(*(__int64*)((char*)(v1011) + 880));
                            if (v1082 != (__int64)0) {
                                if ((__int64)*(__int64*)((char*)(v1086)) != v1012) {
                                    if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                                        v1087 = (__int64)((__int64)DAT_1438cce00);
                                        v1088 = (__int64)((__int64)DAT_1438cc980);
                                        MemoryManager_UpdateInitState((__int64)(v1088), (__int64)(v1087));
                                    }
                                    v1102 = (unsigned int)((unsigned int)0);
                                    v1103 = (__int64)((__int64)DAT_1438cc980);
                                    v1104 = (unsigned int)((unsigned int)0);
                                    v1105 = (unsigned int)(v1102 + (unsigned int)16);
                                    v1110 = (__int64)MemoryManager_Allocate((__int64)(v1103), (int)((int)(v1105)), (int)((int)(v1104)), (int)((int)(v1102)));
                                    v1119 = (__int64)(v1110);
                                    if (v1110 != (__int64)0) {
                                        v1120 = (__int64)(*(__int64*)((char*)(v1086)));
                                        *(__int64*)((char*)(v1110) + 8) = (__int64)(v1012);
                                        *(__int64*)((char*)(v1110)) = (__int64)(v1120);
                                    } else {
                                        v1119 = (__int64)(v1012);
                                    }
                                    v1004s = (__int64)(*(__int64*)((char*)(v1086) + 8));
                                    *(__int64*)((char*)(v1119) + 8) = (__int64)(v1004s);
                                    *(__int64*)((char*)(v1086) + 8) = (__int64)(v1119);
                                }
                                *(__int64*)((char*)(v1086)) = (__int64)(v1082);
                            }
                            if ((int)*(int*)((char*)(v1013) + 8) == (int)3) {
                                *(unsigned char*)SkySound_ucThunderCount = (unsigned char)((unsigned char)(*(unsigned char*)SkySound_ucThunderCount) + (unsigned char)1);
                            }
                        }
                    }
                }
                L1406549d2:;
                v1009 = (__int64)(*(__int64*)((char*)(v1009) + 8));
                if (v1009 != (__int64)0) goto L140654842;
            }
        }
    }
    return;
}
}   // namespace f4m_140654800

// @f4 0x140654a00
// Sky::StopPlayingAllWeatherSounds   sky.cpp:3177
namespace f4m_140654a10 {
// Applies the node's record.  src: reasoned name
extern "C" void BSSoundHandle_Stop(void* aRecord);

// A list node.  src: reasoned name
struct Node
{
    void* m_pFirst;   // 0x00
    Node* m_pNext;    // 0x08
};

// The object holding the list.  src: reasoned name
struct Self
{
    char pad000[0x370];
    Node* m_pList;  // 0x370
};

// Applies every record in the list, stopping at the first empty node.
// src: reasoned name
void Sky_StopPlayingAllWeatherSounds(Self* self)
{
    Node* node = self->m_pList;
    while (node != NULL)
    {
        if (node->m_pFirst == NULL)
            break;
        BSSoundHandle_Stop(node->m_pFirst);
        node = node->m_pNext;
    }
}
}   // namespace f4m_140654a10

// @f4 0x140654a80
// Sky::SaveGame   sky.cpp:3437
namespace f4m_140654a90 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

class TESClimate : public TESForm
{
};

class TESWeather : public TESForm
{
};

class TESRegion : public TESForm
{
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (NiColor)
struct NiColor
{
    float r, g, b;
};

// src: RTTI (ReferenceEffect)
class ReferenceEffect
{
public:
    virtual ~ReferenceEffect();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);    // slot 48
};

// src: symbol map (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (Sky)
class Sky
{
public:
    // src: PC_PDB_2019 (Sky::SKY_MODE)
    enum SKY_MODE
    {
    };

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    uint8_t pad00[0x40];
    TESClimate* pCurrentClimate;        // 40
    TESWeather* pCurrentWeather;        // 48
    TESWeather* pLastWeather;           // 50
    TESWeather* pDefaultWeather;        // 58
    TESWeather* pOverrideWeather;       // 60
    TESRegion* pCurrentRegion;          // 68
    uint8_t pad70[0x304 - 0x70];
    NiColor WaterFogColor;              // 304
    uint8_t pad310[0x348 - 0x310];
    float fFogHeight;                   // 348
    float fFogPower;                    // 34c
    uint8_t pad350[0x358 - 0x350];
    float fCurrentGameHour;             // 358
    float fLastWeatherUpdate;           // 35c
    float fCurrentWeatherPct;           // 360
    uint8_t pad364[0x36c - 0x364];
    SKY_MODE eMode;                     // 36c
    uint8_t pad370[0x390 - 0x370];
    float fAccelBeginPct;               // 390
    uint32_t uiFlags;                   // 394
    uint8_t pad398[0x420 - 0x398];
    NiPointer<ReferenceEffect> spCurrentReferenceEffect;    // 420
    NiPointer<ReferenceEffect> spLastReferenceEffect;       // 428
    uint8_t pad430[0x480 - 0x430];
};

// src: PC_PDB_2019 0x140654a90
void Sky::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveFormID(pCurrentClimate, 0);
    apSaveGameBuffer->SaveFormID(pCurrentWeather, 0);
    apSaveGameBuffer->SaveFormID(pLastWeather, 0);
    apSaveGameBuffer->SaveFormID(pDefaultWeather, 0);
    apSaveGameBuffer->SaveFormID(pOverrideWeather, 0);
    apSaveGameBuffer->SaveFormID(pCurrentRegion, 0);
    apSaveGameBuffer->Write(fCurrentGameHour);
    apSaveGameBuffer->Write(fLastWeatherUpdate);
    apSaveGameBuffer->Write(fCurrentWeatherPct);
    apSaveGameBuffer->Write(uiFlags);
    apSaveGameBuffer->Write(fAccelBeginPct);
    apSaveGameBuffer->Write(WaterFogColor.r);
    apSaveGameBuffer->Write(WaterFogColor.g);
    apSaveGameBuffer->Write(WaterFogColor.b);
    apSaveGameBuffer->Write(fFogHeight);
    apSaveGameBuffer->Write(fFogPower);
    apSaveGameBuffer->SaveDataEndian(&eMode, 4, 4, 0);
    uint8_t ucwhich = 0;
    if (spCurrentReferenceEffect)
        ucwhich = 1;
    if (spLastReferenceEffect)
        ucwhich |= 2;
    apSaveGameBuffer->Write(ucwhich);
    if (spCurrentReferenceEffect)
        spCurrentReferenceEffect->SaveGame(apSaveGameBuffer);
    if (spLastReferenceEffect)
        spLastReferenceEffect->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140654a90

// @f4 0x140654d60
// Sky::LoadGame   sky.cpp:3478
namespace f4m_140654d70 {
class TESClimate : public TESForm
{
};

class TESWeather : public TESForm
{
};

class TESRegion : public TESForm
{
};

struct BGSLoadGameBuffer;

struct BGSSaveLoadGame
{
    char header[0x360];
    uint32_t flags;

    bool GetPlayerLocationInvalid() const { return (flags >> 6) & 1; }
};

struct ReferenceEffect
{
    virtual ~ReferenceEffect();
    virtual void DeleteThis();
    virtual void vfunc_10();
    virtual void vfunc_18();
    virtual void vfunc_20();
    virtual void vfunc_28();
    virtual void vfunc_30();
    virtual void vfunc_38();
    virtual void vfunc_40();
    virtual void vfunc_48();
    virtual void vfunc_50();
    virtual void vfunc_58();
    virtual void vfunc_60();
    virtual void vfunc_68();
    virtual void vfunc_70();
    virtual void vfunc_78();
    virtual void vfunc_80();
    virtual void vfunc_88();
    virtual void vfunc_90();
    virtual void vfunc_98();
    virtual void vfunc_a0();
    virtual void vfunc_a8();
    virtual void vfunc_b0();
    virtual void vfunc_b8();
    virtual void vfunc_c0();
    virtual void vfunc_c8();
    virtual void vfunc_d0();
    virtual void vfunc_d8();
    virtual void vfunc_e0();
    virtual void vfunc_e8();
    virtual void vfunc_f0();
    virtual void vfunc_f8();
    virtual void vfunc_100();
    virtual void vfunc_108();
    virtual void vfunc_110();
    virtual void vfunc_118();
    virtual void vfunc_120();
    virtual void vfunc_128();
    virtual void vfunc_130();
    virtual void vfunc_138();
    virtual void vfunc_140();
    virtual void vfunc_148();
    virtual void vfunc_150();
    virtual void vfunc_158();
    virtual void vfunc_160();
    virtual void vfunc_168();
    virtual void vfunc_170();
    virtual void vfunc_178();
    virtual void vfunc_180();
    virtual void LoadGame(BGSLoadGameBuffer* buffer);

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0)
        {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

struct EffectTarget
{
    char data[0x10];
};

extern BGSSaveLoadGame* pSaveLoadGame;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSLoadGameBuffer_LoadFormID(BGSLoadGameBuffer* buffer, uint32_t* formID);
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
ReferenceEffect* ModelReferenceEffect_ctor(void* memory, EffectTarget* owner);

inline void AssignEffect(ReferenceEffect*& slot, ReferenceEffect* effect)
{
    ReferenceEffect* previous = slot;
    if (previous != effect)
    {
        if (effect)
        {
            effect->IncRefCount();
        }
        slot = effect;
        if (previous)
        {
            previous->DecRefCount();
        }
    }
}

struct Sky
{
    char header[0x40];
    TESClimate* currentClimate;
    TESWeather* currentWeather;
    TESWeather* lastWeather;
    TESWeather* defaultWeather;
    TESWeather* overrideWeather;
    TESRegion* currentRegion;
    char body[0x304 - 0x70];
    float field_304;
    float field_308;
    float field_30c;
    char body2[0x348 - 0x310];
    float field_348;
    float field_34c;
    char body3[0x358 - 0x350];
    float currentGameHour;
    float lastWeatherUpdate;
    float currentWeatherPct;
    char body4[0x36c - 0x364];
    uint32_t field_36c;
    char body5[0x390 - 0x370];
    float field_390;
    float field_394;
    char body6[0x420 - 0x398];
    ReferenceEffect* firstEffect;
    ReferenceEffect* secondEffect;
    EffectTarget effectOwner;

    void LoadGame(BGSLoadGameBuffer* buffer);
};

// src: New Vegas twin (Sky::LoadGame)
void Sky::LoadGame(BGSLoadGameBuffer* buffer)
{
    if (pSaveLoadGame->GetPlayerLocationInvalid())
    {
        return;
    }

    uint32_t climateID = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, &climateID);
    currentClimate = dynamic_cast<TESClimate*>(TESForm_GetFormByNumericID(climateID));
    uint32_t currentWeatherID = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, &currentWeatherID);
    currentWeather = dynamic_cast<TESWeather*>(TESForm_GetFormByNumericID(currentWeatherID));
    uint32_t lastWeatherID = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, &lastWeatherID);
    lastWeather = dynamic_cast<TESWeather*>(TESForm_GetFormByNumericID(lastWeatherID));
    uint32_t defaultWeatherID = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, &defaultWeatherID);
    defaultWeather = dynamic_cast<TESWeather*>(TESForm_GetFormByNumericID(defaultWeatherID));
    uint32_t overrideWeatherID = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, &overrideWeatherID);
    overrideWeather = dynamic_cast<TESWeather*>(TESForm_GetFormByNumericID(overrideWeatherID));
    uint32_t regionID = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, &regionID);
    currentRegion = dynamic_cast<TESRegion*>(TESForm_GetFormByNumericID(regionID));

    BGSLoadGameBuffer_LoadDataEndian(buffer, &currentGameHour, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &lastWeatherUpdate, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &currentWeatherPct, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &field_394, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &field_390, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &field_304, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &field_308, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &field_30c, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &field_348, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &field_34c, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &field_36c, 4, 4);

    uint8_t effectFlags;
    BGSLoadGameBuffer_LoadDataEndian(buffer, &effectFlags, 1, 1);

    if (effectFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xd8, 0, false);
        ReferenceEffect* effect = memory ? ModelReferenceEffect_ctor(memory, &effectOwner) : 0;
        AssignEffect(firstEffect, effect);
        firstEffect->LoadGame(buffer);
    }
    if (effectFlags & 2)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xd8, 0, false);
        ReferenceEffect* effect = memory ? ModelReferenceEffect_ctor(memory, &effectOwner) : 0;
        AssignEffect(secondEffect, effect);
        secondEffect->LoadGame(buffer);
    }
}
}   // namespace f4m_140654d70

// @f4 0x140655170
// Sky::FinishLoadGame   sky.cpp:3524
namespace f4m_140655180 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x48];
    void* m48;
    void* m50;
    uint8_t pad58[0x30];
    Object4* m88;
    uint8_t pad90[0x2dc];
    int m36c;
    uint8_t pad370[0x24];
    int m394;
    uint8_t pad398[0x88];
    Object2* m420;
    Object3* m428;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void* vf50(void*);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void* vf50(void*);
};

struct Object4
{
    uint8_t pad0[0x512];
    unsigned char m512;
};

extern void* DAT_1458cee98;
void* Clouds_SetBaseTexturesFromWeather(void*, void*);
void Sky_Update(void*, float);
void* ProcessLists_AddTempEffect(void*, void*);

void Sky_FinishLoadGame(Object* apArg1, void* apArg2)
{
    if (apArg1->m420 != 0)
    {
        apArg1->m420->vf50(apArg2);
        ProcessLists_AddTempEffect(DAT_1458cee98, apArg1->m420);
    }
    if (apArg1->m428 != 0)
    {
        apArg1->m428->vf50(apArg2);
        ProcessLists_AddTempEffect(DAT_1458cee98, apArg1->m428);
    }
    if (apArg1->m88 != 0)
    {
        if (((unsigned int)(apArg1->m36c - 2)) <= 1)
        {
            apArg1->m88->m512 = 1;
            void* weather = apArg1->m50;
            if (weather != 0 || (weather = apArg1->m48) != 0)
            {
                Clouds_SetBaseTexturesFromWeather(apArg1->m88, weather);
            }
        }
    }
    apArg1->m394 &= -0x400001;
    Sky_Update(apArg1, 0.0f);
}
}   // namespace f4m_140655180

// @f4 0x140655240
// Sky::Revert   sky.cpp:3554
namespace f4m_140655250 {
void Sky_ResetWeather(void*);
void Sky_ClearSavedWeatherState(void*);

void Sky_Revert(void* apArg1)
{
    Sky_ResetWeather(apArg1);
    Sky_ClearSavedWeatherState(apArg1);
}
}   // namespace f4m_140655250

// @f4 0x140655530
// Sky::RemoveReferenceEffect   sky.cpp:4068
namespace f4m_140655540 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x140655540 (declaration types; members are read and written at byte offsets)

extern uint64_t Sky_pInstance;

struct Vol140655540_420_uint64_t
{
    uint8_t pad0[0x420];
    uint64_t volatile f;
};

struct Vol140655540_428_uint64_t
{
    uint8_t pad0[0x428];
    uint64_t volatile f;
};

void Sky_RemoveReferenceEffect(uint8_t* a0)
{
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    uint64_t t3;
    uint64_t t4;
    int32_t r5;
    t0 = Sky_pInstance;
    if ((t0 != (uint64_t)0)) {
        if ((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x420) == (uint64_t)a0)) {
            t1 = ((Vol140655540_420_uint64_t*)((uint8_t*)(uint8_t*)t0))->f;
            if ((t1 != (uint64_t)0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x420) = (uint64_t)0;
                r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
                if ((r2 == 0)) {
                    ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))(t1);
                    return;
                } else {
                    return;
                }
            } else {
                return;
            }
        } else {
            t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x428);
            if ((t3 == (uint64_t)a0)) {
                t4 = ((Vol140655540_428_uint64_t*)((uint8_t*)(uint8_t*)t0))->f;
                if ((t4 != (uint64_t)0)) {
                    *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x428) = (uint64_t)0;
                    r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
                    if ((r5 == 0)) {
                        ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t4) + 0x8))(t4);
                        return;
                    } else {
                        return;
                    }
                } else {
                    return;
                }
            } else {
                return;
            }
        }
    } else {
        return;
    }
}
}   // namespace f4m_140655540

// @f4 0x1406555a0
// Sky::GetCurrentEffectArt   sky.cpp:4080
namespace f4m_1406555b0 {
// The singleton that starts the chain.  src: reasoned name
struct WorldRoot {
    uint8_t pad000[0x48];
    void* m_pField48;           // 0x48
};

// The middle object of the chain.  src: reasoned name
struct WorldMiddle {
    uint8_t pad000[0xfc0];
    void* m_pFieldFC0;          // 0xfc0
};

// The object whose payload is returned.  src: reasoned name
struct WorldLeaf {
    uint8_t pad000[0x20];
    void* m_pField20;           // 0x20
};

// The global root of the chain.  src: reasoned name
extern "C" WorldRoot* Sky_pInstance;

// Returns the leaf payload through the world chain, or null.  src: reasoned name
void* Sky_GetCurrentEffectArt()
{
    WorldRoot* root = Sky_pInstance;
    if (!root)
        return 0;

    WorldMiddle* middle = (WorldMiddle*)root->m_pField48;
    if (!middle)
        return 0;

    WorldLeaf* leaf = (WorldLeaf*)middle->m_pFieldFC0;
    return leaf ? leaf->m_pField20 : 0;
}
}   // namespace f4m_1406555b0

// @f4 0x1406555d0
// Sky::ReferenceEffectRotatesWithCamera   sky.cpp:4087
namespace f4m_1406555e0 {
struct Type_1459db980;
struct Type1_48;
struct Type2_fc0;

struct Type_1459db980
{
	char pad00[0x48];
	Type1_48* p48;
};

struct Type1_48
{
	char pad00[0xfc0];
	Type2_fc0* pfc0;
};

struct Type2_fc0
{
	char pad00[0x30];
	unsigned int u30;
};

extern Type_1459db980* Sky_pInstance;

unsigned char Sky_ReferenceEffectRotatesWithCamera()
{
	Type_1459db980* v0 = Sky_pInstance;
	if (v0)
	{
	Type1_48* v1 = v0->p48;
	if (v1)
	{
	Type2_fc0* v2 = v1->pfc0;
	if (v2)
	{
	unsigned int v3 = v2->u30 >> 2;
	if (((unsigned char)(v3) & 1))
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_1406555e0

// @f4 0x140655610
// Sky::ClearReferenceEffects   sky.cpp:3561
namespace f4m_140655620 {
// src: PC_PDB_2019 0x140655620
// void Sky::ClearReferenceEffects() (Shared/Sky/Sky.cpp): detaches the current and the last reference effect from
// their controllers and lets go of them.

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* old = m_pObject;
            m_pObject = apObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (ReferenceEffect, reduced)
class ReferenceEffect : public NiRefObject
{
public:
    char unk10[0x30 - 0x10];
    void* pController;   // 30
};

// src: PC_PDB_2019 (Sky, reduced)
class Sky
{
public:
    virtual ~Sky();

    void ClearReferenceEffects();

    char unk008[0x420 - 0x008];
    NiPointer<ReferenceEffect> spCurrentReferenceEffect;   // 420
    NiPointer<ReferenceEffect> spLastReferenceEffect;      // 428
};

void Sky::ClearReferenceEffects()
{
    if (spCurrentReferenceEffect) {
        spCurrentReferenceEffect->pController = 0;
        spCurrentReferenceEffect = 0;
    }
    if (spLastReferenceEffect) {
        spLastReferenceEffect->pController = 0;
        spLastReferenceEffect = 0;
    }
}
}   // namespace f4m_140655620

// @f4 0x1406556e0
// Sky::StoreCloudTextures   sky.cpp:4448
namespace f4m_1406556f0 {
// A texture; its reference count sits at 0x08.  src: PC_PDB_2019 NiTexture (NiRefObject)
class NiTexture {
public:
    virtual ~NiTexture();

    uint32_t m_uiRefCount;
};

// The shader of a cloud layer.
struct Unknown1406556f0Shader {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    NiTexture* texture80;
    NiTexture* texture88;
};

// A cloud layer's geometry.  src: PC_PDB_2019 BSGeometry
class BSGeometry {
public:
    virtual ~BSGeometry();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    Unknown1406556f0Shader* shaderProperty;
};

// The cloud layers of the sky.  src: PC_PDB_2019 Clouds
class Clouds {
public:
    const void* const* vtable;
    void* pRoot;
    BSGeometry* spClouds[32];
    void* hTransTexture[32];
    NiTexture* spTransTexture[32];
    float pColors[96];
    float fAlpha[32];
    uint16_t usNumLayers;
    bool bForceUpdate;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1406556f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<NiPointer<NiTexture>> on the heap allocator.
struct Unknown1406556f0TextureArray {
    void Add(NiTexture* apTexture)
    {
        Unknown1406556f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            NiTexture** slot = static_cast<NiTexture**>(allocator.data) + index;
            if (slot) {
                *slot = apTexture;
                if (apTexture) {
                    _InterlockedIncrement(reinterpret_cast<long*>(&apTexture->m_uiRefCount));
                }
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The sky.  src: PC_PDB_2019 Sky
class Sky {
public:
    virtual ~Sky();

    void StoreCloudTextures();

    void* spRoot;
    void* spMoonsRoot;
    void* spAuroraRoot;
    void* hAurora3d;
    void* pExtLightingOverride;
    uint32_t hCurrentRoom;
    uint32_t hPreviousRoom;
    float fLightingTransition;
    float fLightingTransitionTimer;
    void* pCurrentClimate;
    void* pCurrentWeather;
    void* pLastWeather;
    void* pDefaultWeather;
    void* pOverrideWeather;
    void* pCurrentRegion;
    void* pAtmosphere;
    void* pStars;
    void* pSun;
    Clouds* pClouds;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    Unknown1406556f0TextureArray cloudTextures;
};

// Keeps a reference to both textures of every cloud layer.  src: PC_PDB_2019 0x1406556f0
void Sky::StoreCloudTextures()
{
    if (pClouds) {
        for (int i = 0; i < pClouds->usNumLayers; ++i) {
            Unknown1406556f0Shader* shader = pClouds->spClouds[i]->shaderProperty;
            cloudTextures.Add(shader->texture80);
            cloudTextures.Add(shader->texture88);
        }
    }
}
}   // namespace f4m_1406556f0

// @f4 0x140655850
// Sky::ClearStoredCloudTextures   sky.cpp:4464
namespace f4m_140655860 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiTexture : public NiRefObject {};

template <class T>
class NiPointer {
public:
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() { T* p = m_pObject; if (p && AtomicDecrement(&p->m_uiRefCount) == 0) p->DeleteThis(); }
    void Clear() throw()
    {
        T* old = m_pObject;
        if (old) {
            m_pObject = 0;
            if (AtomicDecrement(&old->m_uiRefCount) == 0) old->DeleteThis();
        }
    }
    T* m_pObject;
};

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* Data() { return (T*)this->data; }
    void Clear()
    {
        if (this->data) {
            T* p = Data();
            uint32_t count = this->size;
            if (count) {
                uint64_t n = count;
                do {
                    p->~T();
                    p++;
                } while (--n);
            }
            this->Deallocate();
            this->size = 0;
        }
    }
};

class Sky {
public:
    void ClearStoredCloudTextures();

    char pad[0x438];
    BSTArrayT<NiPointer<NiTexture>, BSTArrayHeapAllocator> StoredCloudTexturesA;
};

// src: PC_PDB_2019 0x140655860
void Sky::ClearStoredCloudTextures()
{
    for (uint32_t i = 0; i < StoredCloudTexturesA.size; i++)
        StoredCloudTexturesA.Data()[i].Clear();
    StoredCloudTexturesA.Clear();
}
}   // namespace f4m_140655860

// @f4 0x140655910
// Sky::PreloadWorldMapSkyTextures   sky.cpp:4473
namespace f4m_140655920 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140655920Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A reference-counted object whose count sits at 0x08.
struct Unknown140655920Object {
    const void* const* vtable;
    uint32_t refCount;
};

// A BSTArray of references to Unknown140655920Object on the heap allocator.
struct Unknown140655920Array {
    void Push(Unknown140655920Object* object)
    {
        Unknown140655920Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown140655920Object*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown140655920Object** slot = static_cast<Unknown140655920Object**>(allocator.data) + index;
            if (slot) {
                *slot = object;
                if (object) {
                    _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
                }
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The part of an entry that holds two objects.
struct Unknown140655920Data {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    Unknown140655920Object* first;
    Unknown140655920Object* second;
};

// An entry of the owner.
struct Unknown140655920Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    Unknown140655920Data* data;
};

// The owner of the entries: up to 160 entry pointers and their count.
struct Unknown140655920Owner {
    uint64_t unk00;
    uint64_t unk08;
    Unknown140655920Entry* entries[160];
    uint16_t count;
};

// The object returned by BSTSingletonImplicit_QInstance.
struct Unknown140655920Globals {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6a0;
    uint64_t unk6a8;
    uint64_t unk6b0;
    uint64_t unk6b8;
    uint64_t unk6c0;
    uint64_t unk6c8;
    uint64_t unk6d0;
    uint64_t unk6d8;
    uint64_t unk6e0;
    uint64_t unk6e8;
    uint64_t unk6f0;
    uint64_t unk6f8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    void* unk738;
};

// A singleton whose value at 0x48 is cleared.
struct Unknown140655920Singleton {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

Unknown140655920Globals* BSTSingletonImplicit_QInstance();
float Calendar_GetHour(void* object);
extern Unknown140655920Singleton* DAT_1458d3300;
extern void* DAT_1458d0ac0;

class Unknown140655920 {
public:
    void Sky_PerformWeatherStateOp(uint32_t flag);
    void Sky_SetMode(uint32_t state);
    void Sky_ResetWeather();
    void Sky_Update(float value);
    void Sky_PreloadWorldMapSkyTextures();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    Unknown140655920Owner* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    float unk358;
    float unk35c;
    float unk360;
    uint32_t unk364;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint32_t unk390;
    uint32_t flag0 : 1;
    uint32_t flag1 : 1;
    uint32_t flags : 30;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    Unknown140655920Array objects;
};

// Resets the state, then collects the two objects of every entry of the owner into the array at 0x450.
void Unknown140655920::Sky_PreloadWorldMapSkyTextures()
{
    void* value = BSTSingletonImplicit_QInstance()->unk738;
    Sky_PerformWeatherStateOp(0);
    Sky_SetMode(3);
    Sky_ResetWeather();
    unk58 = value;
    unk48 = value;
    unk360 = 1.0f;
    unk60 = nullptr;
    unk50 = nullptr;
    DAT_1458d3300->unk48 = nullptr;
    float scale = Calendar_GetHour(DAT_1458d0ac0);
    unk358 = scale;
    unk35c = scale;
    flag1 = 1;
    flag0 = 0;
    Sky_Update(0.0f);
    if (owner) {
        for (int i = 0; i < owner->count; ++i) {
            Unknown140655920Data* data = owner->entries[i]->data;
            objects.Push(data->first);
            objects.Push(data->second);
        }
    }
    Sky_PerformWeatherStateOp(1);
}
}   // namespace f4m_140655920

// @f4 0x140655b10
// Sky::ClearWorldMapSkyTextures   sky.cpp:4497
namespace f4m_140655b20 {
// addr: 0x140655b20
// src: PC_PDB_2019 0x140655b20
// src: public symbol name Sky::ClearWorldMapSkyTextures

class NiRefObject_140655b20 {
public:
    virtual ~NiRefObject_140655b20();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        long lNewCount = _InterlockedDecrement(&m_uiRefCount);
        if (lNewCount == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer_140655b20 {
public:
    ~NiPointer_140655b20() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer_140655b20& operator=(T* pObject) {
        if (m_pObject != pObject) {
            if (pObject) {
                pObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

class NiTexture_140655b20 : public NiRefObject_140655b20 {};

template <class T, class Allocator>
class BSTArray_140655b20 : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t uiIndex) { return static_cast<T*>(this->data)[uiIndex]; }

    void Clear() {
        if (this->data) {
            const uint32_t uiCount = this->size;
            if (uiCount) {
                T* pItem = static_cast<T*>(this->data);
                for (uint64_t i = uiCount; i != 0; --i) {
                    pItem->~T();
                    ++pItem;
                }
            }
            Allocator::Deallocate();
            this->size = 0;
        }
    }
};

class Sky_140655b20 {
public:
    virtual ~Sky_140655b20();

    void Sky_ClearWorldMapSkyTextures();

    void* pUnknown008[134];
    BSTArray_140655b20<NiPointer_140655b20<NiTexture_140655b20>, BSTArrayHeapAllocator> StoredCloudTexturesA;
    BSTArray_140655b20<NiPointer_140655b20<NiTexture_140655b20>, BSTArrayHeapAllocator> StoredWorldMapCloudTexturesA;
};

void Sky_140655b20::Sky_ClearWorldMapSkyTextures() {
    for (uint32_t i = 0; i < StoredCloudTexturesA.size; ++i) {
        StoredWorldMapCloudTexturesA[i] = nullptr;
    }
    StoredWorldMapCloudTexturesA.Clear();
}
}   // namespace f4m_140655b20

// @f4 0x140655bd0
// Sky::ClearSounds   sky.cpp:4165
namespace f4m_140655be0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern uint8_t SkySound_ucThunderCount;
void BSSoundHandle_Release(uint64_t, uint8_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
void BSSimpleList_dtor(uint64_t);

void Sky_ClearSounds(int64_t argument1,char argument2)

{
  int64_t value1;
  uint64_t *destination2;
  int64_t value3;
  int64_t *destination4;
  
  destination4 = *(int64_t **)(argument1 + 0x370);
  if (destination4 != (int64_t *)0x0) {
    do {
      if (*destination4 == 0) break;
      BSSoundHandle_Release((uint64_t)(*destination4),(uint8_t)(1));
      value1 = *destination4;
      if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
      }
      MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
      destination4 = (int64_t *)destination4[1];
    } while (destination4 != (int64_t *)0x0);
    destination2 = *(uint64_t **)(argument1 + 0x370);
    value1 = destination2[1];
    while (value1 != 0) {
      value1 = *(int64_t *)(destination2[1] + 8);
      *(uint64_t *)(destination2[1] + 8) = 0;
      value3 = destination2[1];
      if (value3 != 0) {
        BSSimpleList_dtor((uint64_t)(value3));
        if (DAT_1438cce00 != 2) {
          MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
        }
        MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value3),(uint64_t)(0));
      }
      destination2[1] = value1;
    }
    *destination2 = 0;
    SkySound_ucThunderCount = 0;
    if (argument2 != '\0') {
      value1 = *(int64_t *)(argument1 + 0x370);
      if (value1 != 0) {
        BSSimpleList_dtor((uint64_t)(value1));
        if (DAT_1438cce00 != 2) {
          MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
        }
        MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
      }
      *(uint64_t *)(argument1 + 0x370) = 0;
    }
  }
  return;
}
}   // namespace f4m_140655be0

// @f4 0x140655e00
// Sky::RemoveSkyStaticReference   sky.cpp:4327
namespace f4m_140655e10 {
// Removes the first entry whose id matches the given one from the owner's entry list, moving the last entry
// into the gap.

struct Entry
{
    uint32_t id;
    uint32_t value;
};

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

class EntryOwner
{
public:
    void Sky_RemoveSkyStaticReference(const uint32_t* key);

    char       unknown_00[0x468];
    EntryArray entries;             // 0x468
};

void EntryOwner::Sky_RemoveSkyStaticReference(const uint32_t* key)
{
    EntryArray* arr = &entries;
    uint32_t size = arr->size;
    uint32_t found = (uint32_t)-1;
    uint32_t i = 0;
    if (size)
    {
        size_t off = 0;
        do
        {
            if (found != (uint32_t)-1)
                break;
            if (*(uint32_t*)((uint8_t*)entries.data + off) == *key)
                found = i;
            ++i;
            off += 8;
        } while (i < size);
    }
    if (found < entries.size)
    {
        uint32_t count = 1;
        uint32_t avail = size - found - 1;
        if (avail < count)
            count = avail;
        arr->MoveItems(entries.data, found, size - count, count, 8);
        --arr->size;
    }
}
}   // namespace f4m_140655e10

// @f4 0x140655eb0
// Sky::UpdateSkyStaticReferences   sky.cpp:4335
namespace f4m_140655ec0 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData()
    {
        return static_cast<T*>(this->data);
    }

    T& operator[](uint32_t index)
    {
        return GetData()[index];
    }

    uint32_t GetSize() const
    {
        return this->size;
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t tail = this->size - index - 1;
        uint32_t moved = tail < 1 ? tail : 1;
        this->MoveItems(this->data, index, this->size - moved, moved, sizeof(T));
        --this->size;
    }
};

class Sky {
public:
    class SkyStaticRefData {
    public:
        uint64_t data;
    };

    virtual ~Sky();

    uint8_t pad008[0x460];
    BSTArray<SkyStaticRefData, BSTArrayHeapAllocator> SkyStaticRefDataA;

    bool UpdateSkyStaticReference(SkyStaticRefData& refData);
    void UpdateSkyStaticReferences();
};

// src: PC_PDB_2019 0x140655ec0
void Sky::UpdateSkyStaticReferences()
{
    for (uint32_t i = 0; i < SkyStaticRefDataA.GetSize(); ++i) {
        SkyStaticRefData& refData = SkyStaticRefDataA[i];
        if (!UpdateSkyStaticReference(refData)) {
            SkyStaticRefDataA.RemoveFast(i);
            --i;
        }
    }
}
}   // namespace f4m_140655ec0

// @f4 0x140656540
// <lambda_d5c65057e67d4d5998d3826ecd642c5f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140656550 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_d5c65057_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140656550

// @f4 0x1406565c0
// <lambda_ebf81b65312ccfd11c402d3d13fb5830>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406565d0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_ebf81b65_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1406565d0

// @f4 0x140656650
// <lambda_ffb074e86ca7119e1e727fd471c5ca2f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140656660 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_ffb074e8_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140656660

// @f4 0x1406566a0
// <lambda_ffb074e86ca7119e1e727fd471c5ca2f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406566b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ffb074e8(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1406566b0

// @f4 0x140656720
// <lambda_d68f508c007dbe02c38285735c8ddba2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140656730 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_d68f508c_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140656730

// @f4 0x140656740
// <lambda_d68f508c007dbe02c38285735c8ddba2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140656750 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_d68f508c(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140656750

// @f4 0x1406567b0
// BSTArray<NiPointer<NiTexture>,BSTArrayHeapAllocator>::Add<NiTexture *>   bstarray.inl:629
namespace f4m_1406567c0 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1406567c0

// @f4 0x140656820
// BSTArray<Sky::SkyStaticRefData,BSTArrayHeapAllocator>::Add<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >   bstarray.inl:629
namespace f4m_140656830 {
// src: PC_PDB_2019 0x140656830

class TESObjectREFR;

// A handle's packed index/age bits.  src: PC_PDB_2019 (name)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    uint32_t uiHandle;
};

// A typed handle to a game object.  src: PC_PDB_2019 (BSPointerHandle<T, Handle> : Handle)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

namespace Sky {
// A static reference the sky tracks.  src: PC_PDB_2019 (Sky::SkyStaticRefData, 8 bytes)
class SkyStaticRefData {
public:
    SkyStaticRefData(BSPointerHandle<TESObjectREFR> ahRef) : hRef(ahRef), bAttached(false) {}
    BSPointerHandle<TESObjectREFR> hRef;
    bool bAttached;
};
}

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    template <class P0>
    unsigned int Add(P0 aP0);

private:
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};

// Appends an element built in place from aP0; returns its index, or -1.  src: PC_PDB_2019 0x140656830
template <>
template <>
unsigned int BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator>::Add<BSPointerHandle<TESObjectREFR> >(BSPointerHandle<TESObjectREFR> aP0)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(Sky::SkyStaticRefData));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<BSPointerHandle<TESObjectREFR> >(uiIndex, 1, aP0);
    }
    return uiIndex;
}
}   // namespace f4m_140656830

// @f4 0x140656910
// Find<Sky::SkyStaticRefData,ArrayEqualFunctor<Sky::SkyStaticRefData,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAllocator,BSPointerHandle<TESObjectREFR,BSUntypedPointerHa   bstarrayalg.h:197
namespace f4m_140656920 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride8FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 2 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140656920

// @f4 0x140656960
// Find<Sky::SkyStaticRefData,BSTArrayHeapAllocator,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >   bstarrayalg.h:220
namespace f4m_140656970 {
struct Entry_140656970
{
    uint32_t key;       // 0x00
    uint32_t value;     // 0x04
};

struct Key_140656970
{
    uint32_t key;
};

struct EntryArray_140656970
{
    uint32_t Find(const Key_140656970* wanted) const;

    Entry_140656970* data;      // 0x00
    uint64_t capacity;          // 0x08
    uint32_t size;              // 0x10
};

uint32_t EntryArray_140656970::Find(const Key_140656970* wanted) const
{
    uint32_t result = 0xFFFFFFFF;
    for (uint32_t i = 0; i < size && result == 0xFFFFFFFF; ++i)
    {
        if (data[i].key == wanted->key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140656970

// @f4 0x1406569b0
// BSTArray<TESObjectSTAT *,BSTArrayHeapAllocator>::ForEach<TESWeather::SkyStaticFunctor>   bstarray.h:688
namespace f4m_1406569c0 {
class Item;

class Visitor
{
public:
    virtual uint32_t unknown000(Item* item);
};

class ItemArray
{
public:
    uint32_t BSTArray_ForEach(Visitor* visitor);

    Item** data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach(Visitor* visitor)
{
    uint32_t result = 1;
    Item** begin = count == 0 ? 0 : data;
    Item** end = count == 0 ? 0 : data + count;
    for (Item** element = begin; element != end; ++element)
    {
        result = visitor->unknown000(*element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1406569c0

// @f4 0x140656a20
// BSTScatterTableKernel<BSTScatterTableTraits<BSMultiBoundNode *,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSMultiBoun   bstscattertable.h:342
namespace f4m_140656a30 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace f4m_140656a30

// @f4 0x140656a90
// BGSLoadGameBuffer::LoadFormID<TESClimate>   bgsloadgamebuffer.h:123
namespace f4m_140656aa0 {
// src: RTTI
class TESClimate : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESClimate; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_2(Reader* reader, TESClimate** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESClimate*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_140656aa0

// @f4 0x140656af0
// BGSLoadGameBuffer::LoadFormID<TESRegion>   bgsloadgamebuffer.h:123
namespace f4m_140656b00 {
// src: RTTI
class TESRegion : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESRegion; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_3(Reader* reader, TESRegion** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESRegion*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_140656b00

// @f4 0x140656b50
// BGSLoadGameBuffer::LoadFormID<TESWeather>   bgsloadgamebuffer.h:123
namespace f4m_140656b60 {
// src: RTTI
class TESWeather : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESWeather; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_4(Reader* reader, TESWeather** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESWeather*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_140656b60

// @f4 0x140656c00
// BSTArray<TESRegion *,BSTArrayHeapAllocator>::BSTArray<TESRegion *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140656c10 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140656c10

// @f4 0x140656c20
// BSTArray<NiPointer<NiTexture>,BSTArrayHeapAllocator>::BSTArray<NiPointer<NiTexture>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140656c30 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140656c30

// @f4 0x140656c40
// BSTArray<Sky::SkyStaticRefData,BSTArrayHeapAllocator>::BSTArray<Sky::SkyStaticRefData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140656c50 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140656c50

// @f4 0x140656c80
// PlayerRegionState::Data::Data   playerregionstate.h:96
namespace f4m_140656c90 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace PlayerRegionState {
// The regions the player is in.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class Data {
public:
    Data();

    BSTArray regions;
    BSTArray sounds;
    void* weather;
    void* music;
    uint32_t count;
    uint32_t unknown44;
    bool changed;
    bool interior;
};

// src: modding community (Buffout 4 PDB)
Data::Data() : weather(0), music(0), count(0), changed(false), interior(false)
{
}
}
}   // namespace f4m_140656c90

// @f4 0x140656d20
// TempLoadGameBuffer::TempLoadGameBuffer
namespace f4m_140656d30 {
extern char DAT_142cc0150;

struct VtableObject {
    void* vtable;
};

void BGSLoadGameBuffer_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* TempLoadGameBuffer_ctor(VtableObject* object)
{
    BGSLoadGameBuffer_ctor(object);
    object->vtable = &DAT_142cc0150;
    return object;
}
}   // namespace f4m_140656d30

// @f4 0x140656d50
// BSSimpleList<ReferenceEffect *>::~BSSimpleList<ReferenceEffect *>   bssimplelist.inl:40
namespace f4m_140656d60 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_dtor_2(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_dtor_2(node);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_140656d60

// @f4 0x140656df0
// BSSimpleList<SkySound *>::~BSSimpleList<SkySound *>   bssimplelist.inl:40
namespace f4m_140656e00 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_dtor(node);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_140656e00

// @f4 0x140656e90
// BSTArray<TESRegion *,BSTArrayHeapAllocator>::~BSTArray<TESRegion *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140656ea0 {
struct TESRegion;  // TESRegion
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESRegion*, BSTArrayHeapAllocator>
struct TESRegionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESRegionPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140656ea0

// @f4 0x140656ed0
// BSTArray<NiPointer<NiTexture>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<NiTexture>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140656ee0 {
struct RefBase_140656ee0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_140656ee0 { RefBase_140656ee0* obj; };

struct ScrapArr_140656ee0 {
    Elem_140656ee0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_2();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_140656ee0::BSTArray_dtor_2() {
    Elem_140656ee0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_140656ee0

// @f4 0x140656f40
// BSTArray<Sky::SkyStaticRefData,BSTArrayHeapAllocator>::~BSTArray<Sky::SkyStaticRefData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140656f50 {
struct Sky_SkyStaticRefData;  // Sky::SkyStaticRefData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator>
struct Sky_SkyStaticRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Sky_SkyStaticRefDataArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140656f50

// @f4 0x140656fa0
// PlayerRegionState::Data::~Data
namespace f4m_140656fb0 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray whose element type needs no destruction.
struct FUN_140656fb0_Array_140125010_140656fb0 {
    ~FUN_140656fb0_Array_140125010_140656fb0()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Two BSTArrays side by side.
struct FUN_140656fb0_ArrayPair_140125010_140656fb0 {
    FUN_140656fb0_Array_140125010_140656fb0 first;
    FUN_140656fb0_Array_140125010_140656fb0 second;
};

void PlayerRegionState_Data_dtor(FUN_140656fb0_ArrayPair_140125010_140656fb0* pair)
{
    pair->second.~FUN_140656fb0_Array_140125010_140656fb0();
    pair->first.~FUN_140656fb0_Array_140125010_140656fb0();
}
}   // namespace f4m_140656fb0

// @f4 0x140657020
// NiPointer<ReferenceEffect>::operator=   nismartpointer.h:143
namespace f4m_140657030 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_140657030

// @f4 0x140657060
// NiPointer<ReferenceEffect>::operator=   nismartpointer.h:155
namespace f4m_140657070 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140657070

// @f4 0x1406571f0
// SkyStaticFindFunctor::operator()   sky.cpp:4196
namespace f4m_140657200 {
uint32_t SkyStaticFindFunctor_op_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x14);
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
        if (!(value3 != value2)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x10) = 1;
            return 0;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_140657200

// @f4 0x140657210
// NiColor::operator+=   nicolor.inl:102
namespace f4m_140657220 {
struct Vector3 { float x,y,z; Vector3& NiColor_op_add(const Vector3& other); };
Vector3& Vector3::NiColor_op_add(const Vector3& other) { x += other.x; y += other.y; z += other.z; return *this; }
}   // namespace f4m_140657220

// @f4 0x140657240
// BSSimpleList<ReferenceEffect *>::`scalar deleting destructor'
namespace f4m_140657250 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140657250 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls140657250* BSSimpleList_scalar_deleting_destructor(int flags);
};

Cls140657250* Cls140657250::BSSimpleList_scalar_deleting_destructor(int flags)
{
    BSSimpleList_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140657250

// @f4 0x1406572a0
// BSSimpleList<SkySound *>::`scalar deleting destructor'
namespace f4m_1406572b0 {
struct Entry;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSSimpleList_dtor(Entry* entry);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

Entry* BSSimpleList_scalar_deleting_destructor_2(Entry* entry, uint32_t flags)
{
    BSSimpleList_dtor(entry);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, entry, false);
    }
    return entry;
}
}   // namespace f4m_1406572b0

// @f4 0x140657300
// NiPointer<NiTexture>::`scalar deleting destructor'
namespace f4m_140657310 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiPointer_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140657310

// @f4 0x140657370
// Sky::`scalar deleting destructor'
namespace f4m_140657380 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void Sky_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* Sky_scalar_deleting_destructor(void* object, uint32_t flags)
{
    Sky_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140657380

// @f4 0x1406573d0
// SkyEffectController::`scalar deleting destructor'
namespace f4m_1406573e0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void SkyEffectController_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* SkyEffectController_scalar_deleting_destructor(void* object, uint32_t flags)
{
    SkyEffectController_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406573e0

// @f4 0x140657430
// TempLoadGameBuffer::`scalar deleting destructor'
namespace f4m_140657440 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSLoadGameBuffer_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TempLoadGameBuffer_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSLoadGameBuffer_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140657440

// @f4 0x1406574a0
// BSSimpleList<SkySound *>::AddHead   bssimplelist.inl:93
namespace f4m_1406574b0 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_1406574b0

// @f4 0x140657540
// BSTArray<NiPointer<NiTexture>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140657550 {
struct NiPointerNiTexture;  // NiPointer<NiTexture>

// BSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator>
struct NiPointerNiTextureArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNiTextureArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NiTexture>) */);
}
}   // namespace f4m_140657550

// @f4 0x140657580
// BSTArray<Sky::SkyStaticRefData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140657590 {
struct Sky_SkyStaticRefData;  // Sky::SkyStaticRefData

// BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator>
struct Sky_SkyStaticRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Sky_SkyStaticRefDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(Sky::SkyStaticRefData) */);
}
}   // namespace f4m_140657590

// @f4 0x1406575c0
// BGSSaveLoadBuffer::AllocateBuffer   bgssaveloadbuffer.h:34
namespace f4m_1406575d0 {
// Per-thread memory context id.
extern __declspec(thread) int etMemContextS;

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state) throw();
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned) throw();

// Sets the thread's memory context for the lifetime of the scope.
struct MemoryContextScope1406575d0 {
    explicit MemoryContextScope1406575d0(int context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope1406575d0() { etMemContextS = saved; }
    int saved;
};

// Allocate `size` bytes from the global heap under memory context 0x58, into `*block`.
void BGSSaveLoadBuffer_AllocateBuffer(void** block, uint32_t size)
{
    MemoryContextScope1406575d0 context(0x58);
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    *block = MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
}
}   // namespace f4m_1406575d0

// @f4 0x140657650
// BGSSaveLoadScrapBuffer::AllocateBuffer   bgssaveloadbuffer.h:85
namespace f4m_140657660 {
class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

// The container being allocated.
struct Self
{
    void* data;               // 0x00
    ScrapHeap* heap;          // 0x08
    uint32_t size;            // 0x10
};

extern "C" void* DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" __declspec(thread) int32_t etMemContextS;

extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern "C" void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, size_t align);

// Allocates the container's storage from the thread scrap heap.
struct ScrapGuard
{
    int32_t old;
    void Begin() { old = etMemContextS; etMemContextS = 0x58; }
    void End() { etMemContextS = old; }
};

extern "C" void BGSSaveLoadScrapBuffer_AllocateBuffer(Self* self, uint32_t size)
{
    self->size = size;
    ScrapGuard guard;
    guard.Begin();
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ScrapHeap* heap = ((MemoryManager*)&DAT_1438cc980)->GetThreadScrapHeap();
    self->heap = heap;
    self->data = ScrapHeap_Allocate(heap, size, 8);
    guard.End();
}
}   // namespace f4m_140657660

// @f4 0x1406576f0
// BSTArray<TESRegion *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140657700 {
struct TESRegion;  // TESRegion

// BSTArray<TESRegion*, BSTArrayHeapAllocator>
struct TESRegionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESRegionPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140657700

// @f4 0x140657720
// BSTArray<NiPointer<NiTexture>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140657730 {
struct RefBase_140657730 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_140657730 {
    RefBase_140657730* obj;
};
struct Elem16_140657730 {
    RefBase_140657730* obj;
    uint64_t unk08;
};

struct ScrapArr_140657730 {
    Elem8_140657730* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_140657730::BSTArray_Clear(bool freeMem) {
    Elem8_140657730* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140657730

// @f4 0x1406577a0
// BSTArray<Sky::SkyStaticRefData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1406577b0 {
struct Sky_SkyStaticRefData;  // Sky::SkyStaticRefData

// BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator>
struct Sky_SkyStaticRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Sky_SkyStaticRefDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1406577b0

// @f4 0x1406577f0
// Sky::ClearSavedWeatherState   sky.h:641
namespace f4m_140657800 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern uint64_t holdBuffer;
extern uint32_t DAT_1459dba28;
extern uint32_t uibufferSize;
extern void Sky_ClearStoredCloudTextures(uint64_t);
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void Sky_ClearSavedWeatherState(uint64_t argument1)
{
  uint64_t value1;

  if ((DAT_1459dba28 & 1) == 0) {
    DAT_1459dba28 = DAT_1459dba28 | 1;
    holdBuffer = 0;
  }
  value1 = holdBuffer;
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
  }
  MemoryManager_Deallocate((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
  holdBuffer = 0;
  uibufferSize = 0;
  Sky_ClearStoredCloudTextures((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140657800

// @f4 0x140657d50
// BGSLoadGameBuffer::CopyBuffer   bgsloadgamebuffer.h:49
namespace f4m_140657d60 {
struct Heap_140657d60;

void ScrapHeap_Deallocate(Heap_140657d60* heap, void* block);

struct Block_140657d60
{
    void BGSSaveLoadScrapBuffer_AllocateBuffer(uint32_t size); // allocates
    void Free()
    {
        if (data)
        {
            ScrapHeap_Deallocate(heap, data);
            data = NULL;
            heap = NULL;
            capacity = 0;
        }
    }
    void Reserve(uint32_t size)
    {
        if (capacity < size)
        {
            Free();
            BGSSaveLoadScrapBuffer_AllocateBuffer(size);
        }
    }

    void*           data;     // 0x00
    Heap_140657d60* heap;     // 0x08
    uint32_t        capacity; // 0x10
};

struct Buffer_140657d60
{
    void BGSLoadGameBuffer_CopyBuffer(const void* source, uint32_t size);

    uint64_t        unk00;
    Block_140657d60 block;    // 0x08
    uint32_t        size;     // 0x20
    uint32_t        position; // 0x24
};

// Replaces the contents with a copy of the source bytes, reallocating when they do not fit, and rewinds.
void Buffer_140657d60::BGSLoadGameBuffer_CopyBuffer(const void* source, uint32_t size)
{
    block.Reserve(size);
    memcpy_s(block.data, size, source, size);
    this->size = size;
    position = 0;
}
}   // namespace f4m_140657d60

// @f4 0x140657de0
// BGSSaveLoadBuffer::CopyBuffer   bgssaveloadbuffer.h:31
namespace f4m_140657df0 {
struct BGSSaveLoadBuffer // src: PDB 1.10.155
{
    char *pBuffer;
};

void __fastcall BGSSaveLoadBuffer_AllocateBuffer(BGSSaveLoadBuffer *buf, unsigned int size); // src: PDB 1.10.155 AllocateBuffer

void __fastcall BGSSaveLoadBuffer_CopyBuffer(BGSSaveLoadBuffer *buf, const char *apBuffer, unsigned int auiSize) // src: PDB 1.10.155 CopyBuffer
{
    BGSSaveLoadBuffer_AllocateBuffer(buf, auiSize);
    memcpy_s(buf->pBuffer, auiSize, apBuffer, auiSize);
}
}   // namespace f4m_140657df0

// @f4 0x140657e30
// BGSSaveLoadScrapBuffer::CopyBuffer   bgssaveloadbuffer.h:65
namespace f4m_140657e40 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, size_t destinationSize, const void* source, size_t count);

// A heap-backed byte buffer: data, owning heap, capacity.
struct Buffer140657e40 {
    void* data;         // 00
    void* heap;         // 08
    uint32_t capacity;  // 10

    void BGSSaveLoadScrapBuffer_CopyBuffer(const void* source, uint32_t size);
};
// Free a block from a heap.
void ScrapHeap_Deallocate(void* heap, void* block);
// Allocate a block of at least `size` bytes.
void BGSSaveLoadScrapBuffer_AllocateBuffer(Buffer140657e40* buffer, uint32_t size);

// Copy `size` bytes from `source` into the buffer, reallocating when it is too small.
void Buffer140657e40::BGSSaveLoadScrapBuffer_CopyBuffer(const void* source, uint32_t size)
{
    if (capacity < size)
    {
        if (data != NULL)
        {
            ScrapHeap_Deallocate(heap, data);
            data = NULL;
            heap = NULL;
            capacity = 0;
        }
        BGSSaveLoadScrapBuffer_AllocateBuffer(this, size);
    }
    memcpy_s(data, size, source, size);
}
}   // namespace f4m_140657e40

// @f4 0x140657eb0
// BSTArray<NiPointer<NiTexture>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140657ec0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_140657ec0

// @f4 0x140657f80
// BSTScatterTableKernel<BSTScatterTableTraits<BSMultiBoundNode *,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSMultiBoun   bstscattertable.h:301
namespace f4m_140657f90 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_2(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140657f90

// @f4 0x140657fe0
// BSTScatterTableBase<BSTScatterTableTraits<BSMultiBoundNode *,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSMultiBoundN   bstscattertable.h:1133
namespace f4m_140657ff0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_140657ff0

// @f4 0x140658120
// BGSSaveGameBuffer::GetBuffer   bgssavegamebuffer.h:52
namespace f4m_140658130 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BGSSaveGameBuffer_GetBuffer(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140658130

// @f4 0x140658130
// Sky::GetClouds   sky.h:451
namespace f4m_140658140 {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void* Sky_GetClouds(Obj* self) { return self->m_value; }
}   // namespace f4m_140658140

// @f4 0x140658140
// Clouds::GetCloudsGeo   clouds.h:84
namespace f4m_140658150 {
struct Object_140658150
{
    void* Clouds_GetCloudsGeo(int32_t index) const;

    uint8_t unk00[0x10];
    void* items[1]; // 0x10
};

// Returns the item at the index.
void* Object_140658150::Clouds_GetCloudsGeo(int32_t index) const
{
    return items[index];
}
}   // namespace f4m_140658150

// @f4 0x140658150
// TESWeather::GetColor   tesweather.h:360
namespace f4m_140658160 {
// Reasoned: a table of 32-bit values with 8 columns at 0xac8.
struct FUN_140658160_Object
{
    int32_t TESWeather_GetColor(int32_t row, int32_t column) const;

    uint8_t unk000[0xac8];
    int32_t values[1][8]; // 0xac8
};

int32_t FUN_140658160_Object::TESWeather_GetColor(int32_t row, int32_t column) const
{
    return values[row][column];
}
}   // namespace f4m_140658160

// @f4 0x140658170
// Sky::GetCurrentRoomLightingTemplate   sky.h:211
namespace f4m_140658180 {
struct HandleRefObject_140658180
{
    virtual void Unknown00();
    virtual void DeleteThis();          // 0x08
    volatile long refCount;             // 0x08 in this base: low 10 bits are the count

    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Reference_140658180
{
    char pad000[0x20];
    HandleRefObject_140658180 handleRef;   // 0x20
    char pad030[0x100 - 0x30];
    void* parent;                          // 0x100
};

struct RefGuard_140658180
{
    Reference_140658180* ptr;
    explicit RefGuard_140658180(Reference_140658180* p) : ptr(p) {}
    ~RefGuard_140658180() throw()
    {
        if (ptr)
            ptr->handleRef.DecRef();
    }
};

struct Owner_140658180
{
    char pad00[0x30];
    uint32_t handle;                       // 0x30
};

void BSPointerHandleManagerInterface_GetSmartPointer(uint32_t* handle, Reference_140658180** reference) throw();
void* ExtraDataList_GetRoomLightingTemplate(void* parent) throw();

void* Sky_GetCurrentRoomLightingTemplate(Owner_140658180* owner)
{
    Reference_140658180* found = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&owner->handle, &found);
    RefGuard_140658180 reference(found);
    if (reference.ptr)
        return ExtraDataList_GetRoomLightingTemplate(reference.ptr->parent);
    return 0;
}
}   // namespace f4m_140658180

// @f4 0x140658200
// Sky::GetEndSunsetColors   sky.h:776
namespace f4m_140658210 {
struct Object_140658210
{
    uint8_t unk00[0x40];             
    uint8_t* unk40;                  
    uint8_t unk48[0x394 - 0x48];     
    uint32_t flags;                  
};

extern float DAT_142c5b74c;
extern float DAT_143718c00;
extern float DAT_142cc0210;
extern float DAT_1459db914;
extern float DAT_1459dba14;

float Sky_GetEndSunsetColors(Object_140658210* state)
{
    uint32_t flags = state->flags;
    if ((flags & 0x4000) == 0)
        return DAT_1459dba14;

    if ((flags & 0x1000) != 0 && state->unk40 != 0)
    {
        uint8_t value = state->unk40[0x83];
        DAT_1459db914 = (float)(int)value * DAT_142c5b74c;
        state->flags &= 0xffffefff;
    }

    float total = DAT_143718c00 + DAT_1459db914;
    if (total > DAT_142cc0210)
    {
        *(uint32_t*)&DAT_1459dba14 = 0x41bfeb85u;
        state->flags &= 0xffffbfff;
        return DAT_1459dba14;
    }

    DAT_1459dba14 = total;
    state->flags &= 0xffffbfff;
    return DAT_1459dba14;
}
}   // namespace f4m_140658210

// @f4 0x1406582a0
// TESWeather::GetFogColorScale   tesweather.h:366
namespace f4m_1406582b0 {
class TESWeather {
public:
    enum ColorType { FogNear = 1, FogFar = 12, FogHighNear = 17, FogHighFar = 18 };
    enum ColorTime : int;
    float GetFogColorScale(ColorType aeColorType, ColorTime aeColorTime);
private:
    enum { FogScaleRowCount = 4 };
    unsigned char precedingWeatherData[0xd28];
    float FogColorScales[FogScaleRowCount][8];
};

// src: PC_PDB_2019 0x1406582b0
float TESWeather::GetFogColorScale(ColorType aeColorType, ColorTime aeColorTime)
{
    unsigned int row = 0;
    switch (aeColorType) {
    case FogNear: break;
    case FogFar: row = 1; break;
    case FogHighNear: row = 2; break;
    case FogHighFar: row = 3; break;
    default: row = FogScaleRowCount; break;
    }

    return row < FogScaleRowCount ? FogColorScales[row][aeColorTime] : 1.0f;
}
}   // namespace f4m_1406582b0

// @f4 0x1406582f0
// TESWeather::GetFogData   tesweather.h:306
namespace f4m_140658300 {
// Reasoned: value i of the float array at 0xa80.
struct FUN_140658300_Object
{
    float TESWeather_GetFogData(int32_t index) const;

    uint8_t unk000[0xa80];
    float   values[1]; // 0xa80
};

float FUN_140658300_Object::TESWeather_GetFogData(int32_t index) const
{
    return values[index];
}
}   // namespace f4m_140658300

// @f4 0x140658300
// TESWeather::GetGodRays   tesweather.h:328
namespace f4m_140658310 {
struct TargetStruct
{
    uint8_t unk00[0xe38];
    uint64_t data[8];
};

extern "C" uint64_t TESWeather_GetGodRays(TargetStruct* self, uint32_t index)
{
    if (index < 8)
    {
        return self->data[index];
    }

    return 0;
}
}   // namespace f4m_140658310

// @f4 0x140658320
// Sky::GetHideSky   sky.h:517
namespace f4m_140658330 {
// An object with packed flags at +0x394.  src: reasoned name
struct Flags {
    char unknown000[0x394];
    uint32_t bits;

    uint32_t Sky_GetHideSky() const;
};

// The 1-bit field at bit 7.
uint32_t Flags::Sky_GetHideSky() const
{
    return (bits >> 7) & 1;
}
}   // namespace f4m_140658330

// @f4 0x140658330
// TESWeather::GetImageSpace   tesweather.h:316
namespace f4m_140658340 {
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436d1318[];
extern unsigned char DAT_1436cb140[];

uint64_t TESWeather_GetImageSpace(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8) + 0xdf8);
    if (value1 != 0) {
        return value1;
    }
    const uint64_t callResult1 = TESForm_GetFormByNumericID(0x167);
    const uint64_t callResult2 = RTDynamicCast(callResult1, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436d1318), 0);
    return callResult2;
}
}   // namespace f4m_140658340

// @f4 0x140658530
// TempLoadGameBuffer::GetVersion   sky.cpp:4367
namespace f4m_140658540 {
unsigned char TempLoadGameBuffer_GetVersion(void* self)
{
    return 0xFF;
}
}   // namespace f4m_140658540

// @f4 0x140658540
// TESClimate::GetVolatilityIndex   tesclimate.h:116
namespace f4m_140658550 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x84.
uint8_t TESClimate_GetVolatilityIndex(void* object)
{
    return *reinterpret_cast<uint8_t*>(static_cast<char*>(object) + 0x84);
}
}   // namespace f4m_140658550

// @f4 0x140658550
// TESClimate::GetWeatherOfType   tesclimate.h:121
namespace f4m_140658560 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void TESWeatherList_GetWeatherOfType(void*);

void TESClimate_GetWeatherOfType(Object* apArg1)
{
    TESWeatherList_GetWeatherOfType(&apArg1->m50);
}
}   // namespace f4m_140658560

// @f4 0x140658560
// BSTScatterTableKernel<BSTScatterTableTraits<BSMultiBoundNode *,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSMultiBoun   bstscattertable.h:215
namespace f4m_140658570 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_140658570

// @f4 0x140658580
// SkySound::IsFlaggedToBeKilled   sky.h:140
namespace f4m_140658590 {
// Reasoned: the top bit of the word at 0x1c.
struct FUN_140658590_Object
{
    bool SkySound_IsFlaggedToBeKilled() const;

    uint8_t  unk00[0x1c];
    uint32_t flags; // 0x1c
};

bool FUN_140658590_Object::SkySound_IsFlaggedToBeKilled() const
{
    return (flags & 0x80000000) > 0;
}
}   // namespace f4m_140658590

// @f4 0x140658590
// Sky::SkyStaticRefData::IsValidForCurrentWeather   sky.h:407
namespace f4m_1406585a0 {
struct Object_1406585a0
{
    bool Sky_SkyStaticRefData_IsValidForCurrentWeather() const;

    uint8_t unk00[0x4];
    uint8_t flags; // 0x04
};

// Whether flag bit 0 is set.
bool Object_1406585a0::Sky_SkyStaticRefData_IsValidForCurrentWeather() const
{
    return (flags & 1) != 0;
}
}   // namespace f4m_1406585a0

// @f4 0x1406585a0
// Sky::SkyStaticRefData::IsValidForLastWeather   sky.h:410
namespace f4m_1406585b0 {
struct Object_1406585b0
{
    uint32_t Sky_SkyStaticRefData_IsValidForLastWeather() const;

    uint8_t unk00[0x4];
    uint8_t unkBits : 1; // 0x04
    uint8_t flag : 1;    // bit 1
};

// Returns flag bit 1.
uint32_t Object_1406585b0::Sky_SkyStaticRefData_IsValidForLastWeather() const
{
    return flag;
}
}   // namespace f4m_1406585b0

// @f4 0x1406585b0
// BSTArray<Sky::SkyStaticRefData,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1406585c0 {
struct Sky_SkyStaticRefData;  // Sky::SkyStaticRefData

// BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator>
struct Sky_SkyStaticRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Sky_SkyStaticRefDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(Sky::SkyStaticRefData) */);
}
}   // namespace f4m_1406585c0

// @f4 0x1406585f0
// TESWeather::QAurora   tesweather.h:439
namespace f4m_140658600 {
extern "C" {
    int32_t BSFixedString_QLength(void* param_rcx);
}

extern "C" bool TESWeather_QAurora(void* param_rcx)
{
    void* target = (void*)((uintptr_t)param_rcx + 0xF80);
    int32_t result = BSFixedString_QLength(target);

    return (result != 0);
}
}   // namespace f4m_140658600

// @f4 0x140658780
// BSSimpleList<ReferenceEffect *>::RemoveAll   bssimplelist.inl:19
namespace f4m_140658790 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSSimpleList_RemoveAll(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace f4m_140658790

// @f4 0x140658850
// BSSimpleList<SkySound *>::RemoveAll   bssimplelist.inl:19
namespace f4m_140658860 {
struct ListNode
{
    void* item;
    ListNode* next;
};

struct ItemList
{
    void* current;
    ListNode* head;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* BSSimpleList_scalar_deleting_destructor_2(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void BSSimpleList_RemoveAll_2(ItemList* list, NodeCallback callback, void* context)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (callback != NULL)
            callback(list->head, context);
        else if (list->head != NULL)
            BSSimpleList_scalar_deleting_destructor_2(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace f4m_140658860

// @f4 0x1406588e0
// BSTArray<Sky::SkyStaticRefData,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1406588f0 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1406588f0

// @f4 0x140658970
// BGSSaveLoadScrapBuffer::SetBufferSize   bgssaveloadbuffer.h:71
namespace f4m_140658980 {
extern "C" void ScrapHeap_Deallocate(void* allocator, void* data);
extern "C" void BGSSaveLoadScrapBuffer_AllocateBuffer(void* self, uint32_t count);

struct Container_140658980 {
    void* data;
    void* allocator;
    uint32_t capacity;
};

extern "C" void BGSSaveLoadScrapBuffer_SetBufferSize(Container_140658980* self, uint32_t count)
{
    if (self->capacity < count) {
        void* data = self->data;
        if (data != nullptr) {
            ScrapHeap_Deallocate(self->allocator, data);
            self->data = nullptr;
            self->allocator = nullptr;
            self->capacity = 0;
        }
        BGSSaveLoadScrapBuffer_AllocateBuffer(self, count);
    }
}
}   // namespace f4m_140658980

// @f4 0x1429da560
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429da570 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429da570

// @f4 0x1429da590
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429da5a0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429da5a0

// @f4 0x1429da5a0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_1429da5b0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429da5b0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_1429da5b0

// @f4 0x1429da5f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429da600 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429da600

// @f4 0x1429da600
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429da610 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429da610

// @f4 0x1429da610
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429da620 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429da620

// @f4 0x1429da620
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429da630 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429da630

// @f4 0x1429da630
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429da640 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429da640

// @f4 0x1429da640
// `dynamic initializer for 'Sky::fDaytimeColorExtension''   sky.cpp:125
namespace f4m_1429da650 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting Sky_fDaytimeColorExtension;
void SettingDestructor_fDaytimeColorExtension();
int atexit_f(void (*apFunc)());

// src: STRING "fDaytimeColorExtension"
void InitGameSetting_fDaytimeColorExtension()
{
    GameSettingCollection::Register(&Sky_fDaytimeColorExtension, 0.5f);
    atexit_f(SettingDestructor_fDaytimeColorExtension);
}
}   // namespace f4m_1429da650

// @f4 0x1429da6b0
// BSAttachTechniques::`dynamic initializer for 'AttachTechniqueM''   bsattachtechniques.h:86
namespace f4m_1429da6c0 {
extern uint8_t BSAttachTechniques_destroy_AttachTechniqueM;
void* atexit_f(void*);

void* BSAttachTechniques_init_AttachTechniqueM(void) {
    return atexit_f(&BSAttachTechniques_destroy_AttachTechniqueM);
}
}   // namespace f4m_1429da6c0

// @f4 0x1429da6c0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429da6d0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429da6d0

// @f4 0x1429da6e0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429da6f0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429da6f0

// @f4 0x1429da700
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429da710 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429da710

// @f4 0x1429da710
// `dynamic initializer for 'VertibirdWeather_DO''   sky.cpp:168
namespace f4m_1429da720 {
extern unsigned char VertibirdWeather_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_VertibirdWeather_DO();

void init_VertibirdWeather_DO()
{
    BGSDefaultObject_ctor(VertibirdWeather_DO_f, "VertibirdWeather_DO", 0x39, "Weather override for when the player is riding a Vertibird.");
    atexit_f(destroy_VertibirdWeather_DO);
}
}   // namespace f4m_1429da720

// @f4 0x1429da810
// `dynamic initializer for 'bPrecipitationOcclusion''   sky.cpp:143
namespace f4m_1429da820 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_pCollection_2;   // the INIPrefSettingCollection singleton
extern Setting bPrecipitationOcclusion_f;   // INIPrefSetting "bPrecipitationOcclusion:Display"
void SettingT_InitCollection_2();   // creates the INIPrefSettingCollection singleton on first use
void destroy_bPrecipitationOcclusion();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "bPrecipitationOcclusion:Display": registers it with the INIPrefSettingCollection.
// src: STRING "bPrecipitationOcclusion:Display" (the key of the setting at bPrecipitationOcclusion_f)
void InitINIPrefSetting_bPrecipitationOcclusion_Display()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(&bPrecipitationOcclusion_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_bPrecipitationOcclusion);
}
}   // namespace f4m_1429da820

// @f4 0x1429daa30
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429daa40 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429daa40

// @f4 0x1429daa50
// `dynamic initializer for 'fFullDepthReciprocal''   sky.cpp:177
namespace f4m_1429daa60 {
extern float DAT_143718e58;
extern float fFullDepthReciprocal_f;

float init_fFullDepthReciprocal()
{
    fFullDepthReciprocal_f = 1.0f / DAT_143718e58;
    return 1.0f / DAT_143718e58;
}
}   // namespace f4m_1429daa60

// @f4 0x1429dad10
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429dad20 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429dad20

// @f4 0x1429daf60
// `dynamic initializer for 'fSecundaZOffset''   sky.cpp:105
namespace f4m_1429daf70 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fSecundaZOffset_f;
void SettingDestructor_fSecundaZOffset();
int atexit_f(void (*apFunc)());

// src: STRING "fSecundaZOffset"
void InitGameSetting_fSecundaZOffset()
{
    GameSettingCollection::Register(&fSecundaZOffset_f, 50.0f);
    atexit_f(SettingDestructor_fSecundaZOffset);
}
}   // namespace f4m_1429daf70

// @f4 0x1429db040
// `dynamic initializer for 'fSkyStaticFadeStart''   sky.cpp:139
namespace f4m_1429db050 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection_3();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection_3;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_3();
    SettingT_pCollection_3->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fSkyStaticFadeStart_f;
void DestroyINISetting_fSkyStaticFadeStart_Weather();
int atexit_f(void (*apFunc)());

// src: STRING "fSkyStaticFadeStart:Weather"
void InitINISetting_fSkyStaticFadeStart_Weather()
{
    INISettingCollection::Register(&fSkyStaticFadeStart_f, 20000.0f);
    atexit_f(DestroyINISetting_fSkyStaticFadeStart_Weather);
}
}   // namespace f4m_1429db050

// @f4 0x1429db0b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429db0c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429db0c0

// @f4 0x1429db0d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429db0e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429db0e0

// @f4 0x1429db840
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429db850 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459dba04;
extern float DAT_1459dba08;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459dba04 = fBS2HkScaleSC_f;
	DAT_1459dba08 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429db850

// @f4 0x1429db870
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429db880 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459db9f4;
extern float DAT_1459db9f8;

// Copies the default value into the three components.  src: reasoned name
void Globals_InitDefaultVector()
{
    float value = fHk2BSScaleSC;
    vHk2BSScaleSC_f = value;
    DAT_1459db9f4 = value;
    DAT_1459db9f8 = value;
}
}   // namespace f4m_1429db880

// @f4 0x142b70ab0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b70ac0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b70ac0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b70ac0

// @f4 0x142b70b10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b70b20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b70b20

// @f4 0x142b70b20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b70b30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b70b30

// @f4 0x142b70b30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b70b40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b70b40

// @f4 0x142b70b40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b70b50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b70b50

// @f4 0x142b70b50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b70b60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b70b60

// @f4 0x142b70b60
// `dynamic atexit destructor for 'Sky::fDaytimeColorExtension''
namespace f4m_142b70b70 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fDaytimeColorExtension" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Sky_fDaytimeColorExtension;

void SettingDestructor_fDaytimeColorExtension()
{
    Sky_fDaytimeColorExtension = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&Sky_fDaytimeColorExtension);

    Setting_dtor(&Sky_fDaytimeColorExtension);
}
}   // namespace f4m_142b70b70

// @f4 0x142b70ba0
// BSAttachTechniques::`dynamic atexit destructor for 'AttachTechniqueM''
namespace f4m_142b70bb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143718c60;
void BSTScatterTableBase_dtor(void *object);

void BSAttachTechniques_destroy_AttachTechniqueM_2() { BSTScatterTableBase_dtor(&DAT_143718c60); }
}   // namespace f4m_142b70bb0

// @f4 0x142b70bb0
// `dynamic atexit destructor for 'VertibirdWeather_DO''
namespace f4m_142b70bc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VertibirdWeather_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_VertibirdWeather_DO() { BGSDefaultObject_dtor(&VertibirdWeather_DO_f); }
}   // namespace f4m_142b70bc0

// @f4 0x142b70c40
// `dynamic atexit destructor for 'bPrecipitationOcclusion''
namespace f4m_142b70c50 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "bPrecipitationOcclusion:Display" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *bPrecipitationOcclusion_f;

void SettingDestructor_bPrecipitationOcclusion_Display()
{
    bPrecipitationOcclusion_f = &DAT_142c556f0;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&bPrecipitationOcclusion_f);

    Setting_dtor(&bPrecipitationOcclusion_f);
}
}   // namespace f4m_142b70c50

// @f4 0x142b71040
// `dynamic atexit destructor for 'fSecundaZOffset''
namespace f4m_142b71050 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fSecundaZOffset" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fSecundaZOffset_f;

void SettingDestructor_fSecundaZOffset()
{
    fSecundaZOffset_f = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&fSecundaZOffset_f);

    Setting_dtor(&fSecundaZOffset_f);
}
}   // namespace f4m_142b71050

// @f4 0x142b710c0
// `dynamic atexit destructor for 'fSkyStaticFadeStart''
namespace f4m_142b710d0 {
class Setting;

void SettingT_InitCollection_3();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection_3;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_3();
        SettingT_pCollection_3->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fSkyStaticFadeStart:Weather".
extern SettingT<INISettingCollection> fSkyStaticFadeStart_f;

// Exit-time destructor of the INI setting "fSkyStaticFadeStart:Weather".  src: STRING "fSkyStaticFadeStart:Weather" (the setting's key)
void DestroyINISetting_fSkyStaticFadeStart_Weather()
{
    fSkyStaticFadeStart_f.~SettingT();
}
}   // namespace f4m_142b710d0
