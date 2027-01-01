// The inline functions and templates of headers that the original's compiler wrote out for bhkAction.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) bhkAction;
class __declspec(dllexport) hkpAction;
#endif

#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#endif

#ifdef BETAVERSION
template void NiBinaryStreamSave<unsigned __int64>(NiBinaryStream &, unsigned __int64 const *, unsigned int);
template void NiStreamSaveBinary<unsigned __int64>(NiStream &, unsigned __int64 const &);
#endif
