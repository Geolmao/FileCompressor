#include"FreqCount.h"
#include<unordered_map>
#include<vector>
#include<cstdint>


using namespace std;

unordered_map<unsigned char, uint64_t> countFreq(const vector<unsigned char>& data){
    unordered_map<unsigned char,uint64_t> freq;
    for(unsigned char byte : data)
    {
        freq[byte]++;
    }
    return freq;
}