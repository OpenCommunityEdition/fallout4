#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsthashmap.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class BGSSoundDescriptorForm;
class BSFixedString;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace `anonymous-namespace' {

class AnimSoundEntry : public BSIntrusiveRefCounted {
public:
    AnimSoundEntry(const BGSSoundDescriptorForm *, float, const BSFixedString &, bool, bool);
    BSSoundHandle hSound;  // 0x4
    BSFixedString NodeName;  // 0x10
    const BGSSoundDescriptorForm * pSound;  // 0x18
    float MaxDistSq;  // 0x20
    bool Active;  // 0x24
    bool IsLoop;  // 0x25
};

class RefAnimSounds : public BSTHashMap<BSFixedString, BSTSmartPointer<AnimSoundEntry, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>, public BSIntrusiveRefCounted {
public:
    void StopAllSounds();
};

}  // namespace `anonymous-namespace'
