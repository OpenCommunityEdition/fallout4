#include "gamebryo/corelibs/nianimation/bsanimnote.h"
#include "gamebryo/corelibs/nianimation/bsblendtreadtransfinterpolator.h"
#include "gamebryo/corelibs/nianimation/bsfrustumfovcontroller.h"
#include "gamebryo/corelibs/nianimation/bsgrabiknote.h"
#include "gamebryo/corelibs/nianimation/bslookiknote.h"
#include "gamebryo/corelibs/nianimation/bsmultitargettreadtransfcontroller.h"
#include "gamebryo/corelibs/nianimation/bsrotaccumtransfinterpolator.h"
#include "gamebryo/corelibs/nianimation/bstreadtransfinterpolator.h"
#include "gamebryo/corelibs/nianimation/nianimationsdm.h"
#include "gamebryo/corelibs/nianimation/niblendaccumtransforminterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendboolinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendcolorinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendfloatinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendpoint3interpolator.h"
#include "gamebryo/corelibs/nianimation/niblendquaternioninterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendtransforminterpolator.h"
#include "gamebryo/corelibs/nianimation/nibooldata.h"
#include "gamebryo/corelibs/nianimation/niboolinterpolator.h"
#include "gamebryo/corelibs/nianimation/nibooltimelineinterpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplinebasisdata.h"
#include "gamebryo/corelibs/nianimation/nibsplinecolorinterpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplinecompcolorinterpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplinecompfloatinterpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplinecomppoint3interpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplinecomptransforminterpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplinedata.h"
#include "gamebryo/corelibs/nianimation/nibsplinefloatinterpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplinepoint3interpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplinetransforminterpolator.h"
#include "gamebryo/corelibs/nianimation/nicolordata.h"
#include "gamebryo/corelibs/nianimation/nicolorextradatacontroller.h"
#include "gamebryo/corelibs/nianimation/nicolorinterpolator.h"
#include "gamebryo/corelibs/nianimation/nicontrollermanager.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nianimation/nifloatdata.h"
#include "gamebryo/corelibs/nianimation/nifloatextradatacontroller.h"
#include "gamebryo/corelibs/nianimation/nifloatinterpolator.h"
#include "gamebryo/corelibs/nianimation/nifloatsextradatacontroller.h"
#include "gamebryo/corelibs/nianimation/nifloatsextradatapoint3controller.h"
#include "gamebryo/corelibs/nianimation/nikeyframemanager.h"
#include "gamebryo/corelibs/nianimation/nilightcolorcontroller.h"
#include "gamebryo/corelibs/nianimation/nilightdimmercontroller.h"
#include "gamebryo/corelibs/nianimation/nilightradiuscontroller.h"
#include "gamebryo/corelibs/nianimation/nilookatcontroller.h"
#include "gamebryo/corelibs/nianimation/nilookatinterpolator.h"
#include "gamebryo/corelibs/nianimation/nimorphdata.h"
#include "gamebryo/corelibs/nianimation/nimultitargettransformcontroller.h"
#include "gamebryo/corelibs/nianimation/nioldanimationconverter.h"
#include "gamebryo/corelibs/nianimation/nipathcontroller.h"
#include "gamebryo/corelibs/nianimation/nipathinterpolator.h"
#include "gamebryo/corelibs/nianimation/nipoint3interpolator.h"
#include "gamebryo/corelibs/nianimation/niposdata.h"
#include "gamebryo/corelibs/nianimation/niquaternioninterpolator.h"
#include "gamebryo/corelibs/nianimation/nirollcontroller.h"
#include "gamebryo/corelibs/nianimation/nirotdata.h"
#include "gamebryo/corelibs/nianimation/nisequence.h"
#include "gamebryo/corelibs/nianimation/nisequencestreamhelper.h"
#include "gamebryo/corelibs/nianimation/nistringpalette.h"
#include "gamebryo/corelibs/nianimation/nitextkeyextradata.h"
#include "gamebryo/corelibs/nianimation/nitransformcontroller.h"
#include "gamebryo/corelibs/nianimation/nitransformdata.h"
#include "gamebryo/corelibs/nianimation/nitransforminterpolator.h"
#include "gamebryo/corelibs/nianimation/niuvdata.h"
#include "gamebryo/corelibs/nianimation/niviscontroller.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nistaticdatamanager.h"

extern int siCounter;
namespace CreateNS_BSAnimNotes { NiObject *Create(); }
namespace CreateNS_BSBlendTreadTransfInterpolator { NiObject *Create(); }
namespace CreateNS_BSFrustumFOVController { NiObject *Create(); }
namespace CreateNS_BSGrabIKNote { NiObject *Create(); }
namespace CreateNS_BSLookIKNote { NiObject *Create(); }
namespace CreateNS_BSMultiTargetTreadTransfController { NiObject *Create(); }
namespace CreateNS_BSRotAccumTransfInterpolator { NiObject *Create(); }
namespace CreateNS_BSTreadTransfInterpolator { NiObject *Create(); }
namespace CreateNS_NiBSplineBasisData { NiObject *Create(); }
namespace CreateNS_NiBSplineColorInterpolator { NiObject *Create(); }
namespace CreateNS_NiBSplineCompColorInterpolator { NiObject *Create(); }
namespace CreateNS_NiBSplineCompFloatInterpolator { NiObject *Create(); }
namespace CreateNS_NiBSplineCompPoint3Interpolator { NiObject *Create(); }
namespace CreateNS_NiBSplineCompTransformInterpolator { NiObject *Create(); }
namespace CreateNS_NiBSplineData { NiObject *Create(); }
namespace CreateNS_NiBSplineFloatInterpolator { NiObject *Create(); }
namespace CreateNS_NiBSplinePoint3Interpolator { NiObject *Create(); }
namespace CreateNS_NiBSplineTransformInterpolator { NiObject *Create(); }
namespace CreateNS_NiBlendAccumTransformInterpolator { NiObject *Create(); }
namespace CreateNS_NiBlendBoolInterpolator { NiObject *Create(); }
namespace CreateNS_NiBlendColorInterpolator { NiObject *Create(); }
namespace CreateNS_NiBlendFloatInterpolator { NiObject *Create(); }
namespace CreateNS_NiBlendPoint3Interpolator { NiObject *Create(); }
namespace CreateNS_NiBlendQuaternionInterpolator { NiObject *Create(); }
namespace CreateNS_NiBlendTransformInterpolator { NiObject *Create(); }
namespace CreateNS_NiBoolData { NiObject *Create(); }
namespace CreateNS_NiBoolInterpolator { NiObject *Create(); }
namespace CreateNS_NiBoolTimelineInterpolator { NiObject *Create(); }
namespace CreateNS_NiColorData { NiObject *Create(); }
namespace CreateNS_NiColorExtraDataController { NiObject *Create(); }
namespace CreateNS_NiColorInterpolator { NiObject *Create(); }
namespace CreateNS_NiControllerManager { NiObject *Create(); }
namespace CreateNS_NiControllerSequence { NiObject *Create(); }
namespace CreateNS_NiFloatData { NiObject *Create(); }
namespace CreateNS_NiFloatExtraDataController { NiObject *Create(); }
namespace CreateNS_NiFloatInterpolator { NiObject *Create(); }
namespace CreateNS_NiFloatsExtraDataController { NiObject *Create(); }
namespace CreateNS_NiFloatsExtraDataPoint3Controller { NiObject *Create(); }
namespace CreateNS_NiKeyframeManager { NiObject *Create(); }
namespace CreateNS_NiLightColorController { NiObject *Create(); }
namespace CreateNS_NiLightDimmerController { NiObject *Create(); }
namespace CreateNS_NiLightRadiusController { NiObject *Create(); }
namespace CreateNS_NiLookAtController { NiObject *Create(); }
namespace CreateNS_NiLookAtInterpolator { NiObject *Create(); }
namespace CreateNS_NiMorphData { NiObject *Create(); }
namespace CreateNS_NiMultiTargetTransformController { NiObject *Create(); }
namespace CreateNS_NiPathController { NiObject *Create(); }
namespace CreateNS_NiPathInterpolator { NiObject *Create(); }
namespace CreateNS_NiPoint3Interpolator { NiObject *Create(); }
namespace CreateNS_NiPosData { NiObject *Create(); }
namespace CreateNS_NiQuaternionInterpolator { NiObject *Create(); }
namespace CreateNS_NiRollController { NiObject *Create(); }
namespace CreateNS_NiRotData { NiObject *Create(); }
namespace CreateNS_NiSequence { NiObject *Create(); }
namespace CreateNS_NiSequenceStreamHelper { NiObject *Create(); }
namespace CreateNS_NiStringPalette { NiObject *Create(); }
namespace CreateNS_NiTextKeyExtraData { NiObject *Create(); }
namespace CreateNS_NiTransformController { NiObject *Create(); }
namespace CreateNS_NiTransformData { NiObject *Create(); }
namespace CreateNS_NiTransformInterpolator { NiObject *Create(); }
namespace CreateNS_NiUVData { NiObject *Create(); }
namespace CreateNS_NiVisController { NiObject *Create(); }
extern int NiBezFloatKeyautoloaderresult;
extern int NiBezPosKeyautoloaderresult;
extern int NiBezRotKeyautoloaderresult;
extern int NiBoolKeyautoloaderresult;
extern int NiColorKeyautoloaderresult;
extern int NiEulerRotKeyautoloaderresult;
extern int NiFloatKeyautoloaderresult;
extern int NiLinColorKeyautoloaderresult;
extern int NiLinFloatKeyautoloaderresult;
extern int NiLinPosKeyautoloaderresult;
extern int NiLinRotKeyautoloaderresult;
extern int NiPosKeyautoloaderresult;
extern int NiRotKeyautoloaderresult;
extern int NiStepBoolKeyautoloaderresult;
extern int NiStepColorKeyautoloaderresult;
extern int NiStepFloatKeyautoloaderresult;
extern int NiStepPosKeyautoloaderresult;
extern int NiStepRotKeyautoloaderresult;
extern int NiTCBFloatKeyautoloaderresult;
extern int NiTCBPosKeyautoloaderresult;
extern int NiTCBRotKeyautoloaderresult;

NiAnimationSDM::NiAnimationSDM() {
    if (!siCounter++)
        NiStaticDataManager::AddLibrary(Init, Shutdown);
}

void NiAnimationSDM::Init() {
    if (ms_bInitialized)
        return;
    ms_bInitialized = true;
    NiStream::RegisterLoader("NiBlendAccumTransformInterpolator", CreateNS_NiBlendAccumTransformInterpolator::Create);
    NiStream::RegisterLoader("NiBlendBoolInterpolator", CreateNS_NiBlendBoolInterpolator::Create);
    NiStream::RegisterLoader("NiBlendColorInterpolator", CreateNS_NiBlendColorInterpolator::Create);
    NiStream::RegisterLoader("NiBlendFloatInterpolator", CreateNS_NiBlendFloatInterpolator::Create);
    NiStream::RegisterLoader("NiBlendPoint3Interpolator", CreateNS_NiBlendPoint3Interpolator::Create);
    NiStream::RegisterLoader("NiBlendQuaternionInterpolator", CreateNS_NiBlendQuaternionInterpolator::Create);
    NiStream::RegisterLoader("NiBlendTransformInterpolator", CreateNS_NiBlendTransformInterpolator::Create);
    NiStream::RegisterLoader("NiBoolData", CreateNS_NiBoolData::Create);
    NiStream::RegisterLoader("NiBoolInterpolator", CreateNS_NiBoolInterpolator::Create);
    NiStream::RegisterLoader("NiBoolTimelineInterpolator", CreateNS_NiBoolTimelineInterpolator::Create);
    NiStream::RegisterLoader("NiBSplineBasisData", CreateNS_NiBSplineBasisData::Create);
    NiStream::RegisterLoader("NiBSplineData", CreateNS_NiBSplineData::Create);
    NiStream::RegisterLoader("NiBSplineColorInterpolator", CreateNS_NiBSplineColorInterpolator::Create);
    NiStream::RegisterLoader("NiBSplineCompColorInterpolator", CreateNS_NiBSplineCompColorInterpolator::Create);
    NiStream::RegisterLoader("NiBSplineCompFloatInterpolator", CreateNS_NiBSplineCompFloatInterpolator::Create);
    NiStream::RegisterLoader("NiBSplineCompPoint3Interpolator", CreateNS_NiBSplineCompPoint3Interpolator::Create);
    NiStream::RegisterLoader("NiBSplineCompTransformInterpolator", CreateNS_NiBSplineCompTransformInterpolator::Create);
    NiStream::RegisterLoader("NiBSplineFloatInterpolator", CreateNS_NiBSplineFloatInterpolator::Create);
    NiStream::RegisterLoader("NiBSplinePoint3Interpolator", CreateNS_NiBSplinePoint3Interpolator::Create);
    NiStream::RegisterLoader("NiBSplineTransformInterpolator", CreateNS_NiBSplineTransformInterpolator::Create);
    NiStream::RegisterLoader("NiColorData", CreateNS_NiColorData::Create);
    NiStream::RegisterLoader("NiColorExtraDataController", CreateNS_NiColorExtraDataController::Create);
    NiStream::RegisterLoader("NiColorInterpolator", CreateNS_NiColorInterpolator::Create);
    NiStream::RegisterLoader("NiControllerManager", CreateNS_NiControllerManager::Create);
    NiStream::RegisterLoader("NiControllerSequence", CreateNS_NiControllerSequence::Create);
    NiStream::RegisterLoader("NiFloatData", CreateNS_NiFloatData::Create);
    NiStream::RegisterLoader("NiFloatExtraDataController", CreateNS_NiFloatExtraDataController::Create);
    NiStream::RegisterLoader("NiFloatInterpolator", CreateNS_NiFloatInterpolator::Create);
    NiStream::RegisterLoader("NiFloatsExtraDataController", CreateNS_NiFloatsExtraDataController::Create);
    NiStream::RegisterLoader("NiFloatsExtraDataPoint3Controller", CreateNS_NiFloatsExtraDataPoint3Controller::Create);
    NiStream::RegisterLoader("NiKeyframeController", CreateNS_NiTransformController::Create);
    NiStream::RegisterLoader("NiKeyframeData", CreateNS_NiTransformData::Create);
    NiStream::RegisterLoader("NiKeyframeManager", CreateNS_NiKeyframeManager::Create);
    NiStream::RegisterLoader("NiLightColorController", CreateNS_NiLightColorController::Create);
    NiStream::RegisterLoader("NiLightDimmerController", CreateNS_NiLightDimmerController::Create);
    NiStream::RegisterLoader("NiLightRadiusController", CreateNS_NiLightRadiusController::Create);
    NiStream::RegisterLoader("NiLookAtController", CreateNS_NiLookAtController::Create);
    NiStream::RegisterLoader("NiLookAtInterpolator", CreateNS_NiLookAtInterpolator::Create);
    NiStream::RegisterLoader("NiMorphData", CreateNS_NiMorphData::Create);
    NiStream::RegisterLoader("NiMultiTargetTransformController", CreateNS_NiMultiTargetTransformController::Create);
    NiStream::RegisterLoader("NiPathController", CreateNS_NiPathController::Create);
    NiStream::RegisterLoader("NiPathInterpolator", CreateNS_NiPathInterpolator::Create);
    NiStream::RegisterLoader("NiPoint3Interpolator", CreateNS_NiPoint3Interpolator::Create);
    NiStream::RegisterLoader("NiPosData", CreateNS_NiPosData::Create);
    NiStream::RegisterLoader("NiQuaternionInterpolator", CreateNS_NiQuaternionInterpolator::Create);
    NiStream::RegisterLoader("NiRollController", CreateNS_NiRollController::Create);
    NiStream::RegisterLoader("NiRotData", CreateNS_NiRotData::Create);
    NiStream::RegisterLoader("NiSequence", CreateNS_NiSequence::Create);
    NiStream::RegisterLoader("NiSequenceStreamHelper", CreateNS_NiSequenceStreamHelper::Create);
    NiStream::RegisterLoader("NiStringPalette", CreateNS_NiStringPalette::Create);
    NiStream::RegisterLoader("NiTextKeyExtraData", CreateNS_NiTextKeyExtraData::Create);
    NiStream::RegisterLoader("NiTransformController", CreateNS_NiTransformController::Create);
    NiStream::RegisterLoader("NiTransformData", CreateNS_NiTransformData::Create);
    NiStream::RegisterLoader("NiTransformInterpolator", CreateNS_NiTransformInterpolator::Create);
    NiStream::RegisterLoader("NiUVData", CreateNS_NiUVData::Create);
    NiStream::RegisterLoader("NiVisController", CreateNS_NiVisController::Create);
    NiStream::RegisterLoader("BSAnimNotes", CreateNS_BSAnimNotes::Create);
    NiStream::RegisterLoader("BSGrabIKNote", CreateNS_BSGrabIKNote::Create);
    NiStream::RegisterLoader("BSLookIKNote", CreateNS_BSLookIKNote::Create);
    NiStream::RegisterLoader("BSRotAccumTransfInterpolator", CreateNS_BSRotAccumTransfInterpolator::Create);
    NiStream::RegisterLoader("BSTreadTransfInterpolator", CreateNS_BSTreadTransfInterpolator::Create);
    NiStream::RegisterLoader("BSBlendTreadTransfInterpolator", CreateNS_BSBlendTreadTransfInterpolator::Create);
    NiStream::RegisterLoader("BSMultiTargetTreadTransfController", CreateNS_BSMultiTargetTreadTransfController::Create);
    NiStream::RegisterLoader("BSFrustumFOVController", CreateNS_BSFrustumFOVController::Create);
    NiStream::RegisterLoader("NiVisData", CreateNS_NiBoolData::Create);
    NiStream::RegisterPostProcessFunction(NiOldAnimationConverter::Convert);
}

void NiAnimationSDM::Shutdown() {
    if (!ms_bInitialized)
        return;
    ms_bInitialized = false;
    NiStream::UnregisterLoader("NiAlphaController");
    NiStream::UnregisterLoader("NiBlendAccumTransformInterpolator");
    NiStream::UnregisterLoader("NiBlendBoolInterpolator");
    NiStream::UnregisterLoader("NiBlendColorInterpolator");
    NiStream::UnregisterLoader("NiBlendFloatInterpolator");
    NiStream::UnregisterLoader("NiBlendPoint3Interpolator");
    NiStream::UnregisterLoader("NiBlendQuaternionInterpolator");
    NiStream::UnregisterLoader("NiBlendTransformInterpolator");
    NiStream::UnregisterLoader("NiBoolData");
    NiStream::UnregisterLoader("NiBoolInterpolator");
    NiStream::UnregisterLoader("NiBoolTimelineInterpolator");
    NiStream::UnregisterLoader("NiBSplineBasisData");
    NiStream::UnregisterLoader("NiBSplineData");
    NiStream::UnregisterLoader("NiBSplineColorInterpolator");
    NiStream::UnregisterLoader("NiBSplineCompColorInterpolator");
    NiStream::UnregisterLoader("NiBSplineCompFloatInterpolator");
    NiStream::UnregisterLoader("NiBSplineCompPoint3Interpolator");
    NiStream::UnregisterLoader("NiBSplineCompTransformInterpolator");
    NiStream::UnregisterLoader("NiBSplineFloatInterpolator");
    NiStream::UnregisterLoader("NiBSplinePoint3Interpolator");
    NiStream::UnregisterLoader("NiBSplineTransformInterpolator");
    NiStream::UnregisterLoader("NiColorData");
    NiStream::UnregisterLoader("NiColorExtraDataController");
    NiStream::UnregisterLoader("NiColorInterpolator");
    NiStream::UnregisterLoader("NiControllerManager");
    NiStream::UnregisterLoader("NiControllerSequence");
    NiStream::UnregisterLoader("NiFloatData");
    NiStream::UnregisterLoader("NiFloatExtraDataController");
    NiStream::UnregisterLoader("NiFloatInterpolator");
    NiStream::UnregisterLoader("NiFloatsExtraDataController");
    NiStream::UnregisterLoader("NiFloatsExtraDataPoint3Controller");
    NiStream::UnregisterLoader("NiKeyframeController");
    NiStream::UnregisterLoader("NiKeyframeData");
    NiStream::UnregisterLoader("NiKeyframeManager");
    NiStream::UnregisterLoader("NiLightColorController");
    NiStream::UnregisterLoader("NiLightDimmerController");
    NiStream::UnregisterLoader("NiLightRadiusController");
    NiStream::UnregisterLoader("NiLookAtController");
    NiStream::UnregisterLoader("NiLookAtInterpolator");
    NiStream::UnregisterLoader("NiMaterialColorController");
    NiStream::UnregisterLoader("NiMorphData");
    NiStream::UnregisterLoader("NiMultiTargetTransformController");
    NiStream::UnregisterLoader("NiPathController");
    NiStream::UnregisterLoader("NiPathInterpolator");
    NiStream::UnregisterLoader("NiPoint3Interpolator");
    NiStream::UnregisterLoader("NiPosData");
    NiStream::UnregisterLoader("NiQuaternionInterpolator");
    NiStream::UnregisterLoader("NiRollController");
    NiStream::UnregisterLoader("NiRotData");
    NiStream::UnregisterLoader("NiSequence");
    NiStream::UnregisterLoader("NiSequenceStreamHelper");
    NiStream::UnregisterLoader("NiStringPalette");
    NiStream::UnregisterLoader("NiTextKeyExtraData");
    NiStream::UnregisterLoader("NiTransformController");
    NiStream::UnregisterLoader("NiTransformData");
    NiStream::UnregisterLoader("NiTransformInterpolator");
    NiStream::UnregisterLoader("NiUVData");
    NiStream::UnregisterLoader("NiVisController");
    NiStream::UnregisterLoader("BSAnimNotes");
    NiStream::UnregisterLoader("BSGrabIKNote");
    NiStream::UnregisterLoader("BSLookIKNote");
    NiStream::UnregisterLoader("BSRotAccumTransfInterpolator");
    NiStream::UnregisterLoader("BSTreadTransfInterpolator");
    NiStream::UnregisterLoader("BSBlendTreadTransfInterpolator");
    NiStream::UnregisterLoader("BSMultiTargetTreadTransfController");
    NiStream::UnregisterLoader("BSFrustumFOVController");
    NiStream::UnregisterLoader("NiVisData");
    NiStream::UnregisterPostProcessFunction(NiOldAnimationConverter::Convert);
    ++NiBezFloatKeyautoloaderresult;
    ++NiBezPosKeyautoloaderresult;
    ++NiBezRotKeyautoloaderresult;
    ++NiBoolKeyautoloaderresult;
    ++NiColorKeyautoloaderresult;
    ++NiEulerRotKeyautoloaderresult;
    ++NiFloatKeyautoloaderresult;
    ++NiLinColorKeyautoloaderresult;
    ++NiLinFloatKeyautoloaderresult;
    ++NiLinPosKeyautoloaderresult;
    ++NiLinRotKeyautoloaderresult;
    ++NiPosKeyautoloaderresult;
    ++NiRotKeyautoloaderresult;
    ++NiStepBoolKeyautoloaderresult;
    ++NiStepColorKeyautoloaderresult;
    ++NiStepFloatKeyautoloaderresult;
    ++NiStepPosKeyautoloaderresult;
    ++NiStepRotKeyautoloaderresult;
    ++NiTCBFloatKeyautoloaderresult;
    ++NiTCBPosKeyautoloaderresult;
    ++NiTCBRotKeyautoloaderresult;
}
