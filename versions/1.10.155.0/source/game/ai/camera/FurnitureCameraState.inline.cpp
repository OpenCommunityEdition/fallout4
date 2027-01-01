// The inline functions and templates of headers that the original's compiler wrote out for FurnitureCameraState.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PlayerCamera;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/camera/playercamera.h"
#include "shared/camera/tescamera.h"

template PlayerCamera * BSBetaDyncast<PlayerCamera *, TESCamera *>(TESCamera *);
