#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgssounddescriptor.h"

BGSSoundDescriptor::~BGSSoundDescriptor() {}

bool BGSSoundDescriptor::DoHasChildForm(const TESForm *apForm, unsigned int auiValue) const {
    return false;
}
