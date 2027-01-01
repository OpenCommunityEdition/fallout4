#include "f4_common.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"

// @f4 0x140397080
// ImageSpaceModifierInstanceForm::UpdateCrossFade   imagespacemodifierinstance.cpp:324
namespace f4m_140397090 {
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        // The holder at the use site releases the reference itself.
    }

    T* m_pObject;
};

class ImageSpaceModifierInstance : public NiRefObject
{
public:
    enum FLAGS
    {
        MENU_IMOD = 8
    };

    bool QFlagSet(FLAGS aeFlag) const { return (uiFlags & aeFlag) != 0; }
    virtual void DeleteThis();

    float fStrength;
    char acUnknown14[0x24 - 0x14];
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x1403986c0 (out of line; declared nothrow because the game's caller has no unwind frame)
template <>
class BSSimpleList<NiPointer<ImageSpaceModifierInstance> >
{
public:
    void Remove(const NiPointer<ImageSpaceModifierInstance>& arItem,
        void (*apDeleteFunc)(BSSimpleList<NiPointer<ImageSpaceModifierInstance> >*, void*) = 0, void* apData = 0) throw(); // Q14: nothrow out-of-line callee

    NiPointer<ImageSpaceModifierInstance> m_item;
    BSSimpleList* m_pkNext;
};

class TES
{
public:
    char unknown000[0xA0];
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > activeImageSpaceModifiers;
};

class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance
{
public:
    static void UpdateCrossFade();
};

extern BSSpinLock DAT_1459d66d8;
extern ImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance;
extern ImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm_pPreviousCrossFadeInstance;
extern float ImageSpaceModifierInstanceForm_fCrossFadeDuration;
extern float ImageSpaceModifierInstanceForm_fCrossFadeAge;
extern float DAT_146721b9c;
extern float DAT_145b5b6d4;
extern TES* tes_f;
extern const float DAT_142c48d60;

// src: PC_PDB_2019 0x140397090
void ImageSpaceModifierInstanceForm::UpdateCrossFade()
{
    DAT_1459d66d8.Lock();
    ImageSpaceModifierInstanceForm* pPrev = ImageSpaceModifierInstanceForm_pPreviousCrossFadeInstance;
    if (ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance || pPrev) {
        if ((ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance && ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance->QFlagSet(ImageSpaceModifierInstance::MENU_IMOD)) || (pPrev && pPrev->QFlagSet(ImageSpaceModifierInstance::MENU_IMOD)))
            ImageSpaceModifierInstanceForm_fCrossFadeAge += DAT_145b5b6d4;
        else
            ImageSpaceModifierInstanceForm_fCrossFadeAge += DAT_146721b9c;
        if (ImageSpaceModifierInstanceForm_fCrossFadeAge > ImageSpaceModifierInstanceForm_fCrossFadeDuration)
            ImageSpaceModifierInstanceForm_fCrossFadeAge = ImageSpaceModifierInstanceForm_fCrossFadeDuration;

        float fFadeIn = ImageSpaceModifierInstanceForm_fCrossFadeDuration > 0.0f ? ImageSpaceModifierInstanceForm_fCrossFadeAge / ImageSpaceModifierInstanceForm_fCrossFadeDuration : DAT_142c48d60;
        float fFadeOut = DAT_142c48d60 - fFadeIn;
        if (pPrev) {
            if (fFadeOut == 0.0f) {
                NiPointer<ImageSpaceModifierInstance> spPrev(pPrev);
                tes_f->activeImageSpaceModifiers.Remove(spPrev);
                if (spPrev.m_pObject) {
                    unsigned int uiRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&pPrev->m_uiRefCount));
                    if (uiRefCount == 0)
                        spPrev.m_pObject->DeleteThis();
                }
                ImageSpaceModifierInstanceForm_pPreviousCrossFadeInstance = 0;
            } else {
                pPrev->fStrength = fFadeOut;
            }
        }
        if (ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance)
            ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance->fStrength = fFadeIn;
    }
    DAT_1459d66d8.Unlock();
}
}   // namespace f4m_140397090

// @f4 0x140397350
// ImageSpaceModifierInstanceTemp::IsExpired   imagespacemodifierinstance.cpp:621
namespace f4m_140397360 {
// src: RTTI for ImageSpaceModifierInstanceTemp, reasoned duration threshold
// query.
uint32_t HasImageSpaceDurationElapsed(const void *instance) {
  const uint8_t *data = static_cast<const uint8_t *>(instance);
  float duration = *reinterpret_cast<const float *>(data + 0x28);
  uint32_t elapsed = 0;
  if (duration != 0.0f) {
    elapsed = duration < *reinterpret_cast<const float *>(data + 0x20);
  }
  return elapsed;
}
}   // namespace f4m_140397360
