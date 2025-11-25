#ifndef TYPES_H
#define TYPES_H

template<typename T>
struct IsInt {
    static const bool value = false;
};

template<>
struct IsInt<int> {
    static const bool value = true;
};

template<typename T>
bool isInt(const T&) {
    return IsInt<T>::value;
}

// template<typename T>
// bool isInt(const T&) {
//     return std::is_same<T, int>::value;
// }

// ===== MENU =========================
typedef void (*ActionFn)();  // Type pour les fonctions d'action
struct MenuItem {
  const char* label;
  ActionFn action;
};




#endif