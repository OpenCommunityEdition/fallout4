// The inline functions and templates of headers that the original's compiler wrote out for BGSProjectile.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProjectile;
class __declspec(dllexport) TESObjectWEAP;
class __declspec(dllexport) Projectile;
class __declspec(dllexport) BGSCollisionLayer;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/combat/projectile.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgscollisionlayer.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#ifdef BETAVERSION
#include "shared/misc/bgsjsonutil.h"
#include "shared/tesforms/objects/bgsprojectile.local.h"
#endif

template unsigned int BSLimit<unsigned int>(unsigned int, unsigned int, unsigned int);
template bool TESFile::GetChunkDataStructStream<BGSProjectileData>(BGSProjectileData &);
template bool TESForm::InitItemT<BGSCollisionLayer>(BGSCollisionLayer *&, unsigned int &);
template bool TESForm::InitItemT<BGSCollisionLayer>(BGSCollisionLayer *&, unsigned int &, TESForm *);
template bool TESForm::InitItemT<TESObjectWEAP>(TESObjectWEAP *&, unsigned int &);
template bool TESForm::InitItemT<TESObjectWEAP>(TESObjectWEAP *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSCollisionLayer, TESForm::DefaultFormIDResolver<BGSCollisionLayer>>(BGSCollisionLayer *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<TESObjectWEAP, TESForm::DefaultFormIDResolver<TESObjectWEAP>>(TESObjectWEAP *&, unsigned int &, TESForm *);
template ConcreteFormFactory<BGSProjectile, 51>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSProjectile, 51, 32, 6>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSProjectile, 51>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSProjectile, 51, 32, 6>::~ConcreteObjectFormFactory();
template BGSCollisionLayer * TESForm::DefaultFormIDResolver<BGSCollisionLayer>::operator()(unsigned int &);
template TESObjectWEAP * TESForm::DefaultFormIDResolver<TESObjectWEAP>::operator()(unsigned int &);
template TESForm * ConcreteFormFactory<BGSProjectile, 51>::Create();
template ENUM_FORM_ID ConcreteFormFactory<BGSProjectile, 51>::GetFormID() const;
template char const * ConcreteFormFactory<BGSProjectile, 51>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSProjectile, 51, 32, 6>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSProjectile, 51, 32, 6>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSProjectile, 51, 32, 6>::GetObjectType() const;
