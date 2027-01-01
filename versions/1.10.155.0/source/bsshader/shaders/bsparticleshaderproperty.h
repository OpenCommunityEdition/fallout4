#pragma once
#include "bscore/bstarray.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shaders/bsparticleshaderemitter.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSGeometry;
class BSParticleShaderCubeEmitter;
class BSParticleShaderRainEmitter;
class BSParticleShaderSnowEmitter;
class BSShaderAccumulator;
class BSTArrayHeapAllocator;
class NiRTTI;
class NiTexture;

class BSParticleShaderProperty : public BSShaderProperty {
public:
    virtual const NiRTTI * GetRTTI() const;
    BSParticleShaderProperty();
    virtual ~BSParticleShaderProperty();
    virtual int QShader() const;
    virtual bool SetupGeometry(BSGeometry *);
    BSGeometry * QGeometry() const;
    virtual BSShaderProperty::RenderPassArray * GetRenderPasses(BSGeometry *, unsigned int, BSShaderAccumulator *);
    BSParticleShaderCubeEmitter * GetEnvCube() const { return pCubeEmitter; }
    BSParticleShaderSnowEmitter * GetEnvCubeSnow() const {
        return pCubeEmitter && pCubeEmitter->QType() == BSParticleShaderEmitter::EMIT_ENVCUBESNOW ?
            static_cast<BSParticleShaderSnowEmitter *>(pCubeEmitter) :
            0;
    }
    BSParticleShaderRainEmitter * GetEnvCubeRain() const {
        return pCubeEmitter && pCubeEmitter->QType() == BSParticleShaderEmitter::EMIT_ENVCUBERAIN ?
            static_cast<BSParticleShaderRainEmitter *>(pCubeEmitter) :
            0;
    }
    virtual NiTexture * GetBaseTexture() const;
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    NiTexture * GetTexture() const { return spBaseTexture; }
    void SetTexture(NiTexture *);
    NiTexture * GetPaletteTexture() const { return spPaletteTexture; }
    void SetPaletteTexture(NiTexture *);
    static float * GetWindData();
    static void SetWindData(NiPoint3, float);
    static float * GetInstanceIndex();
    float GetLifetime() const { return fLifetime; }
    float GetLifeVar() const { return fLifeVar; }
    float GetNormalSpeed() const { return fNormalSpeed; }
    float GetNormalSpeedVar() const { return fNormalSpeedVar; }
    float GetNormalAcceleration() const { return fNormalAcceleration; }
    const NiPoint3 & GetVelocity() const { return Velocity; }
    const NiPoint3 & GetAcceleration() const { return Acceleration; }
    float GetBirthOffset() const { return fBirthOffset; }
    float GetBirthOffsetRange() const { return fBirthOffsetRange; }
    float GetRotate() const { return fRotate; }
    float GetRotateVar() const { return fRotateVar; }
    float GetRotateSpeed() const { return fRotateSpeed; }
    float GetRotateSpeedVar() const { return fRotateSpeedVar; }
    bool GetTextureAnimated() const;
    unsigned int GetStartFrame() const { return uiStartFrame; }
    unsigned int GetStartFrameVar() const { return uiStartFrameVar; }
    unsigned int GetEndFrame() const { return uiEndFrame; }
    unsigned int GetLoopStartFrame() const { return uiLoopStartFrame; }
    unsigned int GetLoopStartVar() const { return uiLoopStartVar; }
    unsigned int GetFrameCount() const { return uiFrameCount; }
    unsigned int GetFrameCountVar() const { return uiFrameCountVar; }
    float GetColorScale() const { return fColorScale; }
    const NiColorA & GetColor1() const { return Color1; }
    const NiColorA & GetColor2() const { return Color2; }
    const NiColorA & GetColor3() const { return Color3; }
    float GetColorTime1() const { return ColorTime1; }
    float GetColorTime2() const { return ColorTime2; }
    float GetColorTime3() const { return ColorTime3; }
    float GetScale1() const { return Scale1; }
    float GetScale2() const { return Scale2; }
    float GetScaleTime1() const { return ScaleTime1; }
    float GetScaleTime2() const { return ScaleTime2; }
    bool GetWorldSpace() const { return bWorldspace; }
    unsigned int GetTextureCountX() const { return uiTextureCountX; }
    unsigned int GetTextureCountY() const { return uiTextureCountY; }
    const NiPoint3 & GetWindPoint() const { return WindPoint; }
    float GetWindSpeed() const { return fWindSpeed; }
    void SetLifetime(float);
    void SetLifeVar(float);
    void SetNormalSpeed(float);
    void SetNormalSpeedVar(float);
    void SetNormalAcceleration(float);
    void SetVelocity(const NiPoint3 &);
    void SetAcceleration(const NiPoint3 &);
    void SetBirthOffset(float);
    void SetBirthOffsetRange(float);
    void SetRotate(float);
    void SetRotateVar(float);
    void SetRotateSpeed(float);
    void SetRotateSpeedVar(float);
    void SetTextureAnimated(bool);
    void SetStartFrame(unsigned int);
    void SetStartFrameVar(unsigned int);
    void SetEndFrame(unsigned int);
    void SetLoopStartFrame(unsigned int);
    void SetLoopStartVar(unsigned int);
    void SetFrameCount(unsigned int);
    void SetFrameCountVar(unsigned int);
    void SetColorScale(float);
    void SetColor1(const NiColorA &);
    void SetColor2(const NiColorA &);
    void SetColor3(const NiColorA &);
    void SetColorTime1(float);
    void SetColorTime2(float);
    void SetColorTime3(float);
    void SetScale1(float);
    void SetScale2(float);
    void SetScaleTime1(float);
    void SetScaleTime2(float);
    void SetGrayscaleToColor(bool);
    void SetGrayscaleToAlpha(bool);
    void SetWorldSpace(bool);
    void SetTextureCountX(unsigned int);
    void SetTextureCountY(unsigned int);
    void SetWindPoint(const NiPoint3 &);
    void SetWindSpeed(float);
    void AddEmitter(BSParticleShaderEmitter *);
    void RemoveEmitter(BSParticleShaderEmitter *);
    unsigned int QEmitterCount() const;
    unsigned int GetParticleCount() const;
    void UpdateGeometryBounds();
    void WriteVerticesToBuffer(BSParticleShaderEmitter::ParticleData *, unsigned int);
protected:
    void UpdateCubeEmitterPtr();
public:
    static const NiRTTI ms_RTTI;
protected:
    static float pfWindData[8];
    static float * pInstanceIndex;
    static int iRefCount;
    static NiPoint3 Gravity;
    bool bWorldspace;  // 0x70
    bool bGrayscaleToColor;  // 0x71
    bool bGrayscaleToAlpha;  // 0x72
    float fLifetime;  // 0x74
    float fLifeVar;  // 0x78
    float fNormalSpeed;  // 0x7c
    float fNormalSpeedVar;  // 0x80
    float fNormalAcceleration;  // 0x84
    NiPoint3 Velocity;  // 0x88
    NiPoint3 Acceleration;  // 0x94
    float fBirthOffset;  // 0xa0
    float fBirthOffsetRange;  // 0xa4
    float fRotate;  // 0xa8
    float fRotateVar;  // 0xac
    float fRotateSpeed;  // 0xb0
    float fRotateSpeedVar;  // 0xb4
    bool bTextureAnimated;  // 0xb8
    unsigned int uiStartFrame;  // 0xbc
    unsigned int uiStartFrameVar;  // 0xc0
    unsigned int uiEndFrame;  // 0xc4
    unsigned int uiLoopStartFrame;  // 0xc8
    unsigned int uiLoopStartVar;  // 0xcc
    unsigned int uiFrameCount;  // 0xd0
    unsigned int uiFrameCountVar;  // 0xd4
    float fColorScale;  // 0xd8
    float ColorTime1;  // 0xdc
    float ColorTime2;  // 0xe0
    float ColorTime3;  // 0xe4
    NiColorA Color1;  // 0xe8
    NiColorA Color2;  // 0xf8
    NiColorA Color3;  // 0x108
    float Scale1;  // 0x118
    float Scale2;  // 0x11c
    float ScaleTime1;  // 0x120
    float ScaleTime2;  // 0x124
    NiPointer<NiTexture> spBaseTexture;  // 0x128
    NiPointer<NiTexture> spPaletteTexture;  // 0x130
    BSTArray<NiPointer<BSParticleShaderEmitter>, BSTArrayHeapAllocator> Emitters;  // 0x138
    BSGeometry * pMyGeometry;  // 0x150
    float fAlpha;  // 0x158
    unsigned int uiTextureCountX;  // 0x15c
    unsigned int uiTextureCountY;  // 0x160
    NiPoint3 WindPoint;  // 0x164
    float fWindSpeed;  // 0x170
    BSParticleShaderCubeEmitter * pCubeEmitter;  // 0x178
};
