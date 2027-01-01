// The inline functions and templates of headers that the original's compiler wrote out for AlchemyItem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IFormFactory;
class __declspec(dllexport) TESBoundObject;
class __declspec(dllexport) TESObject;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) BGSEquipType;
class __declspec(dllexport) TESTexture;
class __declspec(dllexport) ActorValue;
class __declspec(dllexport) BGSModelMaterialSwap;
class __declspec(dllexport) BGSPickupPutdownSounds;

#include "bscore/bstsingleton.h"
#include "bssystem/bsbasicstreamer.h"
#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/bgsequiptype.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/bgspickupputdownsounds.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/testexture.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/objects/tesobject.h"

template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><int>(int &) const;
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><float>(float &) const;
template ActorValue & BSTSingletonImplicit<ActorValue>::QInstance();
template BGSDefaultObjectManager & BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
