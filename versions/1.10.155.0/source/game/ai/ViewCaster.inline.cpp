// The inline functions and templates of headers that the original's compiler wrote out for ViewCaster.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PlayerCamera;
class __declspec(dllexport) TESFurniture;
class __declspec(dllexport) ThirdPersonState;

#include "bscore/bstoptional.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actordef.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/camera/thirdpersonstate.h"
#include "game/ai/refrinteraction.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/tesforms/objects/tesfurniture.h"

template ACTOR_LIFE_STATE && std::move<ACTOR_LIFE_STATE &>(ACTOR_LIFE_STATE &);
template BSTOptional<NiPoint3>::BSTOptional<NiPoint3>();
template BSTOptional<ACTOR_LIFE_STATE>::BSTOptional(BSTOptional<ACTOR_LIFE_STATE> const &);
template BSTOptional<ACTOR_LIFE_STATE>::BSTOptional<ACTOR_LIFE_STATE>();
template BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>();
template BSTOptional<NiPoint3>::~BSTOptional<NiPoint3>();
template BSTOptional<ACTOR_LIFE_STATE>::~BSTOptional<ACTOR_LIFE_STATE>();
template BSTOptional<ACTOR_LIFE_STATE> & BSTOptional<ACTOR_LIFE_STATE>::operator=(BSTOptional<ACTOR_LIFE_STATE> const &);
template void BSTOptional<NiPoint3>::ClearValue();
template void BSTOptional<ACTOR_LIFE_STATE>::ClearValue();
template void BSTOptional<NiPoint3>::Create(NiPoint3 const &);
template void BSTOptional<ACTOR_LIFE_STATE>::Create(ACTOR_LIFE_STATE &&);
template void BSTOptional<ACTOR_LIFE_STATE>::Create(ACTOR_LIFE_STATE const &);
template void BSTOptional<NiPoint3>::DestructValue();
template void BSTOptional<ACTOR_LIFE_STATE>::DestructValue();
template void BSTOptional<NiPoint3>::OnCreated();
template void BSTOptional<ACTOR_LIFE_STATE>::OnCreated();
template void BSTOptional<NiPoint3>::OnDestructed();
template void BSTOptional<ACTOR_LIFE_STATE>::OnDestructed();
template void * BSTOptional<NiPoint3>::QBuffer();
template void const * BSTOptional<NiPoint3>::QBuffer() const;
template void * BSTOptional<ACTOR_LIFE_STATE>::QBuffer();
template void const * BSTOptional<ACTOR_LIFE_STATE>::QBuffer() const;
template bool BSTOptional<NiPoint3>::QHasValue() const;
template bool BSTOptional<ACTOR_LIFE_STATE>::QHasValue() const;
template NiPoint3 & BSTOptional<NiPoint3>::QValue();
template NiPoint3 const & BSTOptional<NiPoint3>::QValue() const;
template ACTOR_LIFE_STATE & BSTOptional<ACTOR_LIFE_STATE>::QValue();
template ACTOR_LIFE_STATE const & BSTOptional<ACTOR_LIFE_STATE>::QValue() const;
template void BSTOptional<NiPoint3>::SetValue(NiPoint3 const &);
template void BSTOptional<ACTOR_LIFE_STATE>::SetValue(ACTOR_LIFE_STATE &&);
template void BSTOptional<ACTOR_LIFE_STATE>::SetValue(ACTOR_LIFE_STATE const &);
