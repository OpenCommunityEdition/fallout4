#pragma once

template <class T, class U> class HandlerCreationMissPolicy;
template <class T, class U> class PreloadResponsesInitializationPolicy;
template <class T, class U> class ResponseDefinitionMissPolicy;

template <class T, class U>
class ResponseDefinitionMissPolicy {
    // TODO ~ResponseDefinitionMissPolicy: DEPENDENT ~ResponseDefinitionMissPolicy()
    // TODO OnMiss: DEPENDENT OnMiss(const U &, T &)
    // TODO ResponseDefinitionMissPolicy: DEPENDENT ResponseDefinitionMissPolicy(const ResponseDefinitionMissPolicy<T, U> &)
    // TODO ResponseDefinitionMissPolicy: DEPENDENT ResponseDefinitionMissPolicy()
    ResponseDefinitionMissPolicy<T, U> & operator=(ResponseDefinitionMissPolicy<T, U> &);
};

template <class T, class U>
class PreloadResponsesInitializationPolicy {
    // TODO ~PreloadResponsesInitializationPolicy: DEPENDENT ~PreloadResponsesInitializationPolicy()
    // TODO Initialize: DEPENDENT Initialize(BSTHashMap<U, T, BSTDefaultScatterTable> &)
    // TODO PreloadResponsesInitializationPolicy: DEPENDENT PreloadResponsesInitializationPolicy(const PreloadResponsesInitializationPolicy<T, U> &)
    // TODO PreloadResponsesInitializationPolicy: DEPENDENT PreloadResponsesInitializationPolicy()
    PreloadResponsesInitializationPolicy<T, U> & operator=(PreloadResponsesInitializationPolicy<T, U> &);
};

template <class T, class U>
class HandlerCreationMissPolicy {
    // TODO ~HandlerCreationMissPolicy: DEPENDENT ~HandlerCreationMissPolicy()
    // TODO OnMiss: DEPENDENT OnMiss(const U &, T &)
    // TODO HandlerCreationMissPolicy: DEPENDENT HandlerCreationMissPolicy(const HandlerCreationMissPolicy<T, U> &)
    // TODO HandlerCreationMissPolicy: DEPENDENT HandlerCreationMissPolicy()
    HandlerCreationMissPolicy<T, U> & operator=(HandlerCreationMissPolicy<T, U> &);
};
