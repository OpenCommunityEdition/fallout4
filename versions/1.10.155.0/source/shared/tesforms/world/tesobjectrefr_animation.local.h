#pragma once
#include "bsanimation/bsanimationgraphvisitation.h"
#include "shared/misc/bipedanimdef.h"
#include "shared/sharedenums.h"

class AnimationStreamLoadGame;
class AnimationStreamSaveGame;
class hkbNode;
struct BIPOBJECT;
struct SaveBipedObjectsFunctor;

namespace {

class InactiveGraphCheckVisitor : public BSAnimGraphVisit::BShkbVisitor {
public:
    InactiveGraphCheckVisitor(int);
    virtual BSAnimGraphVisit::BSVisitControl Visit(hkbNode *);
    bool bIsInactive;
};

}

struct SaveBipedObjectsFunctor {
    SaveBipedObjectsFunctor(const SaveBipedObjectsFunctor &arSaveGameStream);
    SaveBipedObjectsFunctor(AnimationStreamSaveGame &arSaveGameStream);
    bool operator()(const BIPED_OBJECT &, const BIPOBJECT &) const;
    SaveBipedObjectsFunctor &operator=(const SaveBipedObjectsFunctor &);
    AnimationStreamSaveGame &rSaveGameStream;
};

namespace {

struct LoadBipedObjectsFunctor {
private:
    LoadBipedObjectsFunctor(const LoadBipedObjectsFunctor &);
public:
    LoadBipedObjectsFunctor(AnimationStreamLoadGame &);
    bool operator()(const BIPED_OBJECT &, const BIPOBJECT &) const;
private:
    LoadBipedObjectsFunctor &operator=(const LoadBipedObjectsFunctor &);
    AnimationStreamLoadGame &rLoadGameStream;
};

}
