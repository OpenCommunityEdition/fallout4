#pragma once
#include "bsanimation/bsanimationgraphvisitation.h"
#include "shared/misc/bipedanimdef.h"
#include "shared/sharedenums.h"

class AnimationStreamLoadGame;
class AnimationStreamSaveGame;
class hkbNode;
struct BIPOBJECT;
struct SaveBipedObjectsFunctor;

namespace `anonymous-namespace' {

class InactiveGraphCheckVisitor : public BSAnimGraphVisit::BShkbVisitor {
public:
    InactiveGraphCheckVisitor(int);
    virtual BSAnimGraphVisit::BSVisitControl Visit(hkbNode *);
    bool bIsInactive;  // 0x18
};

}  // namespace `anonymous-namespace'

struct SaveBipedObjectsFunctor {
    SaveBipedObjectsFunctor(const SaveBipedObjectsFunctor & arSaveGameStream);
    SaveBipedObjectsFunctor(AnimationStreamSaveGame & arSaveGameStream);
    bool operator()(const BIPED_OBJECT &, const BIPOBJECT &) const;
    SaveBipedObjectsFunctor & operator=(const SaveBipedObjectsFunctor &);
    AnimationStreamSaveGame & rSaveGameStream;  // 0x0
};

namespace `anonymous-namespace' {

struct LoadBipedObjectsFunctor {
private:
    LoadBipedObjectsFunctor(const `anonymous-namespace'::LoadBipedObjectsFunctor &);
public:
    LoadBipedObjectsFunctor(AnimationStreamLoadGame &);
    bool operator()(const BIPED_OBJECT &, const BIPOBJECT &) const;
private:
    `anonymous-namespace'::LoadBipedObjectsFunctor & operator=(const `anonymous-namespace'::LoadBipedObjectsFunctor &);
    AnimationStreamLoadGame & rLoadGameStream;  // 0x0
};

}  // namespace `anonymous-namespace'
