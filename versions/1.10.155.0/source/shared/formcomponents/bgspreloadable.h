#pragma once
#include "bsmain/iomanagerdef.h"
#include "shared/formcomponents/baseformcomponent.h"

class QueuedFile;
class TBO_InstanceData;
template <class T> class BSAutoQueuedResourceCollection;
namespace AnimationSystemUtils { class TESModelAndAnimationHandles; }

class BGSPreloadable : public BaseFormComponent {
    virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &, IO_TASK_PRIORITY,
                                 QueuedFile *, const TBO_InstanceData *) = 0;
public:
    void QueueModels(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &arQueued,
                     IO_TASK_PRIORITY aePriority, QueuedFile *apParent, const TBO_InstanceData *apData) {
        QueueModelsImpl(arQueued, aePriority, apParent, apData);
    }
    virtual void InitializeDataComponent() {}
    virtual void ClearDataComponent() {}
    virtual void CopyComponent(BaseFormComponent *) {}
};
