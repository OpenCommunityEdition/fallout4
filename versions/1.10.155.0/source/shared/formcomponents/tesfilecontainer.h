#pragma once
#include "bscore/bsstaticarray.h"

class TESFile;
class TESFileArray;
class TESFileContainer;

class TESFileArray : public BSStaticArray<TESFile *> {
    friend class TESFileContainer;

public:
    static const TESFileArray *GetFileArrayByIndex(unsigned char aucIndex);
    static unsigned char GetIndexOf(const TESFileArray *apFileArray);
protected:
    const TESFileArray *Add(TESFile *apFile) const;
    bool IsInArray(TESFile *apFile) const { return IndexInArray(apFile) != QNumElements(); }
    const TESFileArray *Remove(TESFile *apFile) const;
    const TESFileArray *RemoveNonMasters() const;
    static const TESFileArray *AddNew(TESFile *apFile);
    unsigned int IndexInArray(TESFile *apFile) const;
    // Any index outside the array, such as -1, means the last file.
    TESFile *GetFile(int aiIndex) const {
        int icount = QNumElements();
        if (icount > 0) {
            if (aiIndex < 0 || aiIndex >= icount)
                aiIndex = icount - 1;
            return (*this)[aiIndex];
        }
        return 0;
    }
private:
    TESFileArray(TESFile *const *arArray, unsigned int apEnd);
    TESFileArray(const BSStaticArray<TESFile *> &arArray, TESFile *apEnd);
    TESFileArray(unsigned int);
    bool operator==(const TESFileArray &arArray) const;
    bool Matches(const TESFile *const *appFileA, unsigned int auiSize) const;
    bool WouldEqual(const TESFileArray &arArray, TESFile *apLast) const;
    bool WouldEqualMinusEnd(const TESFileArray &arArray) const;
    static const TESFileArray *GetOrCreate(TESFile *const *appFileA, unsigned int auiSize);
};

class TESFileContainer {
public:
    TESFileContainer(const TESFileArray *);
    TESFileContainer() : pArray(0) {}
    bool IsInArray(TESFile *apFile) const { return pArray ? pArray->IsInArray(apFile) : false; }
    unsigned int GetFileCount() const { return pArray ? pArray->QNumElements() : 0; }
    void Set(const TESFileContainer &);
    bool IsEmpty();
    static void KillAll();
    void Add(TESFile *apFile) { pArray = pArray ? pArray->Add(apFile) : TESFileArray::AddNew(apFile); }
    void Remove(TESFile *);
    void RemoveLast() {
        if (pArray)
            pArray = pArray->Remove((*pArray)[pArray->QNumElements() - 1]);
    }
    void RemoveAll() { pArray = 0; }
    void RemoveNonMasters() {
        if (pArray)
            pArray = pArray->RemoveNonMasters();
    }
    TESFile *GetFile(int aiIndex) const { return pArray ? pArray->GetFile(aiIndex) : 0; }
    TESFile *GetMaster(bool abFirst) const;
    unsigned char GetIndexOf() const;
protected:
    const TESFileArray *pArray;
};
