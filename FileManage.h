#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <sstream>
#include <fstream>
#include <exception>
#ifndef FILEMANAGE_H
#define FILEMANAGE_H

// new overhaul to seperate different jobs into different classes from the 'FileManage' class
// FileBuffer class will have access to the text inside file, and will be responsible mainly to
// have an index for the entire file based on lines, and will have the low level code to be able
// to create a line, delete a line, clear the entire file (delete it all) and will be managed
// by the editor class
//
// Editor class will be able to set the filepath, edit the file name, and will be responsible
// for the buffer, meaning it will be able to send saves to a seperate class, depending on user
// choice. It will also be able to talk with the FileManage (which deals with lower level code) to
// create new files, meaning the Editor class is mainly an interfacing class
class FileManage {
private:
  std::string fileName;
  std::string fileContents;
  std::filesystem::path currentPath = std::filesystem::current_path();
  bool extractFileContents();
public:
  FileManage();
  FileManage(std::string someFileName);
  FileManage(std::string someFileName, std::string someFileContents);
  bool appendToEof(std::string userInput);
  bool appendToPos(int letterPos, std::string userInput);
  bool setFilePath(std::string path);
  void setFileName(std::string someFileName);
  void getFileName();
  void getFilePath();
  bool readFileContents();
  ~FileManage() = default;
};


#endif
