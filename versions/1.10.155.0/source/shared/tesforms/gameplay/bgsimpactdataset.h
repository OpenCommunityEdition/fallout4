#pragma once
#include "bscore/bsthashmap.h"
#include "bsmain/iomanagerdef.h"
#include "shared/formcomponents/bgspreloadable.h"
#include "shared/formcomponents/tesform.h"

class BGSImpactData;
class BGSImpactDataSet;
class BGSMaterialType;
class QueuedFile;
class TBO_InstanceData;
class TESFile;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSAutoQueuedResourceCollection;
namespace AnimationSystemUtils { class TESModelAndAnimationHandles; }

class BGSImpactDataSet : public TESForm, public BGSPreloadable {
public:
    struct FILE_PAIR {
        unsigned int uiTypeFormID;  // 0x0
        unsigned int uiDataFormID;  // 0x4
    };
    BGSImpactDataSet();
    virtual ~BGSImpactDataSet();
    static void CreateDefaultImpactDataSet();
    static BGSImpactDataSet * GetDefaultImpactDataSet();
    static void ClearDefaultImpactDataSet();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    BGSImpactData * GetImpactData(unsigned int apType);
    BGSImpactData * GetImpactData(const BGSMaterialType * apType);
    void TestHavokLayer();
private:
    virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &, IO_TASK_PRIORITY, QueuedFile *, const TBO_InstanceData *);
public:
    static const unsigned int uiTypeID;
protected:
    static BGSImpactDataSet * pDefaultImpactDataSet;
    BSTHashMap<const BGSMaterialType *, BGSImpactData *, BSTDefaultScatterTable> ImpactMap;  // 0x28
};
