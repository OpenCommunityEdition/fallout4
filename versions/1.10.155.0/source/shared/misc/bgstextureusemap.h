#pragma once
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsmain/bspointerhandle.h"
#include "bsshader/bsshaderproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitmap.h"
#include "gamebryo/gamebryoenums.h"

class BGSTextureUseMap;
class BSGeometry;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiNode;
class NiTexture;
class TESForm;
class TESObjectREFR;
struct TEX_USER_DATA;

struct TEX_USER_DATA {
    ~TEX_USER_DATA();
    NiPointer<NiTexture> spTexture;
    unsigned long ulTextureSize;
    BSTArray<TESForm *> UserList;
};

class BGSTextureUseMap {
public:
    class TextureUse : public BSShaderProperty::ForEachVisitor {
    public:
        TextureUse(BGSTextureUseMap *apTextureUseMap, TESForm *apForm) : pTextureUseMap(apTextureUseMap), pForm(apForm) {}
        BSVisit::BSVisitControl operator()(BSGeometry *apTexture);
        virtual int operator()(NiTexture *apTexture);
        BGSTextureUseMap *pTextureUseMap;
        TESForm *pForm;
    };
    ~BGSTextureUseMap();
    void CollectTexUseData(NiNode *apNode, TESForm *apDefaultUser, bool abCheckActors);
    void CollectTexUseDataRecursive(NiAVObject *ap3D, bool abCheckActors);
    void ClearAllTexUseData();
    void AddTexUse(NiTexture *apTex, unsigned __int64 auiMemorySize, TESForm *apForm);
    unsigned long GetTotalTextureSize();
    bool WriteToFile(const char *apFilename);
    bool LoadFromFile(const char *apFilename);
    void CollectTextureUseDataForLoadedArea(bool abCheckActors);
    NiTMap<NiTexture *, TEX_USER_DATA *> *QUserMap();
protected:
    TESForm *pDefaultUser;
    NiTMap<NiTexture *, TEX_USER_DATA *> UserMap;
};

class BGSTextureSearch : private BSShaderProperty::ForEachVisitor {
public:
    class ForEachRefVisitor {
    public:
        virtual ~ForEachRefVisitor();
        virtual BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR> &, const BSPointerHandle<TESObjectREFR> &) = 0;
        ForEachRefVisitor();
    };
    BGSTextureSearch(NiTexture *apTexture) : spTexture(apTexture) {}
    virtual ~BGSTextureSearch() {}
    virtual int operator()(NiTexture *apObject);
    BSVisit::BSVisitControl operator()(NiAVObject *apObject);
    void ForEach(BGSTextureSearch::ForEachRefVisitor &arFunctor) { ObjectMap.ForEach(arFunctor); }
    unsigned int Run(NiAVObject *apObject);
    unsigned int QCount() const;
    const bool QObject(BSPointerHandle<TESObjectREFR> aObject) const;
    void Add(BSPointerHandle<TESObjectREFR> aObject);
protected:
    static BSPointerHandle<TESObjectREFR> FindTESObjectREFR(NiAVObject *apObject);
    NiPointer<NiTexture> spTexture;
    BSTHashMap<BSPointerHandle<TESObjectREFR>, BSPointerHandle<TESObjectREFR> > ObjectMap;
};
