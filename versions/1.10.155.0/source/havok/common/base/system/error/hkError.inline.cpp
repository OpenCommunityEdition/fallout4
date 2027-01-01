// The inline functions and templates of headers that the original's compiler wrote out for hkError.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkBufferedStreamWriter;
class __declspec(dllexport) hkErrStream;
class __declspec(dllexport) hkReferencedObject;

#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/object/hksingleton.h"
#include "havok/common/base/system/error/hkerror.h"
#include "havok/common/base/system/io/writer/buffered/hkbufferedstreamwriter.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkError & hkSingleton<hkError>::getInstance();
template void hkRefPtr<hkStreamWriter>::setAndDontIncrementRefCount(hkStreamWriter *);
template void hkRefPtr<hkStreamWriter>::unsetAndDontDecrementRefCount();
