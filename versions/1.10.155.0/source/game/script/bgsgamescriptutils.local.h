#pragma once
#include "bscore/bscoretypes.h"

class BGSStoryEvent;
class BSStorage;
template <class T> class BSScrapArray;
namespace BSScript { class IVirtualMachine; class Variable; }
namespace GameScript { struct SuspendedScript; }

namespace GameScript {

namespace `anonymous-namespace' {

class SaveSuspendedScriptArrayFunctor {
    SaveSuspendedScriptArrayFunctor(const GameScript::`anonymous-namespace'::SaveSuspendedScriptArrayFunctor &);
public:
    SaveSuspendedScriptArrayFunctor(BSStorage &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const GameScript::SuspendedScript &);
private:
    GameScript::`anonymous-namespace'::SaveSuspendedScriptArrayFunctor & operator=(const GameScript::`anonymous-namespace'::SaveSuspendedScriptArrayFunctor &);
    bool bSuccess;  // 0x0
    BSStorage & rStorage;  // 0x8
};

class EmptyStoryEventArgConverter {
public:
    EmptyStoryEventArgConverter(const GameScript::`anonymous-namespace'::EmptyStoryEventArgConverter &);
    EmptyStoryEventArgConverter(unsigned int, const char *);
    GameScript::`anonymous-namespace'::EmptyStoryEventArgConverter & operator=(const GameScript::`anonymous-namespace'::EmptyStoryEventArgConverter &);
    bool QExists() const;
    void ConvertVariable(const BGSStoryEvent &, BSScript::IVirtualMachine &, BSScript::Variable &) const;
};

class StoryEventArgConverterBase {
public:
    StoryEventArgConverterBase(const GameScript::`anonymous-namespace'::StoryEventArgConverterBase &);
    StoryEventArgConverterBase(unsigned int, const char *);
    bool QExists() const;
private:
    GameScript::`anonymous-namespace'::StoryEventArgConverterBase & operator=(const GameScript::`anonymous-namespace'::StoryEventArgConverterBase &);
protected:
    const unsigned int uiVarIndex;  // 0x0
};

class RefStoryEventArgConverter : public GameScript::`anonymous-namespace'::StoryEventArgConverterBase {
public:
    RefStoryEventArgConverter(unsigned int, const char *);
    void ConvertVariable(const BGSStoryEvent &, BSScript::IVirtualMachine &, BSScript::Variable &) const;
};

class FormStoryEventArgConverter : public GameScript::`anonymous-namespace'::StoryEventArgConverterBase {
public:
    FormStoryEventArgConverter(unsigned int, const char *);
    void ConvertVariable(const BGSStoryEvent &, BSScript::IVirtualMachine &, BSScript::Variable &) const;
};

class LocationStoryEventArgConverter : public GameScript::`anonymous-namespace'::StoryEventArgConverterBase {
public:
    LocationStoryEventArgConverter(unsigned int, const char *);
    void ConvertVariable(const BGSStoryEvent &, BSScript::IVirtualMachine &, BSScript::Variable &) const;
};

class KeywordStoryEventArgConverter : public GameScript::`anonymous-namespace'::StoryEventArgConverterBase {
public:
    KeywordStoryEventArgConverter(unsigned int, const char *);
    void ConvertVariable(const BGSStoryEvent &, BSScript::IVirtualMachine &, BSScript::Variable &) const;
};

class UIntStoryEventArgConverter : public GameScript::`anonymous-namespace'::StoryEventArgConverterBase {
public:
    UIntStoryEventArgConverter(unsigned int, const char *);
    void ConvertVariable(const BGSStoryEvent &, BSScript::IVirtualMachine &, BSScript::Variable &) const;
};

class BoolStoryEventArgConverter : public GameScript::`anonymous-namespace'::StoryEventArgConverterBase {
public:
    BoolStoryEventArgConverter(unsigned int, const char *);
    void ConvertVariable(const BGSStoryEvent &, BSScript::IVirtualMachine &, BSScript::Variable &) const;
};

template <class T, class U, class V, class W, class X, class Y>
class StoryEventArguments {
public:
    StoryEventArguments(GameScript::`anonymous-namespace'::StoryEventArguments<T, U, V, W, X, Y> &&);
    StoryEventArguments(const GameScript::`anonymous-namespace'::StoryEventArguments<T, U, V, W, X, Y> &);
    StoryEventArguments(const BGSStoryEvent &, BSScript::IVirtualMachine &, const char *, const char *, const char *, const char *, const char *, const char *);
    bool operator()(BSScrapArray<BSScript::Variable> &) const;
private:
    GameScript::`anonymous-namespace'::StoryEventArguments<T, U, V, W, X, Y> & operator=(GameScript::`anonymous-namespace'::StoryEventArguments<T, U, V, W, X, Y> &&);
    GameScript::`anonymous-namespace'::StoryEventArguments<T, U, V, W, X, Y> & operator=(const GameScript::`anonymous-namespace'::StoryEventArguments<T, U, V, W, X, Y> &);
    // TODO Arg1Converter: its type differs between instantiations, such as GameScript::`anonymous-namespace'::RefStoryEventArgConverter
    // TODO Arg2Converter: its type differs between instantiations, such as GameScript::`anonymous-namespace'::RefStoryEventArgConverter
    // TODO Arg3Converter: its type differs between instantiations, such as GameScript::`anonymous-namespace'::LocationStoryEventArgConverter
    // TODO Arg4Converter: its type differs between instantiations, such as GameScript::`anonymous-namespace'::UIntStoryEventArgConverter
    // TODO Arg5Converter: its type differs between instantiations, such as GameScript::`anonymous-namespace'::UIntStoryEventArgConverter
    // TODO Arg6Converter: its type differs between instantiations, such as GameScript::`anonymous-namespace'::EmptyStoryEventArgConverter
    const BGSStoryEvent & TheEvent;
    BSScript::IVirtualMachine & rVM;
    unsigned int uiArgCount;
};

}  // namespace `anonymous-namespace'

}  // namespace GameScript
