#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsfixedstring.h"
#include "shared/events/bgsstoryevent.h"
#include <utility>

#undef BS_FILE
#define BS_FILE "Script\\BGSGameScriptUtils.cpp"

class BGSStoryEvent;
class BSStorage;
template <class T> class BSScrapArray;

namespace BSScript {
class IVirtualMachine;
class Variable;
}

namespace GameScript {
struct SuspendedScript;
}

namespace GameScript {

namespace {

class SaveSuspendedScriptArrayFunctor {
    SaveSuspendedScriptArrayFunctor(const SaveSuspendedScriptArrayFunctor &);
public:
    SaveSuspendedScriptArrayFunctor(BSStorage &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const SuspendedScript &);
private:
    SaveSuspendedScriptArrayFunctor &operator=(const SaveSuspendedScriptArrayFunctor &);
    bool bSuccess;
    BSStorage &rStorage;
};

class EmptyStoryEventArgConverter {
public:
    EmptyStoryEventArgConverter(const EmptyStoryEventArgConverter &);
    EmptyStoryEventArgConverter(unsigned int, const char *);
    EmptyStoryEventArgConverter &operator=(const EmptyStoryEventArgConverter &);
    bool QExists() const;
    void ConvertVariable(const BGSStoryEvent &, BSScript::IVirtualMachine &, BSScript::Variable &) const;
};

class StoryEventArgConverterBase {
public:
    StoryEventArgConverterBase(const StoryEventArgConverterBase &);
    StoryEventArgConverterBase(unsigned int, const char *);
    bool QExists() const;
private:
    StoryEventArgConverterBase &operator=(const StoryEventArgConverterBase &);
protected:
    const unsigned int uiVarIndex;
};

class RefStoryEventArgConverter : public StoryEventArgConverterBase {
public:
    RefStoryEventArgConverter(unsigned int, const char *);
    void ConvertVariable(const BGSStoryEvent &, BSScript::IVirtualMachine &, BSScript::Variable &) const;
};

class FormStoryEventArgConverter : public StoryEventArgConverterBase {
public:
    FormStoryEventArgConverter(unsigned int, const char *);
    void ConvertVariable(const BGSStoryEvent &, BSScript::IVirtualMachine &, BSScript::Variable &) const;
};

class LocationStoryEventArgConverter : public StoryEventArgConverterBase {
public:
    LocationStoryEventArgConverter(unsigned int, const char *);
    void ConvertVariable(const BGSStoryEvent &, BSScript::IVirtualMachine &, BSScript::Variable &) const;
};

class KeywordStoryEventArgConverter : public StoryEventArgConverterBase {
public:
    KeywordStoryEventArgConverter(unsigned int, const char *);
    void ConvertVariable(const BGSStoryEvent &, BSScript::IVirtualMachine &, BSScript::Variable &) const;
};

class UIntStoryEventArgConverter : public StoryEventArgConverterBase {
public:
    UIntStoryEventArgConverter(unsigned int, const char *);
    void ConvertVariable(const BGSStoryEvent &, BSScript::IVirtualMachine &, BSScript::Variable &) const;
};

class BoolStoryEventArgConverter : public StoryEventArgConverterBase {
public:
    BoolStoryEventArgConverter(unsigned int, const char *);
    void ConvertVariable(const BGSStoryEvent &, BSScript::IVirtualMachine &, BSScript::Variable &) const;
};

// Makes the arguments of the script event from the members of the story event. Each converter takes one of them; the empty ones say where the
// arguments end.
template <class T, class U = EmptyStoryEventArgConverter, class V = EmptyStoryEventArgConverter, class W = EmptyStoryEventArgConverter,
          class X = EmptyStoryEventArgConverter, class Y = EmptyStoryEventArgConverter>
class StoryEventArguments {
public:
    StoryEventArguments(const BGSStoryEvent &aEvent, BSScript::IVirtualMachine &arVM, const char *apArg1, const char *apArg2 = 0,
                        const char *apArg3 = 0, const char *apArg4 = 0, const char *apArg5 = 0, const char *apArg6 = 0)
        : Arg1Converter(aEvent.QEventIndex(), apArg1), Arg2Converter(aEvent.QEventIndex(), apArg2),
          Arg3Converter(aEvent.QEventIndex(), apArg3), Arg4Converter(aEvent.QEventIndex(), apArg4),
          Arg5Converter(aEvent.QEventIndex(), apArg5), Arg6Converter(aEvent.QEventIndex(), apArg6), TheEvent(aEvent), rVM(arVM),
          uiArgCount(0) {
        if (Arg1Converter.QExists())
            ++uiArgCount;
        if (Arg2Converter.QExists())
            ++uiArgCount;
        if (Arg3Converter.QExists())
            ++uiArgCount;
        if (Arg4Converter.QExists())
            ++uiArgCount;
        if (Arg5Converter.QExists())
            ++uiArgCount;
        if (Arg6Converter.QExists())
            ++uiArgCount;
    }

    StoryEventArguments(const StoryEventArguments<T, U, V, W, X, Y> &aOther)
        : Arg1Converter(aOther.Arg1Converter), Arg2Converter(aOther.Arg2Converter), Arg3Converter(aOther.Arg3Converter),
          Arg4Converter(aOther.Arg4Converter), Arg5Converter(aOther.Arg5Converter), Arg6Converter(aOther.Arg6Converter),
          TheEvent(aOther.TheEvent), rVM(aOther.rVM), uiArgCount(aOther.uiArgCount) {}

    StoryEventArguments(StoryEventArguments<T, U, V, W, X, Y> &&aOther)
        : Arg1Converter(std::move(aOther.Arg1Converter)), Arg2Converter(std::move(aOther.Arg2Converter)),
          Arg3Converter(std::move(aOther.Arg3Converter)), Arg4Converter(std::move(aOther.Arg4Converter)),
          Arg5Converter(std::move(aOther.Arg5Converter)), Arg6Converter(std::move(aOther.Arg6Converter)), TheEvent(aOther.TheEvent),
          rVM(aOther.rVM), uiArgCount(aOther.uiArgCount) {}

    bool operator()(BSScrapArray<BSScript::Variable> &arArgs) const {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 283);
        arArgs.SetSize(uiArgCount);
        Arg1Converter.ConvertVariable(TheEvent, rVM, arArgs[0]);
        if (uiArgCount > 1)
            Arg2Converter.ConvertVariable(TheEvent, rVM, arArgs[1]);
        if (uiArgCount > 2)
            Arg3Converter.ConvertVariable(TheEvent, rVM, arArgs[2]);
        if (uiArgCount > 3)
            Arg4Converter.ConvertVariable(TheEvent, rVM, arArgs[3]);
        if (uiArgCount > 4)
            Arg5Converter.ConvertVariable(TheEvent, rVM, arArgs[4]);
        if (uiArgCount > 5)
            Arg6Converter.ConvertVariable(TheEvent, rVM, arArgs[5]);
        return true;
    }

private:
    StoryEventArguments<T, U, V, W, X, Y> &operator=(StoryEventArguments<T, U, V, W, X, Y> &&);
    StoryEventArguments<T, U, V, W, X, Y> &operator=(const StoryEventArguments<T, U, V, W, X, Y> &);

    const T Arg1Converter;
    const U Arg2Converter;
    const V Arg3Converter;
    const W Arg4Converter;
    const X Arg5Converter;
    const Y Arg6Converter;
    const BGSStoryEvent &TheEvent;
    BSScript::IVirtualMachine &rVM;
    unsigned int uiArgCount;
};

// The functor writes the name of the object to a BSFixedString.
template <class T>
void LogObjectError(const T &aNameFunctor, const char *const apError, BSScript::IVirtualMachine *apVM, unsigned int aStackID,
                    BSScript::ErrorLogger::Severity aSeverity) {
    apVM->PostErrorToLogger(
        [&aNameFunctor, apError](BSFixedString &arMessage) {
            BSFixedString ObjectName;
            aNameFunctor(ObjectName);
            char ErrorBuffer[260];
            BSstrncpy(ErrorBuffer, apError, sizeof(ErrorBuffer) - 1);
            ErrorBuffer[sizeof(ErrorBuffer) - 1] = '\0';
            BSStaticStringT<520> MessageBuffer;
            MessageBuffer.SPrintF("%s: %s.", static_cast<const char *>(ObjectName), ErrorBuffer);
            arMessage << MessageBuffer.QString();
        },
        aStackID, aSeverity);
}

}  // namespace

}  // namespace GameScript
