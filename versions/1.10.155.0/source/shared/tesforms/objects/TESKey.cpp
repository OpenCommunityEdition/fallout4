#include "shared/tesforms/objects/teskey.h"
#include "shared/tesforms/objects/tesobjectmisc.h"

TESKey::~TESKey() {
    TESObjectMISC::ClearData();
}
