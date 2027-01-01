// The inline functions and templates of headers that the original's compiler wrote out for hknpSimulationContext.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpSimulationThreadContext;
class __declspec(dllexport) hknpSimulationContext;

#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/thread/thread/hkthreadlocaldata.h"
#include "havok/physics/physics/dynamics/simulation/hknpsimulationcontext.h"
#include "havok/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"
#include "havok/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/common/base/thread/thread/hkthreadlocaldata.h"
#include "havok/source/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"
#include "havok/source/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkBlockStreamBase::LinkedRange & hknpGrid<hkBlockStreamBase::LinkedRange>::operator[](int);
template int hkThreadLocalData<int>::getData() const;
template hkCommand * hkBlockStream<hkCommand>::Writer::write16(hkCommand const *__restrict);
template hkCommand * hkBlockStream<hkCommand>::Writer::write16(hkCommand const *__restrict, int);

template struct EmitConversion<hkPadSpu<hkBlockStreamAllocator *>, hkBlockStreamAllocator *>;
