#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"

BaseFormComponent *GetComponentsALCH(TESForm *apForm, unsigned int auiType) {
    if (auiType == 0x53554343 && apForm)
        return &apForm[12];
    return 0;
}
