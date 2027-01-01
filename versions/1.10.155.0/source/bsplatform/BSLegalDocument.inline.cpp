// The inline functions and templates of headers that the original's compiler wrote out for BSLegalDocument.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace bnet { class __declspec(dllexport) LegalDocument; }
namespace bnet { class __declspec(dllexport) LegalDocumentContent; }
namespace bnet { namespace _impl { class __declspec(dllexport) PooledBuffer; } }

#include <memory>
#include <vector>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/pooledbuffer.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/stdallocator.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/legal/legaldocument.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/legal/legaldocumentcontent.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"

template std::default_delete<char[]> && std::forward<std::default_delete<char[]>>(std::default_delete<char[]> &);
template std::default_delete<char[]> && std::move<std::default_delete<char[]> &>(std::default_delete<char[]> &);
template std::unique_ptr<char[], std::default_delete<char[]>> && std::move<std::unique_ptr<char[], std::default_delete<char[]>> &>(std::unique_ptr<char[], std::default_delete<char[]>> &);
template std::_Unique_ptr_base<char, std::default_delete<char[]>, 1>::_Unique_ptr_base(char *);
template std::_Unique_ptr_base<char, std::default_delete<char[]>, 1>::_Unique_ptr_base(char *, std::default_delete<char[]>);
template std::default_delete<char[]>::default_delete<char[]>();
template std::unique_ptr<char[], std::default_delete<char[]>>::unique_ptr(std::unique_ptr<char[], std::default_delete<char[]>> &&);
template std::unique_ptr<char[], std::default_delete<char[]>>::unique_ptr(std::nullptr_t);
template std::unique_ptr<char[], std::default_delete<char[]>> & std::unique_ptr<char[], std::default_delete<char[]>>::operator=(std::unique_ptr<char[], std::default_delete<char[]>> &&);
template bool bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::_detail::FixedString<char, 40, 1, 1, bnet::_impl::StdAllocator<char>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::_detail::FixedString<char, 70, 1, 1, bnet::_impl::StdAllocator<char>>::IsUsingDynamicBuffer() const;
template char const * bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char>>::c_str() const;
template char const * bnet::_impl::_detail::FixedString<char, 40, 1, 1, bnet::_impl::StdAllocator<char>>::c_str() const;
template char const * bnet::_impl::_detail::FixedString<char, 70, 1, 1, bnet::_impl::StdAllocator<char>>::c_str() const;
template unsigned __int64 std::vector<char, bnet::_impl::StdAllocator<char>>::capacity() const;
template char const * std::vector<char, bnet::_impl::StdAllocator<char>>::data() const;
template bnet::LegalDocumentContent * bnet::UniquePtr<bnet::LegalDocumentContent>::get() const;
template char * std::unique_ptr<char[], std::default_delete<char[]>>::release();
template void std::unique_ptr<char[], std::default_delete<char[]>>::reset(std::nullptr_t);
template void std::unique_ptr<char[], std::default_delete<char[]>>::reset(char *);
