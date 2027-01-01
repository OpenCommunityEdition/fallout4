#include <string.h>
#include <xmmintrin.h>
#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.h"
#include "bshavok/bsclothutils.h"
#include "bshavok/bsclothutils.local.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nistringextradata.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/cloth/cloth/buffer/hclbuffer.h"
#include "havok/source/cloth/cloth/buffer/hclbufferdefinition.h"
#include "havok/source/cloth/cloth/buffer/hclvectorbuffer.h"
#ifdef BETAVERSION
#include "havok/source/cloth/cloth/cloth/hclclothdata.h"
#endif

namespace BSClothUtils { extern SettingT<INISettingCollection> bAnimClothLOD; }
extern BSFixedString CachedNameExtraDataNameSC;

#ifdef BETAVERSION
namespace BSClothSetupUtils { extern hclClothData::Platform eTargetPlatform; }
#endif

namespace {

BSFixedString CachedNameExtraDataNameSC("CachedGeomName");

NiAVObject *FindTriShapeOwnerByName(const char *apName, NiAVObject *ap3d) {
    NiAVObject *pshapeOwner = nullptr;
    if (apName) {
        BSVisit::TraverseScenegraphGeometries(ap3d, [&apName, &pshapeOwner](BSGeometry *apGeom) -> BSVisit::BSVisitControl {
            if (apGeom->IsTriShape() && !apGeom->GetName().QEmpty()) {
                BSFixedString geometryName(apGeom->GetName());

                // the name that the shape had before it was renamed
                NiStringExtraData *pcachedNameExtraData = static_cast<NiStringExtraData *>(apGeom->GetExtraData(CachedNameExtraDataNameSC));
                if (pcachedNameExtraData)
                    geometryName = pcachedNameExtraData->GetValue();

                unsigned __int64 uinameLen = strlen(apName);
                if (strncmp(apName, geometryName, uinameLen) == 0) {
                    if (uinameLen == strlen(geometryName))
                        pshapeOwner = apGeom;
                    else
                        pshapeOwner = apGeom->GetParent();
                }
            }
            return pshapeOwner ? BSVisit::Stop : BSVisit::Continue;
        });
    }
    return pshapeOwner;
}

}  // namespace

namespace BSClothSetupUtils {

#ifdef BETAVERSION
void SetTargetPlatform(hclClothData::Platform aePlatform) {
    eTargetPlatform = aePlatform;
}
#endif

}  // namespace BSClothSetupUtils

namespace BSClothUtils {

SettingT<INISettingCollection> bLoadLocalSetupData("bLoadLocalSetupData:Cloth", false);
SettingT<INISettingCollection> bDrawClothDeformedBones("bDrawClothDeformedBones:Cloth", false);
SettingT<INISettingCollection> bDrawParticleStepPositions("bDrawParticleStepPositions:Cloth", false);
SettingT<INISettingCollection> bAnimClothLOD("bAnimClothLOD:Cloth", true);
SettingT<INISettingCollection> bEnablePrediction("bEnablePrediction:Cloth", true);
SettingT<INISettingCollection> bEnableScaling("bEnableScaling:Cloth", true);
SettingT<INISettingCollection> fMaxRootDistanceBeforeTeleport("fMaxRootDistanceBeforeTeleport:Cloth", 100.0f);
SettingT<INISettingCollection> fMaxRootAngleBeforeTeleport("fMaxRootAngleBeforeTeleport:Cloth", 1.5707964f);
SettingT<INISettingCollection> fMaxBoneSpeedBeforeDefaultStiffness("fMaxBoneSpeedBeforeDefaultStiffness", 50.0f);

}  // namespace BSClothUtils

BSClothUtils::BSTriShapeBuffer::~BSTriShapeBuffer() {
    ourMemalignFree(pPositionBuffer);
    ourMemalignFree(pNormalBuffer);
    ourMemalignFree(pBiNormalBuffer);
    ourMemalignFree(pTangentBuffer);
}

void BSClothUtils::BSTriShapeBuffer::setupTempBuffer(hclVectorBuffer &arBuffer, unsigned int auiNumElem, __m128 *&arpTempBuffer) {
    arpTempBuffer = static_cast<__m128 *>(ourMemalign(16, static_cast<unsigned __int64>(auiNumElem) << 4));
    arBuffer.m_flags = 1;
    arBuffer.m_stride = 16;
    arBuffer.m_numElements = auiNumElem;
    arBuffer.m_bufferStart = 0;
}

BSClothUtils::BSTransformSet::~BSTransformSet() {
}

namespace BSClothUtils {

void BSTransformSet::BeginFrame(float afPreviousFrameRemainder, float afCurrentFrameReminder, float afFrameDelta, float afStepLength,
                                unsigned int auiNumSteps) {
    fFrameDelta = afFrameDelta;
    uiStepCounter = 0;
    uiNumSteps = auiNumSteps;
    fPreviousFrameRemainder = afPreviousFrameRemainder;
    fCurrentFrameRemainder = afCurrentFrameReminder;
    fStepLength = afStepLength;
}

void BSTransformSet::ResetPrediction() {
    bFirstFrame = true;
    bFirstStep = true;
}

const NiTransform &BSTransformSet::GetRootTransform() const {
    if (uiRootIdx != 0xFFFFFFFF)
        return BoneMap[uiRootIdx]->GetWorldTransform();
    return NiTransform::IDENTITY;
}

bool BSTransformSet::QClothSupportsLOD() const {
    return SimulateStateIndex != -1 && AnimateStateIndex != -1 && bAnimClothLOD.Bool();
}



hclBuffer *BSInstantiationUtil::getUserDisplayBuffer(const hclBufferDefinition *apBufferDefinition) {
    return instantiateBSTriShapeBuffer(apBufferDefinition);
}

hclBuffer *BSInstantiationUtil::getUserStaticBuffer(const hclBufferDefinition *apBufferDefinition) {
    return instantiateBSTriShapeBuffer(apBufferDefinition);
}

void BSInstantiationUtil::instantiate() {
    instantiateBuffers();
    instantiateTransformSet();
}

}  // namespace BSClothUtils
