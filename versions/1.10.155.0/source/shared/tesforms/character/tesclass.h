#pragma once
#include "shared/formcomponents/bgspropertysheet.h"
#include "shared/formcomponents/tesdescription.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/testexture.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESFile;
struct CLASS_DATA;

struct CLASS_DATA {
    int iServiceFlags;
    float fBleedoutDefault;
};

class TESClass : public TESForm, public TESFullName, public TESDescription, public TESTexture, public BGSPropertySheet {
public:
    TESClass();
    virtual ~TESClass();
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    int GetFlags();
    void SetFlags(int);
    float QBleedoutDefault() const { return data.fBleedoutDefault; }
    void SetBleedoutDefault(float);
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
private:
    CLASS_DATA *GetData();
public:
    static const unsigned int uiTypeID = CLAS_ID;
private:
    CLASS_DATA data;
};
