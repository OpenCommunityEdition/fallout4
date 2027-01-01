template <class T, class U>
void CombatBehaviorComposite<T, U>::Enter() {
    T::Enter();
    if (T::GetThread()->QUpdating())
        U::Enter();
}

template <class T, class U>
void CombatBehaviorComposite<T, U>::Update() {
    T::Update();
    if (T::GetThread()->QUpdating())
        U::Update();
}

template <class T, class U>
void CombatBehaviorComposite<T, U>::Abort() {
    T::Abort();
    if (T::GetThread()->QUpdating())
        U::Abort();
}

template <class T, class U>
void CombatBehaviorComposite<T, U>::Exit() {
    T::Exit();
    U::Exit();
}

template <class T, class U>
void CombatBehaviorComposite<T, U>::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    T::SaveGame(apSaveGameBuffer);
    U::SaveGame(apSaveGameBuffer);
}

template <class T, class U>
void CombatBehaviorComposite<T, U>::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    T::LoadGame(apLoadGameBuffer);
    U::LoadGame(apLoadGameBuffer);
}

template <class T, class U>
void CombatBehaviorComposite<T, U>::DisplayDebugText(const CombatDebugText &arDebugText) const {
    T::DisplayDebugText(arDebugText);
    U::DisplayDebugText(arDebugText);
}
