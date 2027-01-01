#pragma once
#include "bscore/bsassert.h"
#include "bscore/bstevent.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/pipboyobject.h"
#include "scaleform/gfx/gfx_player.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\interface\\menus\\PipboySubMenu.h"

class BSFixedString;
class BSFixedStringCS;
class PipboyObject;
class PipboySubMenu;
struct PipboyValueChangedEvent;
template <class T> class BSTEventSource;
namespace Scaleform { namespace GFx { class Value; }}

class PipboySubMenu : public BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual void UpdateData() = 0;
private:
    PipboySubMenu(const PipboySubMenu &);
public:
    PipboySubMenu(Scaleform::GFx::Value &arDataObj, Scaleform::GFx::Value &arMenuObj);
    static void UpdateStringDataEntryIfPresent(const PipboyObject *, const BSFixedString &, const BSFixedStringCS &, Scaleform::GFx::Value &);

    static void UpdateCSStringDataEntryIfPresent(const PipboyObject *apDataSource, const BSFixedString &aKeyToUse,
                                                 const BSFixedStringCS &aScaleformKeyToUse, Scaleform::GFx::Value &rValueToModify) {
        const PipboyPrimitiveValue<BSFixedStringCS> *pEntry = apDataSource->GetPrimitiveMember<BSFixedStringCS>(aKeyToUse);
        if (pEntry)
            rValueToModify.SetMember(aScaleformKeyToUse.QString(), Scaleform::GFx::Value(static_cast<BSFixedStringCS>(*pEntry).QString()));
    }

    static void UpdateStringDataEntry(const PipboyObject *, const BSFixedString &, const BSFixedStringCS &, Scaleform::GFx::Value &);

    static void UpdateCSStringDataEntry(const PipboyObject *apDataSource, const BSFixedString &aKeyToUse,
                                        const BSFixedStringCS &aScaleformKeyToUse, Scaleform::GFx::Value &rValueToModify) {
        const PipboyPrimitiveValue<BSFixedStringCS> *pEntry = apDataSource->GetPrimitiveMember<BSFixedStringCS>(aKeyToUse);
        BSASSERT(116, pEntry, "Missing BSFixedStringCS field in the data structure");
        rValueToModify.SetMember(aScaleformKeyToUse.QString(), Scaleform::GFx::Value(static_cast<BSFixedStringCS>(*pEntry).QString()));
    }

    template <class FlashType, class PipboyType>
    static void UpdateSimpleDataEntryIfPresent(const PipboyObject *apDataSource, const BSFixedString &aKeyToUse,
                                               const BSFixedStringCS &aScaleformKeyToUse, Scaleform::GFx::Value &arDestObject) {
        const PipboyPrimitiveValue<PipboyType> *pEntry = apDataSource->GetPrimitiveMember<PipboyType>(aKeyToUse);
        if (pEntry)
            arDestObject.SetMember(aScaleformKeyToUse.QString(), Scaleform::GFx::Value(static_cast<FlashType>(*pEntry)));
    }

    template <class FlashType, class PipboyType>
    static void UpdateSimpleDataEntry(const PipboyObject *apDataSource, const BSFixedString &aKeyToUse,
                                      const BSFixedStringCS &aScaleformKeyToUse, Scaleform::GFx::Value &arDestObject) {
        const PipboyPrimitiveValue<PipboyType> *pEntry = apDataSource->GetPrimitiveMember<PipboyType>(aKeyToUse);
        BSASSERT(129, pEntry, "Missing field in the data structure");
        arDestObject.SetMember(aScaleformKeyToUse.QString(), Scaleform::GFx::Value(static_cast<FlashType>(*pEntry)));
    }

protected:
    void InvalidateData();
    virtual BSEventNotifyControl ProcessEvent(const PipboyValueChangedEvent &, BSTEventSource<PipboyValueChangedEvent> *);
private:
    PipboySubMenu &operator=(const PipboySubMenu &);
protected:
    Scaleform::GFx::Value &rDataObj;
private:
    Scaleform::GFx::Value &rMenuObj;
};
