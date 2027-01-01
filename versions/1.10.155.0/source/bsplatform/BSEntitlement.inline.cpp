// The inline functions and templates of headers that the original's compiler wrote out for BSEntitlement.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace bnet { namespace Entitlements { class __declspec(dllexport) Item; } }

#include "bscore/bscoremath.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/entitlements/entitlementsitem.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/stdallocator.h"

template bool bnet::_impl::_detail::FixedString<char, 200, 1, 1, bnet::_impl::StdAllocator<char>>::IsUsingDynamicBuffer() const;
template char const * bnet::_impl::_detail::FixedString<char, 200, 1, 1, bnet::_impl::StdAllocator<char>>::c_str() const;
