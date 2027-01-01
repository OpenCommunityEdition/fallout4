#pragma once
#include "bscore/bstevent.h"
#include "bsmain/bsproceduralgeometry.h"
#include "gamebryo/corelibs/nianimation/niinterpcontroller.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSDynamicTriShape;
class BSFixedString;
class BSGeometry;
class BSProceduralGeomEvent;
class BSProceduralLightningController;
class BSProceduralLightningTasklet;
class NiAVObject;
class NiBlendInterpolator;
class NiCloningProcess;
class NiInterpolator;
class NiNode;
class NiObject;
class NiRTTI;
class NiShadeProperty;
class NiStream;
class NiUpdateData;

class BSProceduralGeomEvent {
public:
    BSProceduralGeomEvent();
    BSGeometry * pChangedGeom;  // 0x0
};

class BSProceduralLightningController : public NiInterpController, public BSTEventSource<BSProceduralGeomEvent> {
public:
    enum InterpolatorType {
        INTERP_GENERATION,
        INTERP_MUTATION,
        INTERP_SUBDIVISIONS,
        INTERP_NUMBRANCHES,
        INTERP_NUMBRANCHESVAR,
        INTERP_LENGTH,
        INTERP_LENGTHVAR,
        INTERP_WIDTH,
        INTERP_ARCOFFSET,
        INTERPOLATOR_COUNT,
    };
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSProceduralLightningController * apDest, NiCloningProcess & arCloning);
    virtual void LoadBinary(NiStream & arStream);
    virtual void LinkObject(NiStream & arStream);
    virtual bool RegisterStreamables(NiStream & arStream);
    virtual void SaveBinary(NiStream & arStream);
    virtual bool IsEqual(NiObject * apObject);
    static NiObject * CreateObject();
    BSProceduralLightningController();
    virtual ~BSProceduralLightningController();
    virtual void Update(NiUpdateData & arUpdateData);
    virtual const char * GetCtlrID();
    virtual bool TargetIsRequiredType() const;
    virtual unsigned short GetInterpolatorCount() const;
    virtual const char * GetInterpolatorID(unsigned short ausIndex);
    virtual unsigned short GetInterpolatorIndex(const char * apID) const;
    virtual unsigned short GetInterpolatorIndexFx(const BSFixedString & arID) const;
    virtual NiInterpolator * GetInterpolator(unsigned short usIndex) const;
    virtual void SetInterpolator(NiInterpolator * apInterpolator, unsigned short usIndex);
    virtual NiInterpolator * CreatePoseInterpolator(unsigned short);
    virtual void SynchronizePoseInterpolator(NiInterpolator *, unsigned short);
    virtual NiBlendInterpolator * CreateBlendInterpolator(unsigned short, bool, bool, float, unsigned char) const;
    virtual void GuaranteeTimeRange(float, float);
    virtual bool InterpolatorIsCorrectType(NiInterpolator * apInterpolator, unsigned short ausIndex) const;
    virtual void ProcessClone(NiCloningProcess & arCloning);
    virtual void PostLinkObject(NiStream & arStream);
    NiPointer<NiInterpolator> * QInterpolators();
    void SetSubdivisions(unsigned short);
    void SetNumBranches(unsigned short);
    void SetNumBranchesVar(unsigned short);
    void SetLength(float);
    void SetLengthVar(float);
    void SetWidth(float);
    void SetChildWidthMultiplier(float);
    void SetArcOffset(float);
    void SetFadeMainBolt(bool);
    void SetFadeChildBolts(bool);
    void SetAnimateArcOffset(bool);
    void SetShaderProperty(const NiPointer<NiShadeProperty> & aspProperty);
    static void InitSDM(void (*aRemoveFunc)(NiAVObject *), void (*aAddFunc)(NiAVObject *, NiNode *));
    static void KillSDM();
    static void Flush();
private:
    void UpdateGenerationParams(float afScaledTime);
    void UpdateProcessParams(float afScaledTime);
    void SendGeomEvent();
    BSGeometry * GetPropertyHolder() const;
    void AddTasklet();
    void SetTasklet(BSProceduralLightningTasklet * apTasklet);
public:
    static const NiRTTI ms_RTTI;
    static const char * InterpolatorTypesA[9];
private:
    NiPointer<BSDynamicTriShape> spShape;  // 0xa0
    BSProceduralGeometry::Lightning::Instance LightningInstance;  // 0xb0
    NiPointer<NiShadeProperty> spShaderProperty;  // 0x120
    NiPointer<NiInterpolator> InterpolatorA[9];  // 0x128
    BSProceduralGeometry::Lightning::GenerationParams GenParams;  // 0x170
    BSProceduralGeometry::Lightning::ProcessParams ProcParams;  // 0x178
    BSProceduralLightningTasklet * pTasklet;  // 0x198
    bool bPreviousGenerationVal;  // 0x1a0
    bool bPreviousMutationVal;  // 0x1a1
};
