#include "bsanimation/bsanimationgraphmanager.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/animation/animationobjects.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "shared/animation/simpleanimationgraphmanagerholder.local.h"
#include "shared/fileio/modelloader.h"
#include "shared/tesforms/world/tesobjectrefr.h"

AnimationObject::AnimationObject() : pTESAnimObject(0), BackupCheckOnRelease(0), bAttachVisible(false), bLoadOnFinishLoadSave(false) {
}

AnimationObjects::AnimationObjects() {
    iInputLayerID = 0x7FFFFFFF;
}
