// The inline functions and templates of headers that the original's compiler wrote out for hkOStream.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkArrayStreamWriter;
class __declspec(dllexport) hkMemoryTrackStreamWriter;
class __declspec(dllexport) hkMemoryTrack;
class __declspec(dllexport) hkOstream;
class __declspec(dllexport) hkMatrix3d;
class __declspec(dllexport) hkVector4d;
class __declspec(dllexport) hkSimdDouble64;
class __declspec(dllexport) hkTransformd;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/matrix/hkmatrix3d.h"
#include "havok/common/base/math/matrix/hktransformd.h"
#include "havok/common/base/math/vector/hksimddouble64.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/object/hksingleton.h"
#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/common/base/system/io/writer/array/hkarraystreamwriter.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/system/io/filesystem/hkfilesystem.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkRefPtr<hkStreamWriter>::hkRefPtr(hkStreamWriter *);
template hkRefPtr<hkStreamWriter>::hkRefPtr();
template hkRefPtr<hkStreamWriter>::~hkRefPtr();
template void hkArrayBase<char>::operator delete(void *, unsigned __int64);
template void hkRefPtr<hkStreamWriter>::operator=(hkStreamWriter *);
template void hkRefPtr<hkStreamWriter>::operator=(hkRefNew<hkStreamWriter>);
template struct EmitConversion<hkRefPtr<hkStreamWriter>, hkStreamWriter *>;
template hkStreamWriter * hkRefPtr<hkStreamWriter>::operator->() const;
template hkFileSystem & hkSingleton<hkFileSystem>::getInstance();
template int hkArrayBase<unsigned char *>::getSize() const;
template hkStreamWriter * hkRefNew<hkStreamWriter>::stealOwnership();
template hkStreamWriter * hkRefPtr<hkStreamWriter>::val() const;
