#include "havok/source/common/base/algorithm/sort/hksort.h"

namespace hkAlgorithm {

ListElement *_sortList(ListElement *list) {
    if (!list)
        return 0;
    int insize = 1;
    for (;;) {
        ListElement *pListElement = list;
        int nmerges = 0;
        list = 0;
        ListElement **tail = &list;
        while (pListElement) {
            ++nmerges;
            ListElement *pOtherListElement = pListElement;
            int psize;
            for (psize = 0; psize < insize && pOtherListElement; ++psize)
                pOtherListElement = pOtherListElement->next;
            int qsize = insize;
            while (psize > 0 && qsize > 0 && pOtherListElement) {
                ListElement *e;
                if (pListElement <= pOtherListElement) {
                    e = pListElement;
                    pListElement = pListElement->next;
                    --psize;
                } else {
                    e = pOtherListElement;
                    pOtherListElement = pOtherListElement->next;
                    --qsize;
                }
                *tail = e;
                tail = &e->next;
            }
            while (psize > 0) {
                *tail = pListElement;
                tail = &pListElement->next;
                pListElement = pListElement->next;
                --psize;
            }
            while (qsize > 0 && pOtherListElement) {
                *tail = pOtherListElement;
                tail = &pOtherListElement->next;
                pOtherListElement = pOtherListElement->next;
                --qsize;
            }
            pListElement = pOtherListElement;
        }
        *tail = 0;
        if (nmerges <= 1)
            return list;
        insize *= 2;
    }
}

}  // namespace hkAlgorithm
