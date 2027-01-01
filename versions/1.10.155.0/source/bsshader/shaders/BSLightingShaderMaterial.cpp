#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <float.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <string.h>
#include <stddef.h>
#include "BSTArray.h"

// @f4 0x1428259f0
// BSLightingShaderMaterialBase::BSLightingShaderMaterialBase   bslightingshadermaterial.cpp:151
namespace f4m_142825a00 {
struct RefObject_142825a00
{
    void* vtable;                              
    long refCount;                             
};

struct LightingMaterial_142825a00
{
    void* vtable;                              
    uint64_t unk08;                            
    uint64_t unk10;                            
    uint64_t unk18;                            
    uint64_t unk20;                            
    uint64_t unk28;                            
    uint64_t unk30;                            
    uint32_t unk38;                            
    uint32_t unk3c;                            
    uint32_t unk40;                            
    uint32_t unk44;                            
    RefObject_142825a00* unk48;                
    RefObject_142825a00* unk50;                
    RefObject_142825a00* unk58;                
    RefObject_142825a00* unk60;                
    uint64_t unk68;                            
    uint32_t unk70;                            
    uint32_t unk74;                            
    uint64_t unk78;                            
    uint64_t unk80;                            
    uint32_t unk88;                            
    uint32_t unk8c;                            
    uint32_t unk90;                            
    uint32_t unk94;                            
    uint32_t unk98;                            
    uint32_t unk9c;                            
    uint32_t unka0;                            
    uint32_t unka4;                            
    uint32_t unka8;                            
    uint32_t unkac;                            
    uint32_t unkb0;                            
    uint32_t unkb4;                            
    uint64_t unkb8;                            
};

extern "C" uint32_t NiColor_WHITE;
extern "C" uint32_t DAT_143848c24;
extern "C" uint32_t DAT_143848c28;
extern "C" RefObject_142825a00* DAT_146542000;
extern "C" RefObject_142825a00* DAT_146541ff8;
extern "C" RefObject_142825a00* DAT_146541fa8;
extern "C" char DAT_143095dc8;

// src: PC_PDB_2019 0x142825a00
class BSLightingShaderMaterialBase;
extern "C" void BSShaderMaterial_ctor(void* material);
struct LightingMaterialCtor : LightingMaterial_142825a00 {};

class BSLightingShaderMaterialBase
{
public:
    BSLightingShaderMaterialBase();
};

BSLightingShaderMaterialBase::BSLightingShaderMaterialBase()
{
    LightingMaterial_142825a00* material = (LightingMaterial_142825a00*)this;
    BSShaderMaterial_ctor(material);
    material->vtable = &DAT_143095dc8;
    material->unk38 = NiColor_WHITE;
    material->unk3c = DAT_143848c24;
    material->unk40 = DAT_143848c28;

    {
        material->unk48 = DAT_146542000;
        RefObject_142825a00* value = DAT_146542000;
        if (value)
            _InterlockedIncrement(&value->refCount);
        material->unk48 = value;
    }

    {
        material->unk50 = DAT_146541ff8;
        RefObject_142825a00* value = DAT_146541ff8;
        if (value)
            _InterlockedIncrement(&value->refCount);
        material->unk50 = value;
    }

    {
        material->unk58 = DAT_146541ff8;
        RefObject_142825a00* value = DAT_146541ff8;
        if (value)
            _InterlockedIncrement(&value->refCount);
        material->unk58 = value;
    }

    {
        material->unk60 = DAT_146541fa8;
        RefObject_142825a00* value = DAT_146541fa8;
        if (value)
            _InterlockedIncrement(&value->refCount);
        material->unk60 = value;
    }

    uint32_t* clampMode = &material->unk70;
    material->unk68 = 0;
    *clampMode = 3;
    material->unk78 = 0;
    material->unk88 = 0;
    material->unkac = 0;
    material->unkb0 = 0;
    material->unkb4 = 0;

    LightingMaterial_142825a00* result = material;
    material->unk80 = 0x3f800000;
    material->unk8c = 0x3f800000;
    material->unk90 = 0x40a00000;
    material->unk94 = 0xbf800000;
    material->unk98 = 0xbf800000;
    material->unk9c = 0xbf800000;
    material->unka0 = 0xbf800000;
    material->unka4 = 0xbf800000;
    material->unka8 = 0xbf800000;
    material->unkb8 = 0x3f800000;
}
}   // namespace f4m_142825a00

// @f4 0x142825b40
// BSLightingShaderMaterialBase::~BSLightingShaderMaterialBase   bslightingshadermaterial.cpp:158
namespace f4m_142825b50 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    Object2* m48; // +0x48
    Object3* m50; // +0x50
    Object4* m58; // +0x58
    Object5* m60; // +0x60
    Object7* m68; // +0x68
    uint8_t pad70[0x8];
    Object6* m78; // +0x78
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
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern unsigned char DAT_143095dc8[];
void BSShaderMaterial_dtor(void*);

void BSLightingShaderMaterialBase_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_143095dc8;
    if (apArg1->m48 != 0)
    {
        Object2* value = apArg1->m48;
        apArg1->m48 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apArg1->m50 != 0)
    {
        Object3* value3 = apArg1->m50;
        apArg1->m50 = 0;
        if (_InterlockedDecrement((long*)&value3->m8) == 0)
        {
            value3->vf1();
        }
    }
    if (apArg1->m58 != 0)
    {
        Object4* value5 = apArg1->m58;
        apArg1->m58 = 0;
        if (_InterlockedDecrement((long*)&value5->m8) == 0)
        {
            value5->vf1();
        }
    }
    if (apArg1->m60 != 0)
    {
        Object5* value7 = apArg1->m60;
        apArg1->m60 = 0;
        if (_InterlockedDecrement((long*)&value7->m8) == 0)
        {
            value7->vf1();
        }
    }
    if (apArg1->m78 != 0)
    {
        Object6* value9 = apArg1->m78;
        if (_InterlockedDecrement((long*)&apArg1->m78->m8) == 0)
        {
            value9->vf1();
        }
    }
    if (apArg1->m68 != 0)
    {
        Object7* value11 = apArg1->m68;
        if (_InterlockedDecrement((long*)&apArg1->m68->m8) == 0)
        {
            value11->vf1();
        }
    }
    if (apArg1->m60 != 0)
    {
        Object5* value13 = apArg1->m60;
        if (_InterlockedDecrement((long*)&apArg1->m60->m8) == 0)
        {
            value13->vf1();
        }
    }
    if (apArg1->m58 != 0)
    {
        Object4* value15 = apArg1->m58;
        if (_InterlockedDecrement((long*)&apArg1->m58->m8) == 0)
        {
            value15->vf1();
        }
    }
    if (apArg1->m50 != 0)
    {
        Object3* value17 = apArg1->m50;
        if (_InterlockedDecrement((long*)&apArg1->m50->m8) == 0)
        {
            value17->vf1();
        }
    }
    if (apArg1->m48 != 0)
    {
        Object2* value19 = apArg1->m48;
        if (_InterlockedDecrement((long*)&apArg1->m48->m8) == 0)
        {
            value19->vf1();
        }
    }
    BSShaderMaterial_dtor(apArg1);
}
}   // namespace f4m_142825b50

// @f4 0x142825c60
// BSLightingShaderMaterialBase::CopyMembers   bslightingshadermaterial.cpp:185
namespace f4m_142825c70 {
// Copies a lighting material's members from another: the shader material's members, the five textures, the texture
// clamp mode and the texture set, then the material values, the wetness control values, the specular colour and the
// lighting values.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// Gamebryo's reference-counted base (after CommonLibF4 NiRefObject.h).
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    // src: CommonLibF4 NiRefObject.h
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t refCount;
};

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h).
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = _ptr;
        T* object = other._ptr;
        if (previous != object)
        {
            if (object)
                object->IncRefCount();
            _ptr = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* _ptr;
};

// src: RTTI (NiTexture, BSTextureSet)
class NiTexture : public NiRefObject
{
};

class BSTextureSet : public NiRefObject
{
};

// src: CommonLibF4 NiColor.h
class NiColor
{
public:
    float r;
    float g;
    float b;
};

// src: RTTI (BSShaderMaterial)
class BSShaderMaterial
{
public:
    virtual ~BSShaderMaterial();

    void BSShaderMaterial_CopyMembers(const BSShaderMaterial* source);   // BSShaderMaterial::CopyMembers (src: PDB 1.10.155)

    uint8_t unknown008[0x30];
};

// src: RTTI (BSLightingShaderMaterialBase); the members as F4SE 0.6.23 NiMaterials.h names them.
class BSLightingShaderMaterialBase : public BSShaderMaterial
{
public:
    void CopyMembers(const BSShaderMaterial* source);

    NiColor kSpecularColor;                        // 38
    uint8_t unknown044[0x4];
    NiPointer<NiTexture> spDiffuseTexture;         // 48
    NiPointer<NiTexture> spNormalTexture;          // 50
    NiPointer<NiTexture> spRimSoftLightingTexture; // 58
    NiPointer<NiTexture> spSmoothnessSpecMaskTexture;  // 60
    NiPointer<NiTexture> spLookupTexture;          // 68
    uint32_t eTextureClampMode;                    // 70
    uint8_t unknown074[0x4];
    NiPointer<BSTextureSet> spTextureSet;          // 78
    float fMaterialAlpha;                          // 80
    float fRefractionPower;                        // 84
    float fSmoothness;                             // 88
    float fSpecularColorScale;                     // 8C
    float fFresnelPower;                           // 90
    float fWetnessControl_SpecScale;               // 94
    float fWetnessControl_SpecPowerScale;          // 98
    float fWetnessControl_SpecMin;                 // 9C
    float fWetnessControl_EnvMapScale;             // A0
    float fWetnessControl_FresnelPower;            // A4
    float fWetnessControl_Metalness;               // A8
    float fSubsurfaceLightRolloff;                 // AC
    float fRimLightPower;                          // B0
    float fBackLightPower;                         // B4
    float fLookupScale;                            // B8
    uint8_t unknown0BC[0x4];
};

// src: PDB 1.10.155 (function name)
void BSLightingShaderMaterialBase::CopyMembers(const BSShaderMaterial* source)
{
    BSShaderMaterial::BSShaderMaterial_CopyMembers(source);
    const BSLightingShaderMaterialBase* other = static_cast<const BSLightingShaderMaterialBase*>(source);
    spDiffuseTexture = other->spDiffuseTexture;
    spNormalTexture = other->spNormalTexture;
    spRimSoftLightingTexture = other->spRimSoftLightingTexture;
    spSmoothnessSpecMaskTexture = other->spSmoothnessSpecMaskTexture;
    spLookupTexture = other->spLookupTexture;
    eTextureClampMode = other->eTextureClampMode;
    spTextureSet = other->spTextureSet;
    fMaterialAlpha = other->fMaterialAlpha;
    fSmoothness = other->fSmoothness;
    fFresnelPower = other->fFresnelPower;
    fWetnessControl_SpecScale = other->fWetnessControl_SpecScale;
    fWetnessControl_SpecPowerScale = other->fWetnessControl_SpecPowerScale;
    fWetnessControl_SpecMin = other->fWetnessControl_SpecMin;
    fWetnessControl_EnvMapScale = other->fWetnessControl_EnvMapScale;
    fWetnessControl_FresnelPower = other->fWetnessControl_FresnelPower;
    fWetnessControl_Metalness = other->fWetnessControl_Metalness;
    kSpecularColor = other->kSpecularColor;
    fSpecularColorScale = other->fSpecularColorScale;
    fRefractionPower = other->fRefractionPower;
    fSubsurfaceLightRolloff = other->fSubsurfaceLightRolloff;
    fRimLightPower = other->fRimLightPower;
    fBackLightPower = other->fBackLightPower;
    fLookupScale = other->fLookupScale;
}
}   // namespace f4m_142825c70

// @f4 0x142825e60
// BSLightingShaderMaterialBase::ComputeCRC32   bslightingshadermaterial.cpp:360
namespace f4m_142825e70 {
struct TextureSet;
struct TextureSetMethods {
    void* precedingMethods[41];
    const char* (*getPath)(const TextureSet*, uint32_t);
};
struct TextureSet { TextureSetMethods* methods; };
struct MaterialColor { float red, green, blue; };
struct BSLightingShaderMaterial {
    unsigned char materialBase[0x38];
    MaterialColor specular;
    void* loadedTextures[5];
    uint32_t textureFlags;
    TextureSet* textureSet;
    float alpha;
    float refractionPower;
    float smoothness;
    float specularMultiplier;
    float fresnelPower;
    float wetSpecularScale;
    float wetSpecularPower;
    float wetSpecularMinimum;
    float wetEnvironmentScale;
    float wetFresnelPower;
    float wetMetalness;
    float subsurfaceScale;
    float rimPower;
    float backLightPower;
    float grayscaleScale;
};
uint32_t BSShaderMaterial_ComputeCRC32(const BSLightingShaderMaterial*, uint32_t, bool);
void BSCRC32_GenerateCRC(uint32_t*, const char*, uint32_t, uint32_t);
void BSCRC32_GenerateCRC_2(uint32_t*, const void*, uint32_t, uint32_t);

inline uint32_t Quantize(float value) {
    int32_t integral = static_cast<int32_t>(value);
    return static_cast<uint32_t>(static_cast<float>(integral + (value - integral >= 0.5f)));
}

inline void HashPath(uint32_t& hash, const TextureSet* textures, uint32_t slot) {
    const char* name = textures->methods->getPath(textures, slot);
    BSCRC32_GenerateCRC(&hash, name, 2, hash);
}

uint32_t BSLightingShaderMaterialBase_ComputeCRC32(const BSLightingShaderMaterial* material, uint32_t seed, bool ignoreGrayscale) {
    uint32_t hash = BSShaderMaterial_ComputeCRC32(material, seed, ignoreGrayscale);
    if (material->textureSet) {
        HashPath(hash, material->textureSet, 0);
        HashPath(hash, material->textureSet, 1);
        HashPath(hash, material->textureSet, 2);
        HashPath(hash, material->textureSet, 7);
        HashPath(hash, material->textureSet, 3);
    }
    uint32_t values[19];
    values[0] = material->textureFlags;
    values[1] = Quantize(material->alpha * 100.0f);
    values[2] = Quantize(material->smoothness);
    values[3] = Quantize(material->fresnelPower);
    values[4] = Quantize(material->wetSpecularScale * 100.0f);
    values[5] = Quantize(material->wetSpecularPower);
    values[6] = Quantize(material->wetSpecularMinimum * 100.0f);
    values[7] = Quantize(material->wetEnvironmentScale);
    values[8] = Quantize(material->wetFresnelPower * 100.0f);
    values[9] = Quantize(material->wetMetalness * 100.0f);
    values[10] = Quantize(material->specular.red * 100.0f);
    values[11] = Quantize(material->specular.green * 100.0f);
    values[12] = Quantize(material->specular.blue * 100.0f);
    values[13] = Quantize(material->specularMultiplier * 100.0f);
    values[14] = Quantize(material->refractionPower * 100.0f);
    values[15] = Quantize(material->subsurfaceScale * 100.0f);
    values[16] = Quantize(material->rimPower);
    values[17] = Quantize(material->backLightPower);
    if (ignoreGrayscale)
        values[18] = 0;
    else
        values[18] = Quantize(material->grayscaleScale * 100.0f);
    uint32_t result;
    BSCRC32_GenerateCRC_2(&result, values, sizeof(values), hash);
    return result;
}
}   // namespace f4m_142825e70

// @f4 0x142826330
// BSLightingShaderMaterialBase::GetDefault   bslightingshadermaterial.cpp:175
namespace f4m_142826340 {
extern void* BSLightingShaderMaterialBase_pLightingDefault;

void* BSLightingShaderMaterialBase_GetDefault()
{
    return BSLightingShaderMaterialBase_pLightingDefault;
}
}   // namespace f4m_142826340

// @f4 0x1428266d0
// BSLightingShaderMaterialBase::ClearTextures   bslightingshadermaterial.cpp:827
namespace f4m_1428266e0 {
// One reference-counted object: vtable at +0x00 (slot 1 is DeleteThis), refcount at +0x08.
class RefObject {
public:
    virtual ~RefObject() {}
    virtual void DeleteThis() {}

    void IncRefCount() {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount() {
        long refCount = _InterlockedDecrement(&m_uiRefCount);
        if (refCount == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;  // +0x08
};

// Owns one reference to a RefObject; assigning null releases the old object.
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* rhs) {
        if (m_pObject != rhs) {
            if (rhs) rhs->IncRefCount();
            T* old = m_pObject;
            m_pObject = rhs;
            if (old) old->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class BSLightingShaderMaterial {
public:
    char m_unk00[0x48];
    BSTSmartPointer<RefObject> m_diffuseTexture;      // +0x48
    BSTSmartPointer<RefObject> m_normalTexture;       // +0x50
    BSTSmartPointer<RefObject> m_specularTexture;     // +0x58
    BSTSmartPointer<RefObject> m_environmentTexture;  // +0x60
};

// src: RTTI (BSLightingShaderMaterial, virtual function slot 10)
void BSLightingShaderMaterialBase_ClearTextures(BSLightingShaderMaterial* self) {
    self->m_diffuseTexture = 0;
    self->m_normalTexture = 0;
    self->m_specularTexture = 0;
    self->m_environmentTexture = 0;
}
}   // namespace f4m_1428266e0

// @f4 0x142826760
// BSLightingShaderMaterialBase::GetTextures   bslightingshadermaterial.cpp:846
namespace f4m_142826770 {
struct MaterialTexture_142826770;

struct BSLightingShaderMaterial {
    char unknown[0x48];
    MaterialTexture_142826770* textures[4];

    uint32_t BSLightingShaderMaterialBase_GetTextures(MaterialTexture_142826770** output) const;
};

uint32_t BSLightingShaderMaterial::BSLightingShaderMaterialBase_GetTextures(MaterialTexture_142826770** output) const
{
    uint32_t count = 0;
    for (unsigned i = 0; i < 4; ++i) {
        if (textures[i]) {
            output[count++] = textures[i];
        }
    }
    return count;
}
}   // namespace f4m_142826770

// @f4 0x1428267c0
// BSLightingShaderMaterialBase::SaveBinary   bslightingshadermaterial.cpp:876
namespace f4m_1428267d0 {
struct BinaryOutput {
    struct Methods {
        void* unknown[6];
        size_t (*write)(BinaryOutput*, const void*, size_t);
    };

    const Methods* methods;
    size_t position;

    template<class T>
    void Write(const T& value) {
        position += methods->write(this, &value, sizeof(value));
    }
};

struct NiStream {
    uint8_t unknown00[0x3a0];
    BinaryOutput* output;
};

void NiColor_SaveBinary(const float components[3], NiStream& stream);

struct BSLightingShaderMaterial {
    uint8_t unknown00[0x38];
    float specularColor[3];
    uint8_t unknown44[0x2c];
    uint32_t textureClampMode;
    uint8_t unknown74[0xc];
    float materialAlpha;
    float refractionPower;
    float smoothness;
    float specularColorScale;
    float fresnelPower;
    float wetSpecularScale;
    float wetSpecularPowerScale;
    float wetSpecularMinimum;
    float wetEnvironmentMapScale;
    float wetFresnelPower;
    float wetMetalness;
    float subSurfaceLightRolloff;
    float rimLightPower;
    float backLightPower;
    float lookupScale;

    void SaveBinary(NiStream* stream);
};

// src: BSLightingShaderMaterial RTTI for the owner, CommonLibF4 BSShaderMaterial.h for the method and material field order.
void BSLightingShaderMaterial::SaveBinary(NiStream* stream) {
    stream->output->Write(textureClampMode);
    stream->output->Write(materialAlpha);
    stream->output->Write(refractionPower);
    stream->output->Write(smoothness);
    NiColor_SaveBinary(specularColor, *stream);
    stream->output->Write(specularColorScale);
    stream->output->Write(subSurfaceLightRolloff);
    float limit = FLT_MAX;
    stream->output->Write(limit);
    stream->output->Write(backLightPower);
    stream->output->Write(lookupScale);
    stream->output->Write(fresnelPower);
    stream->output->Write(wetSpecularScale);
    stream->output->Write(wetSpecularPowerScale);
    stream->output->Write(wetSpecularMinimum);
    stream->output->Write(wetEnvironmentMapScale);
    stream->output->Write(wetFresnelPower);
    stream->output->Write(wetMetalness);
}
}   // namespace f4m_1428267d0

// @f4 0x142826c80
// BSLightingShaderMaterialBase::GetFeature   bslightingshadermaterial.cpp:342
namespace f4m_142826c90 {
int BSLightingShaderMaterialBase_GetFeature()
{
    return 0;
}
}   // namespace f4m_142826c90

// @f4 0x142826c90
// BSLightingShaderMaterialBase::GetType   bslightingshadermaterial.cpp:350
namespace f4m_142826ca0 {
int BSLightingShaderMaterialBase_GetType(void* self) { return 2; }
}   // namespace f4m_142826ca0

// @f4 0x142827260
// BSLightingShaderMaterialBase::OnPrefetchTextures   bslightingshadermaterial.cpp:750
namespace f4m_142827270 {
extern char DAT_1430967d8[];
void* BSTextureSet_AttemptPrefetch(void* a, void* b, void* table, uint32_t count, uint32_t flags);

// Calls BSTextureSet_AttemptPrefetch for the third argument with the 5-entry table at 0x1430967d8.
void* BSLightingShaderMaterialBase_OnPrefetchTextures(void* unused1, void* b, void* a)
{
    return BSTextureSet_AttemptPrefetch(a, b, DAT_1430967d8, 5, 0);
}
}   // namespace f4m_142827270

// @f4 0x142827290
// BSLightingShaderMaterialBase::OnLoadTextureSet   bslightingshadermaterial.cpp:700
namespace f4m_1428272a0 {
void BSLightingShaderMaterialBase_LoadBaseTextures();

void BSLightingShaderMaterialBase_OnLoadTextureSet(void)
{
    BSLightingShaderMaterialBase_LoadBaseTextures();
    return;
}
}   // namespace f4m_1428272a0

// @f4 0x1428272a0
// BSLightingShaderMaterialBase::OnLoadTextureSet   bslightingshadermaterial.cpp:707
namespace f4m_1428272b0 {
void BSLightingShaderMaterialBase_LoadBaseTextures_2();

void BSLightingShaderMaterialBase_OnLoadTextureSet_2(void)
{
    BSLightingShaderMaterialBase_LoadBaseTextures_2();
    return;
}
}   // namespace f4m_1428272b0

// @f4 0x1428272b0
// BSLightingShaderMaterialBase::DoReceiveValuesFromRootMaterial   bslightingshadermaterial.cpp:288
namespace f4m_1428272c0 {
class BSLightingShaderMaterial;

void BSLightingShaderMaterialBase_DoReceiveValuesFromRootMaterial(BSLightingShaderMaterial*)
{
}
}   // namespace f4m_1428272c0

// @f4 0x1428272c0
// BSLightingShaderMaterialBase::DoIsCopy   bslightingshadermaterial.cpp:283
namespace f4m_1428272d0 {
void BSLightingShaderMaterialBase_IsBaseCopy();

void BSLightingShaderMaterialBase_DoIsCopy(void)
{
    BSLightingShaderMaterialBase_IsBaseCopy();
    return;
}
}   // namespace f4m_1428272d0

// @f4 0x142827380
// BSLightingShaderMaterial::GetFeature   bslightingshadermaterial.cpp:966
namespace f4m_142827390 {
int BSLightingShaderMaterial_GetFeature()
{
    return 0;
}
}   // namespace f4m_142827390

// @f4 0x142827390
// BSLightingShaderMaterial::CreateDefault   bslightingshadermaterial.cpp:975
namespace f4m_1428273a0 {
class BSLightingShaderMaterialBase;
void BSLightingShaderMaterialBase_ctor(BSLightingShaderMaterialBase* material) throw();
void BSLightingShaderMaterialBase_dtor(BSLightingShaderMaterialBase* material) throw();

// The common part of the lighting shader materials.  src: modding community (base class name)
// Its own constructor and destructor are out of line in the game; here they are the two calls.
class __declspec(novtable) BSLightingShaderMaterialBase {
public:
    BSLightingShaderMaterialBase() throw() { BSLightingShaderMaterialBase_ctor(this); }
    ~BSLightingShaderMaterialBase() throw() { BSLightingShaderMaterialBase_dtor(this); }

    virtual void Unknown0();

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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
};

// The default lighting shader material.  src: RTTI
class BSLightingShaderMaterial : public BSLightingShaderMaterialBase {
public:
    virtual void Unknown0();
};

struct MaterialDatabase {
    BSLightingShaderMaterialBase* BSMaterialManager_RegisterMaterial(BSLightingShaderMaterialBase* prototype, bool unknown1,
                                                bool unknown2) throw();
};

extern MaterialDatabase* DAT_1459d96a0;
extern BSLightingShaderMaterialBase* BSLightingShaderMaterialBase_pLightingDefault;

// Creates the shared default lighting material on first use, from a freshly built prototype.
void BSLightingShaderMaterial_CreateDefault()
{
    if (!BSLightingShaderMaterialBase_pLightingDefault) {
        BSLightingShaderMaterial prototype;
        BSLightingShaderMaterialBase_pLightingDefault = DAT_1459d96a0->BSMaterialManager_RegisterMaterial(&prototype, false, false);
    }
}
}   // namespace f4m_1428273a0

// @f4 0x1428273f0
// BSLightingShaderMaterial::DestroyDefault   bslightingshadermaterial.cpp:988
namespace f4m_142827400 {
struct Registry;
struct Registration;

extern Registry* DAT_1459d96a0;
extern Registration* BSLightingShaderMaterialBase_pLightingDefault;

void BSMaterialManager_UnregisterMaterial(Registry* registry, Registration* registration);

void BSLightingShaderMaterial_DestroyDefault()
{
    BSMaterialManager_UnregisterMaterial(DAT_1459d96a0, BSLightingShaderMaterialBase_pLightingDefault);
    BSLightingShaderMaterialBase_pLightingDefault = 0;
}
}   // namespace f4m_142827400

// @f4 0x142827420
// BSLightingShaderMaterialEnvmap::BSLightingShaderMaterialEnvmap   bslightingshadermaterial.cpp:1017
namespace f4m_142827430 {
struct RefCounted_142827430 {
    void* vtable;                    
    long refCount;                   
};

struct Material_142827430 {
    void* vtable;                    
    char unk08[0xb8];                
    RefCounted_142827430* unkC0;     
    RefCounted_142827430* unkC8;     
    float unkD0;                     
    uint8_t unkD4;
    uint8_t unkD4_hi;                  
};

extern char DAT_143095e68;
extern RefCounted_142827430* DAT_146541fc8;
extern RefCounted_142827430* DAT_146541ff8;

void BSLightingShaderMaterialBase_ctor(void* self);

Material_142827430* BSLightingShaderMaterialEnvmap_ctor(Material_142827430* self)
{
    BSLightingShaderMaterialBase_ctor(self);
    self->vtable = &DAT_143095e68;

    self->unkC0 = DAT_146541fc8;
    RefCounted_142827430* first = DAT_146541fc8;
    if (first)
        _InterlockedIncrement(&first->refCount);
    self->unkC0 = first;

    self->unkC8 = DAT_146541ff8;
    RefCounted_142827430* second = DAT_146541ff8;
    if (second)
        _InterlockedIncrement(&second->refCount);
    self->unkC8 = second;

    self->unkD0 = 1.0f;
    self->unkD4 = 0x0; self->unkD4_hi = 0x0;
    return self;
}
}   // namespace f4m_142827430

// @f4 0x1428274b0
// BSLightingShaderMaterialEnvmap::~BSLightingShaderMaterialEnvmap   bslightingshadermaterial.cpp:1151
namespace f4m_1428274c0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// src: RTTI (??_7BSLightingShaderMaterialEnvmap@@6B@ at DAT_143095e68, the vtable this teardown installs).
extern void* DAT_143095e68;

// A BSLightingShaderMaterialEnvmap: the base material part (torn down by BSLightingShaderMaterialBase_dtor), then two
// counted texture pointers at +0xc0 and +0xc8.
struct EnvmapMaterial : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0
	NiPointerAssign<NiRefObject> m_objectC8;  // c8

	void BSLightingShaderMaterialEnvmap_dtor();
	void BSLightingShaderMaterialBase_dtor();
};

// The destructor written out: installs the class's vtable, sets the pointers at +0xc0 and +0xc8 to null, runs
// the two pointers' destructors last to first, then the base part's teardown.
void EnvmapMaterial::BSLightingShaderMaterialEnvmap_dtor()
{
	m_unk00 = &DAT_143095e68;
	m_objectC0 = 0;
	m_objectC8 = 0;
	m_objectC8.Release();
	m_objectC0.Release();
	BSLightingShaderMaterialBase_dtor();
}
}   // namespace f4m_1428274c0

// @f4 0x142827560
// BSLightingShaderMaterialEnvmap::Create   bslightingshadermaterial.cpp:1025
namespace f4m_142827570 {
// BSLightingShaderMaterialEnvmap_Create: BSLightingShaderMaterialEnvmap, virtual function slot 1 (Create): allocates a
// new envmap material from the small-block pool and constructs it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void* MemoryManager_Allocate(InstancePool* a_pool, unsigned long long a_size, unsigned int a_alignment, bool a_aligned);

class BSLightingShaderMaterialEnvmap
{
public:
    virtual void Unk_00();
    virtual BSLightingShaderMaterialEnvmap* BSLightingShaderMaterialEnvmap_Create();

    BSLightingShaderMaterialEnvmap* BSLightingShaderMaterialEnvmap_ctor();
};

BSLightingShaderMaterialEnvmap* BSLightingShaderMaterialEnvmap::BSLightingShaderMaterialEnvmap_Create()
{
    if (DAT_1438cce00.state != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xd8, 0, false);
    if (memory) {
        return static_cast<BSLightingShaderMaterialEnvmap*>(memory)->BSLightingShaderMaterialEnvmap_ctor();
    }
    return 0;
}
}   // namespace f4m_142827570

// @f4 0x1428275c0
// BSLightingShaderMaterialEnvmap::CopyMembers   bslightingshadermaterial.cpp:1035
namespace f4m_1428275d0 {
// Copies an envmap material's members from another: its base material's members, then the two envmap textures,
// the envmap scale and the two screen-space reflection flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// Gamebryo's reference-counted base (after CommonLibF4 NiRefObject.h).
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    // src: CommonLibF4 NiRefObject.h
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t refCount;
};

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h).
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = _ptr;
        T* object = other._ptr;
        if (previous != object)
        {
            if (object)
                object->IncRefCount();
            _ptr = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* _ptr;
};

// src: RTTI (NiTexture)
class NiTexture : public NiRefObject
{
};

class BSShaderMaterial;

class BSLightingShaderMaterialBase
{
public:
    void BSLightingShaderMaterialBase_CopyMembers(BSShaderMaterial* source);   // BSLightingShaderMaterialBase::CopyMembers

    unsigned char unknown000[0xC0];
};

// src: RTTI (BSLightingShaderMaterialEnvmap); the members as F4SE 0.6.23 NiMaterials.h names them.
class BSLightingShaderMaterialEnvmap : public BSLightingShaderMaterialBase
{
public:
    void BSLightingShaderMaterialEnvmap_CopyMembers(BSShaderMaterial* source);

    NiPointer<NiTexture> spEnvTexture;                     // C0
    NiPointer<NiTexture> spEnvMaskTexture;                 // C8
    float fEnvmapScale;                                    // D0
    bool bUseScreenSpaceReflections;                       // D4
    bool bWetnessControl_UseScreenSpaceReflections;        // D5
};

void BSLightingShaderMaterialEnvmap::BSLightingShaderMaterialEnvmap_CopyMembers(BSShaderMaterial* source)
{
    BSLightingShaderMaterialBase::BSLightingShaderMaterialBase_CopyMembers(source);
    BSLightingShaderMaterialEnvmap* other = reinterpret_cast<BSLightingShaderMaterialEnvmap*>(source);
    spEnvTexture = other->spEnvTexture;
    spEnvMaskTexture = other->spEnvMaskTexture;
    fEnvmapScale = other->fEnvmapScale;
    bUseScreenSpaceReflections = other->bUseScreenSpaceReflections;
    bWetnessControl_UseScreenSpaceReflections = other->bWetnessControl_UseScreenSpaceReflections;
}
}   // namespace f4m_1428275d0

// @f4 0x142827680
// BSLightingShaderMaterialEnvmap::ComputeCRC32   bslightingshadermaterial.cpp:1101
namespace f4m_142827690 {
// src: reasoned (a texture: its name from slot 41)
class Texture_142827690
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual const char* GetName(uint32_t kind); // slot 41
};

void BSCRC32_GenerateCRC(uint32_t* crc, const char* text, uint32_t flags, uint32_t seed); // CRC-32 of a string
void BSCRC32_GenerateCRC_3(uint32_t* crc, uint32_t value, uint32_t seed);                  // CRC-32 of a dword

// src: RTTI
class BSLightingShaderMaterialEnvmap
{
public:
    uint32_t BSLightingShaderMaterialEnvmap_ComputeCRC32(void* unused0, void* unused1);
    uint32_t BSLightingShaderMaterialBase_ComputeCRC32(); // the base material's CRC

    uint8_t            unk00[0x78];
    Texture_142827690* envTexture; // 0x78
    uint8_t            unk80[0x50];
    uint32_t           envMapScale; // 0xD0, the float's bits
};

// Virtual slot 3: the material's CRC (base, environment texture name, environment map scale).
uint32_t BSLightingShaderMaterialEnvmap::BSLightingShaderMaterialEnvmap_ComputeCRC32(void* unused0, void* unused1)
{
    uint32_t crc = BSLightingShaderMaterialBase_ComputeCRC32();
    if (envTexture)
        BSCRC32_GenerateCRC(&crc, envTexture->GetName(4), 2, crc);
    uint32_t result;
    BSCRC32_GenerateCRC_3(&result, envMapScale, crc);
    return result;
}
}   // namespace f4m_142827690

// @f4 0x1428276f0
// BSLightingShaderMaterialEnvmap::ClearTextures   bslightingshadermaterial.cpp:1161
namespace f4m_142827700 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// A derived part with two counted pointers at +0xc0 and +0xc8; BSLightingShaderMaterialBase_ClearTextures resets the base part.
struct CountedResetC0C8B : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0
	NiPointerAssign<NiRefObject> m_objectC8;  // c8

	void BSLightingShaderMaterialBase_ClearTextures();
	void BSLightingShaderMaterialEnvmap_ClearTextures();
};

// Resets the base part through BSLightingShaderMaterialBase_ClearTextures, then sets each counted pointer at +0xc0 and +0xc8 to null,
// releasing what it held (store before release).
void CountedResetC0C8B::BSLightingShaderMaterialEnvmap_ClearTextures()
{
	BSLightingShaderMaterialBase_ClearTextures();
	m_objectC0 = 0;
	m_objectC8 = 0;
}
}   // namespace f4m_142827700

// @f4 0x142827760
// BSLightingShaderMaterialEnvmap::GetTextures   bslightingshadermaterial.cpp:1175
namespace f4m_142827770 {
class NiSourceTexture;

// src: RTTI (.?AVBSLightingShaderMaterialBase@@); texture fields from GetTextures, names from the modding community
class BSLightingShaderMaterialBase {
public:
    virtual ~BSLightingShaderMaterialBase();

    uint32_t GetTextures(NiSourceTexture** textures)
    {
        uint32_t count = 0;
        if (diffuseTexture) {
            textures[count++] = diffuseTexture;
        }
        if (normalTexture) {
            textures[count++] = normalTexture;
        }
        if (rimSoftLightingTexture) {
            textures[count++] = rimSoftLightingTexture;
        }
        if (smoothnessSpecMaskTexture) {
            textures[count++] = smoothnessSpecMaskTexture;
        }
        return count;
    }

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiSourceTexture* diffuseTexture;             // 48
    NiSourceTexture* normalTexture;              // 50
    NiSourceTexture* rimSoftLightingTexture;     // 58
    NiSourceTexture* smoothnessSpecMaskTexture;  // 60
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
};

// src: RTTI (.?AVBSLightingShaderMaterialEnvmap@@)
class BSLightingShaderMaterialEnvmap : public BSLightingShaderMaterialBase {
public:
    NiSourceTexture* envmapTexture;  // C0
    NiSourceTexture* envmapMaskTexture;  // C8
};

// src: modding community (BSShaderMaterial::GetTextures, vtable slot 11) and RTTI. The base material's textures,
// then the environment map and its mask, each only when it is set; returns how many it wrote.
uint32_t GetTextures(BSLightingShaderMaterialEnvmap* material, NiSourceTexture** textures)
{
    uint32_t count = material->BSLightingShaderMaterialBase::GetTextures(textures);
    if (material->envmapTexture) {
        textures[count++] = material->envmapTexture;
    }
    if (material->envmapMaskTexture) {
        textures[count++] = material->envmapMaskTexture;
    }
    return count;
}
}   // namespace f4m_142827770

// @f4 0x1428277f0
// BSLightingShaderMaterialEnvmap::GetFeature   bslightingshadermaterial.cpp:1193
namespace f4m_142827800 {
int BSLightingShaderMaterialEnvmap_GetFeature(void* self) { return 1; }
}   // namespace f4m_142827800

// @f4 0x142827800
// BSLightingShaderMaterialEnvmap::SaveBinary   bslightingshadermaterial.cpp:1203
namespace f4m_142827810 {
struct SaveStream142827810 {
    virtual ~SaveStream142827810();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual uint64_t Write(const void* data, uint32_t size);

    uint64_t position;
};

struct SaveContext142827810 {
    uint8_t unk000[0x3a0];
    SaveStream142827810* stream;
};

struct Object142827810 {
    uint8_t unk00[0xd0];
    uint32_t value;
    bool flagA;
    bool flagB;
};

void BSLightingShaderMaterialBase_SaveBinary(Object142827810* object, SaveContext142827810* context);

// Saves the base part, then the value and the two flags.
void BSLightingShaderMaterialEnvmap_SaveBinary(Object142827810* object, SaveContext142827810* context)
{
    BSLightingShaderMaterialBase_SaveBinary(object, context);

    SaveStream142827810* stream = context->stream;
    stream->position += stream->Write(&object->value, 4);
    stream = context->stream;
    stream->position += stream->Write(&object->flagA, 1);
    stream = context->stream;
    stream->position += stream->Write(&object->flagB, 1);
}
}   // namespace f4m_142827810

// @f4 0x1428278a0
// BSLightingShaderMaterialEnvmap::LoadBinary   bslightingshadermaterial.cpp:1219
namespace f4m_1428278b0 {
// src: modding community (NiBinaryStream: Read is slot 5, the count so far at +8)
class EnvmapBinaryStream {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);   // slot 5

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: the file version at +8, its input stream at +0x398)
struct EnvmapStream {
    uint8_t unk000[8];
    uint32_t version;              // 08
    uint8_t unk00C[0x38c];
    EnvmapBinaryStream* input;     // 398
};

// src: modding community (NiStreamLoadBinary, inlined)
template <class T>
inline void EnvmapLoadBinary(EnvmapStream& stream, T& value)
{
    EnvmapBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

// src: RTTI (.?AVBSLightingShaderMaterialEnvmap@@); the fields this function loads
struct BSLightingShaderMaterialEnvmapView {
    uint8_t unk00[0xd0];
    float envmapScale;      // D0
    bool unkD4;             // D4
    bool unkD5;             // D5
};

void BSLightingShaderMaterialBase_LoadBinary(BSLightingShaderMaterialEnvmapView* material, EnvmapStream& stream);   // the base material's load

// src: RTTI (slot 13 of BSLightingShaderMaterialEnvmap's vtable); the function's name is not known. Loads the base
// material and the envmap scale, then (from stream version 0x7D) the two flags at +0xD4 and +0xD5.
void BSLightingShaderMaterialEnvmap_LoadBinary(BSLightingShaderMaterialEnvmapView* material, EnvmapStream& stream)
{
    BSLightingShaderMaterialBase_LoadBinary(material, stream);
    EnvmapLoadBinary(stream, material->envmapScale);
    if (stream.version >= 0x7d) {
        EnvmapLoadBinary(stream, material->unkD4);
        EnvmapLoadBinary(stream, material->unkD5);
    }
}
}   // namespace f4m_1428278b0

// @f4 0x142827940
// BSLightingShaderMaterialEnvmap::OnPrefetchTextures   bslightingshadermaterial.cpp:1114
namespace f4m_142827950 {
extern unsigned char DAT_1430967d8[];
extern unsigned char ctextures[];

void BSTextureSet_AttemptPrefetch(void* object, void* target, unsigned char* name, uint32_t index, uint32_t flags);

void BSLightingShaderMaterialEnvmap_OnPrefetchTextures(void* object, void* target, void* source)
{
    BSTextureSet_AttemptPrefetch(source, target, DAT_1430967d8, 5, 0);
    BSTextureSet_AttemptPrefetch(source, target, ctextures, 1, 0);
}
}   // namespace f4m_142827950

// @f4 0x1428279a0
// BSLightingShaderMaterialEnvmap::OnLoadTextureSet   bslightingshadermaterial.cpp:1126
namespace f4m_1428279b0 {
// src: PC_PDB_2019 0x1428279b0

class BSTextureSet;

class NiTexture {
public:
    void** m_vtable;
    volatile long m_refCount;
};

template <class T> class NiPointer {
public:
    T* p;
    NiPointer() throw() : p(0) {}
    NiPointer& operator=(T* v) throw()
    {
        T* old = p;
        if (old != v) {
            if (v) _InterlockedIncrement(&v->m_refCount);
            p = v;
            if (old) {
                long remaining = _InterlockedDecrement(&old->m_refCount);
                if (remaining == 0)
                    ((void (*)(T*))old->m_vtable[1])(old);
            }
        }
        return *this;
    }
    NiPointer& operator=(int v) throw() { return operator=((T*)v); }
    operator T*() const throw() { return p; }
};

class BSLightingShaderMaterialBase {
protected:
    virtual void OnLoadTextureSet(BSTextureSet const* apTextureSet);
    void LoadBaseTextures(BSTextureSet const* apTextureSet);
};

extern "C" {
    extern NiTexture* DAT_146541ff8;
    extern NiTexture* DAT_146542000;
    extern NiTexture* DAT_146541fc8;
}

class BSLightingShaderMaterialEnvmap : public BSLightingShaderMaterialBase {
    char pad0[0xb8];
    NiPointer<NiTexture> spEnvTexture;
    NiPointer<NiTexture> spEnvMaskTexture;
public:
    void OnLoadTextureSet(BSTextureSet const* apTextureSet);
};

void BSLightingShaderMaterialEnvmap::OnLoadTextureSet(BSTextureSet const* apTextureSet)
{
    BSLightingShaderMaterialBase::LoadBaseTextures(apTextureSet);
    void** vt = *(void***)apTextureSet;
    ((void (*)(BSTextureSet const*, unsigned int, NiPointer<NiTexture>*, bool))vt[43])(
        apTextureSet, 4, &spEnvTexture, true);

    if (spEnvMaskTexture == DAT_146541ff8)
        spEnvMaskTexture = 0;
    if (spEnvTexture == DAT_146542000)
        spEnvTexture = DAT_146541fc8;
}
}   // namespace f4m_1428279b0

// @f4 0x142827a60
// BSLightingShaderMaterialEnvmap::OnLoadTextureSet   bslightingshadermaterial.cpp:1139
namespace f4m_142827a70 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

class NiTexture : public NiRefObject {};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* p)
    {
        if (m_pObject != p)
        {
            T* old = m_pObject;
            if (p)
                _InterlockedIncrement(&p->refCount);
            m_pObject = p;
            if (old && AtomicDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
    T* m_pObject;
};

namespace BSTextureDB { struct DBTraits; }
namespace BSResource {
    template <class T> class EntryDB;
    template <class T, class DB> struct EntryDBTraits { struct CArgs; };
    template <class T, class A> class Entry;
    template <class E, class DB> class RHandleType { public: E* pEntry; };
}

typedef BSResource::RHandleType<
    BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BSTextureDB::DBTraits> > TextureHandle;

class BSTextureSet {
public:
    virtual void sv0();
    virtual void sv1();
    virtual void sv2();
    virtual void sv3();
    virtual void sv4();
    virtual void sv5();
    virtual void sv6();
    virtual void sv7();
    virtual void sv8();
    virtual void sv9();
    virtual void sv10();
    virtual void sv11();
    virtual void sv12();
    virtual void sv13();
    virtual void sv14();
    virtual void sv15();
    virtual void sv16();
    virtual void sv17();
    virtual void sv18();
    virtual void sv19();
    virtual void sv20();
    virtual void sv21();
    virtual void sv22();
    virtual void sv23();
    virtual void sv24();
    virtual void sv25();
    virtual void sv26();
    virtual void sv27();
    virtual void sv28();
    virtual void sv29();
    virtual void sv30();
    virtual void sv31();
    virtual void sv32();
    virtual void sv33();
    virtual void sv34();
    virtual void sv35();
    virtual void sv36();
    virtual void sv37();
    virtual void sv38();
    virtual void sv39();
    virtual void sv40();
    virtual void sv41();
    virtual void LoadTexture(TextureHandle* handle, unsigned int index, NiPointer<NiTexture>* out, bool flag) const;
};

class BSLightingShaderMaterialBase {
public:
    virtual ~BSLightingShaderMaterialBase();
    virtual void mv0();
    virtual void mv1();
    virtual void mv2();
    virtual void mv3();
    virtual void mv4();
    virtual void mv5();
    virtual void mv6();
    virtual void mv7();
    virtual void mv8();
    virtual void mv9();
    virtual void mv10();
    virtual void mv11();
    virtual void mv12();
    virtual void mv13();
    virtual void mv14();
    virtual void OnLoadTextureSet(const BSTextureSet* apTextureSet, TextureHandle* apInHandles);
protected:
    void LoadBaseTextures(const BSTextureSet* apTextureSet, TextureHandle* apInHandles);
    char pad08[0xc0 - 0x8];
};

class BSLightingShaderMaterialEnvmap : public BSLightingShaderMaterialBase {
public:
    virtual void OnLoadTextureSet(const BSTextureSet* apTextureSet, TextureHandle* apInHandles);
    NiPointer<NiTexture> spEnvTexture;      // 0xc0
    NiPointer<NiTexture> spEnvMaskTexture;  // 0xc8
};

extern NiTexture* DAT_146541ff8;
extern NiTexture* DAT_146542000;
extern NiTexture* DAT_146541fc8;

// src: PC_PDB_2019 0x142827a70
void BSLightingShaderMaterialEnvmap::OnLoadTextureSet(const BSTextureSet* apTextureSet, TextureHandle* apInHandles)
{
    LoadBaseTextures(apTextureSet, apInHandles);
    apTextureSet->LoadTexture(&apInHandles[4], 4, &spEnvTexture, true);
    if (spEnvMaskTexture.m_pObject == DAT_146541ff8)
        spEnvMaskTexture = 0;
    if (spEnvTexture.m_pObject == DAT_146542000)
        spEnvTexture = DAT_146541fc8;
}
}   // namespace f4m_142827a70

// @f4 0x142827b30
// BSLightingShaderMaterialEnvmap::DoReceiveValuesFromRootMaterial   bslightingshadermaterial.cpp:1054
namespace f4m_142827b40 {
struct Source_142827b40 {
    char pad00[0x54];
    bool value;  // 54
};
struct Object_142827b40 {
    char pad00[0xd5];
    bool value;  // D5
};

// Takes the source's flag (+0x54) unless the object's flag (+0xd5) is already set.
void BSLightingShaderMaterialEnvmap_DoReceiveValuesFromRootMaterial(Object_142827b40* object, Source_142827b40* source)
{
    if (!object->value) {
        object->value = source->value;
    }
}
}   // namespace f4m_142827b40

// @f4 0x142827b50
// BSLightingShaderMaterialEye::BSLightingShaderMaterialEye   bslightingshadermaterial.cpp:1347
namespace f4m_142827b60 {
extern "C" void BSLightingShaderMaterialBase_ctor(void* self);

// The eye material's vtable.  src: symbol
extern "C" void* DAT_143095f08[];

// A reference-counted object with the count at +0x08.  src: reasoned name
struct RefObject
{
    uint8_t m_auGap00[8];
    volatile long m_uRefCount;  // 0x08
};

extern "C" RefObject* DAT_146541fc8;
extern "C" RefObject* DAT_146541ff8;

extern "C" float NiPoint3_ZERO;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

// The material being constructed.  src: reasoned name
struct EyeMaterial
{
    void* m_pVtable;        // 0x000
    uint8_t m_auGap008[0xb8];
    RefObject* m_pFieldC0;  // 0x0c0
    RefObject* m_pFieldC8;  // 0x0c8
    float m_fFieldD0;       // 0x0d0
    float m_fFieldD4;       // 0x0d4
    float m_fFieldD8;       // 0x0d8
    float m_fFieldDC;       // 0x0dc
    float m_fFieldE0;       // 0x0e0
    float m_fFieldE4;       // 0x0e4
    float m_fFieldE8;       // 0x0e8
};

// src: reasoned name — constructs the eye material.
EyeMaterial* BSLightingShaderMaterialEye_ctor(EyeMaterial* self)
{
    BSLightingShaderMaterialBase_ctor(self);
    self->m_pVtable = DAT_143095f08;

    RefObject* first = DAT_146541fc8;
    self->m_pFieldC0 = first;
    first = DAT_146541fc8;
    if (first)
        _InterlockedIncrement(&first->m_uRefCount);
    self->m_pFieldC0 = first;

    RefObject* second = DAT_146541ff8;
    self->m_pFieldC8 = second;
    second = DAT_146541ff8;
    if (second)
        _InterlockedIncrement(&second->m_uRefCount);
    self->m_pFieldC8 = second;

    self->m_fFieldE8 = 1.0f;
    self->m_fFieldD0 = NiPoint3_ZERO;
    self->m_fFieldD4 = DAT_145c08da4;
    self->m_fFieldD8 = DAT_145c08da8;
    self->m_fFieldDC = NiPoint3_ZERO;
    self->m_fFieldE0 = DAT_145c08da4;
    self->m_fFieldE4 = DAT_145c08da8;

    return self;
}
}   // namespace f4m_142827b60

// @f4 0x142827c30
// BSLightingShaderMaterialEye::~BSLightingShaderMaterialEye   bslightingshadermaterial.cpp:1356
namespace f4m_142827c40 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// src: RTTI (??_7BSLightingShaderMaterialEye@@6B@ at DAT_143095f08, the vtable this teardown installs).
extern void* DAT_143095f08;

// A BSLightingShaderMaterialEye: the base material part (torn down by BSLightingShaderMaterialBase_dtor), then two
// counted texture pointers at +0xc0 and +0xc8.
struct EyeMaterial : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0
	NiPointerAssign<NiRefObject> m_objectC8;  // c8

	void BSLightingShaderMaterialEye_dtor();
	void BSLightingShaderMaterialBase_dtor();
};

// The destructor written out: installs the class's vtable, sets the pointers at +0xc0 and +0xc8 to null, runs
// the two pointers' destructors last to first, then the base part's teardown.
void EyeMaterial::BSLightingShaderMaterialEye_dtor()
{
	m_unk00 = &DAT_143095f08;
	m_objectC0 = 0;
	m_objectC8 = 0;
	m_objectC8.Release();
	m_objectC0.Release();
	BSLightingShaderMaterialBase_dtor();
}
}   // namespace f4m_142827c40

// @f4 0x142827ce0
// BSLightingShaderMaterialEye::Create   bslightingshadermaterial.cpp:1366
namespace f4m_142827cf0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLightingShaderMaterialEye_ctor(void*);

void BSLightingShaderMaterialEye_Create()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(DAT_1438cc980, 240, 0, 0);
    if (result != 0) {
        BSLightingShaderMaterialEye_ctor(result);
    }
}
}   // namespace f4m_142827cf0

// @f4 0x142827d40
// BSLightingShaderMaterialEye::CopyMembers   bslightingshadermaterial.cpp:1376
namespace f4m_142827d50 {
struct NiTexture
{
    virtual void unk00();
    virtual void DeleteThis();
    long refCount; // +8
};

class BSShaderMaterial
{
public:
    char pad[0xc0];
    NiTexture* spEnvTexture;      // +0xc0
    NiTexture* spEnvMaskTexture;  // +0xc8
    NiPoint3 kEyeCenter[2];       // +0xd0
    float fEnvmapScale;           // +0xe8
};

struct BSLightingShaderMaterialBase
{
    void CopyMembers(const BSShaderMaterial* apSource);
};

struct BSLightingShaderMaterialEye
{
    char pad[0xb8];               // includes the vtable pointer and the base fields
    NiTexture* spEnvTexture;      // +0xc0
    NiTexture* spEnvMaskTexture;  // +0xc8
    NiPoint3 kEyeCenter[2];       // +0xd0
    float fEnvmapScale;           // +0xe8
    virtual void CopyMembers(const BSShaderMaterial* apSource);
};

static inline void AssignTexture(NiTexture** slot, NiTexture* const* source)
{
    NiTexture* previous = *slot;
    NiTexture* incoming = *source;
    if (previous != incoming)
    {
        if (incoming != nullptr)
            _InterlockedIncrement(&incoming->refCount);
        *slot = incoming;
        if (previous != nullptr)
        {
            unsigned int newRefCount = _InterlockedDecrement(&previous->refCount);
            if (newRefCount == 0)
                previous->DeleteThis();
        }
    }
}

void BSLightingShaderMaterialEye::CopyMembers(const BSShaderMaterial* apSource) // src: PC_PDB_2019 0x142827d50
{
    reinterpret_cast<BSLightingShaderMaterialBase*>(this)->CopyMembers(apSource);
    AssignTexture(&this->spEnvTexture, &apSource->spEnvTexture);
    AssignTexture(&this->spEnvMaskTexture, &apSource->spEnvMaskTexture);
    this->fEnvmapScale = apSource->fEnvmapScale;
    this->kEyeCenter[0] = apSource->kEyeCenter[0];
    this->kEyeCenter[1] = apSource->kEyeCenter[1];
}
}   // namespace f4m_142827d50

// @f4 0x142827e30
// BSLightingShaderMaterialEye::ComputeCRC32   bslightingshadermaterial.cpp:1421
namespace f4m_142827e40 {
// An eye material's CRC: the base material's, then the name of the texture set's environment texture (upper case),
// then the envmap scale and both eye centres.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (enumerator names)
enum TextureTypeEnum
{
    TEXTYPE_ENV = 4
};

enum ForceCaseMode
{
    FORCE_CASE_NONE = 0,
    FORCE_CASE_LOWER = 1,
    FORCE_CASE_UPPER = 2
};

// BSCRC32::GenerateCRC, the string and the data forms (src: PDB 1.10.155)
uint32_t BSCRC32_GenerateCRC(uint32_t& crc, const char* string, ForceCaseMode forceCase, uint32_t initialValue);
void BSCRC32_GenerateCRC_2(uint32_t& crc, const void* data, uint32_t byteCount, uint32_t initialValue);

// src: RTTI (BSTextureSet); slots 01-28 named by their offset, GetTextureFilename (29) from the PDB 1.10.155
class BSTextureSet
{
public:
    virtual ~BSTextureSet();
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
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual const char* GetTextureFilename(TextureTypeEnum type) const = 0;
};

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h); only the read is needed here.
template <class T>
class NiPointer
{
public:
    T* get() const
    {
        return _ptr;
    }

    T* _ptr;
};

// The point's own copy members, member-wise (src: PDB 1.10.155).
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: RTTI (BSLightingShaderMaterialBase); spTextureSet as F4SE 0.6.23 NiMaterials.h names it
class BSLightingShaderMaterialBase
{
public:
    // BSLightingShaderMaterialBase::ComputeCRC32 (src: PDB 1.10.155)
    uint32_t BSLightingShaderMaterialBase_ComputeCRC32(uint32_t unique, bool combining) const;

    uint8_t unknown000[0x78];
    NiPointer<BSTextureSet> spTextureSet;  // 78
    uint8_t unknown080[0x40];
};

// src: RTTI (BSLightingShaderMaterialEye); the members as F4SE 0.6.23 NiMaterials.h names them, at the offsets this
// build uses (0x20 lower than F4SE's comments)
class BSLightingShaderMaterialEye : public BSLightingShaderMaterialBase
{
public:
    uint32_t ComputeCRC32(uint32_t unique, bool combining) const;

    uint8_t unknown0C0[0x10];
    NiPoint3 kEyeCenter[2];  // D0
    float fEnvmapScale;      // E8
};

// src: PDB 1.10.155 (function name)
uint32_t BSLightingShaderMaterialEye::ComputeCRC32(uint32_t unique, bool combining) const
{
    uint32_t crc = BSLightingShaderMaterialBase::BSLightingShaderMaterialBase_ComputeCRC32(unique, combining);
    if (spTextureSet.get()) {
        BSCRC32_GenerateCRC(crc, spTextureSet.get()->GetTextureFilename(TEXTYPE_ENV), FORCE_CASE_UPPER, crc);
    }

    struct Databuffer
    {
        float fEnvmapScale;
        NiPoint3 kEyeCenter[2];
    };

    Databuffer db;
    db.fEnvmapScale = fEnvmapScale;
    db.kEyeCenter[0] = kEyeCenter[0];
    db.kEyeCenter[1] = kEyeCenter[1];

    uint32_t result;
    BSCRC32_GenerateCRC_2(result, &db, sizeof(db), crc);
    return result;
}
}   // namespace f4m_142827e40

// @f4 0x142827f00
// BSLightingShaderMaterialEye::ClearTextures   bslightingshadermaterial.cpp:1477
namespace f4m_142827f10 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// A derived part with two counted pointers at +0xc0 and +0xc8; BSLightingShaderMaterialBase_ClearTextures resets the base part.
struct CountedResetC0C8 : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0
	NiPointerAssign<NiRefObject> m_objectC8;  // c8

	void BSLightingShaderMaterialBase_ClearTextures();
	void BSLightingShaderMaterialEye_ClearTextures();
};

// Resets the base part through BSLightingShaderMaterialBase_ClearTextures, then sets each counted pointer at +0xc0 and +0xc8 to null,
// releasing what it held (store before release).
void CountedResetC0C8::BSLightingShaderMaterialEye_ClearTextures()
{
	BSLightingShaderMaterialBase_ClearTextures();
	m_objectC0 = 0;
	m_objectC8 = 0;
}
}   // namespace f4m_142827f10

// @f4 0x142827f70
// BSLightingShaderMaterialEye::GetTextures   bslightingshadermaterial.cpp:1491
namespace f4m_142827f80 {
class NiSourceTexture;

// src: RTTI (.?AVBSLightingShaderMaterialBase@@); texture fields from GetTextures, names from the modding community
class BSLightingShaderMaterialBase {
public:
    virtual ~BSLightingShaderMaterialBase();

    uint32_t GetTextures(NiSourceTexture** textures)
    {
        uint32_t count = 0;
        if (diffuseTexture) {
            textures[count++] = diffuseTexture;
        }
        if (normalTexture) {
            textures[count++] = normalTexture;
        }
        if (rimSoftLightingTexture) {
            textures[count++] = rimSoftLightingTexture;
        }
        if (smoothnessSpecMaskTexture) {
            textures[count++] = smoothnessSpecMaskTexture;
        }
        return count;
    }

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiSourceTexture* diffuseTexture;             // 48
    NiSourceTexture* normalTexture;              // 50
    NiSourceTexture* rimSoftLightingTexture;     // 58
    NiSourceTexture* smoothnessSpecMaskTexture;  // 60
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
};

// src: RTTI (.?AVBSLightingShaderMaterialEye@@)
class BSLightingShaderMaterialEye : public BSLightingShaderMaterialBase {
public:
    NiSourceTexture* envmapTexture;  // C0
    NiSourceTexture* envmapMaskTexture;  // C8
};

// src: modding community (BSShaderMaterial::GetTextures, vtable slot 11) and RTTI. The base material's textures,
// then the eye environment map and its mask, each only when it is set; returns how many it wrote.
uint32_t GetTextures(BSLightingShaderMaterialEye* material, NiSourceTexture** textures)
{
    uint32_t count = material->BSLightingShaderMaterialBase::GetTextures(textures);
    if (material->envmapTexture) {
        textures[count++] = material->envmapTexture;
    }
    if (material->envmapMaskTexture) {
        textures[count++] = material->envmapMaskTexture;
    }
    return count;
}
}   // namespace f4m_142827f80

// @f4 0x142828000
// BSLightingShaderMaterialEye::GetFeature   bslightingshadermaterial.cpp:1509
namespace f4m_142828010 {
int BSLightingShaderMaterialEye_GetFeature(void* self) { return 16; }
}   // namespace f4m_142828010

// @f4 0x142828010
// BSLightingShaderMaterialEye::SaveBinary   bslightingshadermaterial.cpp:1519
namespace f4m_142828020 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: modding community (NiPoint3)
struct EyeMaterialPoint3 {
    float x;
    float y;
    float z;
};

// src: RTTI (.?AVBSLightingShaderMaterialEye@@, a BSLightingShaderMaterialBase); fields from these functions, names
// from the modding community
struct EyeMaterialStreamView {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    EyeMaterialPoint3 leftEyeReflectionCenter;   // D0
    EyeMaterialPoint3 rightEyeReflectionCenter;  // DC
    float eyeEnvmapScale;                        // E8
};

void BSLightingShaderMaterialBase_SaveBinary(EyeMaterialStreamView* material, PairStream& stream);  // the base material's SaveBinary
void NiPoint3_SaveBinary(const EyeMaterialPoint3* point, PairStream& stream);  // NiPoint3::SaveBinary

// src: modding community (BSShaderMaterial::SaveBinary, slot 12, overridden by BSLightingShaderMaterialEye) and RTTI.
// Streams the base material, the environment-map scale and the two eye reflection centers.
void SaveBinary(EyeMaterialStreamView* material, PairStream& stream)
{
    BSLightingShaderMaterialBase_SaveBinary(material, stream);
    PairSaveBinary(stream, material->eyeEnvmapScale);
    NiPoint3_SaveBinary(&material->leftEyeReflectionCenter, stream);
    NiPoint3_SaveBinary(&material->rightEyeReflectionCenter, stream);
}
}   // namespace f4m_142828020

// @f4 0x142828080
// BSLightingShaderMaterialEye::LoadBinary   bslightingshadermaterial.cpp:1532
namespace f4m_142828090 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: modding community (NiPoint3)
struct EyeMaterialPoint3 {
    float x;
    float y;
    float z;
};

// src: RTTI (.?AVBSLightingShaderMaterialEye@@, a BSLightingShaderMaterialBase); fields from these functions, names
// from the modding community
struct EyeMaterialStreamView {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    EyeMaterialPoint3 leftEyeReflectionCenter;   // D0
    EyeMaterialPoint3 rightEyeReflectionCenter;  // DC
    float eyeEnvmapScale;                        // E8
};

void BSLightingShaderMaterialBase_LoadBinary(EyeMaterialStreamView* material, PairStream& stream);  // the base material's LoadBinary
void NiPoint3_LoadBinary(EyeMaterialPoint3* point, PairStream& stream);  // NiPoint3::LoadBinary

// src: modding community (BSShaderMaterial::LoadBinary, slot 13, overridden by BSLightingShaderMaterialEye) and RTTI.
// Streams the base material, the environment-map scale and the two eye reflection centers.
void LoadBinary(EyeMaterialStreamView* material, PairStream& stream)
{
    BSLightingShaderMaterialBase_LoadBinary(material, stream);
    PairLoadBinary(stream, material->eyeEnvmapScale);
    NiPoint3_LoadBinary(&material->leftEyeReflectionCenter, stream);
    NiPoint3_LoadBinary(&material->rightEyeReflectionCenter, stream);
}
}   // namespace f4m_142828090

// @f4 0x1428280f0
// BSLightingShaderMaterialEye::OnPrefetchTextures   bslightingshadermaterial.cpp:1443
namespace f4m_142828100 {
extern const char DAT_1430967d8[];
extern const char ctextures_2[];

void BSTextureSet_AttemptPrefetch(void* a, void* b, const char* key, int value, int index);

void BSLightingShaderMaterialEye_OnPrefetchTextures(void* self, void* target, void* holder)
{
    BSTextureSet_AttemptPrefetch(holder, target, DAT_1430967d8, 5, 0);
    BSTextureSet_AttemptPrefetch(holder, target, ctextures_2, 1, 0);
}
}   // namespace f4m_142828100

// @f4 0x142828150
// BSLightingShaderMaterialEye::OnLoadTextureSet   bslightingshadermaterial.cpp:1457
namespace f4m_142828160 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The object the material's textures are handed to (its type is not known): only the virtuals at slots 0x2a and
// 0x2b (0x150, 0x158) are used by the material classes.
class TextureSlotTarget
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A(void* a_name, int a_slot, NiPointer<NiRefObject>* a_texture, bool a_flag);
	virtual void Unk2B(int a_slot, NiPointer<NiRefObject>* a_texture, bool a_flag);
};

// A BSLightingShaderMaterialGlowmap as this method sees it: the base material part (its own method
// BSLightingShaderMaterialBase_LoadBaseTextures does the base textures), then the texture pointer at +0xc0.
struct GlowmapMaterialTextures : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_LoadBaseTextures(TextureSlotTarget* a_target);
	void BSLightingShaderMaterialEye_OnLoadTextureSet(TextureSlotTarget* a_target);
};

// Hands the material's textures to the target: the base part's first, then the texture at +0xc0 as slot 4.
void GlowmapMaterialTextures::BSLightingShaderMaterialEye_OnLoadTextureSet(TextureSlotTarget* a_target)
{
	BSLightingShaderMaterialBase_LoadBaseTextures(a_target);
	a_target->Unk2B(4, &m_objectC0, true);
}
}   // namespace f4m_142828160

// @f4 0x1428281a0
// BSLightingShaderMaterialEye::OnLoadTextureSet   bslightingshadermaterial.cpp:1468
namespace f4m_1428281b0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The object the material's textures are handed to (its type is not known): only the virtuals at slots 0x2a and
// 0x2b (0x150, 0x158) are used by the material classes.
class MaterialTextureTarget
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A(void* a_name, int a_slot, NiPointer<NiRefObject>* a_texture, bool a_flag);
	virtual void Unk2B(int a_slot, NiPointer<NiRefObject>* a_texture, int a_flag);
};

// The texture names the material's textures are loaded from (one entry a slot; the type of an entry is not known).
struct MaterialTextureNames
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	void* m_unk10;  // 10
	void* m_unk18;  // 18
	void* m_unk20;  // 20
};

// A BSLightingShaderMaterialGlowmap as this method sees it: the base material part (its own method
// BSLightingShaderMaterialBase_LoadBaseTextures_2 loads the base textures), then the texture pointer at +0xc0.
struct GlowmapMaterialLoad : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_LoadBaseTextures_2(MaterialTextureTarget* a_target, MaterialTextureNames* a_names);
	void BSLightingShaderMaterialEye_OnLoadTextureSet_2(MaterialTextureTarget* a_target, MaterialTextureNames* a_names);
};

// Loads the material's textures through the target: the base part's first, then the texture at +0xc0 from the
// name of slot 4.
void GlowmapMaterialLoad::BSLightingShaderMaterialEye_OnLoadTextureSet_2(MaterialTextureTarget* a_target, MaterialTextureNames* a_names)
{
	BSLightingShaderMaterialBase_LoadBaseTextures_2(a_target, a_names);
	a_target->Unk2A(&a_names->m_unk20, 4, &m_objectC0, true);
}
}   // namespace f4m_1428281b0

// @f4 0x142828200
// BSLightingShaderMaterialGlowmap::BSLightingShaderMaterialGlowmap   bslightingshadermaterial.cpp:1662
namespace f4m_142828210 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// src: RTTI (??_7BSLightingShaderMaterialGlowmap@@6B@ at DAT_143095fa8, the vtable this constructor installs).
extern void* DAT_143095fa8;

// The default texture (a counted object held in a global).
extern NiRefObject* DAT_146541ff8;

// A BSLightingShaderMaterialGlowmap: the base material part (built by BSLightingShaderMaterialBase_ctor), then one counted
// texture pointer at +0xc0.
struct GlowmapMaterialCtor : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_ctor();
	GlowmapMaterialCtor* BSLightingShaderMaterialGlowmap_ctor();
};

// The constructor written out: builds the base part, installs the class's vtable, then points the texture at +0xc0
// at the default texture, raising its count.
GlowmapMaterialCtor* GlowmapMaterialCtor::BSLightingShaderMaterialGlowmap_ctor()
{
	BSLightingShaderMaterialBase_ctor();
	m_unk00 = &DAT_143095fa8;
	m_objectC0.m_object = DAT_146541ff8;
	NiRefObject* object = DAT_146541ff8;
	if (object) {
		_InterlockedIncrement(&object->m_refCount);
	}
	m_objectC0.m_object = object;
	return this;
}
}   // namespace f4m_142828210

// @f4 0x142828250
// BSLightingShaderMaterialGlowmap::~BSLightingShaderMaterialGlowmap   bslightingshadermaterial.cpp:1669
namespace f4m_142828260 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// src: RTTI (??_7BSLightingShaderMaterialGlowmap@@6B@ at DAT_143095fa8, the vtable this teardown installs).
extern void* DAT_143095fa8;

// A BSLightingShaderMaterialGlowmap: the base material part (torn down by BSLightingShaderMaterialBase_dtor), then one counted texture
// pointer at +0xc0.
struct GlowmapMaterial : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0

	void* BSLightingShaderMaterialGlowmap_dtor();
	void* BSLightingShaderMaterialBase_dtor();
};

// The destructor written out: installs the class's vtable, sets the pointer at +0xc0 to null, runs its destructor,
// then the base part's teardown (its result returned).
void* GlowmapMaterial::BSLightingShaderMaterialGlowmap_dtor()
{
	m_unk00 = &DAT_143095fa8;
	NiRefObject* old = m_objectC0.m_object;
	if (old) {
		m_objectC0.m_object = 0;
		old->DecRefCount();
	}
	m_objectC0.Release();
	return BSLightingShaderMaterialBase_dtor();
}
}   // namespace f4m_142828260

// @f4 0x142828350
// BSLightingShaderMaterialGlowmap::CopyMembers   bslightingshadermaterial.cpp:1688
namespace f4m_142828360 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// The derived part adds one counted pointer at +0xc0.
struct CountedCopyC0D : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialGlowmap_CopyMembers(const CountedCopyC0D& a_other);
};

// Copies the base part through BSLightingShaderMaterialBase_CopyMembers, then assigns the counted pointer at +0xc0 (skipped when equal; the new
// object's count is raised, it is stored, the old one released).
void CountedCopyC0D::BSLightingShaderMaterialGlowmap_CopyMembers(const CountedCopyC0D& a_other)
{
	BSLightingShaderMaterialBase_CopyMembers(a_other);
	NiRefObject* old = m_objectC0.m_object;
	NiRefObject* object = a_other.m_objectC0.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_objectC0.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace f4m_142828360

// @f4 0x1428283b0
// BSLightingShaderMaterialGlowmap::ComputeCRC32   bslightingshadermaterial.cpp:1724
namespace f4m_1428283c0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The texture set a material holds at +0x78 (a counted object): the virtual at slot 0x29 (+0x148) returns the name
// of a texture slot. The other virtuals are declared by placeholder names.
class MaterialTextureSet : public NiRefObject
{
public:
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual const char* Unk29(int a_slot);
};

// Folds a string into a running hash value.
void BSCRC32_GenerateCRC(unsigned int* a_hash, const char* a_string, int a_mode, unsigned int a_seed);

// A BSLightingShaderMaterialGlowmap as this method sees it: the base material part (its own hash
// BSLightingShaderMaterialBase_ComputeCRC32), the texture set at +0x78 in it.
struct GlowmapMaterialHash : CountedCopyBase
{
	unsigned int BSLightingShaderMaterialBase_ComputeCRC32();
	unsigned int BSLightingShaderMaterialGlowmap_ComputeCRC32();
};

// The material's hash: the base part's, then folded with the name of the texture set's slot 2 when there is a
// texture set.
unsigned int GlowmapMaterialHash::BSLightingShaderMaterialGlowmap_ComputeCRC32()
{
	unsigned int hash = BSLightingShaderMaterialBase_ComputeCRC32();
	if (m_object78.m_object) {
		BSCRC32_GenerateCRC(&hash, static_cast<MaterialTextureSet*>(m_object78.m_object)->Unk29(2), 2, hash);
	}
	return hash;
}
}   // namespace f4m_1428283c0

// @f4 0x142828410
// BSLightingShaderMaterialGlowmap::ClearTextures   bslightingshadermaterial.cpp:1755
namespace f4m_142828420 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// A derived part with one counted pointer at +0xc0; BSLightingShaderMaterialBase_ClearTextures resets the base part.
struct CountedResetC0B : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_ClearTextures();
	void BSLightingShaderMaterialGlowmap_ClearTextures();
};

// Resets the base part through BSLightingShaderMaterialBase_ClearTextures, then sets the counted pointer at +0xc0 to null, releasing what it
// held (store before release; the count's decrement and the deletion at zero written out).
void CountedResetC0B::BSLightingShaderMaterialGlowmap_ClearTextures()
{
	BSLightingShaderMaterialBase_ClearTextures();
	NiRefObject* old = m_objectC0.m_object;
	if (old) {
		m_objectC0.m_object = 0;
		if (_InterlockedDecrement(&old->m_refCount) == 0) {
			old->DeleteThis();
		}
	}
}
}   // namespace f4m_142828420

// @f4 0x142828460
// BSLightingShaderMaterialGlowmap::GetTextures   bslightingshadermaterial.cpp:1768
namespace f4m_142828470 {
class NiSourceTexture;

// src: RTTI (.?AVBSLightingShaderMaterialBase@@); texture fields from GetTextures, names from the modding community
class BSLightingShaderMaterialBase {
public:
    virtual ~BSLightingShaderMaterialBase();

    uint32_t GetTextures(NiSourceTexture** textures)
    {
        uint32_t count = 0;
        if (diffuseTexture) {
            textures[count++] = diffuseTexture;
        }
        if (normalTexture) {
            textures[count++] = normalTexture;
        }
        if (rimSoftLightingTexture) {
            textures[count++] = rimSoftLightingTexture;
        }
        if (smoothnessSpecMaskTexture) {
            textures[count++] = smoothnessSpecMaskTexture;
        }
        return count;
    }

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiSourceTexture* diffuseTexture;             // 48
    NiSourceTexture* normalTexture;              // 50
    NiSourceTexture* rimSoftLightingTexture;     // 58
    NiSourceTexture* smoothnessSpecMaskTexture;  // 60
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
};

// src: RTTI (.?AVBSLightingShaderMaterialGlowmap@@)
class BSLightingShaderMaterialGlowmap : public BSLightingShaderMaterialBase {
public:
    NiSourceTexture* glowTexture;  // C0
};

// src: modding community (BSShaderMaterial::GetTextures, vtable slot 11) and RTTI. The base material's textures,
// then the glow map, each only when it is set; returns how many it wrote.
uint32_t GetTextures(BSLightingShaderMaterialGlowmap* material, NiSourceTexture** textures)
{
    uint32_t count = material->BSLightingShaderMaterialBase::GetTextures(textures);
    if (material->glowTexture) {
        textures[count++] = material->glowTexture;
    }
    return count;
}
}   // namespace f4m_142828470

// @f4 0x1428284d0
// BSLightingShaderMaterialGlowmap::GetFeature   bslightingshadermaterial.cpp:1784
namespace f4m_1428284e0 {
int BSLightingShaderMaterialGlowmap_GetFeature(void* self) { return 2; }
}   // namespace f4m_1428284e0

// @f4 0x1428284e0
// BSLightingShaderMaterialGlowmap::OnLoadTextureSet   bslightingshadermaterial.cpp:1737
namespace f4m_1428284f0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The object the material's textures are handed to (its type is not known): only the virtuals at slots 0x2a and
// 0x2b (0x150, 0x158) are used by the material classes.
class MaterialTextureTarget
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A(void* a_name, int a_slot, NiPointer<NiRefObject>* a_texture, bool a_flag);
	virtual void Unk2B(int a_slot, NiPointer<NiRefObject>* a_texture, int a_flag);
};

// A BSLightingShaderMaterialParallax as this method sees it: the base material part (its own method
// BSLightingShaderMaterialBase_LoadBaseTextures does the base textures), then the texture pointer at +0xc0.
struct ParallaxMaterialTextures : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_LoadBaseTextures(MaterialTextureTarget* a_target);
	void BSLightingShaderMaterialGlowmap_OnLoadTextureSet(MaterialTextureTarget* a_target);
};

// Hands the material's textures to the target: the base part's first, then the texture at +0xc0 as slot 2.
void ParallaxMaterialTextures::BSLightingShaderMaterialGlowmap_OnLoadTextureSet(MaterialTextureTarget* a_target)
{
	BSLightingShaderMaterialBase_LoadBaseTextures(a_target);
	a_target->Unk2B(2, &m_objectC0, 0);
}
}   // namespace f4m_1428284f0

// @f4 0x142828520
// BSLightingShaderMaterialGlowmap::OnLoadTextureSet   bslightingshadermaterial.cpp:1746
namespace f4m_142828530 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The object the material's textures are handed to (its type is not known): only the virtuals at slots 0x2a and
// 0x2b (0x150, 0x158) are used by the material classes.
class MaterialTextureTarget
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A(void* a_name, int a_slot, NiPointer<NiRefObject>* a_texture, bool a_flag);
	virtual void Unk2B(int a_slot, NiPointer<NiRefObject>* a_texture, int a_flag);
};

// The texture names the material's textures are loaded from (one entry a slot; the type of an entry is not known).
struct MaterialTextureNames
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	void* m_unk10;  // 10
	void* m_unk18;  // 18
	void* m_unk20;  // 20
};

// A BSLightingShaderMaterialParallax as this method sees it: the base material part (its own method
// BSLightingShaderMaterialBase_LoadBaseTextures_2 loads the base textures), then the texture pointer at +0xc0.
struct ParallaxMaterialLoad : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_LoadBaseTextures_2(MaterialTextureTarget* a_target, MaterialTextureNames* a_names);
	void BSLightingShaderMaterialGlowmap_OnLoadTextureSet_2(MaterialTextureTarget* a_target, MaterialTextureNames* a_names);
};

// Loads the material's textures through the target: the base part's first, then the texture at +0xc0 from the
// name of slot 2.
void ParallaxMaterialLoad::BSLightingShaderMaterialGlowmap_OnLoadTextureSet_2(MaterialTextureTarget* a_target, MaterialTextureNames* a_names)
{
	BSLightingShaderMaterialBase_LoadBaseTextures_2(a_target, a_names);
	a_target->Unk2A(&a_names->m_unk10, 2, &m_objectC0, false);
}
}   // namespace f4m_142828530

// @f4 0x142828580
// BSLightingShaderMaterialParallax::BSLightingShaderMaterialParallax   bslightingshadermaterial.cpp:1860
namespace f4m_142828590 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// src: RTTI (??_7BSLightingShaderMaterialParallax@@6B@ at DAT_143096048, the vtable this constructor installs).
extern void* DAT_143096048;

// The default texture (a counted object held in a global).
extern NiRefObject* DAT_146541fc0;

// A BSLightingShaderMaterialParallax: the base material part (built by BSLightingShaderMaterialBase_ctor), then one counted
// texture pointer at +0xc0.
struct ParallaxMaterialCtor : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_ctor();
	ParallaxMaterialCtor* BSLightingShaderMaterialParallax_ctor();
};

// The constructor written out: builds the base part, installs the class's vtable, then points the texture at +0xc0
// at the default texture, raising its count.
ParallaxMaterialCtor* ParallaxMaterialCtor::BSLightingShaderMaterialParallax_ctor()
{
	BSLightingShaderMaterialBase_ctor();
	m_unk00 = &DAT_143096048;
	m_objectC0.m_object = DAT_146541fc0;
	NiRefObject* object = DAT_146541fc0;
	if (object) {
		_InterlockedIncrement(&object->m_refCount);
	}
	m_objectC0.m_object = object;
	return this;
}
}   // namespace f4m_142828590

// @f4 0x1428285d0
// BSLightingShaderMaterialParallax::~BSLightingShaderMaterialParallax   bslightingshadermaterial.cpp:1867
namespace f4m_1428285e0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// src: RTTI (??_7BSLightingShaderMaterialParallax@@6B@ at DAT_143096048, the vtable this teardown installs).
extern void* DAT_143096048;

// A BSLightingShaderMaterialParallax: the base material part (torn down by BSLightingShaderMaterialBase_dtor), then one counted texture
// pointer at +0xc0.
struct ParallaxMaterial : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0

	void* BSLightingShaderMaterialParallax_dtor();
	void* BSLightingShaderMaterialBase_dtor();
};

// The destructor written out: installs the class's vtable, sets the pointer at +0xc0 to null, runs its destructor,
// then the base part's teardown (its result returned).
void* ParallaxMaterial::BSLightingShaderMaterialParallax_dtor()
{
	m_unk00 = &DAT_143096048;
	NiRefObject* old = m_objectC0.m_object;
	if (old) {
		m_objectC0.m_object = 0;
		old->DecRefCount();
	}
	m_objectC0.Release();
	return BSLightingShaderMaterialBase_dtor();
}
}   // namespace f4m_1428285e0

// @f4 0x1428286d0
// BSLightingShaderMaterialParallax::CopyMembers   bslightingshadermaterial.cpp:1886
namespace f4m_1428286e0 {
// Copies a parallax material's members from another: its base material's members, then the height texture.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// Gamebryo's reference-counted base (after CommonLibF4 NiRefObject.h).
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    // src: CommonLibF4 NiRefObject.h
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t refCount;
};

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h).
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = _ptr;
        T* object = other._ptr;
        if (previous != object)
        {
            if (object)
                object->IncRefCount();
            _ptr = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* _ptr;
};

// src: RTTI (NiTexture)
class NiTexture : public NiRefObject
{
};

class BSShaderMaterial;

class BSLightingShaderMaterialBase
{
public:
    void BSLightingShaderMaterialBase_CopyMembers(BSShaderMaterial* source);   // BSLightingShaderMaterialBase::CopyMembers

    unsigned char unknown000[0xC0];
};

// src: RTTI (BSLightingShaderMaterialParallax); spHeightTexture after F4SE NiMaterials.h.
class BSLightingShaderMaterialParallax : public BSLightingShaderMaterialBase
{
public:
    void BSLightingShaderMaterialParallax_CopyMembers(BSShaderMaterial* source);

    NiPointer<NiTexture> spHeightTexture;
};

void BSLightingShaderMaterialParallax::BSLightingShaderMaterialParallax_CopyMembers(BSShaderMaterial* source)
{
    BSLightingShaderMaterialBase::BSLightingShaderMaterialBase_CopyMembers(source);
    spHeightTexture = reinterpret_cast<BSLightingShaderMaterialParallax*>(source)->spHeightTexture;
}
}   // namespace f4m_1428286e0

// @f4 0x142828730
// BSLightingShaderMaterialParallax::ComputeCRC32   bslightingshadermaterial.cpp:1922
namespace f4m_142828740 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The texture set a material holds at +0x78 (a counted object): the virtual at slot 0x29 (+0x148) returns the name
// of a texture slot. The other virtuals are declared by placeholder names.
class MaterialTextureSet : public NiRefObject
{
public:
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual const char* Unk29(int a_slot);
};

// Folds a string into a running hash value.
void BSCRC32_GenerateCRC(unsigned int* a_hash, const char* a_string, int a_mode, unsigned int a_seed);

// A BSLightingShaderMaterialParallax as this method sees it: the base material part (its own hash
// BSLightingShaderMaterialBase_ComputeCRC32), the texture set at +0x78 in it.
struct ParallaxMaterialHash : CountedCopyBase
{
	unsigned int BSLightingShaderMaterialBase_ComputeCRC32();
	unsigned int BSLightingShaderMaterialParallax_ComputeCRC32();
};

// The material's hash: the base part's, then folded with the name of the texture set's slot 3 when there is a
// texture set.
unsigned int ParallaxMaterialHash::BSLightingShaderMaterialParallax_ComputeCRC32()
{
	unsigned int hash = BSLightingShaderMaterialBase_ComputeCRC32();
	if (m_object78.m_object) {
		BSCRC32_GenerateCRC(&hash, static_cast<MaterialTextureSet*>(m_object78.m_object)->Unk29(3), 2, hash);
	}
	return hash;
}
}   // namespace f4m_142828740

// @f4 0x142828790
// BSLightingShaderMaterialParallax::ClearTextures   bslightingshadermaterial.cpp:1963
namespace f4m_1428287a0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// A derived part with one counted pointer at +0xc0; BSLightingShaderMaterialBase_ClearTextures resets the base part.
struct CountedResetC0C : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_ClearTextures();
	void BSLightingShaderMaterialParallax_ClearTextures();
};

// Resets the base part through BSLightingShaderMaterialBase_ClearTextures, then sets the counted pointer at +0xc0 to null, releasing what it
// held (store before release; the count's decrement and the deletion at zero written out).
void CountedResetC0C::BSLightingShaderMaterialParallax_ClearTextures()
{
	BSLightingShaderMaterialBase_ClearTextures();
	NiRefObject* old = m_objectC0.m_object;
	if (old) {
		m_objectC0.m_object = 0;
		if (_InterlockedDecrement(&old->m_refCount) == 0) {
			old->DeleteThis();
		}
	}
}
}   // namespace f4m_1428287a0

// @f4 0x1428287e0
// BSLightingShaderMaterialParallax::GetTextures   bslightingshadermaterial.cpp:1976
namespace f4m_1428287f0 {
class NiSourceTexture;

// src: RTTI (.?AVBSLightingShaderMaterialBase@@); texture fields from GetTextures, names from the modding community
class BSLightingShaderMaterialBase {
public:
    virtual ~BSLightingShaderMaterialBase();

    uint32_t GetTextures(NiSourceTexture** textures)
    {
        uint32_t count = 0;
        if (diffuseTexture) {
            textures[count++] = diffuseTexture;
        }
        if (normalTexture) {
            textures[count++] = normalTexture;
        }
        if (rimSoftLightingTexture) {
            textures[count++] = rimSoftLightingTexture;
        }
        if (smoothnessSpecMaskTexture) {
            textures[count++] = smoothnessSpecMaskTexture;
        }
        return count;
    }

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiSourceTexture* diffuseTexture;             // 48
    NiSourceTexture* normalTexture;              // 50
    NiSourceTexture* rimSoftLightingTexture;     // 58
    NiSourceTexture* smoothnessSpecMaskTexture;  // 60
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
};

// src: RTTI (.?AVBSLightingShaderMaterialParallax@@)
class BSLightingShaderMaterialParallax : public BSLightingShaderMaterialBase {
public:
    NiSourceTexture* heightTexture;  // C0
};

// src: modding community (BSShaderMaterial::GetTextures, vtable slot 11) and RTTI. The base material's textures,
// then the height map, each only when it is set; returns how many it wrote.
uint32_t GetTextures(BSLightingShaderMaterialParallax* material, NiSourceTexture** textures)
{
    uint32_t count = material->BSLightingShaderMaterialBase::GetTextures(textures);
    if (material->heightTexture) {
        textures[count++] = material->heightTexture;
    }
    return count;
}
}   // namespace f4m_1428287f0

// @f4 0x142828850
// BSLightingShaderMaterialParallax::GetFeature   bslightingshadermaterial.cpp:2010
namespace f4m_142828860 {
int BSLightingShaderMaterialParallax_GetFeature(void* self) { return 3; }
}   // namespace f4m_142828860

// @f4 0x142828860
// BSLightingShaderMaterialParallax::OnPrefetchTextures   bslightingshadermaterial.cpp:1932
namespace f4m_142828870 {
// Two constant tables of texture slots (read-only data): five entries shared by the material classes, then this
// class's own one.
extern const int DAT_1430967d8[];
extern const int ctextures_3[];

// Registers a table of slots of the material with the given object.
void BSTextureSet_AttemptPrefetch(void* a_target, void* a_source, const int* a_slots, int a_count, int a_flags);

// A BSLightingShaderMaterialParallaxOcc as this method sees it: nothing of its own is read.
struct ParallaxOccMaterialSlots
{
	void BSLightingShaderMaterialParallax_OnPrefetchTextures(void* a_source, void* a_target);
};

// Registers the material's texture slots: the five shared ones, then the class's own one.
void ParallaxOccMaterialSlots::BSLightingShaderMaterialParallax_OnPrefetchTextures(void* a_source, void* a_target)
{
	BSTextureSet_AttemptPrefetch(a_target, a_source, DAT_1430967d8, 5, 0);
	BSTextureSet_AttemptPrefetch(a_target, a_source, ctextures_3, 1, 0);
}
}   // namespace f4m_142828870

// @f4 0x1428288c0
// BSLightingShaderMaterialParallax::OnLoadTextureSet   bslightingshadermaterial.cpp:1944
namespace f4m_1428288d0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The object the material's textures are handed to (its type is not known): only the virtuals at slots 0x2a and
// 0x2b (0x150, 0x158) are used by the material classes.
class MaterialTextureTarget
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A(void* a_name, int a_slot, NiPointer<NiRefObject>* a_texture, bool a_flag);
	virtual void Unk2B(int a_slot, NiPointer<NiRefObject>* a_texture, int a_flag);
};

// A BSLightingShaderMaterialParallaxOcc as this method sees it: the base material part (its own method
// BSLightingShaderMaterialBase_LoadBaseTextures does the base textures), then the texture pointer at +0xc0.
struct ParallaxOccMaterialTextures : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_LoadBaseTextures(MaterialTextureTarget* a_target);
	void BSLightingShaderMaterialParallax_OnLoadTextureSet(MaterialTextureTarget* a_target);
};

// Hands the material's textures to the target: the base part's first, then the texture at +0xc0 as slot 3.
void ParallaxOccMaterialTextures::BSLightingShaderMaterialParallax_OnLoadTextureSet(MaterialTextureTarget* a_target)
{
	BSLightingShaderMaterialBase_LoadBaseTextures(a_target);
	a_target->Unk2B(3, &m_objectC0, 0);
}
}   // namespace f4m_1428288d0

// @f4 0x142828900
// BSLightingShaderMaterialParallax::OnLoadTextureSet   bslightingshadermaterial.cpp:1953
namespace f4m_142828910 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The object the material's textures are handed to (its type is not known): only the virtuals at slots 0x2a and
// 0x2b (0x150, 0x158) are used by the material classes.
class MaterialTextureTarget
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A(void* a_name, int a_slot, NiPointer<NiRefObject>* a_texture, bool a_flag);
	virtual void Unk2B(int a_slot, NiPointer<NiRefObject>* a_texture, int a_flag);
};

// The texture names the material's textures are loaded from (one entry a slot; the type of an entry is not known).
struct MaterialTextureNames
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	void* m_unk10;  // 10
	void* m_unk18;  // 18
	void* m_unk20;  // 20
};

// A BSLightingShaderMaterialParallaxOcc as this method sees it: the base material part (its own method
// BSLightingShaderMaterialBase_LoadBaseTextures_2 loads the base textures), then the texture pointer at +0xc0.
struct ParallaxOccMaterialLoad : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_LoadBaseTextures_2(MaterialTextureTarget* a_target, MaterialTextureNames* a_names);
	void BSLightingShaderMaterialParallax_OnLoadTextureSet_2(MaterialTextureTarget* a_target, MaterialTextureNames* a_names);
};

// Loads the material's textures through the target: the base part's first, then the texture at +0xc0 from the
// name of slot 3.
void ParallaxOccMaterialLoad::BSLightingShaderMaterialParallax_OnLoadTextureSet_2(MaterialTextureTarget* a_target, MaterialTextureNames* a_names)
{
	BSLightingShaderMaterialBase_LoadBaseTextures_2(a_target, a_names);
	a_target->Unk2A(&a_names->m_unk18, 3, &m_objectC0, false);
}
}   // namespace f4m_142828910

// @f4 0x142828960
// BSLightingShaderMaterialParallaxOcc::BSLightingShaderMaterialParallaxOcc   bslightingshadermaterial.cpp:2089
namespace f4m_142828970 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// src: RTTI (??_7BSLightingShaderMaterialParallaxOcc@@6B@ at DAT_1430960e8, the vtable this constructor installs).
extern void* DAT_1430960e8;

// The default texture (a counted object held in a global).
extern NiRefObject* DAT_146541fc0;

// A BSLightingShaderMaterialParallaxOcc: the base material part (built by BSLightingShaderMaterialBase_ctor), then one counted
// texture pointer at +0xc0 and two floats at +0xc8 and +0xcc.
struct ParallaxOccMaterialCtor : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0
	float m_unkC8;  // c8
	float m_unkCC;  // cc

	void BSLightingShaderMaterialBase_ctor();
	ParallaxOccMaterialCtor* BSLightingShaderMaterialParallaxOcc_ctor();
};

// The constructor written out: builds the base part, installs the class's vtable, then points the texture at +0xc0
// at the default texture, raising its count, and zeroes the two floats.
ParallaxOccMaterialCtor* ParallaxOccMaterialCtor::BSLightingShaderMaterialParallaxOcc_ctor()
{
	BSLightingShaderMaterialBase_ctor();
	m_unk00 = &DAT_1430960e8;
	m_objectC0.m_object = DAT_146541fc0;
	NiRefObject* object = DAT_146541fc0;
	if (object) {
		_InterlockedIncrement(&object->m_refCount);
	}
	m_objectC0.m_object = object;
	m_unkC8 = 0.0f;
	m_unkCC = 0.0f;
	return this;
}
}   // namespace f4m_142828970

// @f4 0x1428289c0
// BSLightingShaderMaterialParallaxOcc::~BSLightingShaderMaterialParallaxOcc   bslightingshadermaterial.cpp:2096
namespace f4m_1428289d0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// src: RTTI (??_7BSLightingShaderMaterialParallaxOcc@@6B@ at DAT_1430960e8, the vtable this teardown installs).
extern void* DAT_1430960e8;

// A BSLightingShaderMaterialParallaxOcc: the base material part (torn down by BSLightingShaderMaterialBase_dtor), then one counted texture
// pointer at +0xc0.
struct ParallaxOccMaterial : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0

	void* BSLightingShaderMaterialParallaxOcc_dtor();
	void* BSLightingShaderMaterialBase_dtor();
};

// The destructor written out: installs the class's vtable, sets the pointer at +0xc0 to null, runs its destructor,
// then the base part's teardown (its result returned).
void* ParallaxOccMaterial::BSLightingShaderMaterialParallaxOcc_dtor()
{
	m_unk00 = &DAT_1430960e8;
	NiRefObject* old = m_objectC0.m_object;
	if (old) {
		m_objectC0.m_object = 0;
		old->DecRefCount();
	}
	m_objectC0.Release();
	return BSLightingShaderMaterialBase_dtor();
}
}   // namespace f4m_1428289d0

// @f4 0x142828a30
// BSLightingShaderMaterialParallaxOcc::Create   bslightingshadermaterial.cpp:2105
namespace f4m_142828a40 {
extern uint8_t DAT_1430960e8[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern uint64_t DAT_146541fc0;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void BSLightingShaderMaterialBase_ctor(uint64_t);

uint64_t * BSLightingShaderMaterialParallaxOcc_Create(void)

{
  int64_t value1;
  uint64_t *destination2;
  
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  destination2 = (uint64_t *)MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(0xd0),(uint64_t)(0),(uint64_t)(0));
  if (destination2 != (uint64_t *)0x0) {
    BSLightingShaderMaterialBase_ctor((uint64_t)(destination2));
    *destination2 = (uint64_t)DAT_1430960e8;
    destination2[0x18] = DAT_146541fc0;
    value1 = DAT_146541fc0;
    if (DAT_146541fc0 != 0) {
            _InterlockedIncrement((long *)((int *)(DAT_146541fc0 + 8)));
    }
    destination2[0x18] = value1;
    destination2[0x19] = 0;
    return destination2;
  }
  return (uint64_t *)0x0;
}
}   // namespace f4m_142828a40

// @f4 0x142828ad0
// BSLightingShaderMaterialParallaxOcc::CopyMembers   bslightingshadermaterial.cpp:2115
namespace f4m_142828ae0 {
// Copies the members of another parallax occlusion lighting material: the base material's, then its height texture,
// maximum pass count and scale.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// Gamebryo's reference-counted base (after CommonLibF4 NiRefObject.h).
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    // src: CommonLibF4 NiRefObject.h
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t refCount;
};

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h).
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = _ptr;
        T* object = other._ptr;
        if (previous != object)
        {
            if (object)
                object->IncRefCount();
            _ptr = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* _ptr;
};

// src: RTTI (NiTexture)
class NiTexture : public NiRefObject
{
};

class BSShaderMaterial;

class BSLightingShaderMaterialBase
{
public:
    void BSLightingShaderMaterialBase_CopyMembers(BSShaderMaterial* source);   // BSLightingShaderMaterialBase::CopyMembers

    unsigned char unknown000[0xC0];
};

// src: RTTI (BSLightingShaderMaterialParallaxOcc); fields after F4SE NiMaterials.h.
class BSLightingShaderMaterialParallaxOcc : public BSLightingShaderMaterialBase
{
public:
    void BSLightingShaderMaterialParallaxOcc_CopyMembers(BSShaderMaterial* source);

    NiPointer<NiTexture> spHeightTexture;
    float fParallaxOccMaxPasses;
    float fParallaxOccScale;
};

void BSLightingShaderMaterialParallaxOcc::BSLightingShaderMaterialParallaxOcc_CopyMembers(BSShaderMaterial* source)
{
    BSLightingShaderMaterialBase::BSLightingShaderMaterialBase_CopyMembers(source);
    BSLightingShaderMaterialParallaxOcc* other = reinterpret_cast<BSLightingShaderMaterialParallaxOcc*>(source);
    spHeightTexture = other->spHeightTexture;
    fParallaxOccMaxPasses = other->fParallaxOccMaxPasses;
    fParallaxOccScale = other->fParallaxOccScale;
}
}   // namespace f4m_142828ae0

// @f4 0x142828b50
// BSLightingShaderMaterialParallaxOcc::ComputeCRC32   bslightingshadermaterial.cpp:2157
namespace f4m_142828b60 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The texture set a material holds at +0x78 (a counted object): the virtual at slot 0x29 (+0x148) returns the name
// of a texture slot. The other virtuals are declared by placeholder names.
class MaterialTextureSet : public NiRefObject
{
public:
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual const char* Unk29(int a_slot);
};

// Folds a string into a running hash value.
void BSCRC32_GenerateCRC(unsigned int* a_hash, const char* a_string, int a_mode, unsigned int a_seed);

// Two floats handed to the hash by value.
struct MaterialFloatPair
{
	float m_first;   // 00
	float m_second;  // 04

	MaterialFloatPair(float a_first, float a_second) : m_first(a_first), m_second(a_second) {}
};

// Folds a pair of floats into a hash value, writing the result.
void BSCRC32_GenerateCRC_4(unsigned int* a_result, MaterialFloatPair a_pair, unsigned int a_seed);

inline unsigned int CombinePairHash(MaterialFloatPair a_pair, unsigned int a_seed)
{
	unsigned int result;
	BSCRC32_GenerateCRC_4(&result, a_pair, a_seed);
	return result;
}

// A BSLightingShaderMaterialParallaxOcc as this method sees it: the base material part (its own hash
// BSLightingShaderMaterialBase_ComputeCRC32), the texture set at +0x78 in it, then the two parallax floats at +0xc8 and +0xcc.
struct ParallaxOccMaterialHash : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0
	float m_unkC8;  // c8
	float m_unkCC;  // cc

	unsigned int BSLightingShaderMaterialBase_ComputeCRC32();
	unsigned int BSLightingShaderMaterialParallaxOcc_ComputeCRC32(void* a_unused1, void* a_unused2);
};

// The material's hash: the base part's, folded with the name of the texture set's slot 3 when there is a texture
// set, then with the two floats.
unsigned int ParallaxOccMaterialHash::BSLightingShaderMaterialParallaxOcc_ComputeCRC32(void* a_unused1, void* a_unused2)
{
	unsigned int hash = BSLightingShaderMaterialBase_ComputeCRC32();
	if (m_object78.m_object) {
		BSCRC32_GenerateCRC(&hash, static_cast<MaterialTextureSet*>(m_object78.m_object)->Unk29(3), 2, hash);
	}
	return CombinePairHash(MaterialFloatPair(m_unkC8, m_unkCC), hash);
}
}   // namespace f4m_142828b60

// @f4 0x142828be0
// BSLightingShaderMaterialParallaxOcc::ClearTextures   bslightingshadermaterial.cpp:2209
namespace f4m_142828bf0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// A derived part with one counted pointer at +0xc0; BSLightingShaderMaterialBase_ClearTextures resets the base part.
struct CountedResetC0D : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_ClearTextures();
	void BSLightingShaderMaterialParallaxOcc_ClearTextures();
};

// Resets the base part through BSLightingShaderMaterialBase_ClearTextures, then sets the counted pointer at +0xc0 to null, releasing what it
// held (store before release; the count's decrement and the deletion at zero written out).
void CountedResetC0D::BSLightingShaderMaterialParallaxOcc_ClearTextures()
{
	BSLightingShaderMaterialBase_ClearTextures();
	NiRefObject* old = m_objectC0.m_object;
	if (old) {
		m_objectC0.m_object = 0;
		if (_InterlockedDecrement(&old->m_refCount) == 0) {
			old->DeleteThis();
		}
	}
}
}   // namespace f4m_142828bf0

// @f4 0x142828c30
// BSLightingShaderMaterialParallaxOcc::GetTextures   bslightingshadermaterial.cpp:1994
namespace f4m_142828c40 {
class NiSourceTexture;

// src: RTTI (.?AVBSLightingShaderMaterialBase@@); texture fields from GetTextures, names from the modding community
class BSLightingShaderMaterialBase {
public:
    virtual ~BSLightingShaderMaterialBase();

    uint32_t GetTextures(NiSourceTexture** textures)
    {
        uint32_t count = 0;
        if (diffuseTexture) {
            textures[count++] = diffuseTexture;
        }
        if (normalTexture) {
            textures[count++] = normalTexture;
        }
        if (rimSoftLightingTexture) {
            textures[count++] = rimSoftLightingTexture;
        }
        if (smoothnessSpecMaskTexture) {
            textures[count++] = smoothnessSpecMaskTexture;
        }
        return count;
    }

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiSourceTexture* diffuseTexture;             // 48
    NiSourceTexture* normalTexture;              // 50
    NiSourceTexture* rimSoftLightingTexture;     // 58
    NiSourceTexture* smoothnessSpecMaskTexture;  // 60
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
};

// src: RTTI (.?AVBSLightingShaderMaterialParallaxOcc@@)
class BSLightingShaderMaterialParallaxOcc : public BSLightingShaderMaterialBase {
public:
    NiSourceTexture* heightTexture;  // C0
};

// src: modding community (BSShaderMaterial::GetTextures, vtable slot 11) and RTTI. The base material's textures,
// then the parallax-occlusion height map, each only when it is set; returns how many it wrote.
uint32_t GetTextures(BSLightingShaderMaterialParallaxOcc* material, NiSourceTexture** textures)
{
    uint32_t count = material->BSLightingShaderMaterialBase::GetTextures(textures);
    if (material->heightTexture) {
        textures[count++] = material->heightTexture;
    }
    return count;
}
}   // namespace f4m_142828c40

// @f4 0x142828ca0
// BSLightingShaderMaterialParallaxOcc::GetFeature   bslightingshadermaterial.cpp:2220
namespace f4m_142828cb0 {
int BSLightingShaderMaterialParallaxOcc_GetFeature(void* self) { return 7; }
}   // namespace f4m_142828cb0

// @f4 0x142828cb0
// BSLightingShaderMaterialParallaxOcc::SaveBinary   bslightingshadermaterial.cpp:2230
namespace f4m_142828cc0 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSLightingShaderMaterialParallaxOcc@@); the fields this function streams
struct BSLightingShaderMaterialParallaxOccStreamView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    uint32_t valueC8;  // C8
    uint32_t valueCC;  // CC
};

void BSLightingShaderMaterialBase_SaveBinary(BSLightingShaderMaterialParallaxOccStreamView* object, PairStream& stream);  // the base material's SaveBinary

// src: modding community (BSShaderMaterial::SaveBinary, slot 12, overridden by BSLightingShaderMaterialParallaxOcc) and RTTI. Streams the base part, then
// 2 fields in the order the format keeps them.
void SaveBinary(BSLightingShaderMaterialParallaxOccStreamView* object, PairStream& stream)
{
    BSLightingShaderMaterialBase_SaveBinary(object, stream);
    PairSaveBinary(stream, object->valueC8);
    PairSaveBinary(stream, object->valueCC);
}
}   // namespace f4m_142828cc0

// @f4 0x142828d30
// BSLightingShaderMaterialParallaxOcc::LoadBinary   bslightingshadermaterial.cpp:2242
namespace f4m_142828d40 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSLightingShaderMaterialParallaxOcc@@); the fields this function streams
struct BSLightingShaderMaterialParallaxOccStreamView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    uint32_t valueC8;  // C8
    uint32_t valueCC;  // CC
};

void BSLightingShaderMaterialBase_LoadBinary(BSLightingShaderMaterialParallaxOccStreamView* object, PairStream& stream);  // the base material's LoadBinary

// src: modding community (BSShaderMaterial::LoadBinary, slot 13, overridden by BSLightingShaderMaterialParallaxOcc) and RTTI. Streams the base part, then
// 2 fields in the order the format keeps them.
void LoadBinary(BSLightingShaderMaterialParallaxOccStreamView* object, PairStream& stream)
{
    BSLightingShaderMaterialBase_LoadBinary(object, stream);
    PairLoadBinary(stream, object->valueC8);
    PairLoadBinary(stream, object->valueCC);
}
}   // namespace f4m_142828d40

// @f4 0x142828db0
// BSLightingShaderMaterialParallaxOcc::OnPrefetchTextures   bslightingshadermaterial.cpp:2178
namespace f4m_142828dc0 {
// Two constant tables of texture slots (read-only data): five entries shared by the material classes, then this
// class's own one.
extern const int DAT_1430967d8[];
extern const int ctextures_4[];

// Registers a table of slots of the material with the given object.
void BSTextureSet_AttemptPrefetch(void* a_target, void* a_source, const int* a_slots, int a_count, int a_flags);

// A BSLightingShaderMaterialDismemberment as this method sees it: nothing of its own is read.
struct DismembermentMaterialSlots
{
	void BSLightingShaderMaterialParallaxOcc_OnPrefetchTextures(void* a_source, void* a_target);
};

// Registers the material's texture slots: the five shared ones, then the class's own one.
void DismembermentMaterialSlots::BSLightingShaderMaterialParallaxOcc_OnPrefetchTextures(void* a_source, void* a_target)
{
	BSTextureSet_AttemptPrefetch(a_target, a_source, DAT_1430967d8, 5, 0);
	BSTextureSet_AttemptPrefetch(a_target, a_source, ctextures_4, 1, 0);
}
}   // namespace f4m_142828dc0

// @f4 0x142828e10
// BSLightingShaderMaterialParallaxOcc::OnLoadTextureSet   bslightingshadermaterial.cpp:2190
namespace f4m_142828e20 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The object the material's textures are handed to (its type is not known): only the virtuals at slots 0x2a and
// 0x2b (0x150, 0x158) are used by the material classes.
class MaterialTextureTarget
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A(void* a_name, int a_slot, NiPointer<NiRefObject>* a_texture, bool a_flag);
	virtual void Unk2B(int a_slot, NiPointer<NiRefObject>* a_texture, int a_flag);
};

// A BSLightingShaderMaterialDismemberment as this method sees it: the base material part (its own method
// BSLightingShaderMaterialBase_LoadBaseTextures does the base textures), then the texture pointer at +0xc0.
struct DismembermentMaterialTextures : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_LoadBaseTextures(MaterialTextureTarget* a_target);
	void BSLightingShaderMaterialParallaxOcc_OnLoadTextureSet(MaterialTextureTarget* a_target);
};

// Hands the material's textures to the target: the base part's first, then the texture at +0xc0 as slot 3.
void DismembermentMaterialTextures::BSLightingShaderMaterialParallaxOcc_OnLoadTextureSet(MaterialTextureTarget* a_target)
{
	BSLightingShaderMaterialBase_LoadBaseTextures(a_target);
	a_target->Unk2B(3, &m_objectC0, 0);
}
}   // namespace f4m_142828e20

// @f4 0x142828e50
// BSLightingShaderMaterialParallaxOcc::OnLoadTextureSet   bslightingshadermaterial.cpp:2199
namespace f4m_142828e60 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The object the material's textures are handed to (its type is not known): only the virtuals at slots 0x2a and
// 0x2b (0x150, 0x158) are used by the material classes.
class MaterialTextureTarget
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A(void* a_name, int a_slot, NiPointer<NiRefObject>* a_texture, bool a_flag);
	virtual void Unk2B(int a_slot, NiPointer<NiRefObject>* a_texture, int a_flag);
};

// The texture names the material's textures are loaded from (one entry a slot; the type of an entry is not known).
struct MaterialTextureNames
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	void* m_unk10;  // 10
	void* m_unk18;  // 18
	void* m_unk20;  // 20
};

// A BSLightingShaderMaterialDismemberment as this method sees it: the base material part (its own method
// BSLightingShaderMaterialBase_LoadBaseTextures_2 loads the base textures), then the texture pointer at +0xc0.
struct DismembermentMaterialLoad : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_LoadBaseTextures_2(MaterialTextureTarget* a_target, MaterialTextureNames* a_names);
	void BSLightingShaderMaterialParallaxOcc_OnLoadTextureSet_2(MaterialTextureTarget* a_target, MaterialTextureNames* a_names);
};

// Loads the material's textures through the target: the base part's first, then the texture at +0xc0 from the
// name of slot 3.
void DismembermentMaterialLoad::BSLightingShaderMaterialParallaxOcc_OnLoadTextureSet_2(MaterialTextureTarget* a_target, MaterialTextureNames* a_names)
{
	BSLightingShaderMaterialBase_LoadBaseTextures_2(a_target, a_names);
	a_target->Unk2A(&a_names->m_unk18, 3, &m_objectC0, false);
}
}   // namespace f4m_142828e60

// @f4 0x142828eb0
// BSLightingShaderMaterialDismemberment::BSLightingShaderMaterialDismemberment   bslightingshadermaterial.cpp:2361
namespace f4m_142828ec0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// src: RTTI (??_7BSLightingShaderMaterialDismemberment@@6B@ at DAT_143096188, the vtable this constructor installs).
extern void* DAT_143096188;

// The default texture (a counted object held in a global).
extern NiRefObject* DAT_146541fc0;

// A BSLightingShaderMaterialDismemberment: the base material part (built by BSLightingShaderMaterialBase_ctor), then one counted
// texture pointer at +0xc0.
struct DismembermentMaterialCtor : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_ctor();
	DismembermentMaterialCtor* BSLightingShaderMaterialDismemberment_ctor();
};

// The constructor written out: builds the base part, installs the class's vtable, then points the texture at +0xc0
// at the default texture, raising its count.
DismembermentMaterialCtor* DismembermentMaterialCtor::BSLightingShaderMaterialDismemberment_ctor()
{
	BSLightingShaderMaterialBase_ctor();
	m_unk00 = &DAT_143096188;
	m_objectC0.m_object = DAT_146541fc0;
	NiRefObject* object = DAT_146541fc0;
	if (object) {
		_InterlockedIncrement(&object->m_refCount);
	}
	m_objectC0.m_object = object;
	return this;
}
}   // namespace f4m_142828ec0

// @f4 0x142828f00
// BSLightingShaderMaterialDismemberment::~BSLightingShaderMaterialDismemberment   bslightingshadermaterial.cpp:2368
namespace f4m_142828f10 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// src: RTTI (??_7BSLightingShaderMaterialDismemberment@@6B@ at DAT_143096188, the vtable this teardown installs).
extern void* DAT_143096188;

// A BSLightingShaderMaterialDismemberment: the base material part (torn down by BSLightingShaderMaterialBase_dtor), then one counted texture
// pointer at +0xc0.
struct DismembermentMaterial : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0

	void* BSLightingShaderMaterialDismemberment_dtor();
	void* BSLightingShaderMaterialBase_dtor();
};

// The destructor written out: installs the class's vtable, sets the pointer at +0xc0 to null, runs its destructor,
// then the base part's teardown (its result returned).
void* DismembermentMaterial::BSLightingShaderMaterialDismemberment_dtor()
{
	m_unk00 = &DAT_143096188;
	NiRefObject* old = m_objectC0.m_object;
	if (old) {
		m_objectC0.m_object = 0;
		old->DecRefCount();
	}
	m_objectC0.Release();
	return BSLightingShaderMaterialBase_dtor();
}
}   // namespace f4m_142828f10

// @f4 0x142829000
// BSLightingShaderMaterialDismemberment::CopyMembers   bslightingshadermaterial.cpp:2387
namespace f4m_142829010 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// The derived part adds one counted pointer at +0xc0.
struct CountedCopyC0 : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialDismemberment_CopyMembers(const CountedCopyC0& a_other);
};

// Copies the base part through BSLightingShaderMaterialBase_CopyMembers, then assigns the counted pointer at +0xc0 (skipped when equal; the new
// object's count is raised, it is stored, the old one released).
void CountedCopyC0::BSLightingShaderMaterialDismemberment_CopyMembers(const CountedCopyC0& a_other)
{
	BSLightingShaderMaterialBase_CopyMembers(a_other);
	NiRefObject* old = m_objectC0.m_object;
	NiRefObject* object = a_other.m_objectC0.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_objectC0.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace f4m_142829010

// @f4 0x142829060
// BSLightingShaderMaterialDismemberment::ComputeCRC32   bslightingshadermaterial.cpp:2424
namespace f4m_142829070 {
// BSLightingShaderMaterialDismemberment::ComputeCRC32  // src: PDB 1.10.155

// src: PDB 1.10.155
struct BSTextureSetVTable
{
    void* slots[42];
};

// src: PDB 1.10.155
struct BSTextureSet
{
    BSTextureSetVTable* vtable;
};

// src: PDB 1.10.155
struct BSLightingShaderMaterialDismemberment
{
    char pad[0x78];
    BSTextureSet* spTextureSet;  // 0x78
};

unsigned int BSLightingShaderMaterialBase_ComputeCRC32(BSLightingShaderMaterialDismemberment* self, unsigned int auiUnique, bool aCombining);
void BSCRC32_GenerateCRC(unsigned int* crc, const char* filename, int caseMode, unsigned int initial);

unsigned int BSLightingShaderMaterialDismemberment_ComputeCRC32(BSLightingShaderMaterialDismemberment* self, unsigned int auiUnique, bool aCombining)
{
    unsigned int result = BSLightingShaderMaterialBase_ComputeCRC32(self, auiUnique, aCombining);
    BSTextureSet* textureSet = self->spTextureSet;
    unsigned int crc = result;
    if (textureSet != nullptr)
    {
        typedef const char* (*GetTextureFilenameFn)(BSTextureSet*, int);
        const char* filename = ((GetTextureFilenameFn)textureSet->vtable->slots[41])(textureSet, 3);
        BSCRC32_GenerateCRC(&crc, filename, 2, crc);
        return crc;
    }
    return result;
}
}   // namespace f4m_142829070

// @f4 0x1428290c0
// BSLightingShaderMaterialDismemberment::ClearTextures   bslightingshadermaterial.cpp:2472
namespace f4m_1428290d0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// A derived part with one counted pointer at +0xc0; BSLightingShaderMaterialBase_ClearTextures resets the base part.
struct CountedResetC0 : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_ClearTextures();
	void BSLightingShaderMaterialDismemberment_ClearTextures();
};

// Resets the base part through BSLightingShaderMaterialBase_ClearTextures, then sets the counted pointer at +0xc0 to null, releasing what it
// held (store before release; the count's decrement and the deletion at zero written out).
void CountedResetC0::BSLightingShaderMaterialDismemberment_ClearTextures()
{
	BSLightingShaderMaterialBase_ClearTextures();
	NiRefObject* old = m_objectC0.m_object;
	if (old) {
		m_objectC0.m_object = 0;
		if (_InterlockedDecrement(&old->m_refCount) == 0) {
			old->DeleteThis();
		}
	}
}
}   // namespace f4m_1428290d0

// @f4 0x142829110
// BSLightingShaderMaterialDismemberment::GetTextures   bslightingshadermaterial.cpp:2345
namespace f4m_142829120 {
class NiSourceTexture;

// src: RTTI (.?AVBSLightingShaderMaterialBase@@); texture fields from GetTextures, names from the modding community
class BSLightingShaderMaterialBase {
public:
    virtual ~BSLightingShaderMaterialBase();

    uint32_t GetTextures(NiSourceTexture** textures)
    {
        uint32_t count = 0;
        if (diffuseTexture) {
            textures[count++] = diffuseTexture;
        }
        if (normalTexture) {
            textures[count++] = normalTexture;
        }
        if (rimSoftLightingTexture) {
            textures[count++] = rimSoftLightingTexture;
        }
        if (smoothnessSpecMaskTexture) {
            textures[count++] = smoothnessSpecMaskTexture;
        }
        return count;
    }

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiSourceTexture* diffuseTexture;             // 48
    NiSourceTexture* normalTexture;              // 50
    NiSourceTexture* rimSoftLightingTexture;     // 58
    NiSourceTexture* smoothnessSpecMaskTexture;  // 60
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
};

// src: RTTI (.?AVBSLightingShaderMaterialDismemberment@@)
class BSLightingShaderMaterialDismemberment : public BSLightingShaderMaterialBase {
public:
    NiSourceTexture* dismemberTexture;  // C0
};

// src: modding community (BSShaderMaterial::GetTextures, vtable slot 11) and RTTI. The base material's textures,
// then its extra texture (reasoned name), each only when it is set; returns how many it wrote.
uint32_t GetTextures(BSLightingShaderMaterialDismemberment* material, NiSourceTexture** textures)
{
    uint32_t count = material->BSLightingShaderMaterialBase::GetTextures(textures);
    if (material->dismemberTexture) {
        textures[count++] = material->dismemberTexture;
    }
    return count;
}
}   // namespace f4m_142829120

// @f4 0x142829180
// BSLightingShaderMaterialDismemberment::GetFeature   bslightingshadermaterial.cpp:2483
namespace f4m_142829190 {
int BSLightingShaderMaterialDismemberment_GetFeature(void* self) { return 20; }
}   // namespace f4m_142829190

// @f4 0x142829190
// BSLightingShaderMaterialDismemberment::SaveBinary   bslightingshadermaterial.cpp:2493
namespace f4m_1428291a0 {
void BSLightingShaderMaterialBase_SaveBinary();

void BSLightingShaderMaterialDismemberment_SaveBinary(void)
{
    BSLightingShaderMaterialBase_SaveBinary();
    return;
}
}   // namespace f4m_1428291a0

// @f4 0x1428291a0
// BSLightingShaderMaterialDismemberment::LoadBinary   bslightingshadermaterial.cpp:2503
namespace f4m_1428291b0 {
void BSLightingShaderMaterialBase_LoadBinary();

void BSLightingShaderMaterialDismemberment_LoadBinary(void)
{
    BSLightingShaderMaterialBase_LoadBinary();
    return;
}
}   // namespace f4m_1428291b0

// @f4 0x1428291b0
// BSLightingShaderMaterialDismemberment::OnPrefetchTextures   bslightingshadermaterial.cpp:2434
namespace f4m_1428291c0 {
// Two constant tables of texture slots (read-only data): five entries shared by the material classes, then this
// class's own one.
extern const int DAT_1430967d8[];
extern const int ctextures_5[];

// Registers a table of slots of the material with the given object.
void BSTextureSet_AttemptPrefetch(void* a_target, void* a_source, const int* a_slots, int a_count, int a_flags);

// A BSLightingShaderMaterialFace as this method sees it: nothing of its own is read.
struct FaceMaterialSlots
{
	void BSLightingShaderMaterialDismemberment_OnPrefetchTextures(void* a_source, void* a_target);
};

// Registers the material's texture slots: the five shared ones, then the class's own one.
void FaceMaterialSlots::BSLightingShaderMaterialDismemberment_OnPrefetchTextures(void* a_source, void* a_target)
{
	BSTextureSet_AttemptPrefetch(a_target, a_source, DAT_1430967d8, 5, 0);
	BSTextureSet_AttemptPrefetch(a_target, a_source, ctextures_5, 1, 0);
}
}   // namespace f4m_1428291c0

// @f4 0x142829210
// BSLightingShaderMaterialDismemberment::OnLoadTextureSet   bslightingshadermaterial.cpp:2446
namespace f4m_142829220 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The object the material's textures are handed to (its type is not known): only the virtuals at slots 0x2a and
// 0x2b (0x150, 0x158) are used by the material classes.
class MaterialTextureTarget
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A(void* a_name, int a_slot, NiPointer<NiRefObject>* a_texture, bool a_flag);
	virtual void Unk2B(int a_slot, NiPointer<NiRefObject>* a_texture, int a_flag);
};

// A texture as the material sees it: a counted object with a word of flags at +0x18.
class MaterialTexture : public NiRefObject
{
public:
	void* m_unk10;  // 10
	unsigned int m_flags18;  // 18
};

// A BSLightingShaderMaterialFace as this method sees it: the base material part (its own method
// BSLightingShaderMaterialBase_LoadBaseTextures does the base textures), then the texture pointer at +0xc0.
struct FaceMaterialTextures : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_LoadBaseTextures(MaterialTextureTarget* a_target);
	void BSLightingShaderMaterialDismemberment_OnLoadTextureSet(MaterialTextureTarget* a_target);
};

// Hands the material's textures to the target: the base part's first, then the texture at +0xc0 as slot 3; then flag 0x40 of that texture is cleared.
void FaceMaterialTextures::BSLightingShaderMaterialDismemberment_OnLoadTextureSet(MaterialTextureTarget* a_target)
{
	BSLightingShaderMaterialBase_LoadBaseTextures(a_target);
	a_target->Unk2B(3, &m_objectC0, 0);
	if (m_objectC0.m_object) {
		static_cast<MaterialTexture*>(m_objectC0.m_object)->m_flags18 &= ~0x40;
	}
}
}   // namespace f4m_142829220

// @f4 0x142829260
// BSLightingShaderMaterialDismemberment::OnLoadTextureSet   bslightingshadermaterial.cpp:2459
namespace f4m_142829270 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The object the material's textures are handed to (its type is not known): only the virtuals at slots 0x2a and
// 0x2b (0x150, 0x158) are used by the material classes.
class MaterialTextureTarget
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A(void* a_name, int a_slot, NiPointer<NiRefObject>* a_texture, bool a_flag);
	virtual void Unk2B(int a_slot, NiPointer<NiRefObject>* a_texture, int a_flag);
};

// A texture as the material sees it: a counted object with a word of flags at +0x18.
class MaterialTexture : public NiRefObject
{
public:
	void* m_unk10;  // 10
	unsigned int m_flags18;  // 18
};

// The texture names the material's textures are loaded from (one entry a slot; the type of an entry is not known).
struct MaterialTextureNames
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	void* m_unk10;  // 10
	void* m_unk18;  // 18
	void* m_unk20;  // 20
};

// A BSLightingShaderMaterialFace as this method sees it: the base material part (its own method
// BSLightingShaderMaterialBase_LoadBaseTextures_2 loads the base textures), then the texture pointer at +0xc0.
struct FaceMaterialLoad : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_LoadBaseTextures_2(MaterialTextureTarget* a_target, MaterialTextureNames* a_names);
	void BSLightingShaderMaterialDismemberment_OnLoadTextureSet_2(MaterialTextureTarget* a_target, MaterialTextureNames* a_names);
};

// Loads the material's textures through the target: the base part's first, then the texture at +0xc0 from the
// name of slot 3; then flag 0x40 of that texture is cleared.
void FaceMaterialLoad::BSLightingShaderMaterialDismemberment_OnLoadTextureSet_2(MaterialTextureTarget* a_target, MaterialTextureNames* a_names)
{
	BSLightingShaderMaterialBase_LoadBaseTextures_2(a_target, a_names);
	a_target->Unk2A(&a_names->m_unk18, 3, &m_objectC0, false);
	if (m_objectC0.m_object) {
		static_cast<MaterialTexture*>(m_objectC0.m_object)->m_flags18 &= ~0x40;
	}
}
}   // namespace f4m_142829270

// @f4 0x1428292d0
// BSLightingShaderMaterialFace::BSLightingShaderMaterialFace   bslightingshadermaterial.cpp:2584
namespace f4m_1428292e0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// src: RTTI (??_7BSLightingShaderMaterialFace@@6B@ at DAT_143096228, the vtable this constructor installs).
extern void* DAT_143096228;

// The default texture (a counted object held in a global).
extern NiRefObject* DAT_146541ff8;

// A BSLightingShaderMaterialFace: the base material part (built by BSLightingShaderMaterialBase_ctor), then one counted
// texture pointer at +0xc0.
struct FaceMaterialCtor : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_ctor();
	FaceMaterialCtor* BSLightingShaderMaterialFace_ctor();
};

// The constructor written out: builds the base part, installs the class's vtable, then points the texture at +0xc0
// at the default texture, raising its count.
FaceMaterialCtor* FaceMaterialCtor::BSLightingShaderMaterialFace_ctor()
{
	BSLightingShaderMaterialBase_ctor();
	m_unk00 = &DAT_143096228;
	m_objectC0.m_object = DAT_146541ff8;
	NiRefObject* object = DAT_146541ff8;
	if (object) {
		_InterlockedIncrement(&object->m_refCount);
	}
	m_objectC0.m_object = object;
	return this;
}
}   // namespace f4m_1428292e0

// @f4 0x142829320
// BSLightingShaderMaterialFace::~BSLightingShaderMaterialFace   bslightingshadermaterial.cpp:2591
namespace f4m_142829330 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// src: RTTI (??_7BSLightingShaderMaterialFace@@6B@ at DAT_143096228, the vtable this teardown installs).
extern void* DAT_143096228;

// A BSLightingShaderMaterialFace: the base material part (torn down by BSLightingShaderMaterialBase_dtor), then one counted texture
// pointer at +0xc0.
struct FaceMaterial : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0

	void* BSLightingShaderMaterialFace_dtor();
	void* BSLightingShaderMaterialBase_dtor();
};

// The destructor written out: installs the class's vtable, sets the pointer at +0xc0 to null, runs its destructor,
// then the base part's teardown (its result returned).
void* FaceMaterial::BSLightingShaderMaterialFace_dtor()
{
	m_unk00 = &DAT_143096228;
	NiRefObject* old = m_objectC0.m_object;
	if (old) {
		m_objectC0.m_object = 0;
		old->DecRefCount();
	}
	m_objectC0.Release();
	return BSLightingShaderMaterialBase_dtor();
}
}   // namespace f4m_142829330

// @f4 0x142829420
// BSLightingShaderMaterialFace::CopyMembers   bslightingshadermaterial.cpp:2610
namespace f4m_142829430 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// The derived part adds one counted pointer at +0xc0.
struct CountedCopyC0B : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialFace_CopyMembers(const CountedCopyC0B& a_other);
};

// Copies the base part through BSLightingShaderMaterialBase_CopyMembers, then assigns the counted pointer at +0xc0 (skipped when equal; the new
// object's count is raised, it is stored, the old one released).
void CountedCopyC0B::BSLightingShaderMaterialFace_CopyMembers(const CountedCopyC0B& a_other)
{
	BSLightingShaderMaterialBase_CopyMembers(a_other);
	NiRefObject* old = m_objectC0.m_object;
	NiRefObject* object = a_other.m_objectC0.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_objectC0.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace f4m_142829430

// @f4 0x142829480
// BSLightingShaderMaterialFace::ComputeCRC32   bslightingshadermaterial.cpp:2636
namespace f4m_142829490 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// The texture set a material holds at +0x78 (a counted object): the virtual at slot 0x29 (+0x148) returns the name
// of a texture slot. The other virtuals are declared by placeholder names.
class MaterialTextureSet : public NiRefObject
{
public:
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual const char* Unk29(int a_slot);
};

// Folds a string into a running hash value.
void BSCRC32_GenerateCRC(unsigned int* a_hash, const char* a_string, int a_mode, unsigned int a_seed);

// A BSLightingShaderMaterialFace as this method sees it: the base material part (its own hash
// BSLightingShaderMaterialBase_ComputeCRC32), the texture set at +0x78 in it.
struct FaceMaterialHash : CountedCopyBase
{
	unsigned int BSLightingShaderMaterialBase_ComputeCRC32();
	unsigned int BSLightingShaderMaterialFace_ComputeCRC32();
};

// The material's hash: the base part's, then folded with the name of the texture set's slot 5 when there is a
// texture set.
unsigned int FaceMaterialHash::BSLightingShaderMaterialFace_ComputeCRC32()
{
	unsigned int hash = BSLightingShaderMaterialBase_ComputeCRC32();
	if (m_object78.m_object) {
		BSCRC32_GenerateCRC(&hash, static_cast<MaterialTextureSet*>(m_object78.m_object)->Unk29(5), 2, hash);
	}
	return hash;
}
}   // namespace f4m_142829490

// @f4 0x1428294e0
// BSLightingShaderMaterialFace::ClearTextures   bslightingshadermaterial.cpp:2717
namespace f4m_1428294f0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};


// A derived part with one counted pointer at +0xc0; BSLightingShaderMaterialBase_ClearTextures resets the base part.
struct CountedResetC0E : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_ClearTextures();
	void BSLightingShaderMaterialFace_ClearTextures();
};

// Resets the base part through BSLightingShaderMaterialBase_ClearTextures, then sets the counted pointer at +0xc0 to null, releasing what it
// held (store before release; the count's decrement and the deletion at zero written out).
void CountedResetC0E::BSLightingShaderMaterialFace_ClearTextures()
{
	BSLightingShaderMaterialBase_ClearTextures();
	NiRefObject* old = m_objectC0.m_object;
	if (old) {
		m_objectC0.m_object = 0;
		if (_InterlockedDecrement(&old->m_refCount) == 0) {
			old->DeleteThis();
		}
	}
}
}   // namespace f4m_1428294f0

// @f4 0x142829530
// BSLightingShaderMaterialFace::GetTextures   bslightingshadermaterial.cpp:2730
namespace f4m_142829540 {
class NiSourceTexture;

// src: RTTI (.?AVBSLightingShaderMaterialBase@@); texture fields from GetTextures, names from the modding community
class BSLightingShaderMaterialBase {
public:
    virtual ~BSLightingShaderMaterialBase();

    uint32_t GetTextures(NiSourceTexture** textures)
    {
        uint32_t count = 0;
        if (diffuseTexture) {
            textures[count++] = diffuseTexture;
        }
        if (normalTexture) {
            textures[count++] = normalTexture;
        }
        if (rimSoftLightingTexture) {
            textures[count++] = rimSoftLightingTexture;
        }
        if (smoothnessSpecMaskTexture) {
            textures[count++] = smoothnessSpecMaskTexture;
        }
        return count;
    }

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiSourceTexture* diffuseTexture;             // 48
    NiSourceTexture* normalTexture;              // 50
    NiSourceTexture* rimSoftLightingTexture;     // 58
    NiSourceTexture* smoothnessSpecMaskTexture;  // 60
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
};

// src: RTTI (.?AVBSLightingShaderMaterialFace@@)
class BSLightingShaderMaterialFace : public BSLightingShaderMaterialBase {
public:
    NiSourceTexture* faceTexture;  // C0
};

// src: modding community (BSShaderMaterial::GetTextures, vtable slot 11) and RTTI. The base material's textures,
// then its extra face texture (reasoned name), each only when it is set; returns how many it wrote.
uint32_t GetTextures(BSLightingShaderMaterialFace* material, NiSourceTexture** textures)
{
    uint32_t count = material->BSLightingShaderMaterialBase::GetTextures(textures);
    if (material->faceTexture) {
        textures[count++] = material->faceTexture;
    }
    return count;
}
}   // namespace f4m_142829540

// @f4 0x1428295a0
// BSLightingShaderMaterialFace::GetFeature   bslightingshadermaterial.cpp:2746
namespace f4m_1428295b0 {
int BSLightingShaderMaterialFace_GetFeature(void* self) { return 4; }
}   // namespace f4m_1428295b0

// @f4 0x1428295b0
// BSLightingShaderMaterialFace::OnPrefetchTextures   bslightingshadermaterial.cpp:2648
namespace f4m_1428295c0 {
extern char ctextures_6[];
void* BSTextureSet_AttemptPrefetch(void* a, void* b, void* table, uint32_t count, uint32_t flags);

// Calls BSTextureSet_AttemptPrefetch for the third argument with the 6-entry table at 0x143096828.
void* BSLightingShaderMaterialFace_OnPrefetchTextures(void* unused1, void* b, void* a)
{
    return BSTextureSet_AttemptPrefetch(a, b, ctextures_6, 6, 0);
}
}   // namespace f4m_1428295c0

// @f4 0x1428295e0
// BSLightingShaderMaterialFace::OnLoadTextureSet   bslightingshadermaterial.cpp:2668
namespace f4m_1428295f0 {
// src: PC_PDB_2019 0x1428295f0 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_146541fb0;
extern uint64_t DAT_146541ff8;

void BSLightingShaderMaterialFace_OnLoadTextureSet(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    ((void (*)(uint8_t*, uint32_t, uint8_t*, uint8_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x158))(a1, 0, (self + 0x48), (uint8_t)0x1);
    ((void (*)(uint8_t*, uint32_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x158))(a1, (0 + 1), (self + 0x50), 0);
    ((void (*)(uint8_t*, uint32_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x158))(a1, (0 + 2), (self + 0x58), 0);
    ((void (*)(uint8_t*, uint32_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x158))(a1, (0 + 7), (self + 0x60), 0);
    ((void (*)(uint8_t*, uint32_t, uint8_t*, uint8_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x158))(a1, 3, (self + 0x68), (uint8_t)0x1);
    t0 = *(uint64_t*)(self + 0x60);
    if ((t0 == DAT_146541ff8)) {
        t1 = DAT_146541fb0;
        if ((t0 != t1)) {
            if ((t1 != (uint64_t)0)) {
                _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
                v0 = t1;
            } else {
                v0 = (uint64_t)0;
            }
            *(uint64_t*)(self + 0x60) = v0;
            if ((t0 != (uint64_t)0)) {
                r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
                if ((r2 == 0)) {
                    ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
                }
            }
        }
    }
    ((void (*)(uint8_t*, uint32_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x158))(a1, (0 + 5), (self + 0xc0), 0);
}
}   // namespace f4m_1428295f0

// @f4 0x1428296d0
// BSLightingShaderMaterialFace::OnLoadTextureSet   bslightingshadermaterial.cpp:2692
namespace f4m_1428296e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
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
    virtual void vf42(void*, int, void*, unsigned char);
    virtual void vf43(int, void*, unsigned char);
};

struct Object2
{
    uint8_t pad0[0x48];
    unsigned char m48;
    uint8_t pad49[0x7];
    unsigned char m50;
    uint8_t pad51[0x7];
    unsigned char m58;
    uint8_t pad59[0x7];
    Object4* m60;
    unsigned char m68;
    uint8_t pad69[0x57];
    unsigned char mc0;
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object5
{
    uint8_t pad0[0x28];
    unsigned char m28;
};

extern Object4* DAT_146541fb0;
extern Object4* DAT_146541ff8;

void BSLightingShaderMaterialFace_OnLoadTextureSet_2(Object2* apArg1, Object* apArg2, Object5* apArg3)
{
    apArg2->vf43(0, &apArg1->m48, 1);
    apArg2->vf43(1, &apArg1->m50, 0);
    apArg2->vf43(2, &apArg1->m58, 0);
    apArg2->vf43(7, &apArg1->m60, 0);
    apArg2->vf43(3, &apArg1->m68, 1);

    Object4* oldTexture = apArg1->m60;
    if (oldTexture == DAT_146541ff8)
    {
        Object4* newTexture = DAT_146541fb0;
        if (oldTexture != newTexture)
        {
            if (newTexture != 0)
            {
                _InterlockedIncrement((long*)&newTexture->m8);
            }
            apArg1->m60 = newTexture;
            if (oldTexture != 0)
            {
                long count0 = _InterlockedDecrement((long*)&oldTexture->m8);
                if (count0 == 0)
                {
                    oldTexture->vf1();
                }
            }
        }
    }

    apArg2->vf42(&apArg3->m28, 5, &apArg1->mc0, 0);
}
}   // namespace f4m_1428296e0

// @f4 0x1428297e0
// BSLightingShaderMaterialSkinTint::BSLightingShaderMaterialSkinTint   bslightingshadermaterial.cpp:2822
namespace f4m_1428297f0 {
struct Object
{
	void** pVtable;
	char pad08[0xb8];
	unsigned __int64 uc0;
	unsigned __int64 uc8;
};
extern void* DAT_1430962c8[];
void BSLightingShaderMaterialBase_ctor(Object* apThis);

Object* BSLightingShaderMaterialSkinTint_ctor(Object* apThis)
{
	BSLightingShaderMaterialBase_ctor(apThis);
	apThis->pVtable = DAT_1430962c8;
	apThis->uc0 = 0;
	apThis->uc8 = 0;
	return apThis;
}
}   // namespace f4m_1428297f0

// @f4 0x142829820
// BSLightingShaderMaterialSkinTint::~BSLightingShaderMaterialSkinTint   bslightingshadermaterial.cpp:2829
namespace f4m_142829830 {
struct Obj {
    void* m_value;
};

extern "C" char DAT_1430962c8;
extern "C" void BSLightingShaderMaterialBase_dtor(Obj*);
void BSLightingShaderMaterialSkinTint_dtor(Obj* self) { self->m_value = &DAT_1430962c8; BSLightingShaderMaterialBase_dtor(self); }
}   // namespace f4m_142829830

// @f4 0x142829840
// BSLightingShaderMaterialSkinTint::Create   bslightingshadermaterial.cpp:2837
namespace f4m_142829850 {
// The shared memory manager and its initialisation state.  src: shared header note
extern "C" uint8_t DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;

extern "C" uint8_t DAT_1430962c8[];  // src: RTTI - BSLightingShaderMaterialSkinTint vtable
extern "C" void MemoryManager_UpdateInitState(void* heap, int32_t* state);
extern "C" void BSLightingShaderMaterialBase_ctor(void* material);

// One lighting shader material: its vtable and the two payload pointers the
// factory clears.  src: RTTI (??_7BSLightingShaderMaterialSkinTint@@6B@)
struct BSLightingShaderMaterialSkinTint
{
    void* m_pVtable;          // 0x00
    uint8_t m_auGap08[0xb8];  // 0x08
    void* m_pPayloadC0;       // 0xc0
    void* m_pPayloadC8;       // 0xc8
};

// Allocates and constructs a skin-tint lighting material, or returns NULL.
// src: RTTI (??_7BSLightingShaderMaterialSkinTint@@6B@)
BSLightingShaderMaterialSkinTint* BSLightingShaderMaterialSkinTint_Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    BSLightingShaderMaterialSkinTint* material =
        (BSLightingShaderMaterialSkinTint*)((MemoryManager*)DAT_1438cc980)->Allocate(0xd0, 0, false);

    if (material != NULL)
    {
        BSLightingShaderMaterialBase_ctor(material);
        material->m_pVtable = DAT_1430962c8;
        material->m_pPayloadC0 = NULL;
        material->m_pPayloadC8 = NULL;
        return material;
    }

    return NULL;
}
}   // namespace f4m_142829850

// @f4 0x1428298c0
// BSLightingShaderMaterialSkinTint::CopyMembers   bslightingshadermaterial.cpp:2847
namespace f4m_1428298d0 {
struct SkinTintColor_1428298d0 {
    float red;
    float green;
    float blue;
    float alpha;
};

struct BSLightingShaderMaterialSkinTint {
    char unknown[0xc0];
    SkinTintColor_1428298d0 tintColor;

    void BSLightingShaderMaterialSkinTint_CopyMembers(const BSLightingShaderMaterialSkinTint& source);
};

void BSLightingShaderMaterialBase_CopyMembers(BSLightingShaderMaterialSkinTint* destination,
                   const BSLightingShaderMaterialSkinTint& source);

void BSLightingShaderMaterialSkinTint::BSLightingShaderMaterialSkinTint_CopyMembers(const BSLightingShaderMaterialSkinTint& source)
{
    BSLightingShaderMaterialBase_CopyMembers(this, source);
    tintColor = source.tintColor;
}
}   // namespace f4m_1428298d0

// @f4 0x142829920
// BSLightingShaderMaterialSkinTint::ComputeCRC32   bslightingshadermaterial.cpp:2878
namespace f4m_142829930 {
struct Object_142829930 {
    char pad00[0xc0];
    char key[0x10];  // C0
};
uint32_t BSLightingShaderMaterialBase_ComputeCRC32(void* object);
void BSCRC32_GenerateCRC_2(uint32_t* result, const void* data, uint32_t size, uint32_t seed);

// Checksum of the 16-byte key at +0xc0, seeded with BSLightingShaderMaterialBase_ComputeCRC32's value.
uint32_t BSLightingShaderMaterialSkinTint_ComputeCRC32(Object_142829930* object)
{
    uint32_t result;
    BSCRC32_GenerateCRC_2(&result, object->key, 0x10, BSLightingShaderMaterialBase_ComputeCRC32(object));
    return result;
}
}   // namespace f4m_142829930

// @f4 0x142829960
// BSLightingShaderMaterialSkinTint::GetFeature   bslightingshadermaterial.cpp:2887
namespace f4m_142829970 {
int BSLightingShaderMaterialSkinTint_GetFeature(void* self) { return 5; }
}   // namespace f4m_142829970

// @f4 0x142829970
// BSLightingShaderMaterialSkinTint::SaveBinary   bslightingshadermaterial.cpp:2897
namespace f4m_142829980 {
struct NiStream;
struct ColorChannels { float red, green, blue; };

struct SkinTintMaterial {
    char base[0xC0];
    ColorChannels tint;
};

void BSLightingShaderMaterialBase_SaveBinary(SkinTintMaterial* material, NiStream* stream);
void NiColorA_SaveBinary(const ColorChannels* tint, NiStream* stream);

void BSLightingShaderMaterialSkinTint_SaveBinary(SkinTintMaterial* material, NiStream* stream) {
    BSLightingShaderMaterialBase_SaveBinary(material, stream);
    NiColorA_SaveBinary(&material->tint, stream);
}
}   // namespace f4m_142829980

// @f4 0x1428299b0
// BSLightingShaderMaterialSkinTint::LoadBinary   bslightingshadermaterial.cpp:2908
namespace f4m_1428299c0 {
struct NiStream;

struct SkinTintColor {
    float red;
    float green;
    float blue;
};

struct SkinTintMaterial {
    char base[0xc0];
    SkinTintColor tint;
};

extern void BSLightingShaderMaterialBase_LoadBinary(SkinTintMaterial*, NiStream*);
extern void NiColorA_LoadBinary(SkinTintColor*, NiStream*);

void BSLightingShaderMaterialSkinTint_LoadBinary(SkinTintMaterial* material, NiStream* stream)
{
    BSLightingShaderMaterialBase_LoadBinary(material, stream);
    NiColorA_LoadBinary(&material->tint, stream);
}
}   // namespace f4m_1428299c0

// @f4 0x1428299f0
// BSLightingShaderMaterialHairTint::BSLightingShaderMaterialHairTint   bslightingshadermaterial.cpp:2999
namespace f4m_142829a00 {
struct HairTintMaterial
{
    const void* dispatch;
    uint8_t baseMaterial[0xb8];
    float tintRed;
    float tintGreen;
    float tintBlue;
};

extern const void* DAT_143096368[];
extern const float NiColor_WHITE;
extern const float DAT_143848c24;
extern const float DAT_143848c28;
void BSLightingShaderMaterialBase_ctor(HairTintMaterial* material);

HairTintMaterial* BSLightingShaderMaterialHairTint_ctor(HairTintMaterial* material)
{
    BSLightingShaderMaterialBase_ctor(material);
    material->dispatch = DAT_143096368;
    memcpy(&material->tintRed, &NiColor_WHITE, sizeof(float));
    memcpy(&material->tintGreen, &DAT_143848c24, sizeof(float));
    memcpy(&material->tintBlue, &DAT_143848c28, sizeof(float));
    return material;
}
}   // namespace f4m_142829a00

// @f4 0x142829a40
// BSLightingShaderMaterialHairTint::Create   bslightingshadermaterial.cpp:3007
namespace f4m_142829a50 {
extern uint8_t DAT_143096368[];
extern uint32_t NiColor_WHITE;
extern uint32_t DAT_143848c24;
extern uint32_t DAT_143848c28;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void BSLightingShaderMaterialBase_ctor(uint64_t);

uint64_t * BSLightingShaderMaterialHairTint_Create(void)

{
  uint64_t *destination1;
  
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  destination1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(0xd0),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    BSLightingShaderMaterialBase_ctor((uint64_t)(destination1));
    *destination1 = (uint64_t)DAT_143096368;
    *(uint32_t *)(destination1 + 0x18) = NiColor_WHITE;
    *(uint32_t *)((int64_t)destination1 + 0xc4) = DAT_143848c24;
    *(uint32_t *)(destination1 + 0x19) = DAT_143848c28;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace f4m_142829a50

// @f4 0x142829ad0
// BSLightingShaderMaterialHairTint::CopyMembers   bslightingshadermaterial.cpp:3017
namespace f4m_142829ae0 {
// Copies the members of another hair tint lighting material: the base material's, then its tint color.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types.
class BSShaderMaterial;

// Layout after CommonLibF4 NiColor.h.
struct NiColor
{
    float r;
    float g;
    float b;
};

// src: RTTI (BSLightingShaderMaterialBase)
class BSLightingShaderMaterialBase
{
public:
    void BSLightingShaderMaterialBase_CopyMembers(BSShaderMaterial* source);   // BSLightingShaderMaterialBase::CopyMembers

    unsigned char unknown000[0xC0];
};

// src: RTTI (BSLightingShaderMaterialHairTint); the tint color as F4SE NiMaterials.h names it (three components, as
// the code copies and saves it).
class BSLightingShaderMaterialHairTint : public BSLightingShaderMaterialBase
{
public:
    void BSLightingShaderMaterialHairTint_CopyMembers(BSShaderMaterial* source);

    NiColor kTintColor;
};

void BSLightingShaderMaterialHairTint::BSLightingShaderMaterialHairTint_CopyMembers(BSShaderMaterial* source)
{
    BSLightingShaderMaterialBase::BSLightingShaderMaterialBase_CopyMembers(source);
    kTintColor = reinterpret_cast<BSLightingShaderMaterialHairTint*>(source)->kTintColor;
}
}   // namespace f4m_142829ae0

// @f4 0x142829b20
// BSLightingShaderMaterialHairTint::ComputeCRC32   bslightingshadermaterial.cpp:3051
namespace f4m_142829b30 {
// The material's checksum: a CRC of its tint color, seeded with the base material's checksum for the flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// NiColor after CommonLibF4 NiColor.h.
struct NiColor
{
    float r;
    float g;
    float b;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, const void* data, uint32_t size, uint32_t previous);   // CalculateCRC32_SIZE (src: F4SE 0.6.23 GameUtilities.h)

// src: RTTI (BSLightingShaderMaterialBase)
class BSLightingShaderMaterialBase
{
public:
    virtual ~BSLightingShaderMaterialBase();
    uint32_t BSLightingShaderMaterialBase_ComputeCRC32(uint32_t flags);   // the base material's ComputeCRC32

    unsigned char unknown008[0xB8];
};

// src: RTTI (BSLightingShaderMaterialHairTint); kTintColor after F4SE 0.6.23 NiMaterials.h (declared there as NiColorA;
// the checksum covers its three color values)
class BSLightingShaderMaterialHairTint : public BSLightingShaderMaterialBase
{
public:
    uint32_t BSLightingShaderMaterialHairTint_ComputeCRC32(uint32_t flags);   // ComputeCRC32

    NiColor kTintColor;   // 0C0
};

uint32_t BSLightingShaderMaterialHairTint::BSLightingShaderMaterialHairTint_ComputeCRC32(uint32_t flags)
{
    uint32_t result;
    BSCRC32_GenerateCRC_2(&result, &kTintColor, sizeof(kTintColor), BSLightingShaderMaterialBase::BSLightingShaderMaterialBase_ComputeCRC32(flags));
    return result;
}
}   // namespace f4m_142829b30

// @f4 0x142829b60
// BSLightingShaderMaterialHairTint::GetFeature   bslightingshadermaterial.cpp:3060
namespace f4m_142829b70 {
int BSLightingShaderMaterialHairTint_GetFeature(void* self) { return 6; }
}   // namespace f4m_142829b70

// @f4 0x142829b70
// BSLightingShaderMaterialHairTint::SaveBinary   bslightingshadermaterial.cpp:3070
namespace f4m_142829b80 {
// Saves a hair tint lighting material: the base material's data, then its tint color.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types.
struct NiStream;

// Layout after CommonLibF4 NiColor.h.
class NiColor
{
public:
    void NiColor_SaveBinary(NiStream* stream);   // writes the color

    float r;
    float g;
    float b;
};

class BSLightingShaderMaterial
{
public:
    void SaveBinary(NiStream* stream);   // name from the shared symbol map
};

// src: RTTI (BSLightingShaderMaterialBase)
class BSLightingShaderMaterialBase : public BSLightingShaderMaterial
{
public:
    unsigned char unknown000[0xC0];
};

// src: RTTI (BSLightingShaderMaterialHairTint); the tint color as F4SE NiMaterials.h names it (saved as three
// components, so a color without alpha).
class BSLightingShaderMaterialHairTint : public BSLightingShaderMaterialBase
{
public:
    void BSLightingShaderMaterialHairTint_SaveBinary(NiStream* stream);

    NiColor kTintColor;
};

void BSLightingShaderMaterialHairTint::BSLightingShaderMaterialHairTint_SaveBinary(NiStream* stream)
{
    BSLightingShaderMaterial::SaveBinary(stream);
    kTintColor.NiColor_SaveBinary(stream);
}
}   // namespace f4m_142829b80

// @f4 0x142829bb0
// BSLightingShaderMaterialHairTint::LoadBinary   bslightingshadermaterial.cpp:3081
namespace f4m_142829bc0 {
// Loads a hair tint lighting material: the base material's data, then its tint color; files older than version
// 0x7A kept the lookup scale in the tint's first component.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the stream's header after CommonLibF4 NiStream.h.
struct BSStreamHeader
{
    uint32_t version;
};

struct NiStream
{
    unsigned char unknown000[0x8];
    BSStreamHeader header;
};

// Layout after CommonLibF4 NiColor.h.
class NiColor
{
public:
    void NiColor_LoadBinary(NiStream* stream);   // reads the color

    float r;
    float g;
    float b;
};

// src: RTTI (BSLightingShaderMaterialBase); fLookupScale as F4SE NiMaterials.h names it.
class BSLightingShaderMaterialBase
{
public:
    void BSLightingShaderMaterialBase_LoadBinary(NiStream* stream);   // BSLightingShaderMaterialBase::LoadBinary

    unsigned char unknown000[0xB8];
    float fLookupScale;
    unsigned char unknown0BC[0x4];
};

// src: RTTI (BSLightingShaderMaterialHairTint); the tint color as F4SE NiMaterials.h names it (saved as three
// components, so a color without alpha).
class BSLightingShaderMaterialHairTint : public BSLightingShaderMaterialBase
{
public:
    void BSLightingShaderMaterialHairTint_LoadBinary(NiStream* stream);

    NiColor kTintColor;
};

void BSLightingShaderMaterialHairTint::BSLightingShaderMaterialHairTint_LoadBinary(NiStream* stream)
{
    BSLightingShaderMaterialBase::BSLightingShaderMaterialBase_LoadBinary(stream);
    kTintColor.NiColor_LoadBinary(stream);
    if (stream->header.version < 0x7A)
        fLookupScale = kTintColor.r;
}
}   // namespace f4m_142829bc0

// @f4 0x142829c10
// BSLightingShaderMaterialLandscape::BSLightingShaderMaterialLandscape   bslightingshadermaterial.cpp:3178
namespace f4m_142829c20 {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;

    unsigned IncRefCount() {
        return static_cast<unsigned>(_InterlockedIncrement(&refCount));
    }
    unsigned DecRefCount() {
        unsigned count = static_cast<unsigned>(_InterlockedDecrement(&refCount));
        if (count == 0) DeleteThis();
        return count;
    }
};
struct NiTexture : NiRefObject {};

struct TextureRef {
    NiTexture* texture;
    TextureRef& operator=(const TextureRef& rhs) {
        NiTexture* old = texture;
        NiTexture* next = rhs.texture;
        if (old != next) {
            if (next) next->IncRefCount();
            texture = next;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    TextureRef() : texture(0) {}
    TextureRef(const TextureRef& other) : texture(other.texture) {
        NiTexture* next = other.texture;
        if (next) next->IncRefCount();
        texture = next;
    }
};
extern TextureRef DAT_146541ff8, DAT_146542000;
extern float BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecScale, BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecPowerScale, BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecMin, BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_EnvMapScale, BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_FresnelPower, BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_Metalness;
struct TerrainColor {
    float r, g, b, a;
};
extern TerrainColor NiColorA_WHITE;

struct __declspec(novtable) BSShaderMaterial {
    virtual ~BSShaderMaterial() {}
    virtual BSShaderMaterial* Create();
    unsigned references;
    float uvTransforms[8];
    unsigned hash, id;
};
struct __declspec(novtable) BSLightingShaderMaterialBase : BSShaderMaterial {
    BSLightingShaderMaterialBase();
    float specularColor[3];
    NiTexture* baseTextures[5];
    unsigned clampMode;
    void* textureSet;
    float alpha, refraction, smoothness, specularScale, fresnel;
    float wetness[6];
    float lighting[4];
    unsigned textureLock;
};
struct BSLightingShaderMaterialLandscape : BSLightingShaderMaterialBase {
    virtual BSShaderMaterial* Create();
    virtual ~BSLightingShaderMaterialLandscape();
    BSLightingShaderMaterialLandscape();
    unsigned char layerFlags[3];
    float layerWetness[6][3];
    unsigned layerCount;
    TextureRef diffuse[3], normal[3], masks[3], detail, noise, blend;
    TerrainColor terrainColor;
    void* terrainData;
    unsigned terrainFlags;
};
extern void BSLightingShaderMaterialBase_ctor(BSLightingShaderMaterialBase*);
inline BSLightingShaderMaterialBase::BSLightingShaderMaterialBase() { BSLightingShaderMaterialBase_ctor(this); }

// src: RTTI BSLightingShaderMaterialLandscape
BSLightingShaderMaterialLandscape::BSLightingShaderMaterialLandscape()
    : layerCount(0), detail(DAT_146541ff8), noise(DAT_146541ff8) {
    terrainColor = NiColorA_WHITE;
    terrainData = 0;
    terrainFlags = 0;
    memset(layerFlags, 0, sizeof(layerFlags));
    for (int i = 0; i < 3; ++i) {
        diffuse[i] = DAT_146542000;
        normal[i] = DAT_146541ff8;
        layerWetness[0][i] = BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecScale;
        layerWetness[1][i] = BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecPowerScale;
        layerWetness[2][i] = BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecMin;
        layerWetness[3][i] = BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_EnvMapScale;
        layerWetness[4][i] = BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_FresnelPower;
        layerWetness[5][i] = BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_Metalness;
    }
    smoothness = 1.f;
    fresnel = 5.f;
    wetness[0] = BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecScale;
    wetness[1] = BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecPowerScale;
    wetness[2] = BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecMin;
    wetness[3] = BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_EnvMapScale;
    wetness[4] = BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_FresnelPower;
    float metalness = BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_Metalness;
    specularScale = 1.f;
    wetness[5] = metalness;
}
}   // namespace f4m_142829c20

// @f4 0x142829e90
// BSLightingShaderMaterialLandscape::~BSLightingShaderMaterialLandscape   bslightingshadermaterial.cpp:3216
namespace f4m_142829ea0 {
extern "C" void BSLightingShaderMaterialBase_dtor(void* self);

struct RefObject_142829ea0
{
    virtual void unk00();
    virtual void Release();
    long refCount;
};

struct BSLightingShaderMaterialLandscape
{
    virtual ~BSLightingShaderMaterialLandscape();
    unsigned char pad08[0x108];
    RefObject_142829ea0* diffuse[3];
    RefObject_142829ea0* normal[3];
    RefObject_142829ea0* smoothSpec[3];
    RefObject_142829ea0* lodBlend;
    RefObject_142829ea0* noise;
    RefObject_142829ea0* detailNormal;
    unsigned char pad170[0x20];
};

static inline void ClearRef_142829ea0(RefObject_142829ea0*& slot)
{
    RefObject_142829ea0* object = slot;
    if (object)
    {
        slot = 0;
        long r = _InterlockedDecrement(&object->refCount);
        if (!r)
            object->Release();
    }
}

static inline void ReleaseRef_142829ea0(RefObject_142829ea0* object)
{
    if (object)
    {
        long r = _InterlockedDecrement(&object->refCount);
        if (!r)
            object->Release();
    }
}

// src: PC_PDB_2019 0x142829ea0
BSLightingShaderMaterialLandscape::~BSLightingShaderMaterialLandscape()
{
    RefObject_142829ea0** p = normal;
    for (size_t index = 3; index != 0; --index)
    {
        ClearRef_142829ea0(p[-3]);
        ClearRef_142829ea0(p[0]);
        ++p;
    }

    ClearRef_142829ea0(lodBlend);
    ClearRef_142829ea0(noise);

    ReleaseRef_142829ea0(detailNormal);
    ReleaseRef_142829ea0(noise);
    ReleaseRef_142829ea0(lodBlend);

    RefObject_142829ea0** q = &lodBlend;
    int count = 2;
    do {
        --q;
        ReleaseRef_142829ea0(q[0]);
    } while (--count >= 0);

    RefObject_142829ea0** r = smoothSpec;
    count = 2;
    do {
        --r;
        ReleaseRef_142829ea0(r[0]);
    } while (--count >= 0);

    RefObject_142829ea0** s = normal;
    count = 2;
    do {
        --s;
        ReleaseRef_142829ea0(s[0]);
    } while (--count >= 0);

    BSLightingShaderMaterialBase_dtor(this);
}
}   // namespace f4m_142829ea0

// @f4 0x14282a010
// BSLightingShaderMaterialLandscape::Create   bslightingshadermaterial.cpp:3231
namespace f4m_14282a020 {
struct LandscapeMaterial {
    char data[0x190];
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, unsigned int*);
extern LandscapeMaterial* BSLightingShaderMaterialLandscape_ctor(void*);

LandscapeMaterial* BSLightingShaderMaterialLandscape_Create(const LandscapeMaterial*)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = DAT_1438cc980.Allocate(sizeof(LandscapeMaterial), 0, false);
    if (memory)
        return BSLightingShaderMaterialLandscape_ctor(memory);
    return NULL;
}
}   // namespace f4m_14282a020

// @f4 0x14282a070
// BSLightingShaderMaterialLandscape::CopyMembers   bslightingshadermaterial.cpp:3241
namespace f4m_14282a080 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        unsigned int uiNewRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiNewRefCount == 0)
            DeleteThis();
    }
    long m_uiRefCount;
};

class NiTexture : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    T *m_pObject;
    NiPointer &operator=(const NiPointer &ptr) {
        T *pOld = m_pObject;
        T *pNew = ptr.m_pObject;
        if (pOld != pNew) {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
};

class NiColorA {
public:
    float r, g, b, a;
};

class BSShaderMaterial {
public:
    virtual void CopyMembers(const BSShaderMaterial *apSource);
    char pad[0xc0 - 8];
};

class BSLightingShaderMaterialBase : public BSShaderMaterial {
};

extern void BSLightingShaderMaterialBase_CopyMembers(BSLightingShaderMaterialBase *self, const BSShaderMaterial *apSource);

class BSLightingShaderMaterialLandscape : public BSLightingShaderMaterialBase {
public:
    bool bLandscape_WetnessControl_UseScreenSpaceReflections[3];
    float fLandscape_WetnessControl_SpecScale[3];
    float fLandscape_WetnessControl_SpecPowerScale[3];
    float fLandscape_WetnessControl_SpecMin[3];
    float fLandscape_WetnessControl_EnvMapScale[3];
    float fLandscape_WetnessControl_FresnelPower[3];
    float fLandscape_WetnessControl_Metalness[3];
    unsigned int uiNumLandscapeTextures;
    NiPointer<NiTexture> spLandscapeDiffuseTexture[3];
    NiPointer<NiTexture> spLandscapeNormalTexture[3];
    NiPointer<NiTexture> spLandscapeSmoothSpecTexture[3];
    NiPointer<NiTexture> spLandscapeLODBlendTexture;
    NiPointer<NiTexture> spLandscapeNoiseTexture;
    NiPointer<NiTexture> spLandscapeDetailNormalTexture;
    NiColorA kLandBlendParams;
    float fTerrainTexOffsetX;
    float fTerrainTexOffsetY;
    float fTerrainTexFade;

    virtual void CopyMembers(const BSShaderMaterial *apSource);
};

// src: PC_PDB_2019 0x14282a080
void BSLightingShaderMaterialLandscape::CopyMembers(const BSShaderMaterial *apSource) {
    BSLightingShaderMaterialBase_CopyMembers(this, apSource);
    const BSLightingShaderMaterialLandscape *pSource = static_cast<const BSLightingShaderMaterialLandscape *>(apSource);
    for (unsigned int i = 0; i < 3; ++i) {
        spLandscapeDiffuseTexture[i] = pSource->spLandscapeDiffuseTexture[i];
        spLandscapeNormalTexture[i] = pSource->spLandscapeNormalTexture[i];
        spLandscapeSmoothSpecTexture[i] = pSource->spLandscapeSmoothSpecTexture[i];
    }
    spLandscapeLODBlendTexture = pSource->spLandscapeLODBlendTexture;
    spLandscapeNoiseTexture = pSource->spLandscapeNoiseTexture;
    kLandBlendParams = pSource->kLandBlendParams;
    fTerrainTexOffsetX = pSource->fTerrainTexOffsetX;
    fTerrainTexOffsetY = pSource->fTerrainTexOffsetY;
    fTerrainTexFade = pSource->fTerrainTexFade;
    uiNumLandscapeTextures = pSource->uiNumLandscapeTextures;
}
}   // namespace f4m_14282a080

// @f4 0x14282a230
// BSLightingShaderMaterialLandscape::ClearTextures   bslightingshadermaterial.cpp:3268
namespace f4m_14282a240 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x128];
    unsigned char m128; // +0x128
    uint8_t pad129[0x2f];
    Object6* m158; // +0x158
    Object7* m160; // +0x160
};

struct Object2
{
    Object3* m0; // +0x0
    uint8_t pad8[0x10];
    Object4* m18; // +0x18
    uint8_t pad20[0x10];
    Object5* m30; // +0x30
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object7
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void BSLightingShaderMaterialBase_ClearTextures(void*);

void BSLightingShaderMaterialLandscape_ClearTextures(Object* apArg1)
{
    BSLightingShaderMaterialBase_ClearTextures(apArg1);
    Object2* cur = (Object2*)&apArg1->m128;
    __int64 cur2 = 3;
    do
    {
        if ((((Object2*)((uint8_t*)cur - 0x18))->m0) != 0)
        {
            Object3* value3 = ((Object2*)((uint8_t*)cur - 0x18))->m0;
            ((Object2*)((uint8_t*)cur - 0x18))->m0 = 0;
            long count0 = _InterlockedDecrement((long*)&value3->m8);
            if (count0 == 0)
            {
                value3->vf1();
            }
        }
        if ((((Object2*)((uint8_t*)cur - 0x18))->m18) != 0)
        {
            Object4* value4 = ((Object2*)((uint8_t*)cur - 0x18))->m18;
            ((Object2*)((uint8_t*)cur - 0x18))->m18 = 0;
            if (_InterlockedDecrement((long*)&value4->m8) == 0)
            {
                value4->vf1();
            }
        }
        if ((((Object2*)((uint8_t*)cur - 0x18))->m30) != 0)
        {
            Object5* value5 = ((Object2*)((uint8_t*)cur - 0x18))->m30;
            ((Object2*)((uint8_t*)cur - 0x18))->m30 = 0;
            if (_InterlockedDecrement((long*)&value5->m8) == 0)
            {
                value5->vf1();
            }
        }
        cur = (Object2*)((uint8_t*)cur + 0x8);
        cur2 = cur2 - 1;
    } while ((cur2) != 0);
    if (apArg1->m158 != 0)
    {
        Object6* value6 = apArg1->m158;
        apArg1->m158 = 0;
        if (_InterlockedDecrement((long*)&value6->m8) == 0)
        {
            value6->vf1();
        }
    }
    if (apArg1->m160 != 0)
    {
        Object7* value7 = apArg1->m160;
        apArg1->m160 = 0;
        if (_InterlockedDecrement((long*)&value7->m8) == 0)
        {
            value7->vf1();
        }
    }
}
}   // namespace f4m_14282a240

// @f4 0x14282a310
// BSLightingShaderMaterialLandscape::GetTextures   bslightingshadermaterial.cpp:3288
namespace f4m_14282a320 {
// Lists a landscape material's textures into the array and returns how many it wrote: the base material's four,
// then per landscape layer its diffuse and normal texture (and the smooth/spec texture where the normal texture is
// set), then the LOD blend, noise and detail normal textures; empty slots are skipped.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiTexture)
class NiTexture;

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h); only the read is needed here.
template <class T>
class NiPointer
{
public:
    T* get() const { return _ptr; }

    T* _ptr;
};

// src: RTTI (BSLightingShaderMaterialLandscape); the members as F4SE 0.6.23 NiMaterials.h names them, at the offsets
// this build uses (the landscape members sit 0x20 lower than F4SE's comments).
class BSLightingShaderMaterialLandscape
{
public:
    uint32_t BSLightingShaderMaterialLandscape_GetTextures(NiTexture** textures) const;

    uint8_t unknown000[0x48];
    NiPointer<NiTexture> spDiffuseTexture;                    // 48
    NiPointer<NiTexture> spNormalTexture;                     // 50
    NiPointer<NiTexture> spRimSoftLightingTexture;            // 58
    NiPointer<NiTexture> spSmoothnessSpecMaskTexture;         // 60
    uint8_t unknown068[0xA4];
    uint32_t uiNumLandscapeTextures;                          // 10C
    NiPointer<NiTexture> spLandscapeDiffuseTexture[3];        // 110
    NiPointer<NiTexture> spLandscapeNormalTexture[3];         // 128
    NiPointer<NiTexture> spLandscapeSmoothSpecTexture[3];     // 140
    NiPointer<NiTexture> spLandscapeLODBlendTexture;          // 158
    NiPointer<NiTexture> spLandscapeNoiseTexture;             // 160
    NiPointer<NiTexture> spLandscapeDetailNormalTexture;      // 168
};

uint32_t BSLightingShaderMaterialLandscape::BSLightingShaderMaterialLandscape_GetTextures(NiTexture** textures) const
{
    uint32_t count = 0;
    if (spDiffuseTexture.get()) {
        textures[count++] = spDiffuseTexture.get();
    }
    if (spNormalTexture.get()) {
        textures[count++] = spNormalTexture.get();
    }
    if (spRimSoftLightingTexture.get()) {
        textures[count++] = spRimSoftLightingTexture.get();
    }
    if (spSmoothnessSpecMaskTexture.get()) {
        textures[count++] = spSmoothnessSpecMaskTexture.get();
    }
    for (uint32_t i = 0; i < uiNumLandscapeTextures; ++i) {
        if (spLandscapeDiffuseTexture[i].get()) {
            textures[count++] = spLandscapeDiffuseTexture[i].get();
        }
        if (spLandscapeNormalTexture[i].get()) {
            textures[count++] = spLandscapeNormalTexture[i].get();
        }
        if (spLandscapeNormalTexture[i].get()) {
            textures[count++] = spLandscapeSmoothSpecTexture[i].get();
        }
    }
    if (spLandscapeLODBlendTexture.get()) {
        textures[count++] = spLandscapeLODBlendTexture.get();
    }
    if (spLandscapeNoiseTexture.get()) {
        textures[count++] = spLandscapeNoiseTexture.get();
    }
    if (spLandscapeDetailNormalTexture.get()) {
        textures[count++] = spLandscapeDetailNormalTexture.get();
    }
    return count;
}
}   // namespace f4m_14282a320

// @f4 0x14282a410
// BSLightingShaderMaterialLandscape::GetFeature   bslightingshadermaterial.cpp:3318
namespace f4m_14282a420 {
int BSLightingShaderMaterialLandscape_GetFeature(void* self) { return 19; }
}   // namespace f4m_14282a420

// @f4 0x14282a420
// BSLightingShaderMaterialLandscape::InitINISettings   bslightingshadermaterial.cpp:3328
namespace f4m_14282a430 {
extern float BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecScale;
extern float BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecPowerScale;
extern float BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecMin;
extern float BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_EnvMapScale;
extern float BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_FresnelPower;
extern float BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_Metalness;
extern uint8_t DAT_1438c7ca0;
extern float DAT_1438c7cb8;
extern float DAT_1438c7cd0;
extern float DAT_1438c7ce8;
extern float DAT_1438c7d00;
extern float DAT_1438c7d18;
extern float DAT_1438c7d30;
extern uint8_t BSLightingShaderMaterialLandscape_bCachedDefaultLandscape_WetnessControl_UseScreenSpaceRef;

uint32_t BSLightingShaderMaterialLandscape_InitINISettings()
{
    BSLightingShaderMaterialLandscape_bCachedDefaultLandscape_WetnessControl_UseScreenSpaceRef = DAT_1438c7ca0;
    BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecScale = DAT_1438c7cb8;
    BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecPowerScale = DAT_1438c7cd0;
    BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_SpecMin = DAT_1438c7ce8;
    BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_EnvMapScale = DAT_1438c7d00;
    BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_FresnelPower = DAT_1438c7d18;
    BSLightingShaderMaterialLandscape_fCachedDefaultLandscape_WetnessControl_Metalness = DAT_1438c7d30;
    return DAT_1438c7ca0;
}
}   // namespace f4m_14282a430

// @f4 0x14282a4a0
// BSLightingShaderMaterialLODLandscape::BSLightingShaderMaterialLODLandscape   bslightingshadermaterial.cpp:3466
namespace f4m_14282a4b0 {
// Gamebryo NiRefObject: vtable then the reference count.
class NiRefObject
{
public:
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }

    uint32_t m_uiRefCount;      // 0x08
};

class NiTexture : public NiRefObject
{
};

// Gamebryo NiPointer (src: Gamebryo SDK).
template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& ptr) : m_pObject(ptr.m_pObject)
    {
        T* object = ptr.m_pObject;
        if (object)
            object->IncRefCount();
        m_pObject = object;
    }

    T* m_pObject;
};

extern NiPointer<NiTexture> DAT_146542000;     // default texture
extern NiPointer<NiTexture> DAT_146541ff8;     // default (normal) texture

// Stand-in for BSLightingShaderMaterialBase; its constructor is BSLightingShaderMaterialBase_ctor.
class BSLightingShaderMaterialBase_FUN_142825a00
{
public:
    BSLightingShaderMaterialBase_FUN_142825a00();
    virtual ~BSLightingShaderMaterialBase_FUN_142825a00();

    char pad008[0xC0 - 0x8];
};

// src: RTTI (class name)
class BSLightingShaderMaterialLODLandscape : public BSLightingShaderMaterialBase_FUN_142825a00
{
public:
    BSLightingShaderMaterialLODLandscape();
    virtual ~BSLightingShaderMaterialLODLandscape();

    NiPointer<NiTexture> spParentDiffuseTexture;    // 0xC0
    NiPointer<NiTexture> spParentNormalTexture;     // 0xC8
    NiPointer<NiTexture> spLandscapeNoiseTexture;   // 0xD0
    uint64_t valueD8;                               // 0xD8
    uint64_t valueE0;                               // 0xE0
    uint32_t valueE8;                               // 0xE8
};

BSLightingShaderMaterialLODLandscape::BSLightingShaderMaterialLODLandscape()
    : spParentDiffuseTexture(DAT_146542000),
      spParentNormalTexture(DAT_146541ff8),
      spLandscapeNoiseTexture(DAT_146541ff8),
      valueD8(0),
      valueE0(0),
      valueE8(0)
{
}
}   // namespace f4m_14282a4b0

// @f4 0x14282a550
// BSLightingShaderMaterialLODLandscape::~BSLightingShaderMaterialLODLandscape   bslightingshadermaterial.cpp:3473
namespace f4m_14282a560 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// src: RTTI (??_7BSLightingShaderMaterialLODLandscape@@6B@ at DAT_1430964a8, the vtable this teardown installs).
extern void* DAT_1430964a8;

// A BSLightingShaderMaterialLODLandscape: the base material part (torn down by BSLightingShaderMaterialBase_dtor), then four counted
// texture pointers at +0xc0 to +0xd8.
struct LODLandscapeMaterial : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0
	NiPointerAssign<NiRefObject> m_objectC8;  // c8
	NiPointerAssign<NiRefObject> m_objectD0;  // d0
	NiPointer<NiRefObject> m_objectD8;  // d8

	void BSLightingShaderMaterialLODLandscape_dtor();
	void BSLightingShaderMaterialBase_dtor();
};

// The destructor written out: installs the class's vtable, sets the pointers at +0xc0, +0xc8, +0xd0 to null, runs
// the four pointers' destructors last to first, then the base part's teardown.
void LODLandscapeMaterial::BSLightingShaderMaterialLODLandscape_dtor()
{
	m_unk00 = &DAT_1430964a8;
	m_objectC0 = 0;
	m_objectC8 = 0;
	m_objectD0 = 0;
	m_objectD8.Release();
	m_objectD0.Release();
	m_objectC8.Release();
	m_objectC0.Release();
	BSLightingShaderMaterialBase_dtor();
}
}   // namespace f4m_14282a560

// @f4 0x14282a650
// BSLightingShaderMaterialLODLandscape::Create   bslightingshadermaterial.cpp:3484
namespace f4m_14282a660 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned int alignment, bool aligned);

// src: RTTI (the vtable this method sits in, slot 1)
class BSLightingShaderMaterialLODLandscape
{
public:
    BSLightingShaderMaterialLODLandscape* BSLightingShaderMaterialLODLandscape_ctor();
    virtual ~BSLightingShaderMaterialLODLandscape();
    virtual BSLightingShaderMaterialLODLandscape* BSLightingShaderMaterialLODLandscape_Create();
};

// Creates a new, default material of this type from the engine heap.
BSLightingShaderMaterialLODLandscape* BSLightingShaderMaterialLODLandscape::BSLightingShaderMaterialLODLandscape_Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xf0, 0, false);
    if (memory)
        return ((BSLightingShaderMaterialLODLandscape*)memory)->BSLightingShaderMaterialLODLandscape_ctor();
    return 0;
}
}   // namespace f4m_14282a660

// @f4 0x14282a6b0
// BSLightingShaderMaterialLODLandscape::CopyMembers   bslightingshadermaterial.cpp:3494
namespace f4m_14282a6c0 {
// Reference-counted base of the engine's shared objects.  src: Gamebryo naming
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (IsZero(count)) {
            DeleteThis();
        }
    }

    // Whether a reference count has run out.
    static bool IsZero(const long& count) { return count == 0; }

    long refCount;
};

class NiTexture : public NiRefObject {};

// Counted pointer.  src: Gamebryo naming
template <class T>
class NiPointer {
public:
    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = object;
        T* replacement = other.object;
        if (previous != replacement) {
            if (replacement) {
                replacement->IncRefCount();
            }
            object = replacement;
            if (previous) {
                previous->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

class BSShaderMaterial {
public:
    virtual ~BSShaderMaterial();
    virtual BSShaderMaterial* Create();
    virtual void CopyMembers(const BSShaderMaterial* other);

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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
};

// The base of the lighting materials; its part of the copy is BSLightingShaderMaterialBase_CopyMembers.
class BSLightingShaderMaterialBase : public BSShaderMaterial {
public:
    void BSLightingShaderMaterialBase_CopyMembers(const BSShaderMaterial* other);
};

// The material of distant landscape.  src: RTTI; member names from the modding community
class BSLightingShaderMaterialLODLandscape : public BSLightingShaderMaterialBase {
public:
    virtual void BSLightingShaderMaterialLODLandscape_CopyMembers(const BSShaderMaterial* other);

    NiPointer<NiTexture> parentDiffuseTexture;
    NiPointer<NiTexture> parentNormalTexture;
    NiPointer<NiTexture> landscapeNoiseTexture;
    NiPointer<NiTexture> landscapeDetailTexture;
    float terrainTexOffsetX;
    float terrainTexOffsetY;
    float terrainTexFade;
};

// Copies the other material into this one: the base's part, then the landscape textures and the texture placement.
void BSLightingShaderMaterialLODLandscape::BSLightingShaderMaterialLODLandscape_CopyMembers(const BSShaderMaterial* other)
{
    BSLightingShaderMaterialBase_CopyMembers(other);

    const BSLightingShaderMaterialLODLandscape* source = static_cast<const BSLightingShaderMaterialLODLandscape*>(other);
    parentDiffuseTexture = source->parentDiffuseTexture;
    parentNormalTexture = source->parentNormalTexture;
    landscapeNoiseTexture = source->landscapeNoiseTexture;
    terrainTexOffsetX = source->terrainTexOffsetX;
    terrainTexOffsetY = source->terrainTexOffsetY;
    terrainTexFade = source->terrainTexFade;
}
}   // namespace f4m_14282a6c0

// @f4 0x14282a7a0
// BSLightingShaderMaterialLODLandscape::ClearTextures   bslightingshadermaterial.cpp:3512
namespace f4m_14282a7b0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// A derived part with three counted pointers at +0xc0, +0xc8 and +0xd0; BSLightingShaderMaterialBase_ClearTextures resets the base part.
struct CountedResetC0D0 : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0
	NiPointerAssign<NiRefObject> m_objectC8;  // c8
	NiPointerAssign<NiRefObject> m_objectD0;  // d0

	void BSLightingShaderMaterialBase_ClearTextures();
	void BSLightingShaderMaterialLODLandscape_ClearTextures();
};

// Resets the base part through BSLightingShaderMaterialBase_ClearTextures, then sets each counted pointer at +0xc0, +0xc8, +0xd0 to null,
// releasing what it held (store before release).
void CountedResetC0D0::BSLightingShaderMaterialLODLandscape_ClearTextures()
{
	BSLightingShaderMaterialBase_ClearTextures();
	m_objectC0 = 0;
	m_objectC8 = 0;
	m_objectD0 = 0;
}
}   // namespace f4m_14282a7b0

// @f4 0x14282a830
// BSLightingShaderMaterialLODLandscape::GetTextures   bslightingshadermaterial.cpp:3527
namespace f4m_14282a840 {
class NiSourceTexture;

// src: RTTI (.?AVBSLightingShaderMaterialBase@@); texture fields from GetTextures, names from the modding community
class BSLightingShaderMaterialBase {
public:
    virtual ~BSLightingShaderMaterialBase();

    uint32_t GetTextures(NiSourceTexture** textures)
    {
        uint32_t count = 0;
        if (diffuseTexture) {
            textures[count++] = diffuseTexture;
        }
        if (normalTexture) {
            textures[count++] = normalTexture;
        }
        if (rimSoftLightingTexture) {
            textures[count++] = rimSoftLightingTexture;
        }
        if (smoothnessSpecMaskTexture) {
            textures[count++] = smoothnessSpecMaskTexture;
        }
        return count;
    }

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiSourceTexture* diffuseTexture;             // 48
    NiSourceTexture* normalTexture;              // 50
    NiSourceTexture* rimSoftLightingTexture;     // 58
    NiSourceTexture* smoothnessSpecMaskTexture;  // 60
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
};

// src: RTTI (.?AVBSLightingShaderMaterialLODLandscape@@)
class BSLightingShaderMaterialLODLandscape : public BSLightingShaderMaterialBase {
public:
    NiSourceTexture* parentDiffuseTexture;  // C0
    NiSourceTexture* parentNormalTexture;  // C8
    NiSourceTexture* landscapeNoiseTexture;  // D0
};

// src: modding community (BSShaderMaterial::GetTextures, vtable slot 11) and RTTI. The base material's textures,
// then the landscape noise map and the parent diffuse and normal maps, each only when it is set; returns how many it wrote.
uint32_t GetTextures(BSLightingShaderMaterialLODLandscape* material, NiSourceTexture** textures)
{
    uint32_t count = material->BSLightingShaderMaterialBase::GetTextures(textures);
    if (material->landscapeNoiseTexture) {
        textures[count++] = material->landscapeNoiseTexture;
    }
    if (material->parentDiffuseTexture) {
        textures[count++] = material->parentDiffuseTexture;
    }
    if (material->parentNormalTexture) {
        textures[count++] = material->parentNormalTexture;
    }
    return count;
}
}   // namespace f4m_14282a840

// @f4 0x14282a8d0
// BSLightingShaderMaterialLODLandscape::GetFeature   bslightingshadermaterial.cpp:3547
namespace f4m_14282a8e0 {
int BSLightingShaderMaterialLODLandscape_GetFeature(void* self) { return 18; }
}   // namespace f4m_14282a8e0

// @f4 0x14282a8e0
// BSLightingShaderMaterialSnow::BSLightingShaderMaterialSnow   bslightingshadermaterial.cpp:3644
namespace f4m_14282a8f0 {
struct SnowMaterial
{
    const void* dispatch;
    uint8_t baseMaterial[0xb8];
    uint32_t snowParameters[4];
};

extern const void* DAT_143096548[];
extern uint32_t NiColorA_WHITE;
extern uint32_t DAT_143848ca4;
extern uint32_t DAT_143848ca8;
extern uint32_t DAT_143848cac;
void BSLightingShaderMaterialBase_ctor(SnowMaterial* material);

SnowMaterial* BSLightingShaderMaterialSnow_ctor(SnowMaterial* material)
{
    BSLightingShaderMaterialBase_ctor(material);
    material->dispatch = DAT_143096548;
    material->snowParameters[0] = NiColorA_WHITE;
    material->snowParameters[1] = DAT_143848ca4;
    material->snowParameters[2] = DAT_143848ca8;
    material->snowParameters[3] = DAT_143848cac;
    return material;
}
}   // namespace f4m_14282a8f0

// @f4 0x14282a940
// BSLightingShaderMaterialSnow::Create   bslightingshadermaterial.cpp:3652
namespace f4m_14282a950 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: modding community (NiColorA)
struct NiColorA
{
    float r;
    float g;
    float b;
    float a;
};

extern NiColorA NiColorA_WHITE; // the default snow spark colour

class BSLightingShaderMaterialSnow;
void BSLightingShaderMaterialBase_ctor(BSLightingShaderMaterialSnow* material) throw(); // base class constructor

// src: RTTI
class BSLightingShaderMaterialSnow
{
public:
    // The base class constructor has no name to call it by yet, so this constructor installs the vtable and the colour.
    BSLightingShaderMaterialSnow() : sparkleColor(NiColorA_WHITE) {}
    virtual void unk00();
    virtual BSLightingShaderMaterialSnow* Create(); // slot 1

    uint8_t  unk08[0xB8];
    NiColorA sparkleColor; // 0xC0
};

// Virtual slot 1: creates a new snow material.
BSLightingShaderMaterialSnow* BSLightingShaderMaterialSnow::Create()
{
    BSLightingShaderMaterialSnow* material =
        static_cast<BSLightingShaderMaterialSnow*>(MemoryManager_Allocate(&MemoryManager::GetSingleton(), sizeof(BSLightingShaderMaterialSnow), 0, false));
    if (material)
    {
        BSLightingShaderMaterialBase_ctor(material);
        material->BSLightingShaderMaterialSnow::BSLightingShaderMaterialSnow();
        return material;
    }
    return NULL;
}
}   // namespace f4m_14282a950

// @f4 0x14282a9e0
// BSLightingShaderMaterialSnow::CopyMembers   bslightingshadermaterial.cpp:3662
namespace f4m_14282a9f0 {
// BSLightingShaderMaterialSnow_CopyMembers: BSLightingShaderMaterialSnow, virtual function slot 2 (copy from another
// material): copies the base material data, then the snow sparkle parameters.

class BSLightingShaderMaterialSnow
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void BSLightingShaderMaterialSnow_CopyMembers(const BSLightingShaderMaterialSnow* a_other);

    void BSLightingShaderMaterialBase_CopyMembers(const BSLightingShaderMaterialSnow* a_other);

    unsigned char pad08[0xc0 - 0x8];
    unsigned int sparkleParams[4];
};

void BSLightingShaderMaterialSnow::BSLightingShaderMaterialSnow_CopyMembers(const BSLightingShaderMaterialSnow* a_other)
{
    BSLightingShaderMaterialBase_CopyMembers(a_other);
    sparkleParams[0] = a_other->sparkleParams[0];
    sparkleParams[1] = a_other->sparkleParams[1];
    sparkleParams[2] = a_other->sparkleParams[2];
    sparkleParams[3] = a_other->sparkleParams[3];
}
}   // namespace f4m_14282a9f0

// @f4 0x14282aa40
// BSLightingShaderMaterialSnow::ComputeCRC32   bslightingshadermaterial.cpp:3696
namespace f4m_14282aa50 {
struct Object_14282aa50 {
    char pad00[0xc0];
    char key[0x10];  // C0
};
uint32_t BSLightingShaderMaterialBase_ComputeCRC32(void* object);
void BSCRC32_GenerateCRC_2(uint32_t* result, const void* data, uint32_t size, uint32_t seed);

// Checksum of the 16-byte key at +0xc0, seeded with BSLightingShaderMaterialBase_ComputeCRC32's value.
uint32_t BSLightingShaderMaterialSnow_ComputeCRC32(Object_14282aa50* object)
{
    uint32_t result;
    BSCRC32_GenerateCRC_2(&result, object->key, 0x10, BSLightingShaderMaterialBase_ComputeCRC32(object));
    return result;
}
}   // namespace f4m_14282aa50

// @f4 0x14282aa80
// BSLightingShaderMaterialSnow::GetFeature   bslightingshadermaterial.cpp:3704
namespace f4m_14282aa90 {
int BSLightingShaderMaterialSnow_GetFeature(void* self) { return 14; }
}   // namespace f4m_14282aa90

// @f4 0x14282aa90
// BSLightingShaderMaterialSnow::SaveBinary   bslightingshadermaterial.cpp:3714
namespace f4m_14282aaa0 {
struct NiStream;

struct SnowColor {
    float red;
    float green;
    float blue;
};

// src: RTTI and SaveBinary symbol
class BSLightingShaderMaterial {
public:
    void SaveBinary(NiStream* stream);
    char base[0xc0];
};

struct SnowMaterial : BSLightingShaderMaterial {
    SnowColor tint;
};

extern void NiColorA_SaveBinary(const SnowColor* color, NiStream* stream);

void BSLightingShaderMaterialSnow_SaveBinary(SnowMaterial* material, NiStream* stream)
{
    material->SaveBinary(stream);
    NiColorA_SaveBinary(&material->tint, stream);
}
}   // namespace f4m_14282aaa0

// @f4 0x14282aad0
// BSLightingShaderMaterialSnow::LoadBinary   bslightingshadermaterial.cpp:3725
namespace f4m_14282aae0 {
struct SnowMaterialStream_14282aae0;

struct SnowColor_14282aae0 {
    float red;
    float green;
    float blue;
    float alpha;
};

struct BSLightingShaderMaterialSnow {
    char unknown[0xc0];
    SnowColor_14282aae0 color;

    void BSLightingShaderMaterialSnow_LoadBinary(SnowMaterialStream_14282aae0* stream);
};

void BSLightingShaderMaterialBase_LoadBinary(BSLightingShaderMaterialSnow* material, SnowMaterialStream_14282aae0* stream);
void NiColorA_LoadBinary(SnowColor_14282aae0* color, SnowMaterialStream_14282aae0* stream);

void BSLightingShaderMaterialSnow::BSLightingShaderMaterialSnow_LoadBinary(SnowMaterialStream_14282aae0* stream)
{
    BSLightingShaderMaterialBase_LoadBinary(this, stream);
    NiColorA_LoadBinary(&color, stream);
}
}   // namespace f4m_14282aae0

// @f4 0x14282ab10
// BSLightingShaderMaterialMultiLayerParallax::BSLightingShaderMaterialMultiLayerParallax   bslightingshadermaterial.cpp:3822
namespace f4m_14282ab20 {
extern uint8_t DAT_1430965e8[];
extern uint64_t DAT_146541fc8;
extern uint64_t DAT_146541ff8;
void BSLightingShaderMaterialBase_ctor();

uint64_t * BSLightingShaderMaterialMultiLayerParallax_ctor(uint64_t *argument1)

{
  int64_t value1;
  
  BSLightingShaderMaterialBase_ctor();
  *argument1 = (uint64_t)DAT_1430965e8;
  argument1[0x18] = DAT_146541ff8;
  value1 = DAT_146541ff8;
  if (DAT_146541ff8 != 0) {
        _InterlockedIncrement((long *)((int *)(DAT_146541ff8 + 8)));
  }
  argument1[0x18] = value1;
  argument1[0x19] = DAT_146541fc8;
  value1 = DAT_146541fc8;
  if (DAT_146541fc8 != 0) {
        _InterlockedIncrement((long *)((int *)(DAT_146541fc8 + 8)));
  }
  argument1[0x19] = value1;
  argument1[0x1a] = DAT_146541ff8;
  value1 = DAT_146541ff8;
  if (DAT_146541ff8 != 0) {
        _InterlockedIncrement((long *)((int *)(DAT_146541ff8 + 8)));
  }
  argument1[0x1a] = value1;
  *(uint32_t *)(argument1 + 0x1b) = 0;
  *(uint32_t *)((int64_t)argument1 + 0xdc) = 0x3f800000;
  *(uint32_t *)(argument1 + 0x1c) = 0x3f800000;
  *(uint32_t *)((int64_t)argument1 + 0xe4) = 0x3f800000;
  *(uint32_t *)(argument1 + 0x1d) = 0x3f800000;
  return argument1;
}
}   // namespace f4m_14282ab20

// @f4 0x14282abe0
// BSLightingShaderMaterialMultiLayerParallax::~BSLightingShaderMaterialMultiLayerParallax   bslightingshadermaterial.cpp:3829
namespace f4m_14282abf0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// src: RTTI (??_7BSLightingShaderMaterialMultiLayerParallax@@6B@ at DAT_1430965e8, the vtable this teardown installs).
extern void* DAT_1430965e8;

// A BSLightingShaderMaterialMultiLayerParallax: the base material part (torn down by BSLightingShaderMaterialBase_dtor), then three
// counted texture pointers at +0xc0 to +0xd0.
struct MultiLayerParallaxMaterial : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0
	NiPointerAssign<NiRefObject> m_objectC8;  // c8
	NiPointerAssign<NiRefObject> m_objectD0;  // d0

	void BSLightingShaderMaterialMultiLayerParallax_dtor();
	void BSLightingShaderMaterialBase_dtor();
};

// The destructor written out: installs the class's vtable, sets the pointers at +0xc0, +0xc8, +0xd0 to null, runs
// the three pointers' destructors last to first, then the base part's teardown.
void MultiLayerParallaxMaterial::BSLightingShaderMaterialMultiLayerParallax_dtor()
{
	m_unk00 = &DAT_1430965e8;
	m_objectC0 = 0;
	m_objectC8 = 0;
	m_objectD0 = 0;
	m_objectD0.Release();
	m_objectC8.Release();
	m_objectC0.Release();
	BSLightingShaderMaterialBase_dtor();
}
}   // namespace f4m_14282abf0

// @f4 0x14282acc0
// BSLightingShaderMaterialMultiLayerParallax::Create   bslightingshadermaterial.cpp:3840
namespace f4m_14282acd0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLightingShaderMaterialMultiLayerParallax_ctor(void*);

void BSLightingShaderMaterialMultiLayerParallax_Create()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(DAT_1438cc980, 240, 0, 0);
    if (result != 0) {
        BSLightingShaderMaterialMultiLayerParallax_ctor(result);
    }
}
}   // namespace f4m_14282acd0

// @f4 0x14282ad20
// BSLightingShaderMaterialMultiLayerParallax::CopyMembers   bslightingshadermaterial.cpp:3850
namespace f4m_14282ad30 {
struct BSShaderMaterial;
struct BSLightingShaderMaterialMultiLayerParallax;

void BSLightingShaderMaterialBase_CopyMembers(BSLightingShaderMaterialMultiLayerParallax* apThis);

struct RefCounted
{
    virtual void Unknown() = 0;
    virtual void Release() = 0;
    long refCount;
};

struct BSShaderMaterial
{
    uint8_t pad0[0xc0];
    RefCounted* spTexture0;
    RefCounted* spTexture1;
    RefCounted* spTexture2;
    uint32_t valueD8;
    uint32_t valueDC;
    uint32_t valueE0;
    uint32_t valueE4;
    uint32_t valueE8;
};

struct BSLightingShaderMaterialMultiLayerParallax
{
    virtual void BSLightingShaderMaterialMultiLayerParallax_CopyMembers(const BSShaderMaterial* apSource);

    uint8_t pad8[0xb8];
    RefCounted* spTexture0;
    RefCounted* spTexture1;
    RefCounted* spTexture2;
    uint32_t valueD8;
    uint32_t valueDC;
    uint32_t valueE0;
    uint32_t valueE4;
    uint32_t valueE8;
};

static inline void AssignSmartPointer(RefCounted*& apDest, RefCounted* const& arSource)
{
    RefCounted* oldPtr = apDest;
    RefCounted* newPtr = arSource;

    if (oldPtr != newPtr)
    {
        if (newPtr != 0)
            _InterlockedIncrement(&newPtr->refCount);

        apDest = newPtr;

        if (oldPtr != 0)
        {
            long count0 = _InterlockedDecrement(&oldPtr->refCount);
            if (count0 == 0)
                oldPtr->Release();
        }
    }
}

void BSLightingShaderMaterialMultiLayerParallax::BSLightingShaderMaterialMultiLayerParallax_CopyMembers(const BSShaderMaterial* apSource)
{
    BSLightingShaderMaterialBase_CopyMembers(this);

    AssignSmartPointer(spTexture0, apSource->spTexture0);
    AssignSmartPointer(spTexture1, apSource->spTexture1);
    AssignSmartPointer(spTexture2, apSource->spTexture2);

    valueD8 = apSource->valueD8;
    valueDC = apSource->valueDC;
    valueE0 = apSource->valueE0;
    valueE4 = apSource->valueE4;
    valueE8 = apSource->valueE8;
}
}   // namespace f4m_14282ad30

// @f4 0x14282ae30
// BSLightingShaderMaterialMultiLayerParallax::ComputeCRC32   bslightingshadermaterial.cpp:3901
namespace f4m_14282ae40 {
// A multi-layer parallax material's CRC: the base material's, then the names of the texture set's height and
// environment textures (upper case), then the parallax values and the envmap scale.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (enumerator names)
enum TextureTypeEnum
{
    TEXTYPE_HEIGHT = 3,
    TEXTYPE_ENV = 4
};

enum ForceCaseMode
{
    FORCE_CASE_NONE = 0,
    FORCE_CASE_LOWER = 1,
    FORCE_CASE_UPPER = 2
};

// BSCRC32::GenerateCRC, the string and the data forms (src: PDB 1.10.155)
uint32_t BSCRC32_GenerateCRC(uint32_t& crc, const char* string, ForceCaseMode forceCase, uint32_t initialValue);
void BSCRC32_GenerateCRC_2(uint32_t& crc, const void* data, uint32_t byteCount, uint32_t initialValue);

// src: RTTI (BSTextureSet); slots 01-28 named by their offset, GetTextureFilename (29) from the PDB 1.10.155
class BSTextureSet
{
public:
    virtual ~BSTextureSet();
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
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual const char* GetTextureFilename(TextureTypeEnum type) const = 0;
};

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h); only the read is needed here.
template <class T>
class NiPointer
{
public:
    T* get() const
    {
        return _ptr;
    }

    T* _ptr;
};

// src: RTTI (BSLightingShaderMaterialBase); spTextureSet as F4SE 0.6.23 NiMaterials.h names it
class BSLightingShaderMaterialBase
{
public:
    // BSLightingShaderMaterialBase::ComputeCRC32 (src: PDB 1.10.155)
    uint32_t BSLightingShaderMaterialBase_ComputeCRC32(uint32_t unique, bool combining) const;

    uint8_t unknown000[0x78];
    NiPointer<BSTextureSet> spTextureSet;  // 78
    uint8_t unknown080[0x40];
};

// src: RTTI (BSLightingShaderMaterialMultiLayerParallax); the members as F4SE 0.6.23 NiMaterials.h names them
class BSLightingShaderMaterialMultiLayerParallax : public BSLightingShaderMaterialBase
{
public:
    uint32_t ComputeCRC32(uint32_t unique, bool combining) const;

    uint8_t unknown0C0[0x18];
    float fParallaxLayerThickness;    // D8
    float fParallaxRefractionScale;   // DC
    float fParallaxInnerLayerUScale;  // E0
    float fParallaxInnerLayerVScale;  // E4
    float fEnvmapScale;               // E8
};

// src: PDB 1.10.155 (function name)
uint32_t BSLightingShaderMaterialMultiLayerParallax::ComputeCRC32(uint32_t unique, bool combining) const
{
    uint32_t crc = BSLightingShaderMaterialBase::BSLightingShaderMaterialBase_ComputeCRC32(unique, combining);
    if (spTextureSet.get()) {
        BSCRC32_GenerateCRC(crc, spTextureSet.get()->GetTextureFilename(TEXTYPE_HEIGHT), FORCE_CASE_UPPER, crc);
        BSCRC32_GenerateCRC(crc, spTextureSet.get()->GetTextureFilename(TEXTYPE_ENV), FORCE_CASE_UPPER, crc);
    }

    struct Databuffer
    {
        float fParallaxLayerThickness;
        float fParallaxRefractionScale;
        float fParallaxInnerLayerUScale;
        float fParallaxInnerLayerVScale;
        float fEnvmapScale;
    };

    Databuffer db;
    db.fParallaxLayerThickness = fParallaxLayerThickness;
    db.fParallaxRefractionScale = fParallaxRefractionScale;
    db.fParallaxInnerLayerUScale = fParallaxInnerLayerUScale;
    db.fParallaxInnerLayerVScale = fParallaxInnerLayerVScale;
    db.fEnvmapScale = fEnvmapScale;

    uint32_t result;
    BSCRC32_GenerateCRC_2(result, &db, sizeof(db), crc);
    return result;
}
}   // namespace f4m_14282ae40

// @f4 0x14282af10
// BSLightingShaderMaterialMultiLayerParallax::ClearTextures   bslightingshadermaterial.cpp:3962
namespace f4m_14282af20 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

// A counted pointer with assignment from a raw pointer (the new object's count raised, the old one released).
template <class T>
class NiPointerAssign : public NiPointer<T>
{
public:
	NiPointerAssign& operator=(T* a_rhs)
	{
		if (this->m_object != a_rhs) {
			if (a_rhs) {
				_InterlockedIncrement(&a_rhs->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_rhs;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// A derived part with three counted pointers at +0xc0, +0xc8 and +0xd0; BSLightingShaderMaterialBase_ClearTextures resets the base part.
struct CountedResetC0D0B : CountedCopyBase
{
	NiPointerAssign<NiRefObject> m_objectC0;  // c0
	NiPointerAssign<NiRefObject> m_objectC8;  // c8
	NiPointerAssign<NiRefObject> m_objectD0;  // d0

	void BSLightingShaderMaterialBase_ClearTextures();
	void BSLightingShaderMaterialMultiLayerParallax_ClearTextures();
};

// Resets the base part through BSLightingShaderMaterialBase_ClearTextures, then sets each counted pointer at +0xc0, +0xc8, +0xd0 to null,
// releasing what it held (store before release).
void CountedResetC0D0B::BSLightingShaderMaterialMultiLayerParallax_ClearTextures()
{
	BSLightingShaderMaterialBase_ClearTextures();
	m_objectC0 = 0;
	m_objectC8 = 0;
	m_objectD0 = 0;
}
}   // namespace f4m_14282af20

// @f4 0x14282afa0
// BSLightingShaderMaterialMultiLayerParallax::GetTextures   bslightingshadermaterial.cpp:3977
namespace f4m_14282afb0 {
class NiSourceTexture;

// src: RTTI (.?AVBSLightingShaderMaterialBase@@); texture fields from GetTextures, names from the modding community
class BSLightingShaderMaterialBase {
public:
    virtual ~BSLightingShaderMaterialBase();

    uint32_t GetTextures(NiSourceTexture** textures)
    {
        uint32_t count = 0;
        if (diffuseTexture) {
            textures[count++] = diffuseTexture;
        }
        if (normalTexture) {
            textures[count++] = normalTexture;
        }
        if (rimSoftLightingTexture) {
            textures[count++] = rimSoftLightingTexture;
        }
        if (smoothnessSpecMaskTexture) {
            textures[count++] = smoothnessSpecMaskTexture;
        }
        return count;
    }

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiSourceTexture* diffuseTexture;             // 48
    NiSourceTexture* normalTexture;              // 50
    NiSourceTexture* rimSoftLightingTexture;     // 58
    NiSourceTexture* smoothnessSpecMaskTexture;  // 60
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
};

// src: RTTI (.?AVBSLightingShaderMaterialMultiLayerParallax@@)
class BSLightingShaderMaterialMultiLayerParallax : public BSLightingShaderMaterialBase {
public:
    NiSourceTexture* layer1Texture;  // C0
    NiSourceTexture* layer1NormalTexture;  // C8
    NiSourceTexture* layer2Texture;  // D0
};

// src: modding community (BSShaderMaterial::GetTextures, vtable slot 11) and RTTI. The base material's textures,
// then its three extra layer textures (reasoned names), each only when it is set; returns how many it wrote.
uint32_t GetTextures(BSLightingShaderMaterialMultiLayerParallax* material, NiSourceTexture** textures)
{
    uint32_t count = material->BSLightingShaderMaterialBase::GetTextures(textures);
    if (material->layer1Texture) {
        textures[count++] = material->layer1Texture;
    }
    if (material->layer1NormalTexture) {
        textures[count++] = material->layer1NormalTexture;
    }
    if (material->layer2Texture) {
        textures[count++] = material->layer2Texture;
    }
    return count;
}
}   // namespace f4m_14282afb0

// @f4 0x14282b040
// BSLightingShaderMaterialMultiLayerParallax::GetFeature   bslightingshadermaterial.cpp:3997
namespace f4m_14282b050 {
int BSLightingShaderMaterialMultiLayerParallax_GetFeature(void* self) { return 11; }
}   // namespace f4m_14282b050

// @f4 0x14282b050
// BSLightingShaderMaterialMultiLayerParallax::SaveBinary   bslightingshadermaterial.cpp:4007
namespace f4m_14282b060 {
// A stream of bytes the engine saves to.  src: modding community (NiBinaryStream)
class NiBinaryStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual size_t DoWrite(const void* buffer, size_t bytes);

    void Write(const void* buffer, size_t bytes) { position += DoWrite(buffer, bytes); }

    uint64_t position;
};

struct NiStream;

// Returns the binary stream a NiStream writes to.
inline NiBinaryStream* GetOutput(NiStream* stream) {
    return *reinterpret_cast<NiBinaryStream**>(reinterpret_cast<char*>(stream) + 0x3A0);
}

// The lighting material.  src: RTTI
class BSLightingShaderMaterial {
public:
    void SaveBinary(NiStream* stream);
};

// The multi-layer parallax lighting material.  src: RTTI
class BSLightingShaderMaterialMultiLayerParallax : public BSLightingShaderMaterial {
public:
    void SaveBinary(NiStream* stream);
    const float* Parallax() const { return reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0xD8); }
};

// Saves the base material, then the five parallax values.  src: modding community (NiObject::SaveBinary)
void BSLightingShaderMaterialMultiLayerParallax::SaveBinary(NiStream* stream) {
    BSLightingShaderMaterial::SaveBinary(stream);
    GetOutput(stream)->Write(Parallax() + 0, 4);
    GetOutput(stream)->Write(Parallax() + 1, 4);
    GetOutput(stream)->Write(Parallax() + 2, 4);
    GetOutput(stream)->Write(Parallax() + 3, 4);
    GetOutput(stream)->Write(Parallax() + 4, 4);
}
}   // namespace f4m_14282b060

// @f4 0x14282b130
// BSLightingShaderMaterialMultiLayerParallax::LoadBinary   bslightingshadermaterial.cpp:4022
namespace f4m_14282b140 {
uint64_t BSLightingShaderMaterialBase_LoadBinary();
class DispatchInterface14282b140_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface14282b140_55 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface14282b140_76 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface14282b140_97 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface14282b140_be {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t BSLightingShaderMaterialMultiLayerParallax_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    BSLightingShaderMaterialBase_LoadBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface14282b140_34*>(value2)->Invoke(arg1 + 0xd8, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface14282b140_55*>(value6)->Invoke(arg1 + 0xdc, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface14282b140_76*>(value10)->Invoke(arg1 + 0xe0, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult4);
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface14282b140_97*>(value14)->Invoke(arg1 + 0xe4, 4);
    *reinterpret_cast<uint64_t*>(value14 + 0x8) = (*reinterpret_cast<const uint64_t*>(value14 + 0x8) + callResult5);
    const uint32_t value18 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    if (!(value18 <= 0x4a)) {
        const uint64_t value19 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
        const uint64_t value20 = *reinterpret_cast<const uint64_t*>(value19);
        const uint64_t callResult6 = reinterpret_cast<DispatchInterface14282b140_be*>(value19)->Invoke(arg1 + 0xe8, 4);
        *reinterpret_cast<uint64_t*>(value19 + 0x8) = (*reinterpret_cast<const uint64_t*>(value19 + 0x8) + callResult6);
        return callResult6;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0xe8) = 0;
    return callResult5;
}
}   // namespace f4m_14282b140

// @f4 0x14282b230
// BSLightingShaderMaterialMultiLayerParallax::OnPrefetchTextures   bslightingshadermaterial.cpp:3929
namespace f4m_14282b240 {
extern uint8_t DAT_1430967d8[]; // the layer texture slots
extern uint8_t ctextures_7[]; // the parallax texture slots

void BSTextureSet_AttemptPrefetch(void* textures, void* source, void* slots, uint32_t count, uint32_t flags);

// src: RTTI
class BSLightingShaderMaterialMultiLayerParallax
{
public:
    void BSLightingShaderMaterialMultiLayerParallax_OnPrefetchTextures(void* source, void* textures);
};

// Virtual slot 14: fills the five layer slots and the two parallax slots from the source.
void BSLightingShaderMaterialMultiLayerParallax::BSLightingShaderMaterialMultiLayerParallax_OnPrefetchTextures(void* source, void* textures)
{
    BSTextureSet_AttemptPrefetch(textures, source, DAT_1430967d8, 5, 0);
    BSTextureSet_AttemptPrefetch(textures, source, ctextures_7, 2, 0);
}
}   // namespace f4m_14282b240

// @f4 0x14282b290
// BSLightingShaderMaterialMultiLayerParallax::OnLoadTextureSet   bslightingshadermaterial.cpp:3942
namespace f4m_14282b2a0 {
struct NiTexture;
struct BSTextureSet;
struct BSLightingShaderMaterialMultiLayerParallax;

void BSLightingShaderMaterialBase_LoadBaseTextures(BSLightingShaderMaterialMultiLayerParallax* material, BSTextureSet* textureSet);

// Counted texture pointer (NiPointer<NiTexture>).
struct TexturePointer
{
    NiTexture* texture;
};

// Set of texture paths a material loads from.
struct BSTextureSet
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void LoadTexture(uint32_t index, TexturePointer& texture, bool srgb);  // slot 43
};

// Multi-layer parallax lighting material.
struct BSLightingShaderMaterialMultiLayerParallax
{
    uint8_t pad00[0xc0];
    TexturePointer layerTexture;     // 0xc0 (texture set slot 6)
    TexturePointer envMaskTexture;   // 0xc8 (texture set slot 4)

    void BSLightingShaderMaterialMultiLayerParallax_OnLoadTextureSet(BSTextureSet* textureSet);
};

// Loads the base textures, then the layer (slot 6) and environment mask (slot 4) textures.
void BSLightingShaderMaterialMultiLayerParallax::BSLightingShaderMaterialMultiLayerParallax_OnLoadTextureSet(BSTextureSet* textureSet)
{
    BSLightingShaderMaterialBase_LoadBaseTextures(this, textureSet);
    textureSet->LoadTexture(6, layerTexture, true);
    textureSet->LoadTexture(4, envMaskTexture, true);
}
}   // namespace f4m_14282b2a0

// @f4 0x14282b2f0
// BSLightingShaderMaterialMultiLayerParallax::OnLoadTextureSet   bslightingshadermaterial.cpp:3952
namespace f4m_14282b300 {
// src: reasoned layout from this function: the texture set (texture paths at +0x20 and +0x30)
struct MultiLayerTextureSet {
    uint8_t unk00[0x20];
    uint8_t texture4[0x10];  // 20
    uint8_t texture6[0x10];  // 30
};

class NiTexture;

// src: reasoned layout: the loader the material gets its textures from (slot 42 loads one)
class MultiLayerTextureLoader {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void LoadTexture(const void* path, int index, NiTexture** texture, bool unk);  // slot 42
};

// src: RTTI (.?AVBSLightingShaderMaterialMultiLayerParallax@@, a BSLightingShaderMaterialBase); fields from this function
struct MultiLayerParallaxMaterialView {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    NiTexture* unkC0;              // C0 (texture set slot 6)
    NiTexture* unkC8;              // C8 (texture set slot 4)
};

void BSLightingShaderMaterialBase_LoadBaseTextures_2(MultiLayerParallaxMaterialView* material, MultiLayerTextureLoader* loader, MultiLayerTextureSet* textures);  // the base material's version

// src: RTTI (slot 15 of BSLightingShaderMaterialMultiLayerParallax's vtable); the function's name is not known. Loads
// the base material's textures, then the two extra ones (set slots 6 and 4).
void BSLightingShaderMaterialMultiLayerParallax_OnLoadTextureSet_2(MultiLayerParallaxMaterialView* material, MultiLayerTextureLoader* loader, MultiLayerTextureSet* textures)
{
    BSLightingShaderMaterialBase_LoadBaseTextures_2(material, loader, textures);
    loader->LoadTexture(textures->texture6, 6, &material->unkC0, true);
    loader->LoadTexture(textures->texture4, 4, &material->unkC8, true);
}
}   // namespace f4m_14282b300

// @f4 0x14282b380
// <lambda_a0c30ccb32627e5b15659e18703fd6de>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14282b390 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a0c30ccb_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14282b390

// @f4 0x14282b400
// <lambda_f565485964f39554d9cc514a873ae33b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14282b410 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f5654859_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14282b410

// @f4 0x14282b490
// <lambda_fc2d478852732213a489f7017b19af8c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14282b4a0 {
extern void* DAT_1458d0800;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_fc2d4788_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force(DAT_1458d0800, item);
    return true;
}
}   // namespace f4m_14282b4a0

// @f4 0x14282b4b0
// <lambda_fc2d478852732213a489f7017b19af8c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14282b4c0 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_fc2d4788(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_14282b4c0

// @f4 0x14282b500
// <lambda_f5c7006099f0ec37a21f0b93ef3b7d66>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14282b510 {
extern void* DAT_1458cf070;

void BSResource_EntryDB_Force_2(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_f5c70060_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, item);
    return true;
}
}   // namespace f4m_14282b510

// @f4 0x14282b520
// <lambda_f5c7006099f0ec37a21f0b93ef3b7d66>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14282b530 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458cf070;

void BSResource_EntryDB_Force_2(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_f5c70060(void* item)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, item);
    return true;
}
}   // namespace f4m_14282b530

// @f4 0x14282b550
// BSCRC32::CRC<`BSLightingShaderMaterialBase::ComputeCRC32'::`2'::Databuffer>   bscrc32.h:107
namespace f4m_14282b560 {
void BSCRC32_GenerateCRC_2(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x4C-byte object, continuing from seed.
uint32_t BSCRC32_CRC(const void* object, uint32_t seed)
{
    uint32_t result;
    BSCRC32_GenerateCRC_2(&result, object, 0x4C, seed);
    return result;
}
}   // namespace f4m_14282b560

// @f4 0x14282b580
// BSCRC32::CRC<`BSLightingShaderMaterialBase::ComputeCRC32'::`2'::Databuffer,BSIntToType<76> >   bscrc32.h:71
namespace f4m_14282b590 {
void BSCRC32_GenerateCRC_2(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x4C-byte object, continuing from seed.
uint32_t BSCRC32_CRC_2(const void* object, uint32_t seed, void* unused)
{
    uint32_t result;
    BSCRC32_GenerateCRC_2(&result, object, 0x4C, seed);
    return result;
}
}   // namespace f4m_14282b590

// @f4 0x14282b5b0
// BSCRC32::CRC<`BSLightingShaderMaterialEye::ComputeCRC32'::`2'::Databuffer>   bscrc32.h:107
namespace f4m_14282b5c0 {
void BSCRC32_GenerateCRC_2(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x1C-byte object, continuing from seed.
uint32_t BSCRC32_CRC_3(const void* object, uint32_t seed)
{
    uint32_t result;
    BSCRC32_GenerateCRC_2(&result, object, 0x1C, seed);
    return result;
}
}   // namespace f4m_14282b5c0

// @f4 0x14282b5e0
// BSCRC32::CRC<`BSLightingShaderMaterialEye::ComputeCRC32'::`2'::Databuffer,BSIntToType<28> >   bscrc32.h:71
namespace f4m_14282b5f0 {
void BSCRC32_GenerateCRC_2(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x1C-byte object, continuing from seed.
uint32_t BSCRC32_CRC_4(const void* object, uint32_t seed, void* unused)
{
    uint32_t result;
    BSCRC32_GenerateCRC_2(&result, object, 0x1C, seed);
    return result;
}
}   // namespace f4m_14282b5f0

// @f4 0x14282b610
// BSCRC32::CRC<`BSLightingShaderMaterialMultiLayerParallax::ComputeCRC32'::`2'::Databuffer>   bscrc32.h:107
namespace f4m_14282b620 {
void BSCRC32_GenerateCRC_2(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x14-byte object, continuing from seed.
uint32_t BSCRC32_CRC_5(const void* object, uint32_t seed)
{
    uint32_t result;
    BSCRC32_GenerateCRC_2(&result, object, 0x14, seed);
    return result;
}
}   // namespace f4m_14282b620

// @f4 0x14282b640
// BSCRC32::CRC<`BSLightingShaderMaterialMultiLayerParallax::ComputeCRC32'::`2'::Databuffer,BSIntToType<20> >   bscrc32.h:71
namespace f4m_14282b650 {
void BSCRC32_GenerateCRC_2(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x14-byte object, continuing from seed.
uint32_t BSCRC32_CRC_6(const void* object, uint32_t seed, void* unused)
{
    uint32_t result;
    BSCRC32_GenerateCRC_2(&result, object, 0x14, seed);
    return result;
}
}   // namespace f4m_14282b650

// @f4 0x14282b670
// BSCRC32::CRC<`BSLightingShaderMaterialParallaxOcc::ComputeCRC32'::`2'::Databuffer>   bscrc32.h:107
namespace f4m_14282b680 {
extern "C" {
void BSCRC32_GenerateCRC_4(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_7: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_7(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_4(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_14282b680

// @f4 0x14282b690
// BSCRC32::CRC<`BSLightingShaderMaterialParallaxOcc::ComputeCRC32'::`2'::Databuffer>   bscrc32.h:96
namespace f4m_14282b6a0 {
void BSCRC32_GenerateCRC_4(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_8(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_4(&value, *source, scale);
    return value;
}
}   // namespace f4m_14282b6a0

// @f4 0x14282b6b0
// BSCRC32::CRC<NiColor>   bscrc32.h:107
namespace f4m_14282b6c0 {
void BSCRC32_GenerateCRC_2(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0xC-byte object, continuing from seed.
uint32_t BSCRC32_CRC_9(const void* object, uint32_t seed)
{
    uint32_t result;
    BSCRC32_GenerateCRC_2(&result, object, 0xC, seed);
    return result;
}
}   // namespace f4m_14282b6c0

// @f4 0x14282b6e0
// BSCRC32::CRC<NiColor,BSIntToType<12> >   bscrc32.h:71
namespace f4m_14282b6f0 {
void BSCRC32_GenerateCRC_2(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0xC-byte object, continuing from seed.
uint32_t BSCRC32_CRC_10(const void* object, uint32_t seed, void* unused)
{
    uint32_t result;
    BSCRC32_GenerateCRC_2(&result, object, 0xC, seed);
    return result;
}
}   // namespace f4m_14282b6f0

// @f4 0x14282b710
// BSCRC32::CRC<NiColorA>   bscrc32.h:107
namespace f4m_14282b720 {
void BSCRC32_GenerateCRC_2(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x10-byte object, continuing from seed.
uint32_t BSCRC32_CRC_11(const void* object, uint32_t seed)
{
    uint32_t result;
    BSCRC32_GenerateCRC_2(&result, object, 0x10, seed);
    return result;
}
}   // namespace f4m_14282b720

// @f4 0x14282b740
// BSCRC32::CRC<NiColorA,BSIntToType<16> >   bscrc32.h:71
namespace f4m_14282b750 {
void BSCRC32_GenerateCRC_2(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x10-byte object, continuing from seed.
uint32_t BSCRC32_CRC_12(const void* object, uint32_t seed, void* unused)
{
    uint32_t result;
    BSCRC32_GenerateCRC_2(&result, object, 0x10, seed);
    return result;
}
}   // namespace f4m_14282b750

// @f4 0x14282b770
// NiBinaryStreamLoad<enum BSGraphics::TextureAddressMode>   nibinaryloadsave.h:36
namespace f4m_14282b780 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(uint64_t value, uint64_t count);
    uint64_t total;
};

void NiBinaryStreamLoad_f(Object* object, uint64_t value, uint32_t count)
{
    object->total += object->unknown028(value, (uint64_t)count << 2);
}
}   // namespace f4m_14282b780

// @f4 0x14282b790
// NiBinaryStreamSave<enum BSGraphics::TextureAddressMode>   nibinaryloadsave.h:92
namespace f4m_14282b7a0 {
// The same machine code as NiBinaryStreamSave<uint>(NiBinaryStream&,uint*,uint) (0x140541140); the declarations below are named after that copy's types.

// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
void NiBinaryStreamSave_f(NiBinaryStream& stream, uint32_t* values, uint32_t count)
{
    uint32_t elementSize = sizeof(uint32_t);
    stream.Write(values, count * elementSize);
}
}   // namespace f4m_14282b7a0

// @f4 0x14282b7c0
// NiStreamLoadBinary<enum BSGraphics::TextureAddressMode>   nistream.inl:22
namespace f4m_14282b7d0 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiStreamLoadBinary_f(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}
}   // namespace f4m_14282b7d0

// @f4 0x14282b7f0
// NiStreamSaveBinary<enum BSGraphics::TextureAddressMode>   nistream.inl:48
namespace f4m_14282b800 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(void* context, int count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x3a0];
    VirtualObject* unknown3a0;
};

void NiStreamSaveBinary_f(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace f4m_14282b800

// @f4 0x14282b860
// NiPointer<BSTextureSet>::operator=   nismartpointer.h:143
namespace f4m_14282b870 {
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
}   // namespace f4m_14282b870

// @f4 0x14282b8b0
// BSLightingShaderMaterialBase::`scalar deleting destructor'
namespace f4m_14282b8c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLightingShaderMaterialBase_dtor(void*, int);

void* BSLightingShaderMaterialBase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSLightingShaderMaterialBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14282b8c0

// @f4 0x14282b910
// BSLightingShaderMaterialDismemberment::`scalar deleting destructor'
namespace f4m_14282b920 {
struct TriggerEnterEventSink;

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern "C" {
extern const void* const DAT_143096188[];
}

struct RefCountedHandle_14282b920
{
    virtual void unk00();
    virtual void unk08();
    long refCount;
};

struct ShaderMaterial_14282b920
{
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
    uint64_t unk80;                         
    uint64_t unk88;                         
    uint64_t unk90;                         
    uint64_t unk98;                         
    uint64_t unkA0;                         
    uint64_t unkA8;                         
    uint64_t unkB0;                         
    uint64_t unkB8;                         
    RefCountedHandle_14282b920* handle;     
};

void BSLightingShaderMaterialBase_dtor(ShaderMaterial_14282b920* object);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t*,TriggerEnterEventSink*,int);

void* BSLightingShaderMaterialDismemberment_scalar_deleting_destructor(ShaderMaterial_14282b920* object, uint32_t flags)
{
    object->vtable = DAT_143096188;

    RefCountedHandle_14282b920* handle = object->handle;
    if (handle) {
        object->handle = 0;
        long count0 = _InterlockedDecrement(&handle->refCount);
        if (count0 == 0)
            handle->unk08();
    }

    handle = object->handle;
    if (handle) {
        if (_InterlockedDecrement(&handle->refCount) == 0)
            handle->unk08();
    }

    BSLightingShaderMaterialBase_dtor(object);

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, (TriggerEnterEventSink*)object, 0);
    }

    return object;
}
}   // namespace f4m_14282b920

// @f4 0x14282b9c0
// BSLightingShaderMaterialEnvmap::`scalar deleting destructor'
namespace f4m_14282b9d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLightingShaderMaterialEnvmap_dtor(void*, int);

void* BSLightingShaderMaterialEnvmap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSLightingShaderMaterialEnvmap_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14282b9d0

// @f4 0x14282ba20
// BSLightingShaderMaterialEye::`scalar deleting destructor'
namespace f4m_14282ba30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLightingShaderMaterialEye_dtor(void*, int);

void* BSLightingShaderMaterialEye_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSLightingShaderMaterialEye_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14282ba30

// @f4 0x14282ba80
// BSLightingShaderMaterialFace::`scalar deleting destructor'
namespace f4m_14282ba90 {
struct ShaderMaterial_14282b920;
struct TriggerEnterEventSink;

extern const void* const DAT_143096228[];
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct RefCountedHandle_14282ba90
{
    virtual void unk00();
    virtual void unk08();

    long refCount;              
};

struct MaterialFace_14282ba90
{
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
    uint64_t unk80;             
    uint64_t unk88;             
    uint64_t unk90;             
    uint64_t unk98;             
    uint64_t unkA0;             
    uint64_t unkA8;             
    uint64_t unkB0;             
    uint64_t unkB8;             
    RefCountedHandle_14282ba90* unkC0; 
};
void BSLightingShaderMaterialBase_dtor(ShaderMaterial_14282b920*);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t*,TriggerEnterEventSink*,int);

void* BSLightingShaderMaterialFace_scalar_deleting_destructor(MaterialFace_14282ba90* object, uint32_t flags)
{
    object->vtable = DAT_143096228;

    RefCountedHandle_14282ba90* handle = object->unkC0;
    if (handle) {
        object->unkC0 = 0;
        long count0 = _InterlockedDecrement(&handle->refCount);
        if (count0 == 0)
            handle->unk08();
    }

    handle = object->unkC0;
    if (handle) {
        if (_InterlockedDecrement(&handle->refCount) == 0)
            handle->unk08();
    }

    BSLightingShaderMaterialBase_dtor((ShaderMaterial_14282b920*)object);

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, (TriggerEnterEventSink*)object, 0);
    }

    return object;
}
}   // namespace f4m_14282ba90

// @f4 0x14282bb30
// BSLightingShaderMaterialGlowmap::`scalar deleting destructor'
namespace f4m_14282bb40 {
struct ShaderMaterial_14282b920;
struct TriggerEnterEventSink;

extern const void* const DAT_143095fa8[];
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct RefCountedHandle_14282bb40
{
    virtual void unk00();
    virtual void unk08();

    long refCount;                       
};

struct MaterialObject_14282bb40
{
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
    uint64_t unk80;                      
    uint64_t unk88;                      
    uint64_t unk90;                      
    uint64_t unk98;                      
    uint64_t unkA0;                      
    uint64_t unkA8;                      
    uint64_t unkB0;                      
    uint64_t unkB8;                      
    RefCountedHandle_14282bb40* unkC0;   
};
void BSLightingShaderMaterialBase_dtor(ShaderMaterial_14282b920*);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t*,TriggerEnterEventSink*,int);

void* BSLightingShaderMaterialGlowmap_scalar_deleting_destructor(MaterialObject_14282bb40* object, uint32_t flags)
{
    object->vtable = DAT_143095fa8;

    RefCountedHandle_14282bb40* first = object->unkC0;
    if (first)
    {
        object->unkC0 = 0;
        long count0 = _InterlockedDecrement(&first->refCount);
        if (count0 == 0)
            first->unk08();
    }

    RefCountedHandle_14282bb40* second = object->unkC0;
    if (second)
    {
        if (_InterlockedDecrement(&second->refCount) == 0)
            second->unk08();
    }

    BSLightingShaderMaterialBase_dtor((ShaderMaterial_14282b920*)object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, (TriggerEnterEventSink*)object, 0);
    }
    return object;
}
}   // namespace f4m_14282bb40

// @f4 0x14282bbe0
// BSLightingShaderMaterialHairTint::`scalar deleting destructor'
namespace f4m_14282bbf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLightingShaderMaterialBase_dtor(void*, int);

void* BSLightingShaderMaterialHairTint_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSLightingShaderMaterialBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14282bbf0

// @f4 0x14282bc40
// BSLightingShaderMaterialLODLandscape::`scalar deleting destructor'
namespace f4m_14282bc50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLightingShaderMaterialLODLandscape_dtor(void*, int);

void* BSLightingShaderMaterialLODLandscape_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSLightingShaderMaterialLODLandscape_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14282bc50

// @f4 0x14282bca0
// BSLightingShaderMaterialLandscape::`scalar deleting destructor'
namespace f4m_14282bcb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLightingShaderMaterialLandscape_dtor(void*, int);

void* BSLightingShaderMaterialLandscape_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSLightingShaderMaterialLandscape_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14282bcb0

// @f4 0x14282bd00
// BSLightingShaderMaterialMultiLayerParallax::`scalar deleting destructor'
namespace f4m_14282bd10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLightingShaderMaterialMultiLayerParallax_dtor(void*, int);

void* BSLightingShaderMaterialMultiLayerParallax_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSLightingShaderMaterialMultiLayerParallax_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14282bd10

// @f4 0x14282bd60
// BSLightingShaderMaterialParallax::`scalar deleting destructor'
namespace f4m_14282bd70 {
struct ShaderMaterial_14282b920;
struct TriggerEnterEventSink;

extern const void* const DAT_143096048[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct RefCountedHandle_14282bd70
{
    virtual void unk00();
    virtual void unk08();

    long refCount;              
};

struct ShaderMaterial_14282bd70
{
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
    uint64_t unk80;             
    uint64_t unk88;             
    uint64_t unk90;             
    uint64_t unk98;             
    uint64_t unkA0;             
    uint64_t unkA8;             
    uint64_t unkB0;             
    uint64_t unkB8;             
    RefCountedHandle_14282bd70* unkC0; 
};
void BSLightingShaderMaterialBase_dtor(ShaderMaterial_14282b920*);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t*,TriggerEnterEventSink*,int);

void* BSLightingShaderMaterialParallax_scalar_deleting_destructor(ShaderMaterial_14282bd70* object, uint32_t flags)
{
    object->vtable = DAT_143096048;

    RefCountedHandle_14282bd70* handle = object->unkC0;
    if (handle != 0) {
        object->unkC0 = 0;
        long count0 = _InterlockedDecrement(&handle->refCount);
        if (count0 == 0)
            handle->unk08();
    }

    handle = object->unkC0;
    if (handle != 0) {
        if (_InterlockedDecrement(&handle->refCount) == 0)
            handle->unk08();
    }

    BSLightingShaderMaterialBase_dtor((ShaderMaterial_14282b920*)object);

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, (TriggerEnterEventSink*)object, 0);
    }

    return object;
}
}   // namespace f4m_14282bd70

// @f4 0x14282be10
// BSLightingShaderMaterialParallaxOcc::`scalar deleting destructor'
namespace f4m_14282be20 {
struct ShaderMaterial_14282b920;
struct TriggerEnterEventSink;

extern "C" const void* const DAT_1430960e8[];
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct RefCountedHandle_14282be20
{
    virtual void unk00();
    virtual void unk08();

    long refCount;                                    
};

struct Object_14282be20
{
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
    uint64_t unk80;                                   
    uint64_t unk88;                                   
    uint64_t unk90;                                   
    uint64_t unk98;                                   
    uint64_t unkA0;                                   
    uint64_t unkA8;                                   
    uint64_t unkB0;                                   
    uint64_t unkB8;                                   
    RefCountedHandle_14282be20* unkC0;                
};
void BSLightingShaderMaterialBase_dtor(ShaderMaterial_14282b920*);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t*,TriggerEnterEventSink*,int);

void* BSLightingShaderMaterialParallaxOcc_scalar_deleting_destructor(Object_14282be20* object, uint32_t flags)
{
    object->vtable = DAT_1430960e8;

    RefCountedHandle_14282be20* previous = object->unkC0;
    if (previous) {
        object->unkC0 = 0;
        long count0 = _InterlockedDecrement(&previous->refCount);
        if (count0 == 0)
            previous->unk08();
    }

    RefCountedHandle_14282be20* current = object->unkC0;
    if (current) {
        if (_InterlockedDecrement(&current->refCount) == 0)
            current->unk08();
    }

    BSLightingShaderMaterialBase_dtor((ShaderMaterial_14282b920*)object);

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, (TriggerEnterEventSink*)object, 0);
    }

    return object;
}
}   // namespace f4m_14282be20

// @f4 0x14282bec0
// BSLightingShaderMaterialSkinTint::`scalar deleting destructor'
namespace f4m_14282bed0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BSLightingShaderMaterialBase_dtor(void* object);

// src: RTTI (BSLightingShaderMaterialSkinTint, vtable slot 0 is its scalar deleting destructor)
class BSLightingShaderMaterialSkinTint
{
public:
	virtual ~BSLightingShaderMaterialSkinTint() { BSLightingShaderMaterialBase_dtor(this); }

	void* BSLightingShaderMaterialSkinTint_scalar_deleting_destructor(unsigned int flags);
};

void* BSLightingShaderMaterialSkinTint::BSLightingShaderMaterialSkinTint_scalar_deleting_destructor(unsigned int flags)
{
	this->BSLightingShaderMaterialSkinTint::~BSLightingShaderMaterialSkinTint();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14282bed0

// @f4 0x14282bf20
// BSLightingShaderMaterialSnow::`scalar deleting destructor'
namespace f4m_14282bf30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLightingShaderMaterialBase_dtor(void*, int);

void* BSLightingShaderMaterialSnow_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSLightingShaderMaterialBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14282bf30

// @f4 0x14282bfd0
// BSLightingShaderMaterialEnvmap::IsLightingShaderMaterialEnvmap   bslightingshadermaterial.h:282
namespace f4m_14282bfe0 {
void* BSLightingShaderMaterialEnvmap_IsLightingShaderMaterialEnvmap(void* self) {
    return self;
}
}   // namespace f4m_14282bfe0

// @f4 0x14282bfe0
// BSLightingShaderMaterialBase::LoadBaseTextures   bslightingshadermaterial.cpp:664
namespace f4m_14282bff0 {
typedef uint64_t (*MemberCallback14282bff0_24)(uint64_t, uint32_t, uint64_t, uint8_t);
typedef uint64_t (*MemberCallback14282bff0_3b)(uint64_t, uint32_t, uint64_t, uint32_t);
typedef uint64_t (*MemberCallback14282bff0_52)(uint64_t, uint32_t, uint64_t, uint32_t);
typedef uint64_t (*MemberCallback14282bff0_69)(uint64_t, uint32_t, uint64_t, uint32_t);
typedef uint64_t (*MemberCallback14282bff0_81)(uint64_t, uint32_t, uint64_t, uint8_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface14282bff0_bb {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t DAT_146541ff8;
extern uint64_t DAT_146541fb0;

void BSLightingShaderMaterialBase_LoadBaseTextures(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg2);
    (*reinterpret_cast<const MemberCallback14282bff0_24*>(value151 + 0x158))(arg2, 0, arg1 + 0x48, 1);
    const uint64_t value421 = *reinterpret_cast<const uint64_t*>(arg2);
    (*reinterpret_cast<const MemberCallback14282bff0_3b*>(value421 + 0x158))(arg2, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1), arg1 + 0x50, 0);
    const uint64_t value651 = *reinterpret_cast<const uint64_t*>(arg2);
    (*reinterpret_cast<const MemberCallback14282bff0_52*>(value651 + 0x158))(arg2, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x2), arg1 + 0x58, 0);
    const uint64_t value881 = *reinterpret_cast<const uint64_t*>(arg2);
    (*reinterpret_cast<const MemberCallback14282bff0_69*>(value881 + 0x158))(arg2, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x7), arg1 + 0x60, 0);
    const uint64_t value1111 = *reinterpret_cast<const uint64_t*>(arg2);
    (*reinterpret_cast<const MemberCallback14282bff0_81*>(value1111 + 0x158))(arg2, 3, arg1 + 0x68, 1);
    const uint64_t value1351 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    const uint64_t value1391 = DAT_146541ff8;
    if (!(value1351 != value1391)) {
        const uint64_t value1481 = DAT_146541fb0;
        if (!(value1351 == value1481)) {
            if (!(value1481 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value1481)->value);
            }
            *reinterpret_cast<uint64_t*>(arg1 + 0x60) = value1481;
            if (!(value1351 == 0)) {
                const uint32_t atomicValue1781 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value1351)->value));
                if (!(atomicValue1781 != 0)) {
                    const uint64_t value1841 = *reinterpret_cast<const uint64_t*>(value1351);
                    reinterpret_cast<DispatchInterface14282bff0_bb*>(value1351)->Invoke();
                }
            }
        }
    }
}
}   // namespace f4m_14282bff0

// @f4 0x14282c0b0
// BSLightingShaderMaterialBase::LoadBaseTextures   bslightingshadermaterial.cpp:682
namespace f4m_14282c0c0 {
typedef uint64_t (*MemberCallback14282c0c0_33)(uint64_t, uint64_t, uint32_t, uint64_t, uint8_t);
typedef uint64_t (*MemberCallback14282c0c0_52)(uint64_t, uint64_t, uint32_t, uint64_t, uint8_t);
typedef uint64_t (*MemberCallback14282c0c0_71)(uint64_t, uint64_t, uint32_t, uint64_t, uint8_t);
typedef uint64_t (*MemberCallback14282c0c0_90)(uint64_t, uint64_t, uint32_t, uint64_t, uint8_t);
typedef uint64_t (*MemberCallback14282c0c0_af)(uint64_t, uint64_t, uint32_t, uint64_t, uint8_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface14282c0c0_e9 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t DAT_146541ff8;
extern uint64_t DAT_146541fb0;

void BSLightingShaderMaterialBase_LoadBaseTextures_2(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg2);
    (*reinterpret_cast<const MemberCallback14282c0c0_33*>(value211 + 0x150))(arg2, arg3, 0, arg1 + 0x48, 1);
    const uint64_t value571 = *reinterpret_cast<const uint64_t*>(arg2);
    (*reinterpret_cast<const MemberCallback14282c0c0_52*>(value571 + 0x150))(arg2, arg3 + 0x8, 1, arg1 + 0x50, 0);
    const uint64_t value881 = *reinterpret_cast<const uint64_t*>(arg2);
    (*reinterpret_cast<const MemberCallback14282c0c0_71*>(value881 + 0x150))(arg2, arg3 + 0x10, 2, arg1 + 0x58, 0);
    const uint64_t value1191 = *reinterpret_cast<const uint64_t*>(arg2);
    (*reinterpret_cast<const MemberCallback14282c0c0_90*>(value1191 + 0x150))(arg2, arg3 + 0x38, 7, arg1 + 0x60, 0);
    const uint64_t value1501 = *reinterpret_cast<const uint64_t*>(arg2);
    (*reinterpret_cast<const MemberCallback14282c0c0_af*>(value1501 + 0x150))(arg2, arg3 + 0x18, 3, arg1 + 0x68, 1);
    const uint64_t value1811 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    const uint64_t value1851 = DAT_146541ff8;
    if (!(value1811 != value1851)) {
        const uint64_t value1941 = DAT_146541fb0;
        if (!(value1811 == value1941)) {
            if (!(value1941 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value1941)->value);
            }
            *reinterpret_cast<uint64_t*>(arg1 + 0x60) = value1941;
            if (!(value1811 == 0)) {
                const uint32_t atomicValue2241 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value1811)->value));
                if (!(atomicValue2241 != 0)) {
                    const uint64_t value2301 = *reinterpret_cast<const uint64_t*>(value1811);
                    reinterpret_cast<DispatchInterface14282c0c0_e9*>(value1811)->Invoke();
                }
            }
        }
    }
}
}   // namespace f4m_14282c0c0

// @f4 0x14282c1c0
// BSLightingShaderMaterialBase::PrefetchBaseTextures   bslightingshadermaterial.cpp:729
namespace f4m_14282c1d0 {
extern char DAT_1430967d8[];
void* BSTextureSet_AttemptPrefetch(void* a, void* b, void* table, uint32_t count, uint32_t flags);

// Calls BSTextureSet_AttemptPrefetch for the third argument with the 5-entry table at 0x1430967d8.
void* BSLightingShaderMaterialBase_PrefetchBaseTextures(void* unused1, void* b, void* a)
{
    return BSTextureSet_AttemptPrefetch(a, b, DAT_1430967d8, 5, 0);
}
}   // namespace f4m_14282c1d0

// @f4 0x142b4b870
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142b4b880 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142b4b880

// @f4 0x142b4b880
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b4b890 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142b4b890

// @f4 0x142c091a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142c091b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142c091b0

// @f4 0x142c091b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142c091c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142c091c0
