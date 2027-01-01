#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsshader/shaders/bsimagespaceshaderlensflare.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/bgslensflare.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\Objects\\BGSLensFlare.cpp"

BGSLensFlare::BGSLensFlare() {
    SetFormType(LENS_ID);
    FadeDistRadiusScale = 1.0f;
    ColorInfluence = 0.0f;
}

void BGSLensFlare::InitItemImpl() {
    AutoMemContext tempMemContext(MC_GAME_FORMS, true, BS_FILE, 57);
    if (!GetInitialized())
        SetInitialized(true);
}
