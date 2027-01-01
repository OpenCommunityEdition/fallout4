// The inline functions and templates of headers that the original's compiler wrote out for BSGeometrySegmentData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSGeometrySegmentSharedData;
class __declspec(dllexport) BSGeometrySegmentData;

#include <iosfwd>
#include <vector>
#include <xmemory0>
#include <xstring>
#include "bscore/bstobjectarena.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bssystem/bsfixedstring.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void NiBinaryStreamLoad<unsigned short>(NiBinaryStream &, unsigned short *, unsigned int);
template void NiBinaryStreamSave<unsigned short>(NiBinaryStream &, unsigned short const *, unsigned int);
template void NiStreamLoadBinary<char>(NiStream &, char *, unsigned int);
template void NiStreamLoadBinary<unsigned short>(NiStream &, unsigned short &);
template void NiStreamLoadBinary<unsigned int>(NiStream &, unsigned int *, unsigned int);
template void NiStreamLoadBinary<bool>(NiStream &, bool &);
template void NiStreamSaveBinary<char>(NiStream &, char const *, unsigned int);
template void NiStreamSaveBinary<unsigned short>(NiStream &, unsigned short const &);
template void NiStreamSaveBinary<unsigned int>(NiStream &, unsigned int const *, unsigned int);
template BSTSmartPointer<BSGeometrySegmentSharedData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSGeometrySegmentSharedData, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSGeometrySegmentSharedData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator::Iterator(unsigned int *, BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page *);
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator::Iterator(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator const &);
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page::Page(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page **&);
template BSTSmartPointer<BSGeometrySegmentSharedData, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BSGeometrySegmentSharedData, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSGeometrySegmentSharedData, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSGeometrySegmentSharedData, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSGeometrySegmentSharedData, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSGeometrySegmentSharedData, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSGeometrySegmentSharedData *);
template bool BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator::operator==(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator const &) const;
template bool BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator::operator!=(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator const &) const;
template unsigned int & BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator::operator*();
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator & BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator::operator++();
template BSGeometrySegmentSharedData * BSTSmartPointerIntrusiveRefCount<BSGeometrySegmentSharedData>::Acquire(BSGeometrySegmentSharedData *);
template unsigned int BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Add(unsigned int &&);
template unsigned int BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Add(unsigned int const &);
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Begin() const;
template struct Emit<bool (BSGeometrySegmentData::Segment::*)(), &BSGeometrySegmentData::Segment::Disable>;
template struct Emit<bool (BSGeometrySegmentData::Segment::*)(), &BSGeometrySegmentData::Segment::Enable>;
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::End() const;
template BSGeometrySegmentSharedData * BSTSmartPointer<BSGeometrySegmentSharedData, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template struct Emit<bool (BSGeometrySegmentData::Segment::*)() const, &BSGeometrySegmentData::Segment::QEnabled>;
template void BSTSmartPointerIntrusiveRefCount<BSGeometrySegmentSharedData>::Release(BSGeometrySegmentSharedData *);
template void * BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Reserve();
template struct Emit<void (BSGeometrySegmentData::Segment::*)(unsigned char), &BSGeometrySegmentData::Segment::SetDisabledCount>;
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::begin() const;
template std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>>> std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char>>, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>>::begin() const;
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::end() const;
template std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>>> std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char>>, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>>::end() const;

#ifdef BETAVERSION
template unsigned int AddUnique<BSFixedString, BSScrapArrayAllocator>(BSTArray<BSFixedString, BSScrapArrayAllocator> &, BSFixedString const &);
#endif
