#pragma once
#include "bsdevices/bsinputdefines.h"
#include "bsdevices/bsinputevent.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"

class BSFixedString;
class InputEvent;
namespace Scaleform { namespace GFx { class Movie; class Value; }}
namespace nsStartMenu_InputMapping { class InputMappingCollector; }

namespace nsStartMenu_InputMapping {

class InputMappingCollector {
    InputMappingCollector(const nsStartMenu_InputMapping::InputMappingCollector &);
public:
    InputMappingCollector(Scaleform::GFx::Movie & arMovie, INPUT_DEVICE aeDevice, Scaleform::GFx::Value & arEntryList, bool abUsePCKey);
    INPUT_DEVICE QDevice() const;
    void operator()(const BSFixedString & arMappingName, int aiInputKey, unsigned int uiSortIndex);
private:
    nsStartMenu_InputMapping::InputMappingCollector & operator=(const nsStartMenu_InputMapping::InputMappingCollector &);
    Scaleform::GFx::Movie & rMovie;  // 0x0
    INPUT_DEVICE eDevice;  // 0x8
    Scaleform::GFx::Value & rEntryList;  // 0x10
    bool bUsePCKey;  // 0x18
};

class RemapHandler : public BSInputEventReceiver {
public:
    RemapHandler();
    bool QInRemapMode() const;
    void StartRemapMode(Scaleform::GFx::Movie & arMovie, Scaleform::GFx::Value & arMenuObj, const char * astrRemapEventName, Scaleform::GFx::Value & arEntryList);
    void StopRemapMode();
    virtual void PerformInputProcessing(const InputEvent * apQueueHead);
protected:
    Scaleform::Ptr<Scaleform::GFx::Movie> spMoviePtr;  // 0x10
    const char * strRemapEventName;  // 0x18
    Scaleform::GFx::Value EntryList;  // 0x20
    Scaleform::GFx::Value MenuObj;  // 0x40
};

}  // namespace nsStartMenu_InputMapping
