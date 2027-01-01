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
    const ImageSpaceBaseData & GetData() const;
    virtual bool Load(TESFile * apFile);
    virtual void InitializeData();
    void MakeDefaultInterior();
    void MakeDefaultExterior();
    BSFixedString GetImagespaceLUTTexture() const;
    ImageSpaceLUTData * GetImageSpaceLUTData(ImageSpaceLUTData * apData);
    ImageSpaceBaseData Data;  // 0x20
    TESTexture LutTexture;  // 0x78
    NiPointer<NiTexture> spLutTexture;  // 0x88
};
