#pragma once
#include "bscore/bsscraparray.h"
#include "bsmain/bspointerhandle.h"
#include "bsshader/bsshaderproperty.h"
#include "gamebryo/gamebryoenums.h"

class Actor;
class BSFaceGenNiNode;
class BSGeometry;
class NiAVObject;
class NiTexture;

namespace {

struct TextureAmalgamator : public BSShaderProperty::ForEachVisitor {
private:
    TextureAmalgamator(const TextureAmalgamator &);
public:
    TextureAmalgamator(BSScrapArray<NiTexture *> &);
    virtual int operator()(NiTexture *);
private:
    TextureAmalgamator &operator=(const TextureAmalgamator &);
public:
    BSScrapArray<NiTexture *> &TexturesA;
};

struct GeometryAndTextureCounter {
    GeometryAndTextureCounter();
    BSVisit::BSVisitControl operator()(NiAVObject *);
    BSVisit::BSVisitControl operator()(BSGeometry *);
    void Reset();
    unsigned int uiCount;
    unsigned int uiTriCount;
    unsigned int uiBoneCount;
    BSScrapArray<NiTexture *> TexturesA;
};

struct HighActorPrinters {
    HighActorPrinters(int (*)(const char *, ...));
    bool operator()(const BSPointerHandle<Actor> &);
    int (*hPrintF)(const char *, ...);
    GeometryAndTextureCounter Counter;
    bool bInSequence;
};

enum AccumDataIndices {
    AD_GEOMETRY,
    AD_TRIANGLES,
    AD_SKINNED_TRIANGLES,
    AD_TREE_TRIANGLES,
    AD_ALPHA_TRIANGLES,
    AD_LOD_TRIANGLES,
    AD_COUNT,
};

struct CollectFaceGenNodes {
    BSVisit::BSVisitControl operator()(NiAVObject *);
    BSScrapArray<BSFaceGenNiNode *> FaceGenNodesA;
};

struct OutputFaceGenNodes {
    OutputFaceGenNodes(int (*)(const char *, ...));
    BSVisit::BSVisitControl operator()(BSGeometry *);
    bool bComma;
    int (*hPrintF)(const char *, ...);
};

}  // namespace
