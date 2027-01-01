#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418a51e0
// hkbReferencePoseGenerator::generate   hkbreferenceposegenerator.cpp:53
namespace f4m_1418a51f0 {
struct Chain_1418a51f0 {
    char unk00[0x30];        
    uint32_t unk30;          
    uint32_t unk34;          
    void* unk38;             
};

struct Leaf_1418a51f0 {
    char unk00[0x14];        
    int16_t unk14;           
};

struct Table30_1418a51f0 {
    Leaf_1418a51f0* leaf;    
};

struct BranchNode_1418a51f0 {
    char unk00[0x20];        
    Chain_1418a51f0* chain;  
};

struct Holder_1418a51f0 {
    char unk00[0x30];                 
    Table30_1418a51f0* table;         
    char unk38[0x40];                 
    BranchNode_1418a51f0* branch;     
};

struct FirstArg_1418a51f0 {
    char unk00[0x88];        
    Chain_1418a51f0* chain;  
};

void hkbReferencePoseGeneratorUtils_generateInternal(const char* data, void* value, uint32_t flags);

void hkbReferencePoseGenerator_generate(FirstArg_1418a51f0* first, Holder_1418a51f0** second)
{
    Chain_1418a51f0* chain = first->chain;
    if (!chain)
        chain = (*second)->branch->chain;

    Holder_1418a51f0* holder = *second;
    uint32_t flags = chain->unk30;
    void* value = chain->unk38;
    Table30_1418a51f0* table = holder->table;
    Leaf_1418a51f0* leaf = table->leaf;
    const char* data = (const char*)leaf + (int64_t)leaf->unk14;

    return hkbReferencePoseGeneratorUtils_generateInternal(data, value, flags);
}
}   // namespace f4m_1418a51f0
