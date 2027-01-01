#include "f4_common.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#include <float.h>
#include <intrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "Setting.h"

// @f4 0x141250d60
// ThirdPersonState::Begin   thirdpersonstate.cpp:175
namespace f4m_141250d70 {
class NiPoint2
{
public:
    NiPoint2() {}
    NiPoint2(float afX, float afY) : x(afX), y(afY) {}

    float x;
    float y;
};

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3& operator=(const NiPoint3& arPt)
    {
        x = arPt.x;
        y = arPt.y;
        z = arPt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class NiQuaternion
{
public:
    float w;
    float x;
    float y;
    float z;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement(&uiRefCount);
        if (lCount == 0)
            DeleteSelf();
        return lCount;
    }

    volatile long uiRefCount;   // +08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiAVObject : public NiRefObject
{
};

class NiNode;

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abArg1, bool abArg2);   // param names are guesses
};

class TESForm
{
public:
    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual ~TESForm();
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    uint64_t uiUnknown8;    // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual void UnknownVirtual420();
    virtual void UnknownVirtual428();
    virtual void UnknownVirtual430();
    virtual void UnknownVirtual438();
    virtual void UnknownVirtual440();
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual NiAVObject* Get3D(bool abBackOnly) const;   // param name is a guess
    virtual void UnknownVirtual460();
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual void UnknownVirtual480();
    virtual void UnknownVirtual488();
    virtual void UnknownVirtual490();
    virtual void UnknownVirtual498();
    virtual void UnknownVirtual4A0();
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual void UnknownVirtual4B8();
    virtual void UnknownVirtual4C0();
    virtual void UnknownVirtual4C8();
    virtual void UnknownVirtual4D0();
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UnknownVirtual4F8();
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual void UnknownVirtual518();
    virtual void UnknownVirtual520();
    virtual void UnknownVirtual528();
    virtual void UnknownVirtual530();
    virtual void UnknownVirtual538();
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void UnknownVirtual550();
    virtual void UnknownVirtual558();
    virtual void UnknownVirtual560();
    virtual void UnknownVirtual568();
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void UnknownVirtual580();
    virtual void UnknownVirtual588();
    virtual void UnknownVirtual590();
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();
    virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0();
    virtual void UnknownVirtual5D8();
    virtual void UnknownVirtual5E0();
    virtual void UnknownVirtual5E8();
    virtual void UnknownVirtual5F0();
    virtual void UnknownVirtual5F8();
    virtual void UnknownVirtual600();
    virtual void UnknownVirtual608();
    virtual void UnknownVirtual610();
    virtual void UnknownVirtual618();
    virtual void UnknownVirtual620();
    virtual void UnknownVirtual628();
};

class Actor : public TESObjectREFR
{
public:
    bool UseScreenSpaceMovement() const;

    virtual void UnknownVirtual630();   // placeholder, unused here
    virtual float GetHeading() const;   // name is a guess; returns the z angle of the reference
};

class PlayerCharacter : public Actor
{
public:
    bool TryDialogueCamera(bool abArg1, bool abArg2);   // param names are guesses

    // Fields of Actor and PlayerCharacter this function does not use (meaning unknown).
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint64_t uiUnknown130;   // meaning unknown
    uint64_t uiUnknown138;   // meaning unknown
    uint64_t uiUnknown140;   // meaning unknown
    uint64_t uiUnknown148;   // meaning unknown
    uint64_t uiUnknown150;   // meaning unknown
    uint64_t uiUnknown158;   // meaning unknown
    uint64_t uiUnknown160;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown
    uint64_t uiUnknown170;   // meaning unknown
    uint64_t uiUnknown178;   // meaning unknown
    uint64_t uiUnknown180;   // meaning unknown
    uint64_t uiUnknown188;   // meaning unknown
    uint64_t uiUnknown190;   // meaning unknown
    uint64_t uiUnknown198;   // meaning unknown
    uint64_t uiUnknown1A0;   // meaning unknown
    uint64_t uiUnknown1A8;   // meaning unknown
    uint64_t uiUnknown1B0;   // meaning unknown
    uint64_t uiUnknown1B8;   // meaning unknown
    uint64_t uiUnknown1C0;   // meaning unknown
    uint64_t uiUnknown1C8;   // meaning unknown
    uint64_t uiUnknown1D0;   // meaning unknown
    uint64_t uiUnknown1D8;   // meaning unknown
    uint64_t uiUnknown1E0;   // meaning unknown
    uint64_t uiUnknown1E8;   // meaning unknown
    uint64_t uiUnknown1F0;   // meaning unknown
    uint64_t uiUnknown1F8;   // meaning unknown
    uint64_t uiUnknown200;   // meaning unknown
    uint64_t uiUnknown208;   // meaning unknown
    uint64_t uiUnknown210;   // meaning unknown
    uint64_t uiUnknown218;   // meaning unknown
    uint64_t uiUnknown220;   // meaning unknown
    uint64_t uiUnknown228;   // meaning unknown
    uint64_t uiUnknown230;   // meaning unknown
    uint64_t uiUnknown238;   // meaning unknown
    uint64_t uiUnknown240;   // meaning unknown
    uint64_t uiUnknown248;   // meaning unknown
    uint64_t uiUnknown250;   // meaning unknown
    uint64_t uiUnknown258;   // meaning unknown
    uint64_t uiUnknown260;   // meaning unknown
    uint64_t uiUnknown268;   // meaning unknown
    uint64_t uiUnknown270;   // meaning unknown
    uint64_t uiUnknown278;   // meaning unknown
    uint64_t uiUnknown280;   // meaning unknown
    uint64_t uiUnknown288;   // meaning unknown
    uint64_t uiUnknown290;   // meaning unknown
    uint64_t uiUnknown298;   // meaning unknown
    uint64_t uiUnknown2A0;   // meaning unknown
    uint64_t uiUnknown2A8;   // meaning unknown
    uint64_t uiUnknown2B0;   // meaning unknown
    uint64_t uiUnknown2B8;   // meaning unknown
    uint64_t uiUnknown2C0;   // meaning unknown
    uint64_t uiUnknown2C8;   // meaning unknown
    uint64_t uiUnknown2D0;   // meaning unknown
    uint64_t uiUnknown2D8;   // meaning unknown
    uint64_t uiUnknown2E0;   // meaning unknown
    uint64_t uiUnknown2E8;   // meaning unknown
    uint64_t uiUnknown2F0;   // meaning unknown
    uint64_t uiUnknown2F8;   // meaning unknown
    uint64_t uiUnknown300;   // meaning unknown
    uint64_t uiUnknown308;   // meaning unknown
    uint64_t uiUnknown310;   // meaning unknown
    uint64_t uiUnknown318;   // meaning unknown
    uint64_t uiUnknown320;   // meaning unknown
    uint64_t uiUnknown328;   // meaning unknown
    uint64_t uiUnknown330;   // meaning unknown
    uint64_t uiUnknown338;   // meaning unknown
    uint64_t uiUnknown340;   // meaning unknown
    uint64_t uiUnknown348;   // meaning unknown
    uint64_t uiUnknown350;   // meaning unknown
    uint64_t uiUnknown358;   // meaning unknown
    uint64_t uiUnknown360;   // meaning unknown
    uint64_t uiUnknown368;   // meaning unknown
    uint64_t uiUnknown370;   // meaning unknown
    uint64_t uiUnknown378;   // meaning unknown
    uint64_t uiUnknown380;   // meaning unknown
    uint64_t uiUnknown388;   // meaning unknown
    uint64_t uiUnknown390;   // meaning unknown
    uint64_t uiUnknown398;   // meaning unknown
    uint64_t uiUnknown3A0;   // meaning unknown
    uint64_t uiUnknown3A8;   // meaning unknown
    uint64_t uiUnknown3B0;   // meaning unknown
    uint64_t uiUnknown3B8;   // meaning unknown
    uint64_t uiUnknown3C0;   // meaning unknown
    uint64_t uiUnknown3C8;   // meaning unknown
    uint64_t uiUnknown3D0;   // meaning unknown
    uint64_t uiUnknown3D8;   // meaning unknown
    uint64_t uiUnknown3E0;   // meaning unknown
    uint64_t uiUnknown3E8;   // meaning unknown
    uint64_t uiUnknown3F0;   // meaning unknown
    uint64_t uiUnknown3F8;   // meaning unknown
    uint64_t uiUnknown400;   // meaning unknown
    uint64_t uiUnknown408;   // meaning unknown
    uint64_t uiUnknown410;   // meaning unknown
    uint64_t uiUnknown418;   // meaning unknown
    uint64_t uiUnknown420;   // meaning unknown
    uint64_t uiUnknown428;   // meaning unknown
    uint64_t uiUnknown430;   // meaning unknown
    uint64_t uiUnknown438;   // meaning unknown
    uint64_t uiUnknown440;   // meaning unknown
    uint64_t uiUnknown448;   // meaning unknown
    uint64_t uiUnknown450;   // meaning unknown
    uint64_t uiUnknown458;   // meaning unknown
    uint64_t uiUnknown460;   // meaning unknown
    uint64_t uiUnknown468;   // meaning unknown
    uint64_t uiUnknown470;   // meaning unknown
    uint64_t uiUnknown478;   // meaning unknown
    uint64_t uiUnknown480;   // meaning unknown
    uint64_t uiUnknown488;   // meaning unknown
    uint64_t uiUnknown490;   // meaning unknown
    uint64_t uiUnknown498;   // meaning unknown
    uint64_t uiUnknown4A0;   // meaning unknown
    uint64_t uiUnknown4A8;   // meaning unknown
    uint64_t uiUnknown4B0;   // meaning unknown
    uint64_t uiUnknown4B8;   // meaning unknown
    uint64_t uiUnknown4C0;   // meaning unknown
    uint64_t uiUnknown4C8;   // meaning unknown
    uint64_t uiUnknown4D0;   // meaning unknown
    uint64_t uiUnknown4D8;   // meaning unknown
    uint64_t uiUnknown4E0;   // meaning unknown
    uint64_t uiUnknown4E8;   // meaning unknown
    uint64_t uiUnknown4F0;   // meaning unknown
    uint64_t uiUnknown4F8;   // meaning unknown
    uint64_t uiUnknown500;   // meaning unknown
    uint64_t uiUnknown508;   // meaning unknown
    uint64_t uiUnknown510;   // meaning unknown
    uint64_t uiUnknown518;   // meaning unknown
    uint64_t uiUnknown520;   // meaning unknown
    uint64_t uiUnknown528;   // meaning unknown
    uint64_t uiUnknown530;   // meaning unknown
    uint64_t uiUnknown538;   // meaning unknown
    uint64_t uiUnknown540;   // meaning unknown
    uint64_t uiUnknown548;   // meaning unknown
    uint64_t uiUnknown550;   // meaning unknown
    uint64_t uiUnknown558;   // meaning unknown
    uint64_t uiUnknown560;   // meaning unknown
    uint64_t uiUnknown568;   // meaning unknown
    uint64_t uiUnknown570;   // meaning unknown
    uint64_t uiUnknown578;   // meaning unknown
    uint64_t uiUnknown580;   // meaning unknown
    uint64_t uiUnknown588;   // meaning unknown
    uint64_t uiUnknown590;   // meaning unknown
    uint64_t uiUnknown598;   // meaning unknown
    uint64_t uiUnknown5A0;   // meaning unknown
    uint64_t uiUnknown5A8;   // meaning unknown
    uint64_t uiUnknown5B0;   // meaning unknown
    uint64_t uiUnknown5B8;   // meaning unknown
    uint64_t uiUnknown5C0;   // meaning unknown
    uint64_t uiUnknown5C8;   // meaning unknown
    uint64_t uiUnknown5D0;   // meaning unknown
    uint64_t uiUnknown5D8;   // meaning unknown
    uint64_t uiUnknown5E0;   // meaning unknown
    uint64_t uiUnknown5E8;   // meaning unknown
    uint64_t uiUnknown5F0;   // meaning unknown
    uint64_t uiUnknown5F8;   // meaning unknown
    uint64_t uiUnknown600;   // meaning unknown
    uint64_t uiUnknown608;   // meaning unknown
    uint64_t uiUnknown610;   // meaning unknown
    uint64_t uiUnknown618;   // meaning unknown
    uint64_t uiUnknown620;   // meaning unknown
    uint64_t uiUnknown628;   // meaning unknown
    uint64_t uiUnknown630;   // meaning unknown
    uint64_t uiUnknown638;   // meaning unknown
    uint64_t uiUnknown640;   // meaning unknown
    uint64_t uiUnknown648;   // meaning unknown
    uint64_t uiUnknown650;   // meaning unknown
    uint64_t uiUnknown658;   // meaning unknown
    uint64_t uiUnknown660;   // meaning unknown
    uint64_t uiUnknown668;   // meaning unknown
    uint64_t uiUnknown670;   // meaning unknown
    uint64_t uiUnknown678;   // meaning unknown
    uint64_t uiUnknown680;   // meaning unknown
    uint64_t uiUnknown688;   // meaning unknown
    uint64_t uiUnknown690;   // meaning unknown
    uint64_t uiUnknown698;   // meaning unknown
    uint64_t uiUnknown6A0;   // meaning unknown
    uint64_t uiUnknown6A8;   // meaning unknown
    uint64_t uiUnknown6B0;   // meaning unknown
    uint64_t uiUnknown6B8;   // meaning unknown
    uint64_t uiUnknown6C0;   // meaning unknown
    uint64_t uiUnknown6C8;   // meaning unknown
    uint64_t uiUnknown6D0;   // meaning unknown
    uint64_t uiUnknown6D8;   // meaning unknown
    uint64_t uiUnknown6E0;   // meaning unknown
    uint64_t uiUnknown6E8;   // meaning unknown
    uint64_t uiUnknown6F0;   // meaning unknown
    uint64_t uiUnknown6F8;   // meaning unknown
    uint64_t uiUnknown700;   // meaning unknown
    uint64_t uiUnknown708;   // meaning unknown
    uint64_t uiUnknown710;   // meaning unknown
    uint64_t uiUnknown718;   // meaning unknown
    uint64_t uiUnknown720;   // meaning unknown
    uint64_t uiUnknown728;   // meaning unknown
    uint64_t uiUnknown730;   // meaning unknown
    uint64_t uiUnknown738;   // meaning unknown
    uint64_t uiUnknown740;   // meaning unknown
    uint64_t uiUnknown748;   // meaning unknown
    uint64_t uiUnknown750;   // meaning unknown
    uint64_t uiUnknown758;   // meaning unknown
    uint64_t uiUnknown760;   // meaning unknown
    uint64_t uiUnknown768;   // meaning unknown
    uint64_t uiUnknown770;   // meaning unknown
    uint64_t uiUnknown778;   // meaning unknown
    uint64_t uiUnknown780;   // meaning unknown
    uint64_t uiUnknown788;   // meaning unknown
    uint64_t uiUnknown790;   // meaning unknown
    uint64_t uiUnknown798;   // meaning unknown
    uint64_t uiUnknown7A0;   // meaning unknown
    uint64_t uiUnknown7A8;   // meaning unknown
    uint64_t uiUnknown7B0;   // meaning unknown
    uint64_t uiUnknown7B8;   // meaning unknown
    uint64_t uiUnknown7C0;   // meaning unknown
    uint64_t uiUnknown7C8;   // meaning unknown
    uint64_t uiUnknown7D0;   // meaning unknown
    uint64_t uiUnknown7D8;   // meaning unknown
    uint64_t uiUnknown7E0;   // meaning unknown
    uint64_t uiUnknown7E8;   // meaning unknown
    uint64_t uiUnknown7F0;   // meaning unknown
    uint64_t uiUnknown7F8;   // meaning unknown
    uint64_t uiUnknown800;   // meaning unknown
    uint64_t uiUnknown808;   // meaning unknown
    uint64_t uiUnknown810;   // meaning unknown
    uint64_t uiUnknown818;   // meaning unknown
    uint64_t uiUnknown820;   // meaning unknown
    uint64_t uiUnknown828;   // meaning unknown
    uint64_t uiUnknown830;   // meaning unknown
    uint64_t uiUnknown838;   // meaning unknown
    uint64_t uiUnknown840;   // meaning unknown
    uint64_t uiUnknown848;   // meaning unknown
    uint64_t uiUnknown850;   // meaning unknown
    uint64_t uiUnknown858;   // meaning unknown
    uint64_t uiUnknown860;   // meaning unknown
    uint64_t uiUnknown868;   // meaning unknown
    uint64_t uiUnknown870;   // meaning unknown
    uint64_t uiUnknown878;   // meaning unknown
    uint64_t uiUnknown880;   // meaning unknown
    uint64_t uiUnknown888;   // meaning unknown
    uint64_t uiUnknown890;   // meaning unknown
    uint64_t uiUnknown898;   // meaning unknown
    uint64_t uiUnknown8A0;   // meaning unknown
    uint64_t uiUnknown8A8;   // meaning unknown
    uint64_t uiUnknown8B0;   // meaning unknown
    uint64_t uiUnknown8B8;   // meaning unknown
    uint64_t uiUnknown8C0;   // meaning unknown
    uint64_t uiUnknown8C8;   // meaning unknown
    uint64_t uiUnknown8D0;   // meaning unknown
    uint64_t uiUnknown8D8;   // meaning unknown
    uint64_t uiUnknown8E0;   // meaning unknown
    uint64_t uiUnknown8E8;   // meaning unknown
    uint64_t uiUnknown8F0;   // meaning unknown
    uint64_t uiUnknown8F8;   // meaning unknown
    uint64_t uiUnknown900;   // meaning unknown
    uint64_t uiUnknown908;   // meaning unknown
    uint64_t uiUnknown910;   // meaning unknown
    uint64_t uiUnknown918;   // meaning unknown
    uint64_t uiUnknown920;   // meaning unknown
    uint64_t uiUnknown928;   // meaning unknown
    uint64_t uiUnknown930;   // meaning unknown
    uint64_t uiUnknown938;   // meaning unknown
    uint64_t uiUnknown940;   // meaning unknown
    uint64_t uiUnknown948;   // meaning unknown
    uint64_t uiUnknown950;   // meaning unknown
    uint64_t uiUnknown958;   // meaning unknown
    uint64_t uiUnknown960;   // meaning unknown
    uint64_t uiUnknown968;   // meaning unknown
    uint64_t uiUnknown970;   // meaning unknown
    uint64_t uiUnknown978;   // meaning unknown
    uint64_t uiUnknown980;   // meaning unknown
    uint64_t uiUnknown988;   // meaning unknown
    uint64_t uiUnknown990;   // meaning unknown
    uint64_t uiUnknown998;   // meaning unknown
    uint64_t uiUnknown9A0;   // meaning unknown
    uint64_t uiUnknown9A8;   // meaning unknown
    uint64_t uiUnknown9B0;   // meaning unknown
    uint64_t uiUnknown9B8;   // meaning unknown
    uint64_t uiUnknown9C0;   // meaning unknown
    uint64_t uiUnknown9C8;   // meaning unknown
    uint64_t uiUnknown9D0;   // meaning unknown
    uint64_t uiUnknown9D8;   // meaning unknown
    uint64_t uiUnknown9E0;   // meaning unknown
    uint64_t uiUnknown9E8;   // meaning unknown
    uint64_t uiUnknown9F0;   // meaning unknown
    uint64_t uiUnknown9F8;   // meaning unknown
    uint64_t uiUnknownA00;   // meaning unknown
    uint64_t uiUnknownA08;   // meaning unknown
    uint64_t uiUnknownA10;   // meaning unknown
    uint64_t uiUnknownA18;   // meaning unknown
    uint64_t uiUnknownA20;   // meaning unknown
    uint64_t uiUnknownA28;   // meaning unknown
    uint64_t uiUnknownA30;   // meaning unknown
    uint64_t uiUnknownA38;   // meaning unknown
    uint64_t uiUnknownA40;   // meaning unknown
    uint64_t uiUnknownA48;   // meaning unknown
    uint64_t uiUnknownA50;   // meaning unknown
    uint64_t uiUnknownA58;   // meaning unknown
    uint64_t uiUnknownA60;   // meaning unknown
    uint64_t uiUnknownA68;   // meaning unknown
    uint64_t uiUnknownA70;   // meaning unknown
    uint64_t uiUnknownA78;   // meaning unknown
    uint64_t uiUnknownA80;   // meaning unknown
    uint64_t uiUnknownA88;   // meaning unknown
    uint64_t uiUnknownA90;   // meaning unknown
    uint64_t uiUnknownA98;   // meaning unknown
    uint64_t uiUnknownAA0;   // meaning unknown
    uint64_t uiUnknownAA8;   // meaning unknown
    uint64_t uiUnknownAB0;   // meaning unknown
    uint64_t uiUnknownAB8;   // meaning unknown
    uint64_t uiUnknownAC0;   // meaning unknown
    uint64_t uiUnknownAC8;   // meaning unknown
    uint64_t uiUnknownAD0;   // meaning unknown
    uint64_t uiUnknownAD8;   // meaning unknown
    uint64_t uiUnknownAE0;   // meaning unknown
    uint64_t uiUnknownAE8;   // meaning unknown
    uint64_t uiUnknownAF0;   // meaning unknown
    uint64_t uiUnknownAF8;   // meaning unknown
    uint64_t uiUnknownB00;   // meaning unknown
    uint64_t uiUnknownB08;   // meaning unknown
    uint64_t uiUnknownB10;   // meaning unknown
    uint64_t uiUnknownB18;   // meaning unknown
    uint64_t uiUnknownB20;   // meaning unknown
    uint64_t uiUnknownB28;   // meaning unknown
    uint64_t uiUnknownB30;   // meaning unknown
    uint64_t uiUnknownB38;   // meaning unknown
    uint64_t uiUnknownB40;   // meaning unknown
    uint64_t uiUnknownB48;   // meaning unknown
    uint64_t uiUnknownB50;   // meaning unknown
    uint64_t uiUnknownB58;   // meaning unknown
    uint64_t uiUnknownB60;   // meaning unknown
    uint64_t uiUnknownB68;   // meaning unknown
    uint64_t uiUnknownB70;   // meaning unknown
    uint64_t uiUnknownB78;   // meaning unknown
    uint64_t uiUnknownB80;   // meaning unknown
    uint64_t uiUnknownB88;   // meaning unknown
    uint64_t uiUnknownB90;   // meaning unknown
    uint64_t uiUnknownB98;   // meaning unknown
    uint64_t uiUnknownBA0;   // meaning unknown
    uint64_t uiUnknownBA8;   // meaning unknown
    uint64_t uiUnknownBB0;   // meaning unknown
    uint64_t uiUnknownBB8;   // meaning unknown
    uint64_t uiUnknownBC0;   // meaning unknown
    uint64_t uiUnknownBC8;   // meaning unknown
    uint64_t uiUnknownBD0;   // meaning unknown
    uint64_t uiUnknownBD8;   // meaning unknown
    uint64_t uiUnknownBE0;   // meaning unknown
    uint64_t uiUnknownBE8;   // meaning unknown
    uint64_t uiUnknownBF0;   // meaning unknown
    uint64_t uiUnknownBF8;   // meaning unknown
    uint64_t uiUnknownC00;   // meaning unknown
    uint64_t uiUnknownC08;   // meaning unknown
    uint64_t uiUnknownC10;   // meaning unknown
    uint64_t uiUnknownC18;   // meaning unknown
    uint64_t uiUnknownC20;   // meaning unknown
    uint64_t uiUnknownC28;   // meaning unknown
    uint64_t uiUnknownC30;   // meaning unknown
    uint64_t uiUnknownC38;   // meaning unknown
    uint64_t uiUnknownC40;   // meaning unknown
    uint64_t uiUnknownC48;   // meaning unknown
    uint64_t uiUnknownC50;   // meaning unknown
    uint64_t uiUnknownC58;   // meaning unknown
    uint64_t uiUnknownC60;   // meaning unknown
    uint64_t uiUnknownC68;   // meaning unknown
    uint64_t uiUnknownC70;   // meaning unknown
    uint64_t uiUnknownC78;   // meaning unknown
    uint64_t uiUnknownC80;   // meaning unknown
    uint64_t uiUnknownC88;   // meaning unknown
    uint64_t uiUnknownC90;   // meaning unknown
    uint64_t uiUnknownC98;   // meaning unknown
    uint64_t uiUnknownCA0;   // meaning unknown
    uint64_t uiUnknownCA8;   // meaning unknown
    uint64_t uiUnknownCB0;   // meaning unknown
    uint64_t uiUnknownCB8;   // meaning unknown
    uint64_t uiUnknownCC0;   // meaning unknown
    uint64_t uiUnknownCC8;   // meaning unknown
    uint64_t uiUnknownCD0;   // meaning unknown
    uint64_t uiUnknownCD8;   // meaning unknown
    uint64_t uiUnknownCE0;   // meaning unknown
    uint64_t uiUnknownCE8;   // meaning unknown
    uint64_t uiUnknownCF0;   // meaning unknown
    uint64_t uiUnknownCF8;   // meaning unknown
    uint64_t uiUnknownD00;   // meaning unknown
    uint64_t uiUnknownD08;   // meaning unknown
    uint64_t uiUnknownD10;   // meaning unknown
    uint64_t uiUnknownD18;   // meaning unknown
    uint64_t uiUnknownD20;   // meaning unknown
    uint64_t uiUnknownD28;   // meaning unknown
    uint64_t uiUnknownD30;   // meaning unknown
    uint64_t uiUnknownD38;   // meaning unknown
    uint64_t uiUnknownD40;   // meaning unknown
    uint64_t uiUnknownD48;   // meaning unknown
    uint64_t uiUnknownD50;   // meaning unknown
    uint64_t uiUnknownD58;   // meaning unknown
    uint64_t uiUnknownD60;   // meaning unknown
    uint64_t uiUnknownD68;   // meaning unknown
    uint64_t uiUnknownD70;   // meaning unknown
    uint64_t uiUnknownD78;   // meaning unknown
    uint64_t uiUnknownD80;   // meaning unknown
    uint64_t uiUnknownD88;   // meaning unknown
    uint64_t uiUnknownD90;   // meaning unknown
    uint64_t uiUnknownD98;   // meaning unknown
    uint64_t uiUnknownDA0;   // meaning unknown
    uint64_t uiUnknownDA8;   // meaning unknown
    uint64_t uiUnknownDB0;   // meaning unknown
    uint64_t uiUnknownDB8;   // meaning unknown
    uint64_t uiUnknownDC0;   // meaning unknown
    uint64_t uiUnknownDC8;   // meaning unknown
    uint64_t uiUnknownDD0;   // meaning unknown
    uint64_t uiUnknownDD8;   // meaning unknown
    uint64_t uiUnknownDE0;   // meaning unknown
    uint64_t uiUnknownDE8;   // meaning unknown
    uint64_t uiUnknownDF0;   // meaning unknown
    uint64_t uiUnknownDF8;   // meaning unknown
    uint8_t ucUnknownE00;   // meaning unknown
    uint8_t ucUnknownE01;   // flag bits (meaning unknown)
};

extern PlayerCharacter* pPlayer;   // the player

class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* apEvent);
    virtual void OnKinectEvent(const KinectEvent* apEvent);
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* apEvent);
    virtual void OnThumbstickEvent(const ThumbstickEvent* apEvent);
    virtual void OnCursorMoveEvent(const CursorMoveEvent* apEvent);
    virtual void OnMouseMoveEvent(const MouseMoveEvent* apEvent);
    virtual void OnCharacterEvent(const CharacterEvent* apEvent);
    virtual void OnButtonEvent(const ButtonEvent* apEvent);

    bool bInputEventHandlingEnabled;   // name is a guess
};

class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

class PlayerCamera
{
public:
    bool GetCameraTarget(NiPointer<Actor>& arspTarget) const;
};

class TESCameraState : public BSInputEventUser, public BSIntrusiveRefCounted
{
public:
    virtual void Begin();
    virtual void End();

    PlayerCamera* pCamera;   // +18 (name is a guess; the owning camera)
    uint32_t uiId;           // +20 the camera state id (name is a guess)
};

class ThirdPersonState : public TESCameraState
{
public:
    virtual void Begin();

    NiQuaternion Rotation;                 // +28
    NiQuaternion AnimationRotation;        // +38
    NiPoint3 Translation;                  // +48
    NiPoint3 PreCollisionTranslation;      // +54
    NiPoint3 TargetShoulderOffset;         // +60
    NiPoint3 CurrentShoulderOffset;        // +6C
    NiPoint3 AnimationTranslation;         // +78
    NiPoint3 LastTranslation;              // +84
    NiPoint3 RootOffset;                   // +90
    NiPoint3 SideOffsetCollisionBlend;     // +9C
    NiPoint3 NearestHit;                   // +A8
    NiPoint3 NearestHitDir;                // +B4
    NiPoint2 FreeRotation;                 // +C0
    BSFixedString AnimatedBoneName;        // +C8
    NiAVObject* p3rdPersonCameraObj;       // +D0
    NiNode* p3rdPersonFOVControl;          // +D8
    NiPointer<NiAVObject> spAnimatedBone;  // +E0
    float fTargetZoomOffset;               // +E8
    float fCurrentZoomOffset;              // +EC
    float fTargetYaw;                      // +F0
    float fCurrentYaw;                     // +F4
    float fCameraHeightAdjust;             // +F8
    float fSavedZoomOffset;                // +FC
    float fPitchZoomOffset;                // +100
    float fZoomChange;                     // +104
    NiPoint2 _StartTogglePOVFreeRot;       // +108
    float fCollisionRecoveryFactor;        // +110
    float fSavedCollisionPercent;          // +114
    float fAnimationBlend;                 // +118
    float fAnimationBlendDirection;        // +11C
    float fSearchDistanceBlend;            // +120
    float fSearchLastCameraYaw;            // +124
    bool bFreeRotationEnabled;             // +128
    bool bZoomingInto1st;                  // +129
    bool bShow3rdPersonModel;              // +12A
    bool bPreserveRotation;                // +12B
    bool bAnimatorMode;                    // +12C
    bool bApplyOffsets;                    // +12D
    bool bTogglePOVPressRegistered;        // +12E
    bool bWasUsingScreenSpaceLastFrame;    // +12F
    bool bIronSights;                      // +130
};

// A static point set up at startup (real name unknown).
extern NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x141250d70
void ThirdPersonState::Begin()
{
    NiPointer<Actor> sptarget;
    bWasUsingScreenSpaceLastFrame = false;
    if (pCamera->GetCameraTarget(sptarget))
    {
        // States 5 and 7 keep the old yaw (the ids are not named in the symbols).
        if (sptarget->UseScreenSpaceMovement() && uiId != 5 && uiId != 7 && bFreeRotationEnabled)
        {
            FreeRotation.x = sptarget->GetHeading();
            fTargetYaw = 0.0f;
            fCurrentYaw = 0.0f;
            bWasUsingScreenSpaceLastFrame = true;
        }
        else
        {
            fTargetYaw = fCurrentYaw = sptarget->GetHeading();
        }
    }

    bZoomingInto1st = false;
    bShow3rdPersonModel = true;
    fCollisionRecoveryFactor = FLT_MAX;
    fSavedCollisionPercent = 1.0f;
    fZoomChange = FLT_MAX;
    _StartTogglePOVFreeRot = NiPoint2(FLT_MAX, FLT_MAX);
    NearestHit = NiPoint3_ZERO;
    NearestHitDir = NiPoint3(1.0f, 0.0f, 0.0f);

    if (!spAnimatedBone && AnimatedBoneName.QLength())
    {
        NiAVObject* pRoot = pPlayer->Get3D(false);
        if (pRoot)
            spAnimatedBone = BSUtilities::GetObjectByName(pRoot, AnimatedBoneName, true, true);
    }

    pPlayer->TryDialogueCamera((pPlayer->ucUnknownE01 & 0x40) == 0, false);
}
}   // namespace f4m_141250d70

// @f4 0x141250f50
// ThirdPersonState::End   thirdpersonstate.cpp:213
namespace f4m_141250f60 {
// ThirdPersonState::End: leaving the third-person camera. Unless the flag at +0x12B is set, the value at +0xC0 is
// reset (from NiPoint2_ZERO) when the camera has no target reference (PlayerCamera_GetCameraTarget) or the target fails the test
// Actor_UseScreenSpaceMovement. Then the flag is cleared, the state object held at +0xE0 is released, +0x118 is cleared and the
// temporary target reference is dropped.
// src: modding community (CommonLibF4's TESCameraState virtual functions: this is the End slot of ThirdPersonState's
// vtable; NiPointer, BSTSmartPointer and BSHandleRefObject reference counting). The release keeps its new count in a
// named local, as CommonLibF4 spells it (that spelling decides the stack slots; library note L0211, chaosen3).

// The part of a reference that counts handles to it: the low 10 bits of its count.  src: modding community
class BSHandleRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // 08

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// A placed object in the world (only its handle reference count is used here).  src: RTTI
struct TESObjectREFR_141250f60 {
    bool Actor_UseScreenSpaceMovement();

    uint64_t          unk00;     // 00
    uint64_t          unk08;     // 08
    uint64_t          unk10;     // 10
    uint64_t          unk18;     // 18
    BSHandleRefObject handleRef; // 20
};

// A counted pointer to a reference (NiPointer<TESObjectREFR>).  src: modding community
struct RefPointer_141250f60 {
    RefPointer_141250f60() : object(0) {}
    ~RefPointer_141250f60()
    {
        if (object) {
            object->handleRef.DecRefCount();
        }
    }

    TESObjectREFR_141250f60* object;  // 00
};

// A reference-counted object that deletes itself (BSIntrusiveRefCounted with a virtual delete).  src: modding community
class CountedObject_141250f60 {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // 08

    volatile long refCount;  // 08
};

// A counted pointer to such an object (BSTSmartPointer).  src: modding community
struct StatePointer_141250f60 {
    void reset()
    {
        if (object) {
            CountedObject_141250f60* old = object;
            object = 0;
            uint32_t newRefCount = _InterlockedDecrement(&old->refCount);
            if (newRefCount == 0) {
                old->DeleteThis();
            }
        }
    }

    CountedObject_141250f60* object;  // 00
};

struct TESCamera_141250f60 {
    bool PlayerCamera_GetCameraTarget(RefPointer_141250f60& a_target);  // the camera's current target reference (reasoned)
};

extern uint64_t NiPoint2_ZERO;

// The third-person camera state.  src: RTTI
class ThirdPersonState {
public:
    virtual void End();

    uint64_t                 unk08;      // 08
    uint64_t                 unk10;      // 10
    TESCamera_141250f60*     camera;     // 18
    uint64_t                 unk020;     // 020
    uint64_t                 unk028;     // 028
    uint64_t                 unk030;     // 030
    uint64_t                 unk038;     // 038
    uint64_t                 unk040;     // 040
    uint64_t                 unk048;     // 048
    uint64_t                 unk050;     // 050
    uint64_t                 unk058;     // 058
    uint64_t                 unk060;     // 060
    uint64_t                 unk068;     // 068
    uint64_t                 unk070;     // 070
    uint64_t                 unk078;     // 078
    uint64_t                 unk080;     // 080
    uint64_t                 unk088;     // 088
    uint64_t                 unk090;     // 090
    uint64_t                 unk098;     // 098
    uint64_t                 unk0A0;     // 0A0
    uint64_t                 unk0A8;     // 0A8
    uint64_t                 unk0B0;     // 0B0
    uint64_t                 unk0B8;     // 0B8
    uint64_t                 savedC0;    // 0C0 (reasoned)
    uint64_t                 unk0C8;     // 0C8
    uint64_t                 unk0D0;     // 0D0
    uint64_t                 unk0D8;     // 0D8
    StatePointer_141250f60   heldState;  // 0E0 (reasoned)
    uint64_t                 unk0E8;     // 0E8
    uint64_t                 unk0F0;     // 0F0
    uint64_t                 unk0F8;     // 0F8
    uint64_t                 unk100;     // 100
    uint64_t                 unk108;     // 108
    uint64_t                 unk110;     // 110
    uint32_t                 unk118;     // 118
    uint32_t                 unk11C;     // 11C
    uint64_t                 unk120;     // 120
    uint8_t                  unk128;     // 128
    uint8_t                  unk129;     // 129
    uint8_t                  unk12A;     // 12A
    bool                     keepC0;     // 12B (reasoned)
};

void ThirdPersonState::End()
{
    RefPointer_141250f60 target;
    if (!keepC0) {
        if (!camera->PlayerCamera_GetCameraTarget(target) || !target.object->Actor_UseScreenSpaceMovement()) {
            savedC0 = NiPoint2_ZERO;
        }
    }
    keepC0 = false;
    heldState.reset();
    unk118 = 0;
}
}   // namespace f4m_141250f60

// @f4 0x141252fc0
// ThirdPersonState::UpdateRotation   thirdpersonstate.cpp:918
namespace f4m_141252fd0 {
class NiMatrix3 {
public:
  float entry[3][4];
};
class NiAVObject {
public:
  char sceneObject[0x70];
  NiMatrix3 worldRotation;
};
class NiQuaternion {
public:
  float w, x, y, z;
  void FromRotation(const NiMatrix3 &);
  void FromEulerAnglesXYZ(float, float, float);
};
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if ((count & 0x3ff) == 0)
      DeleteThis();
  }
};
class BGSKeyword;
class TBO_InstanceData;
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
  virtual bool HasKeyword(BGSKeyword *, const TBO_InstanceData *) const;
};
class ExtraDataList {
public:
  TBO_InstanceData *GetInstanceData() const;
};
template <unsigned Bits, unsigned Age> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class AIProcess;

class Actor;
struct ActorMethods {
  void *formMethods[139];
  NiAVObject *(*Get3D)(Actor *, bool);
  void *referenceMethods[59];
  float (*GetHeading)(Actor *);
  void *actorMethods[77];
  bool (*ShouldPivotToFaceCamera)(Actor *);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char eventSinks[0x20];
  IKeywordFormBase keywords;
  char referenceData[0xa8];
  ExtraDataList *spExtraList;
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x1f8];
  AIProcess *currentProcess;
  AIProcess *GetCurrentProcess() const { return currentProcess; }
  bool UseScreenSpaceMovement() const;
  float GetLooking() const;
  void SetLooking(float);
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
};
class PlayerCamera {
public:
  bool GetCameraTarget(NiPointer<Actor> &) const;
};
extern __declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer(const RefHandle *,
                                              NiPointer<TESObjectREFR> &);
extern RefHandle *AIProcess_GetCurrentFurniture(const AIProcess *, unsigned *);
extern BGSKeyword *DAT_145a01530;
extern Actor *TESObjectREFR_pPlayerRefr;

extern void BSWrap(float &, float, float);
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer;
class NiNode;
class TESCameraState {
public:
  virtual ~TESCameraState();
  virtual bool ShouldHandleEvent(const class InputEvent *);
  virtual void HandleEvent(const class ButtonEvent *);
  virtual void HandleEvent(const class CharacterEvent *);
  virtual void HandleEvent(const class MouseMoveEvent *);
  virtual void HandleEvent(const class CursorMoveEvent *);
  virtual void HandleEvent(const class ThumbstickEvent *);
  virtual void HandleEvent(const class DeviceConnectEvent *);
  virtual void HandleEvent(const class KinectEvent *);
  virtual void Begin();
  virtual void End();
  virtual void
  Update(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> &);
  virtual void GetRotation(NiQuaternion &) const;
  virtual void GetTranslation(NiPoint3 &) const;
  virtual void SaveGame(class BGSSaveFormBuffer *);
  virtual void LoadGame(class BGSLoadFormBuffer *);
  virtual void Revert();
  char cameraState[0x10];
  PlayerCamera *camera;
  unsigned eID;
};
struct NiPoint2 {
  float x, y;
};
class ThirdPersonState : public TESCameraState {
public:
  virtual void ProcessWeaponDrawnChange(bool);
  virtual bool GetFreeRotationMode() const;
  virtual void SetFreeRotationMode(bool, bool);
  NiQuaternion Rotation, AnimationRotation;
  NiPoint3 Translation, PreCollisionTranslation, TargetShoulderOffset,
      CurrentShoulderOffset;
  NiPoint3 AnimationTranslation, LastTranslation, RootOffset,
      SideOffsetCollisionBlend, NearestHit, NearestHitDir;
  NiPoint2 FreeRotation;
  BSFixedString AnimatedBoneName;
  NiAVObject *p3rdPersonCameraObj;
  NiNode *p3rdPersonFOVControl;
  NiAVObject *spAnimatedBone;
  float fTargetZoomOffset, fCurrentZoomOffset, fTargetYaw, fCurrentYaw;
  float fCameraHeightAdjust, fSavedZoomOffset, fPitchZoomOffset, fZoomChange;
  NiPoint2 _StartTogglePOVFreeRot;
  float fCollisionRecoveryFactor, fSavedCollisionPercent, fAnimationBlend,
      fAnimationBlendDirection;
  float fSearchDistanceBlend, fSearchLastCameraYaw;
  bool bFreeRotationEnabled, bZoomingInto1st, bShow3rdPersonModel,
      bPreserveRotation, bAnimatorMode;
  bool bApplyOffsets;

protected:
  virtual void UpdateRotation();
  void UpdateOffsets();
};
// src: PC_PDB_2019 0x141252fd0
void ThirdPersonState::UpdateRotation() {
  NiPointer<Actor> sptarget;
  if (camera->GetCameraTarget(sptarget)) {
    if (eID == 7) {
      NiAVObject *root = (*reinterpret_cast<ActorMethods **>(sptarget.ptr))
                             ->Get3D(sptarget.ptr, false);
      if (root)
        Rotation.FromRotation(root->worldRotation);
      sptarget.ptr->SetLooking(0.0f);
    } else {
      float pitch = 0.0f;
      fTargetYaw =
          (*reinterpret_cast<ActorMethods **>(sptarget.ptr))
                  ->ShouldPivotToFaceCamera(sptarget.ptr)
              ? fCurrentYaw
              : (sptarget.ptr->UseScreenSpaceMovement() && eID != 5
                     ? 0.0f
                     : (*reinterpret_cast<ActorMethods **>(sptarget.ptr))
                           ->GetHeading(sptarget.ptr));
      UpdateOffsets();
      unsigned furnitureHandle;
      const RefHandle *furniture =
          AIProcess_GetCurrentFurniture(sptarget.ptr->GetCurrentProcess(), &furnitureHandle);
      NiPointer<TESObjectREFR> spfurniture;
      BSPointerHandleManagerInterface_GetSmartPointer(furniture, spfurniture);
      TESObjectREFR *ref = spfurniture.ptr;
      bool specialFurniture = false;
      if (ref && DAT_145a01530) {
        IKeywordFormBase &keywords = ref->keywords;
        TBO_InstanceData *instance = ref->spExtraList->GetInstanceData();
        specialFurniture = keywords.HasKeyword(DAT_145a01530, instance);
      }
      if (!specialFurniture && bApplyOffsets) {
        pitch = sptarget.ptr == TESObjectREFR_pPlayerRefr ? sptarget.ptr->GetLooking()
                                              : FreeRotation.y;
        if (GetFreeRotationMode() && bApplyOffsets) {
          fTargetYaw += FreeRotation.x;
          fCurrentYaw = fTargetYaw;
          BSWrap(fCurrentYaw, 0, 6.28318548f);
        }
      }
      Rotation.FromEulerAnglesXYZ(pitch, 0.0f, fCurrentYaw);
    }
  }
}
}   // namespace f4m_141252fd0

// @f4 0x141255840
// <lambda_e67d1fa224bd436ede4ab2cd71bd6b6f>::operator()   thirdpersonstate.cpp:1050
namespace f4m_141255850 {
class HandleManager;
class TESObjectCELL;
class Actor;
class TESObjectREFR;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESBoundObject: TESForm at 0; the base object a reference is made from)
class TESBoundObject : public TESForm
{
};

// src: RTTI (TESObjectACTI: TESBoundObject at 0; its members are not used here)
class TESObjectACTI : public TESBoundObject
{
};

// src: RTTI (TESFurniture: TESObjectACTI at 0; its own members are not used here)
class TESFurniture : public TESObjectACTI
{
public:
    // src: PC_PDB_2019 0x1403151f0
    bool IsWorkbench(const TESObjectREFR* apRef) const;
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14047c9a0
    bool IsFurniture() const;

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 30-byte block: a 16-byte rotation, a 16-byte position
    // and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    TESBoundObject* pObjectReference;       // e0
    uint64_t unke8;                         // e8  the last 8 bytes of the block
    // src: PC_PDB_2019 (TESObjectREFR: the members from f0 on; the three pointers stand for LOADED_REF_DATA*,
    // BGSInventoryList* and BSTSmartPointer<ExtraDataList>)
    void* pLoadedData;                      // f0
    void* pInventoryList;                   // f8
    void* spExtraList;                      // 100
    uint16_t usRefScale;                    // 108
    uint8_t eModelState;                    // 10a
    bool bPredestroyed;                     // 10b
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    // src: modding-community layout (the two flag words of ActorState)
    uint32_t uiActorStateFlags08;           // 130
    uint32_t uiActorStateFlags0C;           // 134
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t unk1a8;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t unk298;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>
    float fUpdateTargetTimer;               // 2d4
    NiPoint3 EditorLocCoord;                // 2d8
    NiPoint3 EditorLocRot;                  // 2e4
    TESForm* pEditorLocForm;                // 2f0
    void* pEditorLocation;                  // 2f8  BGSLocation*
    AIProcess* pCurrentProcess;             // 300
};

// src: PC_PDB_2019 (NiPointer<Actor>, NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    BSScopedHandleRef() {}
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            static_cast<BSHandleRefObject*>(this->m_pObject)->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (PlayerCamera)
class PlayerCamera
{
public:
    // src: PC_PDB_2019 0x14124d2e0
    bool GetCameraTarget(NiPointer<Actor>& arspTarget) const;
};

// src: PC_PDB_2019 0x140e75370 (AIProcess::GetOccupiedFurniture)
unsigned int* AIProcess_GetCurrentFurnitureHandle(void* apProcess, unsigned int* apResult);

// src: PC_PDB_2019 (PlayerCamera::pinstanceS)
extern PlayerCamera* DAT_1458ceb28;

// src: PC_PDB_2019 (the closure of a lambda in Game/AI/Camera/ThirdPersonState.cpp; it captures nothing)
struct lambda_e67d1fa224bd436ede4ab2cd71bd6b6f
{
    bool operator()() const;
};

// src: PC_PDB_2019 0x141255850
// Tells whether the camera's target actor is using a workbench.
bool lambda_e67d1fa224bd436ede4ab2cd71bd6b6f::operator()() const
{
    bool bResult = false;
    // Ask the player camera for the actor it follows.
    BSScopedHandleRef<Actor> spcameraTarget;
    PlayerCamera* pCamera = DAT_1458ceb28;
    if (pCamera && pCamera->GetCameraTarget(spcameraTarget)) {
        AIProcess* pProcess = spcameraTarget->pCurrentProcess;
        if (pProcess) {
            // Find the furniture the actor occupies; the process hands its handle back through a buffer.
            unsigned int uiHandle;
            const BSPointerHandle<TESObjectREFR>* phFurniture =
                reinterpret_cast<const BSPointerHandle<TESObjectREFR>*>(
                    AIProcess_GetCurrentFurnitureHandle(pProcess, &uiHandle));
            // Q14: the lookup fills a plain pointer that a second holder takes over; one holder handed straight to the
            // lookup is read back from the stack after every call, and the code differs from the game's.
            BSScopedHandleRef<TESObjectREFR> spfurniture(LookupRefByHandle(*phFurniture));
            // It counts when the reference is a furniture whose base object is a workbench.
            TESFurniture* pFurniture = 0;
            if (spfurniture && spfurniture->IsFurniture())
                pFurniture = static_cast<TESFurniture*>(spfurniture->pObjectReference);
            bResult = pFurniture && pFurniture->IsWorkbench(spfurniture);
        }
    }
    return bResult;
}
}   // namespace f4m_141255850

// @f4 0x142ac5000
// `dynamic initializer for 'bApplyCameraNodeAnimations_G''   thirdpersonstate.cpp:63
namespace f4m_142ac5010 {
// src: PC_PDB_2019 0x142ac5010: bApplyCameraNodeAnimations_G. One definition, two functions: its dynamic initializer 0x142ac5010 and its atexit
// destructor 0x142bef8d0.
SettingT<INISettingCollection> bApplyCameraNodeAnimations_G("bApplyCameraNodeAnimations:Camera", true);
}   // namespace f4m_142ac5010

// @f4 0x142ac5060
// `dynamic initializer for 'bReturnTo1stPersonFromVanity''   thirdpersonstate.cpp:78
namespace f4m_142ac5070 {
// src: PC_PDB_2019 0x142ac5070: bReturnTo1stPersonFromVanity. One definition, two functions: its dynamic initializer 0x142ac5070 and its atexit
// destructor 0x142bef910.
SettingT<INISettingCollection> bReturnTo1stPersonFromVanity("bReturnTo1stPersonFromVanity:Camera", false);
}   // namespace f4m_142ac5070

// @f4 0x142ac5cc0
// `dynamic initializer for 'fThumbstickZoomSpeed_G''   thirdpersonstate.cpp:46
namespace f4m_142ac5cd0 {
// src: PC_PDB_2019 0x142ac5cd0: fThumbstickZoomSpeed_G. One definition, two functions: its dynamic initializer 0x142ac5cd0 and its atexit
// destructor 0x142beffe0.
SettingT<INISettingCollection> fThumbstickZoomSpeed_G("fThumbstickZoomSpeed:Camera", 0.05f);
}   // namespace f4m_142ac5cd0

// @f4 0x142ac5e10
// `dynamic initializer for 'fVertibirdVanityModeMaxDist_G''   thirdpersonstate.cpp:41
namespace f4m_142ac5e20 {
// src: PC_PDB_2019 0x142ac5e20: fVertibirdVanityModeMaxDist_G. One definition, two functions: its dynamic initializer 0x142ac5e20 and its atexit
// destructor 0x142bf00a0.
SettingT<INISettingCollection> fVertibirdVanityModeMaxDist_G("fVertibirdVanityModeMaxDist:Camera", 2000.0f);
}   // namespace f4m_142ac5e20

// @f4 0x142bef8c0
// `dynamic atexit destructor for 'bApplyCameraNodeAnimations_G''
namespace f4m_142bef8d0 {
// src: PC_PDB_2019 0x142ac5010: bApplyCameraNodeAnimations_G. One definition, two functions: its dynamic initializer 0x142ac5010 and its atexit
// destructor 0x142bef8d0.
SettingT<INISettingCollection> bApplyCameraNodeAnimations_G("bApplyCameraNodeAnimations:Camera", true);
}   // namespace f4m_142bef8d0

// @f4 0x142bef900
// `dynamic atexit destructor for 'bReturnTo1stPersonFromVanity''
namespace f4m_142bef910 {
// src: PC_PDB_2019 0x142ac5070: bReturnTo1stPersonFromVanity. One definition, two functions: its dynamic initializer 0x142ac5070 and its atexit
// destructor 0x142bef910.
SettingT<INISettingCollection> bReturnTo1stPersonFromVanity("bReturnTo1stPersonFromVanity:Camera", false);
}   // namespace f4m_142bef910

// @f4 0x142bef950
// `dynamic atexit destructor for 'f3rdPersonAimDist''
namespace f4m_142bef960 {
// src: PC_PDB_2019 0x142ac50d0: f3rdPersonAimDist. One definition, two functions: its dynamic initializer 0x142ac50d0 and its atexit
// destructor 0x142bef960.
SettingT<INISettingCollection> f3rdPersonAimDist("f3rdPersonAimDist:Camera", 30.0f);
}   // namespace f4m_142bef960

// @f4 0x142bef990
// `dynamic atexit destructor for 'f3rdPersonAimDollySpeed''
namespace f4m_142bef9a0 {
// src: PC_PDB_2019 0x142ac5140: f3rdPersonAimDollySpeed. One definition, two functions: its dynamic initializer 0x142ac5140 and its atexit
// destructor 0x142bef9a0.
SettingT<INISettingCollection> f3rdPersonAimDollySpeed("f3rdPersonAimDollySpeed:Camera", 6.0f);
}   // namespace f4m_142bef9a0

// @f4 0x142bef9d0
// `dynamic atexit destructor for 'f3rdPersonAimFOV''
namespace f4m_142bef9e0 {
// src: PC_PDB_2019 0x142ac51b0: f3rdPersonAimFOV. One definition, two functions: its dynamic initializer 0x142ac51b0 and its atexit
// destructor 0x142bef9e0.
SettingT<INISettingCollection> f3rdPersonAimFOV("f3rdPersonAimFOV:Camera", 50.0f);
}   // namespace f4m_142bef9e0

// @f4 0x142befa10
// `dynamic atexit destructor for 'f3rdPersonAimFOVAnimateSec''
namespace f4m_142befa20 {
// src: PC_PDB_2019 0x142ac5220: f3rdPersonAimFOVAnimateSec. One definition, two functions: its dynamic initializer 0x142ac5220 and its atexit
// destructor 0x142befa20.
SettingT<INISettingCollection> f3rdPersonAimFOVAnimateSec("f3rdPersonAimFOVAnimateSec:Camera", 0.15f);
}   // namespace f4m_142befa20

// @f4 0x142befa50
// `dynamic atexit destructor for 'f3rdPersonPowerArmorCameraAdjust''
namespace f4m_142befa60 {
// src: PC_PDB_2019 0x142ac5290: f3rdPersonPowerArmorCameraAdjust. One definition, two functions: its dynamic initializer 0x142ac5290 and its atexit
// destructor 0x142befa60.
SettingT<INISettingCollection> f3rdPersonPowerArmorCameraAdjust("f3rdPersonPowerArmorCameraAdjust:Camera", -6.0f);
}   // namespace f4m_142befa60

// @f4 0x142befa90
// `dynamic atexit destructor for 'fCameraRecoveryMult_G''
namespace f4m_142befaa0 {
// src: PC_PDB_2019 0x142ac5320: fCameraRecoveryMult_G. One definition, two functions: its dynamic initializer 0x142ac5320 and its atexit
// destructor 0x142befaa0.
SettingT<INISettingCollection> fCameraRecoveryMult_G("fCameraRecoveryMult:Camera", 0.9f);
}   // namespace f4m_142befaa0

// @f4 0x142befad0
// `dynamic atexit destructor for 'fChaseCameraMaxAngle_G''
namespace f4m_142befae0 {
// src: PC_PDB_2019 0x142ac5390: fChaseCameraMaxAngle_G. One definition, two functions: its dynamic initializer 0x142ac5390 and its atexit
// destructor 0x142befae0.
SettingT<INISettingCollection> fChaseCameraMaxAngle_G("fChaseCameraMaxAngle:Camera", 30.0f);
}   // namespace f4m_142befae0

// @f4 0x142befb10
// `dynamic atexit destructor for 'fChaseCameraSpeed_G''
namespace f4m_142befb20 {
// src: PC_PDB_2019 0x142ac5400: fChaseCameraSpeed_G. One definition, two functions: its dynamic initializer 0x142ac5400 and its atexit
// destructor 0x142befb20.
SettingT<INISettingCollection> fChaseCameraSpeed_G("fChaseCameraSpeed:Camera", 10.0f);
}   // namespace f4m_142befb20

// @f4 0x142befb50
// `dynamic atexit destructor for 'fCollisionRecoverySpeed_G''
namespace f4m_142befb60 {
// src: PC_PDB_2019 0x142ac5470: fCollisionRecoverySpeed_G. One definition, two functions: its dynamic initializer 0x142ac5470 and its atexit
// destructor 0x142befb60.
SettingT<INISettingCollection> fCollisionRecoverySpeed_G("fCollisionRecoverySpeed:Camera", 3.0f);
}   // namespace f4m_142befb60

// @f4 0x142befb90
// `dynamic atexit destructor for 'fFreeRotationDialogueSpeed_G''
namespace f4m_142befba0 {
// src: PC_PDB_2019 0x142ac54e0: fFreeRotationDialogueSpeed_G. One definition, two functions: its dynamic initializer 0x142ac54e0 and its atexit
// destructor 0x142befba0.
SettingT<INISettingCollection> fFreeRotationDialogueSpeed_G("fFreeRotationDialogueSpeed:Camera", 0.1f);
}   // namespace f4m_142befba0

// @f4 0x142befbd0
// `dynamic atexit destructor for 'fFreeRotationSpeed_G''
namespace f4m_142befbe0 {
// src: PC_PDB_2019 0x142ac5550: fFreeRotationSpeed_G. One definition, two functions: its dynamic initializer 0x142ac5550 and its atexit
// destructor 0x142befbe0.
SettingT<INISettingCollection> fFreeRotationSpeed_G("fFreeRotationSpeed:Camera", 3.0f);
}   // namespace f4m_142befbe0

// @f4 0x142befc10
// `dynamic atexit destructor for 'fMinCurrentZoom_G''
namespace f4m_142befc20 {
// src: PC_PDB_2019 0x142ac5600: fMinCurrentZoom_G. One definition, two functions: its dynamic initializer 0x142ac5600 and its atexit
// destructor 0x142befc20.
SettingT<INISettingCollection> fMinCurrentZoom_G("fMinCurrentZoom:Camera", 0.0f);
}   // namespace f4m_142befc20

// @f4 0x142befc50
// `dynamic atexit destructor for 'fMouseWheelZoomIncrement_G''
namespace f4m_142befc60 {
// src: PC_PDB_2019 0x142ac5670: fMouseWheelZoomIncrement_G. One definition, two functions: its dynamic initializer 0x142ac5670 and its atexit
// destructor 0x142befc60.
SettingT<INISettingCollection> fMouseWheelZoomIncrement_G("fMouseWheelZoomIncrement:Camera", 0.075f);
}   // namespace f4m_142befc60

// @f4 0x142befc90
// `dynamic atexit destructor for 'fMouseWheelZoomMinDelta_G''
namespace f4m_142befca0 {
// src: PC_PDB_2019 0x142ac56e0: fMouseWheelZoomMinDelta_G. One definition, two functions: its dynamic initializer 0x142ac56e0 and its atexit
// destructor 0x142befca0.
SettingT<INISettingCollection> fMouseWheelZoomMinDelta_G("fMouseWheelZoomMinDelta:Camera", 0.005f);
}   // namespace f4m_142befca0

// @f4 0x142befcd0
// `dynamic atexit destructor for 'fMouseWheelZoomSpeed_G''
namespace f4m_142befce0 {
// src: PC_PDB_2019 0x142ac5750: fMouseWheelZoomSpeed_G. One definition, two functions: its dynamic initializer 0x142ac5750 and its atexit
// destructor 0x142befce0.
SettingT<INISettingCollection> fMouseWheelZoomSpeed_G("fMouseWheelZoomSpeed:Camera", 3.0f);
}   // namespace f4m_142befce0

// @f4 0x142befd10
// `dynamic atexit destructor for 'fOverShoulderCombatAddY_G''
namespace f4m_142befd20 {
// src: PC_PDB_2019 0x142ac57c0: fOverShoulderCombatAddY_G. One definition, two functions: its dynamic initializer 0x142ac57c0 and its atexit
// destructor 0x142befd20.
SettingT<INISettingCollection> fOverShoulderCombatAddY_G("fOverShoulderCombatAddY:Camera", 0.0f);
}   // namespace f4m_142befd20

// @f4 0x142befd50
// `dynamic atexit destructor for 'fOverShoulderCombatPosX_G''
namespace f4m_142befd60 {
// src: PC_PDB_2019 0x142ac5830: fOverShoulderCombatPosX_G. One definition, two functions: its dynamic initializer 0x142ac5830 and its atexit
// destructor 0x142befd60.
SettingT<INISettingCollection> fOverShoulderCombatPosX_G("fOverShoulderCombatPosX:Camera", 0.0f);
}   // namespace f4m_142befd60

// @f4 0x142befd90
// `dynamic atexit destructor for 'fOverShoulderCombatPosZ_G''
namespace f4m_142befda0 {
// src: PC_PDB_2019 0x142ac58a0: fOverShoulderCombatPosZ_G. One definition, two functions: its dynamic initializer 0x142ac58a0 and its atexit
// destructor 0x142befda0.
SettingT<INISettingCollection> fOverShoulderCombatPosZ_G("fOverShoulderCombatPosZ:Camera", 0.0f);
}   // namespace f4m_142befda0

// @f4 0x142befdd0
// `dynamic atexit destructor for 'fOverShoulderMeleeCombatAddY_G''
namespace f4m_142befde0 {
// src: PC_PDB_2019 0x142ac5910: fOverShoulderMeleeCombatAddY_G. One definition, two functions: its dynamic initializer 0x142ac5910 and its atexit
// destructor 0x142befde0.
SettingT<INISettingCollection> fOverShoulderMeleeCombatAddY_G("fOverShoulderMeleeCombatAddY:Camera", 0.0f);
}   // namespace f4m_142befde0

// @f4 0x142befe10
// `dynamic atexit destructor for 'fOverShoulderMeleeCombatPosX_G''
namespace f4m_142befe20 {
// src: PC_PDB_2019 0x142ac5980: fOverShoulderMeleeCombatPosX_G. One definition, two functions: its dynamic initializer 0x142ac5980 and its atexit
// destructor 0x142befe20.
SettingT<INISettingCollection> fOverShoulderMeleeCombatPosX_G("fOverShoulderMeleeCombatPosX:Camera", 0.0f);
}   // namespace f4m_142befe20

// @f4 0x142befe50
// `dynamic atexit destructor for 'fOverShoulderMeleeCombatPosZ_G''
namespace f4m_142befe60 {
// src: PC_PDB_2019 0x142ac59f0: fOverShoulderMeleeCombatPosZ_G. One definition, two functions: its dynamic initializer 0x142ac59f0 and its atexit
// destructor 0x142befe60.
SettingT<INISettingCollection> fOverShoulderMeleeCombatPosZ_G("fOverShoulderMeleeCombatPosZ:Camera", 0.0f);
}   // namespace f4m_142befe60

// @f4 0x142befe90
// `dynamic atexit destructor for 'fOverShoulderOffsetCollisionScalar_G''
namespace f4m_142befea0 {
// src: PC_PDB_2019 0x142ac5a60: fOverShoulderOffsetCollisionScalar_G. One definition, two functions: its dynamic initializer 0x142ac5a60 and its atexit
// destructor 0x142befea0.
SettingT<INISettingCollection> fOverShoulderOffsetCollisionScalar_G("fOverShoulderOffsetCollisionScalar:Camera", 0.3f);
}   // namespace f4m_142befea0

// @f4 0x142befed0
// `dynamic atexit destructor for 'fOverShoulderPosX_G''
namespace f4m_142befee0 {
// src: PC_PDB_2019 0x142ac5ad0: fOverShoulderPosX_G. One definition, two functions: its dynamic initializer 0x142ac5ad0 and its atexit
// destructor 0x142befee0.
SettingT<INISettingCollection> fOverShoulderPosX_G("fOverShoulderPosX:Camera", 0.0f);
}   // namespace f4m_142befee0

// @f4 0x142beff10
// `dynamic atexit destructor for 'fOverShoulderPosZ_G''
namespace f4m_142beff20 {
// src: PC_PDB_2019 0x142ac5b40: fOverShoulderPosZ_G. One definition, two functions: its dynamic initializer 0x142ac5b40 and its atexit
// destructor 0x142beff20.
SettingT<INISettingCollection> fOverShoulderPosZ_G("fOverShoulderPosZ:Camera", 0.0f);
}   // namespace f4m_142beff20

// @f4 0x142beff50
// `dynamic atexit destructor for 'fPitchZoomOutMaxDist_G''
namespace f4m_142beff60 {
// src: PC_PDB_2019 0x142ac5bb0: fPitchZoomOutMaxDist_G. One definition, two functions: its dynamic initializer 0x142ac5bb0 and its atexit
// destructor 0x142beff60.
SettingT<INISettingCollection> fPitchZoomOutMaxDist_G("fPitchZoomOutMaxDist:Camera", 100.0f);
}   // namespace f4m_142beff60

// @f4 0x142beff90
// `dynamic atexit destructor for 'fShoulderDollySpeed_G''
namespace f4m_142beffa0 {
// src: PC_PDB_2019 0x142ac5c20: fShoulderDollySpeed_G. One definition, two functions: its dynamic initializer 0x142ac5c20 and its atexit
// destructor 0x142beffa0.
SettingT<INISettingCollection> fShoulderDollySpeed_G("fShoulderDollySpeed:Camera", 3.0f);
}   // namespace f4m_142beffa0

// @f4 0x142beffd0
// `dynamic atexit destructor for 'fThumbstickZoomSpeed_G''
namespace f4m_142beffe0 {
// src: PC_PDB_2019 0x142ac5cd0: fThumbstickZoomSpeed_G. One definition, two functions: its dynamic initializer 0x142ac5cd0 and its atexit
// destructor 0x142beffe0.
SettingT<INISettingCollection> fThumbstickZoomSpeed_G("fThumbstickZoomSpeed:Camera", 0.05f);
}   // namespace f4m_142beffe0

// @f4 0x142bf0010
// `dynamic atexit destructor for 'fVanityModeMaxDist_G''
namespace f4m_142bf0020 {
// src: PC_PDB_2019 0x142ac5d40: fVanityModeMaxDist_G. One definition, two functions: its dynamic initializer 0x142ac5d40 and its atexit
// destructor 0x142bf0020.
SettingT<INISettingCollection> fVanityModeMaxDist_G("fVanityModeMaxDist:Camera", 150.0f);
}   // namespace f4m_142bf0020

// @f4 0x142bf0050
// `dynamic atexit destructor for 'fVanityModeMinDist_G''
namespace f4m_142bf0060 {
// src: PC_PDB_2019 0x142ac5db0: fVanityModeMinDist_G. One definition, two functions: its dynamic initializer 0x142ac5db0 and its atexit
// destructor 0x142bf0060.
SettingT<INISettingCollection> fVanityModeMinDist_G("fVanityModeMinDist:Camera", 0.0f);
}   // namespace f4m_142bf0060

// @f4 0x142bf0090
// `dynamic atexit destructor for 'fVertibirdVanityModeMaxDist_G''
namespace f4m_142bf00a0 {
// src: PC_PDB_2019 0x142ac5e20: fVertibirdVanityModeMaxDist_G. One definition, two functions: its dynamic initializer 0x142ac5e20 and its atexit
// destructor 0x142bf00a0.
SettingT<INISettingCollection> fVertibirdVanityModeMaxDist_G("fVertibirdVanityModeMaxDist:Camera", 2000.0f);
}   // namespace f4m_142bf00a0

// @f4 0x142bf00d0
// `dynamic atexit destructor for 'fVertibirdVanityModeMinDist_G''
namespace f4m_142bf00e0 {
// src: PC_PDB_2019 0x142ac5e90: fVertibirdVanityModeMinDist_G. One definition, two functions: its dynamic initializer 0x142ac5e90 and its atexit
// destructor 0x142bf00e0.
SettingT<INISettingCollection> fVertibirdVanityModeMinDist_G("fVertibirdVanityModeMinDist:Camera", 975.0f);
}   // namespace f4m_142bf00e0
