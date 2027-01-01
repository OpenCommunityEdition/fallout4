#pragma once
#include "bsshader/imagespacedata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/testexture.h"

class BSFixedString;
class NiTexture;
class TESFile;
struct ImageSpaceLUTData;

class TESImageSpace : public TESForm {
public:
    TESImageSpace();
    virtual ~TESImageSpace();
    const ImageSpaceBaseData &GetData() const { return Data; }
    virtual bool Load(TESFile *apFile);
    virtual void InitializeData();
    void MakeDefaultInterior();
    void MakeDefaultExterior();
    BSFixedString GetImagespaceLUTTexture() const;
    ImageSpaceLUTData *GetImageSpaceLUTData(ImageSpaceLUTData *apData);
    ImageSpaceBaseData Data;
    TESTexture LutTexture;
    NiPointer<NiTexture> spLutTexture;
};
