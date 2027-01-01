#pragma once
#include "bscore/bsassert.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\gamebryo\\corelibs\\nimain\\NiRTTI.h"

// Gamebryo's own type information: each class has an ms_RTTI that knows the one of its base class.
class NiRTTI {
public:
    NiRTTI(const char *pcName, const NiRTTI *pkBaseRTTI);

    const char *GetName() const { return m_pcName; }
    const NiRTTI *GetBaseRTTI() const { return m_pkBaseRTTI; }

protected:
    const char *m_pcName;
    const NiRTTI *m_pkBaseRTTI;
};

#define NiImplementRootRTTI(rootclassname) const NiRTTI rootclassname::ms_RTTI(#rootclassname, 0)
#define NiImplementRTTI(classname, parentclassname) const NiRTTI classname::ms_RTTI(#classname, &parentclassname::ms_RTTI)

#define NiIsExactKindOf(classname, pkObject) classname::IsExactKindOf(&classname::ms_RTTI, pkObject)
#define NiIsKindOf(classname, pkObject) classname::IsKindOf(&classname::ms_RTTI, pkObject)
#define NiDynamicCast(classname, pkObject) ((classname *)classname::DynamicCast(&classname::ms_RTTI, pkObject))

// A cast that the caller is sure of. The beta looks.
#ifdef BETAVERSION
template <class To, class From>
inline To *NiAssertCastHelper(From *pkObject) {
    if (!pkObject)
        return 0;
    To *pkCast = NiDynamicCast(To, pkObject);
    BSASSERT(203, pkCast, "A dynamic cast failed; this would become a static cast and badness in release!");
    return pkCast;
}
#define NiAssertCast(classname, pkObject) NiAssertCastHelper<classname>(pkObject)
#else
#define NiAssertCast(classname, pkObject) ((classname *)(pkObject))
#endif
