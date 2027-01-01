#include "f4_common.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>


// 1.10.163: 0x140ecf290
namespace f4m_140ecf290 {
struct Node_140ecf290
{
    char pad[0x128];
    void** children;        // 0x128
    uint16_t pad130;
    uint16_t childCount;    // 0x132
};

struct Args_140ecf290
{
    void* a;
    void** b;
    void** c;
    void** d;
};

void FUN_140e9fd60(void* a, void* child, void* b, void* c, void* d);

int FUN_140ecf290(Node_140ecf290* node, Args_140ecf290* args)
{
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= node->childCount)
            done = true;
        else
        {
            void* child = node->children[i];
            if (child)
                FUN_140e9fd60(args->a, child, *args->b, *args->c, *args->d);
            ++i;
        }
    }
    return 1;
}
}   // namespace f4m_140ecf290
