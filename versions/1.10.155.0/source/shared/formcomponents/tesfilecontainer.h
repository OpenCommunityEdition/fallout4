#pragma once
#include "bscore/bsstaticarray.h"

class TESFile;
class TESFileArray;
class TESFileContainer;

class TESFileArray : public BSStaticArray<TESFile *> {
public:
    static const TESFileArray * GetFileArrayByIndex(unsigned char aucIndex);
    static unsigned char GetIndexOf(const TESFileArray * apFileArray);
protected:
    const TESFileArray * Add(TESFile * apFile) const;
    bool IsInArray(TESFile * apFile) const;
    const TESFileArray * Remove(TESFile * apFile) const;
    const TESFileArray * RemoveNonMasters() const;
    static const TESFileArray * AddNew(TESFile * apFile);
    unsigned int IndexInArray(TESFile * apFile) const;
    TESFile * GetFile(int aiIndex) const;
private:
    TESFileArray(TESFile * const * arArray, unsigned int apEnd);
    TESFileArray(const BSStaticArray<TESFile *> & arArray, TESFile * apEnd);
    TESFileArray(unsigned int);
    bool operator==(const TESFileArray & arArray) const;
    bool Matches(const TESFile * const * appFileA, unsigned int auiSize) const;
    bool WouldEqual(const TESFileArray & arArray, TESFile * apLast) const;
    bool WouldEqualMinusEnd(const TESFileArray & arArray) const;
    static const TESFileArray * GetOrCreate(TESFile * const * appFileA, unsigned int auiSize);
};

class TESFileContainer {
public:
    TESFileContainer(const TESFileArray *);
    TESFileContainer();
    bool IsInArray(TESFile * apFile) const;
    unsigned int GetFileCount() const;
    void Set(const TESFileContainer &);
    bool IsEmpty();
    static void KillAll();
    void Add(TESFile * apFile);
    void Remove(TESFile *);
    void RemoveLast();
    void RemoveAll();
    void RemoveNonMasters();
    TESFile * GetFile(int aiIndex) const;
    TESFile * GetMaster(bool abFirst) const;
    unsigned char GetIndexOf() const;
protected:
    const TESFileArray * pArray;  // 0x0
};
