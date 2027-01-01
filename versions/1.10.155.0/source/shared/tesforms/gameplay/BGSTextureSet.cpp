#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsshader/bsshadertextureset.h"
#include "shared/tesforms/gameplay/bgstextureset.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

void BGSTextureSet::InitItemImpl() {
    GetTexturesFromMaterial();
}

void BGSTextureSet::UnClone3D(TESObjectREFR *apRequester) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, __FILE__, __LINE__);
    ClearRequesterHandle(apRequester);
}

BSTextureSet *BGSTextureSet::GetAsShaderTextureSet() {
    if (this)
        return this;
    return 0;
}

void BGSTextureSet::ClearNullTextureSet() {
    pNullTextureSet = 0;
}

BGSTextureSet *BGSTextureSet::GetNullTextureSet() {
    return pNullTextureSet;
}
