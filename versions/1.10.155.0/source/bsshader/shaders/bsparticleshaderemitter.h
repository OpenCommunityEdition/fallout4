#pragma once
#include <directxmath.h>
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

class BSFixedString;
class BSFlattenedBoneRef;
class BSGeometry;
class BSParticleShaderProperty;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiNode;
class NiPoint3;
template <class T> class NiPointer;

class BSParticleShaderEmitter : public NiRefObject {
public:
    enum EMITTER_TYPE {
        EMIT_GEOMETRY,
        EMIT_COLLISION,
        EMIT_RAY,
        EMIT_ENVCUBESNOW,
        EMIT_ENVCUBERAIN,
        EMIT_TOTAL,
    };
    struct __declspec(align(16)) ParticleData {
        ParticleData() :
            fXPos(0.0f),
            fYPos(0.0f),
            fZPos(0.0f),
            fAge(0.0f),
            fXVel(0.0f),
            fYVel(0.0f),
            fZVel(0.0f),
            fLifeAdjust(0.0f),
            fRotationStart(0.0f),
            fRotationSpeed(0.0f),
            fSpeedMult(0.0f),
            ucTexCoordU(0),
            ucTexCoordV(0),
            ucVertexX(0),
            ucVertexY(0) {
        }
        float fXPos;  // 0x0
        float fYPos;  // 0x4
        float fZPos;  // 0x8
        float fAge;  // 0xc
        float fXVel;  // 0x10
        float fYVel;  // 0x14
        float fZVel;  // 0x18
        float fLifeAdjust;  // 0x1c
        float fRotationStart;  // 0x20
        float fRotationSpeed;  // 0x24
        float fSpeedMult;  // 0x28
        unsigned char ucTexCoordU;  // 0x2c
        unsigned char ucTexCoordV;  // 0x2d
        unsigned char ucVertexX;  // 0x2e
        unsigned char ucVertexY;  // 0x2f
    };
    struct TextureAnimInfo {
        TextureAnimInfo();
        float fCurrentFrame;  // 0x0
        unsigned int usTotalFrames;  // 0x4
    };
    virtual NiAVObject * GetBoundsObject() const;
    virtual bool Generate(bool, NiPoint3 &, NiPoint3 &) = 0;
    BSParticleShaderEmitter::EMITTER_TYPE QType() const { return static_cast<BSParticleShaderEmitter::EMITTER_TYPE>(uiEmitterType); }
    BSParticleShaderProperty * QProperty() const;
    void SetAlpha(float);
    float QAlpha() const;
    void InitParticleData();
    void UpdateParticles(float afDelta);
    void SetMaxParticleRatio(float);
    float GetMaxParticleRatio() const;
    unsigned int GetParticleCount() const;
    virtual ~BSParticleShaderEmitter();
protected:
    BSParticleShaderEmitter(BSParticleShaderEmitter::EMITTER_TYPE aeType);
private:
    void KillParticle(unsigned int aiIndex);
    void InitParticle(unsigned int auiIndex, NiPoint3 & arPos, NiPoint3 & arVel);
    BSParticleShaderProperty * pProperty;  // 0x10
    unsigned short uiEmitterType;  // 0x18
    unsigned short uiParticleCount;  // 0x1a
    float fAlpha;  // 0x1c
    float fGenerateRemainder;  // 0x20
    float fMaxParticleRatio;  // 0x24
    BSParticleShaderEmitter::TextureAnimInfo * pTextureAnims;  // 0x28
    BSParticleShaderEmitter::ParticleData InstanceDataA[78];  // 0x30
};

class BSParticleShaderObjectEmitter : public BSParticleShaderEmitter {
public:
    virtual void CollectObjects(NiAVObject *, unsigned short, unsigned short, bool (*)(const BSFixedString &)) = 0;
    virtual unsigned int GetObjectCount() const = 0;
    virtual NiAVObject * GetObjectAt(unsigned int) const = 0;
    virtual NiAVObject * GetBoundsObject() const;
    void SetBoundsObject(NiAVObject *);
protected:
    BSParticleShaderObjectEmitter(BSParticleShaderEmitter::EMITTER_TYPE);
    NiPointer<NiAVObject> spBoundsObject;  // 0xed0
};

class BSParticleShaderGeometryEmitter : public BSParticleShaderObjectEmitter {
public:
    struct BonePair {
        BonePair(const BSFlattenedBoneRef & arParent, const BSFlattenedBoneRef & arChild);
        BonePair();
        BSFlattenedBoneSmartRef parent;  // 0x0
        BSFlattenedBoneSmartRef child;  // 0x10
    };
    struct EmissionSource {
        NiPointer<BSGeometry> geom;  // 0x0
        BSTArray<BSParticleShaderGeometryEmitter::BonePair, BSTArrayHeapAllocator> bones;  // 0x8
    };
    BSParticleShaderGeometryEmitter();
    virtual void CollectObjects(NiAVObject * apObject, unsigned short ausDepthLimit, unsigned short ausCurrentDepth, bool (*apFilterFn)(const BSFixedString &));
    virtual unsigned int GetObjectCount() const;
    virtual NiAVObject * GetObjectAt(unsigned int auiIndex) const;
    virtual bool Generate(bool abWorldSpace, NiPoint3 & arOutPosition, NiPoint3 & arOutNormal);
private:
    BSTArray<BSParticleShaderGeometryEmitter::EmissionSource, BSTArrayHeapAllocator> Objects;  // 0xee0
};

class BSParticleShaderCollisionEmitter : public BSParticleShaderObjectEmitter {
public:
    BSParticleShaderCollisionEmitter();
    virtual void CollectObjects(NiAVObject * apObject, unsigned short ausDepthLimit, unsigned short ausCurrentDepth, bool (*apFilterFn)(const BSFixedString &));
    virtual unsigned int GetObjectCount() const;
    virtual NiAVObject * GetObjectAt(unsigned int auiIndex) const;
    virtual bool Generate(bool abWorldSpace, NiPoint3 & arOutPosition, NiPoint3 & arOutNormal);
private:
    NiTObjectArray<NiPointer<NiNode> > Objects;  // 0xee0
};

class BSParticleShaderRayEmitter : public BSParticleShaderObjectEmitter {
public:
    BSParticleShaderRayEmitter(float);
    virtual void CollectObjects(NiAVObject * apObject, unsigned short ausDepthLimit, unsigned short ausCurrentDepth, bool (*apFilterFn)(const BSFixedString &));
    virtual unsigned int GetObjectCount() const;
    virtual NiAVObject * GetObjectAt(unsigned int auiIndex) const;
    virtual bool Generate(bool abWorldSpace, NiPoint3 & arOutPosition, NiPoint3 & arOutNormal);
private:
    NiPointer<NiAVObject> spObject;  // 0xee0
    float fRayLength;  // 0xee8
};

class BSParticleShaderCubeEmitter : public BSParticleShaderEmitter {
public:
    const NiPoint3 & QOffsetVector() const { return kOffsetVector; }
    void SetOffsetVector(const NiPoint3 & aOffsetVect) {
        kOffsetVector.x = aOffsetVect.x;
        kOffsetVector.y = aOffsetVect.y;
        kOffsetVector.z = aOffsetVect.z;
    }
    const NiPoint3 & QCameraOffsetVector() const { return kCameraOffsetVector; }
    void SetCameraOffsetVector(const NiPoint3 & aOffsetVect) {
        kCameraOffsetVector.x = aOffsetVect.x;
        kCameraOffsetVector.y = aOffsetVect.y;
        kCameraOffsetVector.z = aOffsetVect.z;
    }
    const NiPoint3 & QCompositeOffsetVector() const { return kCompositeOffsetVector; }
    void SetCompositeOffsetVector(const NiPoint3 & aOffsetVect) {
        kCompositeOffsetVector.x = aOffsetVect.x;
        kCompositeOffsetVector.y = aOffsetVect.y;
        kCompositeOffsetVector.z = aOffsetVect.z;
    }
    const NiPoint3 & QFrameVelocityVector() const { return kFrameVelocityVector; }
    void SetFrameVelocityVector(const NiPoint3 & aVect) {
        kFrameVelocityVector.x = aVect.x;
        kFrameVelocityVector.y = aVect.y;
        kFrameVelocityVector.z = aVect.z;
    }
    float QRotation() const { return fRotation; }
    void SetRotation(float afRotation) { fRotation = afRotation; }
    const NiPoint3 & QWindVelocity() const { return kWindVelocity; }
    void SetWindVelocity(const NiPoint3 & aVelocity) {
        kWindVelocity.x = aVelocity.x;
        kWindVelocity.y = aVelocity.y;
        kWindVelocity.z = aVelocity.z;
    }
    const NiPoint3 & QGravityVelocity() const { return kGravityVelocity; }
    void SetGravityVelocity(const NiPoint3 & aVelocity) {
        kGravityVelocity.x = aVelocity.x;
        kGravityVelocity.y = aVelocity.y;
        kGravityVelocity.z = aVelocity.z;
    }
    float QRotationVelocity() const { return fRotationVelocity; }
    void SetRotationVelocity(float afVelocity) { fRotationVelocity = afVelocity; }
    float QDensity() const { return fDensity; }
    void SetDensity(float afDensity) { fDensity = afDensity < 40.0f ? afDensity : 40.0f; }
    const NiPoint3 & QInstanceOffset(unsigned int aiIndex) const { return pInstanceOffset[aiIndex]; }
    void SetInstanceOffset(unsigned int aiIndex, const NiPoint3 & aOffset) { pInstanceOffset[aiIndex] = aOffset; }
    float QEnvCubeSize() const { return fEnvCubeSize; }
    void SetEnvCubeSize(const float afSize);
    const DirectX::XMMATRIX & QOcclusionWorldViewProj() const { return kOcclusionWorldViewProj; }
    void SetOcclusionWorldViewProj(const DirectX::XMMATRIX & aOcclusionWorldViewProj);
protected:
    BSParticleShaderCubeEmitter(BSParticleShaderEmitter::EMITTER_TYPE aeType);
    virtual bool Generate(bool abWorldSpace, NiPoint3 & arOutPosition, NiPoint3 & arOutNormal);
public:
    static const unsigned int uiMaxDensity;
private:
    DirectX::XMMATRIX kOcclusionWorldViewProj;  // 0xed0
    NiPoint3 kCameraOffsetVector;  // 0xf10
    NiPoint3 kOffsetVector;  // 0xf1c
    NiPoint3 kCompositeOffsetVector;  // 0xf28
    NiPoint3 kFrameVelocityVector;  // 0xf34
    NiPoint3 kWindVelocity;  // 0xf40
    NiPoint3 kGravityVelocity;  // 0xf4c
    float fRotation;  // 0xf58
    float fRotationVelocity;  // 0xf5c
    float fDensity;  // 0xf60
    float fEnvCubeSize;  // 0xf64
    NiPoint3 pInstanceOffset[40];  // 0xf68
};

class BSParticleShaderRainEmitter : public BSParticleShaderCubeEmitter {
public:
    BSParticleShaderRainEmitter() : BSParticleShaderCubeEmitter(BSParticleShaderEmitter::EMIT_ENVCUBERAIN) {}
};

class BSParticleShaderSnowEmitter : public BSParticleShaderCubeEmitter {
public:
    BSParticleShaderSnowEmitter() : BSParticleShaderCubeEmitter(BSParticleShaderEmitter::EMIT_ENVCUBESNOW) {}
};
