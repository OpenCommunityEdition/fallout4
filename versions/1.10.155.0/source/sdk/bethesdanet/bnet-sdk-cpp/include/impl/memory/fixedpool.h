#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/allocator.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/pool.h"

namespace bnet {

namespace _impl {

template <int T, int U>
class FixedPool : public bnet::_impl::IPool {
    // TODO FixedPool: DEPENDENT FixedPool(const bnet::Allocator &)
    // TODO Allocate: DEPENDENT * Allocate()
    // TODO Deallocate: DEPENDENT Deallocate(DEPENDENT *)
    // TODO GetElementSize: DEPENDENT GetElementSize()
    // TODO Increment: DEPENDENT Increment(DEPENDENT &)
    // TODO m_pool: its type differs between instantiations, such as ?
    // TODO m_availability: its type differs between instantiations, such as ?
    // TODO m_firstAvailable: its type differs between instantiations, such as int
    // TODO m_firstUnavailable: its type differs between instantiations, such as int
    bnet::Allocator m_fallbackAllocator;
};

}  // namespace _impl

}  // namespace bnet
