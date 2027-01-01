// The inline functions and templates of headers that the original's compiler wrote out for BGSMaterialObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiStream;
class __declspec(dllexport) BSGeometry;

#include <new>
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmaterialobject.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nishadeproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgsmaterialobject.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator>::Add<NiAlphaProperty *>(NiAlphaProperty *);
template unsigned int BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator>::Add<NiShadeProperty *>(NiShadeProperty *);
template void BSTArray<BGSMaterialObject::FILE_DATA, BSTArrayHeapAllocator>::ConstructItems<BGSMaterialObject::FILE_DATA const &>(unsigned int, unsigned int, BGSMaterialObject::FILE_DATA const &);
template void BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<NiProperty> const &>(unsigned int, unsigned int, NiPointer<NiProperty> const &);
template void BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator>::ConstructItems<NiAlphaProperty *>(unsigned int, unsigned int, NiAlphaProperty *);
template void BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator>::ConstructItems<NiShadeProperty *>(unsigned int, unsigned int, NiShadeProperty *);
template void TESDataHandler::ForEachFormOfType<BGSMaterialObject::PropertyFreeFunc>(ENUM_FORM_ID, BGSMaterialObject::PropertyFreeFunc &);
template bool TESFile::GetChunkDataStruct<BSMaterialObject::DIRECTIONAL_DATA>(BSMaterialObject::DIRECTIONAL_DATA &);
template BSTArray<BGSMaterialObject::FILE_DATA, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator>::BSTArray();
template ConcreteFormFactory<BGSMaterialObject, 130>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSMaterialObject, 130, 85, 4>::ConcreteObjectFormFactory(char const *);
template NiPointer<NiProperty>::NiPointer(NiPointer<NiProperty> const &);
template NiPointer<NiProperty>::NiPointer(NiProperty *);
template BSTArray<BGSMaterialObject::FILE_DATA, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator>::~BSTArray();
template ConcreteFormFactory<BGSMaterialObject, 130>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSMaterialObject, 130, 85, 4>::~ConcreteObjectFormFactory();
template NiPointer<NiProperty>::~NiPointer();
template BGSMaterialObject::FILE_DATA & BSTArray<BGSMaterialObject::FILE_DATA, BSTArrayHeapAllocator>::operator[](unsigned int);
template struct Emit<BSContainer::ForEachResult (BGSMaterialObject::PropertyFreeFunc::*)(TESForm *), &BGSMaterialObject::PropertyFreeFunc::operator()>;
template unsigned int BSTArray<BGSMaterialObject::FILE_DATA, BSTArrayHeapAllocator>::Add(BGSMaterialObject::FILE_DATA const &);
template unsigned int BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator>::Add(NiPointer<NiProperty> const &);
template unsigned int BSTArray<BGSMaterialObject::FILE_DATA, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BGSMaterialObject::FILE_DATA, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator>::Clear(bool);
template TESForm * ConcreteFormFactory<BGSMaterialObject, 130>::Create();
template void BSTArray<BGSMaterialObject::FILE_DATA, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template NiPointer<NiObject> const & NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject>>>::GetAt(unsigned int) const;
template ENUM_FORM_ID ConcreteFormFactory<BGSMaterialObject, 130>::GetFormID() const;
template char const * ConcreteFormFactory<BGSMaterialObject, 130>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSMaterialObject, 130, 85, 4>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSMaterialObject, 130, 85, 4>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSMaterialObject, 130, 85, 4>::GetObjectType() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BSMaterialObject::DIRECTIONAL_DATA(); }
void EmitCall2(void *p) { ::new (p) BGSMaterialObject::FILE_DATA(); }
void EmitCall3(BGSMaterialObject::FILE_DATA *p) { p->BGSMaterialObject::FILE_DATA::~FILE_DATA(); }
#pragma inline_depth()
