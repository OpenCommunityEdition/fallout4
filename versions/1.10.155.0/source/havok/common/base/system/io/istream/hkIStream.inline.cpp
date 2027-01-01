// The inline functions and templates of headers that the original's compiler wrote out for hkIStream.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMemoryStreamReader;
class __declspec(dllexport) hkMemoryTrackStreamReader;
class __declspec(dllexport) hkIstream;

#include "havok/common/base/system/io/istream/hkistream.h"
#include "havok/common/base/system/io/reader/memory/hkmemorystreamreader.h"
#include "havok/common/base/system/io/writer/array/hkarraystreamwriter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"
#include "havok/source/common/base/system/io/reader/memory/hkmemorystreamreader.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkRefPtr<hkStreamReader>::hkRefPtr(hkStreamReader *);
template hkRefPtr<hkStreamReader>::hkRefPtr();
template hkRefPtr<hkStreamReader>::~hkRefPtr();
template void hkRefPtr<hkStreamReader>::operator=(hkStreamReader *);
template void hkRefPtr<hkStreamReader>::operator=(hkRefNew<hkStreamReader>);
template hkStreamReader * hkRefPtr<hkStreamReader>::operator->() const;
template void hkRefPtr<hkStreamReader>::setAndDontIncrementRefCount(hkStreamReader *);
template hkStreamReader * hkRefNew<hkStreamReader>::stealOwnership();
