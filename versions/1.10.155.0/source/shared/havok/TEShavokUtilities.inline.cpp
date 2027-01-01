// The inline functions and templates of headers that the original's compiler wrote out for TEShavokUtilities.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSMaterialType;

#include "bshavok/bhkphysicssystem.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodymanager.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"

template unsigned int & hkArrayBase<unsigned int>::operator[](int);
template unsigned int const & hkArrayBase<unsigned int>::operator[](int) const;
template bhkPhysicsSystem * NiPointer<bhkPhysicsSystem>::operator->() const;
template unsigned int hkMap<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>, hkContainerHeapAllocator>::insert(unsigned short, hknpBodyManager::PropertyBuffer *);
