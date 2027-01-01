// The inline functions and templates of headers that the original's compiler wrote out for bhkMemory.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkThreadMemory;
class __declspec(dllexport) hkSolverAllocator;
class __declspec(dllexport) hkMemoryRouter;

#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/common/base/memory/allocator/solver/hksolverallocator.h"
#include "havok/source/common/base/memory/allocator/thread/hkthreadmemory.h"
#include "havok/source/common/base/memory/system/hkmemorysystem.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template int hkFlags<hkMemorySystem::FlagBits, int>::get(int) const;
