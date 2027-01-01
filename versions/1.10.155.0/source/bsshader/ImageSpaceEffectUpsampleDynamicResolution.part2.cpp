#include "f4_common.h"


// @f4 0x1428d8e40
// ImageSpaceEffectUpsampleDynamicResolution::Setup   imagespaceeffectupsampledynamicresolution.cpp:30
namespace f4m_1428d8e50 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Gamebryo's NiTArray (vtable, base, max, size, used count, grow-by).  src: PC_PDB_2019 (class name)
template <class T>
class NiTPrimitiveArray {
public:
    virtual ~NiTPrimitiveArray();

    T GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    void SetAt(unsigned int uiIndex, const T& element)
    {
        if (uiIndex >= m_usSize) {
            m_usSize = static_cast<unsigned short>(uiIndex + 1);
            if (element != T(0)) {
                m_usESize++;
            }
        } else {
            if (element != T(0)) {
                if (m_pBase[uiIndex] == T(0)) {
                    m_usESize++;
                }
            } else {
                if (m_pBase[uiIndex] != T(0)) {
                    m_usESize--;
                }
            }
        }
        m_pBase[uiIndex] = element;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

namespace BSGraphics {
    enum TextureFilterMode {
    };
}

// src: PC_PDB_2019 (class name)
class ImageSpaceShaderParam {
public:
    ImageSpaceShaderParam();
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

    void ResizeConstantGroup(int aiGroup, int aiCount);

    uint8_t unk00[0x90];
};

class ImageSpaceEffectParam;

// src: PC_PDB_2019 (class name)
class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();

    void SetEffectCount(unsigned int auiCount);
    void SetEffect(int aiIndex, ImageSpaceEffect* apEffect, ImageSpaceEffectParam* apParam, int aiTarget);
    void SetEffectInputs(int aiIndex, int aiInputs, BSGraphics::TextureFilterMode aeFilter);

    uint8_t unk08[0x28 - 0x08];
    NiTPrimitiveArray<ImageSpaceShaderParam*> kEffectParams;
    NiTPrimitiveArray<void*> kTextures;
};

// NiTArray<ImageSpaceTexture*>::SetSize (bound in the shared symbol map)
void NiTArray_SetSize(void* textures, unsigned int auiSize);

// src: PC_PDB_2019 (class name). Its ImageSpaceEffect base sits at +0x118, after the shader base.
class ImageSpaceShader {
public:
    ImageSpaceEffect* AsEffect() { return reinterpret_cast<ImageSpaceEffect*>(reinterpret_cast<char*>(this) + 0x118); }

    uint8_t unk000[0x120];
    bool bEnabled;
    uint8_t unk121[0x1c0 - 0x121];
    bool bUpdated;
    uint8_t unk1C1[0x1f0 - 0x1c1];
    int iConstantGroups;
    uint8_t unk1F4[0x208 - 0x1f4];
    int iConstantCount;

    static ImageSpaceShader* FromEffect(ImageSpaceEffect* apEffect)
    {
        return apEffect ? reinterpret_cast<ImageSpaceShader*>(reinterpret_cast<char*>(apEffect) - 0x118) : nullptr;
    }
};

// src: PC_PDB_2019 (class name)
class ImageSpaceManager {
public:
    ImageSpaceEffect* GetEffect(int aiIndex) const { return pEffectList.GetAt(aiIndex); }

    uint8_t unk00[0x10];
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
};

extern int DAT_1438cacd8;   // index of the first optional image-space shader

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectUpsampleDynamicResolution : public ImageSpaceEffect {
public:
    virtual void Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam* apParam);
};

// src: PC_PDB_2019 0x1428d8e50
void ImageSpaceEffectUpsampleDynamicResolution::Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam* apParam)
{
    SetEffectCount(1);
    NiTArray_SetSize(&kTextures, 2);
    ImageSpaceShaderParam* param = new ImageSpaceShaderParam();
    ImageSpaceShader* shader = ImageSpaceShader::FromEffect(apManager->GetEffect(204));
    shader->bEnabled = true;
    param->ResizeConstantGroup(shader->iConstantGroups - 1, shader->iConstantCount);
    kEffectParams.SetAt(0, param);
    SetEffectInputs(0, 1, static_cast<BSGraphics::TextureFilterMode>(1));
    SetEffect(0, shader->AsEffect(), reinterpret_cast<ImageSpaceEffectParam*>(param), 0);
    shader->bUpdated = false;
}
}   // namespace f4m_1428d8e50

// @f4 0x1428d9030
// ImageSpaceEffectUpsampleDynamicResolution::Render   imagespaceeffectupsampledynamicresolution.cpp:68
namespace f4m_1428d9040 {
// ImageSpaceEffectUpsampleDynamicResolution::Render  // src: RTTI vtable slot 1; slot names src: PDB 1.10.155

extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_1428d9040
{
    explicit ScopedMemoryContext_1428d9040(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1428d9040() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BSTriShape;
struct ImageSpaceEffectParam;

struct ImageSpaceEffect
{
    virtual ~ImageSpaceEffect();                                                    // slot 0
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);    // slot 1
    virtual void Dispatch();                                                        // slot 2
    virtual void Setup();                                                           // slot 3
    virtual void Shutdown();                                                        // slot 4
    virtual void BorrowTextures(ImageSpaceEffectParam* apParam);                    // slot 5
    virtual void ReturnTextures();                                                  // slot 6
    virtual void UpdateComputeShaderParam();                                        // slot 7
    virtual bool IsActive();                                                        // slot 8
    virtual bool UpdateParams(ImageSpaceEffectParam* apParam);                      // slot 9
    virtual bool SetRenderStates(ImageSpaceEffectParam* apParam);                   // slot 10
    virtual bool RestoreRenderStates(ImageSpaceEffectParam* apParam);               // slot 11

    bool bIsActive;                                       // 0x08
    bool bParamsChanged;                                  // 0x09
    char pad_000A[6];                                     // 0x0A
    void* pEffectList_vtbl;                               // 0x10
    ImageSpaceEffect** pEffectList_base;                  // 0x18
    char pad_0020[0x10];                                  // 0x20
    ImageSpaceEffectParam** pEffectParamList_base;        // 0x30
    char pad_0038[0x78];                                  // 0x38
};

// ImageSpaceEffect::ApplyEffectTextures
void ImageSpaceEffect_ApplyEffectTextures(ImageSpaceEffect* apEffect, unsigned int auiStage) throw();

struct ImageSpaceEffectUpsampleDynamicResolution : ImageSpaceEffect
{
    void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
};

void ImageSpaceEffectUpsampleDynamicResolution::Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam)
{
    ScopedMemoryContext_1428d9040 context(0x1f);
    BorrowTextures(apParam);
    ImageSpaceEffect_ApplyEffectTextures(this, 0);
    UpdateParams(apParam);
    ImageSpaceEffectParam* param = pEffectParamList_base[0];
    SetRenderStates(param);
    pEffectList_base[0]->Render(apGeometry, param);
    RestoreRenderStates(param);
    ReturnTextures();
}
}   // namespace f4m_1428d9040
