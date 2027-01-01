#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingsolution.h"
#include "bssystem/bstsmartpointer.h"

SettingT<INISettingCollection> bCombatPathSmoothing("bCombatPathSmoothing:Combat", true);

namespace {

void CreatePreviousPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &arspOldPath,
                        const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &arspNewPath,
                        unsigned int auiOldPathLocation) {}

void CreatePreviousPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &arspOldPath,
                        const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &arspNewPath) {}

}  // namespace
