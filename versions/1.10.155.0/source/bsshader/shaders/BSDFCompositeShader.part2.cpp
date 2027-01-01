#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"

// @f4 0x1428761d0
// BSDFCompositeShader::BSDFCompositeShader   bsdfcompositeshader.cpp:99
namespace f4m_1428761e0 {
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class NiPoint2
{
public:
    float x;
    float y;
};

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

class BSTriShape : public NiRefObject
{
};

namespace BSGraphics
{
namespace Utility
{
BSTriShape* CreateTriShape(unsigned int auiTriangles, unsigned short* apIndices, unsigned int auiVertices,
                           NiPoint3* apPositions, NiPoint2* apUVs, NiColorA* apColors, NiPoint3* apNormals,
                           NiPoint3* apTangents, NiPoint3* apBitangents, NiColorA* apExtraColorA,
                           NiColorA* apExtraColorB, unsigned char* apSkinData, NiColorA* apExtraColorC,
                           NiColorA* apExtraColorD, float* apExtraFloats, bool abDynamic);
}
}

class BSReloadShaderI
{
public:
    virtual void ReloadShaders(void* apStream) = 0;
};

class BSShader : public NiRefObject, public BSReloadShaderI
{
public:
    BSShader(const char* apName);

    int iShaderType;
    char cShaderState[0xFC];
};

class BSDFCompositeShader : public BSShader
{
public:
    BSDFCompositeShader();
    virtual ~BSDFCompositeShader();
    virtual void ReloadShaders(void* apStream);

    unsigned int uiCurrentTechniqueID;
    unsigned int uiCurrentDecl;
    NiPointer<BSTriShape> spScreenTriShape;
};

extern BSDFCompositeShader* BSDFCompositeShader_pInstance;

// src: PC_PDB_2019 0x1428761e0
BSDFCompositeShader::BSDFCompositeShader() : BSShader("DFComposite")
{
    iShaderType = 6;
    BSDFCompositeShader_pInstance = this;

    NiPoint3 pos[3] = { { -1.0f, 1.0f, 1.0f }, { -1.0f, -3.0f, 1.0f }, { 3.0f, 1.0f, 1.0f } };
    NiPoint2 texcoord[3] = { { 0.0f, 0.0f }, { 0.0f, 2.0f }, { 2.0f, 0.0f } };
    unsigned short pindices[3] = { 0, 1, 2 };
    spScreenTriShape = BSGraphics::Utility::CreateTriShape(1, pindices, 3, pos, texcoord, 0, 0, 0, 0, 0, 0, 0, 0,
                                                           0, 0, false);
}
}   // namespace f4m_1428761e0

// @f4 0x142b4d880
// `dynamic initializer for 'bSSLRMipmapGeneration''   bsdfcompositeshader.cpp:58
namespace f4m_142b4d890 {
// src: PC_PDB_2019 0x142b4d890: bSSLRMipmapGeneration. One definition, two functions: its dynamic initializer 0x142b4d890 and its atexit
// destructor 0x142c0a880.
SettingT<INISettingCollection> bSSLRMipmapGeneration("bSSLRMipmapGeneration:SSLR", true);
}   // namespace f4m_142b4d890

// @f4 0x142c0a870
// `dynamic atexit destructor for 'bSSLRMipmapGeneration''
namespace f4m_142c0a880 {
// src: PC_PDB_2019 0x142b4d890: bSSLRMipmapGeneration. One definition, two functions: its dynamic initializer 0x142b4d890 and its atexit
// destructor 0x142c0a880.
SettingT<INISettingCollection> bSSLRMipmapGeneration("bSSLRMipmapGeneration:SSLR", true);
}   // namespace f4m_142c0a880

// @f4 0x142c0a8b0
// `dynamic atexit destructor for 'fSSLRAngleThreshold''
namespace f4m_142c0a8c0 {
// src: PC_PDB_2019 0x142b4d8f0: fSSLRAngleThreshold. One definition, two functions: its dynamic initializer 0x142b4d8f0 and its atexit
// destructor 0x142c0a8c0.
SettingT<INISettingCollection> fSSLRAngleThreshold("fSSLRAngleThreshold:SSLR", 0.2f);
}   // namespace f4m_142c0a8c0

// @f4 0x142c0a8f0
// `dynamic atexit destructor for 'fSSLRBlendingPower''
namespace f4m_142c0a900 {
// src: PC_PDB_2019 0x142b4d960: fSSLRBlendingPower. One definition, two functions: its dynamic initializer 0x142b4d960 and its atexit
// destructor 0x142c0a900.
SettingT<INISettingCollection> fSSLRBlendingPower("fSSLRBlendingPower:SSLR", 1.0f);
}   // namespace f4m_142c0a900

// @f4 0x142c0a930
// `dynamic atexit destructor for 'fSSLREdgeFadeFactor''
namespace f4m_142c0a940 {
// src: PC_PDB_2019 0x142b4d9d0: fSSLREdgeFadeFactor. One definition, two functions: its dynamic initializer 0x142b4d9d0 and its atexit
// destructor 0x142c0a940.
SettingT<INISettingCollection> fSSLREdgeFadeFactor("fSSLREdgeFadeFactor:SSLR", 0.2f);
}   // namespace f4m_142c0a940

// @f4 0x142c0a970
// `dynamic atexit destructor for 'fSSLRIntensity''
namespace f4m_142c0a980 {
// src: PC_PDB_2019 0x142b4da40: fSSLRIntensity. One definition, two functions: its dynamic initializer 0x142b4da40 and its atexit
// destructor 0x142c0a980.
SettingT<INISettingCollection> fSSLRIntensity("fSSLRIntensity:SSLR", 1.0f);
}   // namespace f4m_142c0a980

// @f4 0x142c0a9b0
// `dynamic atexit destructor for 'fSSLRRayStepScale''
namespace f4m_142c0a9c0 {
// src: PC_PDB_2019 0x142b4dab0: fSSLRRayStepScale. One definition, two functions: its dynamic initializer 0x142b4dab0 and its atexit
// destructor 0x142c0a9c0.
SettingT<INISettingCollection> fSSLRRayStepScale("fSSLRRayStepScale:SSLR", 5.0f);
}   // namespace f4m_142c0a9c0

// @f4 0x142c0a9f0
// `dynamic atexit destructor for 'fSSLRVerticalAlignmentPower''
namespace f4m_142c0aa00 {
// src: PC_PDB_2019 0x142b4db20: fSSLRVerticalAlignmentPower. One definition, two functions: its dynamic initializer 0x142b4db20 and its atexit
// destructor 0x142c0aa00.
SettingT<INISettingCollection> fSSLRVerticalAlignmentPower("fSSLRVerticalAlignmentPower:SSLR", 2.0f);
}   // namespace f4m_142c0aa00

// @f4 0x142c0aa30
// `dynamic atexit destructor for 'fSSLRVerticalBlurPower''
namespace f4m_142c0aa40 {
// src: PC_PDB_2019 0x142b4db90: fSSLRVerticalBlurPower. One definition, two functions: its dynamic initializer 0x142b4db90 and its atexit
// destructor 0x142c0aa40.
SettingT<INISettingCollection> fSSLRVerticalBlurPower("fSSLRVerticalBlurPower:SSLR", 10.0f);
}   // namespace f4m_142c0aa40

// @f4 0x142c0aa70
// `dynamic atexit destructor for 'fSSLRVerticalStretchingPower''
namespace f4m_142c0aa80 {
// src: PC_PDB_2019 0x142b4dc00: fSSLRVerticalStretchingPower. One definition, two functions: its dynamic initializer 0x142b4dc00 and its atexit
// destructor 0x142c0aa80.
SettingT<INISettingCollection> fSSLRVerticalStretchingPower("fSSLRVerticalStretchingPower:SSLR", 1.0f);
}   // namespace f4m_142c0aa80

// @f4 0x142c0aab0
// `dynamic atexit destructor for 'fSSSSS1stPersonDepthMultiplier''
namespace f4m_142c0aac0 {
// src: PC_PDB_2019 0x142b4dc70: fSSSSS1stPersonDepthMultiplier. One definition, two functions: its dynamic initializer 0x142b4dc70 and its atexit
// destructor 0x142c0aac0.
SettingT<INISettingCollection> fSSSSS1stPersonDepthMultiplier("fSSSSS1stPersonDepthMultiplier:SSSSS", 9.0f);
}   // namespace f4m_142c0aac0

// @f4 0x142c0aaf0
// `dynamic atexit destructor for 'fSSSSSDepthCorrection''
namespace f4m_142c0ab00 {
// src: PC_PDB_2019 0x142b4dce0: fSSSSSDepthCorrection. One definition, two functions: its dynamic initializer 0x142b4dce0 and its atexit
// destructor 0x142c0ab00.
SettingT<INISettingCollection> fSSSSSDepthCorrection("fSSSSSDepthCorrection:SSSSS", 2.5f);
}   // namespace f4m_142c0ab00

// @f4 0x142c0ab30
// `dynamic atexit destructor for 'fSSSSSPower''
namespace f4m_142c0ab40 {
// src: PC_PDB_2019 0x142b4dd50: fSSSSSPower. One definition, two functions: its dynamic initializer 0x142b4dd50 and its atexit
// destructor 0x142c0ab40.
SettingT<INISettingCollection> fSSSSSPower("fSSSSSPower:SSSSS", 4.0f);
}   // namespace f4m_142c0ab40
