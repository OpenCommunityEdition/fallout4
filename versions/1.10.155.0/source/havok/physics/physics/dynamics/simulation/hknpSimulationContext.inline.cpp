// The inline functions and templates of headers that the original's compiler wrote out for hknpSimulationContext.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpSimulationContext;

#include "havok/physics/physics/dynamics/simulation/hknpsimulationcontext.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/common/base/thread/thread/hkthreadlocaldata.h"

template int hkThreadLocalData<int>::getData() const;
template hkCommand * hkBlockStream<hkCommand>::Writer::write16(hkCommand const *__restrict);
template hkCommand * hkBlockStream<hkCommand>::Writer::write16(hkCommand const *__restrict, int);
