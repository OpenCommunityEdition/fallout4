// The inline functions and templates of headers that the original's compiler wrote out for bhkNiCollisionObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) bhkWorldObject;
class __declspec(dllexport) NiCollisionObject;
class __declspec(dllexport) bhkNiCollisionObject;
#endif

#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bshavokmigration/bhkmigrationutilfunctions.h"
#include "bshavokmigration/bhknicollisionobject.local.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

#ifdef BETAVERSION
template unsigned int BSCRC32::CRC<NiObject *>(NiObject *const &, unsigned int);
template unsigned int BSCRC32::CRC<NiObject *>(NiObject *const &, unsigned int, BSIntToType<8>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, NiObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, ::BSTScatterTableDefaultKVStorage>>, 256>>::GetAt<NiObject *>(BSTScatterTableEntry<NiObject *, NiObject *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, NiObject *const &, NiObject *&) const;
template void NiBinaryStreamLoad<NiTFlags<unsigned short, bhkNiCollisionObject>>(NiBinaryStream &, NiTFlags<unsigned short, bhkNiCollisionObject> *, unsigned int);
template void NiBinaryStreamSave<NiTFlags<unsigned short, bhkNiCollisionObject>>(NiBinaryStream &, NiTFlags<unsigned short, bhkNiCollisionObject> const *, unsigned int);
template void NiStreamLoadBinary<NiTFlags<unsigned short, bhkNiCollisionObject>>(NiStream &, NiTFlags<unsigned short, bhkNiCollisionObject> &);
template void NiStreamSaveBinary<NiTFlags<unsigned short, bhkNiCollisionObject>>(NiStream &, NiTFlags<unsigned short, bhkNiCollisionObject> const &);
template NiPointer<bhkWorldObject>::NiPointer();
template NiTFlags<unsigned short, bhkNiCollisionObject>::NiTFlags();
template NiPointer<bhkWorldObject> & NiPointer<bhkWorldObject>::operator=(bhkWorldObject *);
template NiTFlags<unsigned short, bhkNiCollisionObject> & NiTFlags<unsigned short, bhkNiCollisionObject>::operator=(unsigned short const &);
template bool NiPointer<bhkWorldObject>::operator==(bhkWorldObject *) const;
template struct EmitConversion<NiTFlags<unsigned short, bhkNiCollisionObject>, unsigned short>;
template bool BSTHashMapBase<BSTHashMapTraits<NiObject *, NiObject *, NiCloningProcess::TableType<NiObject *, NiObject *>>>::GetAt(NiObject *const &, NiObject *&) const;
template BSTScatterTableEntry<NiObject *, NiObject *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, NiObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, ::BSTScatterTableDefaultKVStorage>>, 256>>::GetAt(BSTScatterTableEntry<NiObject *, NiObject *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, NiObject *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<NiObject *, NiObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, ::BSTScatterTableDefaultKVStorage>>, 256>>::GetAtImpl(NiObject *const &, NiObject *&) const;
template bool NiTFlags<unsigned short, bhkNiCollisionObject>::GetBit(unsigned short) const;
template unsigned int BSTScatterTableDefaultHashPolicy<NiObject *>::Hash(NiObject *const &) const;
template BSTScatterTableEntry<NiObject *, NiObject *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, NiObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, ::BSTScatterTableDefaultKVStorage>>, 256>>::HashToEntry(BSTScatterTableEntry<NiObject *, NiObject *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, NiObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, ::BSTScatterTableDefaultKVStorage>>, 256>>::HashToIndex(unsigned int) const;
#endif
