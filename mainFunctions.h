#pragma once
#include"Huffman.h"
#include<vector>
#include<string>
#include<cstdint>
#include<unordered_map>
#include<fstream>

void compressFile(const std::string& iFile, const std::string& oFile);

void decompressFile(const std::string& iFile, const std::string& oFile);