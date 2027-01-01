// The inline functions and templates of headers that the original's compiler wrote out for HUDRolloverModel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsstring.h"
#include "bscore/bstoptional.h"
#include "bscore/bstvalueevent.h"
#include "bsdevices/usereventdefines.h"
#include "game/ai/actordef.h"
#include "game/gameenums.h"
#include "game/interface/menus/hudtypes.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"

template void BSSwap<char *>(char *&, char *&);
template char *&& std::move<char *&>(char *&);
template BSStringT<char, -1, DynamicMemoryManagementPol> && std::move<BSStringT<char, -1, DynamicMemoryManagementPol> &>(BSStringT<char, -1, DynamicMemoryManagementPol> &);
template BSTOptional<BGSLocalizedString> && std::move<BSTOptional<BGSLocalizedString> &>(BSTOptional<BGSLocalizedString> &);
template BGSObjectInstance && std::move<BGSObjectInstance &>(BGSObjectInstance &);
template CrosshairMode && std::move<CrosshairMode &>(CrosshairMode &);
template UserEvents::INPUT_CONTEXT_ID && std::move<UserEvents::INPUT_CONTEXT_ID &>(UserEvents::INPUT_CONTEXT_ID &);
template BSTOptional<BSStringT<char, -1, DynamicMemoryManagementPol>>::BSTOptional<BSStringT<char, -1, DynamicMemoryManagementPol>>();
template BSTOptional<BSTOptional<BGSLocalizedString>>::BSTOptional<BSTOptional<BGSLocalizedString>>();
template BSTOptional<BGSLocalizedString>::BSTOptional(BSTOptional<BGSLocalizedString> const &);
template BSTOptional<BGSLocalizedString>::BSTOptional<BGSLocalizedString>();
template BSTOptional<BGSObjectInstance>::BSTOptional<BGSObjectInstance>();
template BSTOptional<COMMAND_TYPE>::BSTOptional(BSTOptional<COMMAND_TYPE> const &);
template BSTOptional<COMMAND_TYPE>::BSTOptional<COMMAND_TYPE>();
template BSTOptional<CrosshairMode>::BSTOptional(CrosshairMode const &);
template BSTOptional<UserEvents::INPUT_CONTEXT_ID>::BSTOptional<UserEvents::INPUT_CONTEXT_ID>();
template BSTOptional<MultiActivateRolloverMode>::BSTOptional(BSTOptional<MultiActivateRolloverMode> const &);
template BSTValueEvent<CrosshairMode>::BSTValueEvent(CrosshairMode const &);
template BSTValueEvent<CrosshairMode>::BSTValueEvent<CrosshairMode>();
template BSTOptional<BSTOptional<BGSLocalizedString>>::~BSTOptional<BSTOptional<BGSLocalizedString>>();
