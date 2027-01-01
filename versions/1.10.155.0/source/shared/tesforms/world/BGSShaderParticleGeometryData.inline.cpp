// The inline functions and templates of headers that the original's compiler wrote out for BGSShaderParticleGeometryData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSShaderParticleGeometryData;
class __declspec(dllexport) BSEffectShaderProperty;

#include "bscore/bstarray.h"
#include "bsmain/setting.h"
#include "bsshader/bseffectshaderpropertycolorcontroller.h"
#include "bsshader/bseffectshaderpropertyfloatcontroller.h"
#include "bsshader/bslightingshaderpropertycolorcontroller.h"
#include "bsshader/bslightingshaderpropertyfloatcontroller.h"
#include "bsshader/bslightingshaderpropertyushortcontroller.h"
#include "bsshader/shaders/bseffectshaderproperty.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/world/bgsshaderparticlegeometrydata.h"

template bool TESFile::GetChunkDataArray<SETTING_VALUE>(SETTING_VALUE *, unsigned int);
template BSTArray<SETTING_VALUE, BSTArrayHeapAllocator>::BSTArray<SETTING_VALUE, BSTArrayHeapAllocator>();
template ConcreteFormFactory<BGSShaderParticleGeometryData, 59>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSShaderParticleGeometryData, 59, 88, 7>::ConcreteObjectFormFactory(char const *);
template BSTArray<BSEffectShaderPropertyColorController *, BSTArrayHeapAllocator>::~BSTArray<BSEffectShaderPropertyColorController *, BSTArrayHeapAllocator>();
template BSTArray<BSEffectShaderPropertyFloatController *, BSTArrayHeapAllocator>::~BSTArray<BSEffectShaderPropertyFloatController *, BSTArrayHeapAllocator>();
template BSTArray<BSLightingShaderPropertyColorController *, BSTArrayHeapAllocator>::~BSTArray<BSLightingShaderPropertyColorController *, BSTArrayHeapAllocator>();
template BSTArray<BSLightingShaderPropertyFloatController *, BSTArrayHeapAllocator>::~BSTArray<BSLightingShaderPropertyFloatController *, BSTArrayHeapAllocator>();
template BSTArray<BSLightingShaderPropertyUShortController *, BSTArrayHeapAllocator>::~BSTArray<BSLightingShaderPropertyUShortController *, BSTArrayHeapAllocator>();
template BSTArray<SETTING_VALUE, BSTArrayHeapAllocator>::~BSTArray<SETTING_VALUE, BSTArrayHeapAllocator>();
template ConcreteFormFactory<BGSShaderParticleGeometryData, 59>::~ConcreteFormFactory<BGSShaderParticleGeometryData, 59>();
template ConcreteObjectFormFactory<BGSShaderParticleGeometryData, 59, 88, 7>::~ConcreteObjectFormFactory<BGSShaderParticleGeometryData, 59, 88, 7>();
template NiPointer<BSGeometry> & NiPointer<BSGeometry>::operator=(BSGeometry *);
template SETTING_VALUE & BSTArray<SETTING_VALUE, BSTArrayHeapAllocator>::operator[](unsigned int);
template SETTING_VALUE const & BSTArray<SETTING_VALUE, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template void BSTArray<BSEffectShaderPropertyColorController *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSEffectShaderPropertyFloatController *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSLightingShaderPropertyColorController *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSLightingShaderPropertyFloatController *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSLightingShaderPropertyUShortController *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<SETTING_VALUE, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<SETTING_VALUE, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSEffectShaderPropertyColorController *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSEffectShaderPropertyFloatController *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSLightingShaderPropertyColorController *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSLightingShaderPropertyFloatController *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSLightingShaderPropertyUShortController *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<SETTING_VALUE, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template ENUM_FORM_ID ConcreteFormFactory<BGSShaderParticleGeometryData, 59>::GetFormID() const;
template char const * ConcreteFormFactory<BGSShaderParticleGeometryData, 59>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSShaderParticleGeometryData, 59, 88, 7>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSShaderParticleGeometryData, 59, 88, 7>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSShaderParticleGeometryData, 59, 88, 7>::GetObjectType() const;
template bool BSTArray<SETTING_VALUE, BSTArrayHeapAllocator>::SetSize(unsigned int);
