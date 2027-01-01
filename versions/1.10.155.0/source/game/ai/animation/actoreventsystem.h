#pragma once
#include "bscore/bsthashmap.h"

// The policies of the event system of actors. T is what a map has for a key of class U.

// Loads the definition of a response when it is first asked for
template <class T, class U>
class ResponseDefinitionMissPolicy {
protected:
    ResponseDefinitionMissPolicy() {}
    virtual ~ResponseDefinitionMissPolicy() {}
    virtual bool OnMiss(const U &arKey, T &arResult);

private:
    ResponseDefinitionMissPolicy(const ResponseDefinitionMissPolicy<T, U> &);
    ResponseDefinitionMissPolicy<T, U> &operator=(ResponseDefinitionMissPolicy<T, U> &);
};

// Loads the definitions of all responses at the start
template <class T, class U>
class PreloadResponsesInitializationPolicy {
protected:
    PreloadResponsesInitializationPolicy() {}
    virtual ~PreloadResponsesInitializationPolicy() {}
    virtual void Initialize(BSTHashMap<U, T> &arMap);

private:
    PreloadResponsesInitializationPolicy(const PreloadResponsesInitializationPolicy<T, U> &);
    PreloadResponsesInitializationPolicy<T, U> &operator=(PreloadResponsesInitializationPolicy<T, U> &);
};

// Creates a handler when it is first asked for
template <class T, class U>
class HandlerCreationMissPolicy {
protected:
    HandlerCreationMissPolicy() {}
    virtual ~HandlerCreationMissPolicy() {}
    virtual bool OnMiss(const U &arKey, T &arResult);

private:
    HandlerCreationMissPolicy(const HandlerCreationMissPolicy<T, U> &);
    HandlerCreationMissPolicy<T, U> &operator=(HandlerCreationMissPolicy<T, U> &);
};
