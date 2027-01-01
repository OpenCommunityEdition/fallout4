#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "shared/formcomponents/formcomponentcollection.h"

FormComponentCollection::FormComponentCollection() {
    memset(this, 0, 368);
}

FormComponentCollection::~FormComponentCollection() {}

void FormComponentCollection::ClearFormComponentArray() {
    memset(this, 0, 368);
}
