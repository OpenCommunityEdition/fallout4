#pragma once
#include "bsshader/shaders/bsimagespaceshaderlensflare.h"
#include "shared/formcomponents/tesform.h"

class BGSLensFlareSprite;
class BSTArrayHeapAllocator;
class TESFile;
template <class T, class U> class BSTArray;
template <class T> class NiPointer;

class BGSLensFlare : public TESForm, public BSLensFlareRenderData {
public:
    BGSLensFlare();
    virtual ~BGSLensFlare();
    BGSLensFlareSprite *QSprite(int);
    const BSTArray<NiPointer<BGSLensFlareSprite>, BSTArrayHeapAllocator> &QSprites() const;
    BSTArray<NiPointer<BGSLensFlareSprite>, BSTArrayHeapAllocator> &QSprites();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual void ClearData();
    static const unsigned int uiTypeID = LENS_ID;
};
