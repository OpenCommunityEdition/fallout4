// The inline functions and templates of headers that the original's compiler wrote out for hkpStickyContactAction.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkpContactListener;
class __declspec(dllexport) hkpEntityActivationListener;
class __declspec(dllexport) hkpCollisionEvent;
#endif

#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/source/common/base/types/hkrefptr.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

#ifdef BETAVERSION
// __m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
#ifndef BETAVERSION
template hkRefPtr<hkpConstraintInstance>::hkRefPtr();
#endif
#ifndef BETAVERSION
template hkRefPtr<hkpRigidBody>::hkRefPtr(hkpRigidBody *);
#endif
#ifndef BETAVERSION
template hkRefPtr<hkpRigidBody>::hkRefPtr();
#endif
#ifndef BETAVERSION
template hkRefPtr<hkpConstraintInstance>::~hkRefPtr();
#endif
#ifndef BETAVERSION
template hkRefPtr<hkpRigidBody>::~hkRefPtr();
#endif
#ifndef BETAVERSION
template void hkRefPtr<hkpConstraintInstance>::operator=(hkpConstraintInstance *);
#endif
#ifndef BETAVERSION
template void hkRefPtr<hkpRigidBody>::operator=(hkpRigidBody *);
#endif
#ifndef BETAVERSION
template struct EmitConversion<hkRefPtr<hkpConstraintInstance>, hkpConstraintInstance *>;
#endif
#ifndef BETAVERSION
template struct EmitConversion<hkRefPtr<hkpRigidBody>, hkpRigidBody *>;
#endif
#ifndef BETAVERSION
template hkpConstraintInstance * hkRefPtr<hkpConstraintInstance>::operator->() const;
#endif
#ifndef BETAVERSION
template hkpRigidBody * hkRefPtr<hkpRigidBody>::operator->() const;
#endif
#ifndef BETAVERSION
template hkpConstraintInstance * hkRefPtr<hkpConstraintInstance>::val() const;
#endif
#ifndef BETAVERSION
template hkpRigidBody * hkRefPtr<hkpRigidBody>::val() const;
#endif
#endif
