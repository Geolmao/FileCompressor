#include"mainFunctions.h"
#include"FileIO.h"
#include<iostream>
#include<string>
using namespace std;

int main(int argc, char *argv[])
{
    if(argc<2){
        cerr<<"Usage: " << argv[0] << " filename\n";
        return 1;
    }

    string filename = argv[1];
    int choice;

    cout<<"Choose function:\n";
    cout<<"1.Compress file.\n";
    cout<<"2.Decompress file.\n";
    cout<<"Choice:\n";
    cin >> choice;
    switch (choice)
    {
        case 1 :
        {
            string outFile = filename + ".huff";
            compressFile(filename, outFile);
            cout << "Compressed file written to : " << outFile << endl;
            break;
        }
        case 2:
        {
            string outFile;
            cout << "Name of decompressed file:\n";
            cin >> outFile;
            outFile = ".\\TestFiles\\"+outFile; 
            decompressFile(filename,outFile);
            cout << "Decompressed file written to: " << outFile << endl;
            break;
        }
        default:
            cerr<<"Invalid choice";
    }
    return 0;
}