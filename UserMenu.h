#include <iostream>
#include <string>
#include <filesystem>
#include "FileManage.h"


#ifndef USERMENU_H
#define USERMENU_H


class UserMenu {
  private:
    bool isRunning = true;
  public:
    enum class MenuOption {QUIT, CREATE, SAVE, EDIT, DELETE, 
                        CREATEOPEN, PRINTDIRECTORY, DIRECTORYCONTENTS};
    void parseUserChoice(MenuOption choice);
    void displayMenu();
    MenuOption getUserChoice();
};



#endif



