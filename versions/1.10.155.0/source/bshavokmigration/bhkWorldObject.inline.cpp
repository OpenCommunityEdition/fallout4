// The inline functions and templates of headers that the original's compiler wrote out for bhkWorldObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
struct __declspec(dllexport) hkSimplePropertyValue;
class __declspec(dllexport) bhkShape;
class __declspec(dllexport) bhkWorldObject;
class __declspec(dllexport) NiStream;
class __declspec(dllexport) CMigrationFilter;
class __declspec(dllexport) hkSerializableCinfo;
#endif

#ifdef BETAVERSION
#include "bscore/bstsingleton.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/properties/hksimpleproperty.h"
#endif

#ifdef BETAVERSION
template void NiBinaryStreamSave<unsigned char>(NiBinaryStream &, unsigned char const *, unsigned int);
template void NiBinaryStreamSave<int>(NiBinaryStream &, int const *, unsigned int);
#ifndef BETAVERSION
template void NiBinaryStreamSave<hkEnum<hkWorldObjectCinfo::BroadPhaseType, signed char>>(NiBinaryStream &, hkEnum<hkWorldObjectCinfo::BroadPhaseType, signed char> const *, unsigned int);
#endif
template void NiStreamSaveBinary<unsigned char>(NiStream &, unsigned char const &);
template void NiStreamSaveBinary<int>(NiStream &, int const &);
#ifndef BETAVERSION
template void NiStreamSaveBinary<hkEnum<hkWorldObjectCinfo::BroadPhaseType, signed char>>(NiStream &, hkEnum<hkWorldObjectCinfo::BroadPhaseType, signed char> const &);
#endif
#ifndef BETAVERSION
template void hkArrayUtil::destruct<hkWorldObjectCinfo::Property>(hkWorldObjectCinfo::Property *, int, hkTrait::TraitBool<0>);
#endif
#ifndef BETAVERSION
template void hkEnum<hkWorldObjectCinfo::BroadPhaseType, signed char>::operator=(hkWorldObjectCinfo::BroadPhaseType);
#endif
template hkSimpleProperty const & hkArrayBase<hkSimpleProperty>::operator[](int) const;
#ifndef BETAVERSION
template bhkMigrationCollisionFilter & BSTSingletonSDM<bhkMigrationCollisionFilter, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
#endif
#ifndef BETAVERSION
template bhkMigrationCollisionFilter & BSTSingletonSDMBase<BSTSDMTraits<bhkMigrationCollisionFilter, BSTSingletonSDMOpStaticBuffer<bhkMigrationCollisionFilter>>>::QInstance();
#endif
#ifndef BETAVERSION
template void hkArrayBase<hkWorldObjectCinfo::Property>::_clearAndDeallocate(hkMemoryAllocator &);
#endif
#ifndef BETAVERSION
template void hkArrayBase<hkWorldObjectCinfo::Property>::_setDataUnchecked(hkWorldObjectCinfo::Property *, int, int);
#endif
#ifndef BETAVERSION
template void hkArrayBase<hkWorldObjectCinfo::Property>::clear();
#endif
#ifndef BETAVERSION
template void hkArray<hkWorldObjectCinfo::Property, hkContainerHeapAllocator>::clearAndDeallocate();
#endif
#ifndef BETAVERSION
template int hkArrayBase<hkWorldObjectCinfo::Property>::getCapacity() const;
#endif
#ifndef BETAVERSION
template int hkArrayBase<hkWorldObjectCinfo::Property>::getCapacityAndFlags() const;
#endif
#ifndef BETAVERSION
template int hkArrayBase<hkWorldObjectCinfo::Property>::getSize() const;
#endif
#endif
