// The inline functions and templates of headers that the original's compiler wrote out for StartMenu_Settings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSAudioManager;
class __declspec(dllexport) BGSSoundCategory;
class __declspec(dllexport) BSInputDeviceManager;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsaudio/bsaudiomanager.h"
#include "bscore/bscoremath.h"
#include "bscore/bstoptional.h"
#include "bsdevices/bsinputdevicemanager.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/interface/menus/startmenu_settings.local.h"
#include "shared/ai/actorvalue.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgssoundcategory.h"

template void BSClamp<double>(double &, double, double);
template void TESDataHandler::ForEachFormOfType<nsStartMenu_Settings::MarkAsShownFunctor>(ENUM_FORM_ID, nsStartMenu_Settings::MarkAsShownFunctor &);
template void BSTOptional<DifficultyLevel>::Create(DifficultyLevel const &);
template void BSTOptional<DifficultyLevel>::SetValue(DifficultyLevel const &);
