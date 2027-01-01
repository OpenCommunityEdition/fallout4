#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/niformarray.h"

TESForm *NiFormArray::GetFormAt(unsigned int aiIndex) const {
    if (aiIndex < m_uiSize)
        return m_pBase[aiIndex];
    return 0;
}
