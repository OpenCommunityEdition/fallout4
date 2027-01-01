// The inline functions and templates of headers that the original's compiler wrote out for CombatArea.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatUtilities;
class __declspec(dllexport) CombatAreaReference;
class __declspec(dllexport) CombatAreaShape;
class __declspec(dllexport) CombatAreaStandard;
class __declspec(dllexport) CombatAreaHoldPosition;
class __declspec(dllexport) CombatController;
class __declspec(dllexport) CombatActorKilledEvent;
class __declspec(dllexport) CombatHoldPositionAreaInvalidatedEvent;
class __declspec(dllexport) CombatGroupMergedEvent;
class __declspec(dllexport) CombatArea;
class __declspec(dllexport) AITimer;

#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatarea.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatptr.h"
#include "game/ai/combat/combatthreatmap.h"
#include "game/ai/combat/combatutilities.h"

template CombatMathUtilities::GenericShape & CombatMathUtilities::GenericShape::operator=<CombatMathUtilities::Box>(CombatMathUtilities::ShapeT<CombatMathUtilities::Box> const &);
template CombatMathUtilities::GenericShape & CombatMathUtilities::GenericShape::operator=<CombatMathUtilities::Sphere>(CombatMathUtilities::ShapeT<CombatMathUtilities::Sphere> const &);
template CombatPtr::operator CombatAreaHoldPosition *() const;
template CombatDelegate<void (CombatActorKilledEvent const &)> CombatDelegateUtilities::CombatDelegateFactory1<CombatAreaHoldPosition, void, CombatActorKilledEvent const &>::CreateDelegate<&CombatAreaHoldPosition::ProcessEvent>(CombatAreaHoldPosition *);
template CombatDelegate<void (CombatGroupMergedEvent const &)> CombatDelegateUtilities::CombatDelegateFactory1<CombatAreaHoldPosition, void, CombatGroupMergedEvent const &>::CreateDelegate<&CombatAreaHoldPosition::ProcessEvent>(CombatAreaHoldPosition *);
template CombatDelegate<void (CombatHoldPositionAreaInvalidatedEvent const &)> CombatDelegateUtilities::CombatDelegateFactory1<CombatAreaHoldPosition, void, CombatHoldPositionAreaInvalidatedEvent const &>::CreateDelegate<&CombatAreaHoldPosition::ProcessEvent>(CombatAreaHoldPosition *);
template unsigned int CombatEventUtilities::GetEventID<CombatActorKilledEvent const>();
template unsigned int CombatEventUtilities::GetEventID<CombatGroupMergedEvent const>();
template unsigned int CombatEventUtilities::GetEventID<CombatHoldPositionAreaInvalidatedEvent const>();
template bool CombatEventSource::IsEventRegistered<CombatHoldPositionAreaInvalidatedEvent const>() const;
template bool CombatEventSource::Notify<CombatHoldPositionAreaInvalidatedEvent>(CombatHoldPositionAreaInvalidatedEvent const &);
template bool CombatEventSource::NotifyInternal<CombatHoldPositionAreaInvalidatedEvent const>(CombatHoldPositionAreaInvalidatedEvent const &);
template void CombatEventSource::Register<CombatActorKilledEvent const>(CombatDelegate<void (CombatActorKilledEvent const &)> const &);
template void CombatEventSource::Register<CombatGroupMergedEvent const>(CombatDelegate<void (CombatGroupMergedEvent const &)> const &);
template void CombatEventSource::Register<CombatHoldPositionAreaInvalidatedEvent const>(CombatDelegate<void (CombatHoldPositionAreaInvalidatedEvent const &)> const &);
template void CombatEventSource::Unregister<CombatActorKilledEvent const>(CombatPtr const &);
template void CombatEventSource::Unregister<CombatGroupMergedEvent const>(CombatPtr const &);
template void CombatEventSource::Unregister<CombatHoldPositionAreaInvalidatedEvent const>(CombatPtr const &);
template CombatAreaHoldPosition::Area && std::move<CombatAreaHoldPosition::Area &>(CombatAreaHoldPosition::Area &);
template CombatAreaHoldPosition::HOLD_AREA && std::move<CombatAreaHoldPosition::HOLD_AREA &>(CombatAreaHoldPosition::HOLD_AREA &);
template AutoRegisterCombatObject<CombatAreaReference>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatAreaShape>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatAreaStandard>::AutoRegisterCombatObject();
template AutoRegisterCreator<CombatAreaHoldPosition, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatAreaReference, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatAreaShape, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatAreaStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatAreaReference, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatAreaShape, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatAreaReference, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatAreaShape, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>::BSTDerivedCreator();
template CombatDelegate<void (CombatActorKilledEvent const &)>::CombatDelegate(void const *, void (*)(CombatPtr const &, CombatActorKilledEvent const &));
template CombatDelegate<void (CombatGroupMergedEvent const &)>::CombatDelegate(void const *, void (*)(CombatPtr const &, CombatGroupMergedEvent const &));
template CombatDelegate<void (CombatHoldPositionAreaInvalidatedEvent const &)>::CombatDelegate(void const *, void (*)(CombatPtr const &, CombatHoldPositionAreaInvalidatedEvent const &));
template AutoRegisterCombatObject<CombatAreaHoldPosition>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatAreaReference>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatAreaShape>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatAreaStandard>::~AutoRegisterCombatObject();
template AutoRegisterCreator<CombatAreaHoldPosition, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatAreaReference, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatAreaShape, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatAreaStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatAreaReference, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatAreaShape, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatAreaReference, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatAreaShape, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>::~BSTDerivedCreator();
template void CombatDelegate<void (CombatHoldPositionAreaInvalidatedEvent const &)>::operator()(CombatHoldPositionAreaInvalidatedEvent const &) const;
template CombatObjectBase * BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>::Create() const;
template void BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatAreaReference, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatAreaShape, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template unsigned int CombatEventT<CombatActorKilledEvent>::QEventID();
template unsigned int CombatEventT<CombatGroupMergedEvent>::QEventID();
template unsigned int CombatEventT<CombatHoldPositionAreaInvalidatedEvent>::QEventID();

#ifdef BETAVERSION
template void CombatDelegateUtilities::CombatDelegateFactory1<CombatAreaHoldPosition, void, CombatGroupMergedEvent const &>::EvaluateFunction<&CombatAreaHoldPosition::ProcessEvent>(CombatPtr const &, CombatGroupMergedEvent const &);
template void CombatDelegateUtilities::CombatDelegateFactory1<CombatAreaHoldPosition, void, CombatHoldPositionAreaInvalidatedEvent const &>::EvaluateFunction<&CombatAreaHoldPosition::ProcessEvent>(CombatPtr const &, CombatHoldPositionAreaInvalidatedEvent const &);
#endif
