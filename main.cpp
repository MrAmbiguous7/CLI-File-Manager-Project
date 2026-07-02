#include <iostream>
#include <string>
#include <filesystem>
#include "FileManage.h"

enum userOptions {QUIT, CREATE, SAVE, EDIT, DELETE, CREATEOPEN, PRINTDIRECTORY, DIRECTORYCONTENTS};
int userMenu();



int main() {
  bool userChoice = true;
  while (userChoice) {
      switch (userMenu()) {
        { case QUIT:
              std::cout << "Have a good Day!\n";
              userChoice = false;
              break;
          }
          {case CREATE:
              std::string possibleFileName;
              std::cout << "Input name for file or enter y for name to be 'New File' : ";
              getline(std::cin, possibleFileName);
              if (possibleFileName == "y") {
                  FileManage file;
                  std::cout << "New file : "; 
                  file.getFileName();
              }
              // this uses deprecated version of overloaded Filemanage constructor with the filename being added as an argument, it 
              else {
                  FileManage file(possibleFileName);
                  std::cout << "New file : ";
                  file.getFileName();
              }
              break;
          }
          {case SAVE:
              std::cout << "save\n";
              break;
          }
          {case EDIT:
              std::cout << "open\n";
              break;
          }
          {case DELETE:
              std::cout << "delete\n";
              break;
          }
          {case CREATEOPEN:
              std::string possibleFileName;
              std::string initialUserInput;
              std::cout << "Input name for file or enter y for name to be 'New File' : ";
              getline(std::cin, possibleFileName);
              if (possibleFileName == "y") {
                  std::cout << "Type initial input: ";
                  getline(std::cin, initialUserInput);
                  FileManage file();
                  std::cout << "New file: "; 
                  file.getFileName();
                  file.appendToEof(initialUserInput);
                  std::cout << "With contents: ";
                  file.readFileContents();
              }
              else {
                  std::cout << "Type initial input: ";
                  getline(std::cin, initialUserInput);
                  FileManage file(possibleFileName);
                  std::cout << "New file : ";
                  file.getFileName();
                  std::cout << "With contents: ";
                  file.readFileContents();
              }
              std::cout << "create/open\n";
              break;
          }
          {case PRINTDIRECTORY:
              std::cout << std::filesystem::current_path();
              break;
          }
          {case DIRECTORYCONTENTS:
            try {
              for (const auto& entry : std::filesystem::directory_iterator(std::filesystem::current_path())) {
                std::cout << entry.path().stem().string() << std::endl;
              }
            }
            catch (std::filesystem::filesystem_error& e){
              std::cerr << e.what() << std::endl;
              return 1;
            }
            return 0; 
            break;
    }
    }
  }
}


int userMenu() {
    std::string userChoice;
    std::cout << "\n0. Quit program\n" <<
              "1. Create a file\n" <<
              "2. Save a file\n" <<
              "3. Open a file and edit (specify cursor position)\n" <<
              "4. Delete a file\n" <<
              "5. Create and open for writing\n" <<
              "6. Print current directory\n" <<
              "7. Print directory contents\n";
    getline(std::cin, userChoice);
    return std::stoi(userChoice);
}
