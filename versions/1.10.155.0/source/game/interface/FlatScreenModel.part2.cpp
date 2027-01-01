#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <new>
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x140a01cf0
// FlatScreenModel::FlatScreenModel   flatscreenmodel.cpp:38
namespace f4m_140a01d00 {
// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString(const BSFixedString& arOther);
    const char* pData;
};
// The interface's shared names.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QFlatScreenModel();
}

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};
// A source of one event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    void RegisterSink(BSTEventSink<Event>* sink);
};
// The game's global event sources.  src: PC_PDB_2019 (class name); layout src: reasoned (the list of sources at +10)
class BSTGlobalEvent {
public:
    // One global event source.  src: PC_PDB_2019 (class name); layout src: reasoned (the source at +10)
    template <class Event>
    class EventSource {
    public:
        // src: PC_PDB_2019 (bound name)
        EventSource(void* sourceList);
        uint8_t pad00[0x10];
        BSTEventSource<Event> source;   // +10
    };
    uint8_t pad00[0x10];
    uint8_t eventSources[8];   // +10
};
// The global event singleton.  src: PC_PDB_2019 (BSTGlobalEvent* pinstanceS)
extern BSTGlobalEvent* DAT_1458cec18;
struct UIAdvanceMenusFunctionCompleteEvent;
// The menu-advance event's source, made in place on first use, and its storage.  src: reasoned
extern BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>* DAT_145a600f8;
extern uint64_t DAT_145a60100[];
__forceinline BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>* GetAdvanceMenusEventSource()
{
    if (!DAT_145a600f8) {
        DAT_145a600f8 = new (DAT_145a60100) BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>(DAT_1458cec18->eventSources);
    }
    return DAT_145a600f8;
}

// The singleton base that keeps its instance in a static.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSingletonSDM {
public:
    BSTSingletonSDM() { DAT_145a600f0 = static_cast<T*>(this); }
    // src: reasoned
    bool bUnk00;
    // The instance.  src: reasoned
    static T* DAT_145a600f0;
};

class NiNode;
// A counted pointer to a scene object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    T* pObject;
};
// The engine's resource loaders.  src: PC_PDB_2019 (namespace and class names)
namespace BSResource {
    enum ErrorCode {
    };
    template <class Traits>
    class EntryDB;
    template <class Traits, class DB>
    class EntryDBTraits {
    public:
        struct CArgs;
    };
    template <class T, class Args>
    class Entry;
    // A handle to a loaded resource.  src: PC_PDB_2019 (class name); layout src: reasoned
    template <class EntryType, class DB>
    class RHandleType {
    public:
        RHandleType() : pEntry(0) {}
        EntryType* pEntry;
    };
}
// The model loader.  src: PC_PDB_2019 (namespace name)
namespace BSModelDB {
    // src: PC_PDB_2019 (class name)
    struct DBTraits {
        // How a model is loaded.  src: PC_PDB_2019 (class name); layout src: reasoned
        struct ArgsType {
            ArgsType() : uiLODFadeMult(0), uiLoadLevel(0), bPrepareAfterLoad(true), bFaceGenModel(false),
                         bPostProcess(true), bLoadTextures(true), bUseErrorMarker(true), bAllowBlocking(true) {}
            uint32_t uiLODFadeMult;
            uint32_t uiLoadLevel;
            bool bPrepareAfterLoad : 1;
            bool bFaceGenModel : 1;
            bool bPostProcess : 1;
            bool bLoadTextures : 1;
            bool bUseErrorMarker : 1;
            bool bAllowBlocking : 1;
        };
    };
    typedef BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,
        BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> >
        HandleType;
    // src: PC_PDB_2019 (bound name)
    BSResource::ErrorCode Demand(const char* apName, HandleType& arHandle, const DBTraits::ArgsType& arArgs);
}

// Whether textures may be loaded at a lower level.  src: PC_PDB_2019 (class name)
class NiTexture {
public:
    // src: PC_PDB_2019 (bound name)
    static void SetAllowDegrade(bool abAllow);
};

// How far in front a 3D menu draws.  src: PC_PDB_2019 (enum name)
enum UI_DEPTH_PRIORITY {
};
// The 3D side of the interface.  src: PC_PDB_2019 (namespace name)
namespace Interface3D {
    // Draws one 3D interface model.  src: PC_PDB_2019 (class name); layout src: reasoned
    class Renderer {
    public:
        // src: PC_PDB_2019 (bound names)
        static Renderer* Create(const BSFixedString& arName, UI_DEPTH_PRIORITY aeDepth, float afFOV, bool abAlwaysRender);
        void Enable(bool abOnlyOffscreen);
        uint8_t pad00[0x4e];
        bool bUseFullPremultAlpha;    // +4E
    };
}

// The screen size.  src: reasoned
extern uint32_t DAT_146541f68;
extern uint32_t DAT_146541f6c;
inline float Abs(float afValue) { return afValue < 0.0f ? -afValue : afValue; }
// The model paths for a 16:10 screen and for other screens.  src: reasoned
extern const char* DAT_14375ab70;
extern const char* DAT_14375ab58;

// The 3D frame model of the flat screen menus.  src: PC_PDB_2019 (class name); layout src: reasoned
class FlatScreenModel : public BSTSingletonSDM<FlatScreenModel>, public BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    FlatScreenModel();
private:
    // src: PC_PDB_2019 (bound name)
    void InitModel();
public:
    BSFixedString CustomRendererName;     // +10
    BSModelDB::HandleType hModel;         // +18
};

// Makes the renderer, loads the model for the screen's shape, and registers for the menu-advance event.
// src: PC_PDB_2019 0x140a01d00
FlatScreenModel::FlatScreenModel() : CustomRendererName(InterfaceStrings::QFlatScreenModel())
{
    Interface3D::Renderer* pRenderer = Interface3D::Renderer::Create(InterfaceStrings::QFlatScreenModel(), UI_DEPTH_PRIORITY(16),
        0.0f, true);
    pRenderer->bUseFullPremultAlpha = true;
    BSModelDB::DBTraits::ArgsType kArgs;
    NiTexture::SetAllowDegrade(false);
    if (!(Abs(1.6f - (float)DAT_146541f68 / (float)DAT_146541f6c) > 0.0001f))
        BSModelDB::Demand(DAT_14375ab70, hModel, kArgs);
    else
        BSModelDB::Demand(DAT_14375ab58, hModel, kArgs);
    InitModel();
    NiTexture::SetAllowDegrade(true);
    pRenderer->Enable(false);
    GetAdvanceMenusEventSource()->source.RegisterSink(this);
}
}   // namespace f4m_140a01d00
