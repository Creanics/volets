#ifndef LIST_H
#define LIST_H

class ListItem {
  private:
    bool _selected;
    char _label[20];
  public:
    void select(bool selected = true);
    ListItem();
    ListItem(const char* name, bool selected);

    bool isSelected();
    char* getLabel();
};


#define MAX_ITEMS 10

class List {
private:
    ListItem items[MAX_ITEMS];
    int size;
  public:
    List(const char* values[], int size, int selectedIndex)
      : size(size)
    {
      for (int i = 0; i < size && i < MAX_ITEMS; i++) {
        bool isSelected = (i == selectedIndex) || (selectedIndex > size - 1 && i == 0);
        items[i] = ListItem(values[i], isSelected);
      }
  }
};

#endif