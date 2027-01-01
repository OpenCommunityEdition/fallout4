#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "game/interface/pipboyobject.h"
#include "game/interface/pipboyvalue.h"

PipboyObject::PipboyObject(PipboyValue *apParent) : PipboyValue(apParent), bNewlyCreated(true) {}
