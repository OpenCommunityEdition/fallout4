// The inline functions and templates of headers that the original's compiler wrote out for hkbDockingDriver.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/behavior/behavior/driver/docking/target/hkbdockingtarget.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkbDockingTarget * hkRefPtr<hkbDockingTarget>::operator->() const;
template hkbDockingTarget * hkRefPtr<hkbDockingTarget>::val() const;
