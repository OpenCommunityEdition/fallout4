// The inline functions and templates of headers that the original's compiler wrote out for bhkWorldObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
struct __declspec(dllexport) hkSimplePropertyValue;
class __declspec(dllexport) NiStream;
#endif

#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/properties/hksimpleproperty.h"
#endif

#ifdef BETAVERSION
template void NiBinaryStreamSave<unsigned char>(NiBinaryStream &, unsigned char const *, unsigned int);
template void NiBinaryStreamSave<int>(NiBinaryStream &, int const *, unsigned int);
template void NiStreamSaveBinary<unsigned char>(NiStream &, unsigned char const &);
template void NiStreamSaveBinary<int>(NiStream &, int const &);
template hkSimpleProperty const & hkArrayBase<hkSimpleProperty>::operator[](int) const;
#endif
