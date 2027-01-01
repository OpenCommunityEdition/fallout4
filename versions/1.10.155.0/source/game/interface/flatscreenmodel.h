#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"

class FlatScreenModel;
class NiNode;
struct UIAdvanceMenusFunctionCompleteEvent;
template <class T> class BSTEventSource;
template <class T> class NiPointer;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }
namespace Interface3D { class Renderer; }

class FlatScreenModel : public BSTSingletonSDM<FlatScreenModel, BSTSingletonSDMOpStaticBuffer>,
        private BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> {
public:
    FlatScreenModel();
    virtual ~FlatScreenModel();
    const BSFixedString &Get3DRendererName() const { return CustomRendererName; }
private:
    virtual BSEventNotifyControl ProcessEvent(const UIAdvanceMenusFunctionCompleteEvent &,
                                              BSTEventSource<UIAdvanceMenusFunctionCompleteEvent> *);
    Interface3D::Renderer *GetRenderer();
    void InitModel();
    BSFixedString CustomRendererName;
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hModel;
};
