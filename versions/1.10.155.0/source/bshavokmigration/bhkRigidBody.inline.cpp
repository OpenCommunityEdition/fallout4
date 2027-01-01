// The inline functions and templates of headers that the original's compiler wrote out for bhkRigidBody.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) bhkWorldObject;
class __declspec(dllexport) bhkRigidBodyCinfo;
class __declspec(dllexport) bhkRigidBody20101Cinfo;
class __declspec(dllexport) bhkRigidBody20102Cinfo;
class __declspec(dllexport) bhkRigidBody551Cinfo;
class __declspec(dllexport) bhkRigidBody610Cinfo;
class __declspec(dllexport) bhkRigidBody650Cinfo;
class __declspec(dllexport) bhkRigidBody660Cinfo;
class __declspec(dllexport) CMigrationFilter;
class __declspec(dllexport) bhkRigidBody;
class __declspec(dllexport) bhkEntity;
class __declspec(dllexport) NiStream;
class __declspec(dllexport) bhkMigrationWorld;
class __declspec(dllexport) bhkBlendCollisionObject;
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hkpEntity;
class __declspec(dllexport) hkpCollidable;
class __declspec(dllexport) hkpMotion;
class __declspec(dllexport) hkpRigidBody;
class __declspec(dllexport) hkpWorld;
class __declspec(dllexport) hkSweptTransformf;
#endif

#ifdef BETAVERSION
#include <xmmintrin.h>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/common/base/container/array/hksmallarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/math/swepttransform/hkswepttransformf.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics2012/dynamics/world/hkpworld.h"
#endif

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

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
#ifndef BETAVERSION
template unsigned int BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::Add<bhkConstraint *>(bhkConstraint *);
#endif
#ifndef BETAVERSION
template unsigned int BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::Add<bhkRefObject *>(bhkRefObject *);
#endif
#ifndef BETAVERSION
template void BSTArray<bhkConstraint *, BSScrapArrayAllocator>::ConstructItems<bhkConstraint *const &>(unsigned int, unsigned int, bhkConstraint *const &);
#endif
#ifndef BETAVERSION
template void BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::ConstructItems<bhkConstraint *>(unsigned int, unsigned int, bhkConstraint *);
#endif
#ifndef BETAVERSION
template void BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::ConstructItems<bhkRefObject *>(unsigned int, unsigned int, bhkRefObject *);
#endif
#ifndef BETAVERSION
template unsigned int Find<NiPointer<bhkRefObject>, ArrayEqualFunctor<NiPointer<bhkRefObject>, bhkRefObject *>, BSTArrayHeapAllocator, bhkRefObject *>(BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator> const &, bhkRefObject *const &, unsigned int, ArrayEqualFunctor<NiPointer<bhkRefObject>, bhkRefObject *> const &);
#endif
#ifndef BETAVERSION
template unsigned int Find<NiPointer<bhkRefObject>, BSTArrayHeapAllocator, bhkRefObject *>(BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator> const &, bhkRefObject *const &);
#endif
#ifndef BETAVERSION
template void NiBinaryStreamLoad<signed char>(NiBinaryStream &, signed char *, unsigned int);
#endif
#ifndef BETAVERSION
template void NiBinaryStreamLoad<char>(NiBinaryStream &, char *, unsigned int);
#endif
#ifndef BETAVERSION
template void NiBinaryStreamLoad<unsigned char>(NiBinaryStream &, unsigned char *, unsigned int);
#endif
#ifndef BETAVERSION
template void NiBinaryStreamLoad<unsigned short>(NiBinaryStream &, unsigned short *, unsigned int);
#endif
#ifndef BETAVERSION
template void NiBinaryStreamLoad<hkEnum<hkWorldObjectCinfo::BroadPhaseType, signed char>>(NiBinaryStream &, hkEnum<hkWorldObjectCinfo::BroadPhaseType, signed char> *, unsigned int);
#endif
#ifndef BETAVERSION
template void NiBinaryStreamLoad<hkEnum<hkpMotion::MotionType, signed char>>(NiBinaryStream &, hkEnum<hkpMotion::MotionType, signed char> *, unsigned int);
#endif
#ifndef BETAVERSION
template void NiBinaryStreamLoad<hkEnum<hkpMaterial::ResponseType, signed char>>(NiBinaryStream &, hkEnum<hkpMaterial::ResponseType, signed char> *, unsigned int);
#endif
#ifndef BETAVERSION
template void NiBinaryStreamLoad<hkEnum<hkpRigidBodyCinfo::SolverDeactivation, signed char>>(NiBinaryStream &, hkEnum<hkpRigidBodyCinfo::SolverDeactivation, signed char> *, unsigned int);
#endif
#ifndef BETAVERSION
template void NiBinaryStreamLoad<hkEnum<hkpRigidBodyCinfo_2010_2::SolverDeactivation, signed char>>(NiBinaryStream &, hkEnum<hkpRigidBodyCinfo_2010_2::SolverDeactivation, signed char> *, unsigned int);
#endif
#ifndef BETAVERSION
template void NiBinaryStreamLoad<hkEnum<hkpCollidableQualityType, signed char>>(NiBinaryStream &, hkEnum<hkpCollidableQualityType, signed char> *, unsigned int);
#endif
#ifndef BETAVERSION
template void NiBinaryStreamLoad<hkBool>(NiBinaryStream &, hkBool *, unsigned int);
#endif
#ifndef BETAVERSION
template void NiBinaryStreamLoad<hkMatrix3f>(NiBinaryStream &, hkMatrix3f *, unsigned int);
#endif
#ifndef BETAVERSION
template void NiBinaryStreamLoad<hkQuaternionf>(NiBinaryStream &, hkQuaternionf *, unsigned int);
#endif
#ifndef BETAVERSION
template void NiBinaryStreamLoad<hkVector4f>(NiBinaryStream &, hkVector4f *, unsigned int);
#endif
#ifndef BETAVERSION
template void NiBinaryStreamSave<signed char>(NiBinaryStream &, signed char const *, unsigned int);
#endif
#ifndef BETAVERSION
template void NiBinaryStreamSave<char>(NiBinaryStream &, char const *, unsigned int);
#endif
#ifndef BETAVERSION
template void NiBinaryStreamSave<unsigned short>(NiBinaryStream &, unsigned short const *, unsigned int);
#endif
#ifndef BETAVERSION
template void NiBinaryStreamSave<hkEnum<hkpMotion::MotionType, signed char>>(NiBinaryStream &, hkEnum<hkpMotion::MotionType, signed char> const *, unsigned int);
#endif
#ifndef BETAVERSION
template void NiBinaryStreamSave<hkEnum<hkpMaterial::ResponseType, signed char>>(NiBinaryStream &, hkEnum<hkpMaterial::ResponseType, signed char> const *, unsigned int);
#endif
#ifndef BETAVERSION
template void NiBinaryStreamSave<hkEnum<hkpRigidBodyCinfo::SolverDeactivation, signed char>>(NiBinaryStream &, hkEnum<hkpRigidBodyCinfo::SolverDeactivation, signed char> const *, unsigned int);
#endif
#ifndef BETAVERSION
template void NiBinaryStreamSave<hkEnum<hkpCollidableQualityType, signed char>>(NiBinaryStream &, hkEnum<hkpCollidableQualityType, signed char> const *, unsigned int);
#endif
template void NiBinaryStreamSave<hkBool>(NiBinaryStream &, hkBool const *, unsigned int);
template void NiBinaryStreamSave<hkQuaternionf>(NiBinaryStream &, hkQuaternionf const *, unsigned int);
template void NiBinaryStreamSave<hkVector4f>(NiBinaryStream &, hkVector4f const *, unsigned int);
#ifndef BETAVERSION
template void NiStreamLoadBinary<signed char>(NiStream &, signed char &);
#endif
#ifndef BETAVERSION
template void NiStreamLoadBinary<char>(NiStream &, char &);
#endif
#ifndef BETAVERSION
template void NiStreamLoadBinary<unsigned char>(NiStream &, unsigned char &);
#endif
#ifndef BETAVERSION
template void NiStreamLoadBinary<unsigned short>(NiStream &, unsigned short &);
#endif
#ifndef BETAVERSION
template void NiStreamLoadBinary<unsigned int>(NiStream &, unsigned int &);
#endif
#ifndef BETAVERSION
template void NiStreamLoadBinary<float>(NiStream &, float &);
#endif
#ifndef BETAVERSION
template void NiStreamLoadBinary<hkEnum<hkWorldObjectCinfo::BroadPhaseType, signed char>>(NiStream &, hkEnum<hkWorldObjectCinfo::BroadPhaseType, signed char> &);
#endif
#ifndef BETAVERSION
template void NiStreamLoadBinary<hkEnum<hkpMotion::MotionType, signed char>>(NiStream &, hkEnum<hkpMotion::MotionType, signed char> &);
#endif
#ifndef BETAVERSION
template void NiStreamLoadBinary<hkEnum<hkpMaterial::ResponseType, signed char>>(NiStream &, hkEnum<hkpMaterial::ResponseType, signed char> &);
#endif
#ifndef BETAVERSION
template void NiStreamLoadBinary<hkEnum<hkpRigidBodyCinfo::SolverDeactivation, signed char>>(NiStream &, hkEnum<hkpRigidBodyCinfo::SolverDeactivation, signed char> &);
#endif
#ifndef BETAVERSION
template void NiStreamLoadBinary<hkEnum<hkpRigidBodyCinfo_2010_2::SolverDeactivation, signed char>>(NiStream &, hkEnum<hkpRigidBodyCinfo_2010_2::SolverDeactivation, signed char> &);
#endif
#ifndef BETAVERSION
template void NiStreamLoadBinary<hkEnum<hkpCollidableQualityType, signed char>>(NiStream &, hkEnum<hkpCollidableQualityType, signed char> &);
#endif
template void NiStreamLoadBinary<hkBool>(NiStream &, hkBool &);
template void NiStreamLoadBinary<hkMatrix3f>(NiStream &, hkMatrix3f &);
template void NiStreamLoadBinary<hkQuaternionf>(NiStream &, hkQuaternionf &);
template void NiStreamLoadBinary<hkVector4f>(NiStream &, hkVector4f &);
template void NiStreamSaveBinary<signed char>(NiStream &, signed char const &);
template void NiStreamSaveBinary<char>(NiStream &, char const &);
template void NiStreamSaveBinary<unsigned short>(NiStream &, unsigned short const &);
template void NiStreamSaveBinary<float>(NiStream &, float const &);
#ifndef BETAVERSION
template void NiStreamSaveBinary<hkEnum<hkpMotion::MotionType, signed char>>(NiStream &, hkEnum<hkpMotion::MotionType, signed char> const &);
#endif
#ifndef BETAVERSION
template void NiStreamSaveBinary<hkEnum<hkpMaterial::ResponseType, signed char>>(NiStream &, hkEnum<hkpMaterial::ResponseType, signed char> const &);
#endif
#ifndef BETAVERSION
template void NiStreamSaveBinary<hkEnum<hkpRigidBodyCinfo::SolverDeactivation, signed char>>(NiStream &, hkEnum<hkpRigidBodyCinfo::SolverDeactivation, signed char> const &);
#endif
#ifndef BETAVERSION
template void NiStreamSaveBinary<hkEnum<hkpCollidableQualityType, signed char>>(NiStream &, hkEnum<hkpCollidableQualityType, signed char> const &);
#endif
template void NiStreamSaveBinary<hkBool>(NiStream &, hkBool const &);
template void NiStreamSaveBinary<hkQuaternionf>(NiStream &, hkQuaternionf const &);
template void NiStreamSaveBinary<hkVector4f>(NiStream &, hkVector4f const &);
#ifndef BETAVERSION
template BSScrapArray<bhkConstraint *>::BSScrapArray();
#endif
#ifndef BETAVERSION
template BSTArray<bhkConstraint *, BSScrapArrayAllocator>::BSTArray();
#endif
#ifndef BETAVERSION
template BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::BSTArray();
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<NiPointer<bhkRefObject>>::BSTArrayConstIterator(NiPointer<bhkRefObject> const *);
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<NiPointer<bhkRefObject>>::BSTArrayConstIterator(BSTArrayConstIterator<NiPointer<bhkRefObject>> const &);
#endif
#ifndef BETAVERSION
template BSTArrayIterator<NiPointer<bhkRefObject>>::BSTArrayIterator(NiPointer<bhkRefObject> *);
#endif
#ifndef BETAVERSION
template BSTArrayIterator<NiPointer<bhkRefObject>>::BSTArrayIterator(BSTArrayIterator<NiPointer<bhkRefObject>> const &);
#endif
#ifndef BETAVERSION
template NiPointer<bhkRefObject>::NiPointer(bhkRefObject *);
#endif
#ifndef BETAVERSION
template hkArray<hkWorldObjectCinfo::Property, hkContainerHeapAllocator>::hkArray();
#endif
#ifndef BETAVERSION
template hkArrayBase<hkWorldObjectCinfo::Property>::hkArrayBase();
#endif
#ifndef BETAVERSION
template hkEnum<hkWorldObjectCinfo::BroadPhaseType, signed char>::hkEnum();
#endif
#ifndef BETAVERSION
template hkEnum<hkpMotion::MotionType, signed char>::hkEnum();
#endif
#ifndef BETAVERSION
template hkEnum<hkpMaterial::ResponseType, signed char>::hkEnum(hkpMaterial::ResponseType);
#endif
#ifndef BETAVERSION
template hkEnum<hkpMaterial::ResponseType, signed char>::hkEnum();
#endif
#ifndef BETAVERSION
template hkEnum<hkpRigidBodyCinfo_2010_1::SolverDeactivation, signed char>::hkEnum();
#endif
#ifndef BETAVERSION
template hkEnum<hkpRigidBodyCinfo_2010_2::SolverDeactivation, signed char>::hkEnum();
#endif
#ifndef BETAVERSION
template hkEnum<hkpRigidBodyCinfo_551C::SolverDeactivation, signed char>::hkEnum();
#endif
#ifndef BETAVERSION
template hkEnum<hkpRigidBodyCinfo_610::SolverDeactivation, signed char>::hkEnum();
#endif
#ifndef BETAVERSION
template hkEnum<hkpRigidBodyCinfo_650::SolverDeactivation, signed char>::hkEnum();
#endif
#ifndef BETAVERSION
template hkEnum<hkpRigidBodyCinfo_660::SolverDeactivation, signed char>::hkEnum();
#endif
#ifndef BETAVERSION
template hkEnum<hkpCollidableQualityType, signed char>::hkEnum();
#endif
#ifndef BETAVERSION
template BSTArray<bhkConstraint *, BSScrapArrayAllocator>::~BSTArray();
#endif
#ifndef BETAVERSION
template BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::~BSTArray();
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<NiPointer<bhkRefObject>>::~BSTArrayConstIterator();
#endif
#ifndef BETAVERSION
template BSTArrayIterator<NiPointer<bhkRefObject>>::~BSTArrayIterator();
#endif
#ifndef BETAVERSION
template NiPointer<bhkRefObject>::~NiPointer();
#endif
#ifndef BETAVERSION
template hkArray<hkWorldObjectCinfo::Property, hkContainerHeapAllocator>::~hkArray();
#endif
#ifndef BETAVERSION
template hkArrayBase<hkWorldObjectCinfo::Property>::~hkArrayBase();
#endif
#ifndef BETAVERSION
template BSTArrayIterator<NiPointer<bhkRefObject>> const & BSTArrayIterator<NiPointer<bhkRefObject>>::operator=(BSTArrayIterator<NiPointer<bhkRefObject>> const &);
#endif
#ifndef BETAVERSION
template void hkEnum<hkpRigidBodyCinfo_2010_1::SolverDeactivation, signed char>::operator=(hkpRigidBodyCinfo_2010_1::SolverDeactivation);
#endif
#ifndef BETAVERSION
template void hkEnum<hkpRigidBodyCinfo_2010_2::SolverDeactivation, signed char>::operator=(hkpRigidBodyCinfo_2010_2::SolverDeactivation);
#endif
#ifndef BETAVERSION
template void hkEnum<hkpRigidBodyCinfo_660::SolverDeactivation, signed char>::operator=(hkpRigidBodyCinfo_660::SolverDeactivation);
#endif
#ifndef BETAVERSION
template bool NiPointer<bhkRefObject>::operator==(bhkRefObject *) const;
#endif
#ifndef BETAVERSION
template bool BSTArrayConstIterator<NiPointer<bhkRefObject>>::operator!=(BSTArrayConstIterator<NiPointer<bhkRefObject>> const &) const;
#endif
#ifndef BETAVERSION
template bhkConstraint *& BSTArray<bhkConstraint *, BSScrapArrayAllocator>::operator[](unsigned int);
#endif
#ifndef BETAVERSION
template NiPointer<bhkRefObject> & BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::operator[](unsigned int);
#endif
template hkpAction *& hkSmallArray<hkpAction *>::operator[](int);
#ifndef BETAVERSION
template struct EmitConversion<hkEnum<hkpRigidBodyCinfo_2010_1::SolverDeactivation, signed char>, hkpRigidBodyCinfo_2010_1::SolverDeactivation>;
#endif
#ifndef BETAVERSION
template struct EmitConversion<hkEnum<hkpRigidBodyCinfo_2010_2::SolverDeactivation, signed char>, hkpRigidBodyCinfo_2010_2::SolverDeactivation>;
#endif
#ifndef BETAVERSION
template struct EmitConversion<hkEnum<hkpRigidBodyCinfo_551C::SolverDeactivation, signed char>, hkpRigidBodyCinfo_551C::SolverDeactivation>;
#endif
#ifndef BETAVERSION
template struct EmitConversion<hkEnum<hkpRigidBodyCinfo_610::SolverDeactivation, signed char>, hkpRigidBodyCinfo_610::SolverDeactivation>;
#endif
#ifndef BETAVERSION
template struct EmitConversion<hkEnum<hkpRigidBodyCinfo_650::SolverDeactivation, signed char>, hkpRigidBodyCinfo_650::SolverDeactivation>;
#endif
#ifndef BETAVERSION
template struct EmitConversion<hkEnum<hkpRigidBodyCinfo_660::SolverDeactivation, signed char>, hkpRigidBodyCinfo_660::SolverDeactivation>;
#endif
#ifndef BETAVERSION
template bhkRefObject * NiPointer<bhkRefObject>::operator->() const;
#endif
#ifndef BETAVERSION
template NiPointer<bhkRefObject> & BSTArrayIterator<NiPointer<bhkRefObject>>::operator*() const;
#endif
#ifndef BETAVERSION
template BSTArrayIterator<NiPointer<bhkRefObject>> & BSTArrayIterator<NiPointer<bhkRefObject>>::operator++();
#endif
#ifndef BETAVERSION
template bool ArrayEqualFunctor<NiPointer<bhkRefObject>, bhkRefObject *>::operator()(NiPointer<bhkRefObject> const &, bhkRefObject *const &) const;
#endif
#ifndef BETAVERSION
template bhkRefObject * NiPointer<bhkRefObject>::Acquire(bhkRefObject *);
#endif
#ifndef BETAVERSION
template unsigned int BSTArray<bhkConstraint *, BSScrapArrayAllocator>::Add(bhkConstraint *const &);
#endif
#ifndef BETAVERSION
template unsigned int BSTArray<bhkConstraint *, BSScrapArrayAllocator>::AddUninitialized();
#endif
#ifndef BETAVERSION
template unsigned int BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::AddUninitialized();
#endif
#ifndef BETAVERSION
template void BSTArray<bhkConstraint *, BSScrapArrayAllocator>::Clear(bool);
#endif
#ifndef BETAVERSION
template void BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::Clear(bool);
#endif
#ifndef BETAVERSION
template void BSTArray<bhkConstraint *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
#endif
#ifndef BETAVERSION
template void BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
#endif
#ifndef BETAVERSION
template unsigned int BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<NiPointer<bhkRefObject>>);
#endif
template struct Emit<NiPoint3 & (*)(NiPoint3 &, const hkVector4f &), &HK2NIMIGRATION>;
template struct Emit<NiQuaternion & (*)(NiQuaternion &, const hkQuaternionf &), &HK2NIMIGRATION>;
template struct Emit<float (*)(float), &HK2NIMIGRATION>;
#ifndef BETAVERSION
template void BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
#endif
template struct Emit<hkQuaternionf & (*)(hkQuaternionf &, const NiQuaternion &), &NI2HKMIGRATION>;
template struct Emit<hkVector4f & (*)(hkVector4f &, const NiPoint3 &), &NI2HKMIGRATION>;
template struct Emit<float (*)(float), &NI2HKMIGRATION>;
#ifndef BETAVERSION
template void NiPointer<bhkRefObject>::Release(bhkRefObject *);
#endif
#ifndef BETAVERSION
template void BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
#endif
#ifndef BETAVERSION
template BSTArrayIterator<NiPointer<bhkRefObject>> BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<bhkRefObject>>);
#endif
#ifndef BETAVERSION
template bool BSTArray<bhkConstraint *, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
#endif
#ifndef BETAVERSION
template BSTArrayIterator<NiPointer<bhkRefObject>> BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::begin();
#endif
#ifndef BETAVERSION
template BSTArrayIterator<NiPointer<bhkRefObject>> BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::end();
#endif
template int hkSmallArray<hkpAction *>::getSize() const;
#endif
