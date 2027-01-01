#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142899e60
// ImageSpaceEffectRadialBlur::Setup   imagespaceeffectradialblur.cpp:55
namespace f4m_142899e70 {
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
};

// src: PC_PDB_2019 (class name). Its ImageSpaceEffect base sits at +0x118, after the shader base.
class ImageSpaceShader {
public:
    ImageSpaceEffect* AsEffect() { return reinterpret_cast<ImageSpaceEffect*>(reinterpret_cast<char*>(this) + 0x118); }

    uint8_t unk000[0x1f0];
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
class ImageSpaceEffectRadialBlur : public ImageSpaceEffect {
public:
    virtual void Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam* apParam);
};

// src: PC_PDB_2019 0x142899e70
void ImageSpaceEffectRadialBlur::Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam* apParam)
{
    SetEffectCount(1);
    ImageSpaceShaderParam* param = new ImageSpaceShaderParam();
    ImageSpaceShader* shader = ImageSpaceShader::FromEffect(apManager->GetEffect(DAT_1438cacd8 + 96));
    param->ResizeConstantGroup(shader->iConstantGroups - 1, shader->iConstantCount);
    SetEffect(0, shader->AsEffect(), reinterpret_cast<ImageSpaceEffectParam*>(param), 0);
    kEffectParams.SetAt(0, param);
    SetEffectInputs(0, 1, static_cast<BSGraphics::TextureFilterMode>(0));
}
}   // namespace f4m_142899e70

// @f4 0x142b4f410
// `dynamic initializer for 'bDoRadialBlur''   imagespaceeffectradialblur.cpp:22
namespace f4m_142b4f420 {
// src: PC_PDB_2019 0x142b4f420: bDoRadialBlur. One definition, two functions: its dynamic initializer 0x142b4f420 and its atexit
// destructor 0x142c0b570.
SettingT<INISettingCollection> bDoRadialBlur("bDoRadialBlur:Imagespace", true);
}   // namespace f4m_142b4f420

// @f4 0x142b4f470
// `dynamic initializer for 'iRadialBlurLevel''   imagespaceeffectradialblur.cpp:23
namespace f4m_142b4f480 {
// src: PC_PDB_2019 0x142b4f480: iRadialBlurLevel. One definition, two functions: its dynamic initializer 0x142b4f480 and its atexit
// destructor 0x142c0b5b0.
SettingT<INISettingCollection> iRadialBlurLevel("iRadialBlurLevel:Imagespace", 0);
}   // namespace f4m_142b4f480

// @f4 0x142c0b560
// `dynamic atexit destructor for 'bDoRadialBlur''
namespace f4m_142c0b570 {
// src: PC_PDB_2019 0x142b4f420: bDoRadialBlur. One definition, two functions: its dynamic initializer 0x142b4f420 and its atexit
// destructor 0x142c0b570.
SettingT<INISettingCollection> bDoRadialBlur("bDoRadialBlur:Imagespace", true);
}   // namespace f4m_142c0b570

// @f4 0x142c0b5a0
// `dynamic atexit destructor for 'iRadialBlurLevel''
namespace f4m_142c0b5b0 {
// src: PC_PDB_2019 0x142b4f480: iRadialBlurLevel. One definition, two functions: its dynamic initializer 0x142b4f480 and its atexit
// destructor 0x142c0b5b0.
SettingT<INISettingCollection> iRadialBlurLevel("iRadialBlurLevel:Imagespace", 0);
}   // namespace f4m_142c0b5b0
