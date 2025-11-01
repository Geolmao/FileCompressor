#pragma once
#include<cstddef>
#include<cstdint>
#include<unordered_map>
#include<string>
#include<vector>
#include<fstream>
struct Node
{
    unsigned char byte;
    uint64_t freq;
    Node* left = nullptr;
    Node* right = nullptr;
    
    Node(unsigned char d, uint64_t f):byte(d),freq(f){}
    Node(Node* l, Node* r):byte(0),freq(l->freq+r->freq),left(l),right(r){}
};

struct Compare{
    bool operator()(Node* a,Node* b);
};

Node* buildHuffMan(const std::unordered_map<unsigned char,uint64_t>& freqTable);

void deleteTree(Node* node);

void generateCodes(Node* root, const std::string& prefix,std::unordered_map<unsigned char, std::string>& codes);

std::vector<unsigned char> encodeData(const std::vector <unsigned char>& data, const std::unordered_map<unsigned char, std::string>& codes);

void writeFreqTable(std::ofstream& out, const std::unordered_map<unsigned char, uint64_t>& freqTable, uint64_t originalSize);

std::unordered_map<unsigned char,uint64_t> readFreqTable(std::ifstream &in,uint64_t& originalSize);

std::vector<unsigned char> decodeData(const std::vector<unsigned char>& encoded,Node* root, uint64_t originalSize);