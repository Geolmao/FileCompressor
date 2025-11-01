#include<iostream>
#include<fstream>
#include<string>
#include"FileIO.h"

using namespace std;

vector<unsigned char> readFile(const string& filename)
{
    ifstream file(filename,ios::binary);
    return vector <unsigned char>(istreambuf_iterator<char>(file),istreambuf_iterator<char>());
}

void writeFile(string& filename, vector<unsigned char>& data)
{
    ofstream out(filename,ios::binary);
    if(!out)
    {
        cerr <<"Error: Cannot open file " << filename << " for writing.\n";
        return;
    }
    out.write(reinterpret_cast<const char*>(data.data()),data.size());
    if(!out)
    {
        cerr <<"Error: Writing failed.\n";
        return;
    }
}