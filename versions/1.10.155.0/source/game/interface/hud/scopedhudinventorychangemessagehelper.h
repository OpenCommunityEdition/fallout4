#pragma once
#include "bscore/bstsmallarray.h"
#include "bssystem/bsfixedstring.h"

class ExtraDataList;
class ScopedHUDInventoryChangeMessageHelper;
class TESBoundObject;
struct HUDInventoryChangeMessageEvent;

struct HUDInventoryChangeMessageEvent {
    enum ItemChangeType {
        ICT_ADDED,
        ICT_REMOVED,
    };
    static void HandlePlayerItemAdded(TESBoundObject * apBoundObject, const ExtraDataList & arExtra, unsigned int aNumAdded);
private:
    HUDInventoryChangeMessageEvent(TESBoundObject * apBoundObject, const char * apFullDisplayName, unsigned int aCount, HUDInventoryChangeMessageEvent::ItemChangeType aeChangeType);
    static bool MatchesDisplayName(const HUDInventoryChangeMessageEvent & arLHS, const HUDInventoryChangeMessageEvent & arRHS);
    TESBoundObject * pBoundObject;  // 0x0
    BSFixedStringCS FullDisplayName;  // 0x8
    unsigned int Count;  // 0x10
    HUDInventoryChangeMessageEvent::ItemChangeType eChangeType;  // 0x14
};

class ScopedHUDInventoryChangeMessageHelper {
    ScopedHUDInventoryChangeMessageHelper(const ScopedHUDInventoryChangeMessageHelper & apBoundObject);
public:
    ScopedHUDInventoryChangeMessageHelper(TESBoundObject * apBoundObject);
    ~ScopedHUDInventoryChangeMessageHelper();
    void HandleRemoveFromStack(const ExtraDataList & arExtra, unsigned int aNumRemoved);
private:
    ScopedHUDInventoryChangeMessageHelper & operator=(const ScopedHUDInventoryChangeMessageHelper &);
    TESBoundObject * pBoundObject;  // 0x0
    BSTSmallArray<HUDInventoryChangeMessageEvent, 4> RemoveItemDataA;  // 0x8
};
