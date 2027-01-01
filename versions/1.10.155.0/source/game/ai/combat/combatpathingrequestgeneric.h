#pragma once
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bstpathingfactory.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "game/ai/combat/combatpathingrequest.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSPathingRequest;
class BSPathingSolution;
class CombatCoveredPath;
class CombatNavmeshSearch;
class CombatPath;
class CombatPathBuilder;
class CombatPathBuilderOpen;
class CombatPathingRequestBuilder;
template <class T, class U, class V> class CombatPathT;
template <class T, class U> class CombatPathRequestGeneric;
template <class T, class U> class CombatPathingRequestGeneric;
template <class T> class CombatSharedPathT;

template <class T, class U>
class CombatPathingRequestGeneric : public CombatPathingRequest {
public:
    typedef T GoalPolicy;
    typedef U SearchPolicy;
    typedef typename CombatPathBuilderUtilities::BuilderSelector<T>::Builder Builder;
    CombatPathingRequestGeneric() {}
    CombatPathingRequestGeneric(const T &arGoalPolicy, const U &arSearchPolicy) : GoalData(arGoalPolicy), SearchData(arSearchPolicy) {}
    virtual bool SetupSearch(CombatNavmeshSearch *apSearch);
    virtual unsigned int GetBuilderType() const { return CombatPathBuilderUtilities::GetBuilderType(this); }
    virtual CombatPathBuilder *CreateBuilder(const BSTSmartPointer<BSPathingSolution> &arspSolution) {
        return CombatPathBuilderUtilities::CreateBuilder(this, arspSolution);
    }
    virtual void FinishedBuilding(CombatPathBuilder *apPathBuilder);
    T &QGoalPolicy() { return GoalData; }
    U &QSearchPolicy() { return SearchData; }
    virtual void CopyTo(BSPathingRequest *apRequest) const;
    virtual unsigned int GetType() const { return GetClassType(); }
    static unsigned int GetClassType() {
        static unsigned int uiclassType =
            GenerateClassType("CombatPathingRequestGeneric") ^
            BSCRC32::CRC((static_cast<unsigned __int64>(T::GetClassType()) << 32) | U::GetClassType(), 0);
        return uiclassType;
    }
    virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
protected:
    T GoalData;
    U SearchData;
};

template <class T, class U, class V>
class AutoRegisterCombatPathingRequestGenericPath
    : public AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<T, U>, V> >,
      public AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<T, U>, V> >,
      public AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<T, U>, V> >,
      public AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<T, U>, V> > {
};

template <class T, class U, class V>
class AutoRegisterCombatPathingRequestGeneric
    : public AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<T, U>, BSPathingRequest, 64>,
      public AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<T, U>, CombatPathingRequestBuilder>,
      public AutoRegisterCombatPathingRequestGenericPath<T, U, V> {
public:
    AutoRegisterCombatPathingRequestGeneric()
        : AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<T, U>, BSPathingRequest, 64>(
              CombatPathingRequestGeneric<T, U>::GetClassType()),
          AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<T, U>, CombatPathingRequestBuilder>(
              CombatPathingRequestGeneric<T, U>::GetClassType()) {}
};

#include "game/ai/combat/combatpathingrequestgeneric.inl"
