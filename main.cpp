#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Convert Big Endian to Little Endian (PNG)
unsigned int readBigEndian(unsigned int x) {
    return ((x >> 24) & 0xFF) |
           ((x >> 8)  & 0xFF00) |
           ((x << 8)  & 0xFF0000) |
           ((x << 24) & 0xFF000000);
}

// Read 2 bytes (used in JPG)
int read2(ifstream &file) {
    unsigned char b1, b2;
    file.read((char*)&b1, 1);
    file.read((char*)&b2, 1);
    return (b1 << 8) + b2;
}

int main() {

    string path;
    cout << "Enter image file path: ";
    getline(cin, path);

    ifstream file(path, ios::binary);
    if (!file) {
        cout << "Error: File cannot be opened!\n";
        return 0;
    }

    // File size
    file.seekg(0, ios::end);
    long long size = file.tellg();
    file.seekg(0);

    unsigned char header[8];
    file.read((char*)header, 8);

    cout << "\n----- Image Information -----\n";
    cout << "File Path: " << path << endl;
    cout << "File Size: " << size << " bytes" << endl;

    // ===== PNG =====
    if (header[0] == 0x89 && header[1] == 'P' &&
        header[2] == 'N' && header[3] == 'G') {

        cout << "File Type: PNG\n";

        file.seekg(16);
        unsigned int width, height;

        file.read((char*)&width, 4);
        file.read((char*)&height, 4);

        cout << "Width: " << readBigEndian(width) << endl;
        cout << "Height: " << readBigEndian(height) << endl;
    }

    // ===== BMP =====
    else if (header[0] == 'B' && header[1] == 'M') {

        cout << "File Type: BMP\n";

        file.seekg(18);
        int width, height;

        file.read((char*)&width, 4);
        file.read((char*)&height, 4);

        cout << "Width: " << width << endl;
        cout << "Height: " << height << endl;
    }

    // ===== JPG =====
    else if (header[0] == 0xFF && header[1] == 0xD8) {

        cout << "File Type: JPG\n";

        unsigned char b1, b2;
        int width = 0, height = 0;

        while (file.read((char*)&b1, 1)) {

            if (b1 != 0xFF) continue;

            file.read((char*)&b2, 1);

            if (b2 == 0xC0 || b2 == 0xC2) {
                file.ignore(3);
                height = read2(file);
                width  = read2(file);
                break;
            } else {
                int len = read2(file);
                file.ignore(len - 2);
            }
        }

        cout << "Width: " << width << endl;
        cout << "Height: " << height << endl;
    }

    else {
        cout << "Unknown image type.\n";
    }

    file.close();
    return 0;
}
image nfo reader new.cpp
Displaying image nfo reader new.cpp.
Project Submission
Syeda Areeba Fatima Abbas
•
Dec 5, 2025
100 points
Due Dec 16, 2025, 11:59 PM
Complete project demo + document report + ppt
Class comments
Your
