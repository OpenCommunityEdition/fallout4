#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "shared/misc/bgskeywordfunc.local.h"
#include "shared/tesforms/character/bgskeyword.h"

namespace BGSKeywordFunc {

KeywordFunctionParameters::KeywordFunctionParameters(NiAVObject *ap3D, const BGSKeyword &arKeyword) : rKeyword(arKeyword), p3D(ap3D) {}

}  // namespace BGSKeywordFunc
