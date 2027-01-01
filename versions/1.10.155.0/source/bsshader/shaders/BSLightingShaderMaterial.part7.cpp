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
