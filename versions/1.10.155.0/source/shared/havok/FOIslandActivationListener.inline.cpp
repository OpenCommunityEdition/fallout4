// The inline functions and templates of headers that the original's compiler wrote out for FOIslandActivationListener.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSShaderManager;
struct __declspec(dllexport) hknpEvent;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/aiprocess.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"

template hkSignal2<hknpWorld *, hknpBodyId>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, void *, char const *);
template hkSignal2<hknpWorld *, hknpBodyId>::Slot * hkSignal2<hknpWorld *, hknpBodyId>::subscribe<void (*)(hknpWorld *, hknpBodyId)>(void (*)(hknpWorld *, hknpBodyId), char const *);
template hkBool hkSignal2<hknpEventHandlerInput const &, hknpEvent const &>::unsubscribe<void (*)(hknpEventHandlerInput const &, hknpEvent const &)>(void (*)(hknpEventHandlerInput const &, hknpEvent const &));
template hkBool hkSignal2<hknpWorld *, hknpBodyId>::unsubscribe<void (*)(hknpWorld *, hknpBodyId)>(void (*)(hknpWorld *, hknpBodyId));
template hkSignal2<hknpWorld *, hknpBodyId>::GlobalSlot<void (*)(hknpWorld *, hknpBodyId)>::GlobalSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, void (*)(hknpWorld *, hknpBodyId), char const *);
template hkSignal2<hknpWorld *, hknpBodyId>::GlobalSlot<void (*)(hknpWorld *, hknpBodyId)>::~GlobalSlot();
template hkSignal2<hknpWorld *, hknpBodyId>::Slot::~Slot();
template void * hkSignal2<hknpWorld *, hknpBodyId>::GlobalSlot<void (*)(hknpWorld *, hknpBodyId)>::operator new(unsigned __int64);
template void hkSignal2<hknpWorld *, hknpBodyId>::GlobalSlot<void (*)(hknpWorld *, hknpBodyId)>::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpWorld *, hknpBodyId>::Slot::operator delete(void *, unsigned __int64);
template void hkSignal2<hknpWorld *, hknpBodyId>::GlobalSlot<void (*)(hknpWorld *, hknpBodyId)>::call(hknpWorld *, hknpBodyId);
template unsigned int hkSignal2<hknpWorld *, hknpBodyId>::GlobalSlot<void (*)(hknpWorld *, hknpBodyId)>::matchMethod(void const *, int) const;
