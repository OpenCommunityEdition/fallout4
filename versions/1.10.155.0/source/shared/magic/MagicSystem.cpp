#include "bscore/bsstring.h"
#include "shared/magic/magicitemtraversalfunctor.h"
#include "shared/magic/magicsystem.local.h"
#include "shared/misc/xgamesetting.h"

SettingT<GameSettingCollection> fMagicDefaultCEBarterFactor("fMagicDefaultCEBarterFactor", 1.0f);

GetMagicItemDescriptionFunctor::GetMagicItemDescriptionFunctor(BSStringT<char, -1, DynamicMemoryManagementPol> &arBuffer, const char *apBeginTagFormat, const char *apEndTagFormat) : pBuffer(&arBuffer), pBeginTagFormat(apBeginTagFormat), pEndTagFormat(apEndTagFormat), bHitDescription(false) {}
