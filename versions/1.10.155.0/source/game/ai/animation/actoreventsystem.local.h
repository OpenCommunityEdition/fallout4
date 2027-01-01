#pragma once

class Actor;
class BSFixedString;
template <class T, class U, class V, template <class> class W> class BSResponse;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class DoNothingUnhandledPolicy;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace {

struct ActorAnimationResponseDictionaryLookup {
    void operator()(const BSFixedString &, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount> &) const;
};

struct MapResponseLookup {
private:
    MapResponseLookup(const MapResponseLookup &);
public:
    MapResponseLookup(BSTHashMap<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> &);
    void operator()(const BSFixedString &, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount> &) const;
private:
    MapResponseLookup & operator=(const MapResponseLookup &);
    const BSTHashMap<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> & rMapToInitialize;  // 0x0
};

}  // namespace
