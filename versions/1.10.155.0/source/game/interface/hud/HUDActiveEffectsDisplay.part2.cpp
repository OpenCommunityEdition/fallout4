#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x140a08570
// HUDActiveEffectsDisplay::~HUDActiveEffectsDisplay
namespace f4m_140a08580 {
class BSFixedStringCS {
public:
    ~BSFixedStringCS();

    const char* data;
};

class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();

    uint8_t pad08[0xA8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    ~BSTArray();

    Allocator allocator;
    BSTArrayBase base;
};

struct PlayerActiveEffectIconsEvent;

template <class EventT>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

template <class EventT>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<EventT>* apSink);
};

struct GlobalPlayerActiveEffectIconsEventSource {
    uint8_t pad00[0x10];
    BSTEventSource<PlayerActiveEffectIconsEvent> source;
};

extern GlobalPlayerActiveEffectIconsEventSource* DAT_145a60368;

template <class EventT>
class BSTValueEventSink : public BSTEventSink<EventT> {
public:
    virtual ~BSTValueEventSink() {
        if (DAT_145a60368) {
            DAT_145a60368->source.UnregisterSink(this);
        }
        if (bValid) {
            bValid = false;
        }
    }

    uint8_t pad08[0x20];
    bool bValid;
    uint8_t pad29[0x17];
};

class HUDComponentBase {
public:
    virtual ~HUDComponentBase();

    uint8_t pad08[0xF0];
};

class __declspec(novtable) HUDActiveEffectsDisplay : public HUDComponentBase {
public:
    virtual ~HUDActiveEffectsDisplay();

    BSTValueEventSink<PlayerActiveEffectIconsEvent> CurrentActiveEffectIcons;
    BSGFxShaderFXTarget ClipHolderInternal_mc;
    BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> >, BSTArrayHeapAllocator> ActiveEffectClipsA;
    const BSFixedStringCS ClipFlashClass;
    const unsigned int MaxNumClips;
    const float ClipHeight;
    const float ClipSpacer;
    bool bInPowerArmorMode;
};

// src: PC_PDB_2019 0x140a08580
HUDActiveEffectsDisplay::~HUDActiveEffectsDisplay() {}
}   // namespace f4m_140a08580
