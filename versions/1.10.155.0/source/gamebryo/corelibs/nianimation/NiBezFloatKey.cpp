#include <string.h>
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nibezfloatkey.h"
#include "gamebryo/corelibs/nianimation/nibezfloatkey.local.h"
#include "gamebryo/corelibs/nianimation/nifloatkey.h"
#include "gamebryo/corelibs/nianimation/niinterpscalar.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

extern int NiBezFloatKeyautoloaderresult;

NiBezFloatKeyautoloader::NiBezFloatKeyautoloader() {
    NiBezFloatKeyautoloaderresult = NiBezFloatKey::RegisterLoader();
}

void NiBezFloatKey::RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType) {
    NiAnimationKey::ms_interps[eType + eContent * 3 * 2] = Interpolate;
    NiAnimationKey::ms_curves[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_equals[eType + eContent * 3 * 2] = Equal;
    NiAnimationKey::ms_interpd1s[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_fillderived[eType + eContent * 3 * 2] = FillDerivedVals;
    NiAnimationKey::ms_interpd2s[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_inserts[eType + eContent * 3 * 2] = Insert;
}

void NiBezFloatKey::FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char) {
}

bool NiBezFloatKey::Equal(const NiAnimationKey &key0, const NiAnimationKey &key1) {
    if (!NiFloatKey::Equal(key0, key1))
        return false;
    return static_cast<const NiBezFloatKey &>(key0).m_fInTan == static_cast<const NiBezFloatKey &>(key1).m_fInTan
        && static_cast<const NiBezFloatKey &>(key0).m_fOutTan == static_cast<const NiBezFloatKey &>(key1).m_fOutTan;
}

void NiBezFloatKey::Interpolate(float fTime, const NiAnimationKey *pKey0, const NiAnimationKey *pKey1, void *pResult) {
    float y = pKey0[1].GetTime();
    float w = pKey0[3].GetTime();
    float v = pKey1[1].GetTime();
    float z = pKey1[2].GetTime();
    static_cast<NiBezFloatKey *>(pResult)->SetTime(NiInterpScalar::Bezier(fTime, y, w, v, z));
}

void NiBezFloatKey::Copy(NiAnimationKey *pkNewKey, const NiAnimationKey *pkOrigKey) {
    pkNewKey->SetTime(pkOrigKey->GetTime());
    pkNewKey[1].SetTime(pkOrigKey[1].GetTime());
    pkNewKey[2].SetTime(pkOrigKey[2].GetTime());
    pkNewKey[3].SetTime(pkOrigKey[3].GetTime());
}

void NiBezFloatKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *rbx = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(rbx);
    }
}

bool NiBezFloatKey::Insert(float fTime, NiAnimationKey *&pkKeys, unsigned int &uiNumKeys) {
    NiAnimationKey *pkBezFloatKeys = pkKeys;
    unsigned int uiInsertAt = 0;
    if (OkayToInsert(fTime, pkBezFloatKeys, uiNumKeys, uiInsertAt, 16)) {
        NiBezFloatKey *pkNewKeys = new NiBezFloatKey[uiNumKeys + 1];
        unsigned int uiByteSize = static_cast<unsigned __int64>(uiNumKeys + 1) * 16;
        BSmemcpy(pkNewKeys, uiByteSize, pkBezFloatKeys, static_cast<unsigned __int64>(uiInsertAt) * 16);
        if (uiNumKeys > uiInsertAt) {
            uiByteSize = static_cast<unsigned __int64>(uiNumKeys - uiInsertAt) * 16;
            BSmemcpy(&pkNewKeys[uiInsertAt + 1], uiByteSize, &static_cast<NiBezFloatKey *>(pkBezFloatKeys)[uiInsertAt], uiByteSize);
        }
        float f = GenInterpDefault(fTime, static_cast<NiFloatKey *>(pkBezFloatKeys), BEZKEY, uiNumKeys, 16);
        NiBezFloatKey *pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_fValue = f;
        pkNewKey->SetInTan(0.0f);
        pkNewKey->SetOutTan(0.0f);
        if (uiInsertAt && uiInsertAt != uiNumKeys) {
            NiBezFloatKey *pkLastKey = &pkNewKeys[uiInsertAt - 1];
            float fLastValue = pkLastKey->GetValue();
            float fLastTime = pkLastKey->GetTime();
            float fLastOut = pkLastKey->m_fOutTan;
            float fNextIn = pkNewKey->GetValue();
            float fCurrentIn = pkNewKey->GetTime();
            float fNextValue = 0.0f;
            float fCurrentOut = 0.0f;
            NiBezFloatKey *pkNextKey = &pkNewKeys[uiInsertAt + 1];
            float fNextTime = pkNextKey->GetValue();
            float fValue = pkNextKey->GetTime();
            float fOtherNextIn = pkNextKey->m_fInTan;
            NiInterpScalar::AdjustBezier(fLastValue, fLastTime, fLastOut, fNextTime, fValue, fOtherNextIn, fCurrentIn, fNextIn,
                fNextValue, fCurrentOut);
            pkLastKey->SetOutTan(fLastOut);
            pkNewKey->SetInTan(fNextValue);
            pkNewKey->SetOutTan(fCurrentOut);
            pkNextKey->SetInTan(fOtherNextIn);
        }
        ++uiNumKeys;
        delete[] pkBezFloatKeys;
        pkKeys = pkNewKeys;
        return true;
    }
    return false;
}

void NiBezFloatKey::LoadBinary(NiStream &stream) {
    NiFloatKey::LoadBinary(stream);
    NiStreamLoadBinary(stream, m_fInTan);
    NiStreamLoadBinary(stream, m_fOutTan);
}

void NiBezFloatKey::SaveBinary(NiStream &stream, NiAnimationKey *pkKey) {
    NiFloatKey::SaveBinary(stream, pkKey);
    NiStreamSaveBinary(stream, pkKey[2]);
    NiStreamSaveBinary(stream, pkKey[3]);
}
