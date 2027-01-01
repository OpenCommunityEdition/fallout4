// The inline functions and templates of headers that the original's compiler wrote out for hkMemoryRouter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/thread/hkthreadlocaldata.h"
#include "havok/source/common/base/thread/thread/hkthreadlocaldata.h"

template hkThreadLocalData<hkMemoryRouter *>::hkThreadLocalData();
template hkThreadLocalData<hkMemoryRouter *>::~hkThreadLocalData();
template void hkThreadLocalData<hkMemoryRouter *>::setData(hkMemoryRouter *);
