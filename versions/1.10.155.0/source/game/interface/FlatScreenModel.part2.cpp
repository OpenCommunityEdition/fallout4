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

// @f4 0x140a02490
// BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>::EventSource<UIAdvanceMenusFunctionCompleteEvent>   bstglobalevent.h:112
namespace f4m_140a024a0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct UIAdvanceMenusFunctionCompleteEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>* DAT_145a600f8;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<UIAdvanceMenusFunctionCompleteEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<UIAdvanceMenusFunctionCompleteEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a600f8 = static_cast<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140a024a0

// @f4 0x142a779e0
// `dynamic initializer for 'sFlatModelMaterial''   flatscreenmodel.cpp:23
namespace f4m_142a779f0 {
// src: PC_PDB_2019 0x142a779f0: sFlatModelMaterial. One definition, two functions: its dynamic initializer 0x142a779f0 and its atexit
// destructor 0x142bc7c30.
SettingT<INISettingCollection> sFlatModelMaterial("sFlatModelMaterial:Interface", "Materials\\Interface\\HUDGlassFlat.BGEM");
}   // namespace f4m_142a779f0

// @f4 0x142a77a40
// `dynamic initializer for 'sFlatModelMaterial_Shadow''   flatscreenmodel.cpp:24
namespace f4m_142a77a50 {
// src: PC_PDB_2019 0x142a77a50: sFlatModelMaterial_Shadow. One definition, two functions: its dynamic initializer 0x142a77a50 and its atexit
// destructor 0x142bc7c70.
SettingT<INISettingCollection> sFlatModelMaterial_Shadow("sFlatModelMaterial_Shadow:Interface", "Materials\\Interface\\ModMenuShadow.BGEM");
}   // namespace f4m_142a77a50

// @f4 0x142a77aa0
// `dynamic initializer for 'sFlatModelMesh''   flatscreenmodel.cpp:21
namespace f4m_142a77ab0 {
// src: PC_PDB_2019 0x142a77ab0: sFlatModelMesh. One definition, two functions: its dynamic initializer 0x142a77ab0 and its atexit
// destructor 0x142bc7cb0.
SettingT<INISettingCollection> sFlatModelMesh("sFlatModelMesh:Interface", "HUDGlassFlat");
}   // namespace f4m_142a77ab0

// @f4 0x142a77b00
// `dynamic initializer for 'sFlatModelMesh_Shadow''   flatscreenmodel.cpp:22
namespace f4m_142a77b10 {
// src: PC_PDB_2019 0x142a77b10: sFlatModelMesh_Shadow. One definition, two functions: its dynamic initializer 0x142a77b10 and its atexit
// destructor 0x142bc7cf0.
SettingT<INISettingCollection> sFlatModelMesh_Shadow("sFlatModelMesh_Shadow:Interface", "HUDShadowFlat");
}   // namespace f4m_142a77b10

// @f4 0x142a77b60
// `dynamic initializer for 'sFlatModelNif16x10''   flatscreenmodel.cpp:20
namespace f4m_142a77b70 {
// src: PC_PDB_2019 0x142a77b70: sFlatModelNif16x10. One definition, two functions: its dynamic initializer 0x142a77b70 and its atexit
// destructor 0x142bc7d30.
SettingT<INISettingCollection> sFlatModelNif16x10("sFlatModelNif16x10:Interface", "Interface/Objects/HUDGlassFlat16x10.nif");
}   // namespace f4m_142a77b70

// @f4 0x142a77bc0
// `dynamic initializer for 'sFlatModelNif''   flatscreenmodel.cpp:19
namespace f4m_142a77bd0 {
// src: PC_PDB_2019 0x142a77bd0: sFlatModelNif. One definition, two functions: its dynamic initializer 0x142a77bd0 and its atexit
// destructor 0x142bc7d70.
SettingT<INISettingCollection> sFlatModelNif("sFlatModelNif:Interface", "Interface/Objects/HUDGlassFlat.nif");
}   // namespace f4m_142a77bd0

// @f4 0x142bc7b60
// `dynamic atexit destructor for 'fUIFlatModel_TranslateX''
namespace f4m_142bc7b70 {
// src: PC_PDB_2019 0x142a778a0: fUIFlatModel_TranslateX. One definition, two functions: its dynamic initializer 0x142a778a0 and its atexit
// destructor 0x142bc7b70.
SettingT<INISettingCollection> fUIFlatModel_TranslateX("fUIFlatModel_TranslateX:Interface", 0.0f);
}   // namespace f4m_142bc7b70

// @f4 0x142bc7ba0
// `dynamic atexit destructor for 'fUIFlatModel_TranslateY''
namespace f4m_142bc7bb0 {
// src: PC_PDB_2019 0x142a77910: fUIFlatModel_TranslateY. One definition, two functions: its dynamic initializer 0x142a77910 and its atexit
// destructor 0x142bc7bb0.
SettingT<INISettingCollection> fUIFlatModel_TranslateY("fUIFlatModel_TranslateY:Interface", 350.0f);
}   // namespace f4m_142bc7bb0

// @f4 0x142bc7be0
// `dynamic atexit destructor for 'fUIFlatModel_TranslateZ''
namespace f4m_142bc7bf0 {
// src: PC_PDB_2019 0x142a77980: fUIFlatModel_TranslateZ. One definition, two functions: its dynamic initializer 0x142a77980 and its atexit
// destructor 0x142bc7bf0.
SettingT<INISettingCollection> fUIFlatModel_TranslateZ("fUIFlatModel_TranslateZ:Interface", 0.0f);
}   // namespace f4m_142bc7bf0

// @f4 0x142bc7c20
// `dynamic atexit destructor for 'sFlatModelMaterial''
namespace f4m_142bc7c30 {
// src: PC_PDB_2019 0x142a779f0: sFlatModelMaterial. One definition, two functions: its dynamic initializer 0x142a779f0 and its atexit
// destructor 0x142bc7c30.
SettingT<INISettingCollection> sFlatModelMaterial("sFlatModelMaterial:Interface", "Materials\\Interface\\HUDGlassFlat.BGEM");
}   // namespace f4m_142bc7c30

// @f4 0x142bc7c60
// `dynamic atexit destructor for 'sFlatModelMaterial_Shadow''
namespace f4m_142bc7c70 {
// src: PC_PDB_2019 0x142a77a50: sFlatModelMaterial_Shadow. One definition, two functions: its dynamic initializer 0x142a77a50 and its atexit
// destructor 0x142bc7c70.
SettingT<INISettingCollection> sFlatModelMaterial_Shadow("sFlatModelMaterial_Shadow:Interface", "Materials\\Interface\\ModMenuShadow.BGEM");
}   // namespace f4m_142bc7c70

// @f4 0x142bc7ca0
// `dynamic atexit destructor for 'sFlatModelMesh''
namespace f4m_142bc7cb0 {
// src: PC_PDB_2019 0x142a77ab0: sFlatModelMesh. One definition, two functions: its dynamic initializer 0x142a77ab0 and its atexit
// destructor 0x142bc7cb0.
SettingT<INISettingCollection> sFlatModelMesh("sFlatModelMesh:Interface", "HUDGlassFlat");
}   // namespace f4m_142bc7cb0

// @f4 0x142bc7ce0
// `dynamic atexit destructor for 'sFlatModelMesh_Shadow''
namespace f4m_142bc7cf0 {
// src: PC_PDB_2019 0x142a77b10: sFlatModelMesh_Shadow. One definition, two functions: its dynamic initializer 0x142a77b10 and its atexit
// destructor 0x142bc7cf0.
SettingT<INISettingCollection> sFlatModelMesh_Shadow("sFlatModelMesh_Shadow:Interface", "HUDShadowFlat");
}   // namespace f4m_142bc7cf0

// @f4 0x142bc7d20
// `dynamic atexit destructor for 'sFlatModelNif16x10''
namespace f4m_142bc7d30 {
// src: PC_PDB_2019 0x142a77b70: sFlatModelNif16x10. One definition, two functions: its dynamic initializer 0x142a77b70 and its atexit
// destructor 0x142bc7d30.
SettingT<INISettingCollection> sFlatModelNif16x10("sFlatModelNif16x10:Interface", "Interface/Objects/HUDGlassFlat16x10.nif");
}   // namespace f4m_142bc7d30

// @f4 0x142bc7d60
// `dynamic atexit destructor for 'sFlatModelNif''
namespace f4m_142bc7d70 {
// src: PC_PDB_2019 0x142a77bd0: sFlatModelNif. One definition, two functions: its dynamic initializer 0x142a77bd0 and its atexit
// destructor 0x142bc7d70.
SettingT<INISettingCollection> sFlatModelNif("sFlatModelNif:Interface", "Interface/Objects/HUDGlassFlat.nif");
}   // namespace f4m_142bc7d70
