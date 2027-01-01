#pragma once
#include "bscore/bstarray.h"

class BGSSaveLoadFile;
class BGSSaveLoadHistory;
class BSTArrayHeapAllocator;

class BGSSaveLoadHistory {
    BGSSaveLoadHistory(const BGSSaveLoadHistory &);
public:
    BGSSaveLoadHistory();
    ~BGSSaveLoadHistory();
    void Clear(bool abFreeMemory);
    void AddNote(const char * apNote, ...);
    void AddNoteVarArgs(const char * apNote, char * aVarList);
    void Save(BGSSaveLoadFile * apFile);
    void Load(BGSSaveLoadFile * apFile);
    void Rewind(unsigned int aiCount);
    void AddHistory(BGSSaveLoadHistory * apHistory);
    unsigned int GetCount();
    const char * GetNote(unsigned int aiIndex);
    void Swap(BGSSaveLoadHistory & arRhs);
private:
    const BGSSaveLoadHistory & operator=(const BGSSaveLoadHistory &);
protected:
    BSTArray<char *, BSTArrayHeapAllocator> Notes;  // 0x0
};
