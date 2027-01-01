#pragma once
#include "bscore/bscoretypes.h"

class BSStorage;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class IVMSaveLoadInterface; class Object; }

namespace BSScript {

namespace Internal {

namespace `anonymous-namespace' {

class SaveTargetFunctor {
    SaveTargetFunctor(const BSScript::Internal::`anonymous-namespace'::SaveTargetFunctor &);
public:
    SaveTargetFunctor(BSStorage &, const BSScript::IVMSaveLoadInterface &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &);
private:
    BSScript::Internal::`anonymous-namespace'::SaveTargetFunctor & operator=(const BSScript::Internal::`anonymous-namespace'::SaveTargetFunctor &);
    BSStorage & rkStorage;  // 0x0
    const BSScript::IVMSaveLoadInterface & kSaveLoadInterface;  // 0x8
    bool bSuccess;  // 0x10
};

}  // namespace `anonymous-namespace'

}  // namespace Internal

}  // namespace BSScript
