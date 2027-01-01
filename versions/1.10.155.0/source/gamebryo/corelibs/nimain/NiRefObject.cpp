#include "gamebryo/corelibs/nimain/nirefobject.h"

#ifdef BETAVERSION
void NiRefObject::BETAVERSION_TEST_ClearRefCount() {
    m_uiRefCount = 0;
}
#endif

void NiRefObject::DeleteThis() {
    delete this;
}
