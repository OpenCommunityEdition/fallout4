// The inline functions and templates of headers that the original's compiler wrote out for bhkRagdollTemplate.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) bhkConstraint;
class __declspec(dllexport) bhkRagdollTemplateData;
class __declspec(dllexport) bhkRagdollTemplate;
class __declspec(dllexport) bhkRigidBody;
#endif

#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "bshavokmigration/bhkmigrationutilfunctions.h"
#include "bshavokmigration/bhkragdolltemplate.local.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

#ifdef BETAVERSION
template unsigned int BSTArray<NiPointer<bhkRagdollTemplateData>, BSTArrayHeapAllocator>::Add<bhkRagdollTemplateData *>(bhkRagdollTemplateData *);
#ifndef BETAVERSION
template void BSTArray<hkConstraintCinfo *, BSTArrayHeapAllocator>::ConstructItems<hkConstraintCinfo *const &>(unsigned int, unsigned int, hkConstraintCinfo *const &);
#endif
#ifndef BETAVERSION
template void BSTArray<hkpConstraintData::ConstraintType, BSTArrayHeapAllocator>::ConstructItems<hkpConstraintData::ConstraintType const &>(unsigned int, unsigned int, hkpConstraintData::ConstraintType const &);
#endif
#ifndef BETAVERSION
template void BSTArray<NiPointer<bhkRagdollTemplateData>, BSTArrayHeapAllocator>::ConstructItems<bhkRagdollTemplateData *>(unsigned int, unsigned int, bhkRagdollTemplateData *);
#endif
#ifndef BETAVERSION
template BSTArray<hkConstraintCinfo *, BSTArrayHeapAllocator>::BSTArray();
#endif
template BSTArray<NiPointer<bhkRagdollTemplateData>, BSTArrayHeapAllocator>::BSTArray();
#ifndef BETAVERSION
template BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
#endif
template BSTArray<hkpConstraintData::ConstraintType, BSTArrayHeapAllocator>::BSTArray();
template NiPointer<bhkRagdollTemplateData>::NiPointer(bhkRagdollTemplateData *);
template NiPointer<bhkRagdollTemplateData>::NiPointer();
#ifndef BETAVERSION
template BSTArray<hkConstraintCinfo *, BSTArrayHeapAllocator>::~BSTArray();
#endif
template BSTArray<NiPointer<bhkRagdollTemplateData>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<hkpConstraintData::ConstraintType, BSTArrayHeapAllocator>::~BSTArray();
template NiPointer<bhkRagdollTemplateData>::~NiPointer();
template NiPointer<bhkRagdollTemplateData> & NiPointer<bhkRagdollTemplateData>::operator=(bhkRagdollTemplateData *);
#ifndef BETAVERSION
template hkConstraintCinfo *& BSTArray<hkConstraintCinfo *, BSTArrayHeapAllocator>::operator[](unsigned int);
#endif
template NiPointer<bhkRagdollTemplateData> & BSTArray<NiPointer<bhkRagdollTemplateData>, BSTArrayHeapAllocator>::operator[](unsigned int);
template hkpConstraintData::ConstraintType & BSTArray<hkpConstraintData::ConstraintType, BSTArrayHeapAllocator>::operator[](unsigned int);
template struct EmitConversion<NiPointer<bhkRagdollTemplateData>, bhkRagdollTemplateData *>;
template bhkRagdollTemplateData * NiPointer<bhkRagdollTemplateData>::operator->() const;
template bhkRagdollTemplateData * NiPointer<bhkRagdollTemplateData>::Acquire(bhkRagdollTemplateData *);
#ifndef BETAVERSION
template unsigned int BSTArray<hkConstraintCinfo *, BSTArrayHeapAllocator>::Add(hkConstraintCinfo *const &);
#endif
template unsigned int BSTArray<hkpConstraintData::ConstraintType, BSTArrayHeapAllocator>::Add(hkpConstraintData::ConstraintType const &);
#ifndef BETAVERSION
template unsigned int BSTArray<hkConstraintCinfo *, BSTArrayHeapAllocator>::AddUninitialized();
#endif
template unsigned int BSTArray<NiPointer<bhkRagdollTemplateData>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<hkpConstraintData::ConstraintType, BSTArrayHeapAllocator>::AddUninitialized();
#ifndef BETAVERSION
template void BSTArray<hkConstraintCinfo *, BSTArrayHeapAllocator>::Clear(bool);
#endif
template void BSTArray<NiPointer<bhkRagdollTemplateData>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<hkpConstraintData::ConstraintType, BSTArrayHeapAllocator>::Clear(bool);
#ifndef BETAVERSION
template void BSTArray<hkConstraintCinfo *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
#endif
template void BSTArray<NiPointer<bhkRagdollTemplateData>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<hkpConstraintData::ConstraintType, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
#ifndef BETAVERSION
template void BSTArray<hkConstraintCinfo *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
#endif
template void BSTArray<NiPointer<bhkRagdollTemplateData>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<hkpConstraintData::ConstraintType, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
#ifndef BETAVERSION
template bool BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
#endif
template void NiPointer<bhkRagdollTemplateData>::Release(bhkRagdollTemplateData *);
#ifndef BETAVERSION
template bool BSTArray<hkConstraintCinfo *, BSTArrayHeapAllocator>::SetSize(unsigned int);
#endif
template bool BSTArray<NiPointer<bhkRagdollTemplateData>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<hkpConstraintData::ConstraintType, BSTArrayHeapAllocator>::SetSize(unsigned int);
#endif
