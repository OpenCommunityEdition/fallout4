#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/gamebryoenums.h"

class BSFixedString;
class NiAVObject;
class NiAVObjectPalette;

namespace `anonymous-namespace' {

class EditorMarkerRemover {
protected:
    EditorMarkerRemover();
public:
    EditorMarkerRemover(NiAVObject *);
    void Run();
    bool RemoveMarkersFromPalette();
    BSVisit::BSVisitControl operator()(NiAVObject *);
protected:
    bool RemoveMarkerFromPalette(const BSFixedString &, bool);
    void DetachFromParent(NiAVObject *);
    NiPointer<NiAVObjectPalette> spPalette;  // 0x0
    NiPointer<NiAVObject> spRoot;  // 0x8
};

}  // namespace `anonymous-namespace'

enum COLLISION_OBJECT_IGNORE_FLAGS {
    IGNORE_WEAPON_BONE = 1,
    IGNORE_FADE_NODES,
    IGNORE_ARROWS = 4,
};

namespace `anonymous-namespace' {

class CullChildMarkersFunctor {
public:
    CullChildMarkersFunctor(bool);
    BSVisit::BSVisitControl operator()(NiAVObject *);
private:
    bool bCull;  // 0x0
};

}  // namespace `anonymous-namespace'
