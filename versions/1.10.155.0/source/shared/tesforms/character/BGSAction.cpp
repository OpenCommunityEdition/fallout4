#include "shared/tesforms/character/bgsaction.h"
#include "shared/tesforms/character/bgskeyword.h"

BGSAction::~BGSAction() {
    BGSKeyword::ClearData();
}
