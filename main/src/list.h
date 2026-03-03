#ifndef LIST_H
#define LIST_H

class ListItem {
  private:
    bool _selected;
    char _label[20];
  public:
    void select(bool selected = true);
    ListItem();
    ListItem(const char* name, bool selected = false);

    bool isSelected();
    char* getLabel();
};

#endif