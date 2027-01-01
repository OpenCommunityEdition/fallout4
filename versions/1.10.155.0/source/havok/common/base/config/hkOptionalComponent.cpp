#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/config/hkoptionalcomponent.h"

extern hkOptionalComponent *s_components;

const hkOptionalComponent *hkOptionalComponent::getFirstComponent() {
    return s_components;
}

void hkOptionalComponent::request() {
    m_isRequested = true;
    if (m_onLink)
        m_onLink();
    if (m_funcPtr)
        *m_funcPtr = m_func;
}
