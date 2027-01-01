#pragma once
#include "bscore/bscoretypes.h"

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

template <class T, class U, class V, class W, class X, class Y>
class StoryEventArguments {
public:
    StoryEventArguments(StoryEventArguments<T, U, V, W, X, Y> &&);
    StoryEventArguments(const StoryEventArguments<T, U, V, W, X, Y> &);
    StoryEventArguments(const BGSStoryEvent &, BSScript::IVirtualMachine &, const char *, const char *, const char *, const char *,
                        const char *, const char *);
    bool operator()(BSScrapArray<BSScript::Variable> &) const;
private:
    StoryEventArguments<T, U, V, W, X, Y> &operator=(StoryEventArguments<T, U, V, W, X, Y> &&);
    StoryEventArguments<T, U, V, W, X, Y> &operator=(const StoryEventArguments<T, U, V, W, X, Y> &);
    // TODO Arg1Converter: its type differs between instantiations, such as RefStoryEventArgConverter
    // TODO Arg2Converter: its type differs between instantiations, such as RefStoryEventArgConverter
    // TODO Arg3Converter: its type differs between instantiations, such as LocationStoryEventArgConverter
    // TODO Arg4Converter: its type differs between instantiations, such as UIntStoryEventArgConverter
    // TODO Arg5Converter: its type differs between instantiations, such as UIntStoryEventArgConverter
    // TODO Arg6Converter: its type differs between instantiations, such as EmptyStoryEventArgConverter
    const BGSStoryEvent &TheEvent;
    BSScript::IVirtualMachine &rVM;
    unsigned int uiArgCount;
};

}  // namespace

}  // namespace GameScript
