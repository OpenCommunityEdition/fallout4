#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "Setting.h"
#include <math.h>
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "BSFixedString.h"
#include <stdlib.h>

// @f4 0x1404883e0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1404883f0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1404883f0

// @f4 0x140488400
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140488410 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140488410

// @f4 0x140488440
// WaterShaderData::WaterShaderData   teswaterform.cpp:108
namespace f4m_140488450 {
void WaterShaderData_Initialize(void* apThis);

void* WaterShaderData_ctor(void* apThis)
{
	WaterShaderData_Initialize(apThis);
	return apThis;
}
}   // namespace f4m_140488450

// @f4 0x140488460
// WaterShaderData::Initialize   teswaterform.cpp:113
namespace f4m_140488470 {
// src: PC_PDB_2019 0x140488470

class WaterShaderData
{
public:
    void Initialize();

    float         MaxDepth;                  // 0x00
    unsigned int  ShallowWaterColor;         // 0x04
    unsigned int  DeepWaterColor;            // 0x08
    float         ShallowFogColorRange;      // 0x0c
    float         DeepFogColorRange;         // 0x10
    float         ShallowAlpha;              // 0x14
    float         DeepAlpha;                 // 0x18
    float         ShallowFogAlphaRange;      // 0x1c
    float         DeepFogAlphaRange;         // 0x20
    unsigned int  UnderwaterFogColor;        // 0x24
    float         UnderwaterFogAmount;       // 0x28
    float         UnderwaterFogDistNear;     // 0x2c
    float         UnderwaterFogDistFar;      // 0x30
    float         NormalMagnitude;           // 0x34
    float         NormalFalloffShallow;      // 0x38
    float         NormalFalloffDeep;         // 0x3c
    float         ReflectionAmount;          // 0x40
    float         FresnelAmount;             // 0x44
    float         SurfaceEffectFalloff;      // 0x48
    float         DisplacementForce;         // 0x4c
    float         DisplacementVelocity;      // 0x50
    float         DisplacementFalloff;       // 0x54
    float         DisplacementDampener;      // 0x58
    float         DisplacementSize;          // 0x5c
    unsigned int  ReflectionWaterColor;      // 0x60
    float         SunSpecularPower;          // 0x64
    float         SunSpecularMagnitude;      // 0x68
    float         SunSparklePower;           // 0x6c
    float         SunSparkleMagnitude;       // 0x70
    float         LightRadius;               // 0x74
    float         LightBrightness;           // 0x78
    float         Shininess;                 // 0x7c
    float         NoiseWindDirectionA[3];    // 0x80
    float         NoiseWindSpeedA[3];        // 0x8c
    float         AmplitudeA[3];             // 0x98
    float         UVScaleA[3];               // 0xa4
    float         NoiseFalloff[3];           // 0xb0
    float         SiltAmount;                // 0xbc
    unsigned int  LightSiltColor;            // 0xc0
    unsigned int  DarkSiltColor;             // 0xc4
    bool          SsrEnabled;                // 0xc8
};

void WaterShaderData::Initialize()
{
    UnderwaterFogDistNear = 0.0f;
    MaxDepth = 8192.0f;
    ShallowWaterColor = 0x00808000;
    DeepWaterColor = 0x00190000;
    ShallowFogColorRange = 0.6f;
    DeepFogColorRange = 0.3f;
    ShallowAlpha = 0.0f;
    DeepAlpha = 1.0f;
    ShallowFogAlphaRange = 1.0f;
    DeepFogAlphaRange = 0.5f;
    UnderwaterFogColor = 0x00808000;
    UnderwaterFogDistFar = 1000.0f;
    UnderwaterFogAmount = 1.0f;
    NormalMagnitude = 0.5f;
    NormalFalloffShallow = 1.0f;
    NormalFalloffDeep = 0.75f;
    ReflectionAmount = 0.5f;
    FresnelAmount = 0.025f;
    SurfaceEffectFalloff = 0.9f;
    DisplacementForce = 0.4f;
    DisplacementVelocity = 0.6f;
    DisplacementFalloff = 0.985f;
    DisplacementDampener = 10.0f;
    DisplacementSize = 0.05f;
    ReflectionWaterColor = 0x00ffffff;
    SunSpecularPower = 50.0f;
    SunSpecularMagnitude = 1.0f;
    SunSparklePower = 1.0f;
    SunSparkleMagnitude = 1.0f;
    LightRadius = 100000.0f;
    LightBrightness = 1.0f;
    Shininess = 100.0f;
    NoiseWindDirectionA[1] = 0.0f;
    NoiseWindDirectionA[2] = 0.0f;
    NoiseWindDirectionA[0] = 0.0f;
    NoiseWindSpeedA[1] = 0.0f;
    NoiseWindSpeedA[2] = 0.0f;
    NoiseWindSpeedA[0] = 0.0f;
    AmplitudeA[1] = 0.0f;
    AmplitudeA[2] = 0.0f;
    AmplitudeA[0] = 0.0f;
    UVScaleA[2] = 100.0f;
    UVScaleA[1] = 100.0f;
    UVScaleA[0] = 100.0f;
    NoiseFalloff[2] = 300.0f;
    NoiseFalloff[1] = 300.0f;
    NoiseFalloff[0] = 300.0f;
    SiltAmount = 0.0f;
    LightSiltColor = 0xffffffff;
    DarkSiltColor = 0;
    SsrEnabled = true;
}
}   // namespace f4m_140488470

// @f4 0x1404885c0
// WaterShaderData::LoadFrom   teswaterform.cpp:726
namespace f4m_1404885d0 {
struct WaterVisualData {
    float depthAmount;
    uint32_t shallowColor;
    uint32_t deepColor;
    float shallowColorRange;
    float deepColorRange;
    float shallowAlpha;
    float deepAlpha;
    float shallowAlphaRange;
    float deepAlphaRange;
    uint32_t underwaterColor;
    float underwaterFogAmount;
    float underwaterFogNear;
    float underwaterFogFar;
    float normalMagnitude;
    float shallowNormalFalloff;
    float deepNormalFalloff;
    float reflectivity;
    float fresnel;
    float surfaceEffectFalloff;
    float displacementForce;
    float displacementVelocity;
    float displacementFalloff;
    float displacementDamping;
    float displacementStartSize;
    uint32_t reflectionColor;
    float sunSpecularPower;
    float sunSpecularMagnitude;
    float sunSparklePower;
    float sunSparkleMagnitude;
    float interiorSpecularRadius;
    float interiorSpecularBrightness;
    float interiorSpecularPower;
    float layer1WindDirection;
    float layer2WindDirection;
    float layer3WindDirection;
    float layer1WindSpeed;
    float layer2WindSpeed;
    float layer3WindSpeed;
    float layer1Amplitude;
    float layer2Amplitude;
    float layer3Amplitude;
    float layer1UvScale;
    float layer2UvScale;
    float layer3UvScale;
    float layer1NoiseFalloff;
    float layer2NoiseFalloff;
    float layer3NoiseFalloff;
    float siltAmount;
    uint32_t siltLightColor;
    uint32_t siltDarkColor;
    uint8_t screenSpaceReflections;
};

struct WaterRecordReader {
    const uint8_t* buffer;
    uint32_t size;
    const uint8_t* cursor;
    uint16_t formVersion;

    template <class T>
    void Read(T& value)
    {
        uint8_t* bytes = reinterpret_cast<uint8_t*>(&value);
        for (size_t index = 0; index < sizeof(value); ++index) {
            bytes[index] = *cursor;
            ++cursor;
        }
    }

    void Skip(size_t count)
    {
        cursor += count;
    }

    bool HasData() const
    {
        return static_cast<uint32_t>(cursor - buffer) < size;
    }
};

void WaterShaderData_LoadFrom(WaterVisualData* water, WaterRecordReader& reader)
{
    if (reader.formVersion < 120) {
        reader.Skip(16);
        reader.Read(water->sunSpecularPower);
        reader.Read(water->reflectivity);
        reader.Read(water->fresnel);
        reader.Skip(12);
        reader.Read(water->shallowColor);
        reader.Read(water->deepColor);
        reader.Read(water->reflectionColor);
        // Skip the two-byte legacy header and its 22-byte payload.
        const uint8_t* legacyCursor = reader.cursor;
        for (size_t byte = 0; byte < sizeof(uint16_t); ++byte) {
            reader.cursor = ++legacyCursor;
        }
        reader.cursor = legacyCursor + 22;
        reader.Read(water->displacementForce);
        reader.Read(water->displacementVelocity);
        reader.Read(water->displacementFalloff);
        reader.Read(water->displacementDamping);
        reader.Read(water->displacementStartSize);
        reader.Read(water->layer1NoiseFalloff);
        reader.Read(water->layer1WindDirection);
        reader.Read(water->layer2WindDirection);
        reader.Read(water->layer3WindDirection);
        reader.Read(water->layer1WindSpeed);
        reader.Read(water->layer2WindSpeed);
        reader.Read(water->layer3WindSpeed);
        reader.Read(water->layer2NoiseFalloff);
        reader.Read(water->layer3NoiseFalloff);
        reader.Skip(8);
        reader.Read(water->underwaterFogAmount);
        reader.Read(water->underwaterFogNear);
        reader.Read(water->underwaterFogFar);
        reader.Skip(4);
        reader.Read(water->interiorSpecularPower);
        reader.Skip(4);
        reader.Read(water->interiorSpecularRadius);
        reader.Read(water->interiorSpecularBrightness);
        reader.Read(water->layer1UvScale);
        reader.Read(water->layer2UvScale);
        reader.Read(water->layer3UvScale);
        reader.Read(water->layer1Amplitude);
        reader.Read(water->layer2Amplitude);
        reader.Read(water->layer3Amplitude);
        reader.Skip(4);
        reader.Read(water->sunSparkleMagnitude);
        reader.Read(water->sunSpecularMagnitude);
        reader.Skip(16);
        reader.Read(water->sunSparklePower);
        return;
    }

    reader.Read(water->depthAmount);
    reader.Read(water->shallowColor);
    reader.Read(water->deepColor);
    reader.Read(water->shallowColorRange);
    reader.Read(water->deepColorRange);
    reader.Read(water->shallowAlpha);
    reader.Read(water->deepAlpha);
    reader.Read(water->shallowAlphaRange);
    reader.Read(water->deepAlphaRange);
    reader.Read(water->underwaterColor);
    reader.Read(water->underwaterFogAmount);
    reader.Read(water->underwaterFogNear);
    reader.Read(water->underwaterFogFar);
    reader.Read(water->normalMagnitude);
    reader.Read(water->shallowNormalFalloff);
    reader.Read(water->deepNormalFalloff);
    reader.Read(water->reflectivity);
    reader.Read(water->fresnel);
    reader.Read(water->surfaceEffectFalloff);
    reader.Read(water->displacementForce);
    reader.Read(water->displacementVelocity);
    reader.Read(water->displacementFalloff);
    reader.Read(water->displacementDamping);
    reader.Read(water->displacementStartSize);
    reader.Read(water->reflectionColor);
    reader.Read(water->sunSpecularPower);
    reader.Read(water->sunSpecularMagnitude);
    reader.Read(water->sunSparklePower);
    reader.Read(water->sunSparkleMagnitude);
    reader.Read(water->interiorSpecularRadius);
    reader.Read(water->interiorSpecularBrightness);
    reader.Read(water->interiorSpecularPower);
    reader.Read(water->layer1WindDirection);
    reader.Read(water->layer2WindDirection);
    reader.Read(water->layer3WindDirection);
    reader.Read(water->layer1WindSpeed);
    reader.Read(water->layer2WindSpeed);
    reader.Read(water->layer3WindSpeed);
    reader.Read(water->layer1Amplitude);
    reader.Read(water->layer2Amplitude);
    reader.Read(water->layer3Amplitude);
    reader.Read(water->layer1UvScale);
    reader.Read(water->layer2UvScale);
    reader.Read(water->layer3UvScale);
    reader.Read(water->layer1NoiseFalloff);
    reader.Read(water->layer2NoiseFalloff);
    reader.Read(water->layer3NoiseFalloff);

    if (reader.HasData()) {
        reader.Read(water->siltAmount);
        reader.Read(water->siltLightColor);
        reader.Read(water->siltDarkColor);
        if (reader.HasData())
            reader.Read(water->screenSpaceReflections);
    }
}
}   // namespace f4m_1404885d0

// @f4 0x140489cc0
// TESWaterForm::~TESWaterForm   teswaterform.cpp:205
namespace f4m_140489cd0 {
struct TESWaterForm;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct TESWaterForm
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    unsigned char m28; // +0x28
    uint8_t pad29[0x3f];
    unsigned char m68; // +0x68
    uint8_t pad69[0xf];
    unsigned char m78; // +0x78
    uint8_t pad79[0xf];
    unsigned char m88; // +0x88
    uint8_t pad89[0x147];
    Object2* m1d0; // +0x1d0
    Object3* m1d8; // +0x1d8
    Object4* m1e0; // +0x1e0
    Object5* pPlaceableAutoWater; // +0x1e8
    Object6* pPlaceableLODWater; // +0x1f0
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void* vf0(int);
};

struct Object6
{
    virtual void* vf0(int);
};


extern unsigned char DAT_142c4bf38[];
extern unsigned char DAT_142c8a028[];
extern unsigned char DAT_142c8a288[];
void TESForm_dtor(void*);
void* TESTexture_dtor(void*);
void* BSFixedStringCS_dtor(void*);

void TESWaterForm_dtor(TESWaterForm* apThis)
{
    apThis->m0 = DAT_142c8a028;
    apThis->m20 = DAT_142c8a288;
    if (apThis->m1d0 != 0)
    {
        Object2* value = apThis->m1d0;
        apThis->m1d0 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apThis->m1d8 != 0)
    {
        Object3* value3 = apThis->m1d8;
        apThis->m1d8 = 0;
        if (_InterlockedDecrement((long*)&value3->m8) == 0)
        {
            value3->vf1();
        }
    }
    if (apThis->m1e0 != 0)
    {
        Object4* value5 = apThis->m1e0;
        apThis->m1e0 = 0;
        if (_InterlockedDecrement((long*)&value5->m8) == 0)
        {
            value5->vf1();
        }
    }
    if (apThis->pPlaceableAutoWater != 0)
    {
        apThis->pPlaceableAutoWater->vf0(1);
    }
    Object6* value8 = apThis->pPlaceableLODWater;
    apThis->pPlaceableAutoWater = 0;
    if (value8 != 0)
    {
        value8->vf0(1);
    }
    Object4* value10 = apThis->m1e0;
    apThis->pPlaceableLODWater = 0;
    if (value10 != 0)
    {
        if (_InterlockedDecrement((long*)&value10->m8) == 0)
        {
            value10->vf1();
        }
    }
    if (apThis->m1d8 != 0)
    {
        Object3* value12 = apThis->m1d8;
        if (_InterlockedDecrement((long*)&apThis->m1d8->m8) == 0)
        {
            value12->vf1();
        }
    }
    if (apThis->m1d0 != 0)
    {
        Object2* value14 = apThis->m1d0;
        if (_InterlockedDecrement((long*)&apThis->m1d0->m8) == 0)
        {
            value14->vf1();
        }
    }
    TESTexture_dtor(&apThis->m88);
    TESTexture_dtor(&apThis->m78);
    TESTexture_dtor(&apThis->m68);
    BSFixedStringCS_dtor(&apThis->m28);
    apThis->m20 = DAT_142c4bf38;
    TESForm_dtor(apThis);
}
}   // namespace f4m_140489cd0

// @f4 0x140489e20
// TESWaterForm::InitializeData   teswaterform.cpp:225
namespace f4m_140489e30 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Sub_140489e30;

void WaterShaderData_Initialize(Sub_140489e30* sub);

struct Sub_140489e30
{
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
    uint32_t rawX;
    uint32_t rawY;
    uint32_t rawZ;
    float posX;
    float posY;
    float posZ;
};

struct Object_140489e30
{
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
    uint8_t unk98;
    uint8_t unk98_hi;
    uint16_t unk9a;
    uint32_t unk9c;
    uint64_t unka0;
    uint64_t unka8;
    Sub_140489e30 sub;
};

void TESWaterForm_InitializeData(Object_140489e30* object)
{
    object->unk98 = 0x4b; object->unk98_hi = 0x0;
    object->unka8 = 0;
    object->unka0 = 0;
    object->sub.unk158 = 0;
    object->sub.posX = NiPoint3_ZERO;
    object->sub.posY = DAT_145c08da4;
    object->sub.posZ = DAT_145c08da8;
    (&object->sub.rawX)[0] = *(uint32_t*)&object->sub.posX;
    object->sub.rawY = *(uint32_t*)&object->sub.posY;
    object->sub.rawZ = *(uint32_t*)&object->sub.posZ;
    WaterShaderData_Initialize(&object->sub);
    object->sub.unkd0 = 0;
    object->sub.unkd8 = 0;
    object->sub.unke0 = 0;
}
}   // namespace f4m_140489e30

// @f4 0x140489ee0
// TESWaterForm::Load   teswaterform.cpp:245
namespace f4m_140489ef0 {
class TESFile
{
public:
    int32_t lastError;
    TESFile* parent;
    unsigned char threadFileMap[0x30];
    void* pageCache;
    void* lockedFile;
    void* file;
    void* formUserDataBits;
    void* formVersionBits;
    void* formIDBits;
    char filename[260];
    char directory[260];
    char* buffer;
    uint32_t bufferCapacity;
    uint32_t firstCellOffset;
    uint32_t currentCellOffset;
    void* currentCell;
    uint32_t currentReferenceOffset;
    uint32_t formType;
    uint32_t formSize;
    uint32_t formFlags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t versionControlRevision;
    uint32_t chunkType;
    uint32_t chunkSize;
};

struct ScratchChunk
{
    void* data;
};

struct ObjectForm
{
    void** dispatch;
    uint32_t recordFlags;
    uint32_t formID;
    uint64_t formSource;
    uint64_t formMetadata;
};

struct WaterTexture
{
    void* textureClass;
    const char* textureName;
};

struct WaterVisuals
{
    float depth;
    uint32_t shallowColor;
    uint32_t deepColor;
    float colorRanges[2];
    float depthAlphas[2];
    float alphaRanges[2];
    uint32_t underwaterColor;
    float underwaterFog[3];
    float normalMagnitudes[3];
    float reflectivity;
    float fresnel;
    float surfaceFalloff;
    float displacement[5];
    uint32_t reflectionColor;
    float sunSpecular[2];
    float sunSparkle[2];
    float interiorSpecular[3];
    float noiseWindDirections[3];
    float noiseWindSpeeds[3];
    float noiseAmplitudes[3];
    float noiseScales[3];
    float noiseFalloffs[3];
    float silt;
    uint32_t lightSilt;
    uint32_t darkSilt;
};

struct FullName
{
    void** dispatch;
    const char* name;
};

struct WaterVelocity
{
    float x, y, z;
};

struct Water : ObjectForm, FullName
{
    bool TESWaterForm_Load(TESFile* file);
    uint64_t waterState30;
    uint64_t waterState38;
    uint64_t waterState40;
    uint64_t waterState48;
    uint64_t waterState50;
    uint64_t waterState58;
    uint64_t waterState60;
    WaterTexture noiseTextures[3];
    unsigned char opacity, flags;

    uint64_t material;
    uint64_t ambientSound;
    WaterVisuals visuals;
    uint64_t waterState178;
    uint64_t variations[3];
    uint64_t waterState198;
    uint64_t waterState1A0;
    uint64_t waterState1A8;
    uint64_t waterState1B0;
    uint64_t waterState1B8;
    uint64_t consumeSpell;
    uint64_t contactSpell;
    uint64_t waterState1D0;
    uint64_t waterState1D8;
    uint64_t waterState1E0;
    uint64_t waterState1E8;
    uint64_t waterState1F0;
    uint64_t waterState1F8;
    uint64_t waterState200;
    uint64_t imageSpace;
    WaterVelocity linearVelocity, angularVelocity;
};

extern __declspec(thread) int32_t etMemContextS;
void TESForm_LoadForm(Water*, TESFile*);
int32_t TESFile_GetTESChunk(TESFile*);
bool TESFile_NextChunk(TESFile*);
bool TESFile_GetChunkData(TESFile*, void*, uint32_t);
void TESForm_LoadVMData(Water*, TESFile*);
void MemoryManager_AutoScrapBuffer_ctor(ScratchChunk*, uint64_t, uint64_t);
void MemoryManager_AutoScrapBuffer_dtor(ScratchChunk*);
void Template_Items_Load(void*, TESFile*);
void TESForm_LoadSoundTagComponent(Water*, TESFile*);

unsigned char TESFile_GetTESForm(TESFile*);
void TESForm_SetInitialized(Water*, bool);
void TESFullName_LoadFullNameChunk(FullName*, TESFile*);
void TESTexture_LoadTextureChunk(WaterTexture*, TESFile*);
bool TESFile_GetChunkDataStructStream(TESFile*, WaterVisuals*);
enum SubrecordType
{
    kVMAD = 0x44414d56,
    kOBND = 0x444e424f,
    kEDID = 0x44494445,
    kOBTE = 0x4554424f,
    kOBLT = 0x544c424f,
    kOBML = 0x4c4d424f,
    kSTCP = 0x50435453,
    kPTRN = 0x4e525450,
    kDATA = 0x41544144,
    kDNAM = 0x4d414e44,
    kFULL = 0x4c4c5546,
    kNAM0 = 0x304d414e,
    kNAM1 = 0x314d414e,
    kNAM2 = 0x324d414e,
    kNAM3 = 0x334d414e,
    kNAM4 = 0x344d414e,
    kANAM = 0x4d414e41,
    kFNAM = 0x4d414e46,
    kGNAM = 0x4d414e47,
    kINAM = 0x4d414e49,
    kNNAM = 0x4d414e4e,
    kSNAM = 0x4d414e53,
    kTNAM = 0x4d414e54,
    kXNAM = 0x4d414e58,
    kYNAM = 0x4d414e59
};
struct AllocationContext
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

bool Water::TESWaterForm_Load(TESFile* file)
{
    if (TESFile_GetTESForm(file) != 87)
        return false;
    TESForm_LoadForm(this, file);
    TESForm_SetInitialized(this, false);
    int32_t chunk = TESFile_GetTESChunk(file);
    typedef void (*ReadComponent)(Water*, TESFile*);
    typedef void (*SetEditorID)(Water*, const char*);
    typedef void* (*GetObjectTemplate)(Water*);
    while (chunk) {
        switch (chunk) {
        case kVMAD:
            TESForm_LoadVMData(this, file);
            break;
        case kOBND:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[43])(this, file);
            break;
        case kEDID: {
            AllocationContext context;
            context.Enter(98);
            ScratchChunk text;
            MemoryManager_AutoScrapBuffer_ctor(&text, file->chunkSize, 8);
            char* name = static_cast<char*>(text.data);
            TESFile_GetChunkData(file, name, file->chunkSize);
            reinterpret_cast<SetEditorID>(ObjectForm::dispatch[59])(this, name);
            MemoryManager_AutoScrapBuffer_dtor(&text);
            context.Leave();
            break;
        }
        case kOBTE:
        case kOBLT:
        case kOBML: {
            void* objectTemplate = reinterpret_cast<GetObjectTemplate>(ObjectForm::dispatch[68])(this);
            if (objectTemplate)
                Template_Items_Load(objectTemplate, file);
            break;
        }
        case kSTCP:
            TESForm_LoadSoundTagComponent(this, file);
            break;
        case kPTRN:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[45])(this, file);
            break;

        case kFULL:
            TESFullName_LoadFullNameChunk(static_cast<FullName*>(this), file);
            break;
        case kDATA:
        case kDNAM:
            if (file->chunkSize > 2)
                TESFile_GetChunkDataStructStream(file, &visuals);
            break;
        case kNNAM:
            TESTexture_LoadTextureChunk(&noiseTextures[0], file);
            TESTexture_LoadTextureChunk(&noiseTextures[1], file);
            TESTexture_LoadTextureChunk(&noiseTextures[2], file);
            break;
        case kNAM2:
            TESTexture_LoadTextureChunk(&noiseTextures[0], file);
            break;
        case kNAM3:
            TESTexture_LoadTextureChunk(&noiseTextures[1], file);
            break;
        case kNAM4:
            TESTexture_LoadTextureChunk(&noiseTextures[2], file);
            break;
        case kNAM0: {
            WaterVelocity velocity;
            TESFile_GetChunkData(file, &velocity, sizeof(velocity));
            linearVelocity.x = velocity.x;
            linearVelocity.y = velocity.y;
            linearVelocity.z = velocity.z;
            break;
        }
        case kNAM1: {
            WaterVelocity velocity;
            TESFile_GetChunkData(file, &velocity, sizeof(velocity));
            angularVelocity.x = velocity.x;
            angularVelocity.y = velocity.y;
            angularVelocity.z = velocity.z;
            break;
        }
        case kANAM:
            TESFile_GetChunkData(file, &opacity, sizeof(opacity));
            break;
        case kFNAM:
            TESFile_GetChunkData(file, &flags, sizeof(flags));
            break;
        case kTNAM: {
            uint32_t formID = 0;
            TESFile_GetChunkData(file, &formID, sizeof(formID));
            material = formID;
            break;
        }
        case kSNAM: {
            uint32_t formID = 0;
            TESFile_GetChunkData(file, &formID, sizeof(formID));
            ambientSound = formID;
            break;
        }
        case kINAM: {
            uint32_t formID = 0;
            TESFile_GetChunkData(file, &formID, sizeof(formID));
            imageSpace = formID;
            break;
        }
        case kXNAM: {
            uint32_t formID = 0;
            TESFile_GetChunkData(file, &formID, sizeof(formID));
            consumeSpell = formID;
            break;
        }
        case kYNAM: {
            uint32_t formID = 0;
            TESFile_GetChunkData(file, &formID, sizeof(formID));
            contactSpell = formID;
            break;
        }
        case kGNAM: {
            uint32_t formIDs[3];
            TESFile_GetChunkData(file, formIDs, sizeof(formIDs));
            variations[0] = formIDs[0];
            variations[1] = formIDs[1];
            variations[2] = formIDs[2];
            break;
        }
        }
        if (!TESFile_NextChunk(file))
            break;
        chunk = TESFile_GetTESChunk(file);
    }

    return true;
}
}   // namespace f4m_140489ef0

// @f4 0x14048a3f0
// TESWaterForm::InitSpellItem   teswaterform.cpp:378
namespace f4m_14048a400 {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436cec50[];
extern unsigned char DAT_1436cb140[];

void TESWaterForm_InitSpellItem(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    outputValue1 = value1;
    if (value1 == 0) {
        return;
    }
    if (arg1 == 0) {
        return;
    }
    const uint64_t callResult1 = TESForm_GetFile(arg1, (static_cast<uint32_t>(arg2) | 0xffffffffu));
    TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult1);
    const uint32_t value5 = outputValue1;
    const uint64_t callResult3 = TESForm_GetFormByNumericID(value5);
    const uint64_t callResult4 = RTDynamicCast(callResult3, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cec50), 0);
    *reinterpret_cast<uint64_t*>(arg2) = callResult4;
    return;
}
}   // namespace f4m_14048a400

// @f4 0x14048a460
// TESWaterForm::InitItemImpl   teswaterform.cpp:402
namespace f4m_14048a470 {
struct PluginFile;
struct SoundDescriptor;

class TESForm
{
public:
    virtual ~TESForm();

    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadOrder;
    uint8_t formType;
};

class SpellItem : public TESForm {};
class TESImageSpace : public TESForm {};
class BGSMaterialType : public TESForm {};

PluginFile* TESForm_GetFile(TESForm* form, int index);
void TESForm_AddCompileIndex(uint32_t* id, PluginFile* file);
TESForm* TESForm_GetFormByNumericID(uint32_t id);
SoundDescriptor* BGSAudio_GetSoundDescriptor(uint32_t id);
void TESForm_SetInitialized(TESForm* form, bool linked);

template <class T>
union FormLink
{
    uint32_t id;
    T* form;

    void Resolve(TESForm* owner, uint32_t& formId)
    {
        formId = id;
        if (formId)
        {
            TESForm_AddCompileIndex(&formId, TESForm_GetFile(owner, -1));
            form = dynamic_cast<T*>(TESForm_GetFormByNumericID(formId));
        }
    }

    void Resolve(TESForm* owner)
    {
        uint32_t formId;
        Resolve(owner, formId);
    }
};

struct WaterTexture
{
    void* textureClass;
    const char* textureName;
};

struct WaterVisuals
{
    float depth;
    uint32_t shallowColor;
    uint32_t deepColor;
    float colorRanges[2];
    float depthAlphas[2];
    float alphaRanges[2];
    uint32_t underwaterColor;
    float underwaterFog[3];
    float normalMagnitudes[3];
    float reflectivity;
    float fresnel;
    float surfaceFalloff;
    float displacement[5];
    uint32_t reflectionColor;
    float sunSpecular[2];
    float sunSparkle[2];
    float interiorSpecular[3];
    float noiseWindDirections[3];
    float noiseWindSpeeds[3];
    float noiseAmplitudes[3];
    float noiseScales[3];
    float noiseFalloffs[3];
    float silt;
    uint32_t lightSilt;
    uint32_t darkSilt;
};

class TESWaterForm : public TESForm
{
public:
    void TESWaterForm_InitItemImpl();

    void* fullNameComponent;
    const char* fullName;
    uint64_t waterState30;
    uint64_t waterState38;
    uint64_t waterState40;
    uint64_t waterState48;
    uint64_t waterState50;
    uint64_t waterState58;
    uint64_t waterState60;
    WaterTexture noiseTextures[3];
    uint32_t opacity;
    uint32_t surfaceFlags;
    FormLink<BGSMaterialType> material;
    FormLink<SoundDescriptor> ambientSound;
    WaterVisuals visuals;
    uint64_t waterState178;
    FormLink<TESWaterForm> variations[3];
    uint64_t waterState198;
    uint64_t waterState1A0;
    uint64_t waterState1A8;
    uint64_t waterState1B0;
    uint64_t waterState1B8;
    FormLink<SpellItem> consumeSpell;
    FormLink<SpellItem> contactSpell;
    uint64_t waterState1D0;
    uint64_t waterState1D8;
    uint64_t waterState1E0;
    uint64_t waterState1E8;
    uint64_t waterState1F0;
    uint64_t waterState1F8;
    uint64_t waterState200;
    FormLink<TESImageSpace> imageSpace;
};

// Resolve serialized water-form references after the plugins have loaded.
void TESWaterForm::TESWaterForm_InitItemImpl()
{
    const uint8_t linkStatus = static_cast<uint8_t>(flags >> 3);
    if (linkStatus & 1u)
        return;

    uint32_t formId = ambientSound.id;
    if (formId)
    {
        TESForm_AddCompileIndex(&formId, TESForm_GetFile(this, -1));
        ambientSound.form = BGSAudio_GetSoundDescriptor(formId);
    }
    consumeSpell.Resolve(this);
    contactSpell.Resolve(this);
    imageSpace.Resolve(this, formId);
    if (!imageSpace.form)
    {
        TESForm* fallback = TESForm_GetFormByNumericID(0x167);
        if (fallback && fallback->formType == 0x5c)
            imageSpace.form = static_cast<TESImageSpace*>(fallback);
    }

    FormLink<TESWaterForm>* variation = variations;
    for (size_t remaining = 3; remaining; --remaining, ++variation)
        variation->Resolve(this, formId);

    material.Resolve(this, formId);
    TESForm_SetInitialized(this, true);
}
}   // namespace f4m_14048a470

// @f4 0x14048a6b0
// TESWaterForm::GetDangerous   teswaterform.cpp:445
namespace f4m_14048a6c0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskByteAt99By1(const uint8_t* fields) {
    return static_cast<uint32_t>(fields[153]) & 0x1;
}
}   // namespace f4m_14048a6c0

// @f4 0x14048a6d0
// TESWaterForm::SetDangerous   teswaterform.cpp:452
namespace f4m_14048a6e0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt99Mask1(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[153] |= 0x1;
    } else {
        fields[153] &= ~0x1;
    }
}
}   // namespace f4m_14048a6e0

// @f4 0x14048a6f0
// TESWaterForm::GetSoundDirectional   teswaterform.cpp:462
namespace f4m_14048a700 {
// An object with packed flags at +0x99.  src: reasoned name
struct Flags {
    char unknown000[0x99];
    uint8_t bits;

    uint32_t TESWaterForm_GetSoundDirectional() const;
};

// The 1-bit field at bit 2.
uint32_t Flags::TESWaterForm_GetSoundDirectional() const
{
    return (bits >> 2) & 1;
}
}   // namespace f4m_14048a700

// @f4 0x14048a710
// TESWaterForm::SetSoundDirectional   teswaterform.cpp:469
namespace f4m_14048a720 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt99Mask4(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[153] |= 0x4;
    } else {
        fields[153] &= ~0x4;
    }
}
}   // namespace f4m_14048a720

// @f4 0x14048a730
// TESWaterForm::GetNoiseTextureNameLength   teswaterform.cpp:479
namespace f4m_14048a740 {
int BSFixedString_QLength(uint8_t* object);

int TESWaterForm_GetNoiseTextureNameLength(uint8_t* object, uint32_t index)
{
    switch (index)
    {
    case 0:
        return BSFixedString_QLength(object + 0x70);
    case 1:
        return BSFixedString_QLength(object + 0x80);
    case 2:
        return BSFixedString_QLength(object + 0x90);
    }
    return 0;
}
}   // namespace f4m_14048a740

// @f4 0x14048a770
// TESWaterForm::GetNoiseTextureName   teswaterform.cpp:499
namespace f4m_14048a780 {
int BSFixedString_QString(uint8_t* object);

int TESWaterForm_GetNoiseTextureName(uint8_t* object, uint32_t index)
{
    switch (index)
    {
    case 0:
        return BSFixedString_QString(object + 0x70);
    case 1:
        return BSFixedString_QString(object + 0x80);
    case 2:
        return BSFixedString_QString(object + 0x90);
    }
    return 0;
}
}   // namespace f4m_14048a780

// @f4 0x14048a7b0
// TESWaterForm::SetNoiseTextureName   teswaterform.cpp:519
namespace f4m_14048a7c0 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// Field names below are guesses; only the size matters here.
class TESForm : public BaseFormComponent {
    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;
};

class BGSLocalizedString {
    const char* pData;
};

class TESFullName : public BaseFormComponent {
    BGSLocalizedString cFullName;
};

struct NiColorA {
    float r, g, b, a;
};

class BSFixedString {
public:
    BSFixedString& operator=(const char*);
private:
    const char* pData;
};

class TESTexture : public BaseFormComponent {
public:
    void SetTextureName(const char* apTexture) {
        const uint32_t previousContext = etMemContextS;
        etMemContextS = 98;
        strTextureName = apTexture;
        etMemContextS = previousContext;
    }
private:
    BSFixedString strTextureName; // name is a guess
};

class TESWaterForm : public TESForm, public TESFullName {
public:
    void SetNoiseTextureName(unsigned int auiWhich, const char* apTexture);
private:
    bool bNeedUpdate;
    NiColorA fTexScroll0;
    NiColorA fTexScroll1;
    NiColorA fTexScroll2;
    TESTexture NoiseTexture0;
    TESTexture NoiseTexture1;
    TESTexture NoiseTexture2;
};

// src: PC_PDB_2019 0x14048a7c0
void TESWaterForm::SetNoiseTextureName(unsigned int auiWhich, const char* apTexture)
{
    switch (auiWhich) {
    case 0:
        NoiseTexture0.SetTextureName(apTexture);
        break;
    case 1:
        NoiseTexture1.SetTextureName(apTexture);
        break;
    case 2:
        NoiseTexture2.SetTextureName(apTexture);
        break;
    }
}
}   // namespace f4m_14048a7c0

// @f4 0x14048a980
// TESWaterForm::GetProceduralWater   teswaterform.cpp:579
namespace f4m_14048a990 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct AttachedObject;
struct AttachedData;

AttachedData* TESObjectACTI_ctor(AttachedData* data);
void TESForm_SetTemporary(AttachedData* data);

// Data block created on demand for an object (0x148 bytes, game heap).
struct AttachedData
{
    uint8_t pad000[0x138];
    AttachedObject* owner;  // 0x138
    uint16_t flags;         // 0x140
    uint8_t pad142[6];

};

// Allocates memory from the game heap, setting the heap up first if needed.
inline void* GameHeapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

struct AttachedObject
{
    uint8_t pad000[0x1e8];
    AttachedData* data;  // 0x1e8

    AttachedData* TESWaterForm_GetProceduralWater();
};

// Returns the object's attached data, creating and initializing it on first use.
AttachedData* AttachedObject::TESWaterForm_GetProceduralWater()
{
    if (!data)
    {
        AttachedData* memory = (AttachedData*)GameHeapAllocate(sizeof(AttachedData));
        data = memory ? TESObjectACTI_ctor(memory) : 0;
        TESForm_SetTemporary(data);
        data->flags |= 4;
        data->owner = this;
    }
    return data;
}
}   // namespace f4m_14048a990

// @f4 0x14048aa20
// TESWaterForm::GetPlaceableLODWater   teswaterform.cpp:602
namespace f4m_14048aa30 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* initFence);   // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* cbuffer, unsigned size, unsigned align, bool zeroed);  // MemoryManager::Allocate  // src: PDB 1.10.155
struct TESWaterForm;  // src: PDB 1.10.155
struct TESObjectACTI* TESObjectACTI_ctor(struct TESObjectACTI* self);  // TESObjectACTI::TESObjectACTI  // src: PDB 1.10.155
void TESForm_SetTemporary(struct TESForm* self);  // TESForm::SetTemporary  // src: PDB 1.10.155

// Only the fields touched here are modelled; bases and other members are padding.  // src: PDB 1.10.155
struct TESObjectACTI
{
    uint8_t pad[0x138];
    TESWaterForm* pWaterForm;  // +0x138
    uint16_t uiFlags;          // +0x140
};

struct TESWaterForm
{
    uint8_t pad[0x1f0];
    TESObjectACTI* pPlaceableLODWater;  // +0x1f0
    TESObjectACTI* GetPlaceableLODWater();
};

// TESWaterForm::GetPlaceableLODWater  // src: PDB 1.10.155
TESObjectACTI* TESWaterForm::GetPlaceableLODWater()
{
    if (this->pPlaceableLODWater == nullptr)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

        TESObjectACTI* placeable = (TESObjectACTI*)MemoryManager_Allocate(DAT_1438cc980, 0x148, 0, false);
        if (placeable != nullptr)
            placeable = TESObjectACTI_ctor(placeable);

        this->pPlaceableLODWater = placeable;
        TESForm_SetTemporary((struct TESForm*)placeable);
        this->pPlaceableLODWater->uiFlags |= 8u;
        this->pPlaceableLODWater->pWaterForm = this;
    }

    return this->pPlaceableLODWater;
}
}   // namespace f4m_14048aa30

// @f4 0x14048aac0
// TESWaterForm::UpdateWaterMaterial   teswaterform.cpp:643
namespace f4m_14048aad0 {
struct WaterShaderData
{
    float specularPower;
    uint32_t shallowColor;
    uint32_t deepColor;
    float depthBlendShallow;
    float depthBlendDeep;
    float reflectionFalloff;
    float surfaceFalloff;
    float surfaceRefraction;
    float reflectionStrength;
    uint32_t reflectionColor;
    uint8_t unusedDisplacementData[0xC];
    float displacementVelocity;
    float displacementFalloff;
    float fresnelAmount;
    float depthOffset;
    float noiseFalloff;
    float noiseScale;
    uint8_t unusedNoiseData[0xC];
    float noiseAmplitude;
    uint8_t unusedShaderData[4];
    uint32_t specularColor;
    float specularAmount;
    float deepColorScale;
    float shallowColorScale;
    float surfaceSpecularStrength;
    uint8_t unusedFogData[8];
    float fogNearDistance;
    uint8_t unusedLayerData[0x18];
    float noiseUVScale[3];
    float noiseLayerAmplitude[3];
    float sparklePower;
    uint8_t unusedLightingData[8];
    float underwaterColorScale;
    uint32_t underwaterColor;
    uint32_t underwaterFogColor;
    uint8_t waterMode;
};

struct WaterVector4
{
    float x, y, z, w;

    WaterVector4(float aX, float aY, float aZ, float aW)
        : x(aX), y(aY), z(aZ), w(aW)
    {
    }

    static WaterVector4 FromPacked(uint32_t color, float alpha)
    {
        const float byteToUnit = 1.0f / 255.0f;
        return WaterVector4(static_cast<uint8_t>(color) * byteToUnit,
                            static_cast<uint8_t>(static_cast<uint16_t>(color) >> 8) * byteToUnit,
                            static_cast<uint8_t>(color >> 16) * byteToUnit, alpha);
    }

    WaterVector4 Linearize() const
    {
        const float red = powf(x, 2.2f);
        const float green = powf(y, 2.2f);
        const float blue = powf(z, 2.2f);
        return WaterVector4(red, green, blue, w);
    }
};

namespace
{
// The lower bound is also the fallback for an unordered comparison.
inline float Clamp(float value, float lower, float upper)
{
    if (!(value >= upper))
    {
        if (!(value >= lower))
            return lower;
    }
    else
    {
        value = upper;
    }
    return value;
}

inline float AtLeast(float value, float lower)
{
    if (!(value >= lower))
        value = lower;
    return value;
}
} // namespace

class BSWaterShaderMaterial
{
public:
    unsigned char baseMaterial[0x58];
    WaterVector4 shallowColor;
    WaterVector4 deepColor;
    WaterVector4 specularColor;
    WaterVector4 reflectionColor;
    WaterVector4 underwaterColor;
    WaterVector4 underwaterFogColor;
    WaterVector4 surfaceParams;
    WaterVector4 specularParams;
    WaterVector4 displacementParams;
    WaterVector4 reflectionParams;
    WaterVector4 surfaceNoiseParams;
    unsigned char otherShaderParams[0x20];
    WaterVector4 noiseLayerAmplitude;
    WaterVector4 noiseLayerScale;
    unsigned char otherLayerParams[0x1a];
    uint8_t waterMode;
};

class TESWaterForm
{
public:
    void UpdateWaterMaterial(BSWaterShaderMaterial* material) const;

private:
    unsigned char baseForm[0x98];
    uint8_t opacity;
    unsigned char otherFormParams[0x17];
    WaterShaderData shader;
};

// src: PC_PDB_2019 0x14048aad0
void TESWaterForm::UpdateWaterMaterial(BSWaterShaderMaterial* material) const
{
    material->shallowColor = WaterVector4::FromPacked(shader.shallowColor, shader.shallowColorScale).Linearize();
    material->deepColor = WaterVector4::FromPacked(shader.deepColor, shader.deepColorScale).Linearize();
    material->specularColor = WaterVector4::FromPacked(shader.specularColor, 0.0f).Linearize();
    material->reflectionColor = WaterVector4::FromPacked(shader.reflectionColor, 0.0f).Linearize();
    material->underwaterColor =
        WaterVector4::FromPacked(shader.underwaterColor, shader.underwaterColorScale).Linearize();
    material->underwaterFogColor = WaterVector4::FromPacked(shader.underwaterFogColor, 0.0f).Linearize();

    material->surfaceParams = WaterVector4(shader.specularAmount, shader.depthOffset, opacity * 0.01f, 250.0f);

    const float specularPower = AtLeast(shader.specularPower, 1.0f);
    const float surfaceSpecularStrength = shader.surfaceSpecularStrength;
    const float sparklePower = Clamp(shader.sparklePower, 1.0f, 8191.0f);
    material->specularParams = WaterVector4(sparklePower, 0.5f, surfaceSpecularStrength, specularPower);

    material->displacementParams = WaterVector4(shader.noiseScale, shader.displacementVelocity,
                                               shader.displacementFalloff, shader.fresnelAmount);
    material->reflectionParams = WaterVector4(shader.surfaceRefraction, shader.reflectionStrength,
                                             shader.reflectionFalloff, shader.surfaceFalloff);
    material->surfaceNoiseParams = WaterVector4(shader.depthBlendShallow, shader.depthBlendDeep,
                                               shader.noiseFalloff, shader.fogNearDistance);
    material->noiseLayerScale =
        WaterVector4(shader.noiseUVScale[0], shader.noiseUVScale[1], shader.noiseUVScale[2], shader.noiseAmplitude);
    material->noiseLayerAmplitude =
        WaterVector4(shader.noiseLayerAmplitude[0], shader.noiseLayerAmplitude[1], shader.noiseLayerAmplitude[2], 0.0f);
    material->waterMode = shader.waterMode;
}
}   // namespace f4m_14048aad0

// @f4 0x14048b070
// TESWaterForm::SetWaterMaterial   teswaterform.cpp:700
namespace f4m_14048b080 {
extern "C" void BSMaterialManager_UnregisterMaterial(void* manager, void* ptr);
extern "C" void* DAT_1459d96a0;

struct RefCounted_14048b080 {
    uint64_t unk00;
    volatile long refCount;
};

extern "C" void TESWaterForm_SetWaterMaterial(void* self, RefCounted_14048b080* value)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    RefCounted_14048b080* old = *reinterpret_cast<RefCounted_14048b080**>(p + 0x1F8);
    if (old != value) {
        if (old != nullptr) {
            BSMaterialManager_UnregisterMaterial(DAT_1459d96a0, old);
        }
        *reinterpret_cast<RefCounted_14048b080**>(p + 0x1F8) = value;
        if (value != nullptr) {
            _InterlockedIncrement(&value->refCount);
        }
    }
}
}   // namespace f4m_14048b080

// @f4 0x14048b0c0
// TESWaterForm::TryReleaseWaterMaterial   teswaterform.cpp:715
namespace f4m_14048b0d0 {
extern "C" void* DAT_1459d96a0;
extern "C" void BSMaterialManager_UnregisterMaterial(void* self, void* ptr);

struct Target_14048b0d0 {
    uint8_t unk00[0x1f8];
    void* unk1f8;
};

extern "C" void TESWaterForm_TryReleaseWaterMaterial(Target_14048b0d0* self)
{
    void* ptr = self->unk1f8;
    if (ptr != nullptr && *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(ptr) + 8) == 1) {
        BSMaterialManager_UnregisterMaterial(DAT_1459d96a0, ptr);
        self->unk1f8 = nullptr;
    }
}
}   // namespace f4m_14048b0d0

// @f4 0x14048b100
// TESWaterForm::Activate   teswaterform.cpp:625
namespace f4m_14048b110 {
struct ResultObject;

struct SourceObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual ResultObject* unknown3e0(int value);
};

struct ResultObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(void* target, int first, int second, float third, bool fourth, float fifth, void* sixth);
};

struct Owner
{
    uint8_t unknown000[0x1c0];
    void* unknown1c0;
};

extern float DAT_142c48d60;

bool TESWaterForm_Activate(Owner* owner, void* context, SourceObject* source)
{
    if (owner->unknown1c0 == NULL || source == NULL)
        return false;
    ResultObject* result = source->unknown3e0(3);
    if (result == NULL)
        return false;
    result->unknown010(owner->unknown1c0, 0, 0, DAT_142c48d60, true, 0.0f, NULL);
    return true;
}
}   // namespace f4m_14048b110

// @f4 0x14048b190
// <lambda_b9636a3dc33916c33dba649bc77401ef>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14048b1a0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_b9636a3d_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14048b1a0

// @f4 0x14048b210
// <lambda_9794e00dd7a423fa285dbf71dcddd907>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14048b220 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_9794e00d_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14048b220

// @f4 0x14048b290
// <lambda_f7abc91d0ad61c93ef2b24e722cc8a20>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14048b2a0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_f7abc91d_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14048b2a0

// @f4 0x14048b320
// <lambda_65b077ffef9eb3f1c2d074f0f7a01e5b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14048b330 {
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

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_65b077ff_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14048b330

// @f4 0x14048b370
// <lambda_65b077ffef9eb3f1c2d074f0f7a01e5b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14048b380 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_65b077ff(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14048b380

// @f4 0x14048b3f0
// <lambda_d88537a33178ce81ba1620b8a2e5db3d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14048b400 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_d88537a3_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14048b400

// @f4 0x14048b410
// <lambda_d88537a33178ce81ba1620b8a2e5db3d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14048b420 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_d88537a3(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14048b420

// @f4 0x14048b440
// <lambda_42b07610bbc44a02d15765d0c23de426>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14048b450 {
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

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_42b07610_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14048b450

// @f4 0x14048b490
// <lambda_42b07610bbc44a02d15765d0c23de426>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14048b4a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_42b07610(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14048b4a0

// @f4 0x14048b5d0
// TESForm::InitItemTT<BGSMaterialType,TESForm::DefaultFormIDResolver<BGSMaterialType> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSMaterialType_DEFINED")
namespace f4m_14048b5e0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSMaterialType_DEFINED
#define F4_FORM_REFERENCE_BGSMaterialType_DEFINED
class BGSMaterialType : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<BGSMaterialType>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSMaterialType*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_14048b5e0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSMaterialType_DEFINED")

// @f4 0x14048b650
// TESForm::InitItemTT<TESImageSpace,TESForm::DefaultFormIDResolver<TESImageSpace> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESImageSpace_DEFINED")
namespace f4m_14048b660 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESImageSpace_DEFINED
#define F4_FORM_REFERENCE_TESImageSpace_DEFINED
class TESImageSpace : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_2(FormReference<TESImageSpace>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESImageSpace*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_14048b660
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESImageSpace_DEFINED")

// @f4 0x14048b6d0
// ConcreteFormFactory<TESWaterForm,87>::ConcreteFormFactory<TESWaterForm,87>   tesform.h:206
namespace f4m_14048b6e0 {
class TESForm;
class TESWaterForm;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESWaterForm, 87>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(87, this);
}
}   // namespace f4m_14048b6e0

// @f4 0x14048b740
// ConcreteFormFactory<TESWaterForm,87>::~ConcreteFormFactory<TESWaterForm,87>   tesform.h:207
namespace f4m_14048b750 {
class TESForm;
class TESWaterForm;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESWaterForm, 87>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(87);
    IFormFactory_dtor(this);
}
}   // namespace f4m_14048b750

// @f4 0x14048b7a0
// TESForm::DefaultFormIDResolver<BGSMaterialType>::operator()   tesform.h:1147
namespace f4m_14048b7b0 {
// src: RTTI
class BGSMaterialType : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSMaterialType.
BGSMaterialType* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSMaterialType*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_14048b7b0

// @f4 0x14048b7d0
// TESForm::DefaultFormIDResolver<TESImageSpace>::operator()   tesform.h:1147
namespace f4m_14048b7e0 {
// src: RTTI
class TESImageSpace : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESImageSpace.
TESImageSpace* TESForm_DefaultFormIDResolver_op_call_2(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESImageSpace*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_14048b7e0

// @f4 0x14048b810
// ConcreteFormFactory<TESWaterForm,87>::`scalar deleting destructor'
namespace f4m_14048b820 {
struct WaterFormFactory
{
    const void* vtable;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142c8a2d8[];

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(WaterFormFactory* factory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

WaterFormFactory* ConcreteFormFactory_scalar_deleting_destructor(WaterFormFactory* factory, uint32_t deleteFlags)
{
    const uint8_t waterFormType = 0x57;
    factory->vtable = DAT_142c8a2d8;
    IFormFactory_UnregisterFormFactory(waterFormType);
    IFormFactory_dtor(factory);

    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14048b820

// @f4 0x14048b880
// ConcreteObjectFormFactory<TESWaterForm,87,29,7>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14048b890 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESWaterForm;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESWaterForm, 87>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESWaterForm, 87>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESWaterForm, 87>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14048b890
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14048b8f0
// TESWaterForm::`scalar deleting destructor'
namespace f4m_14048b900 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESWaterForm_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESWaterForm_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESWaterForm_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14048b900

// @f4 0x14048b950
// ConcreteFormFactory<TESWaterForm,87>::Create   tesform.h:210
namespace f4m_14048b960 {
class MemoryManager;
class TESWaterForm;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESWaterForm* TESWaterForm_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESWaterForm, static_cast<ENUM_FORM_ID>(87)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESWaterForm* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESWaterForm* ConcreteFormFactory<TESWaterForm, static_cast<ENUM_FORM_ID>(87)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x228;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return TESWaterForm_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_14048b960

// @f4 0x14048b9a0
// ConcreteFormFactory<TESWaterForm,87>::GetFormID   tesform.h:219
namespace f4m_14048b9b0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESWaterForm factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESWaterFormFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x57);
}
}   // namespace f4m_14048b9b0

// @f4 0x14048b9b0
// ConcreteFormFactory<TESWaterForm,87>::GetFormName   tesform.h:215
namespace f4m_14048b9c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14048b9c0

// @f4 0x14048b9c0
// ConcreteObjectFormFactory<TESWaterForm,87,29,7>::GetObjectCategory   tesform.h:235
namespace f4m_14048b9d0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESWaterForm factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESWaterFormFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}
}   // namespace f4m_14048b9d0

// @f4 0x14048b9d0
// ConcreteObjectFormFactory<TESWaterForm,87,29,7>::GetObjectName   tesform.h:233
namespace f4m_14048b9e0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14048b9e0

// @f4 0x14048b9e0
// ConcreteObjectFormFactory<TESWaterForm,87,29,7>::GetObjectType   tesform.h:234
namespace f4m_14048b9f0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESWaterForm factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESWaterFormFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x1d);
}
}   // namespace f4m_14048b9f0

// @f4 0x14048b9f0
// BSStreamer::BaseT<BSStreamer::ScrapAllocator>::InBuffer   bsbasicstreamer.h:248
namespace f4m_14048ba00 {
// BSStreamer_BaseT_InBuffer: the difference of two 32-bit words at the head of a block,
// the second sitting 0x10 bytes ahead of the first.
int BSStreamer_BaseT_InBuffer(uint32_t* block) { return block[4] - block[0]; }
}   // namespace f4m_14048ba00

// @f4 0x14048ba00
// NiColorA::Linearize   nicolor.inl:307
namespace f4m_14048ba10 {
float powf_f(float, float);

extern float DAT_142c5fdb4;

uint64_t NiColorA_Linearize(uint64_t arg1, uint64_t arg2)
{
    const float value1 = DAT_142c5fdb4;
    const float value2 = *reinterpret_cast<const float*>(arg1);
    const float callResult1 = powf_f(value2, value1);
    const float value4 = DAT_142c5fdb4;
    *reinterpret_cast<float*>(arg2) = callResult1;
    const float value6 = *reinterpret_cast<const float*>(arg1 + 0x4);
    const float callResult2 = powf_f(value6, value4);
    const float value8 = DAT_142c5fdb4;
    *reinterpret_cast<float*>(arg2 + 0x4) = callResult2;
    const float value10 = *reinterpret_cast<const float*>(arg1 + 0x8);
    const float callResult3 = powf_f(value10, value8);
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<float*>(arg2 + 0x8) = callResult3;
    *reinterpret_cast<uint32_t*>(arg2 + 0xc) = value12;
    return arg2;
}
}   // namespace f4m_14048ba10

// @f4 0x1429ce820
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429ce830 {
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
}   // namespace f4m_1429ce830

// @f4 0x1429ce850
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429ce860 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429ce860

// @f4 0x1429ce860
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429ce870 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429ce870

// @f4 0x1429ce870
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429ce880 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429ce880

// @f4 0x1429ce880
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429ce890 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429ce890

// @f4 0x1429ce890
// `dynamic initializer for 'TESWaterForm::iWaterNoiseResolution''   teswaterform.cpp:71
namespace f4m_1429ce8a0 {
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
extern Setting TESWaterForm_iWaterNoiseResolution;   // INISetting "iWaterNoiseResolution:Water"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_iWaterNoiseResolution();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iWaterNoiseResolution:Water": registers it with the INISettingCollection.
// src: STRING "iWaterNoiseResolution:Water" (the key of the setting at TESWaterForm_iWaterNoiseResolution)
void InitINISetting_iWaterNoiseResolution_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&TESWaterForm_iWaterNoiseResolution);
    etMemContextS = uiSaved;
    atexit_f(destroy_iWaterNoiseResolution);
}
}   // namespace f4m_1429ce8a0

// @f4 0x1429ce8f0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429ce900 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429ce900

// @f4 0x1429ce900
// `anonymous namespace'::`dynamic initializer for 'sWaterTypeFactory''   teswaterform.cpp:66
namespace f4m_1429ce910 {
extern void* sWaterTypeFactory_f;
extern void* DAT_142c8a328[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sWaterTypeFactory();
int atexit_f(void (*apFunc)());

void init_sWaterTypeFactory()
{
	IFormFactory_RegisterFormFactory(0x57, &sWaterTypeFactory_f);
	sWaterTypeFactory_f = DAT_142c8a328;
	atexit_f(destroy_sWaterTypeFactory);
}
}   // namespace f4m_1429ce910

// @f4 0x142b6abe0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6abf0 {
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
void DestroyNiPtrArray_142b6abf0() {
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
}   // namespace f4m_142b6abf0

// @f4 0x142b6ac40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6ac50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142b6ac50

// @f4 0x142b6ac50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b6ac60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b6ac60

// @f4 0x142b6ac60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6ac70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b6ac70

// @f4 0x142b6ac70
// `dynamic atexit destructor for 'TESWaterForm::iWaterNoiseResolution''
namespace f4m_142b6ac80 {
class Setting;

void SettingT_InitCollection();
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

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iWaterNoiseResolution:Water".
extern SettingT<INISettingCollection> TESWaterForm_iWaterNoiseResolution;

// Exit-time destructor of the INI setting "iWaterNoiseResolution:Water".  src: STRING "iWaterNoiseResolution:Water" (the setting's key)
void DestroyINISetting_iWaterNoiseResolution_Water()
{
    TESWaterForm_iWaterNoiseResolution.~SettingT();
}
}   // namespace f4m_142b6ac80
