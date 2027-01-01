// The inline functions and templates of headers that the original's compiler wrote out for hkFileSystem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkBufferedStreamReader;
class __declspec(dllexport) hkBufferedStreamWriter;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/system/io/filesystem/hkfilesystem.h"
#include "havok/common/base/system/io/reader/buffered/hkbufferedstreamreader.h"
#include "havok/common/base/system/io/writer/buffered/hkbufferedstreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/system/io/filesystem/hkfilesystem.h"
#include "havok/source/common/base/system/io/reader/buffered/hkbufferedstreamreader.h"
#include "havok/source/common/base/types/hkrefptr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void hkArrayUtil::constructWithCopy<hkFileSystem::Entry>(hkFileSystem::Entry *, int, hkFileSystem::Entry const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkStringPtr>(hkStringPtr *, int, hkStringPtr const &, hkTrait::TraitBool<0>);
template hkFileSystem::Entry const * hkAddByteOffsetConst<hkFileSystem::Entry>(hkFileSystem::Entry const *, __int64);
template hkStringPtr const * hkAddByteOffsetConst<hkStringPtr>(hkStringPtr const *, __int64);
template hkRefPtr<hkFileSystem::Iterator::Impl>::hkRefPtr();
template hkRefPtr<hkFileSystem>::hkRefPtr(hkFileSystem *);
template hkRefPtr<hkFileSystem::Iterator::Impl>::~hkRefPtr();
template hkRefPtr<hkFileSystem>::~hkRefPtr();
template void hkRefPtr<hkFileSystem::Iterator::Impl>::operator=(hkFileSystem::Iterator::Impl *);
template void hkRefPtr<hkFileSystem::Iterator::Impl>::operator=(hkRefNew<hkFileSystem::Iterator::Impl>);
template struct EmitConversion<hkRefPtr<hkFileSystem::Iterator::Impl>, hkFileSystem::Iterator::Impl *>;
template hkFileSystem::Iterator::Impl * hkRefPtr<hkFileSystem::Iterator::Impl>::operator->() const;
template hkFileSystem * hkRefPtr<hkFileSystem>::operator->() const;
template void hkArrayBase<hkFileSystem::Entry>::_pushBack(hkMemoryAllocator &, hkFileSystem::Entry const &);
template void hkArrayBase<hkStringPtr>::_pushBack(hkMemoryAllocator &, hkStringPtr const &);
template struct Emit<void (hkFileSystem::DirectoryListing::*)(const hkFileSystem::Entry &), &hkFileSystem::DirectoryListing::addEntry>;
template hkStringPtr & hkArrayBase<hkStringPtr>::back();
template struct Emit<const hkFileSystem::Entry & (hkFileSystem::Iterator::*)() const, &hkFileSystem::Iterator::current>;
template int hkArrayBase<hkFileSystem::Entry>::getCapacity() const;
template void hkArrayBase<hkStringPtr>::popBack(int);
template void hkArray<hkFileSystem::Entry, hkContainerHeapAllocator>::pushBack(hkFileSystem::Entry const &);
template void hkArray<hkStringPtr, hkContainerHeapAllocator>::pushBack(hkStringPtr const &);
template struct Emit<void (hkFileSystem::DirectoryListing::*)(hkFileSystem *), &hkFileSystem::DirectoryListing::setFs>;
template hkFileSystem::Iterator::Impl * hkRefNew<hkFileSystem::Iterator::Impl>::stealOwnership();
template hkFileSystem::Iterator::Impl * hkRefPtr<hkFileSystem::Iterator::Impl>::val() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkFileSystem::Entry(); }
void EmitCall2(void *p) { ::new (p) hkFileSystem::TimeStamp(); }
#pragma inline_depth()
