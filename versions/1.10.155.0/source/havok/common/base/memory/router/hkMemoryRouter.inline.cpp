// The inline functions and templates of headers that the original's compiler wrote out for hkMemoryRouter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/common/base/thread/thread/hkthreadlocaldata.h"

template hkThreadLocalData<hkMemoryRouter *>::hkThreadLocalData<hkMemoryRouter *>();
template hkThreadLocalData<hkMemoryRouter *>::~hkThreadLocalData<hkMemoryRouter *>();
template void hkThreadLocalData<hkMemoryRouter *>::setData(hkMemoryRouter *);
