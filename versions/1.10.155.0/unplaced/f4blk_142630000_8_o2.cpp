#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include <new>


// 1.10.163: 0x142638070
namespace f4m_142638070 {
struct bnet_UgcAuthor {  // src: PDB 1.10.155
    void* field_00;
    void* field_08;
    void* field_10;
    char pad_18[0x30];
};

struct bnet_vector_UgcAuthor {  // src: PDB 1.10.155
    bnet_UgcAuthor* start;
    bnet_UgcAuthor* end;
};

typedef void (*FreeFn)(void*);
extern FreeFn DAT_1465a34c0;

void FUN_142638070(bnet_vector_UgcAuthor* pVector) {  // src: PDB 1.10.155 std::vector<bnet::UgcAuthor,...>::clear
    bnet_UgcAuthor* end = pVector->end;
    bnet_UgcAuthor* start = pVector->start;
    if (start != end) {
        do {
            if (start != NULL && start->field_00 != NULL) {
                DAT_1465a34c0(start->field_00);
                start->field_00 = NULL;
                start->field_08 = NULL;
                start->field_10 = NULL;
            }
            start++;
        } while (start != end);
        pVector->end = pVector->start;
    } else {
        pVector->end = start;
    }
}
}   // namespace f4m_142638070
