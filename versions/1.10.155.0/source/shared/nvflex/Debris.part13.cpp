// @f4 0x140261f20
// std::basic_filebuf<char,std::char_traits<char> >::_Endwrite   fstream:634
#include "f4_common.h"
#include "MemoryManager.h"
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, unsigned*);

inline void operator delete(void* memory) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

#include <fstream>

// src: PC_PDB_2019 0x140261f30
template bool std::basic_filebuf<char, std::char_traits<char> >::_Endwrite();
