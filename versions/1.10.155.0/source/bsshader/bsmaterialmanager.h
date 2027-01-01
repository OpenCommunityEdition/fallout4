#pragma once
#include "bscore/bscoremath.h"
#include "bscore/bstsingleton.h"

class BSMaterialManager;
class BSShaderMaterial;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BSMaterialManager : public BSTSingletonSDM<BSMaterialManager, BSTSingletonSDMOpStaticBuffer> {
public:
    BSMaterialManager();
    ~BSMaterialManager();
    BSShaderMaterial * RegisterMaterial(BSShaderMaterial * apMaterial, bool abForceUnique, bool abDefaultGlowmap);
    void UnregisterMaterial(BSShaderMaterial * apMaterial);
private:
    BSShaderMaterial ** ppTable;  // 0x8
    unsigned int TableSize;  // 0x10
    unsigned int Active;  // 0x14
    unsigned int MaxActive;  // 0x18
    BSTAtomicValue<unsigned int> UniqueCounter;  // 0x1c
    BSTAtomicValue<volatile unsigned int> Ctrl;  // 0x20
#ifdef BETAVERSION
public:
    const BSShaderMaterial *QMaterial(const unsigned int auiHash) const;
    unsigned int PrintAllMaterials();
#endif
};
