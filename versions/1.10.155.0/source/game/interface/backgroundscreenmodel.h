#pragma once
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BackgroundScreenModel;
class NiAVObject;
class NiNode;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }
namespace Interface3D { class Renderer; }

class BackgroundScreenModel : public BSTSingletonSDM<BackgroundScreenModel, BSTSingletonSDMOpStaticBuffer> {
public:
    BackgroundScreenModel();
    ~BackgroundScreenModel();
    Interface3D::Renderer * GetRenderer();
    void Show(bool Translucent, bool ForceReset);
    void Hide();
    bool QShown() const;
    void SetAttachedArtObject(NiAVObject * apObj);
protected:
    void InitModels();
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hModel;  // 0x8
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hModelTranslucent;  // 0x10
    NiPointer<NiNode> spNode;  // 0x18
    bool bShowing;  // 0x20
};
