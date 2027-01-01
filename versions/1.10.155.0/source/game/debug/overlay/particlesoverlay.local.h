#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstpoint2.h"
#include "bsmain/bsavobjectevent.h"
#include "bsmain/bsmasterparticlesystem.h"
#include "bsmain/setting.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/widgettabgroup.h"
#include "game/debug/overlay/xdpagesetting.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSGUIOverlay;
class IBSTextWidget;

class ParticleRowBase {
public:
    struct ColumnData {
        unsigned int uiWidth;
        const char *pName;
    };
    static const unsigned int uiPARTICLESCOLOR;
    static const unsigned int uiNOPARTICLESCOLOR;
    ParticleRowBase();
    virtual ~ParticleRowBase();
    virtual void Update(bool abSelected, NiAVObject *apParticle, int aiIndex);
    void ShowHide(bool abTF);
protected:
    void RemoveAll(BSGUIOverlay &, WidgetTabGroup::Tab &);
    BSTArray<IBSTextWidget *> pWidgetA;
};

class ParticleRow : public ParticleRowBase {
public:
    enum PARTICLE_COLUMN {
        PC_INDEX,
        PC_NAME,
        PC_PARENT,
        PC_LOD,
        PC_COUNT,
    };
    static ParticleRowBase::ColumnData ColumnA[4];
    ParticleRow(BSGUIOverlay &, WidgetTabGroup::Tab &, BSGUIWidget::Info &);
    virtual void Update(bool abSelected, NiAVObject *apParticle, int aiIndex);
protected:
    void SetIndex(int, bool);
    void SetName(NiAVObject *);
    void SetLod(NiAVObject *);
    static void GetBaseName(const char *, char *, unsigned int);
};

class MPSParticleRow : public ParticleRowBase {
public:
    enum MPSPARTICLE_COLUMN {
        MPC_INDEX,
        MPC_NAME,
        MPC_EMITTER,
        MPC_NUMBER,
        MPC_COUNT,
    };
    static ParticleRowBase::ColumnData ColumnA[4];
    MPSParticleRow(BSGUIOverlay &, WidgetTabGroup::Tab &, BSGUIWidget::Info &);
    virtual void Update(bool, NiAVObject *, int);
protected:
    void SetIndex(int, bool);
    void SetName(NiAVObject *apParticle);
    void SetEmitter(BSMasterParticleSystem::DebugInfo &);
    void SetNumber(BSMasterParticleSystem::DebugInfo &);
};

class ParticlesTabBase : public WidgetTabGroup::Tab {
public:
    static const unsigned int uiHEADERCOLOR;
    static const unsigned int uiBUTTONCOUNT;
    static const int iPARTICLESPERPAGE;
    static const int iMINFRAMEOFFSET;
    ParticlesTabBase(BSGUIOverlay &, BSGUIWidget::Info &, const char *);
    virtual ~ParticlesTabBase();
    unsigned int QParticleCount() const;
    void SetDisplayed();
    virtual void Update(bool abCurrent);
    void AddParticle(NiAVObject *apObject, bool abCurrent);
    virtual bool ProcessInput(BasicOverlay *apOverlay, const BSFixedString &arEvent);
protected:
    bool AdjustSelection(BSGUIOverlay &arOverlay, int aiAdjust);
    static void BarButtonCallback(const IBSButtonBar::PressResult &arResult);
    bool TryParticleClick(BasicOverlay *apOverlay);
private:
    static const char *pButtonNameA[5];
    void CalcStartIndex();
    void ClampSelection();
protected:
    const char *pName;
    BSTArray<ParticleRowBase *> ParticleRowA;
    BSTArray<IBSButtonBar::ButtonDefinition> BarButtonA;
    BSTArray<NiPointer<NiAVObject> > ParticleA;
    IBSButtonBar *pButtonBar;
    unsigned int uiParticleSpecY;
    int iStartIndex;
    int iSelection;
    BSTPoint2<unsigned int> ListPos;
    BSTPoint2<unsigned int> ListSize;
    bool bDisplayed;
};

class ParticlesTab : public ParticlesTabBase {
public:
    ParticlesTab(BSGUIOverlay &, BSGUIWidget::Info &);
};

class MPSTab : public ParticlesTabBase {
public:
    MPSTab(BSGUIOverlay &, BSGUIWidget::Info &);
};

class ParticlesOverlay : public BasicOverlay, public BSTEventSink<BSAVObjectEvent> {
public:
    enum TABID {
        T_PARTICLES,
        T_MPS,
        T_COUNT,
    };
    ParticlesOverlay();
    virtual ~ParticlesOverlay();
    virtual void Update();
    static const BSFixedString NameS;
    static SettingT<DPageSettingCollection> iStartPosX;
    static SettingT<DPageSettingCollection> iStartPosY;
    static SettingT<DPageSettingCollection> bMinimizedINI;
    ParticlesTab *QCurrentTab() const;
    ParticlesTab *QTab(TABID aeTab) const;
    TABID QCurrentTabIndex() const;
    void ToggleShowInactive();
    bool QShowInactive() const;
protected:
    static BasicOverlay::CInfo CreateInfo;
    static const unsigned int uiREGWIDTH;
    static const unsigned int uiREGHEIGHT;
    static const unsigned int uiLEFTX;
    static SettingT<DPageSettingCollection> uiCurrentTab;
    static SettingT<DPageSettingCollection> uiMaxParticles;
    static SettingT<DPageSettingCollection> bShowInactive;
    virtual BSEventNotifyControl ProcessEvent(const BSAVObjectEvent &arEvent, BSTEventSource<BSAVObjectEvent> *apSrc);
    virtual void DoSetPosition();
    virtual void ProcessInput(const BSFixedString &arEvent);
    virtual void ShowHide();
    virtual void CalcDimensions(BSTPoint2<unsigned int> &arSize);
    virtual void SetCurrentTab(unsigned int auiIndex);
    void SetParticleCount(unsigned int, unsigned int);
private:
    static const char *pTabNameA[2];
protected:
    IBSTextWidget *pParticles;
    WidgetTabGroup *pTabGroup;
};
