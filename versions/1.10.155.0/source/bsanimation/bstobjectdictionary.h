#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"

class BSFixedString;
template <class T, class U, template <class, class> class V, template <class, class> class W> class BSTObjectDictionary;
template <class T, class U> class NoInitializationPolicy;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

template <class T, class U>
class NoInitializationPolicy {
    // TODO ~NoInitializationPolicy: DEPENDENT ~NoInitializationPolicy()
    // TODO Initialize: DEPENDENT Initialize(BSTHashMap<U, T, BSTDefaultScatterTable> &)
    // TODO NoInitializationPolicy: DEPENDENT NoInitializationPolicy(const NoInitializationPolicy<T, U> &)
    // TODO NoInitializationPolicy: DEPENDENT NoInitializationPolicy()
    NoInitializationPolicy<T, U> & operator=(NoInitializationPolicy<T, U> &);
};

template <class T, class U, template <class, class> class V, template <class, class> class W>
class BSTObjectDictionary : public BSTSingletonSDM<BSTObjectDictionary<T, BSFixedString, V, W>, BSTSingletonSDMOpStaticBuffer>, private V<T, BSFixedString>, private W<T, BSFixedString> {
    BSTObjectDictionary(const BSTObjectDictionary<T, BSFixedString, V, W> &);
public:
    BSTObjectDictionary();
    bool getObjectDefinition(const BSFixedString & arObjectID, T & arReturnedObject);
private:
    BSTObjectDictionary<T, BSFixedString, V, W> & operator=(BSTObjectDictionary<T, BSFixedString, V, W> &);
    BSTHashMap<BSFixedString, T, BSTDefaultScatterTable> mObjectDefinitions;
    BSSpinLock slDefinitionLock;
};
