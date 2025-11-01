#include"Huffman.h"
#include<vector>
#include<unordered_map>
#include<queue>
#include<string>
#include<fstream>
#include<cstdint>

using namespace std;

bool Compare::operator()(Node* a, Node* b){
    return a->freq > b->freq;
}
Node* buildHuffMan(const unordered_map<unsigned char, uint64_t>& freqTable){
    priority_queue<Node*, vector<Node*>, Compare> pq;

    for (auto& [byte,freq]:freqTable)
    {
        pq.push(new Node(byte,freq));
    }

    while(pq.size() > 1)
    {
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();

        Node* parent = new Node(left, right);
        pq.push(parent);
    }

    return pq.top();
}

void deleteTree(Node* node){
    if(!node)
    {
        return;
    }
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

void generateCodes(Node* root, const string& prefix, unordered_map<unsigned char,string>& codes){
    if(!root)
    {
        return;
    }
    if(!root->left && !root->right)
    {
        codes[root->byte] = prefix;
        return;
    }
    generateCodes(root->left,prefix + "0",codes);
    generateCodes(root->right,prefix + "1", codes);
}

vector<unsigned char> encodeData(const vector<unsigned char>& data, const unordered_map<unsigned char , string>& codes){
    vector<unsigned char> encoded;
    unsigned char current = 0;
    int bitsFilled = 0;
    for(unsigned char byte: data){
        string code = codes.at(byte);
        for(char bit : code){
            current <<=1;
            if(bit == '1')
            {
                current |= 1;
            }
            bitsFilled ++;

            if(bitsFilled == 8)
            {
                encoded.push_back(current);
                current = 0;
                bitsFilled = 0;
            }
        }
    }
    if(bitsFilled > 0)
    {
        current <<=(8-bitsFilled);
        encoded.push_back(current);
    }

    return encoded;
}

void writeFreqTable(ofstream& out, const unordered_map<unsigned char, uint64_t>& freqTable, uint64_t originalSize){
    uint16_t uniqueBytes = freqTable.size();
    out.write(reinterpret_cast<const char*>(&uniqueBytes),sizeof(uniqueBytes));
    out.write(reinterpret_cast<const char*>(&originalSize), sizeof(originalSize));

    for(auto& [byte,freq] : freqTable){
        uint64_t f = freq;
        out.write(reinterpret_cast<const char*>(&byte),sizeof(byte));
        out.write(reinterpret_cast<const char*>(&f),sizeof(f));
    }
}

unordered_map<unsigned char, uint64_t> readFreqTable(ifstream& in,uint64_t& originalSize)
{
    unordered_map<unsigned char, uint64_t> freqTable;
    uint16_t uniqueBytes;
    in.read(reinterpret_cast<char*>(&uniqueBytes),sizeof(uniqueBytes));
    in.read(reinterpret_cast<char*>(&originalSize),sizeof(originalSize));

    for(int i = 0;  i< uniqueBytes; i++)
    {
        unsigned char byte;
        uint64_t freq;
        in.read(reinterpret_cast<char*>(&byte), sizeof(byte));
        in.read(reinterpret_cast<char*>(&freq),sizeof(freq));
        freqTable[byte] = freq;
    }
    return freqTable;
}

vector<unsigned char> decodeData(const vector<unsigned char>& encoded,Node* root,  uint64_t originalSize)
{
    vector<unsigned char> decoded;
    decoded.reserve(originalSize);
    Node* current = root;
    int bitsRead = 0;
    for (unsigned char byte : encoded) {
        for (int i = 7; i >= 0; --i) {
            bool bit = (byte >> i) & 1;
            current = bit ? current->right : current->left;

            if (!current->left && !current->right) {
                decoded.push_back(current->byte);
                current = root;

                if (decoded.size() == originalSize)
                    return decoded;
            }
        }
    }

    return decoded;
}