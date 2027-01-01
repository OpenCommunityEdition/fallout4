#include "bscore/bsstring.h"
#include "game/magic/activeeffect.h"
#include "game/magic/activeeffect.local.h"

ActiveEffectReplaceTagsFunc::ActiveEffectReplaceTagsFunc(ActiveEffect *apEffect, const char *apBeginTagFormat, const char *apEndTagFormat) : pEffect(apEffect), pBeginTagFormat(apBeginTagFormat), pEndTagFormat(apEndTagFormat) {}
