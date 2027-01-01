// The inline functions and templates of headers that the original's compiler wrote out for hkIArchive.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkIArchive;
#ifdef BETAVERSION
class __declspec(dllexport) hkMemoryStreamReader;
#endif

#include "havok/common/base/system/io/iarchive/hkiarchive.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"
#ifdef BETAVERSION
#include "havok/common/base/system/io/reader/memory/hkmemorystreamreader.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/common/base/system/io/reader/memory/hkmemorystreamreader.h"
#include "havok/source/common/base/types/hkrefptr.h"
#endif

#ifdef BETAVERSION
template hkRefPtr<hkStreamReader>::hkRefPtr(hkStreamReader *);
template hkRefPtr<hkStreamReader>::hkRefPtr();
template hkRefPtr<hkStreamReader>::~hkRefPtr();
template void hkRefPtr<hkStreamReader>::operator=(hkStreamReader *);
template void hkRefPtr<hkStreamReader>::operator=(hkRefNew<hkStreamReader>);
template hkStreamReader * hkRefPtr<hkStreamReader>::operator->() const;
template void hkRefPtr<hkStreamReader>::setAndDontIncrementRefCount(hkStreamReader *);
template hkStreamReader * hkRefNew<hkStreamReader>::stealOwnership();
#endif
