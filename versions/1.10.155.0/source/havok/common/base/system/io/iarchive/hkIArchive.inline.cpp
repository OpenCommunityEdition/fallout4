// The inline functions and templates of headers that the original's compiler wrote out for hkIArchive.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkMemoryStreamReader;
class __declspec(dllexport) hkIArchive;
#endif

#ifdef BETAVERSION
#include "havok/common/base/system/io/iarchive/hkiarchive.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"
#include "havok/source/common/base/system/io/reader/memory/hkmemorystreamreader.h"
#include "havok/source/common/base/types/hkrefptr.h"
#endif

#ifdef BETAVERSION
template hkRefPtr<hkStreamReader>::hkRefPtr(hkStreamReader *);
template hkRefPtr<hkStreamReader>::hkRefPtr<hkStreamReader>();
template hkRefPtr<hkStreamReader>::~hkRefPtr<hkStreamReader>();
template void hkRefPtr<hkStreamReader>::operator=(hkStreamReader *);
template void hkRefPtr<hkStreamReader>::operator=(hkRefNew<hkStreamReader>);
template hkStreamReader * hkRefPtr<hkStreamReader>::operator->() const;
template void hkRefPtr<hkStreamReader>::setAndDontIncrementRefCount(hkStreamReader *);
template hkStreamReader * hkRefNew<hkStreamReader>::stealOwnership();
#endif
