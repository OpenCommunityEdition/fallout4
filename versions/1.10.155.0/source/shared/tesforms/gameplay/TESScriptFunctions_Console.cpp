#include <memory>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "bsanimation/bshkbhkxdb.h"
#include "bsaudio/bsaudiomanager.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstimer.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bscore/imemorytracker.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/memoryusagetracker.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsdevices/controlmap.h"
#include "bsdevices/usereventdefines.h"
#include "bsdevices/xprefsettings.h"
#include "bsdiag/memoryblockwriter.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bsgeometryconstructor.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsportalgraph.h"
#include "bsmain/bsscenegraph.h"
#include "bsmain/bsutilities.h"
#include "bsmain/iomanager.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/ui.h"
#include "bsmenu/uimessagequeue.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourcestream.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsfogproperty.h"
#include "bsshader/bsmeshcombinercomputeshader.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshaderutil.h"
#include "bsshader/imagespacedata.h"
#include "bsshader/imagespaceeffecthdr.h"
#include "bsshader/imagespacemanager.h"
#include "bsshader/shaders/bseffectshaderproperty.h"
#include "bsshader/shadowscenenode.h"
#include "bssystem/archive.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssystemfile.h"
#include "bssystem/bstsmartpointer.h"
#include "bssystem/wildcard.h"
#include "game/ai/actor.h"
#include "game/ai/actorequipmanager.h"
#include "game/ai/actormediator.h"
#include "game/ai/animation/animationstreamsaveloadgame.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/detection/actorknowledge.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/interface/interface3drenderer.h"
#include "game/interface/menucontrols.h"
#include "game/interface/menus/console.h"
#include "game/interface/menus/consolelog.h"
#include "game/interface/pipboymanager.h"
#include "game/interface/uimessagedata.h"
#include "game/interface/uisaveloadmanager.h"
#include "game/magic/activeeffect.h"
#include "game/misc/main.h"
#include "game/misc/memorymanagerfile.h"
#include "game/misc/scenegraph.h"
#include "game/misc/seendata.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/bgssaveloadmanager.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamesubbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bgsgamevm.h"
#include "game/script/eventhandlers/bgsgamescriptdistanceeventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptloseventhandler.h"
#include "game/script/eventhandlers/bgsgamescripttimereventhandler.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/bsresourcenibinarystream.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nifrustum.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nipointlight.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nifile.h"
#include "sdk/nvidia/include/gfsdk_ssao.h"
#include "shared/ai/tescondition.h"
#include "shared/camera/tescamera.h"
#include "shared/distantterrain/bgsterrainmanager.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/extradata/extradatacell.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/facegen/bsfacegenmanager.h"
#include "shared/fileio/modelloader.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesproduceform.h"
#include "shared/magic/spellitem.h"
#include "shared/misc/bgsdynamicpersistencemanager.h"
#include "shared/misc/bgsgrassmanager.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgstextureusemap.h"
#include "shared/misc/localmap.h"
#include "shared/misc/refvisualization.h"
#include "shared/misc/screensplatter.h"
#include "shared/misc/workshop.h"
#include "shared/misc/xgamesetting.h"
#include "shared/radiant_story/bgsstoryteller.h"
#include "shared/sky/atmosphere.h"
#include "shared/sky/sky.h"
#include "shared/speedtree/bstreemanager.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsquestobjective.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesqueststage.h"
#include "shared/tesforms/character/tesquesttarget.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/gameplay/bgsinstancenamingrules.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/gameplay/tesglobal.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/gameplay/tesscriptfunctions_console.local.h"
#include "shared/tesforms/gameplay/tesscriptshared.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjecttree.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesclimate.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectcell_priv.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesweather.h"
#include "shared/tesforms/world/tesworldspace.h"
#include "shared/water/teswater.h"

extern SettingT<INIPrefSettingCollection> bScreenSpaceBokeh;
extern SettingT<INIPrefSettingCollection> bLensFlare;
extern SettingT<INISettingCollection> fSSLRIntensity;
extern SettingT<INISettingCollection> fSSLRBlendingPower;
extern SettingT<INISettingCollection> fSSLRAngleThreshold;
extern SettingT<INISettingCollection> fSSLREdgeFadeFactor;
extern SettingT<INISettingCollection> fSSLRVerticalBlurPower;
extern SettingT<INISettingCollection> fSSLRVerticalAlignmentPower;
extern SettingT<INISettingCollection> fSSLRVerticalStretchingPower;
extern SettingT<INISettingCollection> fSSLRRayStepScale;
extern SettingT<INISettingCollection> bZPrePass;
namespace bhkUtilFunctions { void AddVelocity(NiAVObject *apObject, const NiPoint3 &aVelocity, bool abReset); }
namespace { extern bool bFXCamEnabled; }
static bool bcameraPreviouslyEnabled = true;
namespace { extern bool bFXCam_RestorePlayerCamState; }
extern BGSSaveLoadManager *pSaveLoadManager;
namespace InterfaceStrings { const BSFixedString &QConsole(); }
namespace { BSResourceNiBinaryStream *BinaryStreamWithRescan(const char *); }
extern SettingT<INIPrefSettingCollection> bEnableStoryManagerLogging;
extern SettingT<INIPrefSettingCollection> iStoryManagerLoggingEvent;
extern bool bResizeBookViewportThisFrame;
extern float fFPBookViewportX1;
extern float fFPBookViewportX2;
extern float fFPBookViewportY1;
extern float fFPBookViewportY2;
namespace Workshop { BGSConstructibleObject *GetRecipe(unsigned int aFormID); }
namespace Workshop { bool IsWorkshopActi(const TESObjectREFR &arRefr); }
namespace Workshop { void AddStoredItem(TESObjectREFR *apWorkshop, const TESForm *apItem, unsigned int aCount); }
namespace Workshop { TESObjectREFR *StartNearbyWorkshop(Workshop::StartWorkshopStatus &arStatus); }
static bool bdebugSetS = false;
namespace NVHBAO { extern GFSDK_SSAO_Parameters_D3D11 Params; }
namespace BSResource { BSResource::ErrorCode RescanFor(const char *apNameText, BSResource::Location *apOptionalStart, bool abForceLooseScan); }
namespace Rumble { void SetRumble(bool); }
extern NiPointer<PlayerCharacter> pPlayer;
extern unsigned int uiBookOffsetX;
extern unsigned int uiBookOffsetY;
extern bool bSetBookOffsetOverride;
namespace Workshop { bool DumpPowerGrids(TESObjectREFR &); }
namespace BSGraphics { extern State gState; }
namespace Workshop { void GetLoadedCounts(unsigned int &, unsigned int &); }
namespace Workshop { void ScrapAll(unsigned int &, unsigned int &); }
namespace BSDismember { void CalculateValidDismembermentLocations(Actor *, bool); }
namespace MagicSystem { bool GetShowMagicStats(); }
namespace MagicSystem { void SetShowMagicStats(bool); }
extern Main *appMain;
#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\Gameplay\\TESScriptFunctions_Console.cpp"
extern const char *pAppININame;
extern const char *pAppCustomININame;
extern const char *pAppPrefININame;
extern SettingT<INISettingCollection> uGridsToLoad;
namespace DPageSettings {
void Write(const char *apFileName);
}
extern BGSSaveLoadGame *pSaveLoadGame;
extern TES *tes;
namespace BSSystemFileStreamer { void QueryHitMissStats(unsigned __int64 &, unsigned __int64 &, unsigned __int64 &, unsigned __int64 &); }
namespace BSPreCulledObjects { bool QWantEnabled(); }
namespace BSPreCulledObjects { void SetWantEnabled(bool); }
namespace BSPreCulledObjects { bool QTempDisabled(); }
namespace BSPreCulledObjects { bool QEnabled(); }
namespace InterfaceStrings { const BSFixedString &QSPECIALMenu(); }
namespace DrawWorld { BSShaderAccumulator *QWorldAccum(); }
extern SettingT<INISettingCollection> bPipboyDisableFX;
extern SCRIPT_FUNCTION scriptConsole[];
extern SCRIPT_FUNCTION scriptFunctions[];
namespace BSGraphics {
extern RenderTargetManager gRenderTargetManager;
}
namespace InterfaceStrings {
const BSFixedString &QBookMenu();
}
namespace InterfaceStrings {
const BSFixedString &QExamineMenuItem3D();
}
namespace Interface3D {
unsigned int EnumerateRenderers(std::function<void __cdecl(Renderer *)> aFunctor, bool abEnabledOnly);
}
namespace ScriptUtil {
BSPointerHandle<TESObjectREFR> PlaceAtMeFunctionBase(TESObjectREFR *apTarget, TESObject *apObject, unsigned int auiCount, const NiPoint3 &arLocation, const NiPoint3 &arAngle, float afScale, bool abForcePersist, bool abInitiallyDisabled);
}
extern IOManager *pIOManager;
namespace BSSystemFileStreamer {
void UncacheAll(bool abBlock);
}
namespace BSResource {
class Location;
}
namespace BSResource {
void RegisterPrefix(const char *apPrefix, const char *apPath, Location *apLocation);
}
namespace BGSAnimationSystemUtils {
bool InitializeActorInstant(Actor &arActor, bool abForce);
}
namespace  {
unsigned int uiMaxExpectedLoadedActorSC = 64;
}

namespace {

void PrintStringArray(const char *asHeader, const char *asEmptyText, const char *asSeperator,
                      const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &arkStringArray) {
    char sbuffer[256] = {0};
    BSsprintf(sbuffer, sizeof(sbuffer), asHeader);
    if (arkStringArray.QSize() > 0) {
        bool bfirstItem = true;
        arkStringArray.ForEach([&](const BSFixedString &asString) -> BSContainer::ForEachResult {
            if (!bfirstItem)
                BSstrcat(sbuffer, sizeof(sbuffer), asSeperator);
            BSstrcat(sbuffer, sizeof(sbuffer), asString);
            bfirstItem = false;
            return BSContainer::Continue;
        });
    } else {
        BSstrcat(sbuffer, sizeof(sbuffer), asEmptyText);
    }
    ConsoleLog::QInstance().PrintLine(sbuffer);
}

int CaseInsensitiveCompare(const BSFixedString &asArg1, const BSFixedString &asArg2) {
    return BSstricmp(asArg1, asArg2);
}

// Splits "left.right" in two. Without a separator all of it is in one of them, as abDefaultToLeft says.
void SplitString(const char *asString, char acSeperator, BSFixedString &arsLeft, BSFixedString &arsRight, bool abDefaultToLeft) {
    if (abDefaultToLeft) {
        arsLeft << asString;
        arsRight = BSFixedString::QEmptyString();
    } else {
        arsLeft = BSFixedString::QEmptyString();
        arsRight << asString;
    }

    const char *sseperator = strchr(asString, acSeperator);
    if (sseperator) {
        const unsigned int uibufferSizeC = BSstrlen(asString) + 1;
        MemoryManager::AutoScrapBuffer kbuffer(uibufferSizeC, 8);
        char *sbuffer = static_cast<char *>(kbuffer.QPtr());
        BSstrcpy(sbuffer, uibufferSizeC, asString);
        sbuffer[sseperator - asString] = '\0';
        arsLeft << sbuffer;
        arsRight << sseperator + 1;
    }
}

// Puts a * at both ends that do not have a wildcard yet.
void MakeSubstringMatch(BSFixedString &arsMatchString) {
    if (!arsMatchString.QEmpty()) {
        const char cfirstChar = arsMatchString[0];
        const char clastChar = arsMatchString[arsMatchString.QLength() - 1];

        BSStaticStringT<1024> sbuffer;
        if (cfirstChar != '*' && cfirstChar != '?')
            sbuffer.SPrintF("*%s", static_cast<const char *>(arsMatchString));
        else
            sbuffer = arsMatchString;
        if (clastChar != '*' && clastChar != '?')
            sbuffer += "*";

        arsMatchString << sbuffer;
    }
}

bool PrintPapyrusVariableToConsole(const BSTSmartPointer<BSScript::Object> &apObj, const BSTSmartPointer<BSScript::ObjectTypeInfo> &apType,
                                   unsigned int auiVarIndex, const BSFixedString &asName,
                                   const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    bool bretVal = false;
    BSScript::Variable kvar;
    if (auiVarIndex != 0xFFFFFFFF && apVM->GetVariableValue(apObj, auiVarIndex, kvar)) {
        bool bisConst = apType->GetVariableIsConst(auiVarIndex, true);
        BSScript::TypeInfo kvarType = kvar.QType();

        char sbuffer[256];
        kvar.CastToString(sbuffer, sizeof(sbuffer), true, true);
        ConsoleLog::QInstance().PrintLine("\t\t%s%s%s = %s", static_cast<const char *>(asName), kvarType.QIsArrayType() ? "[]" : "",
                                          bisConst ? " const" : "", sbuffer);
        bretVal = true;
    }
    return bretVal;
}

template <class T>
bool PrintPapyrusPropertyGroupToConsole(const BSTSmartPointer<BSScript::Object> &apObj,
                                        const BSTSmartPointer<BSScript::ObjectTypeInfo> &apType,
                                        const BSTSmartPointer<BSScript::PropertyGroupInfo> &apPropertyGroup,
                                        BSScrapArray<BSFixedString> &arVarNamesA, const BSTSmartPointer<BSScript::IVirtualMachine> &apVM,
                                        const BSFixedString &asVarMatchPattern, const T &aPrintHeader) {
    bool bprintedProperties = false;
    bool bfilteringForVariables = !asVarMatchPattern.QEmpty();

    if (apPropertyGroup->QHasProperties()) {
        bool blocalHeaderPrinted = false;

        auto printLocalHeader = [&]() {
            if (!blocalHeaderPrinted) {
                blocalHeaderPrinted = true;
                aPrintHeader();

                if (apPropertyGroup->QName().QEmpty())
                    ConsoleLog::QInstance().PrintLine("\tUngrouped Auto Properties:");
                else
                    ConsoleLog::QInstance().PrintLine("\t%s:", static_cast<const char *>(apPropertyGroup->QName()));
            }
        };

        apPropertyGroup->ForEachPropertyName([&](const BSFixedString &asPropertyName) -> BSContainer::ForEachResult {
            if (!bfilteringForVariables || WildCard::Match(asPropertyName, asVarMatchPattern, 0)) {
                // The property can come from a parent of the type.
                BSTSmartPointer<BSScript::ObjectTypeInfo> pcurType = apType;
                BSScript::PropertyTypeInfo kpropTypeInfo;
                do {
                    kpropTypeInfo = pcurType->GetProperty(asPropertyName, true);
                    pcurType->QParent(pcurType);
                } while (pcurType && kpropTypeInfo.QPermissions() == BSScript::PropertyTypeInfo::NONE);

                if (kpropTypeInfo.QIsAutoProp()) {
                    printLocalHeader();
                    unsigned int uivarIndex = kpropTypeInfo.QAutoVarIndex();
                    if (PrintPapyrusVariableToConsole(apObj, apType, uivarIndex, asPropertyName, apVM)) {
                        // Do not print it again with the variables.
                        BSFixedString svarName;
                        if (apType->GetNameForVariable(svarName, uivarIndex)) {
                            unsigned int uiindex = SortedFind(arVarNamesA, svarName, CaseInsensitiveCompare);
                            if (uiindex < arVarNamesA.QSize())
                                arVarNamesA.Remove(uiindex);
                        }
                        bprintedProperties = true;
                    }
                }
            }
            return BSContainer::Continue;
        });
    }

    return bprintedProperties;
}

template <class T>
bool PrintPapyrusObject(BSScript::Object *apObj, const BSTSmartPointer<BSScript::IVirtualMachine> &apVM,
                        const BSFixedString &asVarMatchPattern, const T &aPrintHeader) {
    bool bprintedObject = false;
    bool bfilteringForVariables = !asVarMatchPattern.QEmpty();

    BSTSmartPointer<BSScript::ObjectTypeInfo> ptype;
    apObj->QObjectType(ptype);
    if (ptype) {
        bool bprintedVarHeader = false;

        auto printVarHeader = [&]() {
            if (!bprintedVarHeader) {
                bprintedVarHeader = true;
                aPrintHeader();
                ConsoleLog::QInstance().PrintLine("%s:", static_cast<const char *>(ptype->QName()));
            }
        };

        if (!bfilteringForVariables) {
            printVarHeader();

            GameScript::TimerEventHandler::QInstance().ForEachTimer(
                *apObj, [](unsigned int auiTimerID, float afTimeLeft) -> BSContainer::ForEachResult {
                    ConsoleLog::QInstance().PrintLine("\tReal-time timer %u expires in %.2f seconds", auiTimerID, afTimeLeft);
                    return BSContainer::Continue;
                });
            GameScript::TimerEventHandler::QInstance().ForEachGameTimeTimer(
                *apObj, [](unsigned int auiTimerID, float afTimeLeft) -> BSContainer::ForEachResult {
                    ConsoleLog::QInstance().PrintLine("\tGame-time timer %u expires in %.2f hours", auiTimerID, afTimeLeft);
                    return BSContainer::Continue;
                });

            ConsoleLog::QInstance().PrintLine("\tScript state = \"%s\"", static_cast<const char *>(apObj->QState()));
        }

        BSScrapArray<BSFixedString> svarNamesA;
        ptype->ForEachVariable([&](const BSFixedString &asName, const BSScript::TypeInfo &, bool, unsigned int) -> BSContainer::ForEachResult {
            svarNamesA.Add(asName);
            return BSContainer::Continue;
        }, BSScript::ObjectTypeInfo::PARENTS_FIRST);
        QuickSort(svarNamesA, CaseInsensitiveCompare);

        BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo> > ppropertyGroupsA;
        ptype->MergePropertyGroups(ppropertyGroupsA, BSScript::ObjectTypeInfo::PARENTS_FIRST);

        bool bprintedProperties = false;
        BSTSmartPointer<BSScript::Object> spobj(apObj);
        BSTSmartPointer<BSScript::PropertyGroupInfo> pungroupedGroup;

        ppropertyGroupsA.ForEach([&](const BSTSmartPointer<BSScript::PropertyGroupInfo> &apCurGroup) -> BSContainer::ForEachResult {
            if (apCurGroup != nullptr) {
                if (apCurGroup->QName() == BSScript::Constants::sUngroupedPropertyGroupNameC)
                    pungroupedGroup = apCurGroup;
                else
                    bprintedProperties = PrintPapyrusPropertyGroupToConsole(spobj, ptype, apCurGroup, svarNamesA, apVM, asVarMatchPattern,
                                                                            printVarHeader) || bprintedProperties;
            }
            return BSContainer::Continue;
        });

        if (pungroupedGroup != nullptr)
            bprintedProperties = PrintPapyrusPropertyGroupToConsole(spobj, ptype, pungroupedGroup, svarNamesA, apVM, asVarMatchPattern,
                                                                    printVarHeader) || bprintedProperties;
        if (!bprintedProperties && bprintedVarHeader) {
            if (bfilteringForVariables)
                ConsoleLog::QInstance().PrintLine("\tNo matching auto properties");
            else
                ConsoleLog::QInstance().PrintLine("\tNo auto properties");
        }

        bool blocalHeaderPrinted = false;
        auto printLocalHeader = [&]() {
            if (!blocalHeaderPrinted) {
                blocalHeaderPrinted = true;
                ConsoleLog::QInstance().PrintLine("\tVariables:");
            }
        };

        if (!bfilteringForVariables)
            printLocalHeader();

        bool bprintedVars = false;
        svarNamesA.ForEach([&](const BSFixedString &asVarName) -> BSContainer::ForEachResult {
            if (!bfilteringForVariables || WildCard::Match(asVarName, asVarMatchPattern, 0)) {
                printVarHeader();
                printLocalHeader();
                bprintedVars = PrintPapyrusVariableToConsole(spobj, ptype, ptype->GetVariableIndex(asVarName), asVarName, apVM) || bprintedVars;
            }
            return BSContainer::Continue;
        });

        if (!bprintedVars && blocalHeaderPrinted)
            ConsoleLog::QInstance().PrintLine("\t\tNo variables");

        bprintedObject = bprintedVars || bprintedProperties;
    }
    return bprintedObject;
}

template <class T>
void PrintPapyrusValues(unsigned __int64 ahObj, const BSTSmartPointer<BSScript::IVirtualMachine> &apVM,
                        const char *asScriptAndVarMatchPattern, const T &aPrintHeader) {
    BSFixedString sscriptMatch, svarMatch;
    if (!BSstrempty(asScriptAndVarMatchPattern)) {
        SplitString(asScriptAndVarMatchPattern, '.', sscriptMatch, svarMatch, false);
        MakeSubstringMatch(sscriptMatch);
        MakeSubstringMatch(svarMatch);
    }
    bool bfilteringForScript = !sscriptMatch.QEmpty();
    bool bfilteringForVar = !svarMatch.QEmpty();

    bool bprintedObjects = false;
    bool bheaderPrinted = false;
    auto printHeaderWrapper = [&]() {
        if (!bheaderPrinted) {
            bheaderPrinted = true;
            aPrintHeader();
        }
    };

    apVM->ForEachBoundObject(ahObj, [&](BSScript::Object *apObj) -> BSContainer::ForEachResult {
        bool bprintVars = !bfilteringForScript;
        if (bfilteringForScript && apObj) {
            BSTSmartPointer<BSScript::ObjectTypeInfo> pobjType;
            apObj->QObjectType(pobjType);
            if (pobjType)
                bprintVars = WildCard::Match(pobjType->QName(), sscriptMatch, 0);
        }
        if (bprintVars)
            bprintedObjects = PrintPapyrusObject(apObj, apVM, svarMatch, printHeaderWrapper) || bprintedObjects;
        return BSContainer::Continue;
    });

    if (!bprintedObjects) {
        printHeaderWrapper();
        if (bfilteringForScript || bfilteringForVar)
            ConsoleLog::QInstance().PrintLine("No matches found");
        else
            ConsoleLog::QInstance().PrintLine("No papyrus scripts attached");
    }
}

PrintPapyrusObjectsOnAliasToConsole::PrintPapyrusObjectsOnAliasToConsole(const BSTSmartPointer<BSScript::IVirtualMachine> &aspVM,
                                                                         const char *aPapyrusVarAndScriptName)
    : CallerHeader(nullptr), spVM(aspVM), PapyrusVarAndScriptName(aPapyrusVarAndScriptName) {}

template <class T>
PrintPapyrusObjectsOnAliasToConsole::PrintPapyrusObjectsOnAliasToConsole(const BSTSmartPointer<BSScript::IVirtualMachine> &aspVM,
                                                                         const char *aPapyrusVarAndScriptName, T &aCallerHeader)
    : CallerHeader(aCallerHeader), spVM(aspVM), PapyrusVarAndScriptName(aPapyrusVarAndScriptName) {}

BSContainer::ForEachResult PrintPapyrusObjectsOnAliasToConsole::operator()(const BGSRefAlias &arRefAlias) {
    TESQuest *pquest = arRefAlias.QOwningQuest();
    BSFixedString questName("<Null quest>");
    unsigned int questFormID = 0;
    if (pquest) {
        questName = BSFixedString(pquest->GetFormEditorID());
        questFormID = pquest->GetFormID();
    }

    bool callerHeaderPrinted = false;
    auto printHeader = [&]() {
        if (!callerHeaderPrinted) {
            callerHeaderPrinted = true;
            if (CallerHeader.Functor)
                CallerHeader.Functor();
        }

        BSStaticStringT<512> headerText;
        headerText.SPrintF("--- Papyrus - Alias %s on Quest %s (%08X)", static_cast<const char *>(arRefAlias.QName()),
                           static_cast<const char *>(questName), questFormID);
        ConsoleLog::QInstance().PrintLine(headerText.QString());
    };

    unsigned __int64 objHandle = spVM->GetObjectHandlePolicy().GetHandleForObject(BGSRefAlias::uiTypeID, &arRefAlias);
    PrintPapyrusValues(objHandle, spVM, PapyrusVarAndScriptName, printHeader);
    return BSContainer::Continue;
}

PrintPapyrusObjectsOnMagicEffectToConsole::PrintPapyrusObjectsOnMagicEffectToConsole(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM,
                                                                                     const char *asPapyrusVarAndScriptName)
    : pvm(apVM), sPapyrusVarAndScriptName(asPapyrusVarAndScriptName) {}

BSContainer::ForEachResult PrintPapyrusObjectsOnMagicEffectToConsole::operator()(const BSTSmartPointer<ActiveEffect> &arspEffect) {
    if (arspEffect && arspEffect->QUniqueID() != 0) {
        auto printHeader = [&]() {
            BSStaticStringT<512> sheaderText;
            sheaderText.SPrintF("--- Papyrus - Active magic effect %hu", arspEffect->QUniqueID());
            ConsoleLog::QInstance().PrintLine(sheaderText.QString());
        };

        unsigned __int64 hobjHandle = pvm->GetObjectHandlePolicy().GetHandleForObject(ActiveEffect::uiTypeID, arspEffect.GetPtr());
        PrintPapyrusValues(hobjHandle, pvm, sPapyrusVarAndScriptName, printHeader);
    }
    return BSContainer::Continue;
}

bool GetFunctionFromPapyrusObject(const BSTSmartPointer<BSScript::ObjectTypeInfo> &apObjType, const BSFixedString &asFunction,
                                  BSTSmartPointer<BSScript::IFunction> &arpFunction) {
    arpFunction = nullptr;
    BSTSmartPointer<BSScript::ObjectTypeInfo> pcurType = apObjType;
    while (pcurType != nullptr && arpFunction == nullptr) {
        pcurType->GetStateFunction(BSScript::Constants::sEmptyStateNameC, asFunction, arpFunction, true);
        pcurType->QParent(pcurType);
    }
    return arpFunction != nullptr;
}

// The value of a variable of a script of the old kind, when it is a reference or a number as abWantRef says.
bool GetOldVariableValue(const char *asName, bool abWantRef, const Script *apScript, const ScriptLocals *apScriptLocals, float &arValue) {
    bool success = false;
    if (apScript && apScriptLocals) {
        unsigned int uivarIndex = 0;
        if (apScript->FindVariable(asName, &uivarIndex) && apScriptLocals->IsReferenceVariable(uivarIndex) == abWantRef) {
            success = true;
            arValue = apScriptLocals->GetVariable(uivarIndex, apScript);
        }
    }
    return success;
}

bool CalculateFormFromString(const char *const apString, const Script *const apScript, const ScriptLocals *const apScriptLocals,
                             TESForm *&arpOutForm) {
    bool retVal = false;
    arpOutForm = nullptr;
    if (BSstrempty(apString) || BSstricmp(apString, "none") == 0) {
        retVal = true;
    } else if (BSstricmp(apString, "Player") == 0) {
        arpOutForm = pPlayer;
        retVal = true;
    } else if (BSstricmp(apString, "selected") == 0) {
        arpOutForm = Script::QScopeRef();
        retVal = true;
    } else {
        arpOutForm = TESForm::GetFormByEditorID(apString);
        if (arpOutForm)
            retVal = true;
    }

    if (!retVal) {
        char *pendPos = nullptr;
        unsigned int formID = strtoul(apString, &pendPos, 16);
        arpOutForm = TESForm::GetFormByNumericID(formID);
        if (arpOutForm) {
            retVal = true;
        } else {
            float oldScriptValue = 0.0f;
            if (GetOldVariableValue(apString, true, apScript, apScriptLocals, oldScriptValue)) {
                Script::GetNumericIDFromFloat(formID, oldScriptValue);
                arpOutForm = TESForm::GetFormByNumericID(formID);
                retVal = arpOutForm != nullptr;
            }
        }
    }
    return retVal;
}

// An alias as "quest.alias", or as "alias" of the quest that the console works on.
bool CalculateAliasFromString(const char *const apString, const Script *const apScript, const ScriptLocals *const apScriptLocals,
                              BGSBaseAlias *&arpOutAlias) {
    bool success = false;
    TESQuest *paliasQuest = Console::QScopeQuest();
    BSFixedString questName, aliasName;
    SplitString(apString, '.', questName, aliasName, false);
    if (!questName.QEmpty()) {
        TESForm *pquestForm = nullptr;
        if (CalculateFormFromString(questName, apScript, apScriptLocals, pquestForm) && pquestForm && pquestForm->GetFormType() == QUST_ID)
            paliasQuest = static_cast<TESQuest *>(pquestForm);
        else
            paliasQuest = nullptr;
    }

    if (paliasQuest) {
        arpOutAlias = paliasQuest->GetAlias(aliasName);
        success = arpOutAlias != nullptr;
    }
    return success;
}

template <class T>
bool PapyrusFormStringToVar(const char *const apString, const Script *const apScript, const ScriptLocals *const apScriptLocals,
                            const BSTSmartPointer<BSScript::ObjectTypeInfo> &aspTargetType, BSScript::IVirtualMachine &arVM,
                            BSScript::Variable &arVar, const T &aErrorFunctor) {
    bool success = false;
    TESForm *pform = nullptr;
    if (CalculateFormFromString(apString, apScript, apScriptLocals, pform)) {
        const unsigned __int64 objHandle = arVM.GetObjectHandlePolicy().GetHandleForObject(TESForm::uiTypeID, pform);
        success = GameScript::CreateVarFromValue(objHandle, aspTargetType, arVM, arVar);
        if (!success) {
            BSStaticStringT<256> errorBuffer;
            errorBuffer.SPrintF("%s is not the right type", apString);
            aErrorFunctor(errorBuffer.QString());
        }
    } else {
        BSStaticStringT<256> errorBuffer;
        errorBuffer.SPrintF("%s is not a known form", apString);
        aErrorFunctor(errorBuffer.QString());
    }
    return success;
}

template <class T>
bool PapyrusAliasStringToVar(const char *const apString, const Script *const apScript, const ScriptLocals *const apScriptLocals,
                             const BSTSmartPointer<BSScript::ObjectTypeInfo> &aspTargetType, BSScript::IVirtualMachine &arVM,
                             BSScript::Variable &arVar, const T &aErrorFunctor) {
    bool success = false;
    BGSBaseAlias *palias = nullptr;
    if (CalculateAliasFromString(apString, apScript, apScriptLocals, palias)) {
        const unsigned __int64 objHandle = arVM.GetObjectHandlePolicy().GetHandleForObject(BGSBaseAlias::uiTypeID, palias);
        success = GameScript::CreateVarFromValue(objHandle, aspTargetType, arVM, arVar);
        if (!success) {
            BSStaticStringT<256> errorBuffer;
            errorBuffer.SPrintF("%s is not the right type", apString);
            aErrorFunctor(errorBuffer.QString());
        }
    } else {
        BSStaticStringT<256> errorBuffer;
        errorBuffer.SPrintF("%s is not a known alias", apString);
        aErrorFunctor(errorBuffer.QString());
    }
    return success;
}

// For a parameter of the type ScriptObject, which can be anything.
template <class T>
bool PapyrusBaseObjStringToVar(const char *const apString, const Script *const apScript, const ScriptLocals *const apScriptLocals,
                               const BSTSmartPointer<BSScript::ObjectTypeInfo> &aspTargetType, BSScript::IVirtualMachine &arVM,
                               BSScript::Variable &arVar, const T &aErrorFunctor) {
    bool success = false;
    const BSScript::IObjectHandlePolicy &handlePolicy = arVM.GetObjectHandlePolicy();
    unsigned __int64 objHandle = handlePolicy.EmptyHandle();

    TESForm *pform = nullptr;
    BGSBaseAlias *palias = nullptr;
    bool validHandle = true;
    if (CalculateFormFromString(apString, apScript, apScriptLocals, pform)) {
        objHandle = handlePolicy.GetHandleForObject(TESForm::uiTypeID, pform);
    } else if (CalculateAliasFromString(apString, apScript, apScriptLocals, palias)) {
        objHandle = handlePolicy.GetHandleForObject(BGSBaseAlias::uiTypeID, palias);
    } else {
        validHandle = false;
        BSStaticStringT<256> errorBuffer;
        errorBuffer.SPrintF("%s is not a known form or alias", apString);
        aErrorFunctor(errorBuffer.QString());
    }

    if (validHandle) {
        success = GameScript::CreateVarFromValue(objHandle, aspTargetType, arVM, arVar);
        if (!success) {
            BSStaticStringT<256> errorBuffer;
            errorBuffer.SPrintF("%s is not the right type", apString);
            aErrorFunctor(errorBuffer.QString());
        }
    }
    return success;
}

template <class T>
bool PapyrusObjectStringToVar(const BSFixedString &aString, const Script *const apScript, const ScriptLocals *const apScriptLocals,
                              const BSTSmartPointer<BSScript::ObjectTypeInfo> &aspTargetType, BSScript::IVirtualMachine &arVM,
                              BSScript::Variable &arVar, const T &aErrorFunctor) {
    static const BSFixedString sNoneValueC("none");

    bool success = true;
    if (aString.QEmpty() || aString == sNoneValueC) {
        arVar = BSScript::Variable(BSScript::TypeInfo(aspTargetType, false));
    } else {
        enum BaseType {
            Unknown,
            BaseObject,
            Form,
            Alias,
        };

        BaseType baseParamType = aspTargetType->QName() == BSScript::Constants::sBaseObjectNameC ? BaseObject : Unknown;
        if (baseParamType == Unknown) {
            BSTSmartPointer<BSScript::ObjectTypeInfo> spaliasType;
            arVM.GetScriptObjectType(BGSBaseAlias::uiTypeID, spaliasType);
            BSTSmartPointer<BSScript::ObjectTypeInfo> spformType;
            arVM.GetScriptObjectType(TESForm::uiTypeID, spformType);

            BSTSmartPointer<BSScript::ObjectTypeInfo> spcoreType = aspTargetType;
            while (baseParamType == Unknown && spcoreType) {
                if (spcoreType == spaliasType)
                    baseParamType = Alias;
                else if (spcoreType == spformType)
                    baseParamType = Form;
                else
                    spcoreType->QParent(spcoreType);
            }
        }

        switch (baseParamType) {
        case BaseObject:
            success = PapyrusBaseObjStringToVar(aString, apScript, apScriptLocals, aspTargetType, arVM, arVar, aErrorFunctor);
            break;
        case Form:
            success = PapyrusFormStringToVar(aString, apScript, apScriptLocals, aspTargetType, arVM, arVar, aErrorFunctor);
            break;
        case Alias:
            success = PapyrusAliasStringToVar(aString, apScript, apScriptLocals, aspTargetType, arVM, arVar, aErrorFunctor);
            break;
        default:
            aErrorFunctor("unsupported object type");
            success = false;
            break;
        }
    }
    return success;
}

template <class T>
bool PapyrusStringToVar(const BSFixedString &aString, const Script *const apScript, const ScriptLocals *const apScriptLocals,
                        const BSScript::TypeInfo &aTargetType, BSScript::IVirtualMachine &arVM, BSScript::Variable &arVar,
                        const T &aErrorFunctor) {
    bool success = true;
    switch (aTargetType.GetRawType()) {
    case BSScript::TypeInfo::OBJECT: {
        BSTSmartPointer<BSScript::ObjectTypeInfo> spobjType(aTargetType.GetObjectTypeInfo());
        success = PapyrusObjectStringToVar(aString, apScript, apScriptLocals, spobjType, arVM, arVar, aErrorFunctor);
        break;
    }
    case BSScript::TypeInfo::STRING:
        arVar = BSScript::TypeTraits<const BSFixedString &>::CreateVarFromValue(aString, arVM);
        break;
    case BSScript::TypeInfo::INT: {
        float oldScriptValue = 0.0f;
        if (GetOldVariableValue(aString, false, apScript, apScriptLocals, oldScriptValue))
            arVar = BSScript::TypeTraits<int>::CreateVarFromValue(static_cast<int>(oldScriptValue), arVM);
        else
            arVar = BSScript::TypeTraits<int>::CreateVarFromValue(atoi(aString), arVM);
        break;
    }
    case BSScript::TypeInfo::FLOAT: {
        float oldScriptValue = 0.0f;
        if (GetOldVariableValue(aString, false, apScript, apScriptLocals, oldScriptValue))
            arVar = BSScript::TypeTraits<float>::CreateVarFromValue(oldScriptValue, arVM);
        else
            arVar = BSScript::TypeTraits<float>::CreateVarFromValue(static_cast<float>(atof(aString)), arVM);
        break;
    }
    case BSScript::TypeInfo::BOOL: {
        float oldScriptValue = 0.0f;
        if (GetOldVariableValue(aString, false, apScript, apScriptLocals, oldScriptValue)) {
            arVar = BSScript::TypeTraits<bool>::CreateVarFromValue(oldScriptValue != 0.0f, arVM);
        } else {
            bool value = true;
            if (BSstricmp(aString, "false") == 0 || BSstrcmp(aString, "0") == 0 || aString.QEmpty())
                value = false;
            arVar = BSScript::TypeTraits<bool>::CreateVarFromValue(value, arVM);
        }
        break;
    }
    default:
        success = false;
        aErrorFunctor("unknown or unsupported type");
        break;
    }
    return success;
}

// The function of "script.function" or "function": a global one without an object, otherwise one of the scripts on the object.
bool PapyrusStringToFunction(const unsigned __int64 aTargetCObj, const char *const apScriptAndFunctionName, BSScript::IVirtualMachine &arVM,
                             BSTSmartPointer<BSScript::Object> &arspObject, BSTSmartPointer<BSScript::IFunction> &arspFunction) {
    bool success = false;
    BSFixedString scriptName, functionName;
    SplitString(apScriptAndFunctionName, '.', scriptName, functionName, false);

    if (aTargetCObj == arVM.GetObjectHandlePolicy().EmptyHandle()) {
        if (scriptName.QEmpty()) {
            ConsoleLog::QInstance().PrintLine(
                "Global function call must have a script name in front of it using \"script.function\" syntax");
        } else {
            BSTSmartPointer<BSScript::ObjectTypeInfo> sptype;
            if (arVM.GetScriptObjectType(scriptName, sptype) && sptype) {
                success = sptype->GetStaticFunction(functionName, arspFunction, true) && arspFunction;
                if (!success)
                    ConsoleLog::QInstance().PrintLine("Script %s does not contain a global function %s ",
                                                      static_cast<const char *>(scriptName), static_cast<const char *>(functionName));
            } else {
                ConsoleLog::QInstance().PrintLine("Unknown script %s", static_cast<const char *>(scriptName));
            }
        }
    } else if (scriptName.QEmpty()) {
        bool foundMultiple = false;
        arVM.ForEachBoundObject(aTargetCObj, [&](BSScript::Object *apObj) -> BSContainer::ForEachResult {
            if (apObj) {
                BSTSmartPointer<BSScript::ObjectTypeInfo> sptype;
                BSTSmartPointer<BSScript::IFunction> spfoundFunction;
                apObj->QObjectType(sptype);
                if (GetFunctionFromPapyrusObject(sptype, functionName, spfoundFunction) && spfoundFunction) {
                    if (arspFunction) {
                        foundMultiple = true;
                    } else {
                        arspObject = BSTSmartPointer<BSScript::Object>(apObj);
                        arspFunction = spfoundFunction;
                    }
                }
            }
            return foundMultiple ? BSContainer::Stop : BSContainer::Continue;
        });

        if (foundMultiple)
            ConsoleLog::QInstance().PrintLine(
                "Found multiple scripts containing function %s, please disambiguate using \"script.function\" syntax",
                static_cast<const char *>(functionName));
        else if (!arspObject)
            ConsoleLog::QInstance().PrintLine("No script attached to object contains a function %s",
                                              static_cast<const char *>(functionName));
        else
            success = true;
    } else if (arVM.FindBoundObject(aTargetCObj, scriptName, true, arspObject, false) && arspObject) {
        BSTSmartPointer<BSScript::ObjectTypeInfo> ptype;
        arspObject->QObjectType(ptype);
        success = GetFunctionFromPapyrusObject(ptype, functionName, arspFunction) && arspFunction;
        if (!success)
            ConsoleLog::QInstance().PrintLine("Function %s not found on script %s attached to object",
                                              static_cast<const char *>(functionName), static_cast<const char *>(scriptName));
    } else {
        ConsoleLog::QInstance().PrintLine("No script named %s is attached to the object", static_cast<const char *>(scriptName));
    }
    return success;
}

bool DispatchPapyrusFunction(const unsigned __int64 aTargetCObj, const char *const apScriptAndFunctionName,
                             const BSScrapArray<BSFixedString> &aParameters, const Script *const apScript,
                             const ScriptLocals *const apScriptLocals) {
    bool success = false;
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;
    QGlobalScriptVM(spVM);

    BSTSmartPointer<BSScript::Object> spobject;
    BSTSmartPointer<BSScript::IFunction> spfunction;
    if (PapyrusStringToFunction(aTargetCObj, apScriptAndFunctionName, *spVM, spobject, spfunction)) {
        const unsigned int funcParamCount = spfunction->GetParamCount();
        success = true;
        BSScrapArray<BSScript::Variable> parameters(funcParamCount, funcParamCount);
        for (unsigned int curParam = 0; curParam < funcParamCount; ++curParam) {
            BSFixedString curParamString;
            if (curParam < aParameters.QSize())
                curParamString = aParameters[curParam];

            BSFixedString paramName;
            BSScript::TypeInfo paramType;
            spfunction->GetParam(curParam, paramName, paramType);

            BSScript::Variable curVar;
            success = PapyrusStringToVar(curParamString, apScript, apScriptLocals, paramType, *spVM, curVar, [&](const char *aMessage) {
                ConsoleLog::QInstance().PrintLine("Function %s parameter %u failed conversion - %s",
                                                  static_cast<const char *>(spfunction->GetName()), curParam + 1, aMessage);
            });
            if (success)
                parameters[curParam] = curVar;
        }

        if (success) {
            const auto argFunctor = [&](BSScrapArray<BSScript::Variable> &arParameters) -> bool {
                AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1633);
                parameters.CopyTo(arParameters);
                return true;
            };

            bool callSuccess;
            if (spobject == nullptr)
                callSuccess = spVM->DispatchStaticCall(spfunction->GetObjectTypeName(), spfunction->GetName(), argFunctor,
                                                       BSTSmartPointer<BSScript::IStackCallbackFunctor>());
            else
                callSuccess = spVM->DispatchMethodCall(spobject, spfunction->GetName(), argFunctor,
                                                       BSTSmartPointer<BSScript::IStackCallbackFunctor>());
            if (!callSuccess)
                ConsoleLog::QInstance().PrintLine("Failed calling function %s for unknown reasons",
                                                  static_cast<const char *>(spfunction->GetName()));
        }
    }
    return success;
}

unsigned __int64 OutputInfoStream::DoRead(void *, unsigned __int64) {
    return 0;
}

const char *OutputInfoStream::PrefixName(const char *apName) {
    return apName;
}

OutputInfoStream::OutputInfoStream(const char *apFileName)
    : File(apFileName, BSSystemFile::AM_RDWR, BSSystemFile::OM_CREAT, false, 0, false), uiPos(0) {}

OutputInfoStream::~OutputInfoStream() {
    FlushBuffer();
}

OutputInfoStream::operator bool() const {
    return File.QLastError() == BSSystemFile::EC_NONE;
}

void OutputInfoStream::Seek(__int64 aiOffset) {
    unsigned __int64 uiPosition;
    File.Seek(aiOffset, BSSystemFile::SM_CUR, uiPosition);
}

unsigned __int64 OutputInfoStream::DoWrite(const void *apBuffer, unsigned __int64 auiBytes) {
    const char *psource = static_cast<const char *>(apBuffer);
    char *pdest = cBuffer + uiPos;
    unsigned __int64 uiwritten = 0;
    while (auiBytes--) {
        if (uiPos == sizeof(cBuffer))
            FlushBuffer();

        *pdest++ = psource[uiwritten];
        ++uiwritten;
        ++uiPos;
    }
    return uiwritten;
}

void OutputInfoStream::FlushBuffer() {
    if (uiPos) {
        unsigned __int64 uiwritten = 0;
        File.Write(cBuffer, uiPos, uiwritten);
        uiPos = 0;
    }
}

}  // namespace

bool Script::ShowFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset) {
    float fValue = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fValue))
        return false;

    ConsoleLog::QInstance().PrintLine("Value = %0.4f", fValue);
    return true;
}

bool Script::ShowVarsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    char spapyrusVarAndScriptName[512] = {0};
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                         spapyrusVarAndScriptName))
        return false;

    if (apRefObject) {
#ifdef BETAVERSION
        if (spapyrusVarAndScriptName[0] == '\0') {
            const char *pcomments = apRefObject->GetComments();
            if (!BSstrempty(pcomments)) {
                ConsoleLog::QInstance().PrintLine("--- Comments ---------------------------------");
                ConsoleLog::QInstance().PrintLine(pcomments);
            }
        }
#endif

        auto printHeader = []() {
            ConsoleLog::QInstance().PrintLine("--- Papyrus ---------------------------------");
        };

        BSTSmartPointer<BSScript::IVirtualMachine> pvm;
        QGlobalScriptVM(pvm);

        unsigned __int64 hobjHandle = pvm->GetObjectHandlePolicy().GetHandleForObject(apRefObject->GetFormType(), apRefObject);
        PrintPapyrusValues(hobjHandle, pvm, spapyrusVarAndScriptName, printHeader);

        PrintPapyrusObjectsOnAliasToConsole kaliasFunctor(pvm, spapyrusVarAndScriptName);
        apRefObject->ForEachAlias(kaliasFunctor);

        Actor *pactor = apRefObject->IsActor();
        if (pactor) {
            PrintPapyrusObjectsOnMagicEffectToConsole kmagicEffectsFunctor(pvm, spapyrusVarAndScriptName);
            pactor->ForEachActiveEffect(kmagicEffectsFunctor);
        }
    }
    return true;
}

bool Script::ShowInventoryVarsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &aReturnValue,
                                       unsigned int &aOffset) {
    char papyrusVarAndScriptName[512] = {0};
    if (apRefObject && ParseParameters(apParameters, apCompiledParams, aOffset, apRefObject, apContainer, apScript, apScriptLocals,
                                       papyrusVarAndScriptName)) {
        BSTSmartPointer<BSScript::IVirtualMachine> spvm;
        QGlobalScriptVM(spvm);
        GameScript::HandlePolicy &rhandlePolicy = GameVM::QInstance().QHandlePolicy();

        apRefObject->ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
            TESBoundObject *pbaseObject = arItem.QObject();
            if (pbaseObject) {
                arItem.ForEachStack([&](const BGSInventoryItem::Stack &arStack) -> BSContainer::ForEachResult {
                    bool headerPrinted = false;

                    const auto printItemHeader = [&]() {
                        if (!headerPrinted) {
                            headerPrinted = true;
                            ConsoleLog::QInstance().PrintLine("%u - %s (%08X)", arStack.QCount(),
                                                              pbaseObject->GetFormEditorIDLength() ? pbaseObject->GetFormEditorID()
                                                                                                   : TESFullName::GetFullName(pbaseObject),
                                                              pbaseObject->GetFormID());
                        }
                    };

                    unsigned short uniqueID = 0;
                    unsigned int baseID = 0;
                    arStack.QExtra().GetUniqueID(uniqueID, baseID);
                    if (uniqueID != 0) {
                        unsigned __int64 objHandle = rhandlePolicy.GetHandleForInventoryID(uniqueID, baseID);
                        PrintPapyrusValues(objHandle, spvm, papyrusVarAndScriptName, [&]() {
                            printItemHeader();
                            ConsoleLog::QInstance().PrintLine("--- Papyrus ---------------------------------");
                        });
                    }

                    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sporiginalRef(
                        arStack.QExtra().GetOriginalReferenceHandle());
                    if (sporiginalRef && sporiginalRef->HasAlias()) {
                        PrintPapyrusObjectsOnAliasToConsole aliasFunctor(spvm, papyrusVarAndScriptName, printItemHeader);
                        sporiginalRef->ForEachAlias(aliasFunctor);
                    }
                    return BSContainer::Continue;
                });
            }
            return BSContainer::Continue;
        });
    }
    return true;
}

namespace {

SetPapyrusVarFunctor::SetPapyrusVarFunctor(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM, char *apName, const char *apValue)
    : pvm(apVM), pValue(apValue) {
    if (apName) {
        // The names of variables in old scripts end with _var.
        char *pundervar = strstr(apName, "_var");
        if (pundervar)
            *pundervar = '\0';
    }
    strVar = BSFixedString(apName);
}

BSContainer::ForEachResult SetPapyrusVarFunctor::operator()(BSScript::Object *apObj) const {
    BSContainer::ForEachResult econtinue = BSContainer::Continue;
    BSTSmartPointer<BSScript::Object> pCurrentObj(apObj);
    BSTSmartPointer<BSScript::ObjectTypeInfo> ptype;
    apObj->QObjectType(ptype);
    if (ptype && ptype->HasProperty(strVar, true)) {
        BSScript::PropertyTypeInfo proptypeinfo = ptype->GetProperty(strVar, true);
        switch (proptypeinfo.QType().GetRawType()) {
        case BSScript::TypeInfo::BOOL:
            pvm->SetPropertyValue(pCurrentObj, strVar, BSScript::TypeTraits<bool>::CreateVarFromValue(BSstricmp("false", pValue) != 0, *pvm),
                                  BSTSmartPointer<BSScript::IStackCallbackFunctor>());
            break;
        case BSScript::TypeInfo::FLOAT:
            pvm->SetPropertyValue(pCurrentObj, strVar,
                                  BSScript::TypeTraits<float>::CreateVarFromValue(static_cast<float>(atof(pValue)), *pvm),
                                  BSTSmartPointer<BSScript::IStackCallbackFunctor>());
            break;
        case BSScript::TypeInfo::INT:
            pvm->SetPropertyValue(pCurrentObj, strVar, BSScript::TypeTraits<int>::CreateVarFromValue(atoi(pValue), *pvm),
                                  BSTSmartPointer<BSScript::IStackCallbackFunctor>());
            break;
        case BSScript::TypeInfo::STRING:
            pvm->SetPropertyValue(pCurrentObj, strVar, BSScript::TypeTraits<BSFixedString>::CreateVarFromValue(BSFixedString(pValue), *pvm),
                                  BSTSmartPointer<BSScript::IStackCallbackFunctor>());
            break;
        }
        econtinue = BSContainer::Stop;
    }
    return econtinue;
}

}  // namespace

bool Script::SetPapyrusVariable(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    bool bresult = true;
    if (apRefObject) {
        char pvarnameA[512] = {0};
        char pvarvalueA[512] = {0};
        bresult = ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, pvarnameA,
                                  pvarvalueA);
        if (bresult && !BSstrempty(pvarnameA) && !BSstrempty(pvarvalueA)) {
            BSTSmartPointer<BSScript::IVirtualMachine> pvm;
            QGlobalScriptVM(pvm);

            unsigned __int64 hobjHandle = pvm->GetObjectHandlePolicy().GetHandleForObject(apRefObject->GetFormType(), apRefObject);
            SetPapyrusVarFunctor kfunctor(pvm, pvarnameA, pvarvalueA);
            pvm->ForEachBoundObject(hobjHandle, kfunctor);
        }
    }
    return bresult;
}

bool Script::SetPapyrusQuestVariable(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    TESQuest *pquest = nullptr;
    char pvarnameA[512] = {0};
    char pvarvalueA[512] = {0};
    bool bresult = ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pquest,
                                   pvarnameA, pvarvalueA);
    if (bresult && pquest && !BSstrempty(pvarnameA) && !BSstrempty(pvarvalueA)) {
        BSTSmartPointer<BSScript::IVirtualMachine> pvm;
        QGlobalScriptVM(pvm);

        unsigned __int64 hobjHandle = pvm->GetObjectHandlePolicy().GetHandleForObject(pquest->GetFormType(), pquest);
        SetPapyrusVarFunctor kfunctor(pvm, pvarnameA, pvarvalueA);
        pvm->ForEachBoundObject(hobjHandle, kfunctor);
    }
    return bresult;
}

namespace {

BSContainer::ForEachResult ShowGlobalVarsFunctor(TESForm *apForm) {
    if (apForm) {
        TESGlobal *pglobal = static_cast<TESGlobal *>(apForm);
        ConsoleLog::QInstance().PrintLine("%s = %0.4f", pglobal->GetFormEditorID(), pglobal->GetValue());
    }
    return BSContainer::Continue;
}

}  // namespace

bool Script::ShowGlobalVarsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    ConsoleLog::QInstance().PrintLine("--- Global Variables -----------------------------");
    TESDataHandler::QInstance().ForEachFormOfType(GLOB_ID, ShowGlobalVarsFunctor);
    return true;
}

bool Script::ShowQuestVarsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    TESQuest *pQuest = nullptr;
    char spapyrusVarAndScriptName[512] = {0};
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pQuest,
                         spapyrusVarAndScriptName))
        return false;

    if (pQuest) {
        bool bfilteringForPapyrusVariable = !BSstrempty(spapyrusVarAndScriptName);

        auto printHeader = []() {
            ConsoleLog::QInstance().PrintLine("--- Papyrus ---------------------------------");
        };

        BSTSmartPointer<BSScript::IVirtualMachine> pvm;
        QGlobalScriptVM(pvm);

        unsigned __int64 hobjHandle = pvm->GetObjectHandlePolicy().GetHandleForObject(pQuest->GetFormType(), pQuest);
        PrintPapyrusValues(hobjHandle, pvm, spapyrusVarAndScriptName, printHeader);

        if (!bfilteringForPapyrusVariable) {
            pQuest->OutputAliases();

            const char *pstatetext = "Stopped";
            if (pQuest->QWaitingOnStage())
                pstatetext = "Waiting For Stage";
            else if (pQuest->QWaitingOnPromote())
                pstatetext = "Waiting For Promotion";
            else if (pQuest->QRunning())
                pstatetext = "Running";
            else if (pQuest->QEnabled())
                pstatetext = "Enabled (but not running or waiting)";

            ConsoleLog::QInstance().PrintLine("--- Quest state -----------------------------");
            ConsoleLog::QInstance().PrintLine("Enabled?\t\t\t%s%s", pQuest->QEnabled() ? "Yes" : "No",
                                              pQuest->QWantDormant() ? " (Dormant)" : "");
            ConsoleLog::QInstance().PrintLine("State:\t\t\t%s", pstatetext);
            ConsoleLog::QInstance().PrintLine("Current stage:\t%u", pQuest->GetCurrentStage());
            ConsoleLog::QInstance().PrintLine("Priority:\t\t%u", pQuest->GetPriority());
        }
    }
    return true;
}

bool Script::ShowQuestAliasesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    if (pValue)
        static_cast<TESQuest *>(pValue)->OutputAliases();
    return true;
}

bool Script::ClearQuestAliasesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    void *pValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue))
        return false;
    if (pValue)
        static_cast<TESQuest *>(pValue)->ClearAliases();
    return true;
}

bool Script::ToggleHeapTrackingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    return true;
}

bool Script::TogglePoolTrackingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    return true;
}

bool Script::InstallMemoryTracker(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    return true;
}

bool Script::UninstallMemoryTracker(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    return true;
}

bool Script::CheckMemory(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleCombatStatsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    ConsoleLog::QInstance().PrintLine("Command removed. Use TDT and switch to COMBAT INFO page.");
    return true;
}

bool Script::ToggleMenusFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    UI::QInstance().SetMenuSystemVisible(!UI::QInstance().QMenuSystemVisible());
    Interface3D::Renderer::DisableAll(!UI::QInstance().QMenuSystemVisible());
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("Menus -> %s", UI::QInstance().QMenuSystemVisible() ? "On" : "Off");
    return true;
}

bool Script::TogglePrimitivesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleSafeZoneFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleCollisionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    if (apRefObject) {
        apRefObject->SetNoCollision(!apRefObject->GetNoCollision());
    } else {
        tes->ToggleCollision();
        if (m_bSystemOutput)
            ConsoleLog::QInstance().PrintLine("Collision -> %s", TES::QCollisionDisableFlag() ? "Off" : "On");
    }
    return true;
}

bool Script::ToggleRefractionDebug(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    BSShaderAccumulator::ToggleRefractionDebugTexture();
    return true;
}

bool Script::ToggleLiteBriteFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    BSShaderManager::QState().bLiteBrite = !BSShaderManager::QState().bLiteBrite;
    return true;
}

bool Script::ToggleDebugTextFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleEventLogFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    return true;
}

bool Script::SetDebugTextFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    return true;
}

bool Script::GetDebugTextFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    return true;
}

bool Script::ExportPerfTrackingData(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    return true;
}

bool Script::RunMemoryPass(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset) {
    return true;
}

bool Script::ShowScenegraphFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    return true;
}

bool Script::ShowFullScenegraphFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleFullHelp(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleMagicStatsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset) {
    MagicSystem::SetShowMagicStats(!MagicSystem::GetShowMagicStats());
    ConsoleLog::QInstance().PrintLine("Magic stats %s", MagicSystem::GetShowMagicStats() ? "shown." : "hidden.");
    return true;
}

bool Script::ToggleCollisionGeometryFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                             ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleMaterialGeometryFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleStairsGeometryFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleHiResHeightfieldGeometryFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                    ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    return true;
}

bool Script::SetTargetDOF(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset) {
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("This function is no longer supported");
    return true;
}

bool Script::ToggleFullScreenMotionBlur(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    return true;
}

bool Script::SetTrilinearThreshold(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    float fValue = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fValue))
        return false;
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("This function not supported");
    return true;
}

bool Script::SetVelFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    char cAxis;
    float fPos = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &cAxis, &fPos))
        return false;
    if (apRefObject) {
        NiPoint3 pos(0.0f, 0.0f, 0.0f);
        switch (cAxis) {
        case 'X':
            pos.x = fPos;
            break;
        case 'Y':
            pos.y = fPos;
            break;
        case 'Z':
            pos.z = fPos;
            break;
        }
        bhkUtilFunctions::AddVelocity(apRefObject->Get3D(), pos, true);
    }
    return true;
}

bool Script::ShowLightBounds(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset) {
    char input[512];
    char param0[512];
    char param1[512];
    char param2[512];
    input[0] = param0[0] = param1[0] = param2[0] = 0;

    if (apParameters && !ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                                         input, param0, param1, param2))
        return false;

    static BSFixedString objname("Debug Light Radius Geometry");

    BSScrapArray<NiAVObject *> old;
    BSVisit::TraverseScenegraphAVObjects(BSShaderManager::GetShadowSceneNode(0), [&old](NiAVObject *apObj) -> BSVisit::BSVisitControl {
        if (apObj->GetName() == objname)
            old.Add(apObj);
        return BSVisit::Continue;
    });

    for (NiAVObject *pobj : old) {
        NiNode *pparent = pobj->GetParent();
        if (pparent) {
            pparent->DetachChild(pobj);
            BSFadeNode *pfn = BSFadeNode::FindParentFadeNode(pparent);
            if (pfn)
                pfn->UpdateGeomArray(0xFFFFFFFF);
        }
    }

    if (strcmp(input, "clear") != 0) {
        BSVisit::TraverseScenegraphAVObjects(BSShaderManager::GetShadowSceneNode(0), [](NiAVObject *apObj) -> BSVisit::BSVisitControl {
            if (apObj->IsLight()) {
                NiPointLight *pl = dynamic_cast<NiPointLight *>(apObj);
                if (pl) {
                    NiColorA c(pl->GetDiffuseColor().r, pl->GetDiffuseColor().g, pl->GetDiffuseColor().b, 1.0f);
                    float frad = pl->GetSpecularColor().r * pl->GetWorldScale();
                    NiNode *pdl = new NiNode(0);
                    pdl->SetName(objname);
                    pdl->SetTranslate(pl->GetTranslate());
                    pl->GetParent()->AttachChild(pdl, true);
                    BSGeometryConstructor bsg(pdl);
                    bsg.AddWireSphere(frad, NiPoint3::ZERO, c, NiMatrix3::IDENTITY, 0);
                    bsg.Flush();
                    NiUpdateData upd;
                    pdl->Update(upd);
                }
            }
            NiNode *pparent = apObj->GetParent();
            while (pparent) {
                BSFadeNode *pfn = BSFadeNode::FindParentFadeNode(pparent);
                if (pfn)
                    pfn->UpdateGeomArray(0xFFFFFFFF);
            }
            return BSVisit::Continue;
        });
    }
    return true;
}

bool Script::TriggerPipboyEffect(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    char input[512], param0[512], param1[512], param2[512];
    input[0] = param0[0] = param1[0] = param2[0] = '\0';

    if (apParameters && !ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                                         input, param0, param1, param2))
        return false;

    BSFixedString strparam0(param0);

    if (strcmp(input, "burst") == 0) {
        PipboyManager::QInstance().TriggerLargeBurst();
    } else if (strcmp(input, "smallburst") == 0) {
        PipboyManager::QInstance().TriggerSmallBurst();
    } else if (strcmp(input, "vscan") == 0) {
        PipboyManager::QInstance().TriggerVScan();
    } else if (strcmp(input, "shudder") == 0) {
        PipboyManager::QInstance().TriggerShudder();
    } else if (strcmp(input, "vhold") == 0) {
        PipboyManager::QInstance().TriggerVHold();
    } else if (strcmp(input, "flicker") == 0) {
        PipboyManager::QInstance().TriggerFlicker();
    } else if (strcmp(input, "fx") == 0) {
        bPipboyDisableFX = !bPipboyDisableFX.Bool();
    } else if (strcmp(input, "preaa") == 0) {
        Interface3D::Renderer::Debug_EnablePreAA(!Interface3D::Renderer::Debug_QEnablePreAA());
    } else if (strcmp(input, "postaa") == 0) {
        Interface3D::Renderer::Debug_EnablePostAA(!Interface3D::Renderer::Debug_QEnablePostAA());
    } else if (strcmp(input, "debug") == 0) {
        if (strcmp(param0, "small") == 0)
            Interface3D::Renderer::Offscreen_SetDebugMode(true, true, atoi(param1) ? atoi(param1) : 61);
        else
            Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false,
                                                          atoi(param0) ? atoi(param0) : 61);
    } else if (strcmp(input, "list") == 0) {
        ConsoleLog::QInstance().PrintLine("Interface3D Renderers:");
        Interface3D::EnumerateRenderers([](Interface3D::Renderer *apR) {
            ConsoleLog::QInstance().PrintLine("   %s %s", static_cast<const char *>(apR->QName()), apR->QEnabled() ? ": ENABLED" : "");
        }, false);
    } else if (strcmp(input, "enableall") == 0) {
        Interface3D::Renderer::DisableAll(false);
    } else if (strcmp(input, "disableall") == 0) {
        Interface3D::Renderer::DisableAll(true);
    } else if (strcmp(input, "dumphud") == 0) {
        BSGraphics::gRenderTargetManager.SaveRenderTargetToFile(62, "hud_target.tga", BSGraphics::TEXTURE_FILE_FORMAT_TGA, true);
    } else if (strcmp(input, "disable") == 0) {
        Interface3D::Renderer *pr = Interface3D::Renderer::GetByName(strparam0);
        if (pr)
            pr->Disable();
    } else if (strcmp(input, "switch") == 0) {
        Interface3D::Renderer *pr = Interface3D::Renderer::GetByName(strparam0);
        if (pr) {
            pr->MainScreen_SetPostAA(!pr->Debug_QPostAA());
            ConsoleLog::QInstance().PrintLine("%s is now rendering %s.", static_cast<const char *>(pr->QName()),
                                              pr->Debug_QPostAA() ? "after AA" : "before AA");
        } else {
            ConsoleLog::QInstance().PrintLine("usage: pip switch <renderername>");
        }
    } else if (strcmp(input, "enable") == 0) {
        Interface3D::Renderer *pr = Interface3D::Renderer::GetByName(strparam0);
        if (pr)
            pr->Enable(false);
    } else if (strcmp(input, "hl") == 0) {
        Interface3D::Renderer *pr = Interface3D::Renderer::GetByName(InterfaceStrings::QExamineMenuItem3D());
        if (pr)
            pr->Debug_HighlightFirstObjectInOffscreen3D();
        else
            ConsoleLog::QInstance().PrintLine("couldn't find renderer");
    } else if (strcmp(input, "testlight") == 0) {
        Interface3D::Renderer *pr = Interface3D::Renderer::GetByName(InterfaceStrings::QBookMenu());
        NiPoint3 pos(static_cast<float>(atof(param0)), static_cast<float>(atof(param1)), static_cast<float>(atof(param2)));
        pr->MainScreen_ClearLights();
        pr->MainScreen_AddPointLight(pos, NiColor(1.0f, 1.0f, 1.0f), 650.0f, 4.0f);
#ifdef BETAVERSION
    } else if (strcmp(input, "swap") == 0) {
        Interface3D::Renderer *pr = Interface3D::Renderer::GetByName(strparam0);
        BSFixedString strparam1(param1);
        if (pr)
            Interface3D::Renderer::Debug_SwapOrder(strparam0, strparam1);
#endif
    } else {
        ConsoleLog::QInstance().PrintLine("Unknown pipboy command.");
    }

    return true;
}

bool Script::ToggleBokeh(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    bScreenSpaceBokeh = !bScreenSpaceBokeh.Bool();
    ConsoleLog::QInstance().PrintLine("Bokeh Depth Of Field is %s", bScreenSpaceBokeh.Bool() ? "ON" : "OFF");
    return true;
}

bool Script::ToggleLensFlare(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    bLensFlare = !bLensFlare.Bool();
    ConsoleLog::QInstance().PrintLine("Lens Flare is %s", bLensFlare.Bool() ? "ON" : "OFF");
    return true;
}

bool Script::SetSSRIntensity(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    float value = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &value))
        return false;
    fSSLRIntensity = value;
    ConsoleLog::QInstance().PrintLine("Setting SSR Intensity to %0.4f", value);
    return true;
}

bool Script::SetSSRBlendingPower(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    float fValue = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fValue))
        return false;
    fSSLRBlendingPower = fValue;
    ConsoleLog::QInstance().PrintLine("Setting SSR Blending Power to %0.4f", fValue);
    return true;
}

bool Script::SetSSRAngleThreshold(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    float fValue = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fValue))
        return false;
    fSSLRAngleThreshold = fValue;
    ConsoleLog::QInstance().PrintLine("Setting SSR Angle Threshold to %0.4f", fValue);
    return true;
}

bool Script::SetSSRVerticalAlignmentPower(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
    unsigned int &auiOffset) {
    float fValue = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fValue))
        return false;
    fSSLRVerticalAlignmentPower = fValue;
    ConsoleLog::QInstance().PrintLine("Setting SSR Vertical Alignment Power to %0.4f", fValue);
    return true;
}

bool Script::SetSSRVerticalStretchingPower(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
    unsigned int &auiOffset) {
    float fValue = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fValue))
        return false;
    fSSLRVerticalStretchingPower = fValue;
    ConsoleLog::QInstance().PrintLine("Setting SSR Vertical Stretching Power to %0.4f", fValue);
    return true;
}

bool Script::SetSSRRayStepScale(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    float fValue = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fValue))
        return false;
    fSSLRRayStepScale = fValue;
    ConsoleLog::QInstance().PrintLine("Setting SSR ray step scale to %0.4f", fValue);
    return true;
}

bool Script::SetSSREdgeFadeFactor(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    float fValue = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fValue))
        return false;
    fSSLREdgeFadeFactor = fValue;
    ConsoleLog::QInstance().PrintLine("Setting SSR Edge Fade Factor to %0.4f", fValue);
    return true;
}

bool Script::SetSSRVerticalBlurPower(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    float fValue = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fValue))
        return false;
    fSSLRVerticalBlurPower = fValue;
    ConsoleLog::QInstance().PrintLine("Setting SSR Vertical Blur Power to %f", fValue);
    return true;
}

bool Script::ToggleSSSSS(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    BSShaderManager::QState().ScreenSpaceSubsurfaceScatteringEnabled = !BSShaderManager::QState().ScreenSpaceSubsurfaceScatteringEnabled;
    BSShaderManager::ClearAllRenderPasses();
    ConsoleLog::QInstance().PrintLine("Screen Space Subsurface Scattering is %s",
        BSShaderManager::QState().ScreenSpaceSubsurfaceScatteringEnabled ? "ON" : "OFF");
    return true;
}

bool Script::ToggleZPrepass(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    bZPrePass = !bZPrePass.Bool();
    BSShaderManager::ClearAllRenderPasses();
    ConsoleLog::QInstance().PrintLine("ZPrepass is %s", bZPrePass.Bool() ? "ON" : "OFF");
    return true;
}

bool Script::ToggleCombinedWeapon(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleMeshCombinerGPU(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleWeaponCombinationBounds(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                           float &afReturnValue, unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleWeaponCombination(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    return true;
}

bool Script::SetThreadsMeshCombiner(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    int threads2Exponent = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &threads2Exponent))
        return false;
    const char *message;
    if (threads2Exponent > 0) {
        BSMeshCombinerComputeShader::SetThreadsPerGroup(threads2Exponent);
        message = "\n Threads/group number is now %u";
    } else {
        message = "\n Threads/group number exponent must be a positive value. Threads/group number is still %u";
    }
    ConsoleLog::QInstance().PrintLine(message, BSMeshCombinerComputeShader::QThreadsPerGroup());
    return true;
}

bool Script::CombineObject(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleHandsCulled(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleTestLight(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    unsigned int uiindex = 0;
    float fradius = -1.0f;
    float fmagnitude = -1.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &uiindex,
        &fradius, &fmagnitude))
        return false;
    ShadowSceneNode *node = BSShaderManager::QState().pShadowSceneNode[0];
    SceneGraph *scene = Main::GetWorldSceneGraph();
    NiCamera *camera = scene->GetCamera();
    node->EnableTestLight(uiindex, camera, fradius, fmagnitude);
    return true;
}

bool Script::ToggleMultibound(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleBoundVisGeometry(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleEOFImageSpace(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    ImageSpaceManager::bEOFEnabled = !ImageSpaceManager::bEOFEnabled;
    return true;
}

BSContainer::ForEachResult ClearDetectionStateFunctor::operator()(unsigned int auiValue, const NiPointer<ActorKnowledge> &arPointer) {
    arPointer->ClearDetectionState();
    return BSContainer::Continue;
}

bool Script::ToggleMovement(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset) {
    ProcessLists::QInstance().ToggleMovement();
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("All Movement Processing is  %s", ProcessLists::QInstance().QRunMovement() ? "On" : "Off");
    return true;
}

bool Script::ToggleAnimations(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    ProcessLists::QInstance().ToggleAnimation();
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("All Animation Processing is  %s", ProcessLists::QInstance().QRunAnimations() ? "On" : "Off");
    return true;
}

bool Script::ToggleActorMover(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleFXCam(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals))
        return false;
    bFXCamEnabled = !bFXCamEnabled;
    PlayerCamera::QInstance().ToggleFreeCameraMode(false);
    if (bFXCamEnabled) {
        ControlMap::QInstance().PushInputContext(UserEvents::ICI_TFC);
        bFXCam_RestorePlayerCamState = PlayerCamera::QInstance().QEnabled();
        PlayerCamera::QInstance().SetEnabled(true);
    } else {
        ControlMap::QInstance().PopInputContext(UserEvents::ICI_TFC);
        PlayerCamera::QInstance().SetEnabled(bFXCam_RestorePlayerCamState);
    }
    appTimer.SetGlobalTimeMultiplier(bFXCamEnabled ? 0.0f : 1.0f, true);
    bhkWorld::SetDeltaTime(appTimer.QDeltaSeconds(), false, false);
    return true;
}

bool Script::ToggleGamePause(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset) {
    appMain->SetFreezeTime(!appMain->GetFreezeTime());
    return true;
}

bool Script::StepOneFrame(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset) {
    appMain->SetFreezeNextFrame(true);
    appMain->SetFreezeTime(false);
    return true;
}

bool Script::ToggleFlyCam(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    int ifreezeTime = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &ifreezeTime))
        return false;
    if (bFXCamEnabled) {
        ConsoleLog::QInstance().PrintLine("Exit FX cam (tfxc) before using fly cam.");
        return false;
    }
    if (ifreezeTime == 99) {
        appMain->SetFreezeTime(false);
        return true;
    }
    switch (ifreezeTime) {
    case 4:
    case 6:
    case 41:
        return true;
    }
    if (!PlayerCamera::QInstance().QIsInFreeCameraMode())
        bcameraPreviouslyEnabled = PlayerCamera::QInstance().QEnabled();
    PlayerCamera::QInstance().ToggleFreeCameraMode(ifreezeTime == 1 || ifreezeTime == 2 || ifreezeTime == 5);
    bool bisFlyCam = PlayerCamera::QInstance().QIsInFreeCameraMode();
    PlayerCamera::QInstance().SetEnabled(bisFlyCam || bcameraPreviouslyEnabled);
    if (bisFlyCam)
        ControlMap::QInstance().PushInputContext(UserEvents::ICI_TFC);
    else
        ControlMap::QInstance().PopInputContext(UserEvents::ICI_TFC);
    return true;
}

bool Script::IgnoreRenderPass(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    return true;
}

bool Script::SetStackDepth(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleHighProcess(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    ProcessLists::QInstance().bProcessHigh = !ProcessLists::QInstance().bProcessHigh;
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("AI Processing for actors in high is  %s", ProcessLists::QInstance().bProcessHigh ? "On" : "Off");
    if (!ProcessLists::QInstance().bProcessHigh)
        ProcessLists::QInstance().TurnOffMovementinHigh();
    return true;
}

bool Script::ToggleLowProcess(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    ProcessLists::QInstance().bProcessLow = !ProcessLists::QInstance().bProcessLow;
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("AI Processing for actors in Low is  %s", ProcessLists::QInstance().bProcessLow ? "On" : "Off");
    return true;
}

bool Script::ToggleMiddleLowProcess(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    ProcessLists::QInstance().bProcessMLow = !ProcessLists::QInstance().bProcessMLow;
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("AI Processing for actors in Middle Low is  %s",
            ProcessLists::QInstance().bProcessMLow ? "On" : "Off");
    return true;
}

bool Script::ToggleMiddleHighProcess(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    ProcessLists::QInstance().bProcessMHigh = !ProcessLists::QInstance().bProcessMHigh;
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("AI Processing for actors in Middle High is  %s",
            ProcessLists::QInstance().bProcessMHigh ? "On" : "Off");
    return true;
}

bool Script::ToggleAISchedules(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    ProcessLists::QInstance().bProcessSche = !ProcessLists::QInstance().bProcessSche;
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("AI Processing of Actor's Editor Schedules is  %s",
            ProcessLists::QInstance().bProcessSche ? "On" : "Off");
    return true;
}

namespace {

ShowGlobalHelp::ShowGlobalHelp(char *apHelpSearchString) : pHelpSearchString(apHelpSearchString) {}

BSContainer::ForEachResult ShowGlobalHelp::operator()(TESForm *apForm) {
    if (pHelpSearchString) {
        TESGlobal *pglobal = static_cast<TESGlobal *>(apForm);
        if (BSstristr(pglobal->GetFormEditorID(), pHelpSearchString))
            ConsoleLog::QInstance().PrintLine("%s = %0.2f", pglobal->GetFormEditorID(), pglobal->GetValue());
    }
    return BSContainer::Continue;
}

}  // namespace

bool Script::HelpFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset) {
    char helpSearchString[512];
    helpSearchString[0] = '\0';
    char formTypeString[512];
    formTypeString[0] = '\0';
    unsigned int ifilter;
    ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, helpSearchString,
                    &ifilter, formTypeString);

    if (ifilter == 0 || ifilter == 1) {
        ConsoleLog::QInstance().PrintLine("----CONSOLE COMMANDS--------------------");
        for (unsigned int i = 0; i < CONSOLE_COUNT; ++i) {
            if (helpSearchString[0] == '\0' || BSstristr(scriptConsole[i].pHelpString, helpSearchString) ||
                BSstristr(scriptConsole[i].pFunctionName, helpSearchString) || BSstristr(scriptConsole[i].pShortName, helpSearchString)) {
                if (scriptConsole[i].pHelpString && BSstrlen(scriptConsole[i].pHelpString) > 0) {
                    if (scriptConsole[i].pShortName && BSstrlen(scriptConsole[i].pShortName) > 0)
                        ConsoleLog::QInstance().PrintLine("%s (%s) -> %s", scriptConsole[i].pFunctionName, scriptConsole[i].pShortName,
                                                          scriptConsole[i].pHelpString);
                    else
                        ConsoleLog::QInstance().PrintLine("%s -> %s", scriptConsole[i].pFunctionName, scriptConsole[i].pHelpString);
                } else if (scriptConsole[i].pShortName && BSstrlen(scriptConsole[i].pShortName) > 0) {
                    ConsoleLog::QInstance().PrintLine("%s (%s)", scriptConsole[i].pFunctionName, scriptConsole[i].pShortName);
                } else {
                    ConsoleLog::QInstance().PrintLine("%s", scriptConsole[i].pFunctionName);
                }
            }
        }

        ConsoleLog::QInstance().PrintLine("----SCRIPT FUNCTIONS--------------------");
        for (unsigned int i = 0; i < FUNCTION_COUNT; ++i) {
            if (helpSearchString[0] == '\0' || BSstristr(scriptFunctions[i].pHelpString, helpSearchString) ||
                BSstristr(scriptFunctions[i].pFunctionName, helpSearchString) ||
                BSstristr(scriptFunctions[i].pShortName, helpSearchString)) {
                if (scriptFunctions[i].pHelpString && BSstrlen(scriptFunctions[i].pHelpString) > 0) {
                    if (scriptFunctions[i].pShortName && BSstrlen(scriptFunctions[i].pShortName) > 0)
                        ConsoleLog::QInstance().PrintLine("%s (%s) -> %s", scriptFunctions[i].pFunctionName, scriptFunctions[i].pShortName,
                                                          scriptFunctions[i].pHelpString);
                    else
                        ConsoleLog::QInstance().PrintLine("%s -> %s", scriptFunctions[i].pFunctionName, scriptFunctions[i].pHelpString);
                } else if (scriptFunctions[i].pShortName && BSstrlen(scriptFunctions[i].pShortName) > 0) {
                    ConsoleLog::QInstance().PrintLine("%s (%s)", scriptFunctions[i].pFunctionName, scriptFunctions[i].pShortName);
                } else {
                    ConsoleLog::QInstance().PrintLine("%s", scriptFunctions[i].pFunctionName);
                }
            }
        }
    }

    if (helpSearchString[0] != '\0') {
#ifdef BETAVERSION
        if (ifilter == 0 || ifilter == 2) {
            ConsoleLog::QInstance().PrintLine("----GAME SETTINGS--------------------");
            BSTArray<BSString> gsArray;
            SettingT<GameSettingCollection>::QCollection().GetViewerStrings(gsArray);
            for (unsigned int i = 0; i < gsArray.QSize(); ++i) {
                const char *pdesc = gsArray.GetAt(i).QString();
                if (i > 0 && BSstristr(pdesc, helpSearchString))
                    ConsoleLog::QInstance().PrintLine("%s", pdesc);
            }

            ConsoleLog::QInstance().PrintLine("----INI SETTINGS--------------------");
            BSTArray<BSString> iniArray;
            SettingT<INISettingCollection>::QCollection().GetViewerStrings(iniArray);
            for (unsigned int i = 0; i < iniArray.QSize(); ++i) {
                const char *pdesc = iniArray.GetAt(i).QString();
                if (i > 0 && BSstristr(pdesc, helpSearchString))
                    ConsoleLog::QInstance().PrintLine("%s", pdesc);
            }
        }
#else
        ConsoleLog::QInstance().PrintLine("----VIEWER STRINGS NOT AVAILABLE--------");
#endif

        if (ifilter == 0 || ifilter == 3) {
            ConsoleLog::QInstance().PrintLine("----GLOBAL VARIABLES--------------------");
            ShowGlobalHelp functor(helpSearchString);
            TESDataHandler::QInstance().ForEachFormOfType(GLOB_ID, functor);
        }

        if (ifilter == 0 || ifilter == 4) {
            ConsoleLog::QInstance().PrintLine("----OTHER FORMS--------------------");
            BSTHashMap<unsigned int, TESForm *>::Iterator formiter = TESForm::pAllForms->Begin();
            BSTHashMap<unsigned int, TESForm *>::Iterator formend = TESForm::pAllForms->End();

            unsigned int uiformID = 0;
            TESForm *pform = nullptr;
            ENUM_FORM_ID eformTypeMatch = NO_FORM;
            if (formTypeString[0] != '\0')
                eformTypeMatch = TESForm::GetFormTypeFromString(formTypeString);

            BSTArray<TESForm *> matchesA;
            while (formiter != formend) {
                TESForm::pAllForms->GetAt(formiter, uiformID, pform);
                ++formiter;
                // The names of exterior cells are not in memory: they are looked up in the files below.
                if (pform && pform->GetFormType() != GLOB_ID &&
                    (pform->GetFormType() != CELL_ID || static_cast<TESObjectCELL *>(pform)->GetInterior()) &&
                    (eformTypeMatch == NO_FORM || eformTypeMatch == pform->GetFormType())) {
                    const char *pcheckstring = pform->GetFormEditorID();
                    if (BSstrempty(pcheckstring))
                        pcheckstring = TESFullName::GetFullName(pform);
                    if (!BSstrempty(pcheckstring) && BSstristr(pcheckstring, helpSearchString))
                        matchesA.Add(pform);
                }
            }

            QuickSort(matchesA, TESForm::FormSortFunc());
            for (unsigned int i = 0; i < matchesA.QSize(); ++i) {
                TESForm *pmatch = matchesA[i];
                ConsoleLog::QInstance().PrintLine("%s: %s (%08X) '%s'", pmatch->GetFormTypeString(), pmatch->GetFormEditorID(),
                                                  pmatch->GetFormID(), TESFullName::GetFullName(pmatch));
            }

            bool bheaderShown = false;
            if (eformTypeMatch == NO_FORM || eformTypeMatch == CELL_ID) {
                std::function<void __cdecl(const char *, const char *)> fn = [&](const char *apEditorID, const char *apName) {
                    if (apEditorID && BSstristr(apEditorID, helpSearchString)) {
                        if (!bheaderShown) {
                            ConsoleLog::QInstance().PrintLine("----EXTERIOR CELLS--------------------");
                            bheaderShown = true;
                        }

                        if (apName)
                            ConsoleLog::QInstance().PrintLine("%s CELL: %s'", apName, apEditorID);
                        else
                            ConsoleLog::QInstance().PrintLine("CELL: %s'", apEditorID);
                    }
                };
                TESDataHandler::QInstance().RunCellEditorIDLookUp(fn, helpSearchString[0] != '\0');
            }
        }

        ConsoleLog::QInstance().PrintLine("usage: help <matchstring> <filter> <form type>");
        ConsoleLog::QInstance().PrintLine("filters: 0-all 1-functions, 2-settings, 3-globals, 4-other forms");
        ConsoleLog::QInstance().PrintLine("form type is 4 characters and is ignored unless the filter is 4.");
    }

    return true;
}

bool Script::ToggleNavMeshFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    return true;
}

bool Script::TogglePathlinesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    return true;
}

bool Script::TogglePathingInfoFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    return true;
}

bool Script::PickRefByIDFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    TESObjectREFR *ppickref = nullptr;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &ppickref))
        return false;

    if (!ppickref) {
        SetScopeRef(nullptr);
        Console::SetTargetREFR(BSPointerHandle<TESObjectREFR>(BSUntypedPointerHandle<>::hNull));
        Console::SetTargetNonRef3D(nullptr);
    } else {
        switch (ppickref->GetFormType()) {
        case REFR_ID:
        case ACHR_ID:
        case PMIS_ID:
        case PARW_ID:
        case PGRE_ID:
        case PBEA_ID:
        case PFLA_ID:
        case PCON_ID:
        case PBAR_ID:
        case PHZD_ID: {
            SetScopeRef(ppickref);
            Console::SetTargetREFR(ppickref->GetHandle());
            PutNumericIDInFloat(ppickref->GetFormID(), afReturnValue);

            TESObjectCELL *pparentcell = ppickref->GetParentCell();
            if (pparentcell && pparentcell->IsCombinedObjectRef(*ppickref)) {
                ExtraCombinedRefs *pextra = static_cast<ExtraCombinedRefs *>(pparentcell->QExtra().GetExtraData(EXTRA_CELL_COMBINEDREFS));
                unsigned int uikey = 0;
                if (pextra)
                    pextra->CombinedRefIDMap.GetAt(ppickref->GetFormID(), uikey);

                if (uikey != 0) {
                    ConsoleLog::QInstance().PrintLine("Picked Ref (%08X) is a combined object under key (%08X).", ppickref->GetFormID(),
                                                      uikey);
                    if (pparentcell->HasAttachedCombinedObjects()) {
                        char pkeystring[13];
                        BSsprintf(pkeystring, sizeof(pkeystring), "%08X_OC_", uikey);
                        NiNode *pfound = nullptr;
                        pparentcell->ForEachCombinedObjectRoot([&](NiPointer<NiNode> &arspNode) -> BSContainer::ForEachResult {
                            if (BSstristr(arspNode->GetName(), pkeystring))
                                pfound = arspNode;
                            return pfound ? BSContainer::Stop : BSContainer::Continue;
                        });
                        if (pfound) {
                            if (pfound->GetParent())
                                pfound = pfound->GetParent();
                            Console::SetTargetNonRef3D(pfound);
                        }
                    }
                } else {
                    ConsoleLog::QInstance().PrintLine("Picked Ref (%08X) is a combined object under key UNKNOWN.",
                                                      ppickref->GetFormID());
                }
            }
            break;
        }
        }
    }
    return true;
}

bool Script::PickClosestActorFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset) {
    BSScrapArray<BSTTuple<float, BSPointerHandle<TESObjectREFR> > > sortedActorArray(ProcessLists::QInstance().GetNumberOfActorsInHigh());
    ProcessLists::QInstance().QHighProcessArray()->ForEach([&sortedActorArray](BSPointerHandle<Actor> ahActor) -> BSContainer::ForEachResult {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactor(ahActor);
        if (spactor)
            sortedActorArray.Add(spactor->GetDistanceSqFromReference(pPlayer, false, false, true), ahActor);
        return BSContainer::Continue;
    });

    if (!sortedActorArray.QEmpty()) {
        QuickSort(sortedActorArray, TupleUtils::FirstObjectSortingFunctor<float, BSPointerHandle<TESObjectREFR> >());

        unsigned int uiindex = Find(sortedActorArray, Console::GetTargetREFR(), 0,
                                    TupleUtils::SecondObjectComparisonFunctor<float, BSPointerHandle<TESObjectREFR> >());
        BSPointerHandle<TESObjectREFR> href = sortedActorArray[uiindex >= sortedActorArray.QSize() - 1 ? 0 : uiindex + 1].Second;
        Console::SetTargetREFR(href);

        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(href);
        ConsoleLog::QInstance().PrintLine("Selected Ref: %s (%08X)", spref ? spref->GetFormEditorID() : "None",
                                          spref ? spref->GetFormID() : 0);
        SetScopeRef(spref);

        unsigned int irefID = spref ? spref->GetFormID() : 0;
        PutNumericIDInFloat(irefID, afReturnValue);
    }
    return true;
}

bool Script::ShowAnimFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    return true;
}

void SetDebugData(BSShaderManager::etRenderMode aeMode) {
    bool enabled = aeMode ? true : false;
    bdebugSetS = enabled;
    if (ImageSpaceManager::bEOFEnabled)
        ImageSpaceManager::bEOFEnabled = !enabled;
    if (BSShaderManager::GetShadowSceneNode(0))
        BSShaderManager::GetShadowSceneNode(0)->SetWireframe(enabled);
    if (tes->GetWorldSpace()) {
        BGSTerrainManager *pm = tes->GetWorldSpace()->GetTerrainManager(false);
        if (pm && BGSTerrainManager::GetLODLandRoot())
            BGSTerrainManager::GetLODLandRoot()->SetAppCulled(bdebugSetS);
    }
    BSShaderManager::SetDebugMode(aeMode);
}

bool Script::SetLightingPassesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleGrassUpdateFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleShadowVolumesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    return true;
}

bool Script::SetWorldRainLevel(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    float rainLevel;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &rainLevel))
        return false;
    BSShaderManager::QState().pShadowSceneNode[0]->SetRainLevel(rainLevel);
    return true;
}

bool Script::SetFogDepthFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    int imaxDepth = 0;
    int iminDepth = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &imaxDepth,
        &iminDepth))
        return false;
    BSFogProperty *pbsfog = tes->GetSky()->GetAtmosphere()->GetFog();
    if (pbsfog) {
        bool bupdatedist = !imaxDepth && !iminDepth;
        Atmosphere::bOverrideFogDistance = !bupdatedist;
        tes->GetSky()->GetAtmosphere()->UpdateFogDistance(bupdatedist);
        float fValue = imaxDepth;
        float y = iminDepth;
        pbsfog->SetDistance(fValue, y);
    }
    return true;
}

bool Script::SetClipDistFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    float fdist = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fdist))
        return false;
    bool bupdate = false;
    if (fdist <= 0.0f) {
        fdist = 163840.0f;
        bupdate = true;
    } else if (fdist > 163840.0f)
        fdist = 163840.0f;
    NiCamera *pcam = Main::GetWorldSceneGraph()->GetCamera();
    if (pcam) {
        NiFrustum kfrustum = pcam->GetViewFrustum();
        if (fdist != kfrustum.m_fFar) {
            kfrustum.m_fFar = fdist;
            pcam->SetMaxFarNearRatio(fdist / kfrustum.m_fNear);
            pcam->SetViewFrustum(kfrustum);
            tes->GetSky()->GetAtmosphere()->UpdateFogDistance(bupdate);
        }
    }
    return true;
}

bool Script::SetImageSpaceGlowParamFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset) {
    return true;
}

bool Script::SetHUDGlowConstants(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    return true;
}

bool Script::SetTreeMipmapBias(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    return true;
}

bool Script::HairTint(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                      unsigned int &auiOffset) {
    return true;
}

bool Script::SaveGame_Script(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    char pfilename[512];
    unsigned int bit = 0;
    unsigned int uiValue = 0;
    unsigned int otherBit = 0;
    unsigned int newBit = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, pfilename, &bit,
        &uiValue, &otherBit, &newBit))
        return false;
    if (UISaveLoadManager::QInstance().PerformSaveValidityChecks(0, 0)) {
        pSaveLoadManager->BufferSceneScreenShot();
        pSaveLoadManager->SaveGame(pfilename, -1, ((newBit * 2 | otherBit) * 2 | uiValue) * 2 | bit, true);
        return true;
    }
    ConsoleLog::QInstance().PrintLine("Save profile / device not selected.  Sign in / select device and try again.");
    return true;
}

bool Script::LoadGame_Script(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    char pfilename[512];
    unsigned int bit = 0;
    unsigned int uiValue = 0;
    unsigned int otherBit = 0;
    unsigned int newBit = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, pfilename, &bit,
        &uiValue, &otherBit, &newBit))
        return false;
    if (UISaveLoadManager::QInstance().PerformSaveValidityChecks(0, 0)) {
        Main::DoBeforeNewOrLoad();
        Main::SetGameSystemsShouldUpdate(true);
        pSaveLoadManager->LoadGame(pfilename, -1, ((newBit * 2 | otherBit) * 2 | uiValue) * 2 | bit, true, false);
        return true;
    }
    ConsoleLog::QInstance().PrintLine("Save profile / device not selected.  Sign in / select device and try again.");
    return true;
}

bool Script::ExportBetaComment(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    return true;
}

bool Script::ExportGameComment(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleCellNode(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset) {
    int iindex = -1;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iindex))
        return false;

    if (iindex != -1) {
        const char *pnodename = nullptr;
        switch (iindex) {
        case 0:
            pnodename = "Actor";
            break;
        case 1:
            pnodename = "Marker";
            break;
        case 2:
            pnodename = "Land";
            break;
        case 3:
            pnodename = "Static";
            break;
        case 4:
            pnodename = "Dynamic";
            break;
        case 5:
            pnodename = "MultiBound";
            break;
        case 6:
            pnodename = "Water";
            break;
        }

        if (pnodename) {
            bool bval = TESObjectCELL::IsNodeCulled(static_cast<TESObjectCELL::CELL_CULL_NODE>(iindex));
            tes->ShowCellNode(iindex, bval, false);
            switch (iindex) {
            case 0:
                // Actors are not below the node of their cell.
                tes->ForEachLoadedReference([bval](TESObjectREFR *apRef) -> BSContainer::ForEachResult {
                    if (apRef && apRef->IsActor() && apRef->Get3D())
                        apRef->Get3D()->SetAppCulled(!bval);
                    return BSContainer::Continue;
                });
                break;
            case 6:
                TESWaterSystem::QInstance().DisplayWater(bval, false, false);
                break;
            }
            ConsoleLog::QInstance().PrintLine("Cell %s nodes now %s.", pnodename, bval ? "DISPLAYED" : "CULLED");
        } else {
            ConsoleLog::QInstance().PrintLine("Invalid node index. (0-6).");
        }
    }
    return true;
}

bool Script::ToggleTrees(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset) {
    BSTreeManager::QInstance().SetTreesEnabled(!BSTreeManager::QInstance().QTreesEnabled());
    ConsoleLog::QInstance().PrintLine("All trees are now %s.", BSTreeManager::QInstance().QTreesEnabled() ? "NOT CULLED" : "CULLED");
    return true;
}

bool Script::SetCameraFOV(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    float f1stFOV = 0.0f;
    float ffov = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &f1stFOV, &ffov))
        return false;
    if (f1stFOV >= 160.0f) {
        f1stFOV = 160.0f;
    } else if (f1stFOV == 0.0f)
        f1stFOV = 70.0f;
    if (ffov >= 160.0f) {
        ffov = 160.0f;
    } else if (ffov == 0.0f)
        ffov = 80.0f;
    float f1stfov = f1stFOV > 0.0f ? f1stFOV : -1.0f / f1stFOV;
    float fFOV = ffov > 0.0f ? ffov : -1.0f / ffov;
    BSShaderUtil::SetCameraFOV(Main::GetWorldSceneGraph(), f1stfov, false, 0, false);
    BSShaderManager::SetFOV(f1stfov);
    PlayerCamera::QInstance().SetWorldFOV(f1stfov);
    PlayerCamera::QInstance().Set1stPersonFOV(f1stfov);
    BSSceneGraph::fDefaultWorldFOV = f1stfov;
    BSSceneGraph::fDefault1stPersonFOV = fFOV;
    return true;
}

void ConsoleShaderError(const char *apErrorString, const NiAVObject *) {
    ConsoleLog::QInstance().PrintLine(apErrorString);
}

unsigned int GetMemorySizeOfTexture(NiTexture *apTex) {
    return 0;
}

namespace {

OutputFaceGenModelsToFile::OutputFaceGenModelsToFile(NiBinaryStream *apFile) : pFile(apFile) {
    apFile->PutS("BSFaceGenModelMap contents\n");
}

}  // namespace

bool Script::DumpSoundMap(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset) {
    return true;
}

bool Script::TestCode(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR, TESObjectREFR *apREFR2,
                      Script *apScript, ScriptLocals *apScriptLocals, float &arValue, unsigned int &arValue2) {
    return true;
}

#ifdef BETAVERSION
#pragma optimize("", off)
#endif

bool Script::TogglePreCulling(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                              TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                              unsigned int &arValue2) {
    BSPreCulledObjects::SetWantEnabled(!BSPreCulledObjects::QWantEnabled());
    if (BSPreCulledObjects::QWantEnabled() && BSPreCulledObjects::QTempDisabled())
        ConsoleLog::QInstance().PrintLine("Pre-culling now enabled. But disabled for this area.");
    else
        ConsoleLog::QInstance().PrintLine("Pre-culling now %s.", BSPreCulledObjects::QEnabled() ? "enabled" : "disabled");
    return true;
}

bool Script::HideNonOccluders(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    int icull = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &icull))
        return false;

    NiColorA partialtint(1.0f, 1.0f, 1.0f, 0.5f);
    NiColorA fulltint(1.0f, 1.0f, 1.0f, 1.0f);
    BSFixedString UndoTintExtraTag("UTNT");

    auto tintgeomfunc = [&](BSGeometry *apGeom) {
        const char *pname = apGeom->GetName();
        if (pname && BSstristr(pname, "EditorMarker"))
            return;
        apGeom->SetAppCulled(false);
        switch (icull) {
        case 0:
            BSShaderUtil::UndoTintGeometry(apGeom);
            break;
        case 1:
            BSShaderUtil::TintGeometry(apGeom, fulltint, false);
            apGeom->SetAppCulled(true);
            break;
        case 2:
            BSShaderUtil::TintGeometry(apGeom, partialtint, true);
            break;
        }
    };

    auto cullnonoccludersfunc = [&](NiAVObject *ap3D) -> BSVisit::BSVisitControl {
        BSVisit::BSVisitControl eret = BSVisit::Continue;
        if (ap3D) {
            if (ap3D->IsGeometry()) {
                BSGeometry *pgeom = static_cast<BSGeometry *>(ap3D);
                bool boccludes = false;
                if (!pgeom->GetExtraData(UndoTintExtraTag)) {
                    boccludes = !pgeom->QNoOcclusion();
                    if (boccludes) {
                        BSEffectShaderProperty *peprop = NiIsExactKindOf(BSEffectShaderProperty, pgeom->QShaderProperty())
                                                             ? static_cast<BSEffectShaderProperty *>(pgeom->QShaderProperty())
                                                             : nullptr;
                        if (peprop && !peprop->GetFlag(BSShaderProperty::BSSP_FLAG_ZBUFFER_WRITE))
                            boccludes = false;
                    }
                }
                if (!boccludes)
                    tintgeomfunc(pgeom);
            } else {
                BSFadeNode *pfade = ap3D->IsFadeNode();
                if (pfade) {
                    bool boccludes = true;
                    TESObjectREFR *pref = TESObjectREFR::FindReferenceFor3D(pfade);
                    if (pref) {
                        if (!pref->IsMarker()) {
                            if (pref->UsesStaticVisibility(nullptr) && !pref->GetLoadedDataFlag(0x20)) {
                                switch (pref->GetObjectReference()->GetFormType()) {
                                case ACTI_ID:
                                case STAT_ID:
                                case SCOL_ID:
                                    boccludes = !pref->GetObjectReference()->GetNonOccluder();
                                    break;
                                default:
                                    boccludes = false;
                                    break;
                                }
                            } else {
                                boccludes = false;
                            }
                        } else {
                            eret = BSVisit::SkipChildren;
                        }
                    } else {
                        const char *pname = pfade->GetName();
                        if (BSstristr(pname, "_OC_")) {
                            char ptemp[260];
                            BSstrcpy(ptemp, sizeof(ptemp), pname);
                            char *pstr = BSstristr(ptemp, "_OC_");
                            *pstr = 0;
                            pstr = BSstristr(ptemp, "_");
                            if (pstr) {
                                ++pstr;
                                unsigned int key = BSstrtoul(pstr, nullptr, 16);
                                boccludes = !(key & TESObjectCELL::QNonOccluderCombinedObjectBit());
                            }
                        }
                    }

                    if (!boccludes) {
                        BSVisit::TraverseScenegraphGeometries(pfade, [&](BSGeometry *apGeom) -> BSVisit::BSVisitControl {
                            tintgeomfunc(apGeom);
                            return BSVisit::Continue;
                        });
                        eret = BSVisit::SkipChildren;
                    }
                }
            }
        }
        return eret;
    };

    BSVisit::TraverseScenegraphAVObjects(tes->GetRoot(), cullnonoccludersfunc);

    BSPortalGraph *pgraph = pPlayer->GetParentCell()->GetPortalGraph();
    pgraph->ForEachAlwaysRenderChild([&](NiAVObject *ap3D) -> BSContainer::ForEachResult {
        BSVisit::TraverseScenegraphAVObjects(ap3D, cullnonoccludersfunc);
        return BSContainer::Continue;
    });
    return true;
}

bool Script::TestDegradeFunction(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                 TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                 unsigned int &arValue2) {
    return true;
}

bool Script::ToggleConversationStatsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                                 float &afReturnValue,
                                             unsigned int &auiOffset) {
    TESTopic::SetShowConversationStats(!TESTopic::GetShowConversationStats());
    ConsoleLog::QInstance().PrintLine("Conversation stats %s", TESTopic::GetShowConversationStats() ? "shown." : "hidden.");
    return true;
}

bool Script::SaveWorldFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    char pfileName[512];
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, pfileName))
        return false;

    tes->SaveWorld(pfileName);
    return true;
}

namespace {

BSContainer::ForEachResult ShowQuestTargetsFunctor::operator()(TESQuest *const &arQuest, QuestTargetArray *arpTargetList) {
    if (arpTargetList) {
        ConsoleLog::QInstance().PrintLine("Current quest: %s", arQuest->GetFormEditorID());
        ConsoleLog::QInstance().PrintLine("%u current targets", arpTargetList->QSize());

        int iTargetCount = 1;
        for (TESQuestTarget *iter : *arpTargetList) {
            iter->ForEachTargetData([&](TESQuestTarget::REF_DATA *apData) -> BSContainer::ForEachResult {
                BSString cRefName;
                BSString cDoorName;
                BSPointerHandle<TESObjectREFR> horigtargref = apData->GetReference(false);
                BSPointerHandle<TESObjectREFR> htargref = apData->GetReference(true);

                if (htargref && horigtargref) {
                    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptargref(htargref);
                    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sporigtargref(horigtargref);
                    if (htargref == horigtargref)
                        cRefName.SPrintF("%s (%08X)", sporigtargref->GetFormEditorID(), sporigtargref->GetFormID());
                    else
                        cRefName.SPrintF("%s (%08X) (carrying %s (%08X))", sptargref->GetFormEditorID(), sptargref->GetFormID(),
                                         sporigtargref->GetFormEditorID(), sporigtargref->GetFormID());
                }

                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptrackingRef(
                    apData->GetTrackingRef());
                if (sptrackingRef && sptrackingRef->GetObjectReference()->GetFormType() == DOOR_ID)
                    cDoorName.SPrintF("%s (%08X)", sptrackingRef->GetFormEditorID(), sptrackingRef->GetFormID());
                else if (apData->_TeleportPath.Doors.QEmpty() && apData->_TeleportPath.Spaces.QEmpty())
                    cDoorName = "UNREACHABLE";
                else
                    cDoorName = "Same cell/exterior";

                ConsoleLog::QInstance().PrintLine("Target %d:  Reference: %s, load door: %s", iTargetCount, cRefName.QString(),
                                                  cDoorName.QString());
                ++iTargetCount;
                return BSContainer::Continue;
            });
        }
    }
    return BSContainer::Continue;
}

}  // namespace

bool Script::ShowQuestTargetsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset) {
    ShowQuestTargetsFunctor showFunc;
    pPlayer->ForEachQuestTarget(showFunc);
    return true;
}

bool Script::ShowQuestLogFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    int iShowCompleted = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iShowCompleted))
        return false;

    bool bShowCompleted = iShowCompleted != 0;
    BSSimpleList<TESQuestStageItem *> questLog;
    TESQuest::GetQuestLog(&questLog, nullptr, bShowCompleted, false, false);

    BSSimpleList<TESQuestStageItem *> *pList = &questLog;
    while (pList && pList->GetItem()) {
        TESQuestStageItem *pItem = pList->GetItem();
        TESQuest *pOwner = pItem->GetOwner();
        pList = pList->GetNext();

        char message[MAX_PATH];
        ourMemset(message, 0, sizeof(message));
        BSstrncpy(message, pItem->GetLogEntry(pOwner), sizeof(message) - 1);
        ConsoleLog::QInstance().PrintLine("------------------------------------------------");
        ConsoleLog::QInstance().PrintLine("%s", pItem->GetOwner()->GetFullName());
        ConsoleLog::QInstance().PrintLine("%s", message);
    }
    return true;
}

bool Script::ShowFullQuestLogFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                      unsigned int &auiOffset) {
    TESQuest *pQuest = nullptr;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pQuest))
        return false;

    BSSimpleList<TESQuestStageItem *> questLog;
    TESQuest::GetQuestLog(&questLog, pQuest, false, false, false);

    BSSimpleList<TESQuestStageItem *> *pList = &questLog;
    while (pList && pList->GetItem()) {
        TESQuestStageItem *pItem = pList->GetItem();
        TESQuest *pOwner = pItem->GetOwner();
        pList = pList->GetNext();

        char message[MAX_PATH];
        ourMemset(message, 0, sizeof(message));
        BSstrncpy(message, pItem->GetLogEntry(pOwner), sizeof(message) - 1);
        ConsoleLog::QInstance().PrintLine("------------------------------------------------");
        ConsoleLog::QInstance().PrintLine("%s", pItem->GetOwner()->GetFullName());
        ConsoleLog::QInstance().PrintLine("%s", message);
    }
    return true;
}

bool Script::ToggleGodModeFunction(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                   TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                   unsigned int &arValue2) {
    PlayerCharacter::SetGodMode(!PlayerCharacter::IsGodMode());
    ConsoleLog::QInstance().PrintLine("God Mode %s", PlayerCharacter::IsGodMode() ? "enabled." : "disabled.");
    return true;
}

bool Script::ToggleImmortalModeFunction(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                        TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                        unsigned int &arValue2) {
    PlayerCharacter::SetImmortal(!PlayerCharacter::IsImmortal());
    ConsoleLog::QInstance().PrintLine("Immortal Mode %s", PlayerCharacter::IsImmortal() ? "enabled." : "disabled.");
    return true;
}

bool Script::ToggleScriptsFunction(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                   TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                   unsigned int &arValue2) {
    SetProcessScripts(!GetProcessScripts());
    GameVM::QInstance().Freeze(!GameVM::QInstance().IsFrozen());
    ConsoleLog::QInstance().PrintLine("Script processing %s", GetProcessScripts() ? "enabled." : "disabled.");
    return true;
}

bool Script::ToggleGrassFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    BGSGrassManager *pManager = &BGSGrassManager::QInstance();
    NiAVObject *pGrassNode = pManager->QGrassNode();
    if (pGrassNode) {
        bool bHide = !pGrassNode->GetAppCulled();
        pManager->SetEnabled(!bHide);
        pGrassNode->SetAppCulled(bHide);
        if (bHide)
            tes->RemoveAllGrass();
        else
            tes->LoadAllGrass();
        ConsoleLog::QInstance().PrintLine("Grass Display %s", !bHide ? "Enabled." : "Disabled.");
    }
    return true;
}

bool Script::TestAllCellsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
#ifdef BETAVERSION
    int testValue = 0;
    unsigned int mode = 0;
    unsigned int currentSet = 0;
    unsigned int totalSets = 0;
    char pcellListFile[MAX_PATH] = "";
    char pspecifiedWorld[MAX_PATH] = "";
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &testValue, &mode,
            &currentSet, &totalSets,
            pcellListFile))
        return false;

    if (testValue == 0)
        testValue = -1;
    TESWaterSystem::QInstance().SetUseWaterDisplacements(false);
    Main::DoBeforeNewOrLoad();

    if (BSstrlen(Main::QCommandLine())) {
        const char strcommand[] = "-runbatch:BatchFiles\\tac";
        char *prun = BSstristr(Main::QCommandLine(), strcommand);
        if (prun) {
            char *ptokContext = nullptr;
            const char *pmode = BSstrtok(prun, " ", &ptokContext);
            pmode = pmode ? BSstrtok(nullptr, " ", &ptokContext) : nullptr;
            if (!BSstrempty(pmode)) {
                bool subsets = false;
                if (BSstricmp(pmode, "other") == 0) {
                    mode = 2;
                } else if (BSstricmp(pmode, "main") == 0) {
                    mode = 1;
                    subsets = true;
                } else if (BSstricmp(pmode, "ints") == 0) {
                    mode = 3;
                    subsets = true;
                } else if (BSstricmp(pmode, "specified") == 0) {
                    mode = 4;
                    const char *pworld = BSstrtok(nullptr, " ", &ptokContext);
                    if (pworld)
                        BSstrcpy(pspecifiedWorld, sizeof(pspecifiedWorld), pworld);
                } else {
                    BSstrcpy(pcellListFile, sizeof(pcellListFile), pmode);
                }

                if (subsets) {
                    const char *pcurrset = BSstrtok(nullptr, " ", &ptokContext);
                    const char *psetcount = pcurrset ? BSstrtok(nullptr, " ", &ptokContext) : nullptr;
                    if (pcurrset && psetcount) {
                        currentSet = atoi(pcurrset);
                        totalSets = atoi(psetcount);
                    }
                }
            }
        }
    }

    tes->TestAllCells(testValue, mode, currentSet, totalSets, pcellListFile, pspecifiedWorld);
    UI::QInstance().CloseAllMenus();
    ConsoleLog::QInstance().PrintLine("TestAllCells %s", tes->CellTestRunning() ? "running" : "stopped");
#endif
    return true;
}

bool Script::RenderTestCellFunction(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                    TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                    unsigned int &arValue2) {
    if (pPlayer->GetParentCell()) {
        TESObjectCELL::RenderTestCell(pPlayer->GetParentCell(), 0, 0);
        ConsoleLog::QInstance().PrintLine("RenderTestCell complete. Check warnings file for more info.");
    } else {
        ConsoleLog::QInstance().PrintLine("RenderTestCell failed: no cell");
    }
    return true;
}

bool Script::RenderTestHereFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    if (pPlayer->GetParentCell()) {
        NiPoint3 playerloc(pPlayer->Get3D()->GetWorldTranslate());
        TESObjectCELL::RenderTestCell(pPlayer->GetParentCell(), nullptr, &playerloc);
        ConsoleLog::QInstance().PrintLine("RenderTestCell complete. Check warnings file for more info.");
    } else {
        ConsoleLog::QInstance().PrintLine("RenderTestCell failed: no cell");
    }
    return true;
}

bool Script::RefreshINIFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    if (pAppININame) {
        char piniPath[MAX_PATH];
        BSstrcpy(piniPath, sizeof(piniPath), BSUtilities::GetPersonalPath());
        BSstrcat(piniPath, sizeof(piniPath), pAppININame);
        SettingT<INISettingCollection>::QCollection().ReadSettingsFromFile(piniPath);
    }
    if (pAppCustomININame) {
        char piniPath[MAX_PATH];
        BSstrcpy(piniPath, sizeof(piniPath), BSUtilities::GetPersonalPath());
        BSstrcat(piniPath, sizeof(piniPath), pAppCustomININame);
        SettingT<INISettingCollection>::QCollection().ReadSettingsFromFile(piniPath);
    }
    if (pAppPrefININame) {
        char piniPath[MAX_PATH];
        BSstrcpy(piniPath, sizeof(piniPath), BSUtilities::GetPersonalPath());
        BSstrcat(piniPath, sizeof(piniPath), pAppPrefININame);
        SettingT<INIPrefSettingCollection>::QCollection().ReadSettingsFromFile(piniPath);
    }
    ConsoleLog::QInstance().PrintLine("The in-game settings have been refreshed from the %s file.", pAppININame ? pAppININame : "UNKNOWN");
    return true;
}

bool Script::ToggleEmotionsFunction(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                    TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                    unsigned int &arValue2) {
    BSFaceGenManager::QInstance().SetUseEmotions(!BSFaceGenManager::QInstance().QUseEmotions());
    ConsoleLog::QInstance().PrintLine("NPC Facial Emotions %s", BSFaceGenManager::QInstance().QUseEmotions() ? "Enabled." : "Disabled.");
    return true;
}

bool Script::ReloadCurrentClimate(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                  TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                  unsigned int &arValue2) {
    TESClimate *pCurrentClimate = Sky::GetInstance()->GetCurrentClimate();
    TESFile *pFile = pCurrentClimate->GetFile(-1);
    if (pFile) {
        TESFile *pThreadSafeFile = pFile->GetThreadSafeFile(0x4000);
        pThreadSafeFile->OpenTES(NiFile::READ_ONLY, false);
        pThreadSafeFile->FindForm(pCurrentClimate);
        pCurrentClimate->ClearData();
        pCurrentClimate->Load(pThreadSafeFile);
        Sky::GetInstance()->SetCurrentClimate(pCurrentClimate, true);
    }
    return true;
}

bool Script::ReloadCurrentWeather(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                  TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                  unsigned int &arValue2) {
    TESWeather *pCurrentWeather = Sky::GetInstance()->GetCurrentWeather();
    TESFile *pFile = pCurrentWeather->GetFile(-1);
    if (pFile) {
        TESFile *pThreadSafeFile = pFile->GetThreadSafeFile(0x4000);
        pThreadSafeFile->OpenTES(NiFile::READ_ONLY, false);
        pThreadSafeFile->FindForm(pCurrentWeather);
        pCurrentWeather->ClearData();
        pCurrentWeather->Load(pThreadSafeFile);
    }
    return true;
}

bool Script::RevertWorld(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR, TESObjectREFR *apREFR2,
                         Script *apScript, ScriptLocals *apScriptLocals, float &arValue, unsigned int &arValue2) {
    pSaveLoadGame->RevertCurrentChanges(0, 0);
    return true;
}

bool Script::OutputTextureUseMap(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
#ifdef BETAVERSION
    char pfilename[512] = {0};
    BSstrcpy(pfilename, sizeof(pfilename), "TextureUseMap.txt");
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, pfilename))
        BSstrcpy(pfilename, sizeof(pfilename), "TextureUseMap.txt");

    BGSTextureUseMap texusemap;
    if (apRefObject && apRefObject->Get3D())
        texusemap.CollectTexUseDataRecursive(apRefObject->Get3D(), true);
    else
        texusemap.CollectTextureUseDataForLoadedArea(true);
    if (texusemap.WriteToFile(pfilename))
        ConsoleLog::QInstance().PrintLine("map written to file '%s'", pfilename);
    else
        ConsoleLog::QInstance().PrintLine("FAILED to write to '%s'", pfilename);

    BSString output;
    unsigned int itotsize = texusemap.GetTotalTextureSize();
    if (itotsize > 1024 * 1024) {
        itotsize /= 1024 * 1024;
        output.SPrintF("%u MB", itotsize);
    } else if (itotsize > 1024) {
        itotsize /= 1024;
        output.SPrintF("%u KB", itotsize);
    } else {
        output.SPrintF("%u bytes", itotsize);
    }
    output += " textures in use.";
    ConsoleLog::QInstance().PrintLine(output.QString());
#endif
    return true;
}

bool Script::OutputMemStatsFullWalk(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    char input[512] = {0};
    BSstrncpy(input, "OutputMemStats.mhd", sizeof(input) - 1);
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, input))
        BSstrncpy(input, "OutputMemStats.mhd", sizeof(input) - 1);

    MemoryManagerFile file(input);
    MemoryManager::Instance().OutputDebugInfo(&file, true);
    return true;
}

bool Script::SetMemCheckPoint(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
#ifdef BETAVERSION
    int icheckPoint = 0;
    char contextName[512] = "";
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &icheckPoint,
            contextName)) {
        MEM_CONTEXT econtext = contextName[0] ? MemoryUsageTracker::GetMemContextByName(contextName) : MC_TOTAL;
        MemoryManager::Instance().GetContextTracker().SetCheckPoint(icheckPoint, econtext);
        if (econtext == MC_TOTAL)
            ConsoleLog::QInstance().PrintLine("All contexts set checkpoint %d.", icheckPoint);
        else
            ConsoleLog::QInstance().PrintLine("Context %s set to checkpoint %d.", MemoryUsageTracker::GetMemContextName(econtext),
                icheckPoint);
    }
#endif
    return true;
}

bool Script::GetMemCheckPoint(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
#ifdef BETAVERSION
    char contextName[512] = "";
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, contextName)) {
        MEM_CONTEXT econtext = MemoryUsageTracker::GetMemContextByName(contextName);
        unsigned int uicheckPoint = MemoryManager::Instance().GetContextTracker().GetCheckPoint(econtext);
        ConsoleLog::QInstance().PrintLine("Context %s is at checkpoint %u.", MemoryUsageTracker::GetMemContextName(econtext), uicheckPoint);
    }
#endif
    return true;
}

bool Script::IncMemCheckPoint(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
#ifdef BETAVERSION
    char contextName[512] = "";
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, contextName)) {
        if (contextName[0]) {
            MEM_CONTEXT econtext = MemoryUsageTracker::GetMemContextByName(contextName);
            unsigned int uicheckPoint = MemoryManager::Instance().GetContextTracker().GetCheckPoint(econtext);
            ++uicheckPoint;
            MemoryManager::Instance().GetContextTracker().SetCheckPoint(uicheckPoint, econtext);
            ConsoleLog::QInstance().PrintLine("Context %s advanced to checkpoint %u.", MemoryUsageTracker::GetMemContextName(econtext),
                uicheckPoint);
        } else {
            for (unsigned int ui = 0; ui < MC_TOTAL; ++ui) {
                MEM_CONTEXT econtext = static_cast<MEM_CONTEXT>(ui);
                unsigned int uicheckPoint = MemoryManager::Instance().GetContextTracker().GetCheckPoint(econtext);
                ++uicheckPoint;
                MemoryManager::Instance().GetContextTracker().SetCheckPoint(uicheckPoint, econtext);
            }
            ConsoleLog::QInstance().PrintLine("All memory contexts incremented (%s=%u).",
                MemoryUsageTracker::GetMemContextName(MC_CORE_SYSTEM),
                MemoryManager::Instance().GetContextTracker().GetCheckPoint(MC_CORE_SYSTEM));
        }
    }
#endif
    return true;
}

bool Script::OutputAllocations(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
#ifdef BETAVERSION
    char fileName[512] = "";
    char contextName[512] = "";
    int ifirstCheckPoint = -1;
    int ilastCheckPoint = -1;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, fileName,
            contextName, &ifirstCheckPoint,
            &ilastCheckPoint)) {
        if (ifirstCheckPoint < 0) {
            // everything
            ifirstCheckPoint = 0;
            ilastCheckPoint = INT_MAX;
        } else if (ilastCheckPoint < ifirstCheckPoint) {
            // only this one
            ilastCheckPoint = ifirstCheckPoint;
        }

        MEM_CONTEXT econtext = contextName[0] ? MemoryUsageTracker::GetMemContextByName(contextName) : MC_TOTAL;
        unsigned int uiRecordsWritten =
            MemoryBlockWriterEventSink::QInstance().WalkAndWrite(fileName, true, econtext, ifirstCheckPoint, ilastCheckPoint);
        ConsoleLog::QInstance().PrintLine("Wrote %u records to file %s.rcs", uiRecordsWritten, fileName);
    }
#endif
    return true;
}

bool Script::AddWatchAddress(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset) {
#ifdef BETAVERSION
    char pAddress[512] = "";
    unsigned int uiRange = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, pAddress,
            &uiRange)) {
        unsigned int uiAddress = 0;
        sscanf_s(pAddress, "%X", &uiAddress);
        MemoryManager::Instance().QTrackerPtr()->AddWatchedAddress(reinterpret_cast<char *>(uiAddress), uiRange);
        unsigned int uitail = uiAddress + uiRange;
        ConsoleLog::QInstance().PrintLine("Watching the range 0x%8X - 0x%8X", uiAddress, uitail);
    }
#endif
    return true;
}

bool Script::RemoveWatchAddress(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
#ifdef BETAVERSION
    char pAddress[512] = "";
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, pAddress)) {
        unsigned int uiAddress = 0;
        sscanf_s(pAddress, "%X", &uiAddress);
        MemoryManager::Instance().QTrackerPtr()->RemoveWatchedAddress(reinterpret_cast<char *>(uiAddress));
        ConsoleLog::QInstance().PrintLine("0x%8X removed from the watch range.", uiAddress);
    }
#endif
    return true;
}

bool Script::OutputArchiveProfile(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    char input[512];
    BSstrcpy(input, sizeof(input), "ArchiveProfile.txt");
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, input))
        BSstrcpy(input, sizeof(input), "ArchiveProfile.txt");

    if (!strstr(input, ".txt"))
        BSstrcat(input, sizeof(input), ".txt");
    if (ArchiveManager::OutputProfileStats(input))
        ConsoleLog::QInstance().PrintLine("Outputting Archive profile to file %s", input);
    else
        ConsoleLog::QInstance().PrintLine("Archive profiling is not enabled");
    return true;
}

bool Script::SaveIniFiles(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset) {
    SettingT<INISettingCollection>::QCollection().WriteSettingsToFile(
        SettingT<INISettingCollection>::QCollection().SettingFile());
    SettingT<INIPrefSettingCollection>::QCollection().WriteSettingsToFile(
        SettingT<INIPrefSettingCollection>::QCollection().SettingFile());
    return true;
}

bool Script::DPageSnapshot(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset) {
#ifdef BETAVERSION
    DPageSettings::Write(nullptr);
    ConsoleLog::QInstance().PrintLine("Saved Debug Text Page settings.");
#endif
    return true;
}

bool Script::OutputFixedStringTable(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                    TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                    unsigned int &arValue2) {
    return true;
}

bool Script::QuitGame(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR, TESObjectREFR *apREFR2,
                      Script *apScript, ScriptLocals *apScriptLocals, float &arValue, unsigned int &arValue2) {
    ConsoleLog::QInstance().PrintLine("Bye.");
    appMain->QuitGame();
    return true;
}

bool Script::Screenshot(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR, TESObjectREFR *apREFR2,
                        Script *apScript, ScriptLocals *apScriptLocals, float &arValue, unsigned int &arValue2) {
    ConsoleLog::QInstance().PrintLine("Taking screenshot.");
    MenuControls::QInstance().QueueScreenshot();
    return true;
}

bool Script::TestSeenData(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset) {
#ifdef BETAVERSION
    NiNode *pnode = new NiNode(0);
    TESObjectCELL *pcell = pPlayer->GetParentCell();
    if (pcell->GetInterior()) {
        SeenData *pdata = pcell->GetSeenData();
        if (pdata) {
            NiPoint3 coord(0.0f, 0.0f, pPlayer->GetLocationOnReference().z);
            pdata->DrawSeenData(pnode, coord, true);
            float frot = -1.0f * pcell->GetNorthRotation();
            if (frot != 0.0f) {
                NiMatrix3 rot(NiMatrix3::IDENTITY);
                rot.MakeZRotation(frot);
                pnode->SetRotate(rot);
            }
        }
    } else {
        for (unsigned int x = 0; x < uGridsToLoad.UInt(); ++x) {
            for (unsigned int y = 0; y < uGridsToLoad.UInt(); ++y) {
                TESObjectCELL *pcell2 = tes->GetGridCell(x, y)->pCell;
                SeenData *pdata = pcell2 ? pcell2->GetSeenData() : nullptr;
                if (pdata && pcell2) {
                    NiPoint3 coord(CellToWorldCoord(pcell2->GetDataX()), CellToWorldCoord(pcell2->GetDataY()),
                        pPlayer->GetLocationOnReference().z);
                    pdata->DrawSeenData(pnode, coord, true);
                }
            }
        }
    }

    NiUpdateData UpdateData(0.0f, 0);
    pnode->Update(UpdateData);
    tes->AddTempDebugObject(pnode, 30.0f);
#endif
    return true;
}

bool Script::TestLocalMap(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR, TESObjectREFR *apREFR2,
                          Script *apScript, ScriptLocals *apScriptLocals, float &arValue, unsigned int &arValue2) {
    return true;
}

bool Script::ShowRenderPasses(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                              TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                              unsigned int &arValue2) {
    return true;
}

bool Script::FreezeRendererAccumulation(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                        TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                        unsigned int &arValue2) {
    ConsoleLog::QInstance().PrintLine("Deprecated, use TFC 2 instead");
    return true;
}

bool Script::ToggleOcclusion(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset) {
    BSShaderManager::bOcclusionQuery = BSShaderManager::bOcclusionQuery ? false : true;
    ConsoleLog::QInstance().PrintLine("Occlusion Query : %s", BSShaderManager::bOcclusionQuery ? "on" : "off");
    return true;
}

bool Script::OutputMemContexts(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                               TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                               unsigned int &arValue2) {
    ConsoleLog::QInstance().PrintLine("OutputMemContexts is no longer supported.  Use Sherlock or OutputMemStats for context info.");
    return true;
}

bool Script::ResetMemContexts(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                              TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                              unsigned int &arValue2) {
    ConsoleLog::QInstance().PrintLine("This function deprecated");
    return true;
}

namespace {

AddSpellFunctor::AddSpellFunctor() : uiCount(0) {}

BSContainer::ForEachResult AddSpellFunctor::operator()(TESForm *apForm) {
    SpellItem *pspell = static_cast<SpellItem *>(apForm);
    MagicSystem::SpellType etype = pspell->GetSpellType();
    if (etype == MagicSystem::SPELL || etype == MagicSystem::POWER || etype == MagicSystem::LESSER_POWER) {
        if (pPlayer->AddSpell(pspell))
            ++uiCount;
    }
    return BSContainer::Continue;
}

}  // namespace

bool Script::PlayerSpellBook(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset) {
    AddSpellFunctor spellfunc;
    TESDataHandler::QInstance().ForEachFormOfType(SPEL_ID, spellfunc);
    ConsoleLog::QInstance().PrintLine("%u spells added to Player Character", spellfunc.uiCount);
    return true;
}

bool Script::ShowWhoDetectsPlayer(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
#ifdef BETAVERSION
    ProcessLists::QInstance().PrintLists(true, -1);
    ConsoleLog::QInstance().PrintLine("Detection list printed");
#endif
    return true;
}

bool Script::PrintAILists(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset) {
#ifdef BETAVERSION
    ProcessLists::QInstance().PrintLists(false, -1);
    ConsoleLog::QInstance().PrintLine("Ai Lists Printed");
#endif
    return true;
}

bool Script::PrintNPCDialog(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                            TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                            unsigned int &arValue2) {
    ProcessLists::QInstance().PrintActorsInDialog();
    return true;
}

bool Script::SetCinematicParamFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    float fbrightness = 0.0f;
    float fsaturation = 0.0f;
    float fcontrast = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fsaturation,
            &fbrightness, &fcontrast))
        return false;

    ImageSpaceBaseData *pbasedata = ImageSpaceManager::pInstance->GetConsoleBaseData();
    pbasedata->fCinematicDataA[1] = fbrightness;
    pbasedata->fCinematicDataA[0] = fsaturation;
    pbasedata->fCinematicDataA[2] = fcontrast;
    return true;
}

bool Script::SetTintParamFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    float fr = 0.0f;
    float fg = 0.0f;
    float fValue = 0.0f;
    float fOtherValue = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fr, &fg,
        &fValue, &fOtherValue)) {
        ConsoleLog::QInstance().PrintLine("params: R G B A");
        return false;
    }
    ImageSpaceBaseData *pData = ImageSpaceManager::pInstance->GetConsoleBaseData();
    pData->fTintDataA[1] = fr;
    pData->fTintDataA[2] = fg;
    pData->fTintDataA[3] = fValue;
    pData->fTintDataA[0] = fOtherValue;
    return true;
}

bool Script::SetHDRParamFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    float ftargetLUMmin = 0.0f;
    float ftargetLUMmax = 0.0f;
    float fbrightpassThresh = 0.0f;
    float fbrightpassOffset = 0.0f;
    float feyeAdapt = 0.0f;
    float feyeAdaptStr = 0.0f;
    float fblurRadius = 0.0f;
    float fsunlightScale = 0.0f;
    float fskyScale = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &feyeAdapt,
            &feyeAdaptStr, &fblurRadius,
            &fbrightpassThresh, &fbrightpassOffset, &ftargetLUMmin, &ftargetLUMmax, &fsunlightScale, &fskyScale))
        return false;

    ImageSpaceBaseData *pbasedata = ImageSpaceManager::pInstance->GetConsoleBaseData();
    pbasedata->fHDRDataA[4] = ftargetLUMmin;
    pbasedata->fHDRDataA[5] = ftargetLUMmax;
    pbasedata->fHDRDataA[2] = fbrightpassThresh;
    pbasedata->fHDRDataA[3] = fbrightpassOffset;
    pbasedata->fHDRDataA[0] = feyeAdapt;
    pbasedata->fHDRDataA[1] = fblurRadius;
    pbasedata->fHDRDataA[6] = fsunlightScale;
    pbasedata->fHDRDataA[7] = fskyScale;
    pbasedata->fHDRDataA[8] = feyeAdaptStr;
    return true;
}

bool Script::ToggleHDRDebugFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
#ifdef BETAVERSION
    ImageSpaceEffectHDR::bShowDebugTextures = !ImageSpaceEffectHDR::bShowDebugTextures;
#endif
    return true;
}

bool Script::ShowRefPositionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
#ifdef BETAVERSION
    if (apRefObject)
        RefVisualizationController::CreateIndicator(apRefObject);
    else
        ConsoleLog::QInstance().PrintLine("No reference selected.");
#endif
    return true;
}

bool Script::ShowPivotFunction(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                               TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                               unsigned int &arValue2) {
    return true;
}

bool Script::ToggleWaterSystem(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                               TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                               unsigned int &arValue2) {
    if (TESWaterSystem::QInstance().GetWaterEnabled()) {
        ConsoleLog::QInstance().PrintLine("Water System Off");
        return TESWaterSystem::QInstance().DisableWaterSystem(true, false);
    }
    ConsoleLog::QInstance().PrintLine("Water System On");
    return TESWaterSystem::QInstance().EnableWaterSystem();
}

bool Script::ToggleWaterRadius(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                               TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                               unsigned int &arValue2) {
    if (TESWaterSystem::QInstance().GetWaterEnabled())
        TESWaterSystem::QInstance().bDisplayWaterSoundPlacement = true;
    return true;
}

bool Script::ModifyWaterShader(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                               TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                               unsigned int &arValue2) {
    return true;
}

bool Script::ModifyWaterColor(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                              TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                              unsigned int &arValue2) {
    return true;
}

bool Script::OutputLocalMapPictures(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                    TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                    unsigned int &arValue2) {
    return true;
}

bool Script::SetGamma(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR, TESObjectREFR *apREFR2,
                      Script *apScript, ScriptLocals *apScriptLocals, float &arValue, unsigned int &arValue2) {
    return true;
}

bool Script::SetDepthOfField(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                             TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                             unsigned int &arValue2) {
    float fValue = 0.0f;
    if (!ParseParameters(apSCRIPT_PARAMETER, apString, arValue2, apREFR, apREFR2, apScript, apScriptLocals, &fValue))
        return false;
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("Depth of field is not currently configurable.");
    return true;
}

bool Script::SetDepthOfFieldRange(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    float flodlevel = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &flodlevel))
        return false;

    unsigned char uclevel = static_cast<unsigned char>(flodlevel);
    BSShaderManager::ucCurrentMeshLODLevel = uclevel;
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("Mesh LOD level override set to %u", uclevel);
    return true;
}

bool Script::WasteMemory(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset) {
    float fmbytes = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fmbytes))
        return false;
    return true;
}

bool Script::ClearAdaptedLight(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                               TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                               unsigned int &arValue2) {
    ImageSpaceEffectHDR::ClearAdaptedLight();
    return true;
}

bool Script::RunCellTest(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR, TESObjectREFR *apREFR2,
                         Script *apScript, ScriptLocals *apScriptLocals, float &arValue, unsigned int &arValue2) {
    int iValue = 0;
    if (!ParseParameters(apSCRIPT_PARAMETER, apString, arValue2, apREFR, apREFR2, apScript, apScriptLocals, &iValue))
        return false;
    tes->RunCellTest(iValue);
    return true;
}

namespace {

BSContainer::ForEachResult StartQuestsFunctor(TESForm *apForm) {
    TESQuest *pquest = static_cast<TESQuest *>(apForm);
    if (!pquest->QEnabled())
        BGSStoryTeller::QInstance().BeginStartUpQuest(pquest);
    return BSContainer::Continue;
}

}  // namespace

bool Script::StartAllQuests(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset) {
    TESDataHandler::QInstance().ForEachFormOfType(QUST_ID, StartQuestsFunctor);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("All Quests Enabled.");
    return true;
}

namespace {

BSContainer::ForEachResult CompleteAllQuestStagesFunctor(TESForm *apForm) {
    TESQuest *pquest = static_cast<TESQuest *>(apForm);
    pquest->ForEachStage([pquest](TESQuestStage *apStage) -> BSContainer::ForEachResult {
        apStage->SetDone(pquest, true);
        return BSContainer::Continue;
    });
    pquest->ForEachObjective([pquest](BGSQuestObjective *apObj) -> BSContainer::ForEachResult {
        apObj->SetState(QOS_DISPLAYED);
        apObj->SetState(QOS_COMPLETED_DISPLAYED);
        return BSContainer::Continue;
    });
    return BSContainer::Continue;
}

}  // namespace

bool Script::CompleteAllQuestStages(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    bool bwason = GetProcessScripts();
    SetProcessScripts(false);
    TESDataHandler::QInstance().ForEachFormOfType(QUST_ID, CompleteAllQuestStagesFunctor);
    SetProcessScripts(bwason);
    if (m_bSystemOutput)
        ConsoleLog::QInstance().PrintLine("All Quest Stages Completed.");
    return true;
}

bool Script::ToggleCastShadows(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                               TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                               unsigned int &arValue2) {
    return true;
}

bool Script::ResetPerformanceTimers(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                    TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                    unsigned int &arValue2) {
    return true;
}

bool Script::ClearScreenBlood(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                              TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                              unsigned int &arValue2) {
    ScreenSplatter::Clear();
    return true;
}

namespace {

BSContainer::ForEachResult TopicClearSayOncesFunctor(TESTopicInfo *apTopicInfo) {
    if (apTopicInfo)
        apTopicInfo->ResetSaidOnceFlags();
    return BSContainer::Continue;
}

}  // namespace

bool Script::ForceFileCacheFunction(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                    TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                    unsigned int &arValue2) {
    return true;
}

bool Script::DumpNiUpdatesFunction(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                   TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                   unsigned int &arValue2) {
    return true;
}

bool Script::ToggleSPURenderBatchFunction(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                          TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                          unsigned int &arValue2) {
    return true;
}

bool Script::ToggleSPUTransformUpdateFunction(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                              TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                              unsigned int &arValue2) {
    return true;
}

bool Script::ToggleSPUCullingFunction(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                      TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                      unsigned int &arValue2) {
    return true;
}

bool Script::ForceRSXCrashFunction(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                   TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                   unsigned int &arValue2) {
    return true;
}

bool Script::CreateSaveDataFunction(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                    TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                    unsigned int &arValue2) {
    return true;
}

bool Script::CreateGameDataFunction(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                    TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                    unsigned int &arValue2) {
    return true;
}

bool Script::ShowSPECIALMenu(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                             TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                             unsigned int &arValue2) {
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QSPECIALMenu(), UIMT_SHOW);
    return true;
}

namespace {

BSResourceNiBinaryStream *BinaryStreamWithRescan(const char *path) {
    BSResourceNiBinaryStream *stream = new BSResourceNiBinaryStream(path, false, 0, false);
    if (stream->QLastError() == BSResource::EC_NOT_EXIST && !BSResource::RescanFor(path, 0, false)) {
        delete stream;
        stream = new BSResourceNiBinaryStream(path, false, 0, false);
    }
    return stream;
}

}  // namespace

void RunBatch(const char *apFileName) {
    BSResourceNiBinaryStream *pdata = BinaryStreamWithRescan(apFileName);
    Console::CreateConsoleMenu();
    ConsoleData *pConsoleData = new ConsoleData;
    pConsoleData->pFile = pdata;
    pConsoleData->Type = ConsoleData::BatchFile;
    std::unique_ptr<ConsoleData, std::default_delete<ConsoleData> > message(pConsoleData);
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QConsole(), UIMT_UPDATE, message);
}

bool Script::ToggleDecalDebug(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                              TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                              unsigned int &arValue2) {
    return true;
}

bool Script::ToggleDecalRendering(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                  TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                  unsigned int &arValue2) {
    if (DrawWorld::QWorldAccum()->QRenderDecals()) {
        ConsoleLog::QInstance().PrintLine("Decal Rendering Off");
        DrawWorld::QWorldAccum()->SetRenderDecals(false);
    } else {
        ConsoleLog::QInstance().PrintLine("Decal Rendering On");
        DrawWorld::QWorldAccum()->SetRenderDecals(true);
    }
    return true;
}

bool Script::PathToRefFunction(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                               TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                               unsigned int &arValue2) {
    void *pValue = 0;
    if (!ParseParameters(apSCRIPT_PARAMETER, apString, arValue2, apREFR, apREFR2, apScript, apScriptLocals, &pValue))
        return false;
    if (apREFR->GetFormTypeAsChar() == 65 ? apREFR : 0) {
        if (pValue)
            static_cast<Actor *>(apREFR)->SetPathfindingGoal(static_cast<TESObjectREFR *>(pValue), -1.0f, 0);
        else
            static_cast<Actor *>(apREFR)->StopMoving(3.0f);
    }
    return true;
}

bool Script::StartAIControlledRobotTest(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                        TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                        unsigned int &arValue2) {
    return true;
}

bool Script::SetTreeTrunkFlexibility(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                     TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                     unsigned int &arValue2) {
    float fValue = 0.0f;
    if (!ParseParameters(apSCRIPT_PARAMETER, apString, arValue2, apREFR, apREFR2, apScript, apScriptLocals, &fValue))
        return false;
    if (apREFR) {
        TESObjectTREE *pObjectReference = dynamic_cast<TESObjectTREE *>(apREFR->GetObjectReference());
        if (pObjectReference)
            BSTreeManager::QInstance().SetTreeFlexibility(pObjectReference, fValue, BSTreeManager::TREE_PART_TRUNK);
    }
    return true;
}

bool Script::SetTreeBranchFlexibility(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                      TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                      unsigned int &arValue2) {
    float fValue = 0.0f;
    if (!ParseParameters(apSCRIPT_PARAMETER, apString, arValue2, apREFR, apREFR2, apScript, apScriptLocals, &fValue))
        return false;
    if (apREFR) {
        TESObjectTREE *pObjectReference = dynamic_cast<TESObjectTREE *>(apREFR->GetObjectReference());
        if (pObjectReference)
            BSTreeManager::QInstance().SetTreeFlexibility(pObjectReference, fValue, BSTreeManager::TREE_PART_BRANCH);
    }
    return true;
}

bool Script::SetTreeWindMagnitude(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                  TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                  unsigned int &arValue2) {
    float fValue = 0.0f;
    if (!ParseParameters(apSCRIPT_PARAMETER, apString, arValue2, apREFR, apREFR2, apScript, apScriptLocals, &fValue))
        return false;
    BSTreeManager::QInstance().SetWindMagnitude(fValue);
    return true;
}

bool Script::TestHandleManagerWarnAndKillSDM(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                             TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                             unsigned int &arValue2) {
    return true;
}

bool Script::DisplayGraphVariable(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                  TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                  unsigned int &arValue2) {
    return false;
}

bool Script::ToggleGUIOverlay(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                              TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                              unsigned int &arValue2) {
    return true;
}

bool Script::ToggleCellInfo(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                            TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                            unsigned int &arValue2) {
    return true;
}

bool Script::ToggleTextures(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                            TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                            unsigned int &arValue2) {
    return true;
}

bool Script::ToggleActorsOverlay(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                 TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                 unsigned int &arValue2) {
    return true;
}

bool Script::ToggleQuestOverlay(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                unsigned int &arValue2) {
    return true;
}

bool Script::ToggleParticlesOverlay(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                    TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                    unsigned int &arValue2) {
    return true;
}

bool Script::ToggleTiming(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR, TESObjectREFR *apREFR2,
                          Script *apScript, ScriptLocals *apScriptLocals, float &arValue, unsigned int &arValue2) {
    return true;
}

bool Script::TogglePolygons(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                            TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                            unsigned int &arValue2) {
    return true;
}

bool Script::ToggleMemory(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR, TESObjectREFR *apREFR2,
                          Script *apScript, ScriptLocals *apScriptLocals, float &arValue, unsigned int &arValue2) {
    return true;
}

bool Script::FileStreamerStats(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                               TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                               unsigned int &arValue2) {
    unsigned __int64 uiValue = 0;
    unsigned __int64 uiValue2 = 0;
    unsigned __int64 uiValue3 = 0;
    unsigned __int64 uiValue4 = 0;
    BSSystemFileStreamer::QueryHitMissStats(uiValue, uiValue2, uiValue3, uiValue4);
    ConsoleLog::QInstance().PrintLine("Hit/Miss: %I64u/ %I64u", uiValue, uiValue2);
    ConsoleLog::QInstance().PrintLine("Pin Hit/Miss: %I64u/ %I64u", uiValue3, uiValue4);
    return true;
}

bool Script::SetGraphicMemoryHysteresis(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                        TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                        unsigned int &arValue2) {
    ConsoleLog::QInstance().PrintLine("\tCommand for Durango platform");
    return true;
}

bool Script::AllocateGraphicMemory(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                   TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                   unsigned int &arValue2) {
    ConsoleLog::QInstance().PrintLine("\tCommand for Durango platform");
    return true;
}

bool Script::ToggleHUDOverlay(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                              TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                              unsigned int &arValue2) {
    return true;
}

bool Script::SetHUDOverlayMode(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                               TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                               unsigned int &arValue2) {
    return true;
}

bool Script::ToggleWeaponOverlay(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                 TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                 unsigned int &arValue2) {
    return true;
}

bool Script::ToggleWarningsOverlay(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                   TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                   unsigned int &arValue2) {
    return true;
}

bool Script::ToggleControlsOverlay(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                   TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                   unsigned int &arValue2) {
    return true;
}

bool Script::ModifyGUIOverlay(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                              TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                              unsigned int &arValue2) {
    return true;
}

bool Script::AddCustomOverlay(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                              TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                              unsigned int &arValue2) {
    return true;
}

bool Script::SetCustomOverlayForm(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                  TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                  unsigned int &arValue2) {
    return true;
}

bool Script::CloseCustomOverlay(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                unsigned int &arValue2) {
    return true;
}

bool Script::SetActionCompleteConsoleFunction(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                              TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                              unsigned int &arValue2) {
    return true;
}

bool Script::ClearAchievement(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                              TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                              unsigned int &arValue2) {
    return true;
}

bool Script::ClearConsole(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR, TESObjectREFR *apREFR2,
                          Script *apScript, ScriptLocals *apScriptLocals, float &arValue, unsigned int &arValue2) {
    return true;
}

bool Script::ToggleMarkers(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR, TESObjectREFR *apREFR2,
                           Script *apScript, ScriptLocals *apScriptLocals, float &arValue, unsigned int &arValue2) {
    return true;
}

bool Script::KillAllProjectilesFunction(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                        TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                        unsigned int &arValue2) {
    return true;
}

bool Script::ShowNodes(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR, TESObjectREFR *apREFR2,
                       Script *apScript, ScriptLocals *apScriptLocals, float &arValue, unsigned int &arValue2) {
    return true;
}

bool Script::ShowBones(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR, TESObjectREFR *apREFR2,
                       Script *apScript, ScriptLocals *apScriptLocals, float &arValue, unsigned int &arValue2) {
    return true;
}

bool Script::SaveHavokSnapshot(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                               TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                               unsigned int &arValue2) {
    return false;
}

bool Script::ShowClosestLocationForSphere(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                          TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                          unsigned int &arValue2) {
    return false;
}

bool Script::PrintShaderMacros(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                               TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                               unsigned int &arValue2) {
    return false;
}

bool Script::ToggleAudioOverlay(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                unsigned int &arValue2) {
    return true;
}

bool Script::AuditionSoundDescriptor(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                     TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                     unsigned int &arValue2) {
    return true;
}

bool Script::TogglePapyrusLog(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                              TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                              unsigned int &arValue2) {
    return true;
}

bool Script::DumpPapyrusStacks(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                               TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                               unsigned int &arValue2) {
    GameVM::QInstance().DumpRunningStacksToLog();
    return true;
}

bool Script::DumpPapyrusTimers(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                               TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                               unsigned int &arValue2) {
    GameScript::TimerEventHandler::QInstance().DumpTimerInfoToLog();
    return true;
}

bool Script::DumpPapyrusLOSEvents(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                  TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                  unsigned int &arValue2) {
    GameScript::LOSEventHandler::QInstance().DumpLOSInfoToLog();
    return true;
}

bool Script::DumpPapyrusDistanceEvents(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                       TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                       unsigned int &arValue2) {
    GameScript::DistanceEventHandler::QInstance().DumpDistanceInfoToLog();
    return true;
}

bool Script::ToggleContextOverlay(const SCRIPT_PARAMETER *apSCRIPT_PARAMETER, const char *apString, TESObjectREFR *apREFR,
                                  TESObjectREFR *apREFR2, Script *apScript, ScriptLocals *apScriptLocals, float &arValue,
                                  unsigned int &arValue2) {
    return true;
}

#ifdef BETAVERSION
#pragma optimize("", on)
#endif

bool Script::CreateGrassAt(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset) {
    return true;
}

bool Script::SetWarning(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                        unsigned int &auiOffset) {
    return true;
}

#ifdef BETAVERSION
FadeNodeIntegrityChecker::FadeNodeIntegrityChecker(BSFadeNode *apFadeNode) : pFadeNode(apFadeNode), uiCount(0) {}

BSFadeNode *FadeNodeIntegrityChecker::QFadeNode() {
    return pFadeNode;
}

unsigned int FadeNodeIntegrityChecker::QCount() {
    return uiCount;
}

bool FadeNodeIntegrityChecker::FadeNodeEQ(const BSFadeNode *apFadeNode) {
    return pFadeNode == apFadeNode;
}

void FadeNodeIntegrityChecker::ClearFadeNode(BSFadeNode *apFadeNode) {
    if (pFadeNode == apFadeNode)
        pFadeNode = 0;
}

bool FadeNodeIntegrityChecker::SetFadeNode(BSFadeNode *apFadeNode) {
    bool bResult = !pFadeNode;
    if (bResult)
        pFadeNode = apFadeNode;
    return bResult;
}
#endif

bool Script::TestFadeNodes(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset) {
    return true;
}

bool Script::EnableStoryManagerLoggingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &arReturnValue,
    unsigned int &auiOffset) {
    char peventNameA[512];
    peventNameA[0] = '\0';
    ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, peventNameA);
    int ieventID = -1;
    if (peventNameA[0]) {
        for (unsigned int i = 0; ieventID == -1; ++i) {
            if (i >= BSTSingletonImplicit<BGSStoryEventManager>::QInstance().QEventCount()) {
                if (ieventID == -1)
                    return false;
                break;
            }
            const BGSRegisteredStoryEvent *pdata = BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventData(i);
            unsigned __int64 length = BSstrlen(peventNameA);
            if (!BSstrnicmp(peventNameA, const_cast<BGSRegisteredStoryEvent *>(pdata)->QName(), length))
                ieventID = i;
        }
    }
    if (bEnableStoryManagerLogging && (ieventID == -1 || ieventID == iStoryManagerLoggingEvent.uValue.i)) {
        bEnableStoryManagerLogging = false;
    } else {
        iStoryManagerLoggingEvent = ieventID;
        bEnableStoryManagerLogging = true;
        if (ieventID != -1) {
            const BGSRegisteredStoryEvent *eventType = BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventData(ieventID);
            ConsoleLog::QInstance().PrintLine("Enabled script logging for events of type %s.",
                const_cast<BGSRegisteredStoryEvent *>(eventType)->QName());
            return true;
        }
    }
    ConsoleLog::QInstance().PrintLine("%s script logging for all event types.", bEnableStoryManagerLogging ? "Enabled" : "Disabled");
    return true;
}

bool Script::SoundCatMod(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset) {
    return false;
}

bool Script::RunCompaction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset) {
    bhkWorld::GarbageCollectHavokMemory();
    MemoryManager::Instance().CleanCompactingStore(false);
    MemoryManager::Instance().CleanPools();
    return true;
}

bool Script::ToggleAnimatorCam(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    PlayerCamera::QInstance().ToggleAnimatorMode();
    return true;
}

bool Script::SetSubgraphToDebug(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    return true;
}

bool Script::EnableRumbleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    int iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iValue))
        return false;
    Rumble::SetRumble(iValue != 0);
    return true;
}

bool Script::HavokVDBCapture(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleMapCamera(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleNavmeshInfos(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    return true;
}

bool Script::SetDebugQuest(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset) {
    void *pValue = 0;
    int iValue = 0;
    int iValue2 = 0;
    ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &iValue,
        &iValue2);
    return true;
}

bool Script::SetQuestAliasLogging(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    void *pValue = 0;
    int iValue = 0;
    ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &iValue);
    return true;
}

bool Script::PrintQuestSceneInfoFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    void *pValue = 0;
    ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue);
    return true;
}

bool Script::ExportInventoryItemInfoFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                             ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    return true;
}

bool Script::IsInvulnerableFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleCollisionMesh(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleHavokStepOverlay(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleAnimationOverlay(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleWaterCurrentGeometryFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    return true;
}

bool Script::StartTrackPlayerPath(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    return true;
}

bool Script::StopTrackPlayerPath(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    return true;
}

bool Script::CheckPlayerPath(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset) {
    return true;
}

bool Script::ForceGameReset(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    Main *state = appMain;
    state->ForceFullReset();
    return true;
}

bool Script::ForceCloseFiles(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset) {
    TESDataHandler::QInstance().CloseAllTES(true);
    return true;
}

bool Script::HotLoadPlugin(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    char pluginName[512];
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, pluginName)) {
        TESDataHandler::QInstance().HotLoadPlugin(pluginName);
        TESDataHandler::QInstance().CloseAllTES(true);
        return true;
    }
    return false;
}

bool Script::PushCameraFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    return true;
}

bool Script::MoveToEditorCameraFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    return true;
}

bool Script::MoveToEditorSelectionFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                           float &afReturnValue, unsigned int &auiOffset) {
    return true;
}

bool Script::DumpConditionFunctions(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    return true;
}

namespace {

ForceReloadLoadingTask::ForceReloadLoadingTask(const BSScrapArray<BSStaticStringT<260> > &arProjectFilenameA, Actor &arActor)
    : IAnimationGraphManagerLoadingTask(arProjectFilenameA, IO_TASK_PRIORITY_MID), rActor(arActor) {
    ClearCurrentManager(arActor);
}

Actor &ForceReloadLoadingTask::QHeldActor() const {
    return rActor;
}

IAnimationGraphManagerHolder &ForceReloadLoadingTask::GetGraphManagerToLoad() {
    return rActor;
}

void ForceReloadLoadingTask::ReportTaskFinished() {
    SetDefaultTargets();
}

}  // namespace

bool Script::ReloadAnimationGraphs(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                                   float &, unsigned int &) {
    BSScrapArray<BSPointerHandle<Actor> > loadedActorA(uiMaxExpectedLoadedActorSC);
    loadedActorA.Add(pPlayer->GetActorHandle());

    ProcessLists::QInstance().ForAllActorsInProcessLevel(
        [&loadedActorA](BSPointerHandle<Actor> &arhHandle) -> BSContainer::ForEachResult {
            AddUnique(loadedActorA, arhHandle);
            return BSContainer::Continue;
        },
        PROCESS_TYPE_HIGH);
    ProcessLists::QInstance().ForAllActorsInProcessLevel(
        [&loadedActorA](BSPointerHandle<Actor> &arhHandle) -> BSContainer::ForEachResult {
            AddUnique(loadedActorA, arhHandle);
            return BSContainer::Continue;
        },
        PROCESS_TYPE_MIDDLE_HIGH);

    BGSSaveFormBuffer saveFormBuffer;
    BSScrapArray<ForceReloadLoadingTask *> loadingTaskA(loadedActorA.QSize());
    BSScrapArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > > actorsToEnsureStayA(loadedActorA.QSize());
    loadedActorA.ForEach([&](BSPointerHandle<Actor> &arhActorHandle) -> BSContainer::ForEachResult {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactor(arhActorHandle);
        if (spactor != nullptr) {
            PROCESS_TYPE etype = spactor->GetProcessLevel();
            if ((etype == PROCESS_TYPE_HIGH || etype == PROCESS_TYPE_MIDDLE_HIGH) && spactor->HasAnimationGraphManager()) {
                saveFormBuffer.ClearPosition();
                saveFormBuffer.SetHeader(spactor->GetFormID(), 0, spactor->GetFormType(), pSaveLoadManager->GetMinorVersion());
                saveFormBuffer.SetForm(spactor);
                AnimationStreamSaveGame saveStream(saveFormBuffer);
                spactor->SaveAnimationGraphManager(saveStream, true);
                BSScrapArray<BSStaticStringT<260> > projectsToLoad(2);
                if (spactor->PopulateGraphProjectsToLoad(nullptr, projectsToLoad)) {
                    BGSLoadGameSubBuffer subBuffer(saveFormBuffer);
                    spactor->QExtra().SetSavedAnimation(subBuffer);
                    ForceReloadLoadingTask *ploadTask = new ForceReloadLoadingTask(projectsToLoad, *spactor);
                    ploadTask->IncRefCount();
                    loadingTaskA.Add(ploadTask);
                    actorsToEnsureStayA.Add(spactor);
                }
            }
        }
        return BSContainer::Continue;
    });

    BSResource::EntryDB<BShkbHkxDB::DBTraits>::QInstance().FlushReleases(true);
    BSSystemFileStreamer::UncacheAll(true);
    BSResource::RegisterPrefix("data\\", "data\\", nullptr);

    for (unsigned int ui = 0; ui < loadingTaskA.QSize(); ++ui) {
        if (loadingTaskA[ui])
            loadingTaskA[ui]->QueueMe();
    }
    pIOManager->LoadAllQueuedPriorities();

    for (unsigned int ui = 0; ui < loadingTaskA.QSize(); ++ui) {
        if (loadingTaskA[ui]) {
            ExtraDataList &rlist = loadingTaskA[ui]->QHeldActor().QExtra();
            BGSLoadGameSubBuffer *ploadBuffer = rlist.GetSavedAnimation();
            if (ploadBuffer) {
                BGSLoadFormBuffer loadFormBuffer;
                ploadBuffer->CreateLoadFormData(loadFormBuffer, &loadingTaskA[ui]->QHeldActor());
                AnimationStreamLoadGame loadStream(loadFormBuffer);
                loadingTaskA[ui]->QHeldActor().LoadAnimationGraphManager(loadStream);
                rlist.RemoveSavedAnimation();
            } else {
                BGSAnimationSystemUtils::InitializeActorInstant(loadingTaskA[ui]->QHeldActor(), true);
            }
            loadingTaskA[ui]->DecRefCount();
        }
    }
    return true;
}

bool Script::DumpFormListFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    BGSListForm *plist = nullptr;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &plist))
        return false;

    if (plist) {
        ConsoleLog::QInstance().PrintLine("FormList '%s' (%08X) contains %u forms and %u temp forms:", plist->GetFormEditorID(),
                                          plist->GetFormID(), plist->QSizeOfArray(), plist->QScriptAddedTempFormCount());
        plist->ForEachIDAndItemInList([](unsigned int auiID, TESForm *apForm) -> BSContainer::ForEachResult {
            char ptemp[260];
            memset(ptemp, 0, sizeof(ptemp));
            if (apForm)
                apForm->GetFormDetailedString(ptemp, sizeof(ptemp));
            else
                BSsprintf(ptemp, sizeof(ptemp), "<UNKNOWN TEMP FORM>");
            ConsoleLog::QInstance().PrintLine("-(%08X) : %s", auiID, ptemp);
            return BSContainer::Continue;
        });
    }
    return true;
}

bool Script::TraceAnimationEventsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset) {
    TESObjectREFR *pREFR = apRefObject->GetFormTypeAsChar() == 65 ? apRefObject : 0;
    if (pREFR) {
        ActorMediator::SetEventTraceActorID(pREFR->GetFormID());
        if (m_bSystemOutput)
            ConsoleLog::QInstance().PrintLine("Tracing animation events for %s (%08X)", pREFR->GetFormEditorID(), pREFR->GetFormID());
    }
    return true;
}

bool Script::DumpInputEnableLayers(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    BSTObjectArena<BSInputEnableManager::ActiveDisableLayerInfo, BSTObjectArenaScrapAlloc, 32> kactiveLayers;
    unsigned int uiforceEnabledInputUserFlags, uiforceEnabledOtherFlags;
    BSInputEnableManager::QInstance().GetAllActiveDisables(kactiveLayers, uiforceEnabledInputUserFlags, uiforceEnabledOtherFlags);

    ConsoleLog::QInstance().PrintLine("Force-enabled controls:");
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> kconvertedFlags;
    BSInputEnableManager::UserEventFlagsToStrings(uiforceEnabledInputUserFlags, true, kconvertedFlags);
    BSInputEnableManager::OtherEventFlagsToStrings(uiforceEnabledOtherFlags, true, kconvertedFlags);
    PrintStringArray("\t", "NONE", ", ", kconvertedFlags);

    ConsoleLog::QInstance().PrintLine("Layer-disabled controls:");
    if (kactiveLayers.QSize() > 0) {
        kactiveLayers.ForEach([&](const BSInputEnableManager::ActiveDisableLayerInfo &akCurLayer) -> BSContainer::ForEachResult {
            if (akCurLayer.sDebugName.QEmpty())
                ConsoleLog::QInstance().PrintLine("\tLayer %u: ", akCurLayer.uiLayerID);
            else
                ConsoleLog::QInstance().PrintLine("\tLayer %u - %s: ", akCurLayer.uiLayerID,
                                                  static_cast<const char *>(akCurLayer.sDebugName));
            kconvertedFlags.Clear(true);
            BSInputEnableManager::UserEventFlagsToStrings(akCurLayer.uiUserEventFlags, false, kconvertedFlags);
            BSInputEnableManager::OtherEventFlagsToStrings(akCurLayer.uiOtherEventFlags, false, kconvertedFlags);
            PrintStringArray("\t\t", "NONE", ", ", kconvertedFlags);
            return BSContainer::Continue;
        });
    }
    return true;
}

bool Script::ForceEnablePlayerControls(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    unsigned int uiuserFlags = 1;
    unsigned int uiotherFlags = 1;
    unsigned int fighting = 1;
    unsigned int cameraSwitch = 1;
    unsigned int looking = 1;
    unsigned int sneaking = 1;
    unsigned int menu = 1;
    unsigned int journalTabs = 1;
    unsigned int vats = 1;
    unsigned int favorites = 1;
    unsigned int running = 1;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &uiuserFlags,
        &fighting, &cameraSwitch, &looking, &sneaking, &menu, &uiotherFlags, &journalTabs, &vats, &favorites, &running))
        return false;
    unsigned int inputMask = 0;
    unsigned int secondaryMask = 0;
    if (uiuserFlags)
        inputMask |= 0x401;
    if (fighting)
        inputMask |= 0x40;
    if (looking)
        inputMask |= 2;
    if (sneaking)
        inputMask |= 0x80;
    if (menu)
        inputMask |= 0x100;
    if (cameraSwitch)
        secondaryMask |= 8;
    if (journalTabs)
        secondaryMask |= 1;
    if (uiotherFlags)
        secondaryMask |= 2;
    if (vats)
        secondaryMask |= 0x10;
    if (favorites)
        secondaryMask |= 0x20;
    if (running)
        secondaryMask |= 0x100;
    if (inputMask)
        BSInputEnableManager::QInstance().ForceUserEventEnabled(inputMask, true);
    if (secondaryMask)
        BSInputEnableManager::QInstance().ForceOtherEventEnabled(secondaryMask, true);
    return true;
}

bool Script::ResetForceEnabledPlayerControls(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                             ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    BSInputEnableManager::QInstance().ClearForcedState();
    return true;
}

bool Script::SpawnTemplatedObjectFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset) {
    return true;
}

bool Script::PassTime(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                      TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                      unsigned int &auiOffset) {
    int iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iValue))
        return false;
    if (iValue > 0)
        pPlayer->PassTime(iValue, false);
    return true;
}

bool Script::LinkLocations(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset) {
    void *pValue = 0;
    void *pValue2 = 0;
    void *pValue3 = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &pValue2,
        &pValue3))
        return false;
    if (pValue && pValue2 && pValue3)
        BGSLocation::AddLocationLink(*static_cast<const BGSLocation *>(pValue), *static_cast<const BGSLocation *>(pValue2),
            *static_cast<const BGSKeyword *>(pValue3));
    return true;
}

bool Script::ShowLinkedLocations(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    BGSLocation *ploc = nullptr;
    BGSKeyword *pkey = nullptr;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &ploc, &pkey))
        return false;

    if (ploc && pkey) {
        BSScrapArray<BGSLocation *> linkedA;
        BGSLocation::CollectLinkedLocations(*ploc, *pkey, linkedA);
        ConsoleLog::QInstance().PrintLine("%s (%08X) under %s:", ploc->GetFormEditorID(), ploc->GetFormID(), pkey->GetFormEditorID());
        if (!linkedA.QEmpty()) {
            linkedA.ForEach([](BGSLocation *apLoc) -> BSContainer::ForEachResult {
                ConsoleLog::QInstance().PrintLine("-%s (%08X)", apLoc->GetFormEditorID(), apLoc->GetFormID());
                return BSContainer::Continue;
            });
        } else {
            ConsoleLog::QInstance().PrintLine("NONE");
        }
    }
    return true;
}

bool Script::SetLinkedRef(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                          unsigned int &auiOffset) {
    void *pValue = 0;
    void *pValue2 = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue, &pValue2))
        return false;
    if (apRefObject)
        apRefObject->SetLinkedRef(static_cast<TESObjectREFR *>(pValue), static_cast<BGSKeyword *>(pValue2));
    return true;
}

bool Script::ResetContainer(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset) {
    unsigned int iall = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iall))
        return false;

    auto resetfunc = [](TESObjectREFR *apRef) -> BSContainer::ForEachResult {
        if (apRef) {
            apRef->ResetInventory(false);
            if (apRef->IsActor() && tes->IsCellLoaded(apRef->GetParentCell(), false))
                ModelLoader::QInstance().QueueReference(apRef, IO_TASK_PRIORITY_HIGH, false);
        }
        return BSContainer::Continue;
    };

    if (iall == 1) {
        tes->ForEachLoadedReference(resetfunc);
    } else if (apRefObject) {
        apRefObject->ResetInventory(false);
        if (apRefObject->IsActor() && tes->IsCellLoaded(apRefObject->GetParentCell(), false))
            ModelLoader::QInstance().QueueReference(apRefObject, IO_TASK_PRIORITY_HIGH, false);
    }
    return true;
}

bool Script::SetDebugScene(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset) {
    void *pValue = 0;
    ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue);
    return true;
}

namespace {

float ConvertFloat(const char *apText) {
    return static_cast<float>(atof(apText));
}

}  // namespace

bool Script::TestPathFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    return true;
}

bool Script::RefreshFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset) {
    return true;
}

bool Script::SetPersistLocFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    return true;
}

bool Script::SetLocRefTypeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    return true;
}

bool Script::ShowLocDataFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    return true;
}

bool Script::ReserveLocFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    return true;
}

bool Script::DismemberActor(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    char boneName[512] = {'\0'};
    unsigned int uisegment = 0;
    float foffset = 0.0f;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, boneName,
        &uisegment, &foffset))
        return true;
    return false;
}

bool Script::ToggleReferencePose(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleMTRFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    ConsoleLog::QInstance().PrintLine("Multi-threaded Rendering is OFF");
    return true;
}

bool Script::SetBookViewport(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
        &fFPBookViewportX1, &fFPBookViewportX2, &fFPBookViewportY1, &fFPBookViewportY2))
        return false;
    ConsoleLog::QInstance().PrintLine("Changed viewport values x1= %0.2f x2= %0.2f y1=%0.2f y2=%0.2f", fFPBookViewportX1,
        fFPBookViewportX2, fFPBookViewportY1, fFPBookViewportY2);
    bResizeBookViewportThisFrame = true;
    return true;
}

bool Script::SetBookOffset(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset) {
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &uiBookOffsetX,
        &uiBookOffsetY))
        return false;
    bSetBookOffsetOverride = true;
    ConsoleLog::QInstance().PrintLine("Changed Book offset values x=%u y=%u", uiBookOffsetX, uiBookOffsetY);
    return true;
}

bool Script::ToggleMTRDeferredLightsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                             ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    ConsoleLog::QInstance().PrintLine("Multi-threaded Deferred Lights Rendering is %s", "OFF");
    return true;
}

bool Script::TestLoadingMenuFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    return true;
}

bool Script::RecalcInstanceDataFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    return true;
}

bool Script::SetPyConsoleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    return true;
}

bool Script::SetLuaConsoleFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    return true;
}

bool Script::HasSharedPowerGridFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    void *pValue = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pValue)) {
        ConditionCheckParams kConditionCheckParams(apRefObject);
        return HasSharedPowerGridConditionFunction(kConditionCheckParams, pValue, 0, afReturnValue);
    }
    return true;
}

bool Script::SetHarvestedFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    int iargument = 0;
    bool bresult = false;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iargument)) {
        bresult = TESProduceForm::SetHarvested(apRefObject, iargument != 0);
        if (!bresult)
            ConsoleLog::QInstance().PrintLine("SetHarvested: %s (%08X) is not a Produce form", apRefObject->GetFormEditorID(),
                apRefObject->GetFormID());
    }
    return bresult;
}

bool Script::SpawnDupeFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    bool bresult = false;
    if (apRefObject) {
        TESBoundObject *pbaseobj = apRefObject->GetObjectReference();
        ExtraLeveledCreature *plevextra = static_cast<ExtraLeveledCreature *>(apRefObject->QExtra().GetExtraData(EXTRA_LEVELEDCREATURE));
        if (plevextra)
            pbaseobj = TESActorBaseData::CreateTemplateActorBase(plevextra->pOriginalBase, plevextra->pTemplateA);

        NiPoint3 origin, direction;
        pPlayer->GetEyeVector(origin, direction, true);
        origin += direction * 256.0f;

        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spplacedref(
            ScriptUtil::PlaceAtMeFunctionBase(pPlayer, pbaseobj, 1, origin, pPlayer->GetAngleOnReference(), 1.0f, false, false));
        if (spplacedref) {
            unsigned int iid = spplacedref->GetFormID();
            PutNumericIDInFloat(iid, afReturnValue);

            spplacedref->Set3D(nullptr, true);
            spplacedref->SetExtra(&apRefObject->QExtra());
            if (plevextra)
                spplacedref->QExtra().SetLeveledCreature(plevextra->pOriginalBase, plevextra->pTemplateA);

            if (apRefObject->MakeInventoryChanges()) {
                spplacedref->RemoveInventoryChanges();
                Actor *pactor = spplacedref->IsActor();
                apRefObject->ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
                    unsigned int uistack = 0;
                    arItem.ForEachStack([&](const BGSInventoryItem::Stack &arStack) -> BSContainer::ForEachResult {
                        BSTSmartPointer<ExtraDataList> spextra;
                        spextra = const_cast<ExtraDataList *>(&arStack.QExtra());
                        spplacedref->AddInventoryItem(arItem.QObject(), spextra, arStack.QCount(), nullptr, nullptr, nullptr);
                        if (arStack.IsEquipped() && pactor) {
                            BGSObjectInstance object(arItem.QObject(), nullptr);
                            ActorEquipManager::QInstance().EquipObject(pactor, object, uistack, 1, nullptr, false, false, true, false, false);
                        }
                        ++uistack;
                        return BSContainer::Continue;
                    });
                    return BSContainer::Continue;
                });
            }

            ModelLoader::QInstance().QueueReference(spplacedref, IO_TASK_PRIORITY_CRITICAL, false);
        }
        bresult = true;
    }
    return bresult;
}

bool Script::CombineLoadedObjectsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                          TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                          unsigned int &auiOffset) {
    return true;
}

bool Script::ShowCombinedObjectsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                         unsigned int &auiOffset) {
    return true;
}

bool Script::ShowMeshLODFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    return true;
}

bool Script::ForceKillSound(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset) {
    int iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iValue))
        return false;
    if (iValue == 0)
        BSAudioManager::QInstance().KillAll(false, 1000);
    else
        BSAudioManager::QInstance().NonForwardingRelease(iValue, true);
    return true;
}

bool Script::DisableDistanceReferencesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                               float &afReturnValue, unsigned int &auiOffset) {
    float fdistance = 1024.0f;
    if (!apRefObject || !ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fdistance))
        return false;

    tes->ForEachLoadedReference([&](TESObjectREFR *apRef) -> BSContainer::ForEachResult {
        if (apRef->GetDistanceSqFromReference(apRefObject, false, false, true) > fdistance * fdistance &&
            apRef->GetDistanceSqFromReference(pPlayer, false, false, true) > fdistance * fdistance) {
            if (apRef->Get3D() && apRef->GetObjectReference()->GetFormType() != LIGH_ID && !apRef->IsMarker())
                AddPendingDisabledReference(apRef, false);
        }
        return BSContainer::Continue;
    });
    return true;
}

bool Script::FireAssertFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    char assertText[512];
    assertText[0] = '\0';
    memset(&assertText[1], 0, 511);
    int ialsoCrash = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, assertText,
        &ialsoCrash)) {
        if (ialsoCrash) {
            int *pCrash = 0;
            *pCrash = 0;
        }
        return true;
    }
    return false;
}

bool Script::ForcePersistentFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    if (apRefObject) {
        if (apRefObject->QExtra().IsPromotedRefOwner(apRefObject)) {
            BGSDynamicPersistenceManager::QInstance().DemoteReference(apRefObject, apRefObject, false);
            ConsoleLog::QInstance().PrintLine("%s(%08X) is no longer forced to be persistent", apRefObject->GetFormEditorID(),
                apRefObject->GetFormID());
        } else {
            BGSDynamicPersistenceManager::QInstance().PromoteReference(apRefObject, apRefObject);
            ConsoleLog::QInstance().PrintLine("%s(%08X) is now forced to be persistent", apRefObject->GetFormEditorID(),
                apRefObject->GetFormID());
        }
    }
    return false;
}

bool Script::ChangeStanceFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    return false;
}

bool Script::BuildAnimationDataFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    return false;
}

bool Script::SetNumMTRJobsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    ConsoleLog::QInstance().PrintLine("Multi-threaded Rendering is disabled.");
    return true;
}

bool Script::SwitchSkeletonFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    int iValue = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iValue) &&
        apRefObject && (apRefObject->GetFormTypeAsChar() == 65 ? apRefObject : 0))
        static_cast<Actor *>(apRefObject)->SetHasChargenSkeleton(iValue < 0 || iValue > 0, true);
    return true;
}

bool Script::DumpPowerGridsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    if (!apRefObject || !Workshop::DumpPowerGrids(*apRefObject))
        ConsoleLog::QInstance().PrintLine("No Workshop or workshop item provided.");
    return true;
}

bool Script::CaptureNextFrameGPU(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    return true;
}

bool Script::RunMaterialsAnalysis(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    return true;
}

bool Script::CaptureMessages(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleRainOcclusion(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    return true;
}

bool Script::SetGpuMemoryPriority(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &aReturnValue,
                                  unsigned int &aOffset) {
    return true;
}

bool Script::ToggleRainSplashes(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    return true;
}

bool Script::CaptureMessage(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset) {
    return true;
}

bool Script::SetPresentThreshold(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &aReturnValue,
                                 unsigned int &aOffset) {
    int iValue = 0;
    if (ParseParameters(apParameters, apCompiledParams, aOffset, apRefObject, apContainer, apScript, apScriptLocals, &iValue)) {
        BSGraphics::gState.PresentImmediateThreshold = iValue;
        ConsoleLog::QInstance().PrintLine("Present threshold set to %u%%.", iValue);
        return true;
    }
    return false;
}

bool Script::SetPresentInterval(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &aReturnValue,
                                unsigned int &aOffset) {
    return false;
}

bool Script::CallStackTraceDepth(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    int iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iValue))
        return false;
    if (iValue == 0)
        ConsoleLog::QInstance().PrintLine("Stack trace depth: %u", BSCoreUtils::StackTrace::GetCaptureDepth());
    else
        BSCoreUtils::StackTrace::SetCaptureDepth(iValue);
    return true;
}

bool Script::MatlockCapture(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                            unsigned int &auiOffset) {
    return true;
}

bool Script::BNetLoginFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    return true;
}

bool Script::BNetLoginSSOFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    return true;
}

bool Script::BNetLogoutFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    return true;
}

bool Script::IsLoggedInFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    return true;
}

bool Script::BNetCreateAccountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    return true;
}

bool Script::BNetLinkAccountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    return true;
}

bool Script::BNetUnlinkAccountFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    return true;
}

bool Script::RequestOTPFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset) {
    return true;
}

bool Script::VerifyOTPFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    return true;
}

bool Script::GetLegalDocsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    return true;
}

bool Script::AcceptLegalDocFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    return true;
}

bool Script::SubscribeUGCFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                  TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                  unsigned int &auiOffset) {
    return true;
}

bool Script::UnsubscribeUGCFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                    unsigned int &auiOffset) {
    return true;
}

bool Script::GetSubscribedListFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    return true;
}

bool Script::FollowUGCFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
    return true;
}

bool Script::UnfollowUGCFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    return true;
}

bool Script::GetFollowedListFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    return true;
}

bool Script::GetUGCDetailsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                   unsigned int &auiOffset) {
    return true;
}

bool Script::DownloadUGCFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                 unsigned int &auiOffset) {
    return true;
}

bool Script::ToggleStaticObjectTessellation(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                            TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset) {
    return false;
}

void printNVHBAOSettingsToLog() {
    ConsoleLog::QInstance().PrintLine(" radius = %f ", NVHBAO::Params.Radius);
    ConsoleLog::QInstance().PrintLine(" bias = %f ", NVHBAO::Params.Bias);
    ConsoleLog::QInstance().PrintLine(" powerexponent = %f ", NVHBAO::Params.PowerExponent);
    ConsoleLog::QInstance().PrintLine(" DetailAO = %f ", NVHBAO::Params.DetailAO);
    ConsoleLog::QInstance().PrintLine(" CoarseAO = %f ", NVHBAO::Params.CoarseAO);
    ConsoleLog::QInstance().PrintLine(" ---------------- ");
    ConsoleLog::QInstance().PrintLine(" blurenable = %d ", static_cast<int>(NVHBAO::Params.Blur.Enable != 0));
    ConsoleLog::QInstance().PrintLine(" blurradius = %d ", NVHBAO::Params.Blur.Radius);
    ConsoleLog::QInstance().PrintLine(" blursharpness = %f ", NVHBAO::Params.Blur.Sharpness);
    ConsoleLog::QInstance().PrintLine(" blurp = %d ", static_cast<int>(NVHBAO::Params.Blur.SharpnessProfile.Enable != 0));
    ConsoleLog::QInstance().PrintLine(" blurpscale = %f ", NVHBAO::Params.Blur.SharpnessProfile.ForegroundSharpnessScale);
    ConsoleLog::QInstance().PrintLine(" blurpfvd = %f ", NVHBAO::Params.Blur.SharpnessProfile.ForegroundViewDepth);
    ConsoleLog::QInstance().PrintLine(" blurpbvd = %f ", NVHBAO::Params.Blur.SharpnessProfile.BackgroundViewDepth);
    ConsoleLog::QInstance().PrintLine(" ---------------- ");
    ConsoleLog::QInstance().PrintLine(" depthclamp = %d ", NVHBAO::Params.DepthClampMode);
    ConsoleLog::QInstance().PrintLine(" depththresh = %d ", static_cast<int>(NVHBAO::Params.DepthThreshold.Enable != 0));
    ConsoleLog::QInstance().PrintLine(" depthmax = %f ", NVHBAO::Params.DepthThreshold.MaxViewDepth);
    ConsoleLog::QInstance().PrintLine(" depthsharp = %f ", NVHBAO::Params.DepthThreshold.Sharpness);
    ConsoleLog::QInstance().PrintLine(" ---------------- ");
    ConsoleLog::QInstance().PrintLine(" backao = %d ", static_cast<int>(NVHBAO::Params.BackgroundAO.Enable != 0));
    ConsoleLog::QInstance().PrintLine(" backviewdepth = %f ", NVHBAO::Params.BackgroundAO.BackgroundViewDepth);
}

bool Script::ExportWorkshopPowerGrid(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    return false;
}

bool Script::EnterWorkshopMode(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    Workshop::StartWorkshopStatus result = Workshop::NO_NEARBY_WORKSHOP;
    TESObjectREFR *pworkshop = Workshop::StartNearbyWorkshop(result);
    switch (result) {
    case Workshop::OK:
        ConsoleLog::QInstance().PrintLine("Started Workshop mode on Workshop %s(%08x).", pworkshop->GetFormEditorID(),
            pworkshop->GetFormID());
        break;
    case Workshop::NO_NEARBY_WORKSHOP:
        ConsoleLog::QInstance().PrintLine("The player is currently not within the buildable area of any Workshop.");
        break;
    case Workshop::ALREADY_IN_WORKSHOP_MODE:
        ConsoleLog::QInstance().PrintLine("You are already in Workshop mode.");
        break;
    case Workshop::ACTIVATION_BLOCKED:
        ConsoleLog::QInstance().PrintLine("The nearest Workshop %s(%08x) is currently not available to the player.",
            pworkshop->GetFormEditorID(), pworkshop->GetFormID());
        break;
    }
    return true;
}

bool Script::GetBudgetCountsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    unsigned int uiValue = 0;
    unsigned int uiValue2 = 0;
    Workshop::GetLoadedCounts(uiValue, uiValue2);
    ConsoleLog::QInstance().PrintLine("Draws: %u Triangles: %u", uiValue, uiValue2);
    return true;
}

bool Script::ScrapAllFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    unsigned int uiValue = 0;
    unsigned int uiValue2 = 0;
    Workshop::ScrapAll(uiValue, uiValue2);
    ConsoleLog::QInstance().PrintLine("References Scrapped: %u Stored: %u.", uiValue, uiValue2);
    return true;
}

bool Script::CalculateWorkshopBudgetFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                             ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    unsigned int uiValue = 0;
    unsigned int uiValue2 = 0;
    Workshop::GetLoadedCounts(uiValue, uiValue2);
    unsigned int uiValue3 = 0;
    unsigned int uiValue4 = 0;
    Workshop::ScrapAll(uiValue3, uiValue4);
    TaskQueueInterface::GetInstance()->QueueGetWorkshopBudgetCounts(uiValue, uiValue2, uiValue3, uiValue4);
    return true;
}

bool Script::ProcessValidDismemberments(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                        TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                        unsigned int &auiOffset) {
    if (apRefObject && (apRefObject->GetFormTypeAsChar() == 65 ? apRefObject : 0))
        BSDismember::CalculateValidDismembermentLocations(static_cast<Actor *>(apRefObject), true);
    return true;
}

bool Script::ToggleSegmentVisibility(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    unsigned int segment = 0xFFFF00;
    unsigned int subsegment = 0xFF;
    if (apRefObject && apRefObject->IsActor() &&
        ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &segment,
                        &subsegment)) {
        BSVisit::TraverseScenegraphGeometries(apRefObject->Get3D(false), [&](BSGeometry *apGeometry) -> BSVisit::BSVisitControl {
            BSGeometrySegmentData *psegments = apGeometry->GetSegmentData();
            if (psegments) {
                if (psegments->GetSegmentEnabled(segment, subsegment))
                    psegments->DisableSegment(segment, subsegment, false);
                else
                    psegments->EnableSegment(segment, subsegment, false);
            }
            return BSVisit::Continue;
        });
    }
    return true;
}

bool Script::DisplayPlayerIDs(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                              TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                              unsigned int &auiOffset) {
    ConsoleLog::QInstance().PrintLine("All Player IDs / Names:");
    pSaveLoadManager->FillPlayerIDNameMap();
    pSaveLoadManager->ForEachPlayerIDandName([](unsigned __int64 aID, const BSFixedString &arName) -> BSContainer::ForEachResult {
        ConsoleLog::QInstance().PrintLine("%08X%08X - '%s'", static_cast<unsigned int>(aID >> 32), static_cast<unsigned int>(aID),
                                          static_cast<const char *>(arName));
        return BSContainer::Continue;
    });
    return true;
}

bool Script::SetDisplayPlayerID(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    char *s[2];
    char pstring[512];
    pstring[0] = '\0';
    if (apParameters) {
        bool b = ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, pstring);
        if (!b)
            return false;
    }
    s[0] = 0;
    unsigned int uiValue = BSstrtoul(pstring, s, 16);
    pSaveLoadManager->ChangeDisplayPlayerID(uiValue & 0xFFFFFFFF);
    if (uiValue) {
        BSFixedString name;
        pSaveLoadManager->GetDisplayPlayerName(uiValue & 0xFFFFFFFF, name);
        const char *pend = name.QString();
        ConsoleLog::QInstance().PrintLine("SaveGame list filtered for player ID %08X ('%s')", uiValue & 0xFFFFFFFF, pend);
    } else {
        ConsoleLog::QInstance().PrintLine("SaveGame list displaying ALL.");
    }
    return true;
}

bool Script::ToggleLookAtDebugFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                       unsigned int &auiOffset) {
    return true;
}

bool Script::SetESRAMSetup(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                           TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                           unsigned int &auiOffset) {
    ConsoleLog::QInstance().PrintLine("This command is only available when ESRAM is activated.");
    return true;
}

bool Script::ToggleESRAM(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                         TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                         unsigned int &auiOffset) {
    ConsoleLog::QInstance().PrintLine("This command is only available when ESRAM is activated.");
    return true;
}

bool Script::StoreInWorkshopFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    afReturnValue = 0.0f;
    const TESForm *pform = 0;
    unsigned int count = 1;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pform, &count))
        return false;
    if (apRefObject && Workshop::IsWorkshopActi(*apRefObject) && pform) {
        if (!Workshop::GetRecipe(pform->GetFormID())) {
            ConsoleLog::QInstance().PrintLine("%08x(%s) has no recipe; cannot be stored.", pform->GetFormID(),
                const_cast<TESForm *>(pform)->GetFormEditorID());
            return false;
        }
        Workshop::AddStoredItem(apRefObject, pform, count);
        unsigned int workshopID = apRefObject->GetFormID();
        ConsoleLog::QInstance().PrintLine("%08x(%s) x %u stored in Workshop %08x(%s).", pform->GetFormID(),
            const_cast<TESForm *>(pform)->GetFormEditorID(), count, workshopID, apRefObject->GetFormEditorID());
        return true;
    }
    ConsoleLog::QInstance().PrintLine("StoreInWorkshop not provided a valid parameters.");
    return false;
}

bool Script::ExportInstanceNamingRulesFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                               TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                               ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    BGSInstanceNamingRules::Export();
    return true;
}

bool Script::GetOrbisModInfoFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset) {
    return true;
}
