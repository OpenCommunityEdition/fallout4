// The inline functions and templates of headers that the original's compiler wrote out for BSGeometrySegmentData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSGeometrySegmentData;
class __declspec(dllexport) BSGeometrySegmentSharedData;

#include <iosfwd>
#include <vector>
#include <xmemory0>
#include <xstring>
#include "bscore/bstobjectarena.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template void NiBinaryStreamLoad<unsigned short>(NiBinaryStream &, unsigned short *, unsigned int);
template void NiBinaryStreamSave<unsigned short>(NiBinaryStream &, unsigned short const *, unsigned int);
template void NiStreamLoadBinary<char>(NiStream &, char *, unsigned int);
template void NiStreamLoadBinary<unsigned short>(NiStream &, unsigned short &);
template void NiStreamLoadBinary<unsigned int>(NiStream &, unsigned int *, unsigned int);
template void NiStreamLoadBinary<bool>(NiStream &, bool &);
template void NiStreamSaveBinary<char>(NiStream &, char const *, unsigned int);
template void NiStreamSaveBinary<unsigned short>(NiStream &, unsigned short const &);
template void NiStreamSaveBinary<unsigned int>(NiStream &, unsigned int const *, unsigned int);
template BSTSmartPointer<BSGeometrySegmentSharedData, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSGeometrySegmentSharedData, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSGeometrySegmentSharedData, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<BSGeometrySegmentSharedData, BSTSmartPointerIntrusiveRefCount>();
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator::Iterator(unsigned int *, BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page *);
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator::Iterator(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator const &);
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page::Page(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page **&);
template bool BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator::operator==(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator const &) const;
template bool BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator::operator!=(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator const &) const;
template unsigned int & BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator::operator*();
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator & BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator::operator++();
template BSGeometrySegmentSharedData * BSTSmartPointerIntrusiveRefCount<BSGeometrySegmentSharedData>::Acquire(BSGeometrySegmentSharedData *);
template unsigned int BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Add(unsigned int &&);
template unsigned int BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Add(unsigned int const &);
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Begin() const;
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::End() const;
template BSGeometrySegmentSharedData * BSTSmartPointer<BSGeometrySegmentSharedData, BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template void * BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Reserve();
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::begin() const;
template std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>>> std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char>>, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>>::begin() const;
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::end() const;
template std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>>> std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char>>, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>>::end() const;
