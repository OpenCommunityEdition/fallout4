#pragma once
#include "bssystem/bsfixedstring.h"
#include "bscore/bsthashmap.h"

class BGSActionData;
class BSFixedString;
struct BSAnimationGraphEvent;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSTEventSource;

class BGSAnimationSequencer {
public:
    enum SEQ_RESULTS {
        NO_SEQUENCE,
        SEQUENCE,
        RUN_AGAIN,
    };
    BGSAnimationSequencer() : uiNumSequences(0) {}
    ~BGSAnimationSequencer();
    static bool EvaluateSequence(BGSActionData & arData);
    static BGSActionData * TriggerNextAnim(const BSAnimationGraphEvent & arEventC, BSTEventSource<BSAnimationGraphEvent> * apSource);
    unsigned int QNumSequences() { return uiNumSequences; }
private:
    BGSActionData * Do_TriggerNextAnim(const BSFixedString & arEvent);
    static bool AnimNameFromEndEvent(const BSFixedString & arEvent, BSFixedString & arAnimEvent);
    void AddSequence(const BGSActionData & arData);
    static bool NoAnimationEvent(const BSFixedString & arEvent);
    BGSActionData * RemoveSequence(const BSFixedString & arEvent);
    unsigned int uiNumSequences;  // 0x0
    BSTHashMap<BSFixedString, BGSActionData *, BSTDefaultScatterTable> ActionsM;  // 0x8
};
