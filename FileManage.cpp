#include "FileManage.h"

bool FileManage::extractFileContents() {
  std::fstream file(this->fileName, std::ios::out | std::ios::in | std::ios::app);
  if (!file) {
    return false;
  }
  else {
    // this is a good place to switch the default "fileContents" from being a string to being processed line by line so that the filebuffer can index easier and more efficient
    std::string line;
    while (std::getline(file, line)) {
        fileContents.append(line);
        fileContents.append(" ");
    }
    return true;
  }
}

FileManage::FileManage() : currentPath(std::filesystem::current_path()), fileContents("") {
  std::filesystem::path tempPath(currentPath.string() + "/file.txt");
  if (std::filesystem::exists(tempPath)) {
    for (int i = 0; i < 10; i++) {
      std::filesystem::path possibleFile = currentPath.string() + "/file.txt(" + std::to_string(i) +")";
      if (std::filesystem::exists(possibleFile)) {
        continue;
      }
      else {
        fileName = currentPath.string() + "/file.txt(" + std::to_string(i) + ")";
        std::ofstream file(fileName, std::ios::app | std::ios::out);
        file.close();
        break;
      }
    }
  }
  else {
    fileName = currentPath.string() + "/file.txt";
    std::ofstream file(fileName, std::ios::app | std::ios::out);
    file.close();
  }
}
// 06/29/2026:this is weird architecture decision, user should be able to enter an existing filename to edit a file; in other words if the file is found to exist, just open that file and edit it instead of having
// to create a whole new one.TODO Edit this constructor function as well as the other overloaded constructor to check to see if the file is found - if it is just edit that file... onus is on the developer
// to be able to differentiate between overloaded constructors to either create a new file or edit one that is existing...
FileManage::FileManage(std::string someFileName) : currentPath(std::filesystem::current_path()), fileContents(""), fileName(std::filesystem::current_path().string() + someFileName) {
  std::filesystem::path tempPath(currentPath.string() + someFileName);
  if (std::filesystem::exists(tempPath)) {
    std::cout << "Editing existing file\n" + someFileName;
    std::ofstream file(someFileName, std::ios::app | std::ios::out);
    if (!file) {
      throw std::runtime_error("Error opening file");
    }
    else {
      std::ifstream someFile(someFileName, std::ios::in);
      std::string line;
      while (getline(someFile, line)) {
          fileContents += line + "\n";
          }
    }
    file.close();
  }
  else {
    std::ofstream file(someFileName, std::ios::app | std::ios::out);
    if (!file) {
      throw std::runtime_error("Error opening file");
    }
    file.close();
  }
  /*
  if (std::filesystem::exists(tempPath)) {
    for (int i = 0; i < 10; i++) {
      std::filesystem::path possibleFile = currentPath.string() + someFileName + "(" + std::to_string(i) +")";
      if (std::filesystem::exists(possibleFile)) {
        continue;
      }
      else {
        fileName = currentPath.string() + "/" someFileName + "(" + std::to_string(i) + ")";
        std::ofstream file(fileName, std::ios::app | std::ios::out);
        file.close();
        break;
      }
    }
  }
  else {
    fileName = currentPath.string() + someFileName;
    std::ofstream file(fileName, std::ios::app | std::ios::out);
    file.close();
  }
  */
}
// this is the other constructor to edit in the last comment
FileManage::FileManage(std::string someFileName, std::string someFileContents) : FileManage(std::string someFileName), currentPath(std::filesystem::current_path()), fileName(currentPath.string() + someFileName) {
  std::ofstream file(fileName, std::ios::app | std::ios::out);
  if (!file) {
    throw std::runtime_error("Error opening file");
  }
  else {
    file << someFileContents;
  }
  this->fileContents = someFileContents;
}
bool FileManage::appendToEof(std::string userInput) {
  std::ofstream file(this->fileName, std::ios::app | std::ios::out);
  if (!file) {
    return false;
  }
  else {
    file.seekp(std::ios::ate);
    file << userInput;
    return true;
  }
}
bool FileManage::appendToPos(int letterPos, std::string userInput) {
  extractFileContents();
  fileContents.insert(letterPos, userInput);
  std::ofstream file(this->fileName, std::ios::out | std::ios::trunc);
  if (!file) {
    return false;
  }
  else {
    file << fileContents;
    return true;
  }
}
bool FileManage::setFilePath(std::string path) {
  std::filesystem::path tempPath(path);
  this->currentPath = tempPath;
  if (currentPath == tempPath) {
    return true;
  }
  else {
    return false;
  }
}
// TODO finish this function - setting a filename... this can be used when a user wants to edit the filename
void FileManage::setFileName(std::string someFileName) {
  std::cout << fileName << "\n";
}
void FileManage::getFileName() {
    std::cout << fileName << "\n";
}
void FileManage::getFilePath() {
  std::cout << this->fileName << "\n";
}
// this is a big one that I would have to change because of the way that it is being parsed into a string
bool FileManage::readFileContents() {
  std::ifstream file(this->fileName, std::ios::in);
  if (!file) {
    return false;
  }
  else {
    std::string line;
    while (std::getline(file, line)) {
      std::cout << line << "\n";
    }
    return true;
  }
}
