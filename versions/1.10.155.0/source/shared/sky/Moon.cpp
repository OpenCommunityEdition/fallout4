#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "game/misc/calendar.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibillboardnode.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "shared/sky/moon.h"
#include "shared/sky/sky.h"
#include "shared/sky/skyobject.h"
#include "shared/tesforms/world/tesclimate.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\Sky\\Moon.cpp"

void Moon::UpdateGameSettings(float afAngleFadeStart, float afAngleFadeEnd, float afAngleShadowEarlyFade, float afSpeed, float afZOffset,
                              unsigned int aiSize) {
    unsigned int uiSize = iSize;
    fAngleFadeStart = afAngleFadeStart;
    fAngleFadeEnd = afAngleFadeEnd;
    iSize = aiSize;
    fAngleShadowEarlyFade = afAngleShadowEarlyFade;
    fSpeed = afSpeed;
    fZOffset = afZOffset;
    if (aiSize != uiSize)
        RecreateGeometry();
}

void Moon::Init(NiNode *apSkyRoot) {
    AutoMemContext tempMemContext(MC_GAME_SKY, true, BS_FILE, 267);
    InitSkyObj(apSkyRoot);
    spMoonNode = new NiNode(0);
    spShadowNode = new NiNode(0);
    spMoonNode->SetFlags(spMoonNode->QFlags() | 2);
    spShadowNode->SetFlags(spShadowNode->QFlags() | 2);
    spMoonBaseNode = new NiBillboardNode;
    spMoonBaseNode->SetFlags(spMoonBaseNode->QFlags() | 2);
    spMoonBaseNode->SetMode(NiBillboardNode::RIGID_FACE_CENTER);
    spRoot->AttachChild(spMoonBaseNode, true);
    spMoonBaseNode->AttachChild(spShadowNode, true);
    spMoonBaseNode->AttachChild(spMoonNode, true);
    RecreateGeometry();
}

bool Moon::UpdatePhase(const Sky *apSky) {
    TESClimate *rax = apSky->GetCurrentClimate();
    if (rax) {
        if (rax->GetMoonPhaseDays()) {
            int ebx = rax->GetMoonPhaseDays();
            unsigned int res = Calendar::QInstance().GetDaysPassed() % (ebx * 8) / ebx;
            if (res != eCurrentPhase) {
                eCurrentPhase = static_cast<Phase>(res);
                return true;
            }
        }
    }
    return false;
}
