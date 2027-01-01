#include <intrin.h>
#include <stdlib.h>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/niskindata.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/tesforms/objects/tesobjecttree_defs.h"

#undef BS_FILE
#define BS_FILE "NiSkinData.cpp"

void NiSkinData::BoneData::SortAndMerge() {
    qsort(m_pkBoneVertData, m_usVerts, 8, BoneVertData::Compare);
    unsigned int uiUniqueVerts = 1;
    for (unsigned int j = 1; j < m_usVerts; ++j) {
        if (m_pkBoneVertData[j - 1].m_usVert != m_pkBoneVertData[j].m_usVert)
            ++uiUniqueVerts;
    }
    if (uiUniqueVerts != m_usVerts) {
        BoneVertData *pkNewBoneVertData = new NiSkinData::BoneVertData[uiUniqueVerts];
        unsigned int uiOld = 0;
        for (unsigned int i = 0; i < uiUniqueVerts; ++i) {
            unsigned short usVert = m_pkBoneVertData[uiOld].m_usVert;
            float fWeight = 0.0f;
            do {
                fWeight += m_pkBoneVertData[uiOld].m_fWeight;
                ++uiOld;
            } while (uiOld < m_usVerts && m_pkBoneVertData[uiOld].m_usVert == usVert);
            pkNewBoneVertData[i].m_usVert = usVert;
            pkNewBoneVertData[i].m_fWeight = fWeight;
        }
        delete[] m_pkBoneVertData;
        m_pkBoneVertData = pkNewBoneVertData;
        m_usVerts = uiUniqueVerts;
    }
}

NiSkinData::BoneVertData::BoneVertData() : m_usVert(0), m_fWeight(0.0f) {}

int NiSkinData::BoneVertData::Compare(const void *pv0, const void *pv1) {
    if (static_cast<const NiSkinData::BoneVertData *>(pv0)->m_usVert < static_cast<const NiSkinData::BoneVertData *>(pv1)->m_usVert)
        return -1;
    return static_cast<const NiSkinData::BoneVertData *>(pv0)->m_usVert > static_cast<const NiSkinData::BoneVertData *>(pv1)->m_usVert;
}

NiSkinData::~NiSkinData() {
    FreeBoneVertData();
    NiSkinData::BoneData *boneData = m_pkBoneData;
    MemoryManager::Instance().Deallocate(boneData);
}

void NiSkinData::FreeBoneVertData() {
    if (m_pkBoneData) {
        for (unsigned int i = 0; i < m_uiBones; ++i) {
            BoneVertData *buffer = m_pkBoneData[i].m_pkBoneVertData;
            MemoryManager::Instance().Deallocate(buffer);
            m_pkBoneData[i].m_pkBoneVertData = 0;
        }
    }
}

void NiSkinData::ComputeBoneBounds(const NiPoint3 *pkVerts) {
    for (unsigned int i = 0; i < m_uiBones; ++i) {
        unsigned int uivertcount = m_pkBoneData[i].m_usVerts;
        if (!uivertcount)
            continue;
        BSScrapArray<NiPoint3> verts(uivertcount);
        for (unsigned int iindex = 0; iindex < uivertcount; ++iindex)
            verts.Add(pkVerts[m_pkBoneData[i].m_pkBoneVertData[iindex].m_usVert]);
        m_pkBoneData[i].m_kBound.ComputeFromData(uivertcount, &verts.GetFirst());
        m_pkBoneData[i].m_kBound.Update(m_pkBoneData[i].m_kBound, m_pkBoneData[i].m_kSkinToBone);
    }
}

void NiSkinData::SortAndMergeBoneData() {
    for (unsigned int i = 0; i < m_uiBones; ++i) {
        BoneData *pkBoneData = &m_pkBoneData[i];
        qsort(pkBoneData->m_pkBoneVertData, pkBoneData->m_usVerts, 8, BoneVertData::Compare);
        unsigned int uiUniqueVerts = 1;
        for (unsigned int j = 1; j < pkBoneData->m_usVerts; ++j) {
            if (pkBoneData->m_pkBoneVertData[j - 1].m_usVert != pkBoneData->m_pkBoneVertData[j].m_usVert)
                ++uiUniqueVerts;
        }
        if (uiUniqueVerts == pkBoneData->m_usVerts)
            continue;
        BoneVertData *pkNewBoneVertData = new NiSkinData::BoneVertData[uiUniqueVerts];
        unsigned int uiSrc = 0;
        for (unsigned int k = 0; k < uiUniqueVerts; ++k) {
            unsigned short usVert = pkBoneData->m_pkBoneVertData[uiSrc].m_usVert;
            float fWeight = 0.0f;
            do {
                fWeight += pkBoneData->m_pkBoneVertData[uiSrc].m_fWeight;
                ++uiSrc;
            } while (uiSrc < pkBoneData->m_usVerts && pkBoneData->m_pkBoneVertData[uiSrc].m_usVert == usVert);
            pkNewBoneVertData[k].m_fWeight = fWeight;
            pkNewBoneVertData[k].m_usVert = usVert;
        }
        delete[] pkBoneData->m_pkBoneVertData;
        pkBoneData->m_pkBoneVertData = pkNewBoneVertData;
        pkBoneData->m_usVerts = uiUniqueVerts;
    }
}

namespace CreateNS_NiSkinData {

NiObject *Create() {
    return NiSkinData::CreateObject();
}

}  // namespace CreateNS_NiSkinData

NiObject *NiSkinData::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_SKIN, true, BS_FILE, 252);
    return new NiSkinData;
}

void NiSkinData::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
}

bool NiSkinData::RegisterStreamables(NiStream &kStream) {
    bool bResult = NiObject::RegisterStreamables(kStream);
    return bResult != false;
}

bool NiSkinData::IsEqual(NiObject *pkObject) {
    if (!NiObject::IsEqual(pkObject))
        return false;
    NiSkinData *pkData = static_cast<NiSkinData *>(pkObject);
    if (m_kRootParentToSkin != pkData->m_kRootParentToSkin)
        return false;
    if (m_uiBones != pkData->m_uiBones)
        return false;
    for (unsigned int i = 0; i < m_uiBones; ++i) {
        BoneData *pkBoneData = &m_pkBoneData[i];
        BoneData *pkOtherBoneData = &pkData->m_pkBoneData[i];
        if (pkBoneData->m_kSkinToBone != pkOtherBoneData->m_kSkinToBone)
            return false;
        if (pkBoneData->m_kBound != pkOtherBoneData->m_kBound)
            return false;
        if (pkBoneData->m_usVerts != pkOtherBoneData->m_usVerts)
            return false;
        unsigned int v = pkBoneData->m_usVerts;
        unsigned int j = 0;
        if (v) {
            unsigned int nVerts = v;
            do {
                if (pkBoneData->m_pkBoneVertData[j].m_usVert != pkOtherBoneData->m_pkBoneVertData[j].m_usVert)
                    return false;
                if (pkBoneData->m_pkBoneVertData[j].m_fWeight != pkOtherBoneData->m_pkBoneVertData[j].m_fWeight)
                    return false;
                ++j;
            } while (j < nVerts);
        }
    }
    return true;
}
