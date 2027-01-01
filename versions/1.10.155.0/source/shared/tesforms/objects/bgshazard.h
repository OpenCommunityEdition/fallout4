#pragma once
#include "bsmain/iomanagerdef.h"
#include "shared/formcomponents/bgspreloadable.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesimagespacemodifiableform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/tesforms/objects/tesobject.h"

class BGSImpactData;
class BGSImpactDataSet;
class BGSSoundDescriptorForm;
class BGSTextureSet;
class MagicItem;
class QueuedFile;
class TBO_InstanceData;
class TESFile;
class TESObjectLIGH;
struct BGSHazardData;
template <class T> class BSAutoQueuedResourceCollection;
namespace AnimationSystemUtils { class TESModelAndAnimationHandles; }
namespace BSStreamer { class ScrapStreamer; }

struct BGSHazardData {
    BGSHazardData()
        : uiLimit(0), fRadius(0.0f), fLifetime(0.0f), fImageSpaceRadius(0.0f), fTargetInterval(0.0f), uiFlags(0), pSpell(0), pLight(0),
          pImpactDataSet(0), pSound(0), fFullEffectRadius(0.0f), fTaperWeight(0.0f), fTaperCurve(0.0f) {}
    void Initialize();
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
    unsigned int uiLimit;
    float fRadius;
    float fLifetime;
    float fImageSpaceRadius;
    float fTargetInterval;
    unsigned int uiFlags;
    MagicItem *pSpell;
    TESObjectLIGH *pLight;
    BGSImpactDataSet *pImpactDataSet;
    BGSSoundDescriptorForm *pSound;
    float fFullEffectRadius;
    float fTaperWeight;
    float fTaperCurve;
};

class BGSHazard : public TESBoundObject, public TESFullName, public TESModel, public BGSPreloadable, public TESImageSpaceModifiableForm {
public:
    enum BGSHazardFlags {
        PC_ONLY = 1,
        INHERIT_DURATION,
        ALIGN_TO_NORMAL = 4,
        INHERIT_RADIUS = 8,
        DROP_TO_GROUND = 16,
        TAPER_EFFECTIVENESS = 32,
    };
    BGSHazard();
    virtual ~BGSHazard();
    BGSHazardData *GetData();
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    unsigned int QLimit() const { return Data.uiLimit; }
    float QRadius() const { return Data.fRadius; }
    float QLifetime() const { return Data.fLifetime; }
    float QTargetInterval() const { return Data.fTargetInterval; }
    float QFullEffectRadius() const { return Data.fFullEffectRadius; }
    float QTaperCurve() const { return Data.fTaperCurve; }
    float QTaperWeight() const { return Data.fTaperWeight; }
    TESObjectLIGH *QLight() const { return Data.pLight; }
    float QImageSpaceRadius() const;
    BGSImpactDataSet *QImpactDataSet() const { return Data.pImpactDataSet; }
    MagicItem *QSpell() const { return Data.pSpell; }
    BGSSoundDescriptorForm *QSound() const { return Data.pSound; }
    void SetLimit(unsigned int);
    void SetRadius(float);
    void SetLifetime(float);
    void SetTargetInterval(float);
    void SetFullEffectRadius(float);
    void SetTaperCurve(float);
    void SetTaperWeight(float);
    void SetLight(TESObjectLIGH *);
    void SetImageSpaceRadius(float);
    void SetImpactDataSet(BGSImpactDataSet *);
    void SetSpell(MagicItem *);
    void SetSound(BGSSoundDescriptorForm *);
    bool IsFlagSet(BGSHazard::BGSHazardFlags aeFlag) { return (GetData()->uiFlags & aeFlag) != 0; }
    void SetFlag(BGSHazard::BGSHazardFlags aeFlag, bool abValue);
    BGSTextureSet *GetDecalTextureSet(unsigned int aehkMatType);
    BGSImpactData *GetImpactData(unsigned int aehkMatType);
    void TestHavokLayer();
private:
    virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &, IO_TASK_PRIORITY,
                                 QueuedFile *, const TBO_InstanceData *);
public:
    static const unsigned int uiTypeID = HAZD_ID;
private:
    BGSHazardData Data;
};
