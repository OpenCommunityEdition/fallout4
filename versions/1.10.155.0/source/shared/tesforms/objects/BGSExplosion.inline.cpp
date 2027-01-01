// The inline functions and templates of headers that the original's compiler wrote out for BGSExplosion.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSExplosion;
class __declspec(dllexport) Explosion;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsbasicstreamer.h"
#include "game/ai/combat/explosion.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/bgsexplosion.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#ifdef BETAVERSION
#include "shared/tesforms/objects/bgsexplosion.local.h"
#endif

template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><SOUND_LEVEL>(SOUND_LEVEL &) const;
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><STAGGER_MAGNITUDE>(STAGGER_MAGNITUDE &) const;
template bool TESFile::GetChunkDataStructStream<BGSExplosionData>(BGSExplosionData &);
template bool TESForm::InitItemT<TESBoundObject>(TESBoundObject *&, unsigned int &);
template ConcreteFormFactory<BGSExplosion, 90>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSExplosion, 90, 34, 6>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSExplosion, 90>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSExplosion, 90, 34, 6>::~ConcreteObjectFormFactory();
template TESForm * ConcreteFormFactory<BGSExplosion, 90>::Create();
template ENUM_FORM_ID ConcreteFormFactory<BGSExplosion, 90>::GetFormID() const;
template char const * ConcreteFormFactory<BGSExplosion, 90>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSExplosion, 90, 34, 6>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSExplosion, 90, 34, 6>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSExplosion, 90, 34, 6>::GetObjectType() const;
