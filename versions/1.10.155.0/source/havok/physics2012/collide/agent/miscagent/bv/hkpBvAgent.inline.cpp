// The inline functions and templates of headers that the original's compiler wrote out for hkpBvAgent.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpCdBodyPairCollector;
class __declspec(dllexport) hkpCdPointCollector;
class __declspec(dllexport) hkpSymmetricAgentFlipBodyCollector;
class __declspec(dllexport) hkpSymmetricAgentFlipCastCollector;
class __declspec(dllexport) hkpSymmetricAgentFlipCollector;
class __declspec(dllexport) hkpBvAgent;
class __declspec(dllexport) hkpCollisionAgent;
class __declspec(dllexport) hkpFlagCdBodyPairCollector;
class __declspec(dllexport) hkpSimpleClosestContactCollector;
class __declspec(dllexport) hkpBvShape;
class __declspec(dllexport) hkContactPoint;

#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/physics2012/collide/agent/miscagent/bv/hkpbvagent.h"
#include "havok/physics2012/collide/agent/query/hkpcdbodypaircollector.h"
#include "havok/physics2012/collide/agent/util/symmetric/hkpsymmetricagentlinearcast.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/physics/contactpoint/hkcontactpoint.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;


template hkpSymmetricAgentLinearCast<hkpBvAgent>::hkpSymmetricAgentLinearCast(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpContactMgr *);

template hkpSymmetricAgentLinearCast<hkpBvAgent>::~hkpSymmetricAgentLinearCast();
template struct EmitConversion<hkPadSpu<hkpConstraintOwner *>, hkpConstraintOwner *>;
template void hkpSymmetricAgentLinearCast<hkpBvAgent>::getClosestPoints(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdPointCollector &);
template void hkpSymmetricAgentLinearCast<hkpBvAgent>::getPenetrations(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdBodyPairCollector &);

template void hkpSymmetricAgentLinearCast<hkpBvAgent>::staticGetClosestPoints(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdPointCollector &);
template void hkpSymmetricAgentLinearCast<hkpBvAgent>::staticGetPenetrations(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpCdBodyPairCollector &);
template void hkpSymmetricAgentLinearCast<hkpBvAgent>::staticLinearCast(hkpCdBody const &, hkpCdBody const &, hkpLinearCastCollisionInput const &, hkpCdPointCollector &, hkpCdPointCollector *);
template void hkpSymmetricAgentLinearCast<hkpBvAgent>::updateShapeCollectionFilter(hkpCdBody const &, hkpCdBody const &, hkpCollisionInput const &, hkpConstraintOwner &);
