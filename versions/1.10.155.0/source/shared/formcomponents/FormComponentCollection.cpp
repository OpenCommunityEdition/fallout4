#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/formcomponentcollection.h"
#include "shared/formcomponents/tesform.h"

FormComponentCollection::FormComponentCollection() {
    memset(this, 0, 368);
}

FormComponentCollection::~FormComponentCollection() {}

void FormComponentCollection::ClearFormComponentArray() {
    memset(this, 0, 368);
}

void FormComponentCollection::InitializeDataAllComponents() {
    for (unsigned int i = 0; i < 46; ++i) {
        if (pFCArray[i])
            pFCArray[i]->InitializeDataComponent();
    }
}

void FormComponentCollection::ClearDataAllComponents() {
    for (unsigned int i = 0; i < 46; ++i) {
        if (pFCArray[i])
            pFCArray[i]->ClearDataComponent();
    }
}

void FormComponentCollection::InitAllComponents(TESForm *apOwner) {
    if (apOwner) {
        for (unsigned int i = 0; i < 46; ++i) {
            if (pFCArray[i])
                pFCArray[i]->InitComponent(apOwner);
        }
    }
}
