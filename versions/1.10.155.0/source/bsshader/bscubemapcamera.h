#pragma once
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSShaderAccumulator;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiRTTI;

class BSCubeMapCamera : public NiCamera {
public:
    enum etFaceEnableFlags {
        FACE_ENABLE_POS_X = 1,
        FACE_ENABLE_NEG_X,
        FACE_ENABLE_POS_Y = 4,
        FACE_ENABLE_NEG_Y = 8,
        FACE_ENABLE_POS_Z = 16,
        FACE_ENABLE_NEG_Z = 32,
        FACE_ENABLE_ALL = 63,
    };
    enum etFace {
        FACE_POS_X,
        FACE_NEG_X,
        FACE_POS_Y,
        FACE_NEG_Y,
        FACE_POS_Z,
        FACE_NEG_Z,
        FACE_NUM,
    };
    virtual void Click(BSCubeMapCamera::etFaceEnableFlags aeFaceEnableFlags, bool abSilhouette, bool abClearScene, bool abLODOnly);
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    BSCubeMapCamera();
    virtual ~BSCubeMapCamera();
    void SetupTransformation(BSCubeMapCamera::etFace aeFace);
    void SetSilhouetteColor(const NiColorA & arColor) {
        kSilhouetteColor.r = arColor.r;
        kSilhouetteColor.g = arColor.g;
        kSilhouetteColor.b = arColor.b;
        kSilhouetteColor.a = arColor.a;
    }
    void AddCubeMapScene(NiAVObject * apObject);
protected:
    void ClickCubeMap(BSCubeMapCamera::etFaceEnableFlags aeFaceEnableFlags, bool abSilhouette, bool abClearScene, bool abLODOnly);
public:
    static const NiRTTI ms_RTTI;
protected:
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> spCubeMapSceneA;  // 0x1a0
    NiPointer<BSShaderAccumulator> spAccumulator;  // 0x1b8
    NiPointer<BSShaderAccumulator> spAccumulatorBackground;  // 0x1c0
    NiPointer<NiCamera> spCameraBackground;  // 0x1c8
    NiColorA kSilhouetteColor;  // 0x1d0
};
