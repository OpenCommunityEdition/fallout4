#include "bscore/bsstaticarray.h"
#include "bscore/bstarray.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesfilecontainer.h"

namespace { extern BSTArray<const TESFileArray *, BSTArrayHeapAllocator> ArrayA; }
namespace  {
extern BSTArray<const TESFileArray *> ArrayA;
}

const TESFileArray *TESFileArray::AddNew(TESFile *apFile) {
    return GetOrCreate(reinterpret_cast<TESFile *const *>(&apFile), 1);
}

const TESFileArray *TESFileArray::GetFileArrayByIndex(unsigned char aucIndex) {
    if (aucIndex < ArrayA.QSize())
        return ArrayA[aucIndex];
    return 0;
}

TESFileArray::TESFileArray(TESFile *const *appFileA, unsigned int auiSize) : BSStaticArray<TESFile *>(auiSize) {
    for (unsigned int I = 0; I < uiNumElements; ++I)
        (*this)[I] = appFileA[I];
}

TESFileArray::TESFileArray(const BSStaticArray<TESFile *> &arArray, TESFile *apEnd) {
    unsigned int I = arArray.QNumElements() + (apEnd ? 1 : -1);
    SetSize(I);
    unsigned int uisize = 0;
    for (; uisize < arArray.QNumElements(); ++uisize) {
        if (uisize >= I)
            break;
        operator[](uisize) = arArray[uisize];
    }
    if (apEnd)
        operator[](uisize) = apEnd;
}

unsigned int TESFileArray::IndexInArray(TESFile *apFile) const {
    unsigned int I = 0;
    for (; I < uiNumElements; ++I) {
        if (pElements[I] == apFile)
            break;
    }
    return I;
}

bool TESFileArray::Matches(const TESFile *const *appFileA, unsigned int auiSize) const {
    bool bres = QNumElements() == auiSize;
    for (unsigned int I = 0; bres && I < auiSize; ++I)
        bres = (*this)[I] == appFileA[I];
    return bres;
}

bool TESFileArray::operator==(const TESFileArray &arArray) const {
    return Matches(arArray.QBase(), arArray.QNumElements());
}

bool TESFileArray::WouldEqual(const TESFileArray &arArray, TESFile *apLast) const {
    unsigned int I = arArray.uiNumElements;
    bool bres = uiNumElements - 1 == I;
    unsigned int index = 0;
    if (bres) {
        while (bres && index < I) {
            bres = operator[](index) == arArray[index];
            ++index;
        }
        if (bres)
            bres = operator[](index) == apLast;
    }
    return bres;
}

bool TESFileArray::WouldEqualMinusEnd(const TESFileArray &arArray) const {
    bool bResult = uiNumElements == arArray.uiNumElements - 1;
    for (unsigned int i = 0; bResult; ++i) {
        if (i >= uiNumElements)
            return bResult;
        TESFile *pFile = arArray.pElements[i];
        TESFile *pFile2 = pElements[i];
        bResult = pFile2 == pFile;
    }
    return bResult;
}

const TESFileArray *TESFileArray::GetOrCreate(TESFile *const *appFileA, unsigned int auiSize) {
    const TESFileArray *parray = nullptr;
    for (unsigned int I = 0; !parray && I < ArrayA.QSize(); ++I) {
        const TESFileArray *pl = ArrayA[I];
        if (pl->Matches(appFileA, auiSize))
            parray = pl;
    }
    if (!parray) {
        parray = new TESFileArray(appFileA, auiSize);
        ArrayA.Add(parray);
    }
    return parray;
}

TESFile *TESFileContainer::GetMaster(bool abFirst) const {
    TESFile *pfile = 0;
    if (pArray) {
        unsigned int I = 0;
        while (I < pArray->QNumElements()) {
            TESFile *pcheck = (*pArray)[I];
            if (pcheck && pcheck->GetMaster()) {
                pfile = pcheck;
                if (abFirst)
                    break;
            }
            ++I;
        }
    }
    return pfile;
}
