// The inline functions and templates of headers that the original's compiler wrote out for BGSZoneTargetListener.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPrecisionTimeStamp;
class __declspec(dllexport) TargetEntry;
class __declspec(dllexport) ZoneEntry;
class __declspec(dllexport) BGSZoneTargetListener;
class __declspec(dllexport) hknpMotion;
class __declspec(dllexport) hkVector4f;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsprecisiontimer.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkttnode.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotion.h"
#include "shared/havok/bgszonetargetlistener.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template bhkTTNode<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::bhkTTNode(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, hknpBodyId);
template bhkTTNode<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::~bhkTTNode();
template hkBool hkEnum<hknpMaterial::TriggerType, unsigned char>::operator!=(hknpMaterial::TriggerType) const;
template bhkTTNode<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> * bhkTTNode<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::GetEntry(hknpBodyId);
template hknpBodyId bhkTTNode<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::QBodyId() const;
template void bhkTTNode<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::SetFlags(unsigned int, bool);
template void bhkTTNode<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::SetNext(bhkTTNode<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> *);
