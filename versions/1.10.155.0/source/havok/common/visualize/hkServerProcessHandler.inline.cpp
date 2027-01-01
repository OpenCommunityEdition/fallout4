// The inline functions and templates of headers that the original's compiler wrote out for hkServerProcessHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkProcessHandler;
class __declspec(dllexport) hkDisplaySerializeIStream;
class __declspec(dllexport) hkDisplaySerializeOStream;
class __declspec(dllexport) hkServerDebugDisplayHandler;
class __declspec(dllexport) hkCommandRouter;
class __declspec(dllexport) hkServerProcessHandler;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermultimap/hkpointermultimap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/visualize/hkcommandrouter.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/common/visualize/hkprocesshandler.h"
#include "havok/common/visualize/hkserverdebugdisplayhandler.h"
#include "havok/common/visualize/hkserverprocesshandler.h"
#include "havok/common/visualize/serialize/hkdisplayserializeistream.h"
#include "havok/common/visualize/serialize/hkdisplayserializeostream.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

template hkProcessContext ** hkMemoryAllocator::_bufAlloc<hkProcessContext *>(int &);
template void hkMemoryAllocator::_bufFree<hkProcessContext *>(void *, int);
template void hkArrayUtil::constructWithCopy<hkProcess *>(hkProcess **, int, hkProcess *const &, hkTrait::TraitBool<1>);
template hkPointerMultiMap<unsigned char, hkProcess *>::hkPointerMultiMap();
template hkPointerMultiMap<unsigned char, hkProcess *>::~hkPointerMultiMap();
template hkArray<hkProcessContext *, hkContainerHeapAllocator> & hkArray<hkProcessContext *, hkContainerHeapAllocator>::operator=(hkArray<hkProcessContext *, hkContainerHeapAllocator> const &);
template hkProcessFactory::ProcessIdPair const & hkArrayBase<hkProcessFactory::ProcessIdPair>::operator[](int) const;
template void hkArrayBase<hkProcess *>::_pushBack(hkMemoryAllocator &, hkProcess *const &);
template void hkArrayBase<hkProcessContext *>::copy(hkProcessContext **, hkProcessContext *const *, int);
template hkArrayBase<hkProcessContext *> & hkArrayBase<hkProcessContext *>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkProcessContext *> const &, hkTrait::TraitBool<1>);
template void hkArray<hkProcess *, hkContainerHeapAllocator>::pushBack(hkProcess *const &);
template void hkArrayBase<hkProcess *>::removeAt(int);
