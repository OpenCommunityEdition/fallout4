#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/tesobjectanio.h"

TESObjectANIO::TESObjectANIO() {
    SetFormType(ANIO_ID);
    UnloadEventName = BSFixedString::QEmptyString();
}

TESObjectANIO::~TESObjectANIO() {
    TESForm::ClearData();
}
