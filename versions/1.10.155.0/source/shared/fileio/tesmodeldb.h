#pragma once
#include "bsmain/bsmodeldb.h"
#include "bsmain/iomanagerdef.h"

class QueuedFile;
class TESModel;
namespace TESModelDB { class TESQueuedHandles; }

namespace TESModelDB {

class TESQueuedHandles : public BSModelDB::QueuedHandles {
    TESQueuedHandles(const TESModelDB::TESQueuedHandles &);
    TESQueuedHandles();
public:
    TESQueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile *apParent) : BSModelDB::QueuedHandles(aePriority, apParent, true) {}
    virtual ~TESQueuedHandles() {}
    void AddRequest(TESModel *apTESModel, const char *apAlternateName, const BSModelDB::DBTraits::ArgsType &arArgs);
    void AddRequest(TESModel *apTESModel, const BSModelDB::DBTraits::ArgsType &arArgs);
};

}  // namespace TESModelDB
