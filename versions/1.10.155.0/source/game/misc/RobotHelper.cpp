#include <windows.h>
#include "bscore/bsassert.h"
#include "bscore/bscoremessage.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstevent.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bsdiag/memoryblockwriter.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/interfacestrings.h"
#include "bsmenu/ui.h"
#include "bspathfinding/bspatheventmanager.h"
#include "bssystem/bssystemdir.h"
#include "bssystemmonitor/bsperfbudgetmanager.h"
#include "game/ai/aiprocess.h"
#include "game/ai/bgsplayerevents.h"
#include "game/ai/movement/movementcontrollernpc.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/misc/bsgamecomment.h"
#include "game/misc/main.h"
#include "game/misc/robothelper.h"
#include "game/misc/robothelper.local.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/fileio/tes.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace { extern TACToRobotMessenger T2RMessenger; }
namespace TACEvents { void RegisterForEvent(BSTEventSink<TACEvent> *); }
namespace TACEvents { void UnregisterForEvent(BSTEventSink<TACEvent> *); }
#undef BS_FILE
#define BS_FILE "Misc\\RobotHelper.cpp"
namespace RobotMemoryPath { void SetPathTestStart(); void SetPlayerGoal(); WaitForMainMenu &QWaitForMainMenu(); void StartQuitEvent(); void SetupAutomatedTestConstants(); void SetupHitchTracking(); void SetupGraphicsTest(); void SetupMemoryLeakTest(); void SetupNavmeshTest(); bool IsPositionSame(const NiPoint3 &aLastPosition, const NiPoint3 &aCurrPosition); }
namespace BSBuildInfo { const char *GetVersionNumber(); }
namespace TACEvents { void RegisterForEvent(BSTEventSink<TACEvents::TACEvent> *apSink); }
namespace TACEvents { void UnregisterForEvent(BSTEventSink<TACEvents::TACEvent> *apSink); }
namespace BCEvents { void RegisterForEvent(BSTEventSink<BCEvents::BetaCommentEvent> *apSink); }
namespace BCEvents { void UnregisterForEvent(BSTEventSink<BCEvents::BetaCommentEvent> *apSink); }
namespace Rumble { void SetRumble(bool abRumble); }
extern NiPointer<PlayerCharacter> pPlayer;
namespace BSGraphics { extern BSGraphics::Renderer gRenderer; }
namespace BGSMessageHandler { void Output(const char *pbuffer, const char *apFileName, ...); }
namespace { 
const char cHitchTrackingName[512] = "HitchCatcher";
const char cGraphicsTestName[512] = "GraphicsTest";
const char cMemoryLeakTestName[512] = "MemoryLeakTest";
const char cNavmeshTestName[512] = "NavmeshTest";
bool bRunningHitchTracking = false;
bool bRunningGraphicsTest = false;
char pHitchOutputFile[260];
char pGTOutputFile[260];
unsigned int uiConsecutiveHitches = 0;
}
namespace RobotMemoryPath { 
const unsigned int PlayerPathEvent::uiMaxNumberOfFails = 3;
PlayerAtCell PACMessenger;
PlayerPathEvent PPEMessenger;
PlayerFinishedPath PFPMessenger;
}

namespace {

SettingT<INISettingCollection> sGraphicsTestDir("sGraphicsTestDir:General", "GraphicsTest");

SettingT<INISettingCollection> sHitchTrackingDir("sHitchTrackingDir:General", "HitchCatcher");

SettingT<INISettingCollection> fMinHitchTime("fMinHitchTime:General", 1e+02f);

SettingT<INISettingCollection> fMinCategoryTime("fMinCategoryTime:General", 0.5f);

CategoryTimingFunctor::CategoryTimingFunctor() : fRendererEndTime(0.0f) {}

CategoryTimingFunctor::~CategoryTimingFunctor() {}

float CategoryTimingFunctor::QRendererEndTime() {
    return fRendererEndTime;
}

BSContainer::ForEachResult CategoryTimingFunctor::operator()(const BSPerfBudget::FrameInfo &arInfo, unsigned int uiFrameCount,
                                                           unsigned int auiFrame) {
    return BSContainer::Continue;
}

BSContainer::ForEachResult CategoryTimingFunctor::operator()(const BSPerfBudget::ThreadInfo &arInfo) {
    return BSContainer::Continue;
}

BSContainer::ForEachResult CategoryTimingFunctor::operator()(const BSPerfBudget::CatInfo &arInfo, unsigned int auiDepth) {
    if (bRunningHitchTracking && uiConsecutiveHitches && arInfo.QTime() > fMinCategoryTime.Float())
        BGSMessageHandler::Output(pHitchOutputFile, "%s\t%.2f\t\r\n", arInfo.QName(), arInfo.QTime());
    if (bRunningGraphicsTest && BSstricmp(arInfo.QName(), "Swap") == 0)
        fRendererEndTime = arInfo.QTime();
    return BSContainer::Continue;
}

BSEventNotifyControl CategoryTimingFunctor::ProcessEvent(const BSPerfBudget::FrameCaptured &arFrameCaptured,
                                                         BSTEventSource<BSPerfBudget::FrameCaptured> *apTEventSource) {
    return Continue;
}

FrameDataCapture::FrameDataCapture() : uiFramesCaptured(0), uiMinTriCount(0xffffffff), uiMaxTriCount(0), uiMinDrawCalls(0xffffffff), uiMaxDrawCalls(0), fTotalTime(0.0f), bHasHitched(false) {
    pMaxDrawLocation[0] = 0;
    pMinDrawLocation[0] = 0;
    pMaxTriLocation[0] = 0;
    pMinTriLocation[0] = 0;
}

void FrameDataCapture::StartFrameDataCapture() {
    pMaxDrawLocation[0] = 0;
    pMinDrawLocation[0] = 0;
    pMaxTriLocation[0] = 0;
    pMinTriLocation[0] = 0;
    uiConsecutiveHitches = 0;
    uiFramesCaptured = 0;
    uiMinTriCount = 0xffffffff;
    uiMaxTriCount = 0;
    uiMinDrawCalls = 0xffffffff;
    uiMaxDrawCalls = 0;
    fTotalTime = 0.0f;
    BSPerfBudget::QueueEnable(true);
    BSPerfBudget::RegisterSink(BSPerfBudget::TYPE_CPU, this);
}

void FrameDataCapture::EndFrameDataCapture() {
    BSPerfBudget::UnregisterSink(BSPerfBudget::TYPE_CPU, this);
    BSPerfBudget::QueueEnable(false);
}

float FrameDataCapture::GetAverage() { return uiFramesCaptured && fTotalTime > 0.0f ? uiFramesCaptured / fTotalTime : 0.0f; }

const char *FrameDataCapture::QMinPoly() { return pMinTriLocation; }

const char *FrameDataCapture::QMaxPoly() { return pMaxTriLocation; }

const char *FrameDataCapture::QMinDraw() { return pMinDrawLocation; }

const char *FrameDataCapture::QMaxDraw() { return pMaxDrawLocation; }

BSEventNotifyControl FrameDataCapture::ProcessEvent(const BSPerfBudget::FrameCaptured &arEvt, BSTEventSource<BSPerfBudget::FrameCaptured> *) {
    if (arEvt.QFrameTimeMS() > 0.0f) {
        float fframe = BSMAX(arEvt.QFrameTimeMS() * 0.001f, 1.0f / 60.0f);
        float fFPS = 1000.0f / arEvt.QFrameTimeMS();
        ++uiFramesCaptured;
        fTotalTime += fframe;
        if (pPlayer && pPlayer->GetParentCell()) {
            char pworldLocationXY[32] = "";
            char pworldLocation[260] = "";
            BSsprintf(pworldLocationXY, sizeof(pworldLocationXY), "(%d, %d)", pPlayer->GetParentCell()->GetDataX(), pPlayer->GetParentCell()->GetDataY());
            BSsprintf(pworldLocation, sizeof(pworldLocation), "%s: %s", pPlayer->GetParentCell()->GetFormEditorID(), pworldLocationXY);
            BSPerfBudget::ProcessData(BSPerfBudget::TYPE_CPU, CatTimesFunctor, true);
            if (bRunningHitchTracking) {
                if (arEvt.QFrameTimeMS() >= fMinHitchTime.Float()) {
                    if (uiConsecutiveHitches == 0) {
                        if (!bHasHitched) {
                            char pversionDir[260];
                            BSsprintf(pversionDir, sizeof(pversionDir), "%s\\%s", sHitchTrackingDir.String(), BSBuildInfo::GetVersionNumber());
                            BSSystemDir::MakeDir(sHitchTrackingDir.String());
                            BSSystemDir::MakeDir(pversionDir);
                            bHasHitched = true;
                        }
                        SYSTEMTIME theTime;
                        GetLocalTime(&theTime);
                        BSsprintf(pHitchOutputFile, sizeof(pHitchOutputFile), "%s\\%s\\%s Hitch (%02huh %02hum %02hus %02hums).xls", sHitchTrackingDir.String(), BSBuildInfo::GetVersionNumber(),
                            pPlayer->GetParentCell()->GetFormEditorID(), theTime.wHour, theTime.wMinute, theTime.wSecond, theTime.wMilliseconds);
                    }
                    ++uiConsecutiveHitches;
                    BGSMessageHandler::Output(pHitchOutputFile, "\r\n%.2f ms frame in %s.\t\r\n", arEvt.QFrameTimeMS(), pworldLocation);
                    BGSMessageHandler::Output(pHitchOutputFile, "Category\tTime\t\r\n");
                } else if (uiConsecutiveHitches) {
                    if (uiConsecutiveHitches > 1)
                        BGSMessageHandler::Output(pHitchOutputFile, "\r\nHitched for %u consecutive frames.\t\r\n", uiConsecutiveHitches);
                    uiConsecutiveHitches = 0;
                }
            }
            if (bRunningGraphicsTest) {
                BSGraphics::RenderStatsEntry *ptotalData = BSGraphics::gRenderer.GetRenderStatsTotal();
                BGSMessageHandler::Output(pGTOutputFile, "%s\t%u\t%u\t%.2f\t%.2f\t\r\n", pworldLocation, ptotalData->uiTriangleCount, ptotalData->uiDrawCount, fFPS, CatTimesFunctor.QRendererEndTime());
                BSsprintf(pworldLocationXY, sizeof(pworldLocationXY), "(%d, %d)", pPlayer->GetParentCell()->GetDataX(), pPlayer->GetParentCell()->GetDataY());
                if (ptotalData->uiTriangleCount) {
                    uiMinTriCount = BSMIN(ptotalData->uiTriangleCount, uiMinTriCount);
                    BSsprintf(pMinTriLocation, sizeof(pMinTriLocation), "%s: %u", pworldLocationXY, uiMinTriCount);
                }
                uiMaxTriCount = BSMAX(ptotalData->uiTriangleCount, uiMaxTriCount);
                BSsprintf(pMaxTriLocation, sizeof(pMaxTriLocation), "%s: %u", pworldLocationXY, uiMaxTriCount);
                if (ptotalData->uiDrawCount) {
                    uiMinDrawCalls = BSMIN(ptotalData->uiDrawCount, uiMinDrawCalls);
                    BSsprintf(pMinDrawLocation, sizeof(pMinDrawLocation), "%s: %u", pworldLocationXY, uiMinDrawCalls);
                }
                uiMaxDrawCalls = BSMAX(ptotalData->uiDrawCount, uiMaxDrawCalls);
                BSsprintf(pMaxDrawLocation, sizeof(pMaxDrawLocation), "%s: %u", pworldLocationXY, uiMaxDrawCalls);
            }
        }
    }
    return Continue;
}

void SendNotificationString(const char *apBuffer) {}

void EndTest() {
    Sleep(500);
}

BSEventNotifyControl TACToRobotMessenger::ProcessEvent(const TACEvents::TACEvent &arEvt, BSTEventSource<TACEvents::TACEvent> *) {
    if (arEvt.QType() == TACEvents::TET_COMPLETED)
        appMain->QuitGame();
    return Continue;
}

TACToRobotMessenger T2RMessenger;

BSGameComment::BetaCommentToFileMsgr BC2FMsgr;

}  // namespace

namespace RobotHelper {

void InitSDM() {
    TACEvents::RegisterForEvent(&T2RMessenger);
}

void KillSDM() {
    TACEvents::UnregisterForEvent(&T2RMessenger);
}

}  // namespace RobotHelper

namespace RobotMemoryPath {

BSEventNotifyControl WaitForMainMenu::ProcessEvent(const MenuOpenCloseEvent &arEvt, BSTEventSource<MenuOpenCloseEvent> *apSrc) {
    if (UI::QInstance().GetMenuOpen(InterfaceStrings::QMainMenu())) {
        if (BSstrcmp(cHitchTrackingName, cTestName) == 0)
            SetupHitchTracking();
        else if (BSstrcmp(cGraphicsTestName, cTestName) == 0)
            SetupGraphicsTest();
        else if (BSstrcmp(cMemoryLeakTestName, cTestName) == 0)
            SetupMemoryLeakTest();
        else if (BSstrcmp(cNavmeshTestName, cTestName) == 0)
            SetupNavmeshTest();
        else
            BSCoreMessage::Assert(BS_FILE, 452, "No test provided");
        SetPathTestStart();
        pPlayer->CenterOnCell(cCOCLocation, nullptr);
        apSrc->UnregisterSink(this);
    }
    return Continue;
}

BSEventNotifyControl PlayerAtCell::ProcessEvent(const PositionPlayerEvent &arEvt, BSTEventSource<PositionPlayerEvent> *apSrc) {
    if (arEvt.QType() == PositionPlayerEvent::POST_POSITION_PLAYER) {
        pPlayer->QMovementControllerNPC()->SetAIDriven();
        SetPlayerGoal();
        apSrc->UnregisterSink(this);
    }
    return Continue;
}

PlayerPathEvent::PlayerPathEvent() : LastPosition(0.0f, 0.0f, 0.0f), uiEventID(0), uiNumberOfFailsFromCurrPosition(0), pLastCell(nullptr), bCommentOnPathFailures(false), bLastDitchWarp(false) {}

void PlayerPathEvent::SetPathID(unsigned int auiEvent) {
    uiEventID = auiEvent;
}

void PlayerPathEvent::SetBetaComments(bool abB) {
    bCommentOnPathFailures = abB;
}

bool PlayerPathEvent::QBetaComments() {
    return bCommentOnPathFailures;
}

BSEventNotifyControl PlayerPathEvent::ProcessEvent(const BSPathEvent &arEvt, BSTEventSource<BSPathEvent> *apSrc) {
    if (arEvt.iEventId == uiEventID) {
        if (arEvt.bResult) {
            apSrc->UnregisterSink(this);
            StartQuitEvent();
        } else {
            TESObjectCELL *pcurrCell = pPlayer->GetParentCell();
            const NiPoint3 &currPos = pPlayer->GetLocationOnReference();
            if (pLastCell == pcurrCell && IsPositionSame(LastPosition, currPos))
                ++uiNumberOfFailsFromCurrPosition;
            else {
                bLastDitchWarp = false;
                uiNumberOfFailsFromCurrPosition = 0;
            }
            pLastCell = pcurrCell;
            LastPosition = currPos;
            if (bCommentOnPathFailures && !bLastDitchWarp && uiNumberOfFailsFromCurrPosition == 0) {
                BSString comment("This BetaComment was generated by the Robot Navmesh Test");
                NiPoint3 cameraPos = pPlayer->GetLocationOnReference();
                NiPoint3 cameraRot = NiPoint3::ZERO;
                if (Main::WorldRootCamera()) {
                    cameraPos = Main::WorldRootCamera()->GetWorldTranslate();
                    NiMatrix3 kmat = Main::WorldRootCamera()->GetParent()->GetWorldRotate();
                    kmat.ToEulerAnglesXYZ(cameraRot.x, cameraRot.y, cameraRot.z);
                }
                TESObjectCELL::SaveBetaCommentData(pPlayer, cameraPos, cameraRot, comment);
            }
            apSrc->UnregisterSink(this);
            if (uiNumberOfFailsFromCurrPosition < uiMaxNumberOfFails)
                SetPlayerGoal();
            else if (!bLastDitchWarp) {
                LastPosition.x += 100.0f;
                LastPosition.y += 100.0f;
                pPlayer->WarpTo(LastPosition, pPlayer->GetAngleOnReference().z, 0.0f, pLastCell, pPlayer->GetWorldSpace(), false, false, false);
                pPlayer->MoveToSafePoint(true);
                SetPlayerGoal();
                bLastDitchWarp = true;
                pLastCell = pPlayer->GetParentCell();
                LastPosition = pPlayer->GetLocationOnReference();
            } else {
                BSCoreMessage::Warning(WARN_DEFAULT, "StartAIControlledRobotTest:  Test failed.  Player became stuck and we couldn't find a place to warp them.");
                EndTest();
            }
        }
    }
    return Continue;
}

BSEventNotifyControl PlayerFinishedPath::ProcessEvent(const MenuOpenCloseEvent &arEvt, BSTEventSource<MenuOpenCloseEvent> *apSrc) {
    if (arEvt.QMenuName() == InterfaceStrings::QMainMenu()) {
        if (BSstrcmp(cHitchTrackingName, QWaitForMainMenu().cTestName) == 0)
            FrameDataCapture::QInstance().EndFrameDataCapture();
        else if (BSstrcmp(cGraphicsTestName, QWaitForMainMenu().cTestName) == 0) {
            FrameDataCapture::QInstance().EndFrameDataCapture();
            BGSMessageHandler::Output(pGTOutputFile, "\r\nMax Draw Calls\tMin Draw Calls\tMax Triangles\t%Min Triangles\tAvg FPS\r\n");
            BGSMessageHandler::Output(pGTOutputFile, "%s\t%s\t%s\t%s\t%.2f\t\r\n", FrameDataCapture::QInstance().QMaxDraw(), FrameDataCapture::QInstance().QMinDraw(), FrameDataCapture::QInstance().QMaxPoly(),
                FrameDataCapture::QInstance().QMinPoly(), FrameDataCapture::QInstance().GetAverage());
            BGSMessageHandler::Output(pGTOutputFile, "\r\nVersion - %s\r\n", BSBuildInfo::GetVersionNumber());
        } else if (BSstrcmp(cMemoryLeakTestName, QWaitForMainMenu().cTestName) == 0) {
            MemoryManager::Instance().GetContextTracker().SetCheckPoint(2, MC_TOTAL);
            MemoryBlockWriterEventSink::QInstance().WalkAndWrite("RobotPathTest", true, MC_TOTAL, 1, 1);
        }
        apSrc->UnregisterSink(this);
        BSCoreMessage::Warning(WARN_DEFAULT, "StartAIControlledRobotTest:  Test passed.");
        EndTest();
    }
    return Continue;
}

void SetPathTestStart() {
    pPlayer->GetCurrentAIProcess()->SetIgnoringCombat(true);
    pPlayer->BSTEventSource<PositionPlayerEvent>::RegisterSink(&PACMessenger);
}

void SetPlayerGoal() {
    TESForm *pform = TESForm::GetFormByEditorID(QWaitForMainMenu().cPathToRef);
    TESObjectREFR *pref = pform ? pform->IsReference() : nullptr;
    if (pref) {
        BSTSmartPointer<PathingRequest> sprequest(new PathingRequest);
        pPlayer->BuildRequest(sprequest, pref->GetLocationOnReference(), pref->GetParentCell(), pref->GetWorldSpace(), -1.0f, nullptr, false);
        BSTSmartPointer<IMovementParameters> spparameters;
        pPlayer->MakeMovementParametersRun(spparameters);
        sprequest->SetDefaultParameters(spparameters);
        PPEMessenger.SetPathID(BSPathEventManager::QInstance().AddRequest(sprequest.GetPtr()));
        pPlayer->SetPathfindingGoal(sprequest);
        BSPathEventManager::QInstance().RegisterSink(&PPEMessenger);
    } else {
        if (PPEMessenger.QBetaComments())
            BCEvents::UnregisterForEvent(&BC2FMsgr);
        BSCoreMessage::Warning(WARN_DEFAULT, "StartAIControlledRobotTest:  Test failed.  Invalid ending reference.  Check 2nd paramter passed to StartAIControlledRobotTest.");
        EndTest();
    }
}

WaitForMainMenu &QWaitForMainMenu() {
    static WaitForMainMenu WFMMMessenger;
    return WFMMMessenger;
}

void StartQuitEvent() {
    UI::QInstance().BSTEventSource<MenuOpenCloseEvent>::RegisterSink(&PFPMessenger);
    appMain->ResetGame();
}

void SetupAutomatedTestConstants() {
    Rumble::SetRumble(false);
    PlayerCharacter::SetGodMode(true);
    ProcessLists::QInstance().bRunDetection = false;
}

void SetupHitchTracking() {
    bRunningHitchTracking = true;
    SetupAutomatedTestConstants();
    FrameDataCapture::QInstance().StartFrameDataCapture();
}

void SetupGraphicsTest() {
    bRunningGraphicsTest = true;
    SetupAutomatedTestConstants();
    SYSTEMTIME theTime;
    GetLocalTime(&theTime);
    BSsprintf(pGTOutputFile, sizeof(pGTOutputFile), "%s\\%s\\%s_to_%s(%02hu-%02hu-%02hu-%02hu).xls", sGraphicsTestDir.String(), BSBuildInfo::GetVersionNumber(), QWaitForMainMenu().cCOCLocation,
        QWaitForMainMenu().cPathToRef, theTime.wMonth, theTime.wDay, theTime.wHour, theTime.wMinute);
    char pversionDir[260];
    BSsprintf(pversionDir, sizeof(pversionDir), "%s\\%s", sGraphicsTestDir.String(), BSBuildInfo::GetVersionNumber());
    BSSystemDir::MakeDir(sGraphicsTestDir.String());
    BSSystemDir::MakeDir(pversionDir);
    BGSMessageHandler::Output(pGTOutputFile, "Player Position\tTotal Polygons\tTotal Draw Calls\tFPS\tRenderer::End() Time\t\r\n");
    FrameDataCapture::QInstance().StartFrameDataCapture();
}

void SetupMemoryLeakTest() {
    SetupAutomatedTestConstants();
    MemoryManager::Instance().GetContextTracker().SetCheckPoint(1, MC_TOTAL);
}

void SetupNavmeshTest() {
    SetupAutomatedTestConstants();
    PPEMessenger.SetBetaComments(true);
    BCEvents::RegisterForEvent(&BC2FMsgr);
}

bool IsPositionSame(const NiPoint3 &aLastPosition, const NiPoint3 &aCurrPosition) {
    return fabs(aLastPosition.x - aCurrPosition.x) <= 50.0f && fabs(aLastPosition.y - aCurrPosition.y) <= 50.0f && fabs(aLastPosition.z - aCurrPosition.z) <= 50.0f;
}

}  // namespace RobotMemoryPath
