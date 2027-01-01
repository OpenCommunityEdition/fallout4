// The inline functions and templates of headers that the original's compiler wrote out for DebrisInstanceNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiAVObject;
namespace NVFlex { class __declspec(dllexport) DebrisInstanceNode; }

#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsshadertextureset.h"
#include "bsshader/debrisinstancenode.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template BSTextureSet * NiPointer<BSTextureSet>::getPtr() const;
