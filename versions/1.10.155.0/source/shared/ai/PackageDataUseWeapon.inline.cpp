// The inline functions and templates of headers that the original's compiler wrote out for PackageDataUseWeapon.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActorPackageData;
class __declspec(dllexport) UseWeaponActorPackageData;

#include "game/ai/actorpackagedata.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/ai/packagedatauseweapon.h"
#include "shared/tesforms/objects/tesobjectweap.h"

template bool BGSLoadGameBuffer::LoadFormID<TESObjectWEAP>(TESObjectWEAP *&);
