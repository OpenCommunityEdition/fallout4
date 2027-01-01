#pragma once
#include "bscore/bstset.h"
#include "bssystem/bstsmartpointer.h"

class BSStorage;
class TESForm;
class TESObjectREFR;
template <class T> struct BSTScatterTableDefaultHashPolicy;
namespace BSScript { class ErrorLogger; }
namespace GameScript { namespace Internal { class InventoryFilter; }}

namespace GameScript {

namespace Internal {

class InventoryFilter : public BSIntrusiveRefCounted {
    InventoryFilter(const GameScript::Internal::InventoryFilter &);
public:
    InventoryFilter();
    void AddFilter(const TESForm * apFilterForm);
    void RemoveFilter(const TESForm * apFilterForm);
    bool QHasFilters() const;
    bool PassesFilter(const TESForm * apBaseObject, const TESObjectREFR * apRefr) const;
    bool Save(BSStorage & arStorage) const;
    static bool SaveEmpty(BSStorage & arStorage);
    bool Load(const BSStorage & aStorage, unsigned short ausLoadVersion);
    void DumpEventInformationToLog(const char * apLinePrefix, BSScript::ErrorLogger & arLogger) const;
private:
    GameScript::Internal::InventoryFilter & operator=(const GameScript::Internal::InventoryFilter &);
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> Filters;  // 0x8
};

}  // namespace Internal

}  // namespace GameScript
