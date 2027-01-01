#pragma once

class Actor;

namespace UIUtils {

void ShowTrainingMenu(Actor *apTrainer);

template <class T, class U>
bool ArraysEqual(const T &arLHS, const U &arRHS) {
    bool equal = arLHS.QSize() == arRHS.QSize();
    for (unsigned int i = 0; equal && i < arLHS.QSize(); ++i)
        equal = arLHS[i] == arRHS[i];
    return equal;
}

}  // namespace UIUtils
