#pragma once
#include "bssystem/bstsmartpointer.h"
#include "bscore/bscoretypes.h"

class BSStorage;

namespace BSScript {
class IVMSaveLoadInterface;
class Object;
}

namespace BSScript {

namespace Internal {

namespace {

class SaveTargetFunctor {
    SaveTargetFunctor(const SaveTargetFunctor &);
public:
    SaveTargetFunctor(BSStorage &, const IVMSaveLoadInterface &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<Object> &);
private:
    SaveTargetFunctor &operator=(const SaveTargetFunctor &);
    BSStorage &rkStorage;
    const IVMSaveLoadInterface &kSaveLoadInterface;
    bool bSuccess;
};

}  // namespace

}  // namespace Internal

}  // namespace BSScript
