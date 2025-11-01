#include"mainFunctions.h"
#include"FileIO.h"
#include"FreqCount.h"

#include<string>
#include<vector>
#include<unordered_map>
#include<fstream>
#include<iostream>

using namespace std;

void compressFile(const string& iFile, const string& oFile){
    auto originalData = readFile(iFile);
    auto freqTable = countFreq(originalData);
    Node* root = buildHuffMan(freqTable);

    unordered_map<unsigned char, string> codes;
    generateCodes(root, "",codes);

    auto compressedData = encodeData(originalData,codes);

    ofstream out(oFile, ios::binary);
    if(!out){
        cerr << "Cannot open file for writing\n";
        return;
    }

    writeFreqTable(out,freqTable,originalData.size());

    out.write(reinterpret_cast<const char*>(compressedData.data()),compressedData.size());

    deleteTree(root);
}

void decompressFile(const string& iFile, const string&oFile){
    ifstream in(iFile,ios::binary);
    if(!in)
    {
        cerr<< "Cannot open input file\n";
        return;
    }
    uint64_t originalSize=0;
    auto freqTable =readFreqTable(in,originalSize);

    Node* root = buildHuffMan(freqTable);

    vector<unsigned char> encoded((istreambuf_iterator<char>(in)),istreambuf_iterator<char>());
    auto decodedData = decodeData(encoded, root, originalSize);

    ofstream out(oFile, ios::binary);
    if(!out)
    {
        cerr<< "Cannot open output file\n";
        return;
    }
    out.write(reinterpret_cast<const char*>(decodedData.data()), decodedData.size());
    deleteTree(root);
}