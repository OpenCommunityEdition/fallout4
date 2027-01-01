// The inline functions and templates of headers that the original's compiler wrote out for BSFaceGenModel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSFaceGenModelExtraData;
namespace BSFaceGenDB { namespace TRI { class __declspec(dllexport) TriData; } }
class __declspec(dllexport) BSFaceGenModelMeshData;

#include <new>
#include "bscore/bsnonreentrantspinlock.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/facegen/bsfacegendb.h"
#include "shared/facegen/bsfacegenmodel.h"
#include "shared/facegen/bsfacegenmorphdata.h"

template BSTSmartPointer<BSFaceGenModelMeshData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSFaceGenModelMeshData, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSFaceGenModelMeshData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template NiPointer<BSFaceGenModel>::NiPointer(BSFaceGenModel *);
template NiPointer<NiGeometryData>::NiPointer();
template BSTSmartPointer<BSFaceGenModelMeshData, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template NiPointer<NiGeometryData>::~NiPointer();
template BSTSmartPointer<BSFaceGenModelMeshData, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSFaceGenModelMeshData, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSFaceGenModelMeshData, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSFaceGenModelMeshData, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSFaceGenModelMeshData, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSFaceGenModelMeshData *);
template NiPointer<BSSkin::Instance> & NiPointer<BSSkin::Instance>::operator=(BSSkin::Instance *);
template BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, ::BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>>::CArgs>, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>> & BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, ::BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>>::CArgs>, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>>::operator=(BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, ::BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>>::CArgs>, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>> const &);
template bool NiPointer<BSFaceGenMorphData>::operator!=(BSFaceGenMorphData *) const;
template bool NiPointer<BSSkin::Instance>::operator!=(BSSkin::Instance *) const;
template bool BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, ::BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>>::CArgs>, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>>::operator!=(BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, ::BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>>::CArgs> const *);
template BSFaceGenModelMeshData * BSTSmartPointer<BSFaceGenModelMeshData, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSFaceGenModelMeshData * BSTSmartPointerIntrusiveRefCount<BSFaceGenModelMeshData>::Acquire(BSFaceGenModelMeshData *);
template BSSkin::Instance * NiPointer<BSSkin::Instance>::Acquire(BSSkin::Instance *);
template void BSTSmartPointerIntrusiveRefCount<BSFaceGenModelMeshData>::Release(BSFaceGenModelMeshData *);
template void NiPointer<BSSkin::Instance>::Release(BSSkin::Instance *);
template void NiPointer<NiGeometryData>::Release(NiGeometryData *);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, bool a0, unsigned int a1, bool a2, bool a3, const char * a4) { ::new (p) BSFaceGenDB::TRI::DBTraits::ArgsType(a0, a1, a2, a3, a4); }
void EmitCall2(void *p, BSNonReentrantSpinLock & a0) { ::new (p) BSFaceGenModel::Protector(a0); }
void EmitCall3(BSFaceGenModel::Protector *p) { p->BSFaceGenModel::Protector::~Protector(); }
#pragma inline_depth()
