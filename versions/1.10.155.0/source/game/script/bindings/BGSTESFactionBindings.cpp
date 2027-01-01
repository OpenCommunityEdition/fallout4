#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "bssystem/bsstorage.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "game/script/bindings/bgstesfactionbindings.local.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/character/tesfaction.h"

namespace GameScript { bool ReadFormIDFromSave(const BSStorage &, unsigned int &); }
extern NiPointer<PlayerCharacter> pPlayer;
#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSTESFactionBindings.cpp"
namespace GameScript { namespace { bool mem_Faction_CanPayCrimeGold(BSScript::IVirtualMachine *, unsigned int, TESFaction *); }}
namespace GameScript { namespace { unsigned int mem_Faction_GetCrimeGold(BSScript::IVirtualMachine *, unsigned int, TESFaction *); }}
namespace GameScript { namespace { unsigned int mem_Faction_GetCrimeGoldNonViolent(BSScript::IVirtualMachine *, unsigned int, TESFaction *); }}
namespace GameScript { namespace { unsigned int mem_Faction_GetCrimeGoldViolent(BSScript::IVirtualMachine *, unsigned int, TESFaction *); }}
namespace GameScript { namespace { unsigned int mem_Faction_GetInfamy(BSScript::IVirtualMachine *, unsigned int, TESFaction *); }}
namespace GameScript { namespace { unsigned int mem_Faction_GetInfamyNonViolent(BSScript::IVirtualMachine *, unsigned int, TESFaction *); }}
namespace GameScript { namespace { unsigned int mem_Faction_GetInfamyViolent(BSScript::IVirtualMachine *, unsigned int, TESFaction *); }}
namespace GameScript { namespace { unsigned int mem_Faction_GetFactionReaction(BSScript::IVirtualMachine *, unsigned int, TESFaction *, Actor *); }}
namespace GameScript { namespace { unsigned int mem_Faction_GetStolenItemValueCrime(BSScript::IVirtualMachine *, unsigned int, TESFaction *); }}
namespace GameScript { namespace { unsigned int mem_Faction_GetStolenItemValueNoCrime(BSScript::IVirtualMachine *, unsigned int, TESFaction *); }}
namespace GameScript { namespace { void mem_Faction_ModCrimeGold(BSScript::IVirtualMachine *, unsigned int, TESFaction *, int, bool); }}
namespace GameScript { namespace { void mem_Faction_PlayerPayCrimeGold(BSScript::IVirtualMachine *, unsigned int, TESFaction *, bool, bool); }}
namespace GameScript { namespace { void mem_Faction_SendAssaultAlarm(BSScript::IVirtualMachine *, unsigned int, TESFaction *); }}
namespace GameScript { namespace { bool latentMem_Faction_SendPlayerToJail(BSScript::IVirtualMachine *, unsigned int, TESFaction *, bool, bool); }}
namespace GameScript { namespace { void mem_Faction_SetAlly(BSScript::IVirtualMachine *, unsigned int, TESFaction *, TESFaction *, bool, bool); }}
namespace GameScript { namespace { void mem_Faction_SetCrimeGold(BSScript::IVirtualMachine *, unsigned int, TESFaction *, unsigned int); }}
namespace GameScript { namespace { void mem_Faction_SetCrimeGoldViolent(BSScript::IVirtualMachine *, unsigned int, TESFaction *, unsigned int); }}
namespace GameScript { namespace { void mem_Faction_SetEnemy(BSScript::IVirtualMachine *, unsigned int, TESFaction *, TESFaction *, bool, bool); }}

namespace GameScript { namespace {

bool SendPlayerToJailFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType SendPlayerToJailFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_SEND_PLAYER_TO_JAIL;
}

bool SendPlayerToJailFunctor::LoadImpl(const BSStorage &arStorage, unsigned int auiValue, bool &arValue) {
    if (ReadFormIDFromSave(arStorage, uiFactionFormID)) {
        unsigned char ucValue;
        if (arStorage.Read(1, &ucValue) == BSStorageDefs::NONE) {
            bFlags = ucValue;
            return true;
        }
        return false;
    }
    return false;
}

unsigned int mem_Faction_GetCrimeGold(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESFaction *apSelf) {
    return pPlayer->GetCrimeGoldValue(apSelf);
}

unsigned int mem_Faction_GetCrimeGoldNonViolent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESFaction *apSelf) {
    return pPlayer->GetNonViolentCrimeGoldValue(apSelf);
}

unsigned int mem_Faction_GetCrimeGoldViolent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESFaction *apSelf) {
    return pPlayer->GetViolentCrimeGoldValue(apSelf);
}

unsigned int mem_Faction_GetInfamy(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESFaction *apSelf) {
    return pPlayer->GetTotalAccumulatedCrimeGold(apSelf);
}

unsigned int mem_Faction_GetInfamyNonViolent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESFaction *apSelf) {
    return pPlayer->GetNonViolentAccumulatedCrimeGoldValue(apSelf);
}

unsigned int mem_Faction_GetInfamyViolent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESFaction *apSelf) {
    return pPlayer->GetViolentAccumulatedCrimeGoldValue(apSelf);
}

unsigned int mem_Faction_GetStolenItemValueCrime(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESFaction *apSelf) {
    return pPlayer->GetStolenItemValueCrime(apSelf);
}

unsigned int mem_Faction_GetStolenItemValueNoCrime(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESFaction *apSelf) {
    return pPlayer->GetStolenItemValueNoCrime(apSelf);
}

void mem_Faction_ModCrimeGold(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESFaction *apSelf, int arg1, bool arg2) {
    pPlayer->ModCrimeGoldValue(apSelf, arg2, arg1);
}

void mem_Faction_PlayerPayCrimeGold(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESFaction *apSelf, bool arg1, bool arg2) {
    pPlayer->PayFine(apSelf, arg2, arg1);
}

void mem_Faction_SetCrimeGold(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESFaction *apSelf, unsigned int arg1) {
    pPlayer->SetCrimeGoldValue(apSelf, false, arg1);
}

void mem_Faction_SetCrimeGoldViolent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESFaction *apSelf, unsigned int arg1) {
    pPlayer->SetCrimeGoldValue(apSelf, true, arg1);
}

}}  // namespace GameScript

namespace GameScript {

void BindTESFactionTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESFaction::uiTypeID, "Faction");
}

void BindTESFactionToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 390);

    BIND_MEM(0, TESFaction, Faction, CanPayCrimeGold, bool);
    BIND_MEM(0, TESFaction, Faction, GetCrimeGold, unsigned int);
    BIND_MEM(0, TESFaction, Faction, GetCrimeGoldNonViolent, unsigned int);
    BIND_MEM(0, TESFaction, Faction, GetCrimeGoldViolent, unsigned int);
    BIND_MEM(0, TESFaction, Faction, GetInfamy, unsigned int);
    BIND_MEM(0, TESFaction, Faction, GetInfamyNonViolent, unsigned int);
    BIND_MEM(0, TESFaction, Faction, GetInfamyViolent, unsigned int);
    BIND_MEM(1, TESFaction, Faction, GetFactionReaction, unsigned int, Actor *);
    BIND_MEM(0, TESFaction, Faction, GetStolenItemValueCrime, unsigned int);
    BIND_MEM(0, TESFaction, Faction, GetStolenItemValueNoCrime, unsigned int);
    BIND_INLINE_MEM_1(TESFaction, Faction, IsFactionInCrimeGroup, bool, TESFaction *, return apSelf->IsFactionInCrimeGroup(arg1));
    BIND_INLINE_MEM_0(TESFaction, Faction, IsPlayerEnemy, bool, return apSelf->GetPCAnEnemy());
    BIND_INLINE_MEM_0(TESFaction, Faction, IsPlayerExpelled, bool, return apSelf->GetPCExpelled());
    BIND_MEM(2, TESFaction, Faction, ModCrimeGold, void, int, bool);
    BIND_MEM(2, TESFaction, Faction, PlayerPayCrimeGold, void, bool, bool);
    BIND_MEM(0, TESFaction, Faction, SendAssaultAlarm, void);
    BIND_LATENT_MEM(2, TESFaction, Faction, SendPlayerToJail, void, bool, bool);
    BIND_MEM(3, TESFaction, Faction, SetAlly, void, TESFaction *, bool, bool);
    BIND_MEM(1, TESFaction, Faction, SetCrimeGold, void, unsigned int);
    BIND_MEM(1, TESFaction, Faction, SetCrimeGoldViolent, void, unsigned int);
    BIND_MEM(3, TESFaction, Faction, SetEnemy, void, TESFaction *, bool, bool);
    BIND_INLINE_MEM_1(TESFaction, Faction, SetPlayerEnemy, void, bool, apSelf->SetPCAnEnemy(arg1, true));
    BIND_INLINE_MEM_1(TESFaction, Faction, SetPlayerExpelled, void, bool, apSelf->SetPCExpelled(arg1));
}

}  // namespace GameScript
