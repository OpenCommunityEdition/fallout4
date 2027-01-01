#pragma once
#include "bscore/bstevent.h"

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
    PipboySubMenu(Scaleform::GFx::Value & arDataObj, Scaleform::GFx::Value & arMenuObj);
    static void UpdateStringDataEntryIfPresent(const PipboyObject *, const BSFixedString &, const BSFixedStringCS &, Scaleform::GFx::Value &);
    static void UpdateCSStringDataEntryIfPresent(const PipboyObject * apDataSource, const BSFixedString & aKeyToUse, const BSFixedStringCS & aScaleformKeyToUse, Scaleform::GFx::Value & rValueToModify);
    static void UpdateStringDataEntry(const PipboyObject *, const BSFixedString &, const BSFixedStringCS &, Scaleform::GFx::Value &);
    static void UpdateCSStringDataEntry(const PipboyObject * apDataSource, const BSFixedString & aKeyToUse, const BSFixedStringCS & aScaleformKeyToUse, Scaleform::GFx::Value & rValueToModify);
protected:
    void InvalidateData();
    virtual BSEventNotifyControl ProcessEvent(const PipboyValueChangedEvent &, BSTEventSource<PipboyValueChangedEvent> *);
private:
    PipboySubMenu & operator=(const PipboySubMenu &);
protected:
    Scaleform::GFx::Value & rDataObj;  // 0x8
private:
    Scaleform::GFx::Value & rMenuObj;  // 0x10
};
