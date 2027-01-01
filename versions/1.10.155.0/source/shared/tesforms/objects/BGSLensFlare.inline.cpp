// The inline functions and templates of headers that the original's compiler wrote out for BGSLensFlare.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSLensFlareRenderData;

#include "bscore/bstarray.h"
#include "bsshader/shaders/bsimagespaceshaderlensflare.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/bgslensflare.h"
#include "shared/tesforms/objects/bgslensflaresprite.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template unsigned int BSTArray<NiPointer<BSLensFlareSpriteRenderData>, BSTArrayHeapAllocator>::Add<BGSLensFlareSprite *>(BGSLensFlareSprite *);
template void BSTArray<NiPointer<BSLensFlareSpriteRenderData>, BSTArrayHeapAllocator>::ConstructItems<BGSLensFlareSprite *>(unsigned int, unsigned int, BGSLensFlareSprite *);
template BSTArray<NiPointer<BSLensFlareSpriteRenderData>, BSTArrayHeapAllocator>::BSTArray();
template ConcreteFormFactory<BGSLensFlare, 155>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSLensFlare, 155, 123, 6>::ConcreteObjectFormFactory(char const *);
template NiPointer<BSLensFlareSpriteRenderData>::NiPointer(BSLensFlareSpriteRenderData *);
template BSTArray<NiPointer<BSLensFlareSpriteRenderData>, BSTArrayHeapAllocator>::~BSTArray();
template ConcreteFormFactory<BGSLensFlare, 155>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSLensFlare, 155, 123, 6>::~ConcreteObjectFormFactory();
template NiPointer<BSLensFlareSpriteRenderData>::~NiPointer();
template BSLensFlareSpriteRenderData * NiPointer<BSLensFlareSpriteRenderData>::Acquire(BSLensFlareSpriteRenderData *);
template unsigned int BSTArray<NiPointer<BSLensFlareSpriteRenderData>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<NiPointer<BSLensFlareSpriteRenderData>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<BSLensFlareSpriteRenderData>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template ENUM_FORM_ID ConcreteFormFactory<BGSLensFlare, 155>::GetFormID() const;
template char const * ConcreteFormFactory<BGSLensFlare, 155>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSLensFlare, 155, 123, 6>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSLensFlare, 155, 123, 6>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSLensFlare, 155, 123, 6>::GetObjectType() const;
template void NiPointer<BSLensFlareSpriteRenderData>::Release(BSLensFlareSpriteRenderData *);

#ifdef BETAVERSION
template TESForm * ConcreteFormFactory<BGSLensFlare, 155>::Create();
#endif
