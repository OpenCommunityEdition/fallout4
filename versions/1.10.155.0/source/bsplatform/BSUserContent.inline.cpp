// The inline functions and templates of headers that the original's compiler wrote out for BSUserContent.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSPlatform { class __declspec(dllexport) BNetImage; }
namespace bnet { class __declspec(dllexport) UgcReleaseNote; }
namespace bnet { namespace VCCS { namespace Currency { class __declspec(dllexport) Info; } } }
namespace bnet { class __declspec(dllexport) MediaImageFile; }
namespace bnet { class __declspec(dllexport) MediaImage; }

#include <new>
#include <vector>
#include "bscore/bscoremath.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bsplatform/bsplatformenums.h"
#include "bsplatform/bsusercontent.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/arrayview.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/iterator.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/stdallocator.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/media/mediaimage.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/media/mediaimagefile.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/optional.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/ugccontent.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/ugc/ugcreleasenote.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/vccs/vccstype.h"
#include "sdk/sdkenums.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::Add<char const *>(char const *);
template void BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::ConstructItems<char const *>(unsigned int, unsigned int, char const *);
template bool BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::CopyTo<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator>(BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator> &) const;
template bool BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>::CopyTo<BSPlatform::BNetImage, BSTArrayHeapAllocator>(BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator> &) const;
template bool BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>::CopyTo<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>(BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator> &) const;
template bool BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>::CopyTo<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>(BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator> &) const;
template bool BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>::CopyTo<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>(BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator> &) const;
template bnet::_impl::FixedVector<bnet::VCCS::Price, 8, 1, bnet::_impl::StdAllocator<bnet::VCCS::Price>> const & std::forward<bnet::_impl::FixedVector<bnet::VCCS::Price, 8, 1, bnet::_impl::StdAllocator<bnet::VCCS::Price>> const &>(bnet::_impl::FixedVector<bnet::VCCS::Price, 8, 1, bnet::_impl::StdAllocator<bnet::VCCS::Price>> const &);
template BSPlatform::BNetImage && std::move<BSPlatform::BNetImage &>(BSPlatform::BNetImage &);
template BSPlatform::BNetPlatform && std::move<BSPlatform::BNetPlatform &>(BSPlatform::BNetPlatform &);
template unsigned __int64 bnet::_impl::size<bnet::_impl::FixedVector<bnet::VCCS::Price, 8, 1, bnet::_impl::StdAllocator<bnet::VCCS::Price>> const &>(bnet::_impl::FixedVector<bnet::VCCS::Price, 8, 1, bnet::_impl::StdAllocator<bnet::VCCS::Price>> const &);
template bnet::ArrayView<bnet::VCCS::Price>::ArrayView(bnet::VCCS::Price const *, unsigned __int64);
template BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSStringT<char, -1, ::DynamicMemoryManagementPol>>::BSTArrayConstIterator(BSTArrayConstIterator<BSStringT<char, -1, ::DynamicMemoryManagementPol>> const &);
template BSTArrayConstIterator<BSPlatform::BNetPlatform>::BSTArrayConstIterator(BSTArrayConstIterator<BSPlatform::BNetPlatform> const &);
template BSTArrayConstIterator<BSPlatform::BSUserContent::DLC>::BSTArrayConstIterator(BSTArrayConstIterator<BSPlatform::BSUserContent::DLC> const &);
template BSTArrayIterator<BSStringT<char, -1, ::DynamicMemoryManagementPol>>::BSTArrayIterator(BSTArrayIterator<BSStringT<char, -1, ::DynamicMemoryManagementPol>> const &);
template BSTArrayIterator<BSPlatform::BNetPlatform>::BSTArrayIterator(BSPlatform::BNetPlatform *);
template BSTArrayIterator<BSPlatform::BNetPlatform>::BSTArrayIterator(BSTArrayIterator<BSPlatform::BNetPlatform> const &);
template BSTArrayIterator<BSPlatform::BSUserContent::DLC>::BSTArrayIterator(BSTArrayIterator<BSPlatform::BSUserContent::DLC> const &);
template BSTArrayIterator<BSPlatform::BNetPlatform>::~BSTArrayIterator();
template BSPlatform::BNetImage & BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSPlatform::BNetImage const & BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSPlatform::BSUserContent::ReleaseNote & BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSPlatform::BSUserContent::ReleaseNote const & BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSPlatform::BNetPlatform & BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSPlatform::BSUserContent::DLC & BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSPlatform::BNetPlatform & BSTArrayIterator<BSPlatform::BNetPlatform>::operator*() const;
template BSTArrayIterator<BSPlatform::BNetPlatform> & BSTArrayIterator<BSPlatform::BNetPlatform>::operator++();
template unsigned int BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>::Add(BSPlatform::BNetImage &&);
template unsigned int BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>::Add(BSPlatform::BNetPlatform &&);
template void BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template struct Emit<const bnet::_impl::FixedVector<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> >, 40, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > > > & (bnet::UgcContent::*)() const, &bnet::UgcContent::GetCategories>;
template bnet::VCCS::Currency::Info const & bnet::detail::Optional<bnet::VCCS::Currency::Info>::GetData() const;
template unsigned int BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSStringT<char, -1, ::DynamicMemoryManagementPol>>);
template unsigned int BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSPlatform::BNetPlatform>);
template unsigned int BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSPlatform::BSUserContent::DLC>);
template struct Emit<const bnet::_impl::FixedVector<bnet::MediaImage, 10, 1, bnet::_impl::StdAllocator<bnet::MediaImage> > & (bnet::UgcContent::*)() const, &bnet::UgcContent::GetMediaImages>;
template struct Emit<const bnet::_impl::FixedVector<bnet::Platform, 10, 1, bnet::_impl::StdAllocator<bnet::Platform> > & (bnet::UgcContent::*)() const, &bnet::UgcContent::GetPlatforms>;
template struct Emit<bnet::ArrayView<bnet::VCCS::Price> (bnet::UgcContent::*)() const, &bnet::UgcContent::GetPrices>;
template bnet::VCCS::Currency::Info const & bnet::detail::Optional<bnet::VCCS::Currency::Info>::GetRefData() const;
template std::vector<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char>>, bnet::_impl::StdAllocator<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char>>>> const & bnet::_impl::FixedVector<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char>>, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char>>>>::GetRefDynamicBuffer() const;
template std::vector<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char>>, bnet::_impl::StdAllocator<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char>>>> const & bnet::_impl::FixedVector<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char>>, 40, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char>>>>::GetRefDynamicBuffer() const;
template std::vector<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char>>, bnet::_impl::StdAllocator<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char>>>> const & bnet::_impl::FixedVector<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char>>, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char>>>>::GetRefDynamicBuffer() const;
template std::vector<bnet::MediaImage, bnet::_impl::StdAllocator<bnet::MediaImage>> const & bnet::_impl::FixedVector<bnet::MediaImage, 10, 1, bnet::_impl::StdAllocator<bnet::MediaImage>>::GetRefDynamicBuffer() const;
template std::vector<bnet::VCCS::Price, bnet::_impl::StdAllocator<bnet::VCCS::Price>> const & bnet::_impl::FixedVector<bnet::VCCS::Price, 8, 1, bnet::_impl::StdAllocator<bnet::VCCS::Price>>::GetRefDynamicBuffer() const;
template std::vector<bnet::UgcReleaseNote, bnet::_impl::StdAllocator<bnet::UgcReleaseNote>> const & bnet::_impl::FixedVector<bnet::UgcReleaseNote, 10, 1, bnet::_impl::StdAllocator<bnet::UgcReleaseNote>>::GetRefDynamicBuffer() const;
template std::vector<bnet::Platform, bnet::_impl::StdAllocator<bnet::Platform>> const & bnet::_impl::FixedVector<bnet::Platform, 10, 1, bnet::_impl::StdAllocator<bnet::Platform>>::GetRefDynamicBuffer() const;
template struct Emit<const bnet::_impl::FixedVector<bnet::UgcReleaseNote, 10, 1, bnet::_impl::StdAllocator<bnet::UgcReleaseNote> > & (bnet::UgcContent::*)() const, &bnet::UgcContent::GetReleaseNotes>;
template struct Emit<const bnet::_impl::FixedVector<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> >, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > > > & (bnet::UgcContent::*)() const, &bnet::UgcContent::GetRequiredDlc>;
template struct Emit<const bnet::_impl::FixedVector<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> >, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > > > & (bnet::UgcContent::*)() const, &bnet::UgcContent::GetRequiredMods>;
template bool bnet::detail::Optional<bnet::VCCS::Currency::Info>::HasData() const;
template bool bnet::_impl::_detail::FixedString<char, 10, 1, 1, bnet::_impl::StdAllocator<char>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::_detail::FixedString<char, 256, 1, 1, bnet::_impl::StdAllocator<char>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::_detail::FixedString<char, 300, 1, 1, bnet::_impl::StdAllocator<char>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::_detail::FixedString<char, 512, 1, 0, bnet::_impl::StdAllocator<char>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::_detail::FixedString<char, 33, 1, 1, bnet::_impl::StdAllocator<char>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::_detail::FixedString<char, 80, 1, 1, bnet::_impl::StdAllocator<char>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::_detail::FixedString<char, 128, 1, 1, bnet::_impl::StdAllocator<char>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::FixedVector<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char>>, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char>>>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::FixedVector<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char>>, 40, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char>>>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::FixedVector<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char>>, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char>>>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::FixedVector<bnet::MediaImage, 10, 1, bnet::_impl::StdAllocator<bnet::MediaImage>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::FixedVector<bnet::VCCS::Price, 8, 1, bnet::_impl::StdAllocator<bnet::VCCS::Price>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::FixedVector<bnet::UgcReleaseNote, 10, 1, bnet::_impl::StdAllocator<bnet::UgcReleaseNote>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::FixedVector<bnet::Platform, 10, 1, bnet::_impl::StdAllocator<bnet::Platform>>::IsUsingDynamicBuffer() const;
template void BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>::QAllocSize() const;
template struct Emit<const char * (BSPlatform::BSUserContent::ReleaseNote::*)() const, &BSPlatform::BSUserContent::ReleaseNote::QDescription>;
template struct Emit<const char * (BSPlatform::BSUserContent::ReleaseNote::*)() const, &BSPlatform::BSUserContent::ReleaseNote::QPublishedDate>;
template struct Emit<const char * (BSPlatform::BSUserContent::ReleaseNote::*)() const, &BSPlatform::BSUserContent::ReleaseNote::QUpdatedDate>;
template struct Emit<const char * (BSPlatform::BSUserContent::ReleaseNote::*)() const, &BSPlatform::BSUserContent::ReleaseNote::QVersionName>;
template void BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSStringT<char, -1, ::DynamicMemoryManagementPol>> BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSStringT<char, -1, ::DynamicMemoryManagementPol>>);
template BSTArrayIterator<BSPlatform::BNetPlatform> BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSPlatform::BNetPlatform>);
template BSTArrayIterator<BSPlatform::BSUserContent::DLC> BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSPlatform::BSUserContent::DLC>);
template bool BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char>> const * bnet::_impl::FixedVector<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char>>, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char>>>>::StaticBuffer(unsigned __int64) const;
template bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char>> const * bnet::_impl::FixedVector<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char>>, 40, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char>>>>::StaticBuffer(unsigned __int64) const;
template bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char>> const * bnet::_impl::FixedVector<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char>>, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char>>>>::StaticBuffer(unsigned __int64) const;
template bnet::MediaImage const * bnet::_impl::FixedVector<bnet::MediaImage, 10, 1, bnet::_impl::StdAllocator<bnet::MediaImage>>::StaticBuffer(unsigned __int64) const;
template bnet::UgcReleaseNote const * bnet::_impl::FixedVector<bnet::UgcReleaseNote, 10, 1, bnet::_impl::StdAllocator<bnet::UgcReleaseNote>>::StaticBuffer(unsigned __int64) const;
template bnet::Platform const * bnet::_impl::FixedVector<bnet::Platform, 10, 1, bnet::_impl::StdAllocator<bnet::Platform>>::StaticBuffer(unsigned __int64) const;
template bnet::VCCS::Price const * bnet::ArrayView<bnet::VCCS::Price>::begin() const;
template BSTArrayIterator<BSPlatform::BNetPlatform> BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>::begin();
template char const * bnet::_impl::_detail::FixedString<char, 10, 1, 1, bnet::_impl::StdAllocator<char>>::c_str() const;
template char const * bnet::_impl::_detail::FixedString<char, 256, 1, 1, bnet::_impl::StdAllocator<char>>::c_str() const;
template char const * bnet::_impl::_detail::FixedString<char, 300, 1, 1, bnet::_impl::StdAllocator<char>>::c_str() const;
template char const * bnet::_impl::_detail::FixedString<char, 512, 1, 0, bnet::_impl::StdAllocator<char>>::c_str() const;
template char const * bnet::_impl::_detail::FixedString<char, 33, 1, 1, bnet::_impl::StdAllocator<char>>::c_str() const;
template char const * bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char>>::c_str() const;
template char const * bnet::_impl::_detail::FixedString<char, 80, 1, 1, bnet::_impl::StdAllocator<char>>::c_str() const;
template char const * bnet::_impl::_detail::FixedString<char, 128, 1, 1, bnet::_impl::StdAllocator<char>>::c_str() const;
template bnet::VCCS::Price const * bnet::ArrayView<bnet::VCCS::Price>::cbegin() const;
template bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char>> const * bnet::_impl::FixedVector<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char>>, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char>>>>::cbegin() const;
template bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char>> const * bnet::_impl::FixedVector<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char>>, 40, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char>>>>::cbegin() const;
template bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char>> const * bnet::_impl::FixedVector<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char>>, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char>>>>::cbegin() const;
template bnet::MediaImage const * bnet::_impl::FixedVector<bnet::MediaImage, 10, 1, bnet::_impl::StdAllocator<bnet::MediaImage>>::cbegin() const;
template bnet::UgcReleaseNote const * bnet::_impl::FixedVector<bnet::UgcReleaseNote, 10, 1, bnet::_impl::StdAllocator<bnet::UgcReleaseNote>>::cbegin() const;
template bnet::Platform const * bnet::_impl::FixedVector<bnet::Platform, 10, 1, bnet::_impl::StdAllocator<bnet::Platform>>::cbegin() const;
template bnet::VCCS::Price const * bnet::ArrayView<bnet::VCCS::Price>::cend() const;
template bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char>> const * bnet::_impl::FixedVector<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char>>, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char>>>>::cend() const;
template bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char>> const * bnet::_impl::FixedVector<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char>>, 40, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char>>>>::cend() const;
template bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char>> const * bnet::_impl::FixedVector<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char>>, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char>>>>::cend() const;
template bnet::MediaImage const * bnet::_impl::FixedVector<bnet::MediaImage, 10, 1, bnet::_impl::StdAllocator<bnet::MediaImage>>::cend() const;
template bnet::UgcReleaseNote const * bnet::_impl::FixedVector<bnet::UgcReleaseNote, 10, 1, bnet::_impl::StdAllocator<bnet::UgcReleaseNote>>::cend() const;
template bnet::Platform const * bnet::_impl::FixedVector<bnet::Platform, 10, 1, bnet::_impl::StdAllocator<bnet::Platform>>::cend() const;
template bnet::VCCS::Price const * bnet::_impl::FixedVector<bnet::VCCS::Price, 8, 1, bnet::_impl::StdAllocator<bnet::VCCS::Price>>::data() const;
template bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char>> const * std::vector<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char>>, bnet::_impl::StdAllocator<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char>>>>::data() const;
template bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char>> const * std::vector<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char>>, bnet::_impl::StdAllocator<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char>>>>::data() const;
template bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char>> const * std::vector<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char>>, bnet::_impl::StdAllocator<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char>>>>::data() const;
template bnet::MediaImage const * std::vector<bnet::MediaImage, bnet::_impl::StdAllocator<bnet::MediaImage>>::data() const;
template bnet::VCCS::Price const * std::vector<bnet::VCCS::Price, bnet::_impl::StdAllocator<bnet::VCCS::Price>>::data() const;
template bnet::UgcReleaseNote const * std::vector<bnet::UgcReleaseNote, bnet::_impl::StdAllocator<bnet::UgcReleaseNote>>::data() const;
template bnet::Platform const * std::vector<bnet::Platform, bnet::_impl::StdAllocator<bnet::Platform>>::data() const;
template bool std::vector<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char>>, bnet::_impl::StdAllocator<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char>>>>::empty() const;
template bool std::vector<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char>>, bnet::_impl::StdAllocator<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char>>>>::empty() const;
template bool std::vector<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char>>, bnet::_impl::StdAllocator<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char>>>>::empty() const;
template bool std::vector<bnet::MediaImage, bnet::_impl::StdAllocator<bnet::MediaImage>>::empty() const;
template bool std::vector<bnet::VCCS::Price, bnet::_impl::StdAllocator<bnet::VCCS::Price>>::empty() const;
template bool std::vector<bnet::UgcReleaseNote, bnet::_impl::StdAllocator<bnet::UgcReleaseNote>>::empty() const;
template bool std::vector<bnet::Platform, bnet::_impl::StdAllocator<bnet::Platform>>::empty() const;
template bnet::VCCS::Price const * bnet::ArrayView<bnet::VCCS::Price>::end() const;
template BSTArrayIterator<BSPlatform::BNetPlatform> BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>::end();
template bnet::Platform const & bnet::_impl::FixedVector<bnet::Platform, 10, 1, bnet::_impl::StdAllocator<bnet::Platform>>::front() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 256, 1, 1, bnet::_impl::StdAllocator<char>>::length() const;
template unsigned __int64 bnet::_impl::_detail::FixedString<char, 256, 1, 1, bnet::_impl::StdAllocator<char>>::size() const;
template unsigned __int64 bnet::_impl::FixedVector<bnet::MediaImage, 10, 1, bnet::_impl::StdAllocator<bnet::MediaImage>>::size() const;
template unsigned __int64 bnet::_impl::FixedVector<bnet::VCCS::Price, 8, 1, bnet::_impl::StdAllocator<bnet::VCCS::Price>>::size() const;
template unsigned __int64 bnet::_impl::FixedVector<bnet::UgcReleaseNote, 10, 1, bnet::_impl::StdAllocator<bnet::UgcReleaseNote>>::size() const;
template unsigned __int64 bnet::_impl::FixedVector<bnet::Platform, 10, 1, bnet::_impl::StdAllocator<bnet::Platform>>::size() const;
template struct Emit<void (bnet::UgcContent::*)() const, &bnet::UgcContent::AssertDetailed>;
template struct Emit<unsigned __int64 (bnet::VCCS::Price::*)() const, &bnet::VCCS::Price::GetAmount>;
template struct Emit<const char * (bnet::UgcContent::*)() const, &bnet::UgcContent::GetAuthorId>;
template struct Emit<int (bnet::UgcContent::*)() const, &bnet::UgcContent::GetBranchId>;
template struct Emit<const char * (bnet::UgcContent::*)() const, &bnet::UgcContent::GetContentId>;
template struct Emit<int (bnet::UgcContent::*)() const, &bnet::UgcContent::GetCreationClubCatalogItemId>;
template struct Emit<const bnet::VCCS::Currency::Info * (bnet::VCCS::Price::*)() const, &bnet::VCCS::Price::GetCurrencyInfo>;
template struct Emit<const char * (bnet::UgcContent::*)() const, &bnet::UgcContent::GetDescription>;
template struct Emit<int (bnet::UgcContent::*)() const, &bnet::UgcContent::GetEntitlementId>;
template struct Emit<unsigned __int64 (bnet::UgcContent::*)() const, &bnet::UgcContent::GetFileSize>;
template struct Emit<int (bnet::UgcContent::*)() const, &bnet::UgcContent::GetFollowerCount>;
template struct Emit<bnet::VCCS::Price::Id (bnet::VCCS::Price::*)() const, &bnet::VCCS::Price::GetId>;
template struct Emit<int (bnet::UgcContent::*)() const, &bnet::UgcContent::GetLikeCount>;
template struct Emit<const char * (bnet::UgcContent::*)() const, &bnet::UgcContent::GetName>;
template struct Emit<unsigned __int64 (bnet::VCCS::Price::*)() const, &bnet::VCCS::Price::GetOriginalAmount>;
template struct Emit<unsigned __int64 (bnet::UgcContent::*)() const, &bnet::UgcContent::GetPreviewSize>;
template struct Emit<int (bnet::UgcContent::*)() const, &bnet::UgcContent::GetProjectId>;
template struct Emit<float (bnet::UgcContent::*)() const, &bnet::UgcContent::GetRating>;
template struct Emit<int (bnet::UgcContent::*)() const, &bnet::UgcContent::GetRatingCount>;
template struct Emit<int (bnet::UgcContent::*)() const, &bnet::UgcContent::GetTotalDownloadCount>;
template struct Emit<const char * (bnet::UgcContent::*)() const, &bnet::UgcContent::GetUpdated>;
template struct Emit<const char * (bnet::UgcContent::*)() const, &bnet::UgcContent::GetUrlPreview>;
template struct Emit<const char * (bnet::UgcContent::*)() const, &bnet::UgcContent::GetUsername>;
template struct Emit<int (bnet::UgcContent::*)() const, &bnet::UgcContent::GetVersion>;
template struct Emit<int (bnet::UgcContent::*)() const, &bnet::UgcContent::GetViewCount>;
template struct Emit<int (bnet::UgcContent::*)() const, &bnet::UgcContent::GetWeekDownloadCount>;
template struct Emit<bool (bnet::UgcContent::*)() const, &bnet::UgcContent::HasPreview>;
template struct Emit<bool (bnet::UgcContent::*)() const, &bnet::UgcContent::HasPrice>;
template struct Emit<bool (bnet::UgcContent::*)() const, &bnet::UgcContent::IsBrief>;
template struct Emit<bool (bnet::UgcContent::*)() const, &bnet::UgcContent::IsBundle>;
template struct Emit<bool (bnet::UgcContent::*)() const, &bnet::UgcContent::IsCreationClubContent>;
template struct Emit<bool (bnet::VCCS::Price::*)() const, &bnet::VCCS::Price::IsOnSale>;
template struct Emit<bool (bnet::UgcContent::*)() const, &bnet::UgcContent::IsPublic>;
template struct Emit<bool (bnet::UgcContent::*)() const, &bnet::UgcContent::IsPublished>;
template struct Emit<bool (bnet::UgcContent::*)() const, &bnet::UgcContent::IsSubscribed>;
template struct Emit<bool (bnet::UgcContent::*)() const, &bnet::UgcContent::IsWorkInProgress>;

#ifdef BETAVERSION
template bool bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::_detail::FixedString<char, 40, 1, 1, bnet::_impl::StdAllocator<char>>::IsUsingDynamicBuffer() const;
template bool bnet::_impl::_detail::FixedString<char, 70, 1, 1, bnet::_impl::StdAllocator<char>>::IsUsingDynamicBuffer() const;
template bool BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>::SetSize(unsigned int);
template char const * bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char>>::c_str() const;
template char const * bnet::_impl::_detail::FixedString<char, 40, 1, 1, bnet::_impl::StdAllocator<char>>::c_str() const;
template char const * bnet::_impl::_detail::FixedString<char, 70, 1, 1, bnet::_impl::StdAllocator<char>>::c_str() const;
template unsigned __int64 std::vector<char, bnet::_impl::StdAllocator<char>>::capacity() const;
template char const * std::vector<char, bnet::_impl::StdAllocator<char>>::data() const;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BSPlatform::BSUserContent::ReleaseNote(); }
#pragma inline_depth()
