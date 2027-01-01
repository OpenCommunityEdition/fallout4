#include "sdk/directx/include/xapobase.h"

int CXAPOParametersBase::ParametersChanged() {
    return m_pCurrentParametersInternal != 0;
}
