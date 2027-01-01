#pragma once
#include "bsaudio/bsaudio.h"
#include "bscore/bstsmallarray.h"
#include "bsresource/bsresourceid.h"
#ifdef BETAVERSION
#include "bssystem/bsfixedstring.h"
#endif

class BSISoundCategory;
class BSISoundOutputModel;
template <class T> class BSScrapArray;

class BSISoundDescriptor {
public:
    struct BSIPlaybackCharacteristics {
        virtual ~BSIPlaybackCharacteristics() {}
        virtual char GetFrequencyShift() const = 0;
        virtual unsigned char GetFrequencyVariance() const = 0;
        virtual unsigned char GetPriority() const = 0;
        virtual unsigned short GetStaticAttenuation() const = 0;
        virtual unsigned char GetStaticAttenuationVariancedB() const = 0;
    };
    struct Resolution {
    private:
        Resolution(const BSISoundDescriptor::Resolution &);
    public:
        Resolution();
        void CopyTo(BSISoundDescriptor::Resolution & arkOther) const;
    private:
        BSISoundDescriptor::Resolution & operator=(const BSISoundDescriptor::Resolution &);
    public:
        BSResource::ID File;  // 0x0
#ifdef BETAVERSION
        BSFixedString DebugName;  // 0x10
#endif
        unsigned int uiSourceID;  // 0xc
        unsigned int uiAlternateID;  // 0x10
        unsigned int uiFlags;  // 0x14
        const BSISoundDescriptor::BSIPlaybackCharacteristics * pPlayback;  // 0x18
        const BSISoundOutputModel * pOutput;  // 0x20
        const BSISoundCategory * pCategory;  // 0x28
        BSTSmallArray<BSAudioMonitor::Request, 3> MonitorsA;  // 0x30
    };
    struct ExtraResolutionData {
        ExtraResolutionData(unsigned int auiTypeID, void * apPayload) : uiTypeID(auiTypeID), pPayload(apPayload) {}
        unsigned int uiTypeID;  // 0x0
        void * pPayload;  // 0x8
    };
    virtual ~BSISoundDescriptor() {}
protected:
    virtual bool DoResolve(BSISoundDescriptor::Resolution &, float, BSISoundDescriptor::ExtraResolutionData *) const = 0;
    virtual bool DoMultiResolve(BSScrapArray<BSISoundDescriptor::Resolution> &, BSISoundDescriptor::ExtraResolutionData *) const = 0;
    virtual bool DoAudibilityTest(float) const = 0;
    virtual bool DoGetMultiResolves() const = 0;
public:
    bool Resolve(BSISoundDescriptor::Resolution & arResolution, float afDistance, BSISoundDescriptor::ExtraResolutionData * apData) const {
        return DoResolve(arResolution, afDistance, apData);
    }
    bool MultiResolve(BSScrapArray<BSISoundDescriptor::Resolution> & arResolutionA, BSISoundDescriptor::ExtraResolutionData * apData) const {
        return DoMultiResolve(arResolutionA, apData);
    }
    bool AudibilityTest(float afDistance) const { return DoAudibilityTest(afDistance); }
    bool GetMultiResolves() const { return DoGetMultiResolves(); }
};
