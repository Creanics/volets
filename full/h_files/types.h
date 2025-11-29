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

// ===== MENU =========================

typedef void (*ActionFn)();  // Type pour les fonctions d'action
struct MenuItem {
  const char* label;
  ActionFn action;
};

// ===== CONFIG ============================

enum ValueType : uint8_t {
  TYPE_INT,
  TYPE_FLOAT,
  TYPE_INT_ARRAY,
  TYPE_FLOAT_ARRAY,
  TYPE_BTNACTION
};

enum BtnAction : uint8_t {
  NONE = 0,
  OPEN_CLOSE = 1,
  FAVORITE_POSITION = 2,
  MENU = 3
};

// ===== CLICKS ============================

enum ContextType : uint8_t {
  CTX_DEFAULT,
  CTX_MENU,
  CTX_EDIT
};


#endif