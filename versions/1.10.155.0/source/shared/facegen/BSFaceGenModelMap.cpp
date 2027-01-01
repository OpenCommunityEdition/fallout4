#include "bscore/bsreadwritelock.h"
#include "bscore/bsthashmap.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/facegen/bsfacegenmanager.h"
#include "shared/facegen/bsfacegenmodel.h"

BSFaceGenModelMap::Entry::Entry(BSFaceGenModel *apModel, unsigned __int64 auiTime) : spModel(apModel), uiTime(auiTime) {}

BSFaceGenModelMap::BSFaceGenModelMap() : bHasFaceGenData(false) {}

BSFaceGenModelMap::~BSFaceGenModelMap() {}
