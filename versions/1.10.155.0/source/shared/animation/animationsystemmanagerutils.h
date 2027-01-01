#pragma once
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bssystem/bstsmartpointer.h"

class TESObjectREFR;
template <class T> class BSTEventSource;

namespace AnimationSystemUtils {

template <class T>
struct GetEventSourcePointersFunctor {
private:
    GetEventSourcePointersFunctor(const GetEventSourcePointersFunctor<T> &arEventSourceA);
public:
    GetEventSourcePointersFunctor(BSScrapArray<BSTEventSource<T> *> &arEventSourceA) : rEventSourceA(arEventSourceA), bSuccessful(false) {}

    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> &aspGraph) {
        if (aspGraph) {
            rEventSourceA.Add(GetPtr(aspGraph));
            bSuccessful = true;
        }
        return BSContainer::Continue;
    }
private:
    GetEventSourcePointersFunctor<T> &operator=(const GetEventSourcePointersFunctor<T> &);
public:
    BSScrapArray<BSTEventSource<T> *> &rEventSourceA;
    bool bSuccessful;
};

// The event sources of all graphs of a manager.
template <class T>
bool GetEventSourcePointersFromGraph(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &aspGraphManager,
                                     BSScrapArray<BSTEventSource<T> *> &arEventSourceA) {
    bool breturnVal = false;
    if (aspGraphManager) {
        GetEventSourcePointersFunctor<T> getSourcePointersFunctor(arEventSourceA);
        aspGraphManager->ForEachAnimationGraph(getSourcePointersFunctor);
        breturnVal = getSourcePointersFunctor.bSuccessful;
    }
    return breturnVal;
}

template <class T>
bool GetEventSourcePointerFromGraph(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> &aspGraphManager,
                                    unsigned int auiGraph, BSTEventSource<T> *&arpEventSource) {
    bool breturnVal = false;
    BSScrapArray<BSTEventSource<T> *> tempArray;
    GetEventSourcePointersFromGraph(aspGraphManager, tempArray);
    if (auiGraph < tempArray.QSize()) {
        arpEventSource = tempArray[auiGraph];
        breturnVal = true;
    }
    return breturnVal;
}

template <class T>
bool GetEventSourcePointersFromGraph(const TESObjectREFR &arRefrWithGraph, BSScrapArray<BSTEventSource<T> *> &arpEventSourceA) {
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spgraphManager;
    arRefrWithGraph.GetAnimationGraphManager(spgraphManager);
    return GetEventSourcePointersFromGraph(spgraphManager, arpEventSourceA);
}

// The same for the graph of a reference: its active one if no graph is given.
template <class T>
bool GetEventSourcePointerFromGraph(const TESObjectREFR &arRefrWithGraph, BSTEventSource<T> *&arpEventSource, unsigned int auiGraph = -1) {
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spgraphManager;
    arRefrWithGraph.GetAnimationGraphManager(spgraphManager);
    if (auiGraph == -1)
        auiGraph = spgraphManager ? spgraphManager->QActiveIndex() : 0;
    return GetEventSourcePointerFromGraph(spgraphManager, auiGraph, arpEventSource);
}

}  // namespace AnimationSystemUtils
