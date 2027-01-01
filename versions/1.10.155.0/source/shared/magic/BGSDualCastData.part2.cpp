#include "f4_common.h"
#include <new>

// @f4 0x14006c280
// ConcreteFormFactory<BGSDualCastData,133>::Create   tesform.h:210
namespace f4m_14006c280 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class __declspec(novtable) TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
class TESBoundObject;
extern void TESBoundObject_ctor(TESBoundObject*);
class __declspec(novtable) TESBoundObject : public TESForm {
    unsigned char boundComponents[0x48];
public:
    TESBoundObject() { TESBoundObject_ctor(this); }
};

class BGSProjectile;
class BGSExplosion;
class TESEffectShader;
class BGSArtObject;
class BGSImpactDataSet;

struct BGSDualCastDataDEF {
    BGSProjectile* projectile;
    BGSExplosion* explosion;
    TESEffectShader* effectShader;
    BGSArtObject* hitEffectArt;
    BGSImpactDataSet* impactDataSet;
    unsigned flags;
    BGSDualCastDataDEF() : projectile(0), explosion(0), effectShader(0), hitEffectArt(0), impactDataSet(0), flags(0) {}
};

class BGSDualCastData : public TESBoundObject {
    BGSDualCastDataDEF Data;
public:
    virtual ~BGSDualCastData();
    BGSDualCastData() { formType = 133; }
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};
template<class T, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<>
// src: PC_PDB_2019 0x14006c280
TESForm* ConcreteFormFactory<BGSDualCastData, 133>::Create() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(BGSDualCastData), 0, false);
    return new (storage) BGSDualCastData;
}
}   // namespace f4m_14006c280
