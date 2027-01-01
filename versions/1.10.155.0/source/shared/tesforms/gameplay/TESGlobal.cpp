#include "bscore/bsstring.h"
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/tesglobal.h"

TESGlobal::TESGlobal() : fValue(0.0f) {
    SetFormType(GLOB_ID);
}

namespace {

BSFixedString ValueSubTag("Value");
BSFixedString ValueIntSubTag("ValueInt");

}  // namespace
