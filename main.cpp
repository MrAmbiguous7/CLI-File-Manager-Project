#include <iostream>
#include <string>
#include <filesystem>
#include "FileManage.h"
#include "UserMenu.h"



int main() {
  UserMenu one;
  one.displayMenu();
  MenuOption personChoice = one.getUserChoice();
  one.parseUserChoice(personChoice);
}


