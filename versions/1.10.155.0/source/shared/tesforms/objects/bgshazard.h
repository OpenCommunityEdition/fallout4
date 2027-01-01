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
    BGSHazardData();
    void Initialize();
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    unsigned int uiLimit;  // 0x0
    float fRadius;  // 0x4
    float fLifetime;  // 0x8
    float fImageSpaceRadius;  // 0xc
    float fTargetInterval;  // 0x10
    unsigned int uiFlags;  // 0x14
    MagicItem * pSpell;  // 0x18
    TESObjectLIGH * pLight;  // 0x20
    BGSImpactDataSet * pImpactDataSet;  // 0x28
    BGSSoundDescriptorForm * pSound;  // 0x30
    float fFullEffectRadius;  // 0x38
    float fTaperWeight;  // 0x3c
    float fTaperCurve;  // 0x40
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
    BGSHazardData * GetData();
    virtual void InitializeData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    unsigned int QLimit() const;
    float QRadius() const;
    float QLifetime() const;
    float QTargetInterval() const;
    float QFullEffectRadius() const;
    float QTaperCurve() const;
    float QTaperWeight() const;
    TESObjectLIGH * QLight() const;
    float QImageSpaceRadius() const;
    BGSImpactDataSet * QImpactDataSet() const;
    MagicItem * QSpell() const;
    BGSSoundDescriptorForm * QSound() const;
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
    bool IsFlagSet(BGSHazard::BGSHazardFlags aeFlag);
    void SetFlag(BGSHazard::BGSHazardFlags aeFlag, bool abValue);
    BGSTextureSet * GetDecalTextureSet(unsigned int aehkMatType);
    BGSImpactData * GetImpactData(unsigned int aehkMatType);
    void TestHavokLayer();
private:
    virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &, IO_TASK_PRIORITY, QueuedFile *, const TBO_InstanceData *);
public:
    static const unsigned int uiTypeID;
private:
    BGSHazardData Data;  // 0xc0
};
